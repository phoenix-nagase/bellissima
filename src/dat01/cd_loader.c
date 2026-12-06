#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* cd_loader's .sdata, 0x80182A40-0x80182A44. */
static volatile unsigned short cdvol_mono = 0;

/* cd_loader's .sbss, 0x80182A64-0x80182AA0: its statics, in this order. */
static volatile int cdld_mode;
static volatile int cdld_stage;
static volatile int cdld_error;
static volatile int cdld_remaining;
static int cdld_start_sector;
static volatile int cdld_frames;
static volatile int cdld_ready_count;
static volatile int cdld_ready_result0;
static volatile int cdld_ready_result1;
static volatile int cdld_read_state;
static volatile int cdld_last_sector;
static intptr_t cdld_dest;
/* The XA filter CdControlF(13) is given: file number, then channel. */
static struct {
    unsigned char file;
    volatile unsigned char channel;
} cdld_filter;
static volatile unsigned short cdvol_level;
static unsigned short cdvol_start_level;

/* cd_loader's .bss: the request being served, which cdld_start copies
   here. */
static CdldRequest cdld_request;

/* The file tables, reached through $gp: small commons. */
int *filetab_count;
int *filetab_entries;

/* Points the file tables (counts, then entry arrays) at p, as filetab_read
   does. Same as dat00's filetab_set. */
void filetab_set(int *p) {
    filetab_count = p;
    filetab_entries = p + 3;
}

/* Loads the two file tables: looks up three files on the disc, reads the
 * first two into the buffer after `tab` (retrying, and re-reading with more
 * sectors when the entry count says the table is longer), records counts and
 * entry pointers in filetab_count/filetab_entries, then turns each entry's sector
 * offset into an absolute disc position. Returns the end of the tables. */
int *filetab_read(int *tab, unsigned char *n0, unsigned char *n1, unsigned char *n2) {
    unsigned char *names[4];
    CdlLOC pos[4];
    CdlFILE file;
    int tmp;
    int *buf;
    int k, n, cnt, base;
    intptr_t i;
    int *e;

    buf = tab + 6;
    filetab_count = tab;
    filetab_entries = tab + 3;
    names[0] = n0;
    names[1] = n1;
    names[2] = n2;
    for (i = 0; i < 3;) {
        switch ((intptr_t)CdSearchFile(&file, names[i])) {
        case -1:
            puts("SearchFalut");
            break;
        case 0:
            printf("File not found %s\n", names[i]);
            SystemError(0x43, 2);
            ChangeTh(0);
            exit(0);
        default:
            pos[i] = file.pos;
            i++;
            break;
        }
    }
    n = 1;
    for (i = 0; i < 2;) {
        while (CdControlB(2, (unsigned char *)&pos[i], 0) == 0) {
            puts("CdlSetloc Falut");
        }
        while (CdRead(n, (u_long *)buf, 0x80) == 0) {
            puts("CdRead Falut");
        }
        if (CdReadSync(0, 0) != 0) {
            puts("Read Error .. retry");
        } else {
            int k = ((unsigned int)(buf[1] << 3) >> 11) + 1;
            if (n < k) {
                n = k;
            } else {
                filetab_count[i] = buf[1];
                filetab_entries[i] = (intptr_t)(buf + 2);
                i++;
                buf += buf[1] * 2 + 2;
            }
        }
    }
    filetab_count[2] = 0;
    filetab_entries[2] = buf[2];
    for (i = 0; i < 8; i += 4) {
        cnt = *(int *)(i + (intptr_t)filetab_count);
        if (i == 0) {
            base = CdPosToInt((CdlLOC *)&pos[0]);
        } else {
            base = CdPosToInt((CdlLOC *)&pos[2]);
        }
        e = *(int **)(i + (intptr_t)filetab_entries);
        for (k = 0; k < cnt; k++) {
            int *q = e + 1;
            CdIntToPos(q[k * 2] + base, (CdlLOC *)&tmp);
            q[k * 2] = tmp;
        }
    }
    return buf;
}

/* The address of entry idx of table type (0 to 3, 8 bytes an entry), or null
   when either is out of range. */
int *filetab_entry(unsigned int type, unsigned int idx) {
    intptr_t off;

    if (type < 4) {
        off = idx * 8;
        if (idx < filetab_count[type]) {
            return (int *)(filetab_entries[type] + off);
        }
    }
    return 0;
}

/* Resets the loader's state and installs cdld_vsync as its callback. The
   second store re-reads the variable the first just cleared, because both are
   volatile. */
void cdld_init(void) {
    cdld_error = 0;
    cdld_stage = 0;
    cdld_mode = 0;
    cdld_ready_result1 = 0;
    cdld_ready_result0 = cdld_ready_result1;
    cdld_read_state = 0;
    cdvol_set_mono(cdvol_mono);
    cdvol_set(0);
    cdvol_set_start(0x1000);
    cdld_filter.file = 1;
    VSyncCallback((void (*)(void))cdld_vsync);
}

/* Handles a loader event. Event 5, once, resets the sequence and issues
   command 1. Event 2 advances cdld_stage one step through the sequence
   selected by cdld_mode, issuing one command per step. */
void cdld_sync_cb(unsigned char ev) {
    unsigned char arg;
    if (ev == 5 && !(cdld_error & 1)) {
        cdld_stage = 0;
        cdld_error |= 1;
        cdld_frames = 0;
        CdSyncCallback(0);
        CdControlF(1, 0);
        return;
    }
    if (ev != 2) {
        return;
    }
    switch (cdld_mode) {
    case 0:
        switch (cdld_stage) {
        case 1:
            arg = 0xA0;
            CdControlF(0xE, (unsigned char *)&arg);
            cdld_stage = 2;
            break;
        case 2:
            cdld_last_sector = 0;
            CdReadyCallback((CdlCB)cdld_ready_cb);
            CdControlF(6, 0);
            cdld_stage = 3;
            break;
        case 3:
            cdld_frames = 0;
            cdld_ready_count = 0;
            cdld_stage = 4;
            break;
        case 4:
            if (cdld_remaining == 0) {
                cdld_stage = 5;
                CdSyncCallback(0);
            } else {
                cdld_stage = 0;
                cdld_start(&cdld_request);
            }
            break;
        }
        break;
    case 1:
        switch (cdld_stage) {
        case 1:
            CdControlF(0xD, (unsigned char *)&cdld_filter);
            cdld_stage = 2;
            break;
        case 2:
            arg = 0xC8;
            CdControlF(0xE, (unsigned char *)&arg);
            cdld_stage = 3;
            break;
        case 3:
            CdControlF(6, 0);
            cdld_stage = 4;
            break;
        case 4:
            cdvol_mute(0);
            cdld_frames = 0;
            cdld_stage = 5;
            break;
        case 5:
            cdld_stage = 6;
            break;
        }
        break;
    case 2:
        break;
    }
}

/* One step of a two-command handshake, on the CdSync result r: in state 0 a
   completed command (2) is followed by CdlNop when status bit 0x10 is set,
   else by command 0x13 and state 1; in state 1 completion returns 1 and an
   error (5) sends CdlNop and goes back to state 0. */
static inline int loader_sync_step(int r, unsigned char *res) {
    switch (cdld_stage) {
    case 0:
        if (r == 2) {
            if (res[0] & 0x10) {
                CdControlF(1, 0);
                return 0;
            }
            CdControlF(0x13, 0);
            cdld_stage = 1;
            return 0;
        }
        return 0;
    case 1:
        if (r == 2) {
            return 1;
        }
        if (r == 5) {
            CdControlF(1, 0);
            cdld_stage = 0;
            return 0;
        }
        return 0;
    }
    return 0;
}

/* The loader's vertical-blank callback. While cdld_error bit 0 is set it
   runs the handshake above every eighth call and, once it completes,
   clears the bit and restarts the request in cdld_request. Otherwise it
   records the drive status, and in sequence 0 at step 4 sends CdlPause
   after 180 idle calls; in sequence 1 at step 5 it counts down
   cdld_remaining (then calls cdvol_mute(1) and pauses) or, after 180 calls
   without data, drops the callback and restarts the request. */
void cdld_vsync(void) {
    int res[2];

    res[0] = 0;
    res[1] = 0;
    if (cdld_error & 1) {
        ++cdld_frames;
        if (cdld_frames & 7) {
            return;
        }
        if (loader_sync_step(CdSync(1, (u_char *)res), (unsigned char *)res)) {
            cdld_read_state = 0;
            cdld_stage = 0;
            cdld_error &= ~1;
            cdld_start(&cdld_request);
        }
        return;
    }
    CdReady(1, (unsigned char *)res);
    cdld_ready_result0 = res[0];
    cdld_ready_result1 = res[1];
    if (cdld_read_state < 0 && (res[0] & 0x20)) {
        cdld_read_state = 1;
    }
    cdq_update();
    if (cdld_stage == 0) {
        return;
    }
    switch (cdld_mode) {
    case 0:
        if (cdld_stage == 4 && cdld_ready_count == 0 && ++cdld_frames > 180) {
            CdControlF(9, 0);
        }
        break;
    case 1:
        if (cdld_stage == 5) {
            if (cdld_read_state > 0) {
                if (cdld_remaining > 0) {
                    --cdld_remaining;
                } else {
                    cdvol_mute(1);
                    CdControlF(9, 0);
                    cdld_read_state = 0;
                }
            } else if (++cdld_frames > NTSC_PAL(180, 150)) {
                CdSyncCallback(0);
                cdld_stage = 0;
                cdld_start(&cdld_request);
            }
        }
        break;
    case 2:
        break;
    }
}

/* Starts a read request (an entry pointer, a mode, a value) when the loader
   is idle and the drive is ready: mode 0 takes the entry's length in
   2048-byte sectors and stores the value in cdld_dest; mode 1 takes
   length * 48 / 15 (Europe: then * 50 / 60) and the entry's 3-bit type,
   and calls cdvol_mute(1).
   It then copies the request to cdld_request, installs cdld_sync_cb as the
   sync callback and sends CdlSetloc with the entry's position. Returns 1 if started,
   0 if busy. */
int cdld_start(CdldRequest *q) {
    int n;
    int pos;
#ifdef REGION_PAL
    unsigned int len;
#else
    int len;
#endif

    if (cdld_stage != 0 || CdSync(1, 0) != 2) {
        return 0;
    }
    n = q->mode;
    if (n != 1) {
        if (n == 0) {
            cdld_dest = q->dest;
            len = ((((unsigned int)((FileEnt *)q->entry)->len << 2) - 1) >> 11) + 1;
            cdld_remaining = len;
            cdld_stage = 1;
        }
    } else {
        len = ((FileEnt *)q->entry)->len * 48 / 15;
#ifdef REGION_PAL
        len = len * 50 / 60;
#endif
        cdld_remaining = len;
        cdld_filter.channel = ((FileEnt *)q->entry)->type;
        cdvol_mute(1);
        cdvol_level = cdvol_start_level;
        cdld_stage = n;
    }
    cdld_ready_result1 = 0;
    cdld_ready_result0 = cdld_ready_result1;
    cdld_read_state = -1;
    cdld_request = *q;
    cdld_mode = q->mode;
    pos = q->entry[1];
    cdld_start_sector = CdPosToInt((CdlLOC *)&pos);
    CdSyncCallback((CdlCB)cdld_sync_cb);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

/* Converts the position word the source points at to a sector count: mode 0
   rounds up to 2048-byte units, mode 1 scales by 48/15 (Europe: then by
   50/60); -1 for any other mode. */
int cdld_request_count(CdldRequest *p) {
    int r = -1;
    switch (p->mode) {
    case 0:
        r = ((((*p->entry & 0xFFFFFFF) << 2) - 1) >> 11) + 1;
        break;
    case 1:
        r = (int) ((*p->entry & 0xFFFFFFF) * 48) / 15;
#ifdef REGION_PAL
        r = r * 50 / 60;
#endif
        break;
    }
    return r;
}

/* Completes the pending operation once the loader's state, the hardware
   status and the current stage agree: returns 1 when nothing is pending or
   when it completed, 0 otherwise. */
int cdld_stop(void) {
    if (cdld_stage == 0) {
        return 1;
    }
    if (CdSync(1, 0) == 2) {
        switch (cdld_mode) {
        case 0:
            if (cdld_stage == 4 && cdld_read_state >= 0) {
                CdReadyCallback(0);
                CdSyncCallback(0);
                CdControlF(9, 0);
                cdld_stage = 0;
                cdld_read_state = 0;
                return 1;
            }
            break;
        case 1:
            if (cdld_stage == 5 && cdld_read_state >= 0) {
                cdvol_mute(1);
                CdSyncCallback(0);
                CdControlF(9, 0);
                cdld_stage = 0;
                cdld_read_state = 0;
                return 1;
            }
            break;
        case 2:
            break;
        }
    }
    return 0;
}

/* Polls the loader: 0 when no operation is pending, 1 when stage 5 (mode 0)
   or 6 (mode 1) was reached and is now cleared, 2 while still waiting. */
int cdld_poll(void) {
    if (cdld_stage == 0) {
        return 0;
    }
    switch (cdld_mode) {
    case 0:
        if (cdld_stage == 5) {
            cdld_read_state = 0;
            cdld_stage = 0;
            return 1;
        }
        break;
    case 1:
        if (cdld_stage == 6) {
            cdld_read_state = 0;
            cdld_stage = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 2;
}

/* Starts a request in mode 1 when the loader is at stage 5: copies it to
   cdld_request, moves to stage 4 and issues command 13 with bits 28-30 of the
   word the request points to as its parameter. Returns 0 when the hardware status is not 2 or the stage is
   not 5, 1 otherwise. */
int cdld_set_channel(CdldRequest *r) {
    if (cdld_stage != 0) {
        if (CdSync(1, 0) != 2) {
            return 0;
        }
        if (cdld_mode == 1) {
            if (cdld_stage != 5) {
                return 0;
            }
            cdld_stage = 4;
            cdld_request = *r;
            cdld_filter.channel = (*r->entry >> 28) & 7;
            CdControlF(13, (unsigned char *)&cdld_filter);
        }
    }
    return 1;
}

/* Stores the mix flag cdvol_set reads (1: mono) and reapplies the level
   while a stream plays. */
void cdvol_set_mono(short value) {
    cdvol_mono = value;
    if (cdld_mode == 1 && cdld_stage == 5) {
        cdvol_set(cdvol_level);
    }
}

/* Clamps lvl to 0..0x1000, stores it in cdvol_level and passes it to CdMix
   scaled to 0..255, as cdvol_mute does. */
static inline void set_cd_level(short lvl) {
    unsigned char d[4];
    short v;

    if (lvl < 0) {
        lvl = 0;
    } else if (lvl > 0x1000) {
        lvl = 0x1000;
    }
    cdvol_level = lvl;
    if ((short)cdvol_mono == 1) {
        short n = lvl * 255 / 0x2000;
        v = n;
        if (n >= 256) {
            v = 255;
        } else if (n < 0) {
            v = 0;
        }
        d[0] = v;
        d[1] = v;
        d[2] = v;
        d[3] = v;
    } else {
        short n = lvl * 255 / 0x1000;
        v = n;
        if (n >= 256) {
            v = 255;
        } else if (n < 0) {
            v = 0;
        }
        d[0] = v;
        d[1] = 0;
        d[2] = v;
        d[3] = 0;
    }
    CdMix((CdlATV *)d);
}

/* The level setter: set_cd_level as a function; the level-step function
   below has the same body inlined three times. */
void cdvol_set(short lvl) {
    set_cd_level(lvl);
}

/* Moves the level cdvol_level towards a by at most b: returns 1 once it is
   within b and set to a, 0 after a partial step. */
int cdvol_fade(short a, short b) {
    short d = cdvol_level - a;

    if (abs(d) <= b) {
        set_cd_level(a);
        return 1;
    }
    if (d > 0) {
        set_cd_level(cdvol_level - b);
    } else {
        set_cd_level(cdvol_level + b);
    }
    return 0;
}

/* With a non-zero argument, passes four zero bytes on; otherwise clamps the
   stored level cdvol_level to 0..0x1000 and passes it on as bytes scaled to
   0..255 (all four equal when cdvol_mono is 1, otherwise in the first and
   third place only). */
void cdvol_mute(int a) {
    unsigned char c[4];
    unsigned char d[4];
    if (a != 0) {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
        c[3] = 0;
        snd_cd_enable(0);
        CdMix((CdlATV *)c);
    } else {
        short lvl = cdvol_level;
        short v;
        if (lvl < 0) {
            lvl = 0;
        } else if (lvl > 0x1000) {
            lvl = 0x1000;
        }
        cdvol_level = lvl;
        if ((short) cdvol_mono == 1) {
            short n = lvl * 255 / 0x2000;
            v = n;
            if (n >= 256) {
                v = 255;
            } else if (n < 0) {
                v = 0;
            }
            d[0] = v;
            d[1] = v;
            d[2] = v;
            d[3] = v;
        } else {
            short n = lvl * 255 / 0x1000;
            v = n;
            if (n >= 256) {
                v = 255;
            } else if (n < 0) {
                v = 0;
            }
            d[0] = v;
            d[1] = 0;
            d[2] = v;
            d[3] = 0;
        }
        CdMix((CdlATV *)d);
        snd_cd_enable(1);
    }
}

/* Clamps a level to 0x1000; a negative one is taken as the maximum too. */
void cdvol_set_start(short level) {
    if (level > 0x1000) {
        level = 0x1000;
    }
    if (level < 0) {
        level = 0x1000;
    }
    cdvol_start_level = level;
}

/* Counts a call in cdld_ready_count. For argument 1 it reads three bytes, checks
   the number they give against the previous one (cdld_last_sector) or the expected
   cdld_start_sector, then reads 0x200 bytes to cdld_dest and counts cdld_remaining
   down; any other argument, or a mismatch, sets the count to -1. Either way a
   finished or failed run ends with the calls to CdReadyCallback and
   CdControlF. */
void cdld_ready_cb(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    cdld_ready_count++;
    if (mode == 1) {
        CdGetSector((void *)buf, 3);
        r = CdPosToInt((CdlLOC *)buf);
        if (cdld_last_sector == 0) {
            s = cdld_start_sector != r;
        } else if (r != cdld_last_sector + 1) {
            s = 2;
        }
        cdld_last_sector = r;
        CdGetSector((void *)cdld_dest, 0x200);
        cdld_remaining = cdld_remaining - 1;
        cdld_dest += 0x800;
        if (cdld_remaining == 0) {
            CdReadyCallback(0);
            CdControlF(9, 0);
        }
    } else {
        s = 3;
    }
    if (s) {
        cdld_remaining = -1;
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}
