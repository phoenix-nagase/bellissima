/* z-ai/glm-5.3-flash, round 3 of 8: size differs: retail 24, built 28 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function. The ctc2 instructions cannot be produced by this
   compiler from plain C; the shifts below are the only C-expressible part. */
void SetGeomOffset(int a, int b)
{
    a = a << 16;
    b = b << 16;
    *(volatile int *)0 = a;  /* FAKE(expr): volatile store stands in for ctc2 $a0, $24 (hand-written) */
    *(volatile int *)0 = b;  /* FAKE(expr): volatile store stands in for ctc2 $a1, $25 (hand-written) */
}
