/* z-ai/glm-5.3-flash, round 8 of 8: size differs: retail 48, built 72 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten GTE helper. The published declaration is void with two
   parameters, so the pass-through of $a2 into $v0 is kept as-is in the
   handwritten body and not expressed in the C signature. The gte helpers
   below are the psyq libgte inline-macro entry points, declared here since
   the psyq headers in scope do not pull them in. */
extern void gte_SetV0SV(SVECTOR *v);
extern void gteMVMVA(int sf, int mx, int v, int cv, int lm);
extern void gte_stSV(int *out);

void ApplyRotMatrix(SVECTOR *v, int *out)
{
    gte_SetV0SV(v);
    gteMVMVA(1, 0, 0, 3, 0);
    gte_stSV(out);
}
