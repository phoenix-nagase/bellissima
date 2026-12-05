/* deepseek/deepseek-v4.1-flash, round 1 of 8: size differs: retail 408, built 376 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int D_800B0A50[];

void RotMatrixX(int a, Blk32 *m)
{
    short *p;
    int c, s;
    int v;
    short a0, a1, a2, b0, b1, b2;

    p = (short *)m;

    if (a >= 0) {
        v = D_800B0A50[a & 0xFFF];
        s = (short)v;
        c = v >> 16;
    } else {
        a = -a;
        if (a < 0)
            ;
        a &= 0xFFF;
        v = D_800B0A50[a];
        s = -(short)v;
        c = v >> 16;
    }

    a0 = p[3];
    b0 = p[6];
    a1 = p[4];
    b1 = p[7];
    a2 = p[5];
    b2 = p[8];

    p[3] = (c * a0 - s * b0) >> 12;
    p[4] = (c * a1 - s * b1) >> 12;
    p[5] = (c * a2 - s * b2) >> 12;
    p[6] = (s * a0 + c * b0) >> 12;
    p[7] = (s * a1 + c * b1) >> 12;
    p[8] = (s * a2 + c * b2) >> 12;

    return m;
}
