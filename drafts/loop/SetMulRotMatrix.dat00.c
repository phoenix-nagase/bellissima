/* deepseek/deepseek-v4.1-flash, round 2 of 8: size differs: retail 236, built 512 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#if defined(gte_mtc2)
#define _GTE_MTC2_(v, r) gte_mtc2(v, r)
#elif defined(GTE_MTC2)
#define _GTE_MTC2_(v, r) GTE_MTC2(v, r)
#elif defined(_gte_mtc2)
#define _GTE_MTC2_(v, r) _gte_mtc2(v, r)
#else
extern void gte_mtc2(int, int);
#define _GTE_MTC2_(v, r) gte_mtc2(v, r)
#endif

#if defined(gte_mfc2)
#define _GTE_MFC2_(r) gte_mfc2(r)
#elif defined(GTE_MFC2)
#define _GTE_MFC2_(r) GTE_MFC2(r)
#elif defined(_gte_mfc2)
#define _GTE_MFC2_(r) _gte_mfc2(r)
#else
extern int gte_mfc2(int);
#define _GTE_MFC2_(r) gte_mfc2(r)
#endif

#if defined(gte_ctc2)
#define _GTE_CTC2_(v, r) gte_ctc2(v, r)
#elif defined(GTE_CTC2)
#define _GTE_CTC2_(v, r) GTE_CTC2(v, r)
#elif defined(_gte_ctc2)
#define _GTE_CTC2_(v, r) _gte_ctc2(v, r)
#else
extern void gte_ctc2(int, int);
#define _GTE_CTC2_(v, r) gte_ctc2(v, r)
#endif

#if defined(gte_mvmva)
#define _GTE_MVMVA_(a, b, c, d, e) gte_mvmva(a, b, c, d, e)
#elif defined(GTE_MVMVA)
#define _GTE_MVMVA_(a, b, c, d, e) GTE_MVMVA(a, b, c, d, e)
#elif defined(_gte_mvmva)
#define _GTE_MVMVA_(a, b, c, d, e) _gte_mvmva(a, b, c, d, e)
#else
extern void gte_mvmva(int, int, int, int, int);
#define _GTE_MVMVA_(a, b, c, d, e) gte_mvmva(a, b, c, d, e)
#endif

void SetMulRotMatrix(void *m)
{
    u32 *wp;
    unsigned short *up;
    s16 *sp;
    int t0, t1, t2, t3, t4, t5, t6, t7, t8;

    wp = (u32 *)m;
    up = (unsigned short *)m;
    sp = (s16 *)m;

    t0 = wp[0];
    t1 = wp[1];
    t2 = wp[3];
    t0 &= 0xFFFF;
    t0 |= t1 & 0xFFFF0000;
    _GTE_MTC2_(t0, 0);
    _GTE_MTC2_(t2, 1);
    _GTE_MVMVA_(1, 0, 0, 3, 0);

    t0 = up[1];
    t1 = wp[2];
    t2 = sp[7];
    t0 |= t1 << 16;
    t3 = _GTE_MFC2_(9);
    t4 = _GTE_MFC2_(10);
    t5 = _GTE_MFC2_(11);
    _GTE_MTC2_(t0, 0);
    _GTE_MTC2_(t2, 1);
    _GTE_MVMVA_(1, 0, 0, 3, 0);

    t0 = up[2];
    t1 = wp[2];
    t2 = wp[4];
    t0 |= t1 & 0xFFFF0000;
    t6 = _GTE_MFC2_(9);
    t7 = _GTE_MFC2_(10);
    t8 = _GTE_MFC2_(11);
    _GTE_MTC2_(t0, 0);
    _GTE_MTC2_(t2, 1);
    _GTE_MVMVA_(1, 0, 0, 3, 0);

    t3 &= 0xFFFF;
    t6 = (t6 << 16) | t3;
    t5 &= 0xFFFF;
    t8 = (t8 << 16) | t5;

    t0 = _GTE_MFC2_(9);
    t1 = _GTE_MFC2_(10);
    t2 = _GTE_MFC2_(11);

    _GTE_CTC2_(t6, 0);
    _GTE_CTC2_(t8, 3);

    t0 &= 0xFFFF;
    t0 |= t4 << 16;
    _GTE_CTC2_(t0, 1);

    t7 &= 0xFFFF;
    t1 = (t1 << 16) | t7;
    _GTE_CTC2_(t1, 2);
    _GTE_CTC2_(t2, 4);
}
