/* z-ai/glm-5.3-flash, round 1 of 8: size differs: retail 16, built 8 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function: cannot be expressed in portable C.
 * Body is: addiu $a0, $zero, 0x1 ; syscall 0 ; jr $ra ; nop
 * (sets $a0 = 1 and issues syscall 0 directly). */
void EnterCriticalSection(void)
{
    /* handwritten */
}
