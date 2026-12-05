/* z-ai/glm-5.3-flash, round 7 of 8: size differs: retail 36, built 0 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function (GTE nclip stub): the bytes are supplied by the
   assembler, so only the declaration is emitted here. */
int NormalClip(int a0, int a1, int a2);
