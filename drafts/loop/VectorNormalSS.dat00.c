/* z-ai/glm-5.3-flash, round 2 of 8: size differs: retail 48, built 88 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void vector_normal_core();  /* PROTO: hand-written libgte core shared by VectorNormal*; signature unknown */

void VectorNormalSS(short *src, short *dst)
{
    short a;
    short b;
    short c;

    a = src[0];
    b = src[1];
    c = src[2];
    vector_normal_core();
    dst[0] = a;
    dst[1] = b;
    dst[2] = c;
}
