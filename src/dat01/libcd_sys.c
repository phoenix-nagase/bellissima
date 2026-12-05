#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* Binary to BCD, as in src/libcd_sys.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)
#define BCD(x) (((x) >> 4) * 10 + ((x) & 0xF))

/* libcd_sys's .data, 0x80180CC0-0x80180D40. */
int cd_com_setloc_tbl[32] = {
    0, 0, 0, 1, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0,
    0, 0, 0, 1, 0, 0, 0, 0,
};

/* Returns the drive status byte of the last command. */
unsigned char CdStatus(void) {
    return CD_status.byte;
}

int CdMode(void) {
    return CD_mode;
}

unsigned char CdLastCom(void) {
    return CD_com;
}

unsigned char *CdLastPos(void) {
    return &CD_pos;
}

int CdReset(int mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init())
        return 0;
    if (mode == 1 && CD_initvol())
        return 0;
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

int CdSetDebug(int value) {
    int previous = CD_debug;

    CD_debug = value;
    return previous;
}

char *CdComstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return str_cd_none;
    }
    return CD_comstr[index];
}

char *CdIntstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return str_cd_none;
    }
    return CD_intstr[index];
}

/* Forwards both its arguments and the result: its callers pass two values
   and test what comes back. */
int CdSync(int a, int b) {
    return CD_sync(a, (unsigned char *)b);
}

int CdReady(int mode, unsigned char *result) {
    return CD_ready(mode, result);
}

int CdSyncCallback(int value) {
    int previous = CD_cbsync;

    CD_cbsync = value;
    return previous;
}

int CdReadyCallback(int value) {
    int previous = CD_cbready;

    CD_cbready = value;
    return previous;
}

/* Issues drive command com, with its position first when it takes one; up
   to four tries. Returns 1 once the command is accepted, 0 if every try
   failed. */
int CdControl(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = CD_cbsync;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = cd_com_setloc_tbl;
        int *p = &tbl[c];

        ret = 0;
        CD_cbsync = 0;
        if (com != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; break with the exhaustion test at the loop head, or a cnt == -1 test after the loop, differ) */
    }
    CD_cbsync = old;
    ret = -1;
done:
    return ret + 1;
}

/* CdControl without a result buffer, not waiting for the command to be
   acknowledged. */
int CdControlF(unsigned char com, unsigned char *param)
{
    int cnt = 4;
    int old = CD_cbsync;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = cd_com_setloc_tbl;
        int *p = &tbl[c];

        ret = 0;
        CD_cbsync = 0;
        if (com != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, 0, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, 0, 1) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
    }
    CD_cbsync = old;
    ret = -1;
done:
    return ret + 1;
}

/* Issues drive command com, with its position first when it takes one, and
   waits for it to complete; up to four tries. Returns 1 on completion. */
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = CD_cbsync;
    int c = com;
    int ret;

    while (cnt--) {
        CD_cbsync = 0;
        if (c != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && cd_com_setloc_tbl[c] != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0) {
            ret = 0;
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
        }
    }
    CD_cbsync = old;
    ret = -1;
done:
    if (ret != 0)
        return 0;
    return CD_sync(0, (unsigned char *)((int)result)) == 2;
}

int CdMix(void) {
    CD_vol();
    return 1;
}

int CdGetSector(void) {
    return CD_getsector() == 0;
}

void CdDataCallback(int value) {
    DMACallback(3, value);
}

int CdDataSync(int mode) {
    return CD_datasync(mode);
}

unsigned char *CdIntToPos(int i, unsigned char *p) {
    i += 150;
    p[2] = itob(i % 75);
    i /= 75;
    p[1] = itob(i % 60);
    i /= 60;
    p[0] = itob(i);
    return p;
}

/* Converts a minute/second/frame position in BCD to a sector number, less
   the 150-sector lead-in. */
int CdPosToInt(unsigned char *p) {
    return (BCD(p[0]) * 60 + BCD(p[1])) * 75 + BCD(p[2]) - 150;
}
