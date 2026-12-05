/* deepseek/deepseek-v4.1-flash, round 3 of 6: size differs: retail 460, built 428 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern char str_cdread_shell_open[];
extern char str_cdread_retry[];
extern int D_800B55FC;
extern int D_800B560C;
extern int D_800B5614;
extern int CdMode(void);
extern int CdLastPos(void);
extern void cb_read();  /* PROTO: callback; signature unknown */

int cd_read_retry(int a0)
{
    int s0;
    int s1;
    unsigned char buf;

    s1 = a0;
    CdSyncCallback(0);
    CdReadyCallback(0);

    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(str_cdread_shell_open);
        CdControlF(1, 0);
        D_800B5610 = VSync(-1);
        D_800B5608 = -1;
        goto done;  /* FAKE(goto): early exit to the common tail done */
    }

    if (s1 != 0) {
        puts(str_cdread_retry);
        CdControl(9, (void *)0, 0);
        if (CdControl(2, (void *)CdLastPos(), 0) == 0) {
            D_800B5608 = -1;
            goto done;
        }
    }

    CdFlush();
    s0 = (&D_800B5600)[0];
    buf = s0;
    s0 = s0 & 0xFF;
    if ((s0 != CdMode()) || (s1 != 0)) {
        if (CdControl(0xE, &buf, 0) == 0) {
            D_800B5608 = -1;
            goto done;
        }
    }

    D_800B5614 = CdPosToInt((unsigned char *)CdLastPos());
    CdReadyCallback((int)cb_read);
    D_800B55FC = D_800B55F8;
    CdControlF(6, 0);
    D_800B5608 = cd_read_state[0];
    D_800B560C = VSync(-1);

done:
    return D_800B5608;
}
