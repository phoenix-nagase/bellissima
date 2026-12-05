/* z-ai/glm-5.3-flash, round 6 of 8: 65 word(s) differ, plus 2 relocated word(s) */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int D_801DD32C[];
extern void ChangeClearPAD(int);
extern void ChangeClearRCnt(int, int);

int setIntr(int slot, int val)
{
    int *p;
    int old;
    unsigned short cur;
    int mask;

    p = &D_801DD32C[slot];
    old = *p;
    if (val == old)
        return old;
    if (*(unsigned short *)((char *)D_801DD32C - 4) == 0)
        return old;

    cur = *intr_i_mask_reg;
    *intr_i_mask_reg = 0;

    if (val != 0)
    {
        *p = val;
        mask = 1 << slot;
        cur = cur | mask;
        *(unsigned short *)((char *)D_801DD32C + 0x2C) =
            *(unsigned short *)((char *)D_801DD32C + 0x2C) | mask;
    }
    else
    {
        *p = 0;
        mask = 1 << slot;
        cur = cur & ~mask;
        D_801DD358 = D_801DD358 & ~mask;
    }

    if (slot == 0)
    {
        ChangeClearPAD(val == 0);
        ChangeClearRCnt(3, val == 0);
    }
    if (slot == 4)
        ChangeClearRCnt(0, val == 0);
    if (slot == 5)
        ChangeClearRCnt(1, val == 0);
    if (slot == 6)
        ChangeClearRCnt(2, val == 0);

    *intr_i_mask_reg = cur;
    return old;
}
