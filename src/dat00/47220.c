#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define FILLREC(r) \
        r->f1C = ((int *)r->src->d)[6]; \
        r->f20 = r->src->c; \
        r->f24 = ((int *)r->src->d)[5]; \
        r->f38 = ((int *)r->src->e)[5]; \
        r->f28 = ((int *)r->src->d)[2]; \
        r->f3C = ((int *)r->src->e)[2]; \
        r->f2C = ((int *)r->src->d)[3]; \
        r->f30 = ((int *)r->src->d)[4]; \
        r->f34 = r->src->a; \
        r->f40 = ((int *)r->src->e)[3]; \
        r->f44 = ((int *)r->src->e)[4]; \
        r->f48 = r->src->b;
#define TOSCR(r) \
        *(Ent24 **)0x1F800014 = r->src; \
        *(int *)0x1F800018 = r->f18; \
        *(int *)0x1F80001C = r->f1C; \
        *(int *)0x1F800024 = r->f24; \
        *(int *)0x1F800028 = r->f28; \
        *(int *)0x1F800020 = r->f20; \
        *(int *)0x1F80002C = r->f2C; \
        *(int *)0x1F800030 = r->f30; \
        *(int *)0x1F800034 = r->f34; \
        *(int *)0x1F800038 = r->f38; \
        *(int *)0x1F80003C = r->f3C; \
        *(int *)0x1F800040 = r->f40; \
        *(int *)0x1F800044 = r->f44; \
        *(int *)0x1F800048 = r->f48;
#define ISDIGIT(x) ((x) >= '0' && (x) <= '9')
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))
#define FONTS (*(char **)(D_800B7E14 * 4 + D_800B8008 + 0x180))

#define READ_AXES(tbl) \
    func_8005F430(buf, (tbl) + 0x22); \
    for (i = 0; i < 4; i++) { \
        if (((u8 *)(tbl))[0x40 + i] != 0xFF) { \
            u8 *q = (u8 *)(tbl) + i; \
            D_800B7F1C |= 1 << q[0x40]; \
            if (q[0x40] != 0 && (D_800B8600 & 2)) { \
                D_800BCDD0[q[0x40]] = func_8005F2E4(buf[i]); \
            } else if (q[0x40] != 0 && (D_800B8600 & 4)) { \
                D_800BCDD0[q[0x40]] = func_8005F388(buf[i]); \
            } else { \
                D_800BCDD0[((u8 *)(tbl))[0x40 + i]] = buf[i]; \
            } \
        } \
    }

void func_8005F220(int a, int b) {
    if (D_800B7A1C >= a || D_800B7A1C == 0) {
        D_800B7A1C = a;
        D_800B7A24 = 0;
        D_800B7A20 = b;
    }
}

void func_8005F250(int a) { int s = a & 1; if (s != D_800B7A18) { func_8005F1C4(0, s ? 0x140 : 0x40); D_800B7A18 = s; } }

void func_8005F294(void) { int i = 3; int *p = D_800BCDDC; D_800B83D8 = 0; D_800B7D74 = 0; D_800B7FB0 = 0; D_800B7D78 = 0; D_800B7F1C = 0; for (; i >= 0; i--) *p-- = 0; D_800B8600 = 0; D_800B844C = 0; D_800B7A18 = 0; D_800B7A1C = 0; D_800B7A20 = 0; D_800B7A24 = 0; }

/* Adds a scaled lookup of the half-angle to a (a short angle), clamped to -0x1000..0xFFF. */
short func_8005F2E4(short a) {
    short r = a;
    r += rsin((a / 2) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* As func_8005F2E4, looking up the negated half-angle. */
short func_8005F388(short a) {
    short r = a;
    r += rsin((-(a / 2)) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* Maps four raw axis values through their 4-byte records (min, centre, max,
   dead zone): clamped to min..max, then 0 inside the dead zone and scaled to
   about +-0x1000 outside it. */
void func_8005F430(short *buf, u16 *tbl) {
    int i;
    for (i = 0; i < 4; i++, buf++) {
        u8 *t = (u8 *)tbl + i * 4;
        short lo = t[0];
        short hi = t[2];
        int c, dz, x, r;
        if (*buf < lo)
            *buf = lo;
        if (*buf > hi)
            *buf = hi;
        c = t[1];
        dz = t[3];
        x = (short)(*buf - c);
        if (x > dz)
            r = ((x - dz) << 13) / ((hi - c - dz) * 2) - 1;
        else if (x < -dz)
            r = ((x + dz) << 13) / -((lo - c + dz) * 2);
        else
            r = 0;
        *buf = r;
    }
}

/* Reads the pad for this frame. The controller type in D_800B85E8[0]
 * ('A', '#', 'S', 's') selects the button table and how the four axes are
 * read; buttons end up as bits in D_800B7FB0/D_800B7100 (new presses in
 * D_800B7D78) and the byte-swapped raw words in D_800B8278 (edges in
 * D_800B8078, auto-repeat in D_800B84C0). */
void func_8005F508(void)
{
    short buf[4];
    Blk5F508 unused; /* FAKE(pad): written once and never read; purpose unknown */
    int s0;
    unsigned short s3;
    u16 *s5;
    short *p; /* FAKE(pad): unused local; purpose unknown */
    u8 *q;
    int i;
    int th;
    int k;

    unused = D_80018B40;
    s0 = 0;
    func_8005F050();
    s3 = D_800BC760[0];
    D_800B7F1C = 0;
    buf[0] = D_800BCE28[0][0];
    buf[1] = D_800BCE28[0][1];
    buf[2] = D_800BCE28[0][2];
    buf[3] = D_800BCE28[0][3];
    switch ((unsigned char)D_800B85E8[0]) {
    case 'A':
        {
            int *d;
            k = 3;
            d = D_800BCDDC;
            for (; k >= 0; k--) *d-- = 0;
        }
        s5 = D_800BD2D0;
        D_800B83D8 = 1;
        D_800BC760[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0x4000) s0 |= 0x4000000;
        if (s3 & 0x1000) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case '#':
        D_800B83D8 = 2;
        s5 = D_800BD238;
        READ_AXES(s5);
        if (buf[0] > 0x400) s3 |= 0x4000;
        if (buf[3] > 0x400) s3 |= 0x8000;
        if (buf[2] > 0x400) s3 |= 0x400;
        D_800BC760[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0x2000) s0 |= 0x4000000;
        if (s3 & 0x1000) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        break;
    case 'S':
        {
            u16 *t = D_800BC708;
            if (D_800B7D74 & 8) { D_800B83D8 = 5; s5 = t; } else { D_800B83D8 = 3; s5 = t; }
        }
        READ_AXES(s5);
        th = 0x400;
        if ((s3 & 0x10) || buf[0] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0xC000) s0 |= 0x4000000;
        if (s3 & 0x1000) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case 's':
        D_800B83D8 = 4;
        s5 = D_800BC520;
        READ_AXES(s5);
        th = 0xEAA;
        if ((s3 & 0x10) || buf[0] < -th || buf[2] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th || buf[2] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th || buf[3] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th || buf[3] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0x4000) s0 |= 0x4000000;
        if (s3 & 0x1000) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        if (D_800B8600 & 8) {
            D_800B844C = 0;
            D_800B7A1C = 0;
        } else if (D_800B7A1C != 0 && D_800B84D4 == 0) {
            D_800B844C = (D_800AB42C[D_800B7A1C] & (1 << (D_800B7A24 & 0x1F))) != 0;
            D_800B7A24++;
            if (D_800B7A20 < D_800B7A24) {
                D_800B7A1C = 0;
            }
        } else {
            D_800B844C = 0;
        }
        func_8005F250(D_800B844C);
        break;
    default:
        {
            int *d;
            k = 3;
            d = D_800BCDDC;
            D_800B7100 = 0;
            D_800B83D8 = 0;
            D_800B7FB0 = 0;
            D_800B7D78 = 0;
            D_800B7F1C = 0;
            for (; k >= 0; k--) *d-- = 0;
        }
        return;
    }
    for (k = 0; k < 21; k++, s5++) {
        if (*s5 != 0 && (s3 & *s5)) {
            s0 |= 1 << k;
        }
    }
    {
        int old = D_800B7100;
        D_800B7FB0 = s0;
        D_800B7100 = s0;
        D_800B7D78 = ~old & s0;
    }
    if ((D_800B7D74 & 2) && (D_800B7F1C & 1)) {
        D_800BCDD0[0] = -D_800BCDD0[0];
    }
    if ((D_800B7D74 & 4) && (D_800B7F1C & 2) && D_800BCDD0[1] != 0) {
        D_800BCDD0[1] = ~D_800BCDD0[1];
    }
    if (D_800B8600 & 1) {
        if (D_800B7FB0 & 0x100000) {
            D_800BCDDC[0] = D_800BCDD8;
            D_800BCDD8 = 0;
        } else {
            D_800BCDDC[0] = 0;
        }
    }
    D_800B84C0 = 0;
    {
        int old;
        k = ((u16 *)D_800BC760)[0];
        k = ((k << 8) & 0xFF00) | ((unsigned int)k >> 8);
        k |= ((((u16 *)D_800BC760)[4] << 8) | (((u16 *)D_800BC760)[4] >> 8)) << 16;
        old = D_800B8278;
        D_800B8278 = k;
        D_800B8078 = (k ^ old) & k;
        if (D_800B8078 != 0) {
            D_800B84C0 = D_800B8078;
            D_800B84FC = 0;
        } else if (k != 0) {
            if ((unsigned)++D_800B84FC >= 10 && !((D_800B84FC - 10) & 3)) {
                D_800B84C0 = k;
            }
        }
    }
}

/* Extracts three angles from the short rotation matrix a into the int triple at b. */
void func_8005FF04(short *a, int b)
{
    LBlk16 bufLow;
    LBlk16 bufHigh;
    int v2;
    int v8;
    int v5;

    bufHigh = *(LBlk16 *)D_80018B58;
    ((Mat *)0x1F800098)->s[0] = 0x1000;
    ((Mat *)0x1F800098)->s[1] = 0;
    ((Mat *)0x1F800098)->s[2] = 0;
    ((Mat *)0x1F800098)->s[3] = 0;
    ((Mat *)0x1F800098)->s[4] = 0x1000;
    ((Mat *)0x1F800098)->s[5] = 0;
    ((Mat *)0x1F800098)->s[6] = 0;
    ((Mat *)0x1F800098)->s[7] = 0;
    ((Mat *)0x1F800098)->s[8] = 0x1000;
    v2 = ((Mat *)a)->s[2];
    v8 = ((Mat *)a)->s[8];
    v5 = ((Mat *)a)->s[5];
    RotMatrixY(((int *)b)[1] = ratan2(v2, v8), (Blk32 *)0x1F800098);
    ApplyMatrixLV((int *)0x1F800098, (int *)&bufHigh, (int *)&bufLow);
    TransposeMatrix((int *)a, (int *)0x1F800098);
    ApplyMatrixLV((int *)0x1F800098, (int *)&bufLow, (int *)&bufHigh);
    ((int *)b)[2] = -ratan2(bufHigh.w[1], bufHigh.w[0]);
    ((int *)b)[0] = -ratan2(v5, SquareRoot0(v8 * v8 + v2 * v2));
}

void func_80060080(int *a, int *m, short *o) {
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    func_80060CD4(a[2], (int)m);
    func_80060BD4(a[0], (int)m);
    func_80060C54(a[1], (int)m);
    func_800606F8(m, o);
}

void func_80060110(int *a, short *b) { a[0] = 0x4000; a[4] = 0x4000; a[8] = 0x4000; a[1] = 0; a[2] = 0; a[3] = 0; a[5] = 0; a[6] = 0; a[7] = 0; b[0] = 0x1000; b[1] = 0; b[2] = 0; b[3] = 0; b[4] = 0x1000; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0x1000; }

/* Builds the rotation matrix for the three angles in a, then converts it into out and the short form o. */
void func_80060164(int *a, int *out, short *o, int c) {
    int m[9];
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    func_80060CD4(a[2], (int)m);
    func_80060BD4(a[0], (int)m);
    func_80060C54(a[1], (int)m);
    func_80060D54(out, (int)m);
    func_80060968(a, m, out);
    func_800606F8(out, o);
    func_8005FF04(o, c);
}

/* Sets the draw flags and extents of record a from entry b of the rectangle table. */
void func_8006022C(int a, int *m, int r) {
    SetRotMatrix((void *)a);
    *(int *)0x1F8000B4 = 0;
    *(int *)0x1F8000B0 = 0;
    *(int *)0x1F8000AC = 0;
    SetTransMatrix((int *)0x1F800098);
    *(short *)0x1F800092 = 0;
    *(short *)0x1F800090 = 0;
    *(short *)0x1F800094 = r >> 5;
    RotTrans((short *)0x1F800090, m, (int *)0x1F8000D8);
    m[0] <<= 6;
    m[1] <<= 6;
    m[2] <<= 6;
}

int func_800602DC(int *p, int *q)
{
    int a, b, c, d;
    int t1, t2, t;

    a = rsin(p[0]);
    b = rcos(p[0]);
    rcos(p[1]);
    c = rsin(p[2]);
    d = rcos(p[2]);

    if (b == 0) {
        if (p[0] >= 0)
            p[1] = p[1] + q[2];
        else
            p[1] = p[1] - q[2];

        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));
        p[2] = p[2] + (((q[2] * b) >> 12) - ((q[1] * a) >> 12));
    } else {
        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));

        t1 = (((q[0] * c) >> 12) << 12) / b;
        t2 = (((q[1] * d) >> 12) << 12) / b;
        t = (a << 12) / b;

        p[1] = p[1] + (t1 + t2);

        p[2] = p[2] + (q[2] + (((((q[0] * c) >> 12) * t) >> 12)) + (((((q[1] * d) >> 12) * t) >> 12)));
    }

    if (p[0] > 0x800)
        p[0] -= 0x1000;
    if (p[0] < -0x800)
        p[0] += 0x1000;
    if (p[1] > 0x800)
        p[1] -= 0x1000;
    if (p[1] < -0x800)
        p[1] += 0x1000;
    if (p[2] > 0x800)
        p[2] -= 0x1000;
    if (p[2] < -0x800)
        p[2] += 0x1000;
}

/* Loads the rotation from words 4..6 of a into the GTE with no translation,
   rotates (0, 0, word 12 >> 5) into words 13..15 and scales them by 64. */
void func_8006059C(void *va) {
    int *a = va;
    short *sv = (short *)0x1F800090;
    sv[0] = a[4];
    sv[1] = a[5];
    sv[2] = a[6];
    RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
    SetRotMatrix((void *)0x1F800098);
    *(int *)0x1F8000B4 = 0;
    *(int *)0x1F8000B0 = 0;
    *(int *)0x1F8000AC = 0;
    SetTransMatrix((void *)0x1F800098);
    sv[1] = 0;
    sv[0] = 0;
    sv[2] = a[12] >> 5;
    RotTrans((short *)0x1F800090, a + 13, (int *)0x1F8000D8);
    a[13] <<= 6;
    a[14] <<= 6;
    a[15] <<= 6;
}

void func_80060690(int *p) { p[1] += p[14]; p[0] += p[13]; p[2] += p[15]; }

void func_800606C4(int *p) { p[1] -= p[14]; p[0] -= p[13]; p[2] -= p[15]; }

void func_800606F8(int *m, short *o) { int i, j; for (i = 0; i < 3; i++) { int *q; short *r; for (j = 0, r = o, q = m; j < 3; j++) { *r++ = (short)*q++ >> 2; } m += 3; o += 3; } }

int func_80060748(int a) {
    int i = 47;
    int *p = D_800AB520;

    while (i >= 0) {
        if (a >= *p) {
            return i + 0x3FE8;
        }
        i--;
        p--;
    }
}

void func_8006077C(int *a, int *b)
{
    int v[3];
    int d;

    v[0] = (a[0] << 14) / (d = func_80060748(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]));
    v[1] = (a[1] << 14) / d;
    v[2] = (a[2] << 14) / d;

    d = func_80060748(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    b[0] = (v[0] << 14) / d;
    b[1] = (v[1] << 14) / d;
    b[2] = (v[2] << 14) / d;
}

/* Cross product of a and b (fixed point, >> 14) into out. */
void func_800608C8(int *a, int *b, int *out) {
    out[0] = (a[1] * b[2] - a[2] * b[1]) >> 14;
    out[1] = (a[2] * b[0] - a[0] * b[2]) >> 14;
    out[2] = (a[0] * b[1] - a[1] * b[0]) >> 14;
}

/* Rebuilds the 3x3 matrix m (columns at stride 3) into out: the column picked
   by the last nonzero component of a is passed through func_8006077C, the other
   two are rebuilt from cross products (func_800608C8). Does nothing when a is zero. */
void func_80060968(int *a, int *m, int *out)
{
    int v0[4], v1[4], v2[4], v3[4];
    int off, i;

    if (a[0] == 0 && a[1] == 0 && a[2] == 0)
        return;

    if (a[1] != 0)
        i = 1;
    if (a[0] != 0)
        i = 0;

    if (a[2] != 0)
        i = 2;
    off = i << 2;

    v0[0] = *(int *)(off + (int)m);
    v0[1] = *(int *)(off + (int)m + 0xC);
    v0[2] = *(int *)(off + (int)m + 0x18);
    func_8006077C(v0, v1);

    *(int *)(off + (int)out) = v1[0];
    *(int *)(off + (int)out + 0xC) = v1[1];
    *(int *)(off + (int)out + 0x18) = v1[2];

    i = i - 1;
    if (i < 0)
        i = 2;

    v0[0] = m[i];
    v0[1] = m[i + 3];
    v0[2] = m[i + 6];
    func_800608C8(v0, v1, v2);
    i = i - 1;
    func_8006077C(v2, v0);
    if (i < 0)
        i = 2;

    out[i] = v0[0];
    out[i + 3] = v0[1];
    out[i + 6] = v0[2];

    func_800608C8(v1, v0, v2);
    i = i + 1;
    func_8006077C(v2, v3);
    if (i == 3)
        i = 0;

    out[i] = v3[0];
    out[i + 3] = v3[1];
    out[i + 6] = v3[2];
}

/* Sine of a 4096-unit angle from a quarter-wave table (4096 = 1.0). */
int func_80060B38(int a) {
    a -= (a / 4096) * 4096;
    if (a < 0) a += 0x1000;
    if (a >= 0x800) {
        if (a >= 0xC00) return -D_800AB524[0x1000 - a];
        return -D_800A9524[a];
    }
    if (a >= 0x400) return D_800AB524[0x800 - a];
    return D_800AB524[a];
}

void func_80060BD4(int a, int b) {
    int m[9];
    int x;
    int y;
    x = func_80060B38(0x400 - a);
    y = func_80060B38(a);
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = x;
    m[5] = -y;
    m[6] = 0;
    m[7] = y;
    m[8] = x;
    func_80060D54(m, b);
}

void func_80060C54(int a, int b) {
    int m[9];
    int x;
    int y;
    x = func_80060B38(0x400 - a);
    y = func_80060B38(a);
    m[0] = x;
    m[1] = 0;
    m[2] = y;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = -y;
    m[7] = 0;
    m[8] = x;
    func_80060D54(m, b);
}

void func_80060CD4(int a, int b) {
    int m[9];
    int x;
    int y;
    x = func_80060B38(0x400 - a);
    y = func_80060B38(a);
    m[0] = x;
    m[1] = -y;
    m[2] = 0;
    m[3] = y;
    m[4] = x;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    func_80060D54(m, b);
}

/* Multiplies the 3x3 matrices a and b into the scratchpad at 0x1F8000E0 and stores the result, shifted down by 14, into b. */
void func_80060D54(int *m, int bb) {
    int (*a)[3] = (int (*)[3])m;
    int (*b)[3] = (int (*)[3])bb;
    int (*t)[3] = (int (*)[3])0x1F8000E0;
    int i, j, k;
    for (i = 0; i < 3; i++) {
        for (j = 2; j >= 0; j--) {
            t[i][j] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                t[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            b[i][j] = t[i][j] >> 14;
        }
    }
}

// The program's entry: initialises, then runs the state returned by each
// mode function until one returns 0.
// name: main (calls __main, which GCC emits only at the start of main)
int func_80060E64(void)
{
    int state;

    __main();
    D_800B7D14 = 1;
    func_80062FF0();
    func_8005F508();
    VSync(0);
    state = 2;
    for (;;) {
        D_800B83B0 = D_800B7D14;
        D_800B7D14 = state;
        if (state == 0)
            return;
        switch (state) {
        case 2:
            state = func_8006DBBC();
            break;
        case 3:
            state = func_8007D010();
            break;
        case 4:
            state = func_80029F50();
            break;
        case 5:
            state = func_80069B8C();
            break;
        default:
            state = 0;
            break;
        }
    }
}

/* Formatted text output: %C sets the colour, %F the font, %d/%x/%X print
   numbers with optional width and zero fill, %s a string; two-byte
   character codes go to the wide-glyph routines. */
void func_80060F3C(char *fmt, ...)
{
    char *ap;
    u8 *p;
    char *s7, *s6, *s5;
    int zero;
    char *buf;
    int width;
    u8 c;
    int i, k, n;

    s7 = 0;
    s6 = 0;
    zero = 0;
    buf = (char *)0x1F800180;
    {
        Ent24 *src = ((Rec4C *)D_800B8228)->src;
        char *base = FONTS;
        s5 = base + *(int *)0x1F800024 * 0x1C;
        if (src->e != 0)
            s7 = base + *(int *)0x1F800038 * 0x1C;
        if (src->f != 0)
            s6 = base + ((int *)src->f)[2] * 0x1C;
    }
    p = (u8 *)fmt;
    ap = (char *)&fmt + sizeof(fmt);
    while ((c = *p) != 0) {
        if (c != '%') {
            if ((u8)(c + 0x80) < 0x20) {
                i = (c << 8) | p[1];
                if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                    func_80061B30(i, s7);
                } else if (s6 != 0) {
                    func_800617F0(i, s6);
                }
                p++;
            } else {
                func_80061D14(c, s5);
            }
            p++;
            continue;
        }
        p++;
        if (*p >= '0' && *p <= '9') {
            width = *p - '0';
            p++;
            if (width == 0)
                zero = 1;
            if (ISDIGIT(*p)) {
                width *= 10;
                width += *p - '0';
                p++;
            }
        } else {
            width = 0;
            zero = 0;
        }
        if ((u32)width > 0x20)
            width = 0x20;
        switch (*p) {
        case 'C':
            p++;
            if (ISDIGIT(*p)) {
                int k = *p - '0';
                if (ISDIGIT(p[1])) {
                    p++;
                    k *= 10;
                    k += *p - '0';
                }
                if (k < 0x10) {
                    *(int *)0x1F800010 = k;
                }
            }
            break;
        case 'F':
            p++;
            if (ISDIGIT(*p)) {
                int n = *p - '0';
                if (n < 4) {
#define R ((Rec4C *)D_800B8228)
                    char *base;
                    R->src = D_800B8110 + n;
                    R->f18 = n;
                    FILLREC(R)
                    TOSCR(R)
                    base = FONTS;
                    s5 = base + *(int *)0x1F800024 * 0x1C;
                    if (R->src->e != 0)
                        s7 = base + *(int *)0x1F800038 * 0x1C;
                    else
                        s7 = 0;
                    s6 = 0;
                    if (R->src->f != 0)
                        s6 = FONTS + ((int *)R->src->f)[2] * 0x1C;
#undef R
                }
            }
            break;
        case 'd': {
            int v = va_arg(ap, int);
            int neg;
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                if (width >= 2) {
                    if (zero) {
                        for (i = 0; i < width - 1; i++)
                            func_80061D14('0', s5);
                    } else {
                        { int *sc = (int *)0x1F800000; sc[0] = sc[0] + (width - 1) * sc[0x34 / 4]; }
                    }
                }
                func_80061D14('0', s5);
                break;
            }
            neg = 0;
            if (v < 0) {
                v = -v;
                neg = 1;
            }
            while (v != 0 && i >= 0) {
                buf[i--] = v % 10 + '0';
                v /= 10;
            }
            if (neg == 1)
                buf[i--] = '-';
            if (width != 0 && i >= 0) {
                if (zero) {
                    for (k = 0; k < i + 1; k++)
                        func_80061D14('0', s5);
                } else {
                    { int *sc = (int *)0x1F800000; sc[0] = sc[0] + (i + 1) * sc[0x34 / 4]; }
                }
            }
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                func_80061D14(buf[i], s5);
            break;
        }
        case 'X':
        case 'x': {
            u32 v = va_arg(ap, u32);
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                for (n = 0; n < width; n++)
                    func_80061D14('0', s5);
                break;
            }
            do {
                int d, ch;
                if (i < 0)
                    break;
                d = v & 0xF;
                if ((u32)d < 10)
                    ch = d + '0';
                else if (*p == 'x')
                    ch = d + 'a' - 10;
                else
                    ch = d + 'A' - 10;
                /* FAKE(block): the nested blocks weight this store for the allocator */
                do { do { buf[i--] = ch; } while (0); } while (0);
                v >>= 4;
            } while (v != 0);
            while (i >= 0)
                buf[i--] = '0';
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                func_80061D14(buf[i], s5);
            break;
        }
        case 's': {
            u8 *q = va_arg(ap, u8 *);
            u8 d;
            while ((d = *q) != 0) {
                if ((u8)(d + 0x80) < 0x20) {
                    i = (d << 8) | q[1];
                    if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                        func_80061B30(i, s7);
                    } else if (s6 != 0) {
                        func_800617F0(i, s6);
                    }
                    q++;
                } else {
                    func_80061D14(d, s5);
                }
                q++;
            }
            break;
        }
        default:
            func_80061D14(*p, s5);
            break;
        }
        p++;
    }
}
