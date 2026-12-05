/* deepseek/deepseek-v4.1-flash, round 3 of 8: size differs: retail 340, built 344 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern char D_800B563C[];
extern unsigned short D_800B5668;
extern void ChangeClearRCnt(int, int);

int setIntr(int arg0, int arg1)
{
    int old;
    int state;
    int bit;

    old = ((int *)D_800B563C)[arg0];
    if (arg1 == old)
        return old;
    if (*(unsigned short *)(D_800B563C - 4) == 0)
        return old;

    state = *intr_i_mask_reg & 0xFFFF;
    *intr_i_mask_reg = 0;

    if (arg1 != 0) {
        bit = 1 << arg0;
        ((int *)D_800B563C)[arg0] = arg1;
        state |= bit;
        *(unsigned short *)(D_800B563C + 0x2C) |= bit;
    } else {
        bit = ~(1 << arg0);
        ((int *)D_800B563C)[arg0] = 0;
        state &= bit;
        D_800B5668 &= bit;
    }

    if (arg0 == 0) {
        int z = (arg1 == 0);
        ChangeClearPAD(z);
        ChangeClearRCnt(3, z);
    }
    if (arg0 == 4)
        ChangeClearRCnt(0, arg1 == 0);
    if (arg0 == 5)
        ChangeClearRCnt(1, arg1 == 0);
    if (arg0 == 6)
        ChangeClearRCnt(2, arg1 == 0);

    *intr_i_mask_reg = state;
    return old;
}
