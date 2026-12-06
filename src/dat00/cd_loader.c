#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* cd_loader's .sbss, 0x800B7A30-0x800B7A6C: its statics, in this order, as
   in the boot module's twin. The volatile ones are the loader's state that
   its interrupt-driven callbacks update. */
static volatile int cdld_mode;
static volatile int cdld_stage;
static volatile int cdld_error;
static volatile int cdld_remaining;
static int cdld_start_sector;
static volatile int cdld_frames;
static volatile int cdld_ready_count;
static volatile int cdld_ready_result0;
static volatile int cdld_ready_result1;
static volatile int cdld_read_state; // name: cdld_started (likely: confirming that status bit 0x20 of the CdReady result marks the stream's data arriving)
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
int *filetab_count;

/* cd_loader's .sdata, 0x800B71AC-0x800B71B0. */
volatile unsigned short cdvol_mono = 0;

/* cd_loader's uninitialised data: commons, which the linker places. */
int *filetab_entries;

/* Points the file tables (counts, then entry arrays, of ACE2.DAT and
   ACE2.STH) at p; start-up passes the tables the boot module read. */
void filetab_set(int *p) {
    filetab_count = p;
    filetab_entries = p + 3;
}

/* Finds the three files a1..a3 with CdSearchFile, reads the tables of the
   first two into base, points the file tables at them and turns each entry's
   sector offset into a disc position. Returns the address after the tables. */
int filetab_read(int base, int a1, int a2, int a3)
{
    int buf[8];
    char tmp[24];
    char rbuf[16];
    char *cp;
    int *p;
    int *q;
    int idx;
    int i;
    int off;
    char *s3p;
    int s3r;
    int v;
    int n;
    int ret;
    int *arr;
    int cnt;
    int *pp;
    int k;
    int tA, tB, z;

    cp = (char *)(base + 0x18);
    p = buf;
    q = p;
    filetab_count = (int *)base;
    filetab_entries = (int *)(base + 0xC);
    buf[0] = a1;
    buf[1] = a2;
    buf[2] = a3;

top1:
    ret = (int)CdSearchFile(tmp, (unsigned char *)*p);
    switch (ret) {
    case -1:
        puts("SearchFalut");
        goto cont1; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; documented goto-closed loop around a switch on a call (frontend.md switch-on-call), not tried) */
    case 0:
        printf("File not found %s\n", *p);
        SystemError(0x43, 2);
        ChangeTh(0);
        exit(0);
    }
    *(struct S4 *)((char *)p + 0x10) = *(struct S4 *)tmp;
    p++;
cont1:
    if ((int)p < (int)q + 12)
        goto top1;

    idx = 1;
    s3p = (char *)(buf + 4);
    i = 0;
    do {
        off = i;
        while (CdControlB(2, (unsigned char *)(s3p + off), 0) == 0)
            puts("CdlSetloc Falut");
        while (CdRead(idx, (int)cp, 0x80) == 0)
            puts("CdRead Falut");
        if (CdReadSync(0, 0) != 0) {
            puts("Read Error .. retry");
            continue;
        }
        v = *(int *)(cp + 4);
        n = (((unsigned)v << 3) >> 11) + 1;
        if (idx < n) {
            idx = n;
        } else {
            tA = (int)filetab_count;
            tB = (int)filetab_entries;
            *(int *)(i + tA) = v;
            *(int *)(i + tB) = (int)(cp + 8);
            i += 4;
            cp += (*(int *)(cp + 4) << 3) + 8;
        }
    } while (i < 8);

    tA = (int)filetab_count;
    tB = (int)filetab_entries;
    *(int *)(tA + 8) = 0;
    z = *(int *)(cp + 8);
    idx = 0;
    *(int *)(tB + 8) = z;

    do {
        cnt = *(int *)(idx + (int)filetab_count);
        if (idx != 0)
            s3r = CdPosToInt((unsigned char *)(buf + 6));
        else
            s3r = CdPosToInt((unsigned char *)(buf + 4));
        i = 0;
        arr = *(int **)(idx + (int)filetab_entries);
        if (cnt > 0) {
            pp = arr + 1;
            do {
                k = *pp;
                CdIntToPos(k + s3r, (unsigned char *)rbuf);
                *pp = *(int *)rbuf;
                i++;
                pp += 2;
            } while (i < cnt);
        }
        idx += 4;
    } while (idx < 8);

    return (int)cp;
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
    VSyncCallback((int) cdld_vsync);
}

/* Disc-error recovery step, on the CdSync status a and result p: stage 0
   sends CdlNop while status bit 0x10 is set, else command 0x13 (GetTN);
   stage 1 returns 1 once that completes, or goes back on a disk error. */
// name: cdld_disc_check_step (likely: the drive loops in stage 0 while the lid is open and returns 1 once it is closed)
int cdld_recover_step(int a, unsigned char *p) {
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

/* The CdReadyCallback of a data read: copies each sector to cdld_dest.
   Counts a call in cdld_ready_count. For argument 1 it reads three bytes, checks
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
        CdGetSector((int) buf, 3);
        r = CdPosToInt((unsigned char *)((int) buf));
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
void cdld_read_step(void) {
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
void cdld_stream_step(void) {
    unsigned char arg;
    switch (cdld_stage) {
    case 1:
        CdControlF(0xD, (unsigned char *)&cdld_filter.file);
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
            cdld_read_step();
            break;
        case 1:
            cdld_stream_step();
            break;
        case 2:
            break;
        }
    }
}

/* The VSyncCallback: disc-error recovery every 8 frames, else records
   CdReady, runs the request scheduler and handles timeouts and the stream's
   frame budget. */
void cdld_vsync(void) {
    int s[2];

    s[0] = 0;
    s[1] = 0;
    if (cdld_error & 1) {
        cdld_frames = cdld_frames + 1;
        *(volatile int *)&cdld_frames; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        if ((cdld_frames & 7) == 0) {
            if (cdld_recover_step(CdSync(1, (int)s), (unsigned char *)s)) {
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
                    *(volatile int *)&cdld_remaining; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
                } else {
                    cdvol_mute(1);
                    CdControlF(9, 0);
                    cdld_read_state = 0;
                }
            } else {
                cdld_frames = cdld_frames + 1;
                if (cdld_frames >= NTSC_PAL(0xB5, 0x97)) {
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

/* Starts the CD read request p (file entry, mode, destination) when the
   reader is idle: records the length in sectors (mode 0) or as a byte count
   scaled by 48/15 with the entry type (mode 1), copies the request to
   cdld_request, installs cdld_sync_cb as the sync callback and sends CdlSetloc
   with the entry's position. Returns 1 if started, 0 if busy. Same as the
   boot module's cdld_start without the 50/60 scaling, which Europe's has. */
int cdld_start(CdldRequest *q)
{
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
    cdld_start_sector = CdPosToInt((unsigned char *)&pos);
    CdSyncCallback((int)cdld_sync_cb);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

/* The count cdld_start would set for request p: sectors (mode 0) or frames
   (mode 1, Europe's scaled by 50/60); -1 for any other mode. */
int cdld_request_count(CdldRequest *p) {
    int r = -1;

    switch (p->mode) { /* FAKE(expr): the entry word is read as int here (signed divide), unlike cdld_start */
    case 0:
        r = ((unsigned int)((*(int *)p->entry & 0xFFFFFFF) * 4) - 1) / 2048 + 1;
        break;
    case 1:
        r = (*(int *)p->entry & 0xFFFFFFF) * 48 / 15;
#ifdef REGION_PAL
        r = r * 50 / 60;
#endif
        break;
    }
    return r;
}

/* Stops the running request: at its last stage it drops the callbacks (or
   mutes a stream), sends CdlPause and goes idle. Returns 1 when idle or
   stopped, 0 otherwise. */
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

/* Switches a running stream to the channel of request r: copies it to
   cdld_request, moves to stage 4 and sends Setfilter (13) with bits 28-30 of
   the entry's first word as the channel. Returns 0 when the hardware status is not 2 or the stage is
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
            CdControlF(13, (unsigned char *)&cdld_filter.file);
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

/* Clamps the level to 0..0x1000, stores it in cdvol_level and passes it to
   CdMix scaled to 0..255 (both channels, or left and right only when
   cdvol_mono is not 1). The boot module's cdvol_set is the same. */
void cdvol_set(short track)
{
    unsigned char d[4];
    short v;

    if (track < 0) {
        track = 0;
    } else if (track > 0x1000) {
        track = 0x1000;
    }
    cdvol_level = track;
    if ((short)cdvol_mono == 1) {
        short n = track * 255 / 0x2000;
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
        short n = track * 255 / 0x1000;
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

/* Moves the value in cdvol_level towards a by at most b; returns 1 once it
   is reached. */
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

/* Non-zero a: CdMix all zero and the SPU's CD input off; zero: reapplies
   the stored level and turns the CD input back on. */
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

/* Sets the level a stream starts at (cdld_start copies it to cdvol_level),
   clamped to 0x1000; a negative one is taken as the maximum too. */
void cdvol_set_start(short level) {
    if (level > 0x1000) {
        level = 0x1000;
    }
    if (level < 0) {
        level = 0x1000;
    }
    cdvol_start_level = level;
}
