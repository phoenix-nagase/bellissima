/* deepseek/deepseek-v4.1-flash, round 4 of 7: size differs: retail 460, built 456 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

extern char str_cdread_shell_open[];
extern char str_cdread_retry[];

extern int D_80181068;
extern int D_80181078;
extern int D_80181080;

extern int CdMode(void);
extern unsigned char *CdLastPos(void);
extern void CdFlush(void);
extern void cb_read(void);

int cd_read_retry(int arg)
{
    char local;
    int tmp;
    int zero;

    CdSyncCallback(0);
    CdReadyCallback(0);

    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(str_cdread_shell_open);
        }
        CdControlF(1, 0);
        D_8018107C = VSync(-1);
        D_80181074 = -1;
        return D_80181074;
    }

    if (arg != 0) {
        puts(str_cdread_retry);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            D_80181074 = -1;
            return D_80181074;
        }
    }

    CdFlush();

    tmp = *(volatile int *)&D_8018106C;  /* FAKE(expr): volatile cast on the read; purpose unknown */
    local = (char)tmp;
    if ((unsigned char)tmp != CdMode() || arg != 0) {
        if (CdControl(0xE, &local, 0) == 0) {
            D_80181074 = -1;
            return D_80181074;
        }
    }

    D_80181080 = CdPosToInt(CdLastPos());
    CdReadyCallback((int)cb_read);
    zero = 0;
    D_80181068 = D_80181064;
    CdControlF(6, zero);
    D_80181074 = cd_read_state[0];
    D_80181078 = VSync(-1);
    return D_80181074;
}
