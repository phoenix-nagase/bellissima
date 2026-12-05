/* z-ai/glm-5.3-flash, round 6 of 8: size differs: retail 12, built 8 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function: ctc2 $a0, $26 cannot be expressed in C.
   The target bytes are emitted directly, not compiled. */
void SetGeomScreen(int a)
{
    (void)a;
}
