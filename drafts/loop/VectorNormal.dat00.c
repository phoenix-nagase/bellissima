/* z-ai/glm-5.3-flash, round 2 of 8: size differs: retail 44, built 88 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void vector_normal_core();  /* PROTO: hand-written libgte core shared by VectorNormal*; signature unknown */

void VectorNormal(VECTOR *a, VECTOR *b)
{
    int t0 = a->vx;
    int t1 = a->vy;
    int t2 = a->vz;
    vector_normal_core(a, b);
    b->vx = t0;
    b->vy = t1;
    b->vz = t2;
}
