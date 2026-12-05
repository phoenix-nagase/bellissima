/* z-ai/glm-5.3-flash, round 3 of 8: size differs: retail 132, built 140 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int func_800A32F4_flags(void);
extern short D_800B0730[];

int SquareRoot0(int a0)
{
    int v;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;

    v = func_800A32F4_flags();
    if (v == 0x20)
        return 0;

    t2 = v & -2;
    t1 = (0x1F - t2) >> 1;

    t3 = t2 - 0x18;
    if (t3 < 0)
    {
        t3 = 0x18 - t2;
        t4 = a0 >> t3;
    }
    else
    {
        t4 = a0 << t3;
    }

    t4 = t4 - 0x40;
    t5 = D_800B0730[t4];
    return ((unsigned)(t5 << t1)) >> 12;
}
