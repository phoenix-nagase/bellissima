#include "common.h"
#include "psyq/kernel.h"
#include "variables.h"
#include "psyq/libgpu.h"
#include "structs.h"

extern void DeliverEvent(unsigned int, int);
extern void printf(char *fmt, ...);

extern int CdReset(int mode);
extern void def_cbsync(void);
extern void def_cbready(void);
extern void def_cbread(void);
extern int CdSyncCallback(int value);
extern int CdReadyCallback(int value);
extern int CdReadCallback(int value);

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
    CdSyncCallback((int)def_cbsync);
    CdReadyCallback((int)def_cbready);
    CdReadCallback((int)def_cbread);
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

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd_event", DeliverEvent); /* HASM: hand-written assembly */
