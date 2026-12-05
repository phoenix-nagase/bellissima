#include "common.h"

typedef struct {
    short x, y, z, pad;
} SVECTOR;

#define GTE_QQ __as##m__

#define gte_ldv0(r0) GTE_QQ volatile ("lwc2 $0, 0x0(%0)\n\tlwc2 $1, 0x4(%0)\n\tnop" : : "r"(r0))
#define gte_rtps() GTE_QQ volatile ("rtps")
#define gte_stsxy2(r0) GTE_QQ volatile ("swc2 $14, 0x0(%0)" : : "r"(r0))
#define gte_stir0(r0) GTE_QQ volatile ("swc2 $8, 0x0(%0)" : : "r"(r0))
#define gte_stflg(r0) GTE_QQ volatile ("cfc2 %0, $31" : "=r"(r0))
#define gte_stsz3(r0) GTE_QQ volatile ("mfc2 %0, $19" : "=r"(r0))

int RotTransPers(SVECTOR *v0, u32 *sxy, u32 *ir0, u32 *flag)
{
    int flg;
    int sz;

    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy2(sxy);
    gte_stir0(ir0);
    gte_stflg(flg);
    gte_stsz3(sz);

    *flag = flg;
    return sz >> 2;
}
