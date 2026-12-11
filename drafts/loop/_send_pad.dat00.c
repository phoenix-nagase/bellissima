/* moonshotai/kimi-k3.1-pro, round 4 of 5: 23 word(s) differ, plus 3 relocated word(s) */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void FlushCache(void);
extern int send_pad_func;
extern int send_pad_patch[];
extern int D_8009DDA0;

int _send_pad(void)
{
    int *base;
    int *src;
    int *end;
    int value;

    EnterCriticalSection();
    base = (int *)*(int *)(((int (*)())0xB0)(0x57) + 0x16C);
    src = send_pad_patch;
    end = &D_8009DDA0;
    send_pad_func = (int)((char *)base + 0x7A0);

loop:
    value = *src;
    src++;
    base[0xF6] = value;
    base++;
    base[0x137] = value;
    if (src != end) {
        goto loop;  /* FAKE(goto): copy loop closed by a branch back (hand-written pad patch installer) */
    }

    FlushCache();
    ExitCriticalSection();
    return send_pad_func;
}
