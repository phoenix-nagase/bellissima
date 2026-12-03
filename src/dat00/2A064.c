#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define IN_RANGE(x, lo, hi) ((x) >= (lo) && (x) <= (hi))

/* The line primitives of a display block, at 0x458 from its start. */
#define L ((LINE_F3 *)((char *)sp + 0x458))

/* Allocates the two 0x5F0-byte display blocks (D_800B79E0, D_800B79E4) and
   initialises their primitives: 52 sprites in six groups, three triangles
   and seventeen lines, the lines linked in two chains of fading colour. */
void func_80042064(void)
{
    int i;
    int j;
    SPRT *sp;
    SPRT *s;
    LINE_F3 *line;
    POLY_F3 *f;

    D_800B79D0 = 0;
    D_800B79D2 = 0;
    D_800B79D4 = 0;
    D_800B79DC = -1;
    D_800B79D8 = -1;
    D_800B79EC = 0;
    D_800B79F0 = 0;
    D_800B79F4 = 0;

    D_800B79E0[0] = func_8006452C(0xBE0);
    D_800B79E4 = (char *)D_800B79E0[0] + 0x5F0;

    for (i = 0; i < 2; i++) {
        sp = D_800B79E0[i];

        s = &sp[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCA;
        s->v0 = 0;
        s->w = 0xF;
        s->h = 0xF;

        s = &sp[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xA6;
        s->v0 = 0x32;
        s->w = 0xF;
        s->h = 0xF;

        for (j = 0; j < 14; j++) {
            s = &sp[j + 2];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0xF;
            s->h = 0xF;

            s = &sp[j + 16];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;

            s = &sp[j + 30];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;
        }

        for (j = 0; j < 4; j++) {
            s = &sp[j + 44];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 4;
            s->h = 6;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        for (j = 0, f = (POLY_F3 *)((char *)sp + 0x410); j < 3; j++, f++) {
            SetPolyF3(f);
        }

        line = &L[0];
        SetLineF3(line);
        SetSemiTrans(line, 1);

        s = &sp[48];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x22;
        s->w = 0x23;
        s->h = 6;

        s = &sp[49];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x29;
        s->w = 0x1A;
        s->h = 6;

        s = &sp[50];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x30;
        s->w = 0x23;
        s->h = 6;

        s = &sp[51];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0x84;
        s->v0 = 0x98;
        s->w = 0x2F;
        s->h = 6;

        line = &L[1];
        for (j = 0; j < 8; j++, line++) {
            int c1 = 5 >> (j / 2);
            int c2 = 0xC0 >> (j / 2);
            SetLineF3(line);
            SetSemiTrans(line, 1);
            line->tag.r0 = c1;
            line->tag.g0 = c2;
            line->tag.b0 = c1;
            CatPrim((int *)(line - 1), (int)line);
        }

        line = &L[9];
        for (j = 0; j < 8; j++, line++) {
            int c2 = 0xC0 >> (j / 2);
            SetLineF3(line);
            SetSemiTrans(line, 1);
            line->tag.r0 = c2;
            line->tag.g0 = 0;
            line->tag.b0 = 0;
            CatPrim((int *)(line - 1), (int)line);
        }
    }

    D_800B79E8 = 0x14;
}

/* Link two packets that are already chained p0 -> p1 at the head of an
   ordering-table entry (the SDK's addPrims). */
#define addPrims(ot, p0, p1) setaddr(p1, getaddr(ot)), setaddr(ot, p0)

/* Steps the counter D_800B79E8 down (unless D_800B84D4 holds it) and, while
   the display flag is set, links up to four pairs of LINE_F3 corner marks
   around (x, y): on a circle of growing radius for kind 0, on a diagonal
   otherwise. Returns 1 when the counter has run out or is within its last
   four steps. */
int func_800424F0(short x, short y, int kind)
{
    int n;
    int lim;
    int cnt;
    int i;
    int rad;
    int dx;
    int dy;
    int tmp;
    int ndx;
    int ndy;
    short t[16];
    LINE_F3 *q;

    n = D_800B79E8 - 1;
    if (n < 0)
        return 1;

    if (D_800B84D4 == 0)
        D_800B79E8 = n;

    q = (LINE_F3 *)((unsigned char *)D_800B79E0[D_800B7E14] +
        ((D_800B8218 & 0x10000000) ? 0x530 : 0x470));

    n = D_800B79E8;
    lim = n - 4;
    if (lim < 0)
        lim = 0;

    if ((*(int *)D_800B8074 & 2) == 0)
        return lim == 0;

    if (n < 4)
        cnt = n + 1;
    else if (n > 0x10)
        cnt = 0x15 - n;
    else
        cnt = 4;

    for (i = 0; i < cnt; i++) {
        if (kind == 0) {
            tmp = lim + i;
            rad = tmp * 4;
            rad += 10;
            tmp = -tmp;
            tmp <<= 6;
            tmp += 0x200;
            dx = (rcos(tmp) * rad) >> 12;
            dy = (rsin(tmp) * rad) >> 12;
        } else {
            tmp = lim + i * 3;
            rad = tmp * 3;
            rad += 12;
            dx = rad >> 1;
            dy = dx;
        }

        ndx = -dx;
        ndy = -dy;
        t[0] = x + dx;
        t[1] = y + dy;
        t[12] = x + ndx;
        t[13] = y + ndy;
        t[4] = x + dy;
        t[5] = y + ndx;
        t[8] = x + ndy;
        t[9] = y + dx;

        *(int *)&q->x0 = *(int *)&t[12];
        *(int *)&q->x1 = *(int *)&t[8];
        *(int *)&q->x2 = *(int *)&t[0];
        q++;
        *(int *)&q->x0 = *(int *)&t[0];
        *(int *)&q->x1 = *(int *)&t[4];
        *(int *)&q->x2 = *(int *)&t[12];

        addPrims(D_800B7F20, q - 1, q);
        q++;
    }

    return lim == 0;
}

/* Draws three flat triangles from the nine points of D_800AB3C4, rotated by
   a1[2] about a point above the D_800B8720/D_800B8728 centre, unless the
   scaled position in a1 is within a box around the centre. Triangle k is
   left out while bit k of 1 << ((D_800B84E0 >> 2) & 3) is set (the phase
   counted backwards when a1[4] > 0). */
void func_80042768(int *a1)
{
    short v[4];
    short out[18];
    int p0, p1;
    char *obj;
    int cos;
    int sin;
    int x;
    int t3, t2;
    short *src;
    short *dst;
    P_TAG *p;

    p0 = a1[1] * 618 / 1000;
    v[0] = p0;
    p1 = -a1[0] * 618 / 1000;
    v[1] = p1;
    if (abs(v[0]) < 0x8D && abs(v[1]) < 0x5B)
        return;

    obj = (char *)D_800B79E0[D_800B7E14];
    cos = rcos(a1[2]);
    sin = rsin(a1[2]);
    x = -(*(short *)((char *)D_800B8074 + 0x50) + 10);
    t3 = D_800B8720 - ((x * sin) >> 12);
    t2 = D_800B8728 + ((x * cos) >> 12);

    src = D_800AB3C4;
    dst = out;
    for (x = 0; x < 9; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t3 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t2 + (((ax * sin) + (ay * cos)) >> 12);
    }

    if (a1[4] > 0)
        x = 1 << ((3 - (D_800B84E0 >> 2)) & 3);
    else
        x = 1 << ((D_800B84E0 >> 2) & 3);

    *(unsigned int *)(obj + 0x414) = D_800B807C | 0x22000000;
    *(unsigned int *)(obj + 0x418) = *(unsigned int *)(out + 0);
    *(unsigned int *)(obj + 0x41C) = *(unsigned int *)(out + 2);
    *(unsigned int *)(obj + 0x420) = *(unsigned int *)(out + 4);
    p = (P_TAG *)(obj + 0x410);
    if (!(x & 1))
        addPrim(D_800B7F20, p);

    *(unsigned int *)(obj + 0x428) = D_800B807C | 0x22000000;
    *(unsigned int *)(obj + 0x42C) = *(unsigned int *)(out + 6);
    *(unsigned int *)(obj + 0x430) = *(unsigned int *)(out + 8);
    *(unsigned int *)(obj + 0x434) = *(unsigned int *)(out + 10);
    p = (P_TAG *)(obj + 0x424);
    if (!(x & 2))
        addPrim(D_800B7F20, p);

    *(unsigned int *)(obj + 0x43C) = D_800B807C | 0x22000000;
    *(unsigned int *)(obj + 0x440) = *(unsigned int *)(out + 12);
    *(unsigned int *)(obj + 0x444) = *(unsigned int *)(out + 14);
    *(unsigned int *)(obj + 0x448) = *(unsigned int *)(out + 16);
    p = (P_TAG *)(obj + 0x438);
    if (!(x & 4))
        addPrim(D_800B7F20, p);
}

void func_80042B18(int a0)
{
    int x;
    char *obj;
    int cos;
    int sin;
    int t2;
    int t1;
    short out[6];
    short *dst;
    short *src;

    x = (a0 + 0x800) & 0xFFF;
    obj = (char *)D_800B79E0[D_800B7E14];
    cos = rcos(x);
    sin = rsin(x);
    x = ~*(short *)((char *)D_800B8074 + 0x50);
    t2 = D_800B8720 - ((x * sin) >> 12);
    t1 = D_800B8728 + ((x * cos) >> 12);

    dst = out;
    src = D_800AB3E8;
    for (x = 0; x < 3; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t2 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t1 + (((ax * sin) + (ay * cos)) >> 12);
    }

    *(unsigned int *)(obj + 0x45C) = D_800B807C | 0x4A000000;
    *(unsigned int *)(obj + 0x460) = *(unsigned int *)(out + 0);
    *(unsigned int *)(obj + 0x464) = *(unsigned int *)(out + 2);
    *(unsigned int *)(obj + 0x468) = *(unsigned int *)(out + 4);

    addPrim(D_800B7F20, (P_TAG *)(obj + 0x458));
}

/* Scales the vector (a[0], a[1]) into b so that its larger component becomes
   +-c and the other keeps its proportion; zero components stay zero. */
void func_80042CA8(short *a, short *b, short c) {
    int x, y, ax, ay;
    if (a[0] == 0) {
        if (a[1] == 0) {
            b[0] = 0;
            b[1] = 0;
        } else {
            b[0] = 0;
            b[1] = a[1] < 0 ? -c : c;
        }
        return;
    }
    if (a[1] == 0) {
        b[1] = 0;
        b[0] = a[0] < 0 ? -c : c;
        return;
    }
    x = a[0];
    y = a[1];
    ax = abs(x);
    ay = abs(y);
    if (ay < ax) {
        b[1] = y * c / ax;
        b[0] = a[0] < 0 ? -c : c;
    } else {
        b[0] = x * c / ay;
        b[1] = a[1] < 0 ? -c : c;
    }
}

/* Scales a1 by 618/1000 into a screen offset, steps and clamps the
   D_800B79D0/D2 pair, returns 1 when the offset is within a3 / 16 + 1 on
   both axes, and links a sprite at the clamped position. */
int func_80042D9C(int a0, int *a1, int a2, int a3, int arg5)
{
    short v[8];
    short *q;
    int p0, p1;
    int s1;
    char *base;
    P_TAG *p;

    s1 = 0;
    p0 = a1[1] * 618 / 1000;
    v[0] = p0;
    p1 = -a1[0] * 618 / 1000;
    v[1] = p1;
    q = v;
    v[0] = p0 - D_800B79D0 / 16;
    v[1] = p1 - D_800B79D2 / 16;
    func_80042CA8(q, q + 4, a3);
    if (D_800B84D4 != 1) {
        D_800B79D0 = (unsigned short)D_800B79D0 + (unsigned short)v[4];
        D_800B79D2 = (unsigned short)D_800B79D2 + (unsigned short)v[5];
    }
    if (D_800B79D0 < -0x6E0)
        D_800B79D0 = -0x6E0;
    if (D_800B79D0 >= 0x6E1)
        D_800B79D0 = 0x6E0;
    if (D_800B79D2 < -0x5A0)
        D_800B79D2 = -0x5A0;
    if (D_800B79D2 >= 0x5A1)
        D_800B79D2 = 0x5A0;
    v[4] = (unsigned short)D_800B8720 + D_800B79D0 / 16 - 7;
    v[5] = (unsigned short)D_800B8728 + D_800B79D2 / 16 - 7;
    if (abs(v[0]) < a3 / 16 + 1 && abs(v[1]) < a3 / 16 + 1)
        s1 = 1;
    if ((*(int *)D_800B8074 & 2) && (D_800B868C == 1 || D_800B868C == 5)) {
        base = (char *)D_800B79E0[D_800B7E14];
        if (arg5 != 0)
            p = (P_TAG *)base;
        else
            p = (P_TAG *)(base + 0x14);
        *(u32 *)&((SPRT *)p)->x0 = *(u32 *)(v + 4);
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(D_800B7F20, p);
    }
    D_800B79EC = 3;
    return s1;
}

void func_80043088(Rec43088 *r, int count) {
    char *base;
    int i;
    int code;
    SPRT *s;
    int st;

    base = (char *)D_800B79E0[D_800B7E14];
    for (i = 0; i < count; i++, r++) {
        s = (SPRT *)(base + (i * 0x14 + 0x28));
        if (r->flags & 0x10) {
            if (r->flags & 1) {
                D_800B79EC = 1;
                st = D_800B868C;
                code = 0x32B6;
                if (st != 2)
                    goto idle; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
                if (func_800424F0(r->x + 7, r->y + 7, 1) == 0) {
                    D_800B79EC = st;
                    code = 0x3296;
                }
            } else {
                code = 0x12DC;
                if (r->flags & 8)
                    code = 0x3296;
            }
        } else {
            if (r->flags & 1) {
                D_800B79EC = 1;
                st = D_800B868C;
                code = 0xDA;
                if (st == 2) {
                    if (func_800424F0(r->x + 7, r->y + 7, 0) == 0) {
                        D_800B79EC = st;
                        code = 0xBA;
                    }
                } else {
idle:
                    if (D_800B84D4 == 0 && D_800B79E8 != 0)
                        D_800B79E8--;
                }
            } else {
                code = 0x12CC;
                if (r->flags & 8)
                    code = 0xBA;
            }
        }
set:
        if (r->flags & 0x20) {
            code = 0xDFF0;
            if (r->flags & 8)
                code = 0xD0F0;
        }
        if (!(*(int *)D_800B8074 & 2))
            continue;

        code |= D_800B81F0 << 16;
        *(u32 *)&s->x0 = *(u32 *)&r->x;
        *(u32 *)&s->u0 = code;
        if ((r->flags & 3) != 2 || (D_800B84E0 & 1))
            addPrim(D_800B7F20, s);

        if (r->flags & 2) {
            SPRT *q;
            u32 n, div, d, hi;
            u32 k;
            int x, y;

            x = r->x - 4;
            y = (r->y + 0x10) << 16;
            s = (SPRT *)(base + 0x370);
            setaddr(base + 0x3AC, getaddr(D_800B7F20));
            setaddr(D_800B7F20, s);
            n = (u16)(r->num / 10);
            div = 1000;
            q = (SPRT *)(base + 0x370);
            for (k = 0; k < 4;) {
                d = n / div % 10;
                hi = D_800B81F0 << 16;
                if (d != 0 || k >= 3 || div < n)
                    *(u32 *)&q->u0 = (d << 2) | hi;
                else
                    *(u32 *)&q->u0 = hi | 0x30;
                *(u32 *)&q->x0 = x | y;
                k++;
                x += 5;
                q++;
                div /= 10;
            }
        }

        if (r->flags & 0x42) {
            u16 *tp;

            s = (SPRT *)(base + (i * 0x14 + 0x140));
            tp = &D_800AB200[r->icon * 2];
            code = tp[0];
            code |= D_800B81F0 << 16;
            s->w = tp[1];
            *(u32 *)&s->u0 = code;
            s->x0 = r->x - (tp[1] + 3);
            s->y0 = r->y;
            addPrim(D_800B7F20, s);
        }

        if ((r->type != 0 && r->type < 5) || (r->flags & 2)) {
            int c;
            u16 *tp;
            int m;

            tp = &D_800AB350[r->type * 2];
            s = (SPRT *)(base + (i * 0x14 + 0x258));
            *(u16 *)&s->u0 = tp[0];
            m = D_800B8218;
            s->w = tp[1];
            s->x0 = r->x - (tp[1] + 3);
            s->y0 = r->y + 8;
            c = 0x40;
            if (m & 0x10000000) {
                if (!(m & 0x20000000))
                    s->clut = 0x78C0;
                else
                    s->clut = 0x7907;
            } else {
                switch (r->type) {
                case 1:
                    if (!(m & 0x20000000))
                        s->clut = 0x7902;
                    else
                        s->clut = 0x790A;
                    break;
                case 2:
                case 3:
                    if (r->flags & 0x10) {
                        if (!(m & 0x20000000))
                            s->clut = 0x7900;
                        else
                            s->clut = 0x7908;
                    } else {
                        if (!(m & 0x20000000))
                            s->clut = 0x7901;
                        else
                            s->clut = 0x7906;
                    }
                    break;
                case 4:
                    c = D_800B84E0 * 14;
                    if (c % 128 < 0x40)
                        c = c % 64 + 0x40;
                    else
                        c = -0x80 - c % 64;
                    if (!(D_800B8218 & 0x20000000))
                        s->clut = 0x78C0;
                    else
                        s->clut = 0x7907;
                    break;
                default:
                    s->clut = D_800B81F0;
                    break;
                }
            }
            s->tag.r0 = c;
            s->tag.g0 = c;
            s->tag.b0 = c;
            addPrim(D_800B7F20, s);
        }
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define W8074(o) (*(int *)((char *)D_800B8074 + (o)))

/* Builds the list of on-screen targets sorted by distance, picks or cycles
   the selected target (mode 1 next, 2 previous), fills the HUD marker
   records, runs the lock-on test and the related voice and tone cues.
   Returns the selected object index. */
int func_800436D8(int mode, int *outIdx, int *outFlag)
{
    short ang[3];
    int pad20[4];  /* FAKE(pad): frame size; retail leaves sp+0x20..0x2F unused */
    int mat[8];
    Vec436D8 a;
    Vec436D8 b;
    short sv[3];
    short sxy[2];
    int pf[2];
    short r[2];
    Tab436D8 tbl;
    int nOther;
    int lock;
    int minD;
    int best;
    int alt;
    int found;
    int side;
    int side2;
    int n118;
    int n120;
    int n128;
    int best2;
    int dx;
    int dy;
    int min2;
    int n;
    int i;
    int *o;
    Node436D8 *sel;
    Node436D8 *nd;
    Node436D8 *pv;
    Node436D8 *nx;
    Rec43088 *out;
    SPRT *p;
    int x, y, z;

    n = 0;
    minD = 0x7FFFFFFF;
    best = -1;
    alt = -1;
    side = 1;
    side2 = 1;
    sel = D_800B70F8;
    nOther = 0;
    lock = 0;
    found = 0;
    n118 = 0;
    n120 = 0;
    n128 = 0;
    best2 = -1;
    dx = 0;
    dy = 0;
    min2 = 0x7FFFFFFF;
    D_800B79EC = 0;
    /* FAKE(expr): plain int stores; as member stores they let the D_800B79EC store sink below them */
    ((int *)sel)[0] = (int)sel;
    ((int *)sel)[1] = (int)sel;
    ((int *)sel)[2] = 0;
    ((int *)sel)[3] = -1;
    ang[2] = -D_800BC148[0];
    ang[0] = -D_800BC140[0];
    ang[1] = -D_800BC144[0];
    func_8004BB4C(ang, (Blk32 *)mat);
    SetRotMatrix(mat);
    nd = sel + 1;
    SetTransMatrix(D_800AB3A4);

    for (i = 2; i < D_800B80AC + 1; i++) {
        int f;
        int d;
        int rr;
        if (n + nOther >= 0xE)
            break;
        o = D_800BC790[i];
        f = o[0];
        if ((f & 0x180) != 0x180)
            continue;
        if (o[6] <= 0)
            continue;
        if ((f & 0x10020) == 0x20 && o[3] > D_800B8590)
            continue;
        if ((f & 0x40) && (f & 0x60000)) {
            if (o[3] < minD && !(f & 0x20)) {
                if (f & 0x10) {
                    minD = o[3];
                    best = i;
                    side2 = f & 1;
                } else {
                    alt = i;
                }
            }
            if (o[3] <= 0xFFFF && (o[0] & 0x20021) == 0x20001)
                n118++;
        }
        d = o[3];
        if (d > 0x88B8)
            continue;
        x = (o[9] - D_800BC130[0]) >> 11;
        y = (o[10] - D_800BC134[0]) >> 11;
        z = (o[11] - D_800BC138[0]) >> 11;
        if (D_800B868C == 1 || D_800B868C == 5)
            rr = d;
        else if (abs(x) + abs(y) + abs(z) <= 0xAFFF)
            rr = SquareRoot0(x * x + y * y + z * z);
        else
            rr = 0x100000;
        if (rr > 0x7FFF) {
            sv[0] = x >> 2;
            sv[1] = y >> 2;
            sv[2] = z >> 2;
        } else {
            sv[0] = x;
            sv[1] = y;
            sv[2] = z;
        }
        if (RotTransPers(sv, sxy, &pf[0], &pf[1]) <= 0)
            continue;
        if (ABS(sxy[0] - 0xA0) >= 0x91)
            continue;
        if (ABS(sxy[1] - 0x78) >= 0x69)
            continue;
        f = o[0];
        if (f & 0x10) {
            int k;
            if ((f & 0x20040) == 0x20040)
                lock = 1;
            if (i == D_800B79D8) {
                found = 1;
                sel = nd;
                D_800B79D4 = 0;
            }
            pv = D_800B70F8;
            nx = pv->next;
            for (k = 0; k < n; k++) {
                if (nx->key >= o[3])
                    break;
                pv = nx;
                nx = nx->next;
            }
            nd->prev = pv;
            nd->next = nx;
            pv->next = nd;
            nx->prev = nd;
            nd->key = o[3];
            nd->idx = i;
            nd->sx = sxy[0] - 7;
            nd->sy = sxy[1] - 7;
            nd++;
            n++;
        } else {
            nd->key = o[3];
            nd->idx = i;
            nd->sx = sxy[0] - 7;
            nd->sy = sxy[1] - 7;
            nd++;
            nOther++;
        }
        if (o[0] & 0x20000) {
            int ex = sxy[0] - 0xA0;
            int ey = sxy[1] - 0x78;
            int s = abs(dx) + abs(dy);
            if (s < min2) {
                min2 = s;
                best2 = i;
                dx = ex;
                dy = ey;
            }
            n120++;
            if (o[0] & 1)
                n128++;
        }
    }

    if (mode == 0 && D_800B79D8 >= 0 && found == 0) {
        int *t = D_800BC790[D_800B79D8];
        int f = t[0];
        if ((f & 0x1D0) == 0x1D0 && (f & 0x60000) && t[6] > 0) {
            sel = D_800B70F8;
            sel->key = t[3];
            sel->idx = D_800B79D8;
            if (lock != 0 && D_800B84D4 == 0)
                D_800B79D4++;
            if (D_800B79D4 >= 0x1F) {
                D_800B79D8 = -1;
                D_800B79DC = -1;
                D_800B79D0 = 0;
                D_800B79D2 = 0;
                D_800B79D4 = 0;
            }
        } else {
            D_800B79D8 = -1;
            D_800B79DC = -1;
            D_800B79D0 = 0;
            D_800B79D2 = 0;
        }
    }

    if (n != 0) {
        Node436D8 *h = D_800B70F8;
        if (h->idx < 0) {
            nx = h->next;
            pv = h->prev;
            nx->prev = pv;
            pv->next = nx;
        }
        if (mode == 0 && D_800B79D8 < 0 && lock != 0)
            mode = 1;
        switch (mode) {
        case 1:
            nx = sel->next;
            D_800B79D8 = nx->idx;
            found = 1;
            ((S58 *)D_800B7F24)->f[0] &= ~1;
            if (D_800B79D8 != D_800B79DC)
                D_800B79DC = -1;
            break;
        case 2:
            pv = sel->prev;
            D_800B79D8 = pv->idx;
            found = 1;
            ((S58 *)D_800B7F24)->f[0] &= ~1;
            if (D_800B79D8 != D_800B79DC)
                D_800B79DC = -1;
            break;
        }
        if (n >= 2 && mode != 0) {
            D_800B79D0 = 0;
            D_800B79D2 = 0;
        }
    } else if (D_800B79D8 >= 0 && D_800B79D8 != best && mode == 1) {
        D_800B79D8 = best;
        D_800B79D0 = 0;
        D_800B79D2 = 0;
    }
    if (D_800B79D8 >= 0)
        side = D_800BC790[D_800B79D8][0] & 1;

    out = D_800B70FC;
    /* FAKE(var): nx reused as the node cursor; its use here keeps nx, not pv, the register read by nx->next in the insertion loop */
    nx = D_800B70F8 + 1;
    for (i = 0; i < n + nOther; i++, out++, nx++) {
        int k = nx->idx;
        int *t = D_800BC790[k];
        out->x = nx->sx;
        out->y = nx->sy;
        out->type = *(short *)((char *)t + 0x90);
        out->icon = t[2];
        out->flags = 0;
        if (t[0] & 0x10000)
            out->flags = 0x40;
        if (t[0] & 4) {
            int g = out->flags;
            out->flags = g | 0x20;
            if (W8074(0xA4) * 0x6E / 100 >= t[3])
                out->flags = g | 0x28;
        } else {
            int v;
            if (t[0] & 2) {
                out->flags |= 0x10;
                v = W8074(0xAC);
            } else {
                v = W8074(0xA8);
            }
            if (v * 0x78 / 100 >= t[3])
                out->flags |= 8;
        }
        if (k == D_800B79DC)
            out->flags |= 1;
        if (t[0] & 0x800)
            out->flags |= 4;
        if (k == D_800B79D8) {
            out->flags |= 2;
            out->num = t[3];
        }
    }
    func_80043088(D_800B70FC, n + nOther);

    if (D_800B79D8 >= 0) {
        int *pl = D_800BC790[0];
        int *t = D_800BC790[D_800B79D8];
        int lim;
        int *q;
        if (side != 0)
            lim = W8074(0xA8);
        else
            lim = W8074(0xAC);
        /* FAKE(expr): D_800BC790[D_800B79D8] as a shifted integer sum, so no table-address register is shared with the [0] read below (frame size) */
        q = *(int **)((int)D_800BC790 + (D_800B79D8 << 2)) + 9;
        func_8004BBE8(D_800BC790[0] + 9, q, &a);
        if (D_800B868C == 1 || D_800B868C == 5)
            b = a;
        else
            func_8004BBE8(D_800BC130, q, &b);
        if (side != 0 && (D_800B868C == 1 || D_800B868C == 5)) {
            int dd = t[3];
            if (dd <= 0xFFFF && (W8074(0) & 2) && (((S58 *)D_800B7F24)->f[0] & 1) && (!(t[0] & 0x20) || dd < D_800B8590))
                func_80042B18(((S58 *)D_800B7F24)->f[5]);
        }
        if (found == 0 && side != 0) {
            int dd = t[3];
            if (dd <= 0xFFFE && (W8074(0) & 2) && (!(t[0] & 0x20) || dd < D_800B8590))
                func_80042768(b.w);
        }
        if (D_800B79DC < 0) {
            int lm = W8074(0x74);
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < lm && abs(a.w[1]) < lm;
            if (ok != 0 && pl[0x138 / 4] != 0 && !(t[0] & 4)) {
                int rng = W8074(0x78); /* FAKE(var): loaded before the fifth argument is stored, which leaves that store for the delay slot */
                if (func_80042D9C(D_800B79D8, a.w, (int)(b.w), rng, side) != 0) {
                    D_800B79E8 = 0x14;
                    D_800B79DC = D_800B79D8;
                }
            } else {
                D_800B79D0 = 0;
                D_800B79D2 = 0;
            }
        } else {
            D_800B79D0 = 0;
            D_800B79D2 = 0;
        }
        if (D_800B79DC >= 0) {
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < 0xF0 && abs(a.w[1]) < 0xF0;
            if (ok == 0) {
                D_800B79DC = -1;
                D_800B79D0 = 0;
                D_800B79D2 = 0;
            } else {
                r[0] = a.w[1] * 0x26A / 1000;
                r[1] = -a.w[0] * 0x26A / 1000;
                D_800B79D0 = r[0] * 16;
                D_800B79D2 = r[1] * 16;
            }
        }
    } else if (best >= 0 && n == 0 && side2 != 0) {
        /* FAKE(expr): D_800BC790[best] as a shifted integer sum, as above */
        int *t = *(int **)((int)D_800BC790 + (best << 2));
        int *q;
        if (t[3] <= 0xFFFE) {
            q = t + 9;
            func_8004BBE8(D_800BC790[0] + 9, q, &a);
            if (D_800B868C == 1 || D_800B868C == 5)
                b = a;
            else
                func_8004BBE8(D_800BC130, q, &b);
            if (W8074(0) & 2)
                func_80042768(b.w);
        }
    }

    D_800B803C[8] = D_800B79DC;
    if (best >= 0) {
        *outIdx = best;
        *outFlag = side;
    } else {
        *outIdx = alt;
        *outFlag = D_800BC790[i][0] & 1;
    }

    if (D_800B868C != 2 && (W8074(0) & 2)) {
        char *s = D_800B79E0[D_800B7E14];
        if (D_800B8704 & 0x400) {
            p = (SPRT *)(s + 0x3D4);
            p->clut = 0x7900;
            *(int *)(s + 0x3DC) = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            addPrim(D_800B7F20, p);
        } else if (D_800B8704 & 0x800) {
            p = (SPRT *)(s + 0x3E8);
            p->clut = 0x7900;
            *(int *)(s + 0x3F0) = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            addPrim(D_800B7F20, p);
        } else if (D_800B79DC >= 0 && (D_800BC790[D_800B79DC][0] & 0x20000) && (D_800B84E0 & 2)) {
            int c = 0x78C0;
            *(int *)(s + 0x3C8) = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            p = (SPRT *)(s + 0x3C0);
            if (D_800B8218 & 0x20000000)
                c = 0x7907;
            *(short *)(s + 0x3CE) = c;
            addPrim(D_800B7F20, p);
        }
        if (found != 0 && D_800B79D8 >= 0) {
            int *t = D_800BC790[D_800B79D8];
            if (func_8005B5C4(t[3]) < 2 && !(t[0] & 4)) {
                int c;
                p = (SPRT *)(s + 0x3FC);
                *(int *)(s + 0x404) = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x41) << 16);
                c = 0x7900;
                if (D_800B8218 & 0x20000000)
                    c = 0x7908;
                *(short *)(s + 0x40A) = c;
                addPrim(D_800B7F20, p);
            }
        }
    }

    if (D_800B84D4 == 0) {
        if (D_800B79EC == 1) {
            if (D_800BC790[0][5] == 0) {
                if (*(short *)((char *)D_800BC790[D_800B79D8] + 0x90) == 3) {
                    if (D_800BC89C[0] == 5)
                        func_80036170(0xB);
                } else {
                    if (D_800BC89C[0] == 0x14 && D_800BC8A0[0] != D_800B79D8) {
                        func_80036190(0xB);
                        D_800BC89C[1] = D_800B79D8;
                    }
                    if (D_800BC89C[0] == 0x6E && (D_800BC790[D_800B79D8][0] & 1))
                        func_80036190(0xC);
                }
            }
            D_800BC89C[0]++;
        } else {
            D_800BC89C[0] = 0;
            if (D_800BC8A8[0] == 0) {
                if (side != 0 && found == 0 && D_800B79D8 >= 0) {
                    int *t = D_800BC790[D_800B79D8];
                    int dd = t[3];
                    int bits = 0;
                    if (!(t[0] & 0x20) && dd <= 0xD2EF) {
                        int ra = abs(D_800BC790[0][15]);
                        int p1 = ((S58 *)D_800B7F24)->f[7];
                        int p2 = ((S58 *)D_800B7F24)->f[8];
                        int rb;
                        if (ra < 0xE3 && ra < 0xAA) {
                            if (p1 >= 0x2AA)
                                bits = 0x20;
                            else if (p1 < -0x2A9)
                                bits = 0x40;
                        }
                        rb = abs(p2);
                        if (rb < 0xAB) {
                            if (dd >= 0x7530)
                                bits |= 2;
                            else
                                bits |= 1;
                        } else if ((unsigned)(rb - 0x355) < 0x156) {
                            if (p2 > 0)
                                bits |= 8;
                            else
                                bits |= 4;
                        } else if (rb >= 0x755) {
                            bits |= 0x10;
                        }
                        if (bits != 0 && D_800BC8A4[0] != bits) {
                            int snd = 0;
                            int m;
                            tbl = D_80018314;
                            for (i = 0; i < 7; i++) {
                                m = 1 << i;
                                if (bits & m) {
                                    snd = tbl.w[i];
                                    break;
                                }
                            }
                            func_80036190(snd);
                            D_800BC8A4[0] = bits;
                            D_800BC8A8[0] = 0x32;
                        }
                    }
                }
                if (D_800BC8A8[0] == 0)
                    goto done8;  /* FAKE(goto): leaves the nested loops for the common exit done8 */
            }
            if (--D_800BC8A8[0] == 0 && (D_800BC8A4[0] & 0x1F)) {
                if (D_800BC8A4[0] & 0x20)
                    func_80036190(0x1C);
                if (D_800BC8A0[1] & 0x40)
                    func_80036190(0x1D);
            }
        done8:;
        }
        if (n118 == 0) {
            D_800BC8AC[0]++;
        } else {
            if (D_800BC8AC[0] >= 0x1C3)
                func_80036190(7);
            D_800BC8AC[0] = 0;
        }
        if (n120 == 0) {
            D_800BC8B4[0] = 0;
            D_800BC8B0[0]++;
        } else {
            if (D_800BC8B0[0] >= 0x97)
                func_80036190(8);
            D_800BC8B0[0] = 0;
            if ((W8074(4) & 2) && D_800B8230 >= 0x3D) {
                func_80036170(4);
                W8074(4) &= ~2;
            }
            if (n128 != 0 && abs(((S58 *)D_800B7F24)->f[5]) < 0x31C) {
                if (++D_800BC8B4[0] == 0x5A)
                    func_80036190(9);
                if (D_800BC8B4[0] == 0xD2)
                    func_80036190(0xA);
            }
        }
    }

    if (D_800B820C != 1)
        D_800B79EC = 0;
    switch ((unsigned int)D_800B79EC) {
    case 0:
        if (D_800B79F0 != 0)
            func_80062DD0(0x23);
        break;
    case 1:
        if (D_800B79F0 != 1)
            func_80062984(0x23, 0x5C, 0x5C);
        break;
    case 2:
        if (D_800B79F0 != 2)
            D_800B79F4 = 1;
        if (D_800B79F4 == 1)
            func_80062984(0x23, 0x48, 0x48);
        if (D_800B79F4 == 0)
            func_80062DD0(0x23);
        if (D_800B84D4 == 0) {
            if (--D_800B79F4 < 0)
                D_800B79F4 = 1;
        }
        break;
    case 3:
        if (D_800B79F0 != 3)
            D_800B79F4 = 4;
        if (D_800B79F4 == 4)
            func_80062984(0x23, 0x30, 0x30);
        if (D_800B79F4 == 2)
            func_80062DD0(0x23);
        if (D_800B84D4 == 0) {
            if (--D_800B79F4 < 0)
                D_800B79F4 = 4;
        }
        break;
    }
    D_800B79F0 = D_800B79EC;
    if (best2 >= 0)
        D_800B82B8 = SquareRoot0(dx * dx + dy * dy);
    else
        D_800B82B8 = 0x400;
    return D_800B79D8;
}

/* Allocates the two 0x3C0-byte HUD panel prim blocks (D_800B79F8 and
   D_800B79FC) and initialises the primitives of both: two F3 lines, an F4
   and an F2 line in the D_800B807C colour, the sprite groups of the
   readouts (each a pair of fixed sprites and a chain of digit sprites), four
   marker sprites placed from D_80018330, a G4 quad and three tpage words. */
void func_80044F84(void) {
    int i;
    u8 c0;
    u8 c1;
    int j;
    int c, c2, c3, c4;
    int x, y;
    int pad[2]; /* FAKE(pad): unused; the frame is 8 bytes larger than the locals need */
    Panel44F84 *h;
    SprtW *s;

    D_800B79F8[0] = func_8006452C(0x780);
    D_800B79FC = D_800B79F8[0] + 0x3C0;
    c0 = *((u8 *)D_800BC790[0] + 0x2A4);
    c1 = *((u8 *)D_800BC790[0] + 0x2A6);
    for (i = 0; i < 2; i++) {
        h = (Panel44F84 *)D_800B79F8[i];
        SetLineF3((LINE_F3 *)&h->l0);
        h->l0.rgbc = 0x4A10FF10;
        SetLineF3((LINE_F3 *)&h->l1);
        h->l1.rgbc = 0x4A10FF10;
        CatPrim((int *)&h->l0, (int)&h->l1);
        SetLineF4((LINE_F4 *)&h->l2);
        h->l2.xy0 = 0x1A0019;
        h->l2.xy1 = 0x1C0019;
        h->l2.xy2 = 0x1C0052;
        h->l2.xy3 = 0x1A0052;
        c = D_800B807C;
        c |= 0x4E000000;
        h->l2.rgbc = c;
        SetLineF2((LINE_F2 *)&h->l3);
        h->l3.xy0 = 0x1A0035;
        h->l3.xy1 = 0x1C0035;
        c2 = D_800B807C;
        c2 |= 0x42000000;
        h->l3.rgbc = c2;

        s = &h->s[0];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xE0019;
        s->uv = 0x4FD0;
        s->wh = 0x60020;
        s = &h->s[1];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xE0019;
        s->uv = 0x49D0;
        s->wh = 0x60020;
        s = &h->s[2];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->s[6];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xB100E8;
        s->uv = 0x1862;
        s->wh = 0x60020;
        s = &h->s[7];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xB100E8;
        s->uv = 0x3DD0;
        s->wh = 0x60020;
        s = &h->s[8];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->s[25];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->xy = 0xB800F1;
        c3 = c1 << 8;
        c4 = c0 | 0x79040000;
        s->uv = c3 | c4;
        s->wh = 0x2E002E;
        s = &h->s[21];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            x = D_80018330[j].x;
            y = D_80018330[j].y;
            s->r0 = 0xFF;
            s->g0 = 0xFF;
            s->b0 = 0xFF;
            x += 0x108;
            y += 0xC0;
            s->xy = (y << 16) | x;
            s->uv = 0x79017D00;
            s->wh = 0x140007;
        }

        s = &h->s[12];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x1100FC;
        s->uv = 0x9278;
        s->wh = 0xC000C;
        s = &h->s[13];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0xC000C;
            CatPrim((int *)(s - 1), (int)s);
        }

        s = &h->s[17];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xC900CD;
        s->uv = 0xA4AE;
        s->wh = 0x7001E;
        s = &h->s[18];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xC900CD;
        s->uv = 0x90AE;
        s->wh = 0x7001E;
        s = &h->s[19];
        for (j = 0; j < 2; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0xC000C;
            CatPrim((int *)(s - 1), (int)s);
        }

        setlen(&h->tp[0], 1);
        h->tp[0].code = 0xE1000439;
        setlen(&h->tp[1], 1);
        h->tp[1].code = 0xE1000419;
        setlen(&h->tp[2], 1);
        h->tp[2].code = 0xE100041B;

        SetPolyG4((POLY_G4 *)(&h->g));
        h->g.rgbc0 = 0x3A081008;
        h->g.rgbc2 = 0x81008;
        h->g.xy0 = 0x150019;
        h->g.xy1 = 0x150052;
        h->g.xy2 = 0x190019;
        h->g.xy3 = 0x190052;

        s = &h->t[0];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E00F8;
        s->uv = 0xAA50;
        s->wh = 0x60020;
        s = &h->t[1];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E00F8;
        s->uv = 0xA450;
        s->wh = 0x60020;
        s = &h->t[2];
        for (j = 0; j < 5; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->t[7];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E0028;
        s->uv = 0xAA70;
        s->wh = 0x60020;
        s = &h->t[8];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E0028;
        s->uv = 0xA470;
        s->wh = 0x60020;
        s = &h->t[9];
        for (j = 0; j < 5; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }
    }
}

#define LINK2(first, last) setaddr(last, getaddr(D_800B7F20)), setaddr(D_800B7F20, first)

/* Two-sided ramp: a rises to m at half, b falls from m above half. */
static inline int Fade(int v, int m, int half)
{
    int a, b;

    if (v > 0x1000)
        v = 0x1000;
    if (v < 0)
        v = 0;
    if (v < half)
        a = v * m / half;
    else
        a = m;
    if (v > half)
        b = m * (0x1000 - v) / (0x1000 - half);
    else
        b = m;
    return b | a << 8;
}

/* Links the HUD gauge primitives of the current display block into the
   ordering table: number readouts through func_8003DFE4, sprite cluts
   chosen by the D_800B8218 flags, and a gauge whose width and colour fade
   from D_800B8074->f24 and f3C. */
void func_80045710(void)
{
    int *e = D_800BC790[0];
    char *base = D_800B79F8[D_800B7E14];
    char *p;
    char *q;
    Ent8 *d;
    int i;
    int v;
    short h;
    unsigned short clut;

    if (!(D_800B8218 & 0x80000)) {
        p = base + 0x1B0;
        if (D_800B8218 & 0x20000000)
            p = base + 0x1C4;
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(D_800B7F20, p);
    }
    p = base + 0x5C;
    if (D_800B8218 & 0x20000000)
        p = base + 0x70;
    ((SPRT *)p)->clut = D_800B81F0;
    addPrim(D_800B7F20, p);
    p = base + 0x84;
    func_8003DFE4((NumSprt *)p, D_800B81F0 << 16 | 7, 0xE0041, D_800B8074->f24 * 100 / 4096);
    LINK2(p, base + 0xC0);

    if (D_800B868C == 2) {
        p = base + 0x288;
        if (D_800B8218 & 0x20000000)
            p = base + 0x29C;
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(D_800B7F20, p);
        p = base + 0x2B0;
        func_8003DFE4((NumSprt *)p, D_800B81F0 << 16 | 1, 0x780100, D_800B8074->f10 / 1000);
        LINK2(p, base + 0x300);
        p = base + 0x314;
        if (D_800B8218 & 0x20000000)
            p = base + 0x328;
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(D_800B7F20, p);
        p = base + 0x33C;
        func_8003DFE4((NumSprt *)p, D_800B81F0 << 16 | 1, 0x780030, D_800B8074->f14 / 1000);
        LINK2(p, base + 0x38C);
    }

    p = base + 0xD4;
    if (D_800B8218 & 0x20000000)
        p = base + 0xE8;
    ((SPRT *)p)->clut = D_800B81F0;
    addPrim(D_800B7F20, p);
    p = base + 0xFC;
    func_8003DFE4((NumSprt *)p, D_800B81F0 << 16 | 7, 0xB1010C, (0x64000 - D_800B8074->f3C * 100) / 4096);
    LINK2(p, base + 0x138);

    if (!(D_800B8218 & 0x80000)) {
        p = base + 0x1D8;
        func_8003DFE4((NumSprt *)p, D_800B81F0 << 16 | 8, 0xD400D1, e[0x138 / 4]);
        LINK2(p, base + 0x1EC);
    }

    if (!(D_800B8218 & 0x40000)) {
        clut = D_800B81F0;
        p = base + 0x14C;
        if (D_800B8218 & 0x20000) {
            if (D_800B84E0 % 30 < 15) {
                ((SPRT *)(base + 0x14C))->clut = clut;
                addPrim(D_800B7F20, p);
            }
            p = base + 0x160;
            func_8003DFE4((NumSprt *)p, clut << 16 | 6, 0x1100E5, D_800B8074->f28);
            LINK2(p, base + 0x19C);
        } else {
            v = D_800B8074->f2C;
            if (v < 11) {
                if (D_800B8218 & 0x20000000)
                    clut = 0x7907;
                else
                    clut = 0x78C0;
            } else if (v < 31 && (D_800B8218 & 0x200000)) {
                if (D_800B8218 & 0x20000000)
                    clut = 0x7908;
                else
                    clut = 0x7900;
            }
            ((SPRT *)p)->clut = clut;
            p += 0x14;
            func_8003DFE4((NumSprt *)p, clut << 16 | 6, 0x1100E5, abs(D_800B8074->f2C));
            if (!((((u32)(D_800B8074->f2C - 1) < 20 && !(D_800B84E0 & 4)) || (D_800B8218 & 0x40000))
                  && (D_800B8218 & 0x200000))) {
                addPrim(D_800B7F20, p - 0x14);
                LINK2(p, p + 0x3C);
            }
        }
    }

    *(int *)(base + 0x34) = D_800B807C | 0x4E000000;
    addPrim(D_800B7F20, base + 0x30);
    *(int *)(base + 0x50) = D_800B807C | 0x42000000;
    addPrim(D_800B7F20, base + 0x4C);
    d = (Ent8 *)(base + 0x3A0);
    setlen(d, 1);
    d->w = D_800B7F5C << 5 | 0xE1000419;
    addPrim(D_800B7F20, d);
    d++;
    p = base + 0x200;
    for (i = 0; i < D_800B8074->fB0; i++) {
        addPrim(D_800B7F20, p);
        p += 0x14;
    }

    i = D_800B8074->f24;
    if (i > 0x1000)
        i = 0x1000;
    if (i < 0)
        i = 0;
    h = i * 57 / 4096 + 0x19;
    *(short *)(base + 0x274) = h;
    *(short *)(base + 0x284) = h;

    q = base + 0x264;
    i = Fade(D_800B8074->f24, 0xFF, 0x800);
    *(int *)(q + 0xC) = i;
    *(int *)(q + 0x1C) = i;
    if (D_800B8074->f24 >= 0x334 || (D_800B84E0 & 1))
        addPrim(D_800B7F20, q);
    addPrim(D_800B7F20, d);
    d++;

    p = base + 0x250;
    i = Fade(D_800B8074->f3C, 0xFF, 0x800);
    *(int *)(p + 4) = i | 0x66000000;
    if (D_800B8074->f3C >= 0x19A || (D_800B84E0 & 1))
        addPrim(D_800B7F20, p);
    addPrim(D_800B7F20, d);
}

int func_800461F0(Reloc *arg)
{
    Reloc *t = arg;
    int v;
    char *p;

    if (arg->flag) {
        arg->flag = 0;
        arg->p[0] = (char *)arg + (int)arg->p[0];
        arg->p[1] = (char *)arg + (int)arg->p[1];
        arg->p[2] = (char *)arg + (int)arg->p[2];
        arg->p[3] = (char *)arg + (int)arg->p[3];
        arg->p[4] = (char *)arg + (int)arg->p[4];
        arg->p[5] = (char *)arg + (int)arg->p[5];
        arg->p[6] = (char *)arg + (int)arg->p[6];
        arg->p[7] = (char *)arg + (int)arg->p[7];
        arg->p[8] = (char *)arg + (int)arg->p[8];
        arg->p[9] = (char *)arg + (int)arg->p[9];
        arg->p[10] = (char *)arg + (int)arg->p[10];
        arg->p[11] = (char *)arg + (int)arg->p[11];
    }

    p = t->p[0];
    v = *(int *)p;
    p += 4;
    D_800B7F0C = p;
    p = t->p[1];
    D_800B80AC = v;

    v = *(int *)p;
    p += 4;
    D_800B7F34 = p;
    p = t->p[2];
    D_800B80EC = v;

    v = *(int *)p;
    p += 4;
    D_800B817C = p;
    p = t->p[3];
    D_800B8338 = v;

    v = *(int *)p;
    p += 4;
    D_800B8208 = (int)p;
    p = t->p[4];
    D_800B8408 = v;

    v = *(int *)p;
    p += 4;
    D_800B8214 = p;
    p = t->p[5];
    D_800B840C = v;

    v = *(int *)p;
    p += 4;
    D_800B8138 = p;
    p = t->p[6];
    D_800B82B4 = v;

    v = *(int *)p;
    p += 4;
    D_800B7EAC = (int)p;
    p = t->p[7];
    D_800B8024 = v;

    v = *(int *)p;
    p += 4;
    D_800B7F08 = (int)p;
    p = t->p[8];
    D_800B80A8 = v;

    v = *(int *)p;
    p += 4;
    D_800B8004 = v;
    D_800B7E88 = p;

    p = t->p[9];
    D_800B7F64 = (unsigned char *)p;

    p = t->p[10];
    v = *(int *)p;
    p += 4;
    D_800B7ED0 = p;
    p = t->p[11];
    D_800B805C = v;

    v = *(int *)p;
    p += 4;
    D_800B7EC8 = p;
    D_800B8050 = v;

    return v;
}

/* Builds the D_800B8050 0x48-byte records at D_800B7DF4 from the 12-byte
   entries at D_800B7EC8 and their rows of the D_800B7ED0 table, through
   func_8002604C. An entry whose halfword at +10 is nonzero is tied to object
   D_800BC790[n]: its offset is taken relative to that object. */
void func_8004638C(void)
{
    Rec4 tmp;
    int arg[4];
    int res[4];
    int pad[22]; /* FAKE(pad): frame size */
    unsigned int i;
    int ctrl;
    int t1;
    short v;
    unsigned char flags;
    char *in, *out;
    Tbl12 *t;
    Obj170 *s0;

    tmp = D_80018340;

    out = D_800B7DF4;
    in = D_800B7EC8;

    for (i = 0; i < (unsigned int)D_800B8050; i++, in += 0xC, out += 0x48) {
        t = (Tbl12 *)(D_800B7ED0 + *(unsigned char *)(in + 1) * 12);
        flags = *(unsigned char *)in;
        ctrl = 0x400;
        if (flags & 1) ctrl = 0x50000400;
        if (flags & 2) ctrl |= 0x30000000;
        if (flags & 4) ctrl |= 0x01000000;
        t1 = t->f0;
        if (t1 == 0) {
            t1 = 0x100;
            ctrl &= ~0x400;
        }

        v = *(short *)(in + 10);
        if (v == 0) {
            if (flags & 8) ctrl |= 0x04000000;
            *(Rec4 *)(out + 0x38) = tmp;
            func_8002604C(out, ctrl,
                *(unsigned char *)(in + 2), *(unsigned char *)(in + 3),
                *(short *)(in + 4), *(short *)(in + 8), *(short *)(in + 6),
                t1, t->f2, t->f6, t->f4);
            {
                int a = t->f8, b = t->fA;
                *(short *)(out + 0x30) = a;
                *(short *)(out + 0x32) = b;
            }
            *(short *)(out + 0x34) = 0;
        } else {
            func_8002604C(out, ctrl | (v & 0xFF),
                0, 0, 0, 0, 0, t1, t->f2, t->f6, t->f4);
            *(short *)(out + 0x30) = 0;
            *(short *)(out + 0x32) = 0;
            *(short *)(out + 0x34) = 0;
            s0 = (Obj170 *)D_800BC790[*(short *)(in + 10)];
            s0->f15C = i;
            s0->f160 = *(unsigned char *)(in + 1);
            s0->f164 = *(short *)(in + 4) << 11;
            s0->f168 = *(short *)(in + 6) << 11;
            s0->f16C = *(short *)(in + 8) << 11;
            arg[0] = t->f8;
            arg[1] = t->fA;
            arg[2] = 0;
            func_8004BEB4(&s0->x, &s0->f164, arg, res);
            *(int *)(out + 0x38) = res[0] - s0->x;
            *(int *)(out + 0x3C) = res[1] - s0->y;
            *(int *)(out + 0x40) = res[2] - s0->z;
        }
    }
}

/* Copies entry idx of D_800B7F34 (position << 11 into s1, angles into s2),
   first filling its wC from func_80026EA8 for kind 0. Kinds above 2 copy
   nothing. */
void func_8004665C(int idx, int *s1, int *s2)
{
    St_8004665C *p = &((St_8004665C *)D_800B7F34)[idx];
    int buf[4];

    switch (p->b0) {
    case 0:
        if (p->wC == 0) {
            buf[0] = p->w8 << 11;
            buf[2] = p->w10 << 11;
            p->wC = (func_80026EA8(buf) >> 11) + 0x1E;
        }
        break;
    case 1: {
        int *t = D_800BC790[p->b1];
        int v;
        s1[0] += t[9];
        s1[1] += t[10];
        s1[2] += t[11];
        v = s2[1] + t[14];
        s2[1] = v;
        if (v < -0x800) {
            s2[1] = v + 0x1000;
        } else if (v >= 0x800) {
            s2[1] = v - 0x1000;
        }
        break;
    }
    case 2:
        break;
    default:
        return;
    }

    s1[0] = p->w8 << 11;
    s1[1] = p->wC << 11;
    s1[2] = p->w10 << 11;
    s2[0] = p->h2;
    s2[1] = p->h4;
    s2[2] = p->h6;
}

void func_80046804(int i) { S58 *p = (S58*)D_800B7F24 + i; p->f[1] = -1; p->f[3] = -1; p->f[0] = 0; p->f[2] = 0; p->f[4] = 0; p->f[6] = 4; }

void func_80046844(int *arg0)
{
    struct Unk_80046844 { int w[4]; } a, b;
    unsigned char *p = (unsigned char *)arg0;
    int *pa = (int *)&D_80018340;
    int *pb = (int *)D_80018350;
    unsigned char *r;
    int *q;
    int i;

    a = *(struct Unk_80046844 *)pa;
    b = *(struct Unk_80046844 *)pb;

    r = (unsigned char *)D_800B803C;
    q = (int *)(p + 0x24);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0xC) = func_800265A4((int *)(r + 0x24), q);
    *(int *)(p + 0x1C) = 0;
    *(int *)(p + 0x20) = -1;

    *(struct Unk_80046844 *)(p + 0x44) = a;
    *(struct Unk_80046844 *)(p + 0x78) = a;

    *(int *)(p + 0x54) = 0;
    p[0x8A] = 1;
    *(int *)(p + 0x10C) = 0;
    *(int *)(p + 0xA4) = 0;
    p[0x89] = 0;

    for (i = 5; i >= 0; i--)
        ((short *)(p + 0xA8))[i] = 0;
    for (i = 3; i >= 0; i--)
        ((short *)(p + 0xE4))[i] = 0;

    *(int *)(p + 0xB4) = 0;
    *(int *)(p + 0xA0) = 0;
    *(int *)(p + 0xC8) = 0;
    *(int *)(p + 0xCC) = 0;
    *(int *)(p + 0xD0) = 0;

    *(struct Unk_80046844 *)(p + 0xF8) = b;

    *(int *)(p + 0x108) = 0x1000;
    *(int *)(p + 0x110) = 0x800;
    *(int *)(p + 0xEC) = 0;
    *(int *)(p + 0xF0) = 0;
    *(int *)(p + 0xF4) = 0;
    *(int *)(p + 0xD8) = 0;
    *(int *)(p + 0xB8) = 0;

    *(struct Unk_80046844 *)(p + 0x114) = a;
    *(struct Unk_80046844 *)(p + 0x124) = a;
    *(struct Unk_80046844 *)(p + 0x134) = a;
    *(struct Unk_80046844 *)(p + 0x144) = a;

    *(int *)(p + 0x158) = 0x18000;
    *(int *)(p + 0x154) = 0;
    *(int *)(p + 0x15C) = -1;
    *(int *)(p + 0x160) = 0;

    *(struct Unk_80046844 *)(p + 0x164) = a;
}

void func_80046A80(char *p, unsigned char *q) {
    unsigned int *e;
    char *f;

    *(short *)(p + 0x92) = q[0xE];
    *(short *)(p + 0x94) = q[0x10];
    e = (unsigned int *)(D_800B8138 + q[0x10] * 0x34);
    f = (char *)D_800B8208 + q[0xE] * 0x1C;
    if (e[0] == 2 || e[0] == 4) {
        *(int *)p |= 0x20;
    }
    switch (e[0]) {
    case 0:
        p[0x8B] = 0;
        break;
    case 1:
    case 2:
        p[0x8B] = 1;
        break;
    case 3:
    case 4:
        p[0x8B] = 2;
        break;
    case 5:
        p[0x8B] = 3;
        break;
    case 6:
        p[0x8B] = 4;
        break;
    case 7:
        p[0x8B] = 5;
        break;
    case 8:
        p[0x8B] = 6;
        break;
    case 9:
        p[0x8B] = 7;
        break;
    }
    if ((unsigned char)p[0x8B] == 5 || (unsigned char)p[0x8B] == 8) {
        p[0x8A] = 9;
        *(int *)(p + 0x54) = 0;
        *(int *)(p + 0x10C) = 0;
        *(int *)(p + 0x110) = 0x200;
        *(int *)(p + 0x158) = 0;
    } else {
        *(int *)(p + 0x54) = e[2];
        *(int *)(p + 0x10C) = e[2];
    }
    *(int *)(p + 0xD0) = *(unsigned short *)(f + 0x12);
    func_8004665C(q[0xA], (int *)(p + 0xF8), (int *)(p + 0x34));
}

void func_80046BE8(char *p, unsigned char *q) {
    unsigned char b = q[0xE];
    if (b != 0xFF) {
        *(short *)(p + 0x92) = b;
    } else {
        *(short *)(p + 0x92) = -1;
    }
    *(short *)(p + 0x94) = 0;
    b = q[0xE];
    if (b != 0xFF) {
        {
        S36 *e = (S36 *)D_800B8214 + b;
        *(int *)(p + 0xD0) = e->f[7];
    }
    } else {
        *(int *)(p + 0xCC) = 0;
        *(int *)(p + 0xD0) = 0;
    }
    *(int *)(p + 0x54) = 0;
    *(int *)(p + 0x10C) = 0;
    *(int *)(p + 0xF8) = 0;
    *(int *)(p + 0xFC) = 0;
    *(int *)(p + 0x100) = 0;
}

/* Fills in an actor from its 20-byte placement record q: the flag word from
   the kind (q[8]) and behaviour (q[0xF]) bytes, the kind-specific fields
   (func_80046A80 or func_80046BE8), position and heading from point q[9],
   then the remaining bytes and words of the record. i is the actor's index. */
void func_80046C58(char *p, unsigned char *q, int i)
{
    int t;
    unsigned char b;

    *(int *)p = 0x7D0;
    if (IN_RANGE(q[8], 0, 1) || q[8] == 4 || q[8] == 7) {
        *(int *)p |= 1;
    }
    if (q[8] == 2 || q[8] == 5 || q[8] == 8 || q[8] == 3 || q[8] == 6 || q[8] == 9) {
        *(int *)p |= 2;
    }
    if (IN_RANGE(q[8], 0, 1) || IN_RANGE(q[8], 2, 3)) {
        *(int *)p &= ~0x10;
        t = 0x10000;
    } else if (IN_RANGE(q[8], 7, 8) || IN_RANGE(q[8], 9, 10) || IN_RANGE(q[8], 11, 12)) {
        t = 0x20000;
    } else {
        t = 0x40000;
    }
    *(int *)p |= t;
    if (q[0xF] == 4 || q[0xF] == 9 || q[0xF] == 0xE || q[0xF] == 0x13) {
        *(int *)p |= 0x800;
    }
    if (IN_RANGE(q[0xF], 5, 6) || IN_RANGE(q[0xF], 7, 8) || q[0xF] == 9) {
        *(int *)p &= ~0xC0;
    }
    if (IN_RANGE(q[0xF], 10, 11) || IN_RANGE(q[0xF], 12, 13) || q[0xF] == 14) {
        *(int *)p &= ~0x10;
    }
    if (IN_RANGE(q[0xF], 15, 16) || IN_RANGE(q[0xF], 17, 18) || q[0xF] == 19) {
        *(int *)p |= 4;
    }
    if (*(int *)p & 1) {
        func_80046A80(p, q);
    }
    if (*(int *)p & 2) {
        *(int *)p |= 0x1000000;
        func_80046BE8(p, q);
    }
    *(short *)(p + 0x9C) = q[0xD];
    *(short *)(p + 0x9E) = *(unsigned short *)q;
    if ((*(int *)p & 2) && *(unsigned short *)q != 0) {
        V16 v = D_80018340; /* FAKE(pad): unused local; purpose unknown */
        func_8004665C(q[9], (int *)(p + 0x24), (int *)(p + 0x34));
        *(V16 *)(p + 0x68) = *(V16 *)(p + 0x34);
        *(V16 *)(p + 0x58) = *(V16 *)(p + 0x24);
        func_8004BEB4(D_800BC790[*(short *)(p + 0x9E)] + 0x24 / 4, (int *)(p + 0x58), (int *)(p + 0x68), (int *)(p + 0x24));
    } else {
        func_8004665C(q[9], (int *)(p + 0x24), (int *)(p + 0x34));
        *(V16 *)(p + 0x68) = *(V16 *)(p + 0x34);
        func_8006059C(p + 0x24);
    }
    *(int *)(p + 8) = q[0xC];
    if (q[0xB] != 0xFF) {
        *(int *)(p + 4) = q[0xB];
    } else {
        *(int *)(p + 4) = 0;
        *(int *)p &= ~0x400;
    }
    {
        unsigned char c = q[0xF];
        if (c < 20) {
            *(short *)(p + 0x90) = c % 5;
        } else {
            *(short *)(p + 0x90) = c - 15;
        }
    }
    *(short *)(p + 0x8E) = *(unsigned short *)(q + 4);
    *(int *)(p + 0x18) = *(unsigned short *)(q + 6);
    b = q[0x11];
    if (b != 0xFF) {
        *(short *)(p + 0x96) = b;
    } else {
        *(short *)(p + 0x96) = -1;
    }
    b = q[0x12];
    if (b != 0xFF) {
        *(short *)(p + 0x98) = b;
    } else {
        *(short *)(p + 0x98) = -1;
    }
    switch (q[0x13]) {
    case 0:
        p[0x88] = 0;
        *(int *)p &= ~0x300;
        break;
    case 1:
        p[0x88] = 0;
        *(int *)p &= ~0x200;
        break;
    case 2:
        p[0x88] = 1;
        *(int *)p &= ~0x200;
        break;
    case 3:
        p[0x88] = 2;
        *(int *)p &= ~0x200;
        break;
    case 5:
        p[0x88] = 3;
        *(int *)p &= ~0x200;
        break;
    default:
        p[0x88] = 2;
        break;
    }
    switch (*(unsigned short *)(q + 2)) {
    case 0:
        break;
    case 1:
        *(int *)p |= 0x4000;
        break;
    case 2:
        *(int *)p |= 0x8000;
        break;
    case 3:
        *(int *)p |= 0xC000;
        break;
    case 4:
        *(int *)p |= 0x8000000;
        break;
    case 5:
        *(int *)p |= 0x8004000;
        break;
    case 6:
        *(int *)p |= 0x8008000;
        break;
    case 7:
        *(int *)p |= 0x800C000;
        break;
    }
    *(short *)(p + 0x8C) = i;
    func_80046804(i);
}

void func_800471DC(char *p, char *src, int arg) {
    int i = *(short *)(p + 0x8C);
    char *e = D_800B7F0C + i * 20;
    func_80046844((int *)p);
    func_80046C58(p, (unsigned char *)e, i);
    *(V16 *)(p + 0x24) = *(V16 *)src;
    *(int *)(p + 0x34) = 0;
    *(int *)(p + 0x38) = arg;
    *(int *)(p + 0x3C) = 0;
    *(V16 *)(p + 0x68) = *(V16 *)(p + 0x34);
    func_8006059C(p + 0x24);
    *((char *)D_800B71A8 + i + 0x863) = 0x80;
    *(int *)p |= 0x200000;
}

/* Start-of-mission setup: fills two tables in D_800B71A8 with 0xFF, clamps
   its word 0x20 to 0..2 into D_800B8398 and sets D_800B8590 from it,
   initialises the entries of D_800BC790, flags the ones the selection in
   D_800B71A8 names, sets the per-mission words D_800BC890..D_800BC8D0 by
   D_800B8690, then passes a nine-word block (two words from tables indexed
   by D_800B8690) to func_80068F54 and calls func_80068DD4. */
void func_800472CC(void)
{
    Tab472CC a;
    Tab472CC b;
    Arg472CC c;
    int i;
    int s6;
    char *s3;
    int *s4;
    int *p;
    int v;

    s6 = D_800B8690;
    *(int *)(D_800B71A8 + 0x5C) = 1;
    for (i = 0; i < 0x40; i++) {
        *(D_800B71A8 + i + 0x864) = 0xFF;
    }
    for (i = 0; (unsigned)i < 0x800; i++) {
        *(D_800B71A8 + i + 0x64) = 0xFF;
    }
    D_800B82B8 = 0x400;
    D_800B84AC = 0;
    ((Work71A8 *)D_800B71A8)->w[0x54 / 4] = 0;
    ((Work71A8 *)D_800B71A8)->w[0x50 / 4] = 0;
    ((Work71A8 *)D_800B71A8)->w[0x58 / 4] = 0;
    D_800B8398 = ((Work71A8 *)D_800B71A8)->w[0x20 / 4];
    if (D_800B8398 < 0) {
        D_800B8398 = 0;
    }
    if (D_800B8398 > 2) {
        D_800B8398 = 2;
    }
    D_800B8550 = 0;
    switch (D_800B8398) {
    case 0:
        D_800B8590 = 0xDEA8;
        break;
    case 1:
        D_800B8590 = 0x7530;
        break;
    case 2:
        D_800B8590 = 0x4E20;
        break;
    }
    D_800B7F30 = (int)D_800BC100[0];
    func_800461F0(D_800BC100[0]);
    s3 = D_800B7F0C;
    D_800B7F24 = func_8006452C((D_800B80AC + 2) * 0x58);
    s4 = D_800B803C;
    func_80060110(s4 + 0x22, (short *)(s4 + 0x34));
    s4[0] = 0x10741;
    s4[3] = 0;
    s4[5] = 0;
    s4[8] = -1;
    func_8004665C(s3[9], s4 + 9, s4 + 13);
    func_80046804(0);
    D_800B71A8[0x864] = 0x80;
    for (i = 2, s3 += 0x14; i < D_800B80AC + 1; i++, s3 += 0x14) {
        int *p = D_800BC790[i];
        func_80046844(p);
        func_80046C58((char *)p, (unsigned char *)s3, i);
        *(D_800B71A8 + i + 0x863) = 0x80;
    }
    {
        int *q = D_800BC790[1];
        q[0] = 0;
        q[5] = 0;
        q[3] = 0;
        q[7] = 0;
        q[8] = -1;
    }
    func_80046804(1);
    func_8004638C();
    D_800B8284 = D_800B7F64[0x49];
    D_800B7D70 = D_800B7F64[0x4A];
    D_800B8010 = D_800B7F64[0x4B];
    D_800B8088 = D_800B7F64[0x4C];
    D_800B809C = 1;
    {
    int *t = s4 + 2;
    v = *t;
    }
    if (v == 9 || v == 14 || v == 15 || v == 23) {
        s4[0] |= 0x20;
    }
    D_800B86DC = -1;
    if (D_800B7F64[0x42] != 0) {
        for (i = 0; i < D_800B7F64[0x42]; i++) {
            int *p = D_800BC790[D_800B7F64[0x43] + i];
            if (i != *(int *)(D_800B71A8 + 0x40)) {
                ((Obj472CC *)p)->w[0] &= ~0x100;
            } else {
                char *q;
                int t = D_800B8264;
                ((char *)p)[0x88] = 2;
                ((Obj472CC *)p)->w[0] |= 0x300;
                ((Obj472CC *)p)->w[1] = t;
                q = D_800B71A8;
                if (*(int *)(q + 0x3C) >= 0) {
                    p[2] = *(int *)(q + 0x3C);
                    v = *(int *)(q + 0x3C);
                    if (v == 9 || v == 14 || v == 15 || v == 23) {
                        p[0] |= 0x20;
                    } else {
                        p[0] &= ~0x20;
                    }
                }
                D_800B86DC = D_800B7F64[0x43] + i;
            }
        }
    }
    D_800B86FC = -1;
    if (D_800B7F64[0x44] != 0) {
        for (i = 0; i < D_800B7F64[0x44]; i++) {
            int *p = D_800BC790[D_800B7F64[0x45] + i];
            if (i != *(int *)(D_800B71A8 + 0x44)) {
                ((Obj472CC *)p)->w[0] &= ~0x100;
            } else {
                ((char *)p)[0x88] = 2;
                ((Obj472CC *)p)->w[0] |= 0x300;
                D_800B86FC = D_800B7F64[0x45] + i;
            }
        }
    }
    for (i = 16; i >= 0; i--) {
        (D_800BC8D0 - 16)[i] = 0;
    }
    switch (s6) {
    case 9:
        D_800BC8C4[0] = 0x48;
        D_800BC8C8[0] = 3;
        D_800BC8C0[0] = 0x4B;
        D_800BC8BC[0] = 0x4D;
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 12:
        D_800BC8C4[0] = 0x3D;
        D_800BC8C8[0] = 4;
        break;
    case 13:
        D_800BC8C4[0] = 0x3E;
        D_800BC8C8[0] = 1;
        {
        int k = rand() / 1024 % 32 & 7;
        ((short *)D_800BC790[2 + k])[0x4B] = k;
        }
        break;
    case 17:
        D_800BC8C4[0] = 0x40;
        D_800BC8C8[0] = 4;
        break;
    case 22:
        D_800BC8C4[0] = 0x51;
        D_800BC8C8[0] = 2;
        D_800BC8C0[0] = 0x54;
        D_800BC8BC[0] = 0x57;
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 25:
        D_800BC790[2][0] |= 4;
        break;
    case 27:
        D_800BC8C4[0] = 0x5F;
        D_800BC8C8[0] = 4;
        D_800BC8C0[0] = 0x62;
        D_800BC8BC[0] = 0x65;
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 31:
        D_800BC8BC[0] = 0x6F;
        break;
    case 32:
        {
        int *q = D_800BC790[2];
        D_800BC8C4[0] = 0x68;
        D_800BC8C8[0] = 1;
        D_800BC8D0[0] = 0xE;
        q[13] = 0x3FF;
        ((char *)q)[0x8A] = 9;
        q[22] = 0;
        q[23] = 0;
        q[24] = 0;
        q[21] = 0;
        q[67] = 0;
        q[86] = 0;
        q[0] |= 0x100000;
        }
        break;
    case 33:
        D_800BC8C8[0] = 1;
        D_800BC8D0[0] = 0xF;
        D_800BC8BC[0] = 0x78;
        for (i = 3; i < 8; i++) {
            *D_800BC790[i] |= 0x200000;
        }
        break;
    }
    a = D_80018360;
    b = D_800183A4;
    c = D_800183E8;
    if ((unsigned)(s6 - 1) < 33) {
        c.v[0] = a.v[s6];
        c.v[1] = b.v[s6];
    }
    if (func_80068F54(&c, 9) == 0) {
        printf(D_8001840C);
    }
    if (D_800B8690 != 0x21) {
        func_80068DD4(0, 0xBB8, 0x40);
    } else {
        func_80068DD4(0, 0x800, 0x40);
    }
    if (D_800B7D14 == 4) {
        func_80068DD4(1, 1, 0);
    } else if (*(int *)(D_800B71A8 + 0x4C) & 0x1000) {
        func_80068DD4(1, 0, 4);
    }
}
