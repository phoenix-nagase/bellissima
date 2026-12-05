/* deepseek/deepseek-v4.1-flash, round 4 of 8: size differs: retail 652, built 640 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int D_800B0A50[];

void RotMatrix(void *rot, void *m)
{
    short *r = (short *)rot;
    short *mat = (short *)m;
    int x, y, z;
    int sx, cx, sy, cy, sz, cz;
    int idx, v;

    x = r[0];
    idx = x & 0xFFF;
    if (x >= 0) {
        v = D_800B0A50[idx];
        sx = (short)v;
        cx = v >> 16;
    } else {
        idx = (-x) & 0xFFF;
        v = D_800B0A50[idx];
        sx = -(short)v;
        cx = v >> 16;
    }

    y = r[1];
    idx = y & 0xFFF;
    if (y >= 0) {
        v = D_800B0A50[idx];
        sy = (short)v;
        cy = v >> 16;
    } else {
        idx = (-y) & 0xFFF;
        v = D_800B0A50[idx];
        sy = -(short)v;
        cy = v >> 16;
    }

    z = r[2];
    idx = z & 0xFFF;
    if (z >= 0) {
        v = D_800B0A50[idx];
        sz = (short)v;
        cz = v >> 16;
    } else {
        idx = (-z) & 0xFFF;
        v = D_800B0A50[idx];
        sz = -(short)v;
        cz = v >> 16;
    }

    mat[0] = (cz * cy) >> 12;
    mat[1] = -(sz * cy) >> 12;
    mat[2] = sy;
    mat[3] = (sz * cx >> 12) - (((cz * -sy) >> 12) * sx >> 12);
    mat[4] = (cz * cx >> 12) + (((sz * -sy) >> 12) * sx >> 12);
    mat[5] = -(cy * sx) >> 12;
    mat[6] = (sz * sx >> 12) + (((cz * -sy) >> 12) * cx >> 12);
    mat[7] = (cz * sx >> 12) - (((sz * -sy) >> 12) * cx >> 12);
    mat[8] = (cy * cx) >> 12;
}
