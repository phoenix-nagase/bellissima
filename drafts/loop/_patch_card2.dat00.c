/* z-ai/glm-5.3-flash, round 5 of 8: 25 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void patch_card2_hook(void);
extern void FlushCache(void);
extern unsigned int patch_card_saved_ra;

void _patch_card2(void)
{
    volatile int *dst;
    int *src;
    int *end;
    int tmp;
    int old;

    patch_card_saved_ra = patch_card_saved_ra; /* placeholder: $ra save is not expressible in C */

    src = (int *)&patch_card2_hook;
    end = (int *)((char *)&patch_card2_hook + 0x14);
    dst = (volatile int *)*(int **)(((int (*)(int))0xB0)(0x57) + 0x16C);  /* FAKE(expr): volatile pointer to the BIOS patch target (hand-written) */
    do {
        tmp = *dst;
        old = *src;
        *src = tmp;
        src++;
        *dst = old;
        dst++;
    } while (src != end);
    FlushCache();
}
