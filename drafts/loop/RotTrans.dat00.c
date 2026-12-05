/* z-ai/glm-5.3-flash, round 2 of 8: size differs: retail 40, built 8 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten GTE function: the target body consists entirely of coprocessor 2
   instructions (lwc2/mvmva/swc2/cfc2) which cannot be emitted from portable C
   and no GTE macros are in scope. This is a placeholder; the function must be
   matched by hand. */
void RotTrans(short *v, int *m, int *out)
{
    (void)v; (void)m; (void)out;
}
