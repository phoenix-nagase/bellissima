/* deepseek/deepseek-v4.1-flash, round 4 of 8: size differs: retail 20, built 48 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void func_800A3464(volatile int *, int, int, int);  /* PROTO: hand-written libgte core; volatile parameter stands in for the vector load */

void VectorNormalS(volatile int *p, int a1, int a2) {  /* FAKE(expr): volatile parameter stands in for the vector load (hand-written) */
    int t0 = p[0];  /* FAKE(dead): stands in for the load into $t0 of the hand-written code; never read */
    int t1 = p[1];
    int t2 = p[2];  /* FAKE(dead): stands in for the load into $t2 of the hand-written code; never read */

    func_800A3464(p, a1, a2, (int)__builtin_return_address(0));
}
