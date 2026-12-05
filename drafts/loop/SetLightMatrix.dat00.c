/* z-ai/glm-5.3-flash, round 6 of 7: size differs: retail 48, built 28 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* This function is handwritten assembly: it uses ctc2 (move to GTE control
   register), an instruction the C compiler cannot emit from any C source
   construct, and inline assembly is rejected by the tooling. No byte-exact
   C-only formulation exists. The closest C is a plain register load/store
   sequence, which will not match the ctc2 instructions. */
void SetLightMatrix(int *a0)
{
    volatile int *p = (volatile int *)a0;  /* FAKE(expr): volatile reads stand in for the ctc2 loads (hand-written) */
    int r0 = p[0];
    int r1 = p[1];
    int r2 = p[2];
    int r3 = p[3];
    int r4 = p[4];
    /* ctc2 $t0..$t4, $8..$12 cannot be generated from C. */
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4;
}
