/* deepseek/deepseek-v4.1-flash, round 6 of 8: 6 word(s) differ, plus 8 relocated word(s) */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern u32 exit_card_saved_ra;
extern u32 D_8009F380[];
extern u32 D_8009F38C[];
extern void FlushCache(void);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);

register u32 t2 __asm("$10");
register u32 t1 __asm("$9");
register u32 v0 __asm("$2");
register u32 ra __asm("$31");

void _ExitCard(void) __attribute__((noreturn));

void _ExitCard(void)
{
    exit_card_saved_ra = ra;
    EnterCriticalSection();

    t2 = 0xB0;
    t1 = 0x56;
    v0 = ((u32 (*)(void))t2)();

    t2 = (u32)D_8009F380;
    t1 = (u32)D_8009F38C;
    v0 = *(u32 *)(v0 + 0x18);

    do {
        u32 word = *(u32 *)t2;
        t2 += 4;
        v0 += 4;
        *(u32 *)(v0 + 0x6C) = word;
    } while (t2 != t1);

    FlushCache();
    ExitCriticalSection();

    ra = exit_card_saved_ra;
    return;
}
