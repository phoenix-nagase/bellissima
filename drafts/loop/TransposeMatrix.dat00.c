/* moonshotai/kimi-k3.1-pro, round 2 of 5: 18 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

short *TransposeMatrix(short *src, short *dst)
{
    int a, b, c;

    a = src[0];
    dst[0] = a;
    b = src[3];
    a = src[6];
    dst[1] = b;
    c = src[1];
    dst[2] = a;
    b = src[4];
    dst[3] = c;
    a = src[7];
    dst[4] = b;
    c = src[2];
    dst[5] = a;
    b = src[5];
    dst[6] = c;
    a = src[8];
    dst[7] = b;
    dst[8] = a;
    return dst;
}
