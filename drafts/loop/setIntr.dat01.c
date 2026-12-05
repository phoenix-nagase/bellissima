/* deepseek/deepseek-v4.1-flash, round 1 of 8: size differs: retail 340, built 344 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

extern int intr_handlers[];
extern unsigned short intr_en_mask;
extern void ChangeClearPAD(int);
extern void ChangeClearRCnt(int, int);

int setIntr(int a0, int a1) {
    int s4;
    int s3;
    int z;

    s4 = intr_handlers[a0];
    if (a1 == s4)
        return s4;
    if (*(unsigned short *)(intr_handlers - 1) == 0)
        return s4;

    s3 = *intr_i_mask_reg;
    *intr_i_mask_reg = 0;

    if (a1 != 0) {
        intr_handlers[a0] = a1;
        s3 |= 1 << a0;
        *(unsigned short *)(intr_handlers + 11) |= 1 << a0;
    } else {
        intr_handlers[a0] = 0;
        s3 &= ~(1 << a0);
        intr_en_mask &= ~(1 << a0);
    }

    if (a0 == 0) {
        z = (a1 == 0);
        ChangeClearPAD(z);
        ChangeClearRCnt(3, z);
    }
    if (a0 == 4)
        ChangeClearRCnt(0, a1 == 0);
    if (a0 == 5)
        ChangeClearRCnt(1, a1 == 0);
    if (a0 == 6)
        ChangeClearRCnt(2, a1 == 0);

    *intr_i_mask_reg = s3;
    return s4;
}
