/* deepseek/deepseek-v4.1-flash, round 5 of 7: 28 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int CdSyncCallback(int);
extern int CdReadyCallback(int);
extern int CdControl(int, int, int);
extern int VSync(int);
extern unsigned char CdStatus(void);
extern void puts(unsigned char *);
extern int CdControlF(int, int);
extern int CdPosToInt(int);
extern int cb_read(int, int);
extern unsigned char CdMode(void);
extern unsigned char *CdLastPos(void);
extern void CdFlush(void);
extern char str_cdread_shell_open[];
extern char str_cdread_retry[];

int cd_read_retry(int arg0)
{
    int mode;
    int t;
    unsigned char c;

    mode = arg0;
    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if (!(VSync(-1) & 0x3F))
            puts((unsigned char *)str_cdread_shell_open);
        CdControlF(1, 0);
        D_801DD2F4 = VSync(-1);
        D_801DD2EC = -1;
        return D_801DD2EC;
    }
    if (mode != 0) {
        puts((unsigned char *)str_cdread_retry);
        CdControl(9, 0, 0);
        if (!CdControl(2, (int)CdLastPos(), 0)) {
            D_801DD2EC = -1;
            return D_801DD2EC;
        }
    }
    CdFlush();
    t = ((volatile int *)&D_801DD2E4)[0];  /* FAKE(expr): volatile cast on the read; purpose unknown */
    c = t;
    if ((t & 0xFF) != CdMode() || mode != 0) {
        if (!CdControl(0xE, (int)&c, 0)) {
            D_801DD2EC = -1;
            return D_801DD2EC;
        }
    }
    D_801DD2F8 = CdPosToInt((int)CdLastPos());
    CdReadyCallback((int)cb_read);
    D_801DD2E0 = D_801DD2DC;
    CdControlF(6, 0);
    D_801DD2EC = cd_read_state[0];
    D_801DD2F0 = VSync(-1);
    return D_801DD2EC;
}
