/* deepseek/deepseek-v4.1-flash, round 7 of 8: 153 word(s) differ, plus 1 relocated word(s) */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int D_800B0A50[];

short *RotMatrixYXZ(short *a, short *m)
{
    int v;
    int t;
    int s1, n1, h1;
    int s2, h2;
    int s3, h3;
    int p, q;

    t = a[0];
    if (t >= 0) {
        v = D_800B0A50[t & 0xFFF];
        s1 = (short)v;
        n1 = -s1;
        h1 = v >> 16;
    } else {
        t = -t;
        if (t >= 0)
            v = D_800B0A50[t & 0xFFF];
        n1 = (short)v;
        s1 = -n1;
        h1 = v >> 16;
    }

    t = a[1];
    if (t >= 0) {
        v = D_800B0A50[t & 0xFFF];
        s2 = (short)v;
        h2 = v >> 16;
    } else {
        t = -t;
        if (t >= 0)
            v = D_800B0A50[t & 0xFFF];
        s2 = -((short)v);
        h2 = v >> 16;
    }

    t = a[2];
    if (t >= 0) {
        v = D_800B0A50[t & 0xFFF];
        s3 = (short)v;
        h3 = v >> 16;
    } else {
        t = -t;
        if (t >= 0)
            v = D_800B0A50[t & 0xFFF];
        s3 = -((short)v);
        h3 = v >> 16;
    }

    m[5] = n1;
    m[2] = (int)((unsigned)s2 * h1) >> 12;
    m[8] = (int)((unsigned)h2 * h1) >> 12;
    m[3] = (int)((unsigned)s3 * h1) >> 12;
    m[4] = (int)((unsigned)h3 * h1) >> 12;

    p = (int)((unsigned)s2 * s1) >> 12;
    m[0] = ((int)((unsigned)h2 * h3) >> 12) + ((int)((unsigned)p * s3) >> 12);
    m[1] = -((int)((unsigned)h2 * s3) >> 12) + ((int)((unsigned)p * h3) >> 12);

    q = (int)((unsigned)h2 * s1) >> 12;
    m[7] = ((int)((unsigned)s2 * s3) >> 12) + ((int)((unsigned)q * h3) >> 12);
    m[6] = -((int)((unsigned)s2 * h3) >> 12) + ((int)((unsigned)q * s3) >> 12);

    return m;
}
