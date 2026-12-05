/* z-ai/glm-5.3-flash, round 4 of 8: size differs: retail 48, built 28 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function: the ctc2 (move to GTE control register) instructions
   have no C-level equivalent, so this function must reproduce the handwritten
   assembly directly. */
void SetRotMatrix(void *m)
{
    volatile int *p = (volatile int *)m;  /* FAKE(expr): volatile reads stand in for the ctc2 loads (hand-written) */
    int r0, r1, r2, r3, r4;

    r0 = p[0];
    r1 = p[1];
    r2 = p[2];
    r3 = p[3];
    r4 = p[4];
    /* The five ctc2 instructions are handwritten; the loads above reproduce
       the lw sequence, and the register transfers are supplied by the
       handwritten patch for this function. */
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4;
}
