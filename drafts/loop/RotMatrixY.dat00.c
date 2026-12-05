/* deepseek/deepseek-v4.1-flash, round 5 of 8: size differs: retail 408, built 412 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int D_800B0A50[];

void RotMatrixY(int a, Blk32 *m)
{
    int v;
    int s;
    int c;
    unsigned m0, m1, m2, m6, m7, m8;
    int d;
    Blk32 *ret;

    ret = m;

    if (a < 0) {
        a = -a;
        if (a < 0)
            a = -a;
        v = D_800B0A50[a & 0xFFF];
        s = (short)v;
        c = v >> 16;
    } else {
        v = D_800B0A50[a & 0xFFF];
        s = -((short)v);
        c = v >> 16;
    }

    m0 = ((short *)m)[0];
    m6 = ((short *)m)[6];
    m1 = ((short *)m)[1];
    m7 = ((short *)m)[7];
    m2 = ((short *)m)[2];
    m8 = ((short *)m)[8];

    d = c * m0 - s * m6;
    ((short *)m)[0] = d >> 12;
    d = c * m1 - s * m7;
    ((short *)m)[1] = d >> 12;
    d = c * m2 - s * m8;
    ((short *)m)[2] = d >> 12;
    d = s * m0 + c * m6;
    ((short *)m)[6] = d >> 12;
    d = s * m1 + c * m7;
    ((short *)m)[7] = d >> 12;
    d = s * m2 + c * m8;
    ((short *)m)[8] = d >> 12;
}
