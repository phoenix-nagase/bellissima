/* z-ai/glm-5.3-flash, round 2 of 8: size differs: retail 32, built 20 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void SetTransMatrix(void *m)
{
    volatile int *p;

    p = (volatile int *)((char *)m + 0x14);  /* FAKE(expr): volatile reads stand in for the ctc2 loads (hand-written) */
    /* retail moves the three words into GTE control registers 5 to 7 (TRX, TRY, TRZ) */
    p[0]; p[1]; p[2];
}
