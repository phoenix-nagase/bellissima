#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "sdk_variables.h"
#include "dat01/functions.h"

/* libcd_cdrom's .data, 0x80180CB0-0x80180CC0. */
unsigned int st_ring_cd_regs[4] = { 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803 };

void StSetRing(u_int *a, u_int b) {
    st_ring_addr = (intptr_t)a;
    st_ring_size = b;
    StClearRing();
}
