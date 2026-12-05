/* moonshotai/kimi-k3.1-pro, round 3 of 5: size differs: retail 60, built 32 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

extern void longjmp(void *env, int val);

void longjmp(void **a0, int a1)
{
    longjmp(a0, a1);
}
