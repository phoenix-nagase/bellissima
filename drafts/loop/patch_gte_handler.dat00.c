/* z-ai/glm-5.3-flash, round 1 of 8: size differs: retail 44, built 48 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Handwritten function: this stub manipulates $k0, $at, $v0, $v1 and $ra
   directly (exception-handler dispatch through the table at 0x100), which
   cannot be expressed in portable C. Best-effort C reproduction follows. */
void patch_gte_handler(void)
{
    volatile u32 *k0;

    k0 = (volatile u32 *)(*(volatile u32 *)0x108);  /* FAKE(expr): volatile accesses stand in for the $k0 handler loads (hand-written) */
    k0 = (volatile u32 *)*k0;
    k0 = (volatile u32 *)((u32)k0 + 8);
    k0[1] = 0;              /* $at */
    k0[2] = 0;              /* $v0 */
    k0[3] = 0;              /* $v1 */
    *(volatile u32 *)((u32)k0 + 0x7C) = 0;  /* FAKE(expr): volatile store stands in for the $ra slot write (hand-written) */
}
