#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Entry i of the table at D_800B7E68 (0x34 bytes each), as words. */
#define REC(i) ((int *)(D_800B7E68 + (i) * 0x34))

void func_8002B970(void)
{
    int pos[3];
    int i;
    int j;
    int *pp;
    u8 *rec;
    s16 *src;
    s16 *dst;
    int *flag;
    int cv;
    int cv3;

    if (D_800B86CC == 0)
        return;

    pp = pos;
    if ((D_800B820C & 3) == 0) {
        pos[2] = 0;
        pos[0] = 0;
        pos[1] = 0xFFFE0000;
    } else if (D_800B868C == 1 || D_800B868C == 2) {
        pp = (int *)((u8 *)D_800BC790[D_800B80C0] + 0x58);
    } else {
        pos[2] = 0;
        pos[0] = 0;
        pos[1] = 0xFFFE0000;
    }

    for (i = 0; i < D_800B86CC; i++) {
        rec = D_800B804C + i * 0x9C;
        for (j = 0; j < 3; j++) {
            src = (s16 *)(rec + 0xC + j * 0x10);
            dst = (s16 *)(rec + 0x14 + j * 0x10);
            flag = (int *)(rec + j * 4);

            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];

            cv = (pp[0] >> 9) - 0x2000;
            src[0] = ((src[0] - cv) & 0x3FFF) - 0x2000;
            cv = (pp[1] >> 9) - 0x2000;
            src[1] = ((src[1] - cv) & 0x3FFF) - 0x2000;
            cv3 = (pp[2] >> 9) - 0x2000;
            src[2] = ((src[2] - cv3) & 0x3FFF) - 0x2000;

            if (abs(src[0] - dst[0]) >= 0xFA1 ||
                abs(src[1] - dst[1]) >= 0xFA1 ||
                abs(src[2] - dst[2]) >= 0xFA1)
                *flag = 0;
            else
                *flag = 1;
        }
    }
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/13970", func_8002BB48);

void func_8002D270(PS *p)
{
    PQ *q = (PQ *)((char *)p + 0x24);

    if (*(int *)(D_800B71A8 + 0x60) == 1 || (p->f110 & 1)) {
        func_80060080((int *)(&p->f34), (int *)(&p->f88), (short *)(&p->fD0));
        func_80060080((int *)(&p->f68), (int *)(&p->fAC), (short *)(&p->fF0));
        func_8006022C((int)(&p->fF0), &p->f58, p->f54);
    } else {
        func_80060164((int *)((char *)p + 0x78), (int *)(&p->fAC), (short *)(&p->fF0), (int)(&p->f68));
        func_8006022C((int)(&p->fF0), &p->f58, p->f54);
        p->f88 = p->fAC;
        p->fD0 = p->fF0;
        p->fE0 = p->f100;
        q->f10 = q->f44;
    }
}

/* Adds half a turn to a 12-bit angle. */
#define WRAP12(x) \
    { \
        int u = (x) + 0x800; \
        (x) = u; \
        if (u >= 0x1000) \
            (x) = u & 0xFFF; \
    }
/* lim = D_800B8140 interpolated at x (4-bit index, 8-bit fraction). */
#define INTERP8(x) \
    { \
        int t = (x); \
        idx = t >> 8 & 0xF; \
        n = t & 0xFF; \
        if (n != 0) { \
            lim = D_800B8140[idx + 1] - D_800B8140[idx]; \
            lim = lim * n / 256; \
            lim += D_800B8140[idx]; \
        } else \
            lim = D_800B8140[idx]; \
    }

/* Per-frame attitude update of the player record: decays or integrates the
   three angular rates (0x11C, 0x120, 0x124), applies them to the angles at
   0x68..0x70 with wrap-around, updates the speed word 0x118 from the pitch
   table D_800B8140 and sets or clears bit 0 of 0x110 when the speed falls
   under a limit taken from the height table D_800B8738. */
void func_8002D3DC(PS *p)
{
    int *q;
    int k;
    int lim;
    int extra;
    int n;
    int idx;

    extra = 0;
    k = p->f8;
    q = (int *)((char *)p + 0x24);
    if (p->f110 & 1) {
        {
            int t = p->f68.w[0];

            if (t >= -0x3C9) {
                if (t >= 0)
                    p->f68.w[0] = t - 0x20;
                else {
                    lim = (t + 0x400) >> 5;
                    if (lim > 0x20)
                        lim = 0x20;
                    else if (lim <= 0)
                        lim = 1;
                    q[0x11] -= lim;
                }
            }
        }
        q[4] = q[0x11];
        {
            int t = p->f11C;

            if (t > 0) {
                p->f11C = t - REC(k)[2];
                if (p->f11C < 0)
                    p->f11C = 0;
            } else if (t < 0) {
                p->f11C = t + REC(k)[2];
                if (p->f11C > 0)
                    p->f11C = 0;
            }
        }
        {
            int t = p->f120;

            if (t > 0) {
                p->f120 = t - REC(k)[4];
                if (p->f120 < 0)
                    p->f120 = 0;
            } else if (t < 0) {
                p->f120 = t + REC(k)[4];
                if (p->f120 > 0)
                    p->f120 = 0;
            }
        }
        {
            int t = p->f124;

            if (t > 0) {
                p->f124 = t - REC(k)[7];
                if (p->f124 < 0)
                    p->f124 = 0;
            } else if (t < 0) {
                p->f124 = t + REC(k)[7];
                if (p->f124 > 0)
                    p->f124 = 0;
            }
        }
        p->f128 = 0;
    } else if (D_80010060[0] == 1)
        func_8002DBEC((int *)p);
    else
        extra = func_8002E32C((int *)p);
    if (p->f0 & 0x1000) {
        int v;

        idx = ((q[6] + 0x880) >> 8) + 1 & 0xF;
        v = *(int *)(D_800B71A8 + 0x20);
        n = (unsigned)p->f114 >> 20 & 0xF;
        if (v != 0)
            n -= v;
        if (n < 0)
            n = 0;
        switch (n) {
        case 0:
            n = 0xF;
            break;
        case 1:
            n = 0xD;
            break;
        case 2:
            n = 0xA;
            break;
        case 3:
            n = 8;
            break;
        default:
            n = 4;
            break;
        }
        p->f124 += D_800B7E40[idx] * n;
        p->f120 += D_800B8260[idx] * n;
    }
    if (D_80010060[0] == 1) {
        if (abs(q[0x13]) > 0x400) {
            q[0x11] -= p->f120 >> 8;
            q[0x13] -= p->f11C >> 8;
            q[0x12] -= p->f124 >> 8;
        } else {
            q[0x11] += p->f120 >> 8;
            q[0x13] += p->f11C >> 8;
            q[0x12] += p->f124 >> 8;
        }
        {
            int t = q[0x11];

            if (t > 0x400) {
                q[0x11] = 0x800 - t;
                WRAP12(q[0x12]);
                WRAP12(q[0x13]);
            } else if (t < -0x400) {
                q[0x11] = -0x800 - t;
                WRAP12(q[0x12]);
                WRAP12(q[0x13]);
            }
        }
        {
            int t = q[0x12];

            if (t > 0x800)
                q[0x12] = t - 0x1000;
            else if (t < -0x800)
                q[0x12] = t + 0x1000;
        }
        {
            int t = q[0x13];

            if (t > 0x800)
                q[0x13] = t - 0x1000;
            else if (t < -0x800)
                q[0x13] = t + 0x1000;
        }
        p->f238 = p->f120 >> 6;
        p->f234 = p->f124 >> 4;
        p->f23C = p->f124 >> 7;
        q[4] = q[0x11];
        q[5] = q[0x12];
        q[6] = q[0x13] + p->f234;
    } else {
        int t;

        p->f238 = p->f120 / 64;
        p->f234 = p->f11C / 64;
        p->f23C = p->f124 / 32;
        q[0x15] = p->f120 >> 8;
        q[0x17] = (p->f11C + extra) >> 8;
        t = p->f124 / 256;
        q[0x16] = t;
        idx = (q[0x13] + 0x800) >> 8 & 0xF;
        q[0x16] = t + D_800B85F8[idx];
        q[0x15] += D_800B7F3C[idx];
    }
    {
        int t = p->f118;

        func_80062D2C(0x18, ((t >> 24) + 0x1E) << 8 | (t >> 17 & 0x7F));
    }
    if (D_800B820C == 1) {
        int t;

        func_8002F0E0((int *)p);
        if (abs(q[6]) < 0x400) {
            INTERP8(q[4] + 0x400);
        } else {
            INTERP8(-q[4] + 0xC00);
        }
        p->f118 += lim << 5;
        q[0xC] = p->f118 >> 9;
        if (q[1] < (int)0xF8AD0000)
            lim = 0x08190000;
        else {
            int v = abs(q[1]);

            idx = v >> 22;
            n = v >> 11 & 0x7FF;
            if (idx == 0)
                lim = 0x9600;
            else if (idx >= 0x1C)
                lim = 0x08190000;
            else if (n != 0) {
                lim = D_800B8738[idx + 1] - D_800B8738[idx];
                lim = lim * n >> 11;
                lim += D_800B8738[idx];
            }
            else
                lim = D_800B8738[idx];
            lim = (lim >> 8) * (0x200 - REC(k)[9]);
            if (lim < 0x9600)
                lim = 0x9600;
            if (p->f110 & 1)
                lim += 0x9600;
        }
        if ((D_800B83B4 & 0x400) && q[0xC] < 0x18000) {
            q[0xC] = 0x18000;
            p->f118 = 0x03000000;
        }
        if (q[0xC] < lim && !(D_800B820C & 0x100))
            p->f110 |= 1;
        else
            p->f110 &= ~1;
    }
}

/* Moves the control values at 0x120 and 0x124 toward the current input
   (the bits of D_800B7FB0, or the analog values D_800BCDD4 and D_800BCDD8
   when D_800B7F1C selects them) at rates from the D_800B7E68 entry o[2],
   then decays the word at 0x70 and keeps bit 1 of the flags at 0x110. */
void func_8002DBEC(int *o)
{
    int idx = o[2];
    int *q = o + 9;
    int k;
    int a, b;

    if (o[10] > (int)0xFFE0C000)
        k = o[0x2B0 / 4];
    else if (o[10] < (int)0xFC568000)
        k = o[0x2A8 / 4];
    else
        k = o[0x2AC / 4];

    if (D_800B82B8 < 0x100) {
        a = REC(idx)[6] * (D_800B82B8 + 0x300) >> 10;
        b = REC(idx)[5] * (D_800B82B8 + 0x300) >> 10;
    } else {
        a = REC(idx)[6];
        b = REC(idx)[5];
    }

    if ((D_800B7FB0 & 2) || ((D_800B7F1C & 2) && D_800BCDD4 < 0)) {
        if (D_800B7F1C & 2) {
            func_8002E2B8(&o[0x120 / 4], a * D_800BCDD4 >> 12, REC(idx)[5] >> 3, REC(idx)[4]);
        } else {
            { int t = o[0x120 / 4];
            o[0x120 / 4] = t - ((t <= 0) ? (b >> 3) : REC(idx)[4]);
            if (o[0x120 / 4] < -a)
                o[0x120 / 4] = -a; }
        }
    } else if ((D_800B7FB0 & 1) || ((D_800B7F1C & 2) && D_800BCDD4 > 0)) {
        int w = o[0x118 / 4];
        a = 0;
        if (w > 0x3000000 && w < 0x6000000) {
            a = 0x600 - abs((w >> 14) - 0x1200);
            if (a < 0)
                a = 0;
        }
        if (D_800B7F1C & 2) {
            func_8002E2B8(&o[0x120 / 4], (b + a) * D_800BCDD4 >> 12, REC(idx)[5] >> 3, REC(idx)[4]);
        } else {
            { int t = o[0x120 / 4];
            o[0x120 / 4] = t + ((t > 0) ? (b >> 3) : REC(idx)[4]);
            if (b + a < o[0x120 / 4])
                o[0x120 / 4] = b + a; }
        }
    } else {
        int t = o[0x120 / 4];
        if (t > 0) {
            o[0x120 / 4] = t - REC(idx)[4];
            if (o[0x120 / 4] < 0)
                o[0x120 / 4] = 0;
        } else if (t < 0) {
            o[0x120 / 4] = t + REC(idx)[4];
            if (o[0x120 / 4] > 0)
                o[0x120 / 4] = 0;
        }
    }

    if (!(o[0x110 / 4] & 2)) {
        int e;
        if (D_800B82B8 < 0x100)
            e = REC(idx)[3] * (D_800B82B8 + 0x300) >> 10;
        else
            e = REC(idx)[3];
        if ((D_800B7FB0 & 4) || ((D_800B7F1C & 4) && D_800BCDD8 < 0)) {
            if (D_800B7F1C & 4) {
                func_8002E2B8(&o[0x124 / 4], e * D_800BCDD8 >> 14, REC(idx)[3] >> 7, k >> 3);
            } else {
                { int t = o[0x124 / 4];
                o[0x124 / 4] = t - ((t <= 0) ? (e >> 7) : (k >> 3));
                if (o[0x124 / 4] < -(e >> 2))
                    o[0x124 / 4] = -(e >> 2); }
            }
        } else if ((D_800B7FB0 & 8) || ((D_800B7F1C & 4) && D_800BCDD8 > 0)) {
            if (D_800B7F1C & 4) {
                func_8002E2B8(&o[0x124 / 4], e * D_800BCDD8 >> 14, REC(idx)[3] >> 7, k >> 3);
            } else {
                { int t = o[0x124 / 4];
                o[0x124 / 4] = t + ((t > 0) ? (e >> 7) : (k >> 3));
                if (e >> 2 < o[0x124 / 4])
                    o[0x124 / 4] = e >> 2; }
            }
        } else {
            int t = o[0x124 / 4];
            if (t > 0) {
                o[0x124 / 4] = t - (k >> 3);
                if (o[0x124 / 4] < 0)
                    o[0x124 / 4] = 0;
            } else if (t < 0) {
                o[0x124 / 4] = t + (k >> 3);
                if (o[0x124 / 4] > 0)
                    o[0x124 / 4] = 0;
            }
        }
        if (abs(q[17]) < 0x200) {
            int in;
            if (D_800B7F1C & 2)
                in = D_800BCDD4;
            else
                in = D_800B7FB0 & 3;
            if (in == 0)
                o[0x110 / 4] |= 2;
        }
    }
    if ((o[0x110 / 4] & 2) || (!(D_800B7F1C & 2) && !(D_800B7FB0 & 3)) || ((D_800B7F1C & 2) && D_800BCDD4 == 0)) {
        int v = q[19];
        if (v > 0) {
            if (abs(v) < 0x21)
                q[19] = 0;
            else
                q[19] = v - 0x21;
        } else if (v < 0) {
            if (abs(v) < 0x21)
                q[19] = 0;
            else
                q[19] = v + 0x21;
        }
    }
    if (q[19] == 0)
        o[0x110 / 4] &= ~2;
}

void func_8002E2B8(int *a, int lim, int up, int down) {
    int v = *a;
    if (v < lim) {
        if (v > 0) {
            *a = v + up;
        } else {
            *a = v + down;
        }
        if (lim < *a) {
            *a = lim;
        }
    } else if (lim < v) {
        if (v > 0) {
            *a = v - down;
        } else {
            *a = v - up;
        }
        if (*a < lim) {
            *a = lim;
        }
    }
}

/* The step of func_8002E2B8 on *P, written out in place. */
#define APPROACH(P, LIM, UP, DOWN) { int _l = (LIM); int _u = (UP); int *_p = (P); int _d = (DOWN); int _v = *_p; \
    if (_v < _l) { if (_v > 0) *_p = _v + _u; else *_p = _v + _d; if (_l < *_p) *_p = _l; } \
    else if (_l < _v) { if (_v <= 0) *_p = _v - _u; else *_p = _v - _d; if (*_p < _l) *_p = _l; } }

/* Moves the values at 0x120, 0x11C and 0x124 toward the current input (the
   bits of D_800B7FB0, or the analog values D_800BCDD4, D_800BCDD8 and
   D_800BCDDC[0] when D_800B7F1C selects them) at rates from the D_800B7E68
   entry o[2]. Each frame 0x124 is at its limit (within 0x1C2 of it for
   analog input) advances the count at 0x128; once that reaches 0x10 with
   o[15] in range it returns -0x100 or 0x100, otherwise 0. */
int func_8002E32C(int *o)
{
    int idx = o[2];
    int k;
    int r = 0;

    if (o[10] > (int)0xFFE0C000)
        k = o[0x2B0 / 4];
    else if (o[10] < (int)0xFC568000)
        k = o[0x2A8 / 4];
    else
        k = o[0x2AC / 4];

    if ((D_800B7FB0 & 2) || ((D_800B7F1C & 2) && D_800BCDD4 < 0)) {
        if (D_800B7F1C & 2) {
            APPROACH(&o[0x120 / 4], REC(idx)[6] * D_800BCDD4 >> 12, REC(idx)[5] >> 3, REC(idx)[4])
        } else {
            { int t = o[0x120 / 4];
            o[0x120 / 4] = t - ((t <= 0) ? (REC(idx)[5] >> 3) : REC(idx)[4]);
            if (o[0x120 / 4] < -REC(idx)[6])
                o[0x120 / 4] = -REC(idx)[6]; }
        }
    } else if ((D_800B7FB0 & 1) || ((D_800B7F1C & 2) && D_800BCDD4 > 0)) {
        int w = o[0x118 / 4];
        int a = 0;
        if (w > 0x3000000 && w < 0x6000000) {
            a = 0x600 - abs((w >> 14) - 0x1200);
            if (a < 0)
                a = 0;
        }
        if (D_800B7F1C & 2) {
            APPROACH(&o[0x120 / 4], (REC(idx)[5] + a) * D_800BCDD4 >> 12, REC(idx)[5] >> 3, REC(idx)[4])
        } else {
            { int t = o[0x120 / 4];
            o[0x120 / 4] = t + ((t > 0) ? (REC(idx)[5] >> 3) : REC(idx)[4]);
            if (REC(idx)[5] + a < o[0x120 / 4])
                o[0x120 / 4] = REC(idx)[5] + a; }
        }
    } else {
        int t = o[0x120 / 4];
        if (t > 0) {
            o[0x120 / 4] = t - REC(idx)[4];
            if (o[0x120 / 4] < 0)
                o[0x120 / 4] = 0;
        } else if (t < 0) {
            o[0x120 / 4] = t + REC(idx)[4];
            if (o[0x120 / 4] > 0)
                o[0x120 / 4] = 0;
        }
    }

    if ((D_800B7FB0 & 4) || ((D_800B7F1C & 4) && D_800BCDD8 < 0)) {
        if (D_800B7F1C & 4) {
            APPROACH(&o[0x11C / 4], REC(idx)[3] * D_800BCDD8 >> 12, REC(idx)[3] >> 3, k)
        } else {
            { int t = o[0x11C / 4];
            o[0x11C / 4] = t - ((t <= 0) ? (REC(idx)[3] >> 3) : k);
            if (o[0x11C / 4] < -REC(idx)[3])
                o[0x11C / 4] = -REC(idx)[3]; }
        }
    } else if ((D_800B7FB0 & 8) || ((D_800B7F1C & 4) && D_800BCDD8 > 0)) {
        if (D_800B7F1C & 4) {
            APPROACH(&o[0x11C / 4], REC(idx)[3] * D_800BCDD8 >> 12, REC(idx)[3] >> 3, k)
        } else {
            { int t = o[0x11C / 4];
            o[0x11C / 4] = t + ((t > 0) ? (REC(idx)[3] >> 3) : k);
            if (o[0x11C / 4] > REC(idx)[3])
                o[0x11C / 4] = REC(idx)[3]; }
        }
    } else {
        int t = o[0x11C / 4];
        if (t > 0) {
            o[0x11C / 4] = t - k;
            if (o[0x11C / 4] < 0)
                o[0x11C / 4] = 0;
        } else if (t < 0) {
            o[0x11C / 4] = t + k;
            if (o[0x11C / 4] > 0)
                o[0x11C / 4] = 0;
        }
    }

    if ((D_800B7FB0 & 0x80) || ((D_800B7F1C & 8) && D_800BCDDC[0] < 0)) {
        if (D_800B7F1C & 8) {
            int lim = REC(idx)[8] * D_800BCDDC[0] >> 12;
            if (o[0x124 / 4] < lim) {
                o[0x124 / 4] += REC(idx)[7];
                if (lim < o[0x124 / 4])
                    o[0x124 / 4] = lim;
            }
            if (lim < o[0x124 / 4]) {
                o[0x124 / 4] -= REC(idx)[7];
                if (o[0x124 / 4] < lim)
                    o[0x124 / 4] = lim;
            }
            if (o[0x124 / 4] <= 0x1C2 - REC(idx)[8]) {
                o[0x128 / 4] = (o[0x128 / 4] + 1) | 0x10000000;
                if (o[0x128 / 4] > 0x1000000F && o[0x3C / 4] >= -0x2A)
                    r = -0x100;
            }
        } else {
            o[0x124 / 4] -= REC(idx)[7];
            if (o[0x124 / 4] < -REC(idx)[8]) {
                o[0x124 / 4] = -REC(idx)[8];
                o[0x128 / 4] = (o[0x128 / 4] + 1) | 0x10000000;
                if (o[0x128 / 4] > 0x1000000F && o[0x3C / 4] >= -0x2A)
                    r = -0x100;
            }
        }
    } else if ((D_800B7FB0 & 0x40) || ((D_800B7F1C & 8) && D_800BCDDC[0] > 0)) {
        if (D_800B7F1C & 8) {
            int lim = REC(idx)[8] * D_800BCDDC[0] >> 12;
            if (lim < o[0x124 / 4]) {
                o[0x124 / 4] -= REC(idx)[7];
                if (o[0x124 / 4] < lim)
                    o[0x124 / 4] = lim;
            }
            if (o[0x124 / 4] < lim) {
                o[0x124 / 4] += REC(idx)[7];
                if (lim < o[0x124 / 4])
                    o[0x124 / 4] = lim;
            }
            if (o[0x124 / 4] >= REC(idx)[8] - 0x1C2) {
                o[0x128 / 4] = (o[0x128 / 4] + 1) & 0x0FFFFFFF;
                if (o[0x128 / 4] >= 0x10 && o[0x3C / 4] < 0x2B)
                    r = 0x100;
            }
        } else {
            o[0x124 / 4] += REC(idx)[7];
            if (REC(idx)[8] < o[0x124 / 4]) {
                o[0x124 / 4] = REC(idx)[8];
                o[0x128 / 4] = (o[0x128 / 4] + 1) & 0x0FFFFFFF;
                if (o[0x128 / 4] >= 0x10 && o[0x3C / 4] < 0x2B)
                    r = 0x100;
            }
        }
    } else {
        int t = o[0x124 / 4];
        if (t > 0) {
            o[0x124 / 4] = t - REC(idx)[7];
            if (o[0x124 / 4] < 0)
                o[0x124 / 4] = 0;
        } else if (t < 0) {
            o[0x124 / 4] = t + REC(idx)[7];
            if (o[0x124 / 4] > 0)
                o[0x124 / 4] = 0;
        }
        o[0x128 / 4] = 0;
    }
    return r;
}
#undef APPROACH

void func_8002EE54(int *a0) {
    int v;
    int idx;
    int frac;
    int result;

    v = a0[70];
    idx = v >> 22;
    frac = (v >> 12) & 0x3FF;

    if (idx <= 0) {
        result = D_800B8034[0];
    } else if (idx >= 0x22) {
        result = D_800B8034[0x22];
    } else if (frac != 0) {
        int b = D_800B8034[idx + 1];
        int a = D_800B8034[idx];
        result = b - a;
        result = result * frac / 1024;
        result += a;
    } else {
        result = D_800B8034[idx];
    }

    result = (result * *(int *)((char *)D_800B7E68 + a0[2] * 52 + 0x28)) >> 8;

    if (result <= 0x191AF)
        result = 0x191B0;
    else if (result > 0x1B2B50)
        result = 0x1B2B50;

    v = a0[70] + result;
    a0[70] = v;
    if (v > 0x12000000)
        a0[70] = 0x12000000;
}

/* Interpolates a table step from D_800B84C4 for the position word at 0x118 and adds it, clamping at zero. */
inline void func_8002EF84(int *o) {
    int a = o[0x118 / 4] >> 22;
    int f = (o[0x118 / 4] >> 12) & 0x3FF;
    int d;
    if (a <= 0 || (o[0x110 / 4] & 1)) {
        d = -0xA280;
    } else if (a >= 0x22) {
        d = -0x190180;
    } else if (f != 0) {
        d = (D_800B84C4[a + 1] - D_800B84C4[a]) * f / 1024;
        d += D_800B84C4[a];
    } else {
        d = D_800B84C4[a];
    }
    o[0x118 / 4] += d;
    if (o[0x118 / 4] < 0) {
        o[0x118 / 4] = 0;
    }
}

/* Adds to the word at 0x118 a step looked up (with interpolation) in the table D_800B80C4, indexed by its top bits. */
inline void func_8002F040(int *o) {
    int a = o[0x118 / 4] >> 22;
    int f = (o[0x118 / 4] >> 12) & 0x3FF;
    int d;
    if (a <= 0) {
        d = 0x93740;
    } else if (a >= 0x22) {
        d = -0xEBED0;
    } else if (f != 0) {
        d = (D_800B80C4[a + 1] - D_800B80C4[a]) * f / 1024;
        d += D_800B80C4[a];
    } else {
        d = D_800B80C4[a];
    }
    o[0x118 / 4] += d;
}

/* Steps the speed word at 0x118 toward a target from the analog input
   (D_800BCDD0) or the D_800B7FB0 buttons, then calls one of three
   follow-up updates by the resulting mode. func_8002EF84 and func_8002F040
   expand inline here. */
void func_8002F0E0(int *o) {
    int mode = 0;
    int a2;
    int s0;
    int x;
    if (D_800B7F1C & 1) {
        int g = D_800BCDD0[0];
        a2 = (g < 0 ? -g * (o[0xAD] - 0x30) + 0x30000 : (0x1000 - g) * 3 * 16) >> 1;
        if (D_800BCDD0[0] == 0) {
            if (o[0x118 / 4] != a2 << 9) {
                func_8002F040(o);
            }
        } else {
            s0 = a2 << 9;
            x = o[0x118 / 4];
            if (x < s0) {
                func_8002EE54(o);
                if (s0 < o[0x118 / 4]) {
                    o[0x118 / 4] = s0;
                }
                if (D_800BCDD0[0] < 0) {
                    mode = 1;
                }
            } else if (!(o[0x110 / 4] & 1) && s0 < x) {
                func_8002EF84(o);
                if (o[0x118 / 4] < a2 << 9) {
                    o[0x118 / 4] = a2 << 9;
                }
                if (D_800BCDD0[0] > 0) {
                    mode = 2;
                }
            }
        }
    } else if (!(o[0x110 / 4] & 1) && (D_800B7FB0 & 0x20)) {
        func_8002EF84(o);
        mode = 2;
    } else if (D_800B7FB0 & 0x10) {
        func_8002EE54(o);
        x = o[0xAD] << 20;
        mode = 1;
        if (x < o[0x118 / 4]) {
            o[0x118 / 4] = x;
        }
    } else {
        func_8002F040(o);
    }
    if (mode == 0) {
        func_8002F5A0((char *)o);
    } else if (mode == 1) {
        func_8002F4D0((char *)o);
    } else {
        func_8002F530((char *)o);
    }
}

void func_8002F4D0(char *p) {
    int *a = (int *)(p + 0x13C);
    int *b = (int *)(p + 0x240);
    int *c = (int *)(p + 0x140);
    *a -= 0x10;
    if (*a < 0) {
        *a = 0;
    }
    *b += 0x40;
    if (*b > 0x200) {
        *b = 0x200;
    }
    *c += 0x10;
    if (*c > 0x200) {
        *c = 0x200;
    }
}

void func_8002F530(char *p) {
    int *a = (int *)(p + 0x13C);
    int *b = (int *)(p + 0x240);
    int *c = (int *)(p + 0x140);
    int lim;
    int v;
    *a += 0x40;
    if (*a > 0x200) {
        *a = 0x200;
    }
    *b -= 0x10;
    if (*b < 0) {
        *b = 0;
    }
    lim = (*(int *)(p + 0x118) >> 18) - 0xC0;
    *c -= 0x10;
    v = *c;
    if (lim < 0) {
        lim = 0;
    }
    if (v < lim) {
        *c = lim;
    }
}

void func_8002F5A0(char *p) {
    int *a = (int *)(p + 0x13C);
    int *b = (int *)(p + 0x240);
    int *c = (int *)(p + 0x140);
    int lim;
    int v;
    *a -= 0x10;
    if (*a < 0) {
        *a = 0;
    }
    *b -= 0x10;
    if (*b < 0) {
        *b = 0;
    }
    lim = (*(int *)(p + 0x118) >> 18) - 0xC0;
    *c -= 0x10;
    v = *c;
    if (lim < 0) {
        lim = 0;
    }
    if (v < lim) {
        *c = lim;
    }
}

/* Per-frame update for an actor: ground height, altitude-dependent
   values for func_80062C84, ground contact, and in mode 0x19 a colour
   matrix fade by z position. */
void func_8002F608(Actor *arg0, u8 *arg1)
{
    int r;
    int d1;
    int x1;
    int st;
    int v;
    int b2;
    int m;
    int n;
    int t;
    int d2;
    int k;

    func_80060690((int *)arg1);

    r = func_80026EA8(&arg0->vx);
    d1 = arg0->vy - r;
    arg0->f1C = r;

    if (d1 < (int)0xFFC18000) {
        func_80062C84(0x1A, 0x24, 0x24);
    } else {
        x1 = ((d1 + 0x400000) >> 16) + 0x24;
        if (x1 >= 0x61)
            x1 = 0x60;
        func_80062C84(0x1A, x1, x1);
    }

    st = D_800B820C;
    if ((st & 0x14) == 0) {
        if (D_800B83B4 & 0x400) {
            if (*(int *)(arg1 + 4) < (D_800B7ED4 << 11)) {
                arg0->f18 = -1;
                func_80062984(0x24, 0x60, 0x60);
                func_8005F220(1, 4);
            } else if (D_800B8690 == 0x10 && st == 1 &&
                       *(int *)(arg1 + 8) < (int)0xE0430000) {
                D_800B820C = D_800B8690;
                D_800B7DE4 = 0;
                D_800B7DB0 = 0;
                D_800B8230 = 0;
            }
        }

        if (func_800266B4(arg0->flags, &arg0->vx, 0)) {
            arg0->f18 = -1;
            v = arg0->f110;
            b2 = D_800B820C;
            arg0->f110 = v | 4;
            if (b2 != 0x100) {
                m = arg0->vy;
                n = arg0->f1C;
                if (n < m)
                    arg0->vy = n + 0x20000;
            }
        }
    }

    if (D_800B8690 == 0x19) {
        k = 0xD7D4;
        t = (arg0->vz >> 11) + k;
        if (t < 0)
            t = -t;
        t >>= 1;
        k = 0x800;
        d2 = k - t;

        if (d2 > 0 && arg0->vy > (int)0xFFDDA000) {
            D_800BCEB0[0] = D_800BCEB2[0] = D_800BCEAA[0] = D_800BCEAC[0] = d2;
        } else {
            D_800BCEB0[0] = D_800BCEB2[0] = D_800BCEAA[0] = D_800BCEAC[0] = 0;
        }

        SetColorMatrix((short *)&D_800BCEA8);
    }

    if (*(int *)(arg1 + 4) < (int)0xF4674000)
        *(int *)(arg1 + 4) = (int)0xF4674000;
}

void func_8002F864(Unk3F24 *s, int *m, short *o)
{
    int temp;

    s->f5C = 0;
    s->f58 = 0;
    s->f54 = 0;

    if (D_800B8278 & 0x80) {
        if (D_800B8278 & 0x1000) {
            temp = s->f30 * D_800B8360;
            s->z += temp;
        }
        if (D_800B8278 & 0x4000) {
            temp = s->f30 * D_800B8360;
            s->z -= temp;
        }
        if (D_800B8278 & 0x8000) {
            temp = s->f30 * D_800B8360;
            s->x -= temp;
        }
        if (D_800B8278 & 0x2000) {
            temp = s->f30 * D_800B8360;
            s->x += temp;
        }

        if (D_800B8278 & 0x8)
            s->y -= s->f30;
        else if (D_800B8278 & 0x4)
            s->y += s->f30;

        if (D_800B8278 & 0x1) {
            s->f10 = -0x400;
            s->f14 = 0;
            s->f18 = 0;
            func_80060080((int *)&s->f10, m, o);
        } else if (D_800B8278 & 0x2) {
            s->f10 = 0;
            s->f14 = 0;
            s->f18 = 0;
            func_80060080((int *)&s->f10, m, o);
        }
    } else {
        if (D_800B8278 & 0x1000)
            s->f54 = -(D_800B8360 * 6);
        if (D_800B8278 & 0x4000)
            s->f54 = D_800B8360 * 6;
        if (D_800B8278 & 0x8000)
            s->f5C = -(D_800B8360 * 6);
        if (D_800B8278 & 0x2000)
            s->f5C = D_800B8360 * 6;

        if (D_800B8278 & 0x8) {
            s->f30 += 0x800;
            if (s->f30 > 0x90000)
                s->f30 = 0x90000;
        } else if (D_800B8278 & 0x4) {
            s->f30 -= 0x800;
            if (s->f30 < 0)
                s->f30 = 0;
        }

        if (D_800B8278 & 0x1)
            s->f58 = -(D_800B8360 * 6);
        else if (D_800B8278 & 0x2)
            s->f58 = D_800B8360 * 6;
    }

    if (D_800B868C)
        D_800B803C[0x118 / 4] = s->f30 << 9;
}

void func_8002FB6C(int *p) {
    int flags = D_800B8278;
    int r;
    int a0v;
    int a1v;
    unsigned char b;

    if (flags & 0x10) {
        func_80060690(p);
    } else if (flags & 0x40) {
        func_800606C4(p);
    }

    r = func_80026EA8(p);

    a0v = ((p[0] >> 11) + 0x80000) >> 12;
    a1v = (0x81000 - (p[2] >> 11)) >> 12;

    if (a0v < 0) {
        a0v = a0v & 7;
    } else if (a0v >= 0x100) {
        a0v = (a0v & 7) + 0xF8;
    }

    if (a1v < 0) {
        a1v = a1v & 7;
    } else if (a1v >= 0x100) {
        a1v = (a1v & 7) + 0xF8;
    }

    b = D_800B84D8[(a1v << 8) + a0v];
    D_800B7DD0 = r;
    D_800B7D8C = b;

    if (D_800B868C && !D_800B80C0) {
        D_800B803C[7] = r;
    }

    if (r < p[1]) {
        p[1] = r;
        D_800B82E8 = D_800B82E8 + 1;
    }

    if (p[1] < (int)0xF4674000) {
        p[1] = (int)0xF4674000;
    }
}

/* Runs the state machine in D_800B7DB0 for the object at p. State 0 picks
   the next state (6, 5, 3 or 1) from the ground test and the height at 0x28
   and sets up the view words at D_800BC130; states 1, 3 and 5 then update
   the view each frame, and state 5 also emits particles through
   func_80031C9C and func_800327F4. */
int func_8002FCB4(PS *p)
{
    int *q;
    int r;
    int n;
    int *e;
    int i;
    int x;
    int y;
    short ang[2];
    int v[3];

    if (D_800B7DB0 == 0) {
        func_80062E20();
        D_800B7DE4 = 0;
        D_800B868C = 0;
        D_800B80C0 = 0;
        r = func_800266B4(p->f0, &p->f24, 0);
        if (r != 0 || p->f28 < (int)0xFC568000) {
            p->f0 &= ~0x400;
            func_80062984(0x24, 0x60, 0x60);
            func_8005F220(1, 4);
            D_800BC164[0] = p->f24;
            q = D_800BC130;
            D_800BC168[0] = p->f28;
            D_800BC16C[0] = p->f2C;
            if (p->f28 < (int)0xFC568000) {
                D_800B7DB0 = 6;
                p->f110 |= 0x1000000;
                func_800327F4(D_800B803C + 9, 0xC8, 0x50, 0x10);
            } else if (r == 1 || ((D_800B7E18 & 0x10000000) && p->f28 > (int)0xFFFE0000)) {
                D_800B7DB0 = 5;
                p->f110 |= 0x4000000;
                func_800327F4(&p->f24, 0x32, 0x40, 3);
            } else {
                D_800B7DB0 = 3;
                p->f110 |= 0x1000000;
                func_80032394(D_800B803C + 9, 0xC8, 3, 0x700);
            }
            if (D_800B83B4 & 0x400) {
                n = 0x40 - (p->f54 >> 12);
                if (n <= 0)
                    n = 1;
                if (n > 0x3C)
                    n = 0x3C;
                n = D_800B7F70 - n;
                if (n < 0)
                    n += D_800B835C;
                e = (int *)(D_800B8540 + n * 0x480);
                q[0] = e[1];
                q[1] = e[2];
                q[2] = e[3];
            } else if (D_800B7DB0 == 6) {
                D_800B86F0 = 0x2000;
                D_800B8474 = 0x3E8 - (p->f28 >> 11);
            } else if (!(D_800B7E18 & 0x2000000)) {
                D_800B8474 = 0x1770;
                D_800B86F0 = 0x1000;
            }
            q[6] = 0;
            q[5] = 0;
            q[4] = 0;
            func_80027040(q + 4, q, D_800BC790[0] + 9, ang);
            q[4] = ang[0];
            q[5] = ang[1];
            q[6] = 0;
            func_80060080(q + 4, (int *)D_800BC194, (short *)(D_800BC194 + 0x48));
            if (D_800B83B4 & 0x400) {
                q[0xC] = 0x1800;
                func_8006022C((int)(D_800BC194 + 0x48), q + 0xD, q[0xC]);
            } else
                func_800330AC((int)(D_800BC194 - 0x64), (int)(D_800BC790[0] + 9));
        } else {
            q = &p->f24;
            D_800B7DB0 = 1;
            p->f110 |= 0x8000000;
            if (D_800B83B4 & 0x400) {
                p->f34.w[0] = -0x400;
                p->f34.w[1] = 0;
                p->f34.w[2] = 0;
                func_80060080(p->f34.w, p->f88.w, (short *)&p->fD0);
                p->f68 = p->f34;
                p->fAC = p->f88;
                p->fF0 = p->fD0;
                p->f100 = p->fE0;
                q[0xC] = 0xC800;
                func_8006022C((int)&p->fF0, q + 0xD, q[0xC]);
                q = D_800BC130;
                q[0] = p->f24 + 0x1F4000;
                D_800BC134[0] = p->f28 - 0x1F4000;
                D_800BC138[0] = p->f2C + 0x1F4000;
                D_800BC148[0] = 0;
                D_800BC144[0] = 0;
                D_800BC140[0] = 0;
                func_80027040(q + 4, q, &p->f24, ang);
                q[4] = ang[0];
                D_800BC130[6] = 0;
                D_800BC130[5] = ang[1];
                func_80060080(q + 4, q + 0x19, (short *)(q + 0x2B));
                *(Blk36 *)(q + 0x22) = *(Blk36 *)(q + 0x19);
                *(Blk32 *)D_800BC1FC = *(Blk32 *)D_800BC1DC;
            } else {
                if (p->f34.w[0] > 0x100) {
                    p->f34.w[0] = 0x100;
                    func_80060080(p->f34.w, p->f88.w, (short *)&p->fD0);
                }
                if (p->f68.w[0] > 0x100) {
                    p->f68.w[0] = 0x100;
                    func_80060080(p->f68.w, p->fAC.w, (short *)&p->fF0);
                    func_8006022C((int)&p->fF0, q + 0xD, q[0xC]);
                }
                *(Blk100 *)D_800BC130 = *(Blk100 *)q;
                q = D_800BC130;
                q[0] += 0x800000;
                D_800BC130[1] = (((int *)p)[7] + D_800BC134[0]) / 2;
                if (D_800BC130[1] > (int)0xFF448000)
                    D_800BC138[-1] = (int)0xFF448000;
            }
        }
    }

    switch (D_800B7DB0) {
    case 1:
        func_80025D78(0);
        if (func_800266B4(p->f0, &p->f24, 0) != 0) {
            D_800B7DB0 = 0;
            D_800B7DE4 = 0;
            return;
        }
        func_80060690(&p->f24);
        if (D_800B84E0 & 1)
            func_80032394(D_800B803C + 9, 0x50, 0x20, 0x200);
        if (D_800B83B4 & 0x400) {
            p->f34.w[2] += 0x10;
            func_80060080(p->f34.w, p->f88.w, (short *)&p->fD0);
            D_800BC130[0] = p->f24 + 0x1F4000;
            D_800BC134[0] = p->f28 - 0x1F4000;
            D_800BC138[0] = p->f2C + 0x1F4000;
            return;
        }
        q = D_800BC130;
        ((int *)p)[0x5C / 4] += 0xD11;
        D_800BC148[0] = 0;
        D_800BC144[0] = 0;
        D_800BC140[0] = 0;
        func_80027040(q + 4, q, D_800BC790[0] + 9, ang);
        {
            int a = ang[0];
            int b = ang[1];
            D_800BC130[6] = 0;
            q[4] = a;
            D_800BC130[5] = b;
        }
        func_80060080(q + 4, q + 0x19, (short *)(q + 0x2B));
        break;
    case 3:
        func_80025D78(1);
        if (D_800B8230 % 9 == 0)
            func_800327F4(D_800B803C + 9, 0x64, 0x80, 1);
        if (!(D_800B8230 & 7))
            func_80032394(D_800B803C + 9, 0xC8, 3, 0x700);
        if (D_800B83B4 & 0x400) {
            func_80060080(D_800BC140, D_800BC140 + 0x15, (short *)(D_800BC140 + 0x27));
            func_800606C4(D_800BC140 - 4);
        } else
            func_800330AC((int)D_800BC130, 0);
        break;
    case 5:
        func_80025D78(1);
        if (D_800B83B4 & 0x400)
            func_800606C4(D_800BC130);
        else
            func_800330AC((int)D_800BC130, 0);
        if (D_800B7DE4 >= 2 && D_800B7DE4 < 6) {
            for (i = 8; i > 0; i--) {
                x = rand() / 128 % 256 + 0x300;
                y = rand() / 2048 % 16 + 8;
                func_80031C9C(&p->f24, x, y, ((rand() / 10922 % 3 + 2) << 8) | 0x3000078);
            }
        }
        if (D_800B7DE4 >= 0xC) {
            v[1] = p->f28;
            if (D_800B8230 % 3 == 0) {
                v[0] = p->f24 + ((rand() / 256 % 64 * 2 - 0x40) << 11);
                v[2] = p->f2C + ((rand() / 256 % 64 * 2 - 0x40) << 11);
                func_800327F4(v, 0x14, 0x50, 3);
            }
            if (D_800B8230 % 9 == 0) {
                v[0] = p->f24 + ((rand() / 512 % 64 - 0x20) << 11);
                v[2] = p->f2C + ((rand() / 512 % 64 - 0x20) << 11);
                func_800327F4(v, 0x28, 0x40, 3);
            }
        }
        break;
    case 6:
        func_80025D78(1);
        break;
    }
}

/* Per-frame update of an object with an orbiting view: eases f54 towards
   0x18000 and the values at 0x34 and 0x68 towards rest, then, unless a target
   view is set up from D_800BC790[D_800B8688], places the camera words at
   D_800BC130 on a circle around the object driven by D_800B8230. */
void func_80030898(PS *p)
{
    int *q;
    int v;
    int s;
    int a;
    short r[2];

    if (D_800B8230 < 2)
        func_80062E20();
    func_80025D78(1);
    a = p->f54;
    q = (int *)((char *)p + 0x24);
    if (a < 0x18000) {
        if (abs(0x18000 - a) < 0x800)
            p->f54 = 0x18000;
        else
            p->f54 = a + 0x800;
    } else if (a > 0x18000) {
        if (abs(0x18000 - a) < 0x800)
            p->f54 = 0x18000;
        else
            p->f54 = a - 0x800;
    }
    if (D_800B83B4 & 0x4000) {
        q[4] = 0;
        if (abs(q[5]) < 0x400)
            q[5] = 0;
        else
            q[5] = 0x800;
        {
            int t, d;

            t = q[6];
            if (t != 0) {
                d = 0x21;
                if (abs(t) < 0x21)
                    q[6] = 0;
                else {
                    if (t > 0)
                        d = -0x21;
                    q[6] = t + d;
                }
            }
        }
        func_80060080(q + 4, (int *)&p->f88, (short *)&p->fD0);
        ((PQ *)q)->f44 = ((PQ *)q)->f10;
        p->fAC = p->f88;
        p->fF0 = p->fD0;
        p->f100 = p->fE0;
    } else {
        if (!(D_800B83B4 & 0x400) && func_800266B4(p->f0, &p->f24, 0) != 0) {
            p->f18 = 0xFFFF0000;
            D_800B820C = 8;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
            p->f110 &= 0xF0FFFFFF;
            return;
        }
        if ((D_800B820C & 0x10) || D_800B8230 > 0x3C) {
            {
                int t, d;

                t = q[6];
                if (t != 0) {
                    d = 0x21;
                    if (abs(t) < 0x21)
                        q[6] = 0;
                    else {
                        if (t > 0)
                            d = -0x21;
                        q[6] = t + d;
                    }
                } else if (q[1] < -0x1388000) {
                    if (q[4] != 0) {
                        s = abs(q[4]) * 16 >> 10;
                        if (s < 8)
                            s = 8;
                        else if (s > 16)
                            s = 16;
                        v = q[4];
                        if (abs(v) < s)
                            q[4] = 0;
                        else {
                            if (v > 0)
                                s = ~s + 1;
                            q[4] = v + s;
                        }
                    }
                } else if (q[4] != 0x40) {
                    s = abs(0x40 - q[4]) * 16 >> 10;
                    if (s < 8)
                        s = 8;
                    else if (s > 16)
                        s = 16;
                    v = q[4];
                    if (abs(0x40 - v) < s)
                        q[4] = 0x40;
                    else {
                        if (v > 0x40)
                            s = ~s + 1;
                        q[4] = v + s;
                    }
                }
            }
            func_80060080(q + 4, (int *)&p->f88, (short *)&p->fD0);
            {
                int t, d;

                t = q[0x13];
                if (t != 0) {
                    d = 0x21;
                    if (abs(t) < 0x21)
                        q[0x13] = 0;
                    else {
                        if (t > 0)
                            d = -0x21;
                        q[0x13] = t + d;
                    }
                } else if (q[1] < -0x1388000) {
                    if (q[0x11] != 0) {
                        s = abs(q[0x11]) * 16 >> 10;
                        if (s < 8)
                            s = 8;
                        else if (s > 16)
                            s = 16;
                        v = q[0x11];
                        if (abs(v) < s)
                            q[0x11] = 0;
                        else {
                            if (v > 0)
                                s = ~s + 1;
                            q[0x11] = v + s;
                        }
                    }
                } else if (q[0x11] != 0x40) {
                    s = abs(0x40 - q[0x11]) * 16 >> 10;
                    if (s < 8)
                        s = 8;
                    else if (s > 16)
                        s = 16;
                    v = q[0x11];
                    if (abs(0x40 - v) < s)
                        q[0x11] = 0x40;
                    else {
                        if (v > 0x40)
                            s = ~s + 1;
                        q[0x11] = v + s;
                    }
                }
            }
            func_80060080(q + 0x11, (int *)&p->fAC, (short *)&p->fF0);
        }
    }
    if (!(D_800B83B4 & 0x400)) {
        if (!(D_800B820C & 4) || D_800B8230 >= 0x3C)
            goto update; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    } else if (D_800B820C == 0x10) {
update:
        func_8006022C((int)&p->fF0, q + 0xD, q[0xC]);
        func_80060690(&p->f24);
    }
    D_800B868C = 0;
    if ((D_800B83B4 & 0x400) && (D_800B820C & 4)) {
        int *e;

        p->f0 &= ~0x400;
        e = D_800BC790[D_800B8688];
        D_800B8474 = 0xBB8;
        D_800BC164[0] = e[9];
        D_800B86F0 = 0x800;
        D_800BC168[0] = e[10];
        D_800BC16C[0] = e[11];
        q = e + 9;
        if (D_800B8230 < 2)
            func_800330AC((int)(D_800BC164 - 13), (int)q);
        else
            func_800330AC((int)(D_800BC164 - 13), 0);
        return;
    }
    {
        int ang;
        int w;
        int c;
        int *e;

        D_800B80C0 = 0;
        q = D_800BC130;
        ang = D_800B8230;
        ang <<= 3;
        ang &= 0xFFF;
        c = rcos(ang) << 8;
        s = rsin(ang);
        q[0] = p->f24 + c;
        D_800BC134[0] = p->f28 - 0x64000;
        D_800BC138[0] = p->f2C + (s << 8);
        w = ang;
        if (w < 0x400)
            w += 0x1000;
        D_800BC144[0] = 0xC00 - w;
        D_800BC17C[0] = 0;
        D_800BC178[0] = 0;
        D_800BC174[0] = 0;
        if ((D_800B820C & 4) && D_800B8230 < 0x78 && D_800B8688 != 0
            && ((e = D_800BC790[D_800B8688])[0] & 0x100)) {
            func_80027040(q + 0x11, q, e + 9, r);
            D_800BC130[5] = r[1];
        } else
            func_80027040(q + 0x11, q, D_800BC790[0] + 9, r);
        q[4] = r[0];
        q[6] = 0;
        func_80060080(q + 4, (int *)D_800BC194, (short *)(D_800BC194 + 0x48));
    }
}
