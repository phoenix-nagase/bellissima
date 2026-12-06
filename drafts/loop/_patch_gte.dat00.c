/* z-ai/glm-5.3-flash, round 5 of 8: size differs: retail 104, built 120 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern u32 patch_gte_saved_ra;
extern char D_800A4AAC[];
extern void FlushCache(void);
extern void ExitCriticalSection(void);

void _patch_gte(void)
{
    int *src;
    int *dst;
    int *p;

    patch_gte_saved_ra = (u32)__builtin_return_address(0);
    EnterCriticalSection();
    p = (int *)((int (*)(void))0xB0)();
    dst = (int *)p[6];
    src = (int *)D_800A4AAC;
    while (src != (int *)CdInit) {
        *dst++ = *src++;
    }
    FlushCache();
    ExitCriticalSection();
}
