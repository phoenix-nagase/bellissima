#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "sdk_variables.h"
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
int CdStatus(void) {
    return CD_status.byte;
}

int CdMode(void) {
    return CD_mode;
}

int CdLastCom(void) {
    return CD_com;
}

CdlLOC *CdLastPos(void) {
    return (CdlLOC *)&CD_pos;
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

char *CdComstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return "none";
    }
    return CD_comstr[index];
}

char *CdIntstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return "none";
    }
    return CD_intstr[index];
}

/* Forwards both its arguments and the result: its callers pass two values
   and test what comes back. */
int CdSync(int a, u_char *b) {
    return CD_sync(a, (unsigned char *)b);
}

int CdReady(int mode, u_char *result) {
    return CD_ready(mode, result);
}

CdlCB CdSyncCallback(CdlCB value) {
    int previous = CD_cbsync;

    CD_cbsync = (int)value;
    return (CdlCB)previous;
}

CdlCB CdReadyCallback(CdlCB value) {
    int previous = CD_cbready;

    CD_cbready = (int)value;
    return (CdlCB)previous;
}

/* The command with its retries, expanded in each of the three callers:
   issues drive command com, with its position first when it takes one; up to
   four tries. Returns 0 once the command is accepted, -1 if every try
   failed. */
static inline int cd_cw(unsigned char com, unsigned char *param, unsigned char *result, int mode)
{
    int cnt;
    int old = CD_cbsync;

    for (cnt = 4; cnt--;) {
        CD_cbsync = 0;
        if (com != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param == 0 || cd_com_setloc_tbl[com] == 0 || CD_cw(2, param, result, 0) == 0) {
            CD_cbsync = old;
            if (CD_cw(com, param, result, mode) == 0)
                return 0;
        }
    }
    CD_cbsync = old;
    return -1;
}

/* Issues drive command com; returns 1 once it is accepted, 0 if every try
   failed. */
int CdControl(u_char com, u_char *param, u_char *result)
{
    return cd_cw(com, param, result, 0) == 0;
}

/* CdControl without a result buffer, not waiting for the command to be
   acknowledged. */
int CdControlF(u_char com, u_char *param)
{
    return cd_cw(com, param, 0, 1) == 0;
}

/* Issues drive command com and waits for it to complete; returns 1 on
   completion. */
int CdControlB(u_char com, u_char *param, u_char *result)
{
    if (cd_cw(com, param, result, 0))
        return 0;
    return CD_sync(0, result) == 2;
}

int CdMix(CdlATV *vol) {
    CD_vol((unsigned char *)vol);
    return 1;
}

int CdGetSector(void *madr, int size) {
    return CD_getsector((int)madr, size) == 0;
}

void (*CdDataCallback(void (*func)())) {
    DMACallback(3, (int)func);
    FELL_OFF(0);
}

int CdDataSync(int mode) {
    return CD_datasync(mode);
}

CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}

/* Converts a minute/second/frame position in BCD to a sector number, less
   the 150-sector lead-in. */
int CdPosToInt(CdlLOC *p) {
    return (BCD(p->minute) * 60 + BCD(p->second)) * 75 + BCD(p->sector) - 150;
}
