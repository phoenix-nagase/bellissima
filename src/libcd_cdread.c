#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int CdSyncCallback(int value);
extern int CdReadyCallback(int value);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern int VSync(int a);
extern int cd_read_retry(int);
extern unsigned char CdStatus(void);
extern int CdControlB(int, int, int);
extern int CdReady(int mode, unsigned char *result);
extern void puts(char *s);
extern char str_cdread_shell_open[];
extern char str_cdread_retry[];
extern int CdControlF(unsigned char com, unsigned char *param);
extern void CdFlush(void);
extern int CdMode(void);
extern unsigned char *CdLastPos(void);
extern int CdPosToInt(unsigned char *p);
extern int CdGetSector(void *madr, int size);
extern char str_cdread_sector_error[];

/* libcd_cdread's .data, 0x801DD2D4-0x801DD304. */
int cd_read_callback = 0;
/* CdRead's state. */
CdReadState cd_read_state = { 0 };

/* CdRead's data-ready callback: copies each sector to the buffer, checks
   the sector number when headers are read, restarts the read on an error
   and, when done or timed out, restores the callbacks and reports. */
void cb_read(unsigned char intr, unsigned char *result)
{
    int p[3];

    if (intr == 1) {
        if (cd_read_state.remain > 0) {
            if (cd_read_state.sectsize == 0x200) {
                CdGetSector(p, 3);
                if (CdPosToInt((unsigned char *)p) != cd_read_state.pos) {
                    puts(str_cdread_sector_error);
                    cd_read_state.remain = -1;
                }
            }
            CdGetSector((void *)cd_read_state.buf, cd_read_state.sectsize);
            cd_read_state.buf += cd_read_state.sectsize * 4;
            --cd_read_state.remain;
            ++cd_read_state.pos;
        }
    } else {
        cd_read_state.remain = -1;
    }
    cd_read_state.ltime = VSync(-1);
    if (cd_read_state.remain < 0)
        cd_read_retry(1);
    if (VSync(-1) > cd_read_state.start + 1200)
        cd_read_state.remain = -1;
    if (cd_read_state.remain == 0 || VSync(-1) > cd_read_state.start + 1200) {
        CdSyncCallback(cd_read_state.oldsync);
        CdReadyCallback(cd_read_state.oldready);
        CdControl(9, 0, 0);
        if (cd_read_callback)
            ((void (*)(int, unsigned char *))cd_read_callback)(cd_read_state.remain == 0 ? 2 : 5, result);
    }
}

/* Starts (or restarts) the read CdRead set up: recovers from a seek error,
   re-seeks to the last position when retrying, sets the drive mode if it
   changed, installs cb_read and issues ReadN. Returns the sectors left, or
   -1. The mode byte is read through its address, as retail's la + lw. */
int cd_read_retry(int mode)
{
    unsigned char param[4];
    unsigned char m;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(str_cdread_shell_open);
        CdControlF(1, 0);
        cd_read_state.start = VSync(-1);
        cd_read_state.remain = -1;
        return cd_read_state.remain;
    }
    if (mode) {
        puts(str_cdread_retry);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            cd_read_state.remain = -1;
            return cd_read_state.remain;
        }
    }
    CdFlush();
    m = cd_read_state.mode;
    param[0] = m;
    if (m != CdMode() || mode) {
        if (CdControl(14, param, 0) == 0) {
            cd_read_state.remain = -1;
            return cd_read_state.remain;
        }
    }
    cd_read_state.pos = CdPosToInt(CdLastPos());
    CdReadyCallback((int)cb_read);
    cd_read_state.buf = cd_read_state.addr;
    CdControlF(6, 0);
    cd_read_state.remain = cd_read_state.nsector;
    cd_read_state.ltime = VSync(-1);
    return cd_read_state.remain;
}

/* Stops a CdRead: no sectors left, the callbacks it replaced restored, and Pause sent. */
void CdReadBreak(void) {
    cd_read_state.remain = 0;
    CdSyncCallback(cd_read_state.oldsync);
    CdReadyCallback(cd_read_state.oldready);
    CdControl(9, 0, 0);
}

/* Stores the CD mode c and derives the timing word from its speed bits, records a and b, and reads the clocks; returns whether cd_read_retry reports success. */
int CdRead(int a, int b, int c) {
    int m;
    cd_read_state.mode = c;
    m = cd_read_state.mode & 0x30;
    switch (m) {
    case 0:
        cd_read_state.sectsize = 0x200;
        break;
    case 0x20:
        cd_read_state.sectsize = 0x249;
        break;
    default:
        cd_read_state.sectsize = 0x246;
        break;
    }
    cd_read_state.mode |= 0x20;
    cd_read_state.addr = b;
    cd_read_state.nsector = a;
    cd_read_state.oldsync = CdSyncCallback(0);
    cd_read_state.oldready = CdReadyCallback(0);
    cd_read_state.start = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return cd_read_retry(0) > 0;
}

/* Polls until the CD state settles or times out (always once when a is nonzero); returns the result or -1. */
int CdReadSync(int a, int b) {
    int r;
    do {
        r = -1;
        if (VSync(-1) <= cd_read_state.start + 0x4B0) {
            if (cd_read_state.remain < 0 || VSync(-1) > cd_read_state.ltime + 0x3C) {
                cd_read_retry(1);
                r = cd_read_state.nsector;
            } else {
                r = cd_read_state.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
}

int CdReadCallback(int value) {
    int previous = cd_read_callback;

    cd_read_callback = value;
    return previous;
}
