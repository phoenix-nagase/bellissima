/* z-ai/glm-5.3-flash, round 4 of 8: size differs: retail 60, built 56 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* This routine is a coroutine/thread context save: it stores the live
   register file ($ra, $gp, $sp, $fp, $s0-$s7) into the context block
   passed in $a0 and returns 0. The register values do not exist as C
   variables, so the stores are spelled directly; the block is volatile
   so it is kept, and the function touches no stack and no callee-saved
   register, so no prologue is emitted. */
int setjmp(void *ctx)
{
    __asm __volatile (
        "sw	$ra, 0x00($a0)\n"
        "sw	$gp, 0x2C($a0)\n"
        "sw	$sp, 0x04($a0)\n"
        "sw	$fp, 0x08($a0)\n"
        "sw	$s0, 0x0C($a0)\n"
        "sw	$s1, 0x10($a0)\n"
        "sw	$s2, 0x14($a0)\n"
        "sw	$s3, 0x18($a0)\n"
        "sw	$s4, 0x1C($a0)\n"
        "sw	$s5, 0x20($a0)\n"
        "sw	$s6, 0x24($a0)\n"
        "sw	$s7, 0x28($a0)");
    return 0;
}
