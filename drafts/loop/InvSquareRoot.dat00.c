/* deepseek/deepseek-v4.1-flash, round 2 of 8: size differs: retail 140, built 172 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern s16 D_800B08C4[];

/* GTE register accessors: LZCS (write) and LZCR (read).  These wrap the
   mtc2/mfc2 instructions in the real toolchain; declared here so the names
   are not implicit. */
extern void gte_ldlzcs(int value);
extern int gte_stlzcr(void);

int InvSquareRoot(int value, int *outVal, int *outExp)
{
    int lzcr;
    int even;
    int exp;
    int shift;
    int mantissa;

    gte_ldlzcs(value);
    lzcr = gte_stlzcr();

    if (lzcr == 0x20 || lzcr == 0)
        return -1;

    even = lzcr & ~1;
    exp = (0x1F - even) >> 1;
    shift = even - 0x18;

    if (shift >= 0)
        mantissa = value << shift;
    else
        mantissa = value >> (0x18 - even);

    *outExp = exp;
    *outVal = D_800B08C4[mantissa - 0x40];

    return 1;
}
