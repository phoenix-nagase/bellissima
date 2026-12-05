/* z-ai/glm-5.3-flash, round 5 of 8: size differs: retail 408, built 376 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int D_800B0A50[4096];

void RotMatrixZ(int a, Blk32 *m)
{
    short *p;
    int v, s, c;
    short x0, y0, x1, y1, x2, y2;

    p = (short *)m;
    if (a >= 0) {
        v = D_800B0A50[a & 0xFFF];
        s = (short)v;
        c = v >> 16;
    } else {
        v = D_800B0A50[-a & 0xFFF];
        s = -(short)v;
        c = v >> 16;
    }
    x0 = p[0];
    y0 = p[3];
    x1 = p[1];
    y1 = p[4];
    x2 = p[2];
    y2 = p[5];
    p[0] = (c * x0 - s * y0) >> 12;
    p[1] = (c * x1 - s * y1) >> 12;
    p[2] = (c * x2 - s * y2) >> 12;
    p[3] = (s * x0 + c * y0) >> 12;
    p[4] = (s * x1 + c * y1) >> 12;
    p[5] = (s * x2 + c * y2) >> 12;
}
