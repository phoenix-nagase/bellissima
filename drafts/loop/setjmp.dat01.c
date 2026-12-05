/* deepseek/deepseek-v4.1-flash-1017, round 4 of 8: 13 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

int setjmp(int *a0)
{
    a0[0] = (int)__builtin_return_address(0);
    a0[11] = (int)__builtin_frame_address(0);
    a0[1] = (int)__builtin_frame_address(0);
    a0[2] = (int)__builtin_frame_address(0);
    a0[3] = 0;
    a0[4] = 0;
    a0[5] = 0;
    a0[6] = 0;
    a0[7] = 0;
    a0[8] = 0;
    a0[9] = 0;
    a0[10] = 0;
    return 0;
}
