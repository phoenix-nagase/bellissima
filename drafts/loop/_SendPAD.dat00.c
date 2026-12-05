/* moonshotai/kimi-k3.1-pro, round 1 of 5: 5 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void (*D_800B7C1C)(void);

void _SendPAD(void)
{
    D_800B7C1C();
}
