#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Resets the drive, retrying up to five times, and installs the default
   callbacks; returns 1, or 0 when every reset failed. */
int CdInit(void)
{
    int i = 4;

    while (CdReset(1) != 1) {
        if (i-- == 0) {
            printf("CdInit: Init failed\n");
            return 0;
        }
    }
    CdSyncCallback((CdlCB)def_cbsync);
    CdReadyCallback((CdlCB)def_cbready);
    CdReadCallback((CdlCB)def_cbread);
    return 1;
}

/* Three wrappers that forward one fixed pair of arguments. The last two are
   byte-identical to each other. */
void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libcd_event", DeliverEvent); /* HASM: hand-written assembly */
