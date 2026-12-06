#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* libcd_cdrom's .data, 0x80180CB0-0x80180CC0. */
unsigned int st_ring_cd_regs[4] = { 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803 };

void StSetRing(int a, int b) {
    D_801ECF30 = a;
    D_801ECF34 = b;
    StClearRing();
}
