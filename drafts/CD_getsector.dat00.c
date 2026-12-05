#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern int func_800A685C_impl(int a0, int a1);
int CD_getsector(void) __attribute__((alias("func_800A685C_impl")));

int func_800A685C_impl(int a0, int a1)
{
    volatile unsigned char *cp;
    volatile int *p;
    volatile int *q;

    *cd_reg0 = 0;
    *cd_reg3 = 0x80;
    *cd_rom_delay_reg = 0x20943;
    *cd_com_delay_reg = 0x1323;
    *cd_dpcr_reg |= 0x8000;
    *cd_dma3_madr_reg = a0;
    a1 = a1 | 0x10000;
    *cd_dma3_bcr_reg = a1;

    cp = cd_reg0;
    do {
    } while (!(*cp & 0x40));

    *cd_dma3_chcr_reg = 0x11000000;
    p = cd_dma3_chcr_reg;
    if (*p & 0x1000000) {
        q = p;
        do {
        } while (*q & 0x1000000);
    }

    *cd_com_delay_reg = 0x1325;
    return 0;
}
