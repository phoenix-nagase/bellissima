#include "common.h"
#include "structs.h"
#include "variables.h"

/* The file tables, reached through $gp: the entry counts and the entry
   arrays of ACE2.DAT (type 0) and ACE2.STH (type 1). filetab_entry
   bounds-checks an index against the first and returns an entry address
   from the second. */
int *filetab_count;
int *filetab_entries;
extern void cdq_update(void);
extern int CdReady(int mode, unsigned char *result);
extern void *CdSearchFile(void *fpp, unsigned char *name);
extern int printf(char *fmt, ...);
extern void SystemError(int, int);
extern void ChangeTh(int);
extern void exit(int);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
typedef struct {
    int a;
    int sector;
} SectorEnt;

/* cd_loader's .sdata, 0x801DEBF4-0x801DEBF8. */
#ifndef REGION_JPN
static volatile unsigned short cdvol_mono = 0;
#endif

/* cd_loader's .sbss, 0x801DEC1C-0x801DEC58: its statics, in this order. The
   volatile ones are the loader's state that its interrupt-driven callbacks
   update; the set is the one with which every function of the unit
   matches. */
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
static int cdld_dest;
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

#ifdef REGION_JPN
/* Uninitialised in this release: the last of the unit's .sbss, and
   cd_loader has no .sdata. */
static volatile unsigned short cdvol_mono;
#endif

/* Points the file tables (counts, then entry arrays) at p, as filetab_read
   does. Same as dat00's filetab_set. */
void filetab_set(int *p) {
    filetab_count = p;
    filetab_entries = p + 3;
}

extern int CdSync(int a, int b);
extern int CdControlF(unsigned char com, unsigned char *param);
extern int CdReadyCallback(int value);
extern int CdSyncCallback(int value);
extern void cdvol_mute(int a);
extern int CdGetSector(int a, int b);
extern int CdPosToInt(int a);
extern void snd_cd_enable(int a);
extern int CdMix(unsigned char *p);
extern int abs(int);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern void puts(char *s);
extern int CdRead(int a, int b, int c);
extern int CdReadSync(int a, int b);
extern int CdIntToPos(int a, void *b);
extern void cdvol_set(short track);
extern void VSyncCallback(int callback);
extern void cdld_vsync(void);
void cdvol_set_mono(short value);
void cdld_ready_cb(unsigned char mode);
extern int cdld_start(CdldRequest *q);
void cdvol_set_start(short level);

/* Finds three files on the disc, reads the headers of the first two into buf
   (growing the read until a header fits), fills the two tables at
   filetab_count/filetab_entries with each header's entry count and entries, and turns
   each entry's sector offset into an absolute disc position (relative to the
   first and third file). Returns the address past the second header. */
int *filetab_read(int *buf, char *a, char *b, char *c)
{
    char *names[3];
    struct CdlLOC loc[3];
    struct CdlFILE file;
    int pos;
    int *p;
    int *q;
    SectorEnt *e;
    int i;
    int j;
    int n;
    int sectors;
    int size;
    int base;

    filetab_count = buf;
    filetab_entries = buf + 3;
    p = buf + 6;
    names[0] = a;
    names[1] = b;
    names[2] = c;
    for (i = 0; i < 3;) {
        switch ((int)CdSearchFile(&file, (unsigned char *)names[i])) {
        case -1:
            puts("SearchFalut");
            break;
        case 0:
            printf("File not found %s\n", names[i]);
            SystemError(0x43, 2);
            ChangeTh(0);
            exit(0);
        default:
            loc[i] = file.pos;
            i++;
        }
    }

    sectors = 1;
    for (i = 0; i < 2;) {
        while (CdControlB(2, (unsigned char *)&loc[i], 0) == 0) {
            puts("CdlSetloc Falut");
        }
        while (CdRead(sectors, (int)p, 0x80) == 0) {
            puts("CdRead Falut");
        }
        if (CdReadSync(0, 0) != 0) {
            puts("Read Error .. retry");
            continue;
        }
        size = ((unsigned int)(p[1] << 3) >> 11) + 1;
        if (sectors < size) {
            sectors = size;
            continue;
        }
        filetab_count[i] = p[1];
        filetab_entries[i] = (int)(p + 2);
        i++;
        p += p[1] * 2 + 2;
    }
    filetab_count[2] = 0;
    filetab_entries[2] = p[2];

    for (i = 0; i < 2; i++) {
        n = filetab_count[i];
        if (i == 0) {
            base = CdPosToInt((int)&loc[0]);
        } else {
            base = CdPosToInt((int)&loc[2]);
        }
        e = (SectorEnt *)filetab_entries[i];
        for (j = 0; j < n; j++) {
            q = &e->sector;
            CdIntToPos(q[j * 2] + base, &pos);
            q[j * 2] = pos;
        }
    }
    return p;
}

/* The address of entry idx of table type (0 to 3, 8 bytes an entry), or null
   when either is out of range. */
int *filetab_entry(unsigned int type, unsigned int idx) {
    unsigned int off;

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
   volatile. Japan's first release sets stereo and volume 0x1000. */
void cdld_init(void) {
    cdld_error = 0;
    cdld_stage = 0;
    cdld_mode = 0;
    cdld_ready_result1 = 0;
    cdld_ready_result0 = cdld_ready_result1;
    cdld_read_state = 0;
#ifdef REGION_JPN
    cdvol_set_mono(0);
    cdvol_set(0x1000);
#else
    cdvol_set_mono(cdvol_mono);
    cdvol_set(0);
#endif
    cdvol_set_start(0x1000);
    cdld_filter.file = 1;
    VSyncCallback((int) cdld_vsync);
}

/* The CdSyncCallback (installed by cdld_start). Event 5 (disk error), once,
   resets the sequence and sends CdlNop. Event 2 advances cdld_stage one step
   through the sequence selected by cdld_mode, one command per step; dat00
   has these steps in cdld_read_step and cdld_stream_step. */
#ifndef REGION_JPN1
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
            CdReadyCallback((int) cdld_ready_cb);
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
#endif

#ifdef REGION_JPN1
/* Japan Rev 1's loader has dat00's shape: the recovery step and the two
   sequences are functions of their own, as dat00's cdld_recover_step,
   cdld_read_step and cdld_stream_step, which they equal. */

/* Disc-error recovery step, on the CdSync status a and result p: stage 0
   sends CdlNop while status bit 0x10 is set, else command 0x13 (GetTN);
   stage 1 returns 1 once that completes, or goes back on a disk error. */
// name: cdld_recover_step (the same code as dat00's cdld_recover_step)
int func_801CF57C(int a, unsigned char *p) {
    switch (cdld_stage) {
    case 0:
        if (a == 2) {
            if (*p & 0x10) {
                CdControlF(1, 0);
            } else {
                CdControlF(0x13, 0);
                cdld_stage = 1;
            }
        }
        return 0;
    case 1:
        if (a == 2) {
            return 1;
        }
        if (a == 5) {
            CdControlF(1, 0);
            cdld_stage = 0;
        }
        return 0;
    }
    return 0;
}

/* Same as cdld_ready_cb below, which Japan Rev 1 links earlier. */
void cdld_ready_cb(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    cdld_ready_count++;
    if (mode == 1) {
        CdGetSector((int) buf, 3);
        r = CdPosToInt((int) buf);
        if (cdld_last_sector == 0) {
            s = cdld_start_sector != r;
        } else if (r != cdld_last_sector + 1) {
            s = 2;
        }
        cdld_last_sector = r;
        CdGetSector(cdld_dest, 0x200);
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

/* Steps a data read (mode 0) on each completed command: Setmode 0xA0, ReadN
   with cdld_ready_cb, then done, or a restart when sectors are missing. */
// name: cdld_read_step (the same code as dat00's cdld_read_step)
void func_801CF734(void) {
    unsigned char buf[8];
    switch (cdld_stage) {
    case 1:
        buf[0] = 0xA0;
        CdControlF(0xE, (unsigned char *)buf);
        cdld_stage = 2;
        break;
    case 2:
        cdld_last_sector = 0;
        CdReadyCallback((int)cdld_ready_cb);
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
}

/* Steps a stream (mode 1) on each completed command: Setfilter, Setmode 0xC8
   (real-time ADPCM), ReadN, then unmutes, then done. */
// name: cdld_stream_step (the same code as dat00's cdld_stream_step)
void func_801CF830(void) {
    unsigned char arg;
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
}

/* The CdSyncCallback: a disk error (5) flags the error once and sends
   CdlNop; a completed command (2) runs the step function of cdld_mode. */
void cdld_sync_cb(unsigned char c) {
    if (c == 5 && !(cdld_error & 1)) {
        cdld_stage = 0;
        cdld_error = cdld_error | 1;
        cdld_frames = 0;
        CdSyncCallback(0);
        CdControlF(1, 0);
    } else if (c == 2) {
        switch (cdld_mode) {
        case 0:
            func_801CF734();
            break;
        case 1:
            func_801CF830();
            break;
        case 2:
            break;
        }
    }
}
#endif

/* The VSyncCallback (installed by cdld_init): disc-error recovery every 8
   frames (dat00's cdld_recover_step inlined), else records CdReady, runs
   cdq_update and handles the timeouts and the stream's frame budget; the
   stream timeout is 0x97 frames where dat00 and Japan have 0xB5. Japan's
   Rev 1 has dat00's version, which calls the recovery step. */
#ifdef REGION_JPN1
void cdld_vsync(void) {
    int s[2];

    s[0] = 0;
    s[1] = 0;
    if (cdld_error & 1) {
        cdld_frames = cdld_frames + 1;
        *(volatile int *)&cdld_frames; /* FAKE(expr): volatile cast; as in dat00's cdld_vsync; purpose unknown */
        if ((cdld_frames & 7) == 0) {
            if (func_801CF57C(CdSync(1, (int)s), (unsigned char *)s)) {
                cdld_read_state = 0;
                cdld_stage = 0;
                cdld_error = cdld_error & ~1;
                cdld_start(&cdld_request);
            }
        }
        return;
    }
    CdReady(1, (unsigned char *)s);
    cdld_ready_result0 = s[0];
    cdld_ready_result1 = s[1];
    if (cdld_read_state < 0 && (s[0] & 0x20))
        cdld_read_state = 1;
    cdq_update();
    if (!cdld_stage)
        return;
    switch (cdld_mode) {
    case 0:
        if (cdld_stage == 4 && cdld_ready_count == 0) {
            cdld_frames = cdld_frames + 1;
            if (cdld_frames >= 0xB5)
                CdControlF(9, 0);
        }
        break;
    case 1:
        if (cdld_stage == 5) {
            if (cdld_read_state > 0) {
                if (cdld_remaining > 0) {
                    cdld_remaining = cdld_remaining - 1;
                    *(volatile int *)&cdld_remaining; /* FAKE(expr): volatile cast; as in dat00's cdld_vsync; purpose unknown */
                } else {
                    cdvol_mute(1);
                    CdControlF(9, 0);
                    cdld_read_state = 0;
                }
            } else {
                cdld_frames = cdld_frames + 1;
                if (cdld_frames >= 0xB5) {
                    CdSyncCallback(0);
                    cdld_stage = 0;
                    cdld_start(&cdld_request);
                }
            }
        }
        break;
    case 2:
        break;
    }
}
#else
void cdld_vsync(void)
{
    int pad[2]; /* FAKE(pad): frame size */
    int result;

    pad[0] = 0;
    pad[1] = 0;

    if (cdld_error & 1) {
        int flag;

        cdld_frames++;
        if ((cdld_frames & 7) != 0) {
            return;
        }

        result = CdSync(1, (int)pad);

        switch (cdld_stage) {
        case 0:
            if (result != 2) {
                flag = 0;
            } else if (*(unsigned char *)pad & 0x10) {
                CdControlF(1, 0);
                flag = 0;
            } else {
                CdControlF(0x13, 0);
                cdld_stage = 1;
                flag = 0;
            }
            break;

        case 1:
            if (result == 2) {
                flag = 1;
            } else if (result == 5) {
                CdControlF(1, 0);
                cdld_stage = 0;
                flag = 0;
            } else {
                flag = 0;
            }
            break;

        default:
            flag = 0;
            break;
        }

        if (flag != 0) {
            cdld_read_state = 0;
            cdld_stage = 0;
            cdld_error = cdld_error & -2;
            cdld_start(&cdld_request);
        }
        return;
    }

    CdReady(1, (unsigned char *)pad);
    cdld_ready_result0 = pad[0];
    cdld_ready_result1 = pad[1];

    if (cdld_read_state < 0 && (pad[0] & 0x20)) {
        cdld_read_state = 1;
    }

    cdq_update();

    if (cdld_stage == 0) {
        return;
    }

    switch (cdld_mode) {
    case 0:
        if (cdld_stage != 4) {
            return;
        }
        if (cdld_ready_count != 0) {
            return;
        }
        cdld_frames = cdld_frames + 1;
        if (cdld_frames < 0xB5) {
            return;
        }
        CdControlF(9, 0);
        return;

    case 1:
        if (cdld_stage != 5) {
            return;
        }
        if (cdld_read_state > 0) {
            if (cdld_remaining > 0) {
                cdld_remaining--;
                return;
            }
            cdvol_mute(1);
            CdControlF(9, 0);
            cdld_read_state = 0;
            return;
        }

        cdld_frames = cdld_frames + 1;
        if (cdld_frames < USA_JPN(0x97, 0xB5)) {
            return;
        }
        CdSyncCallback(0);
        cdld_stage = 0;
        cdld_start(&cdld_request);
        return;

    case 2:
        break;
    }
}
#endif

/* Starts a read request (an entry pointer, a mode, a value) when the loader
   is idle and the drive is ready: mode 0 takes the entry's length in
   2048-byte sectors and stores the value in cdld_dest; mode 1 takes
   length * 48 / 15 * 50 / 60 and the entry's 3-bit type, and calls
   cdvol_mute(1). It then copies the request to cdld_request, installs
   cdld_sync_cb as the sync callback and sends CdlSetloc with the entry's
   position. Returns 1 if started, 0 if busy. Japan leaves out the 50/60. */
int cdld_start(CdldRequest *q) {
    int n;
    int pos;
    unsigned int len;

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
#ifndef REGION_JAPAN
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
    cdld_start_sector = CdPosToInt((int)&pos);
    CdSyncCallback((int)cdld_sync_cb);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

/* Converts the 28-bit value a request points to into a count, by its mode:
   mode 0 scales by 4 and divides by 2048, rounding up; mode 1 scales by 48/15
   then 50/60. Any other mode gives -1. */
/* The count cdld_start sets for request r, including its 50/60 scaling. */
int cdld_request_count(CdldRequest *r) {
    int v = -1;
    switch (r->mode) { /* FAKE(expr): the entry word is read as int here (signed divide), unlike cdld_start */
    case 0:
        v = ((unsigned)((*(int *)r->entry & 0xFFFFFFF) << 2) - 1 >> 11) + 1;
        break;
    case 1:
        v = (*(int *)r->entry & 0xFFFFFFF) * 48 / 15;
#ifndef REGION_JAPAN
        v = v * 50 / 60;
#endif
        break;
    }
    return v;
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
    CdMix(d);
}

/* The level setter: set_cd_level as a function; cdvol_fade has the same
   body inlined three times. */
void cdvol_set(short lvl) {
    set_cd_level(lvl);
}

/* Moves the level cdvol_level towards a by at most b: returns 1 once it is
   within b and set to a, 0 after a partial step. */
#ifdef REGION_JPN1
int cdvol_fade(short a, short b) {
    short d = cdvol_level - a;
    if (abs(d) <= b) {
        cdvol_set(a);
        return 1;
    }
    if (d > 0) {
        cdvol_set(cdvol_level - b);
    } else {
        cdvol_set(cdvol_level + b);
    }
    return 0;
}
#else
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
#endif

/* With a non-zero argument, passes four zero bytes on; otherwise clamps the
   stored level cdvol_level to 0..0x1000 and passes it on as bytes scaled to
   0..255 (all four equal when cdvol_mono is 1, otherwise in the first and
   third place only). */
#ifdef REGION_JPN1
void cdvol_mute(int a) {
    char v[4];
    if (a != 0) {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
        snd_cd_enable(0);
        CdMix(v);
    } else {
        cdvol_set(cdvol_level);
        snd_cd_enable(1);
    }
}
#else
void cdvol_mute(int a) {
    unsigned char c[4];
    unsigned char d[4];
    if (a != 0) {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
        c[3] = 0;
        snd_cd_enable(0);
        CdMix(c);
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
        CdMix(d);
        snd_cd_enable(1);
    }
}
#endif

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
#ifndef REGION_JPN1
void cdld_ready_cb(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    cdld_ready_count++;
    if (mode == 1) {
        CdGetSector((int) buf, 3);
        r = CdPosToInt((int) buf);
        if (cdld_last_sector == 0) {
            s = cdld_start_sector != r;
        } else if (r != cdld_last_sector + 1) {
            s = 2;
        }
        cdld_last_sector = r;
        CdGetSector(cdld_dest, 0x200);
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
#endif

