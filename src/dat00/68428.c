#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Queues string a0 as sprites at (x, y) in the font chosen by D_800B83A8
   ('@' tabs to 8 pixels, '\n' starts a new line); returns the width of the
   widest line. */
int func_80080428(int a0, int x, int y)
{
    unsigned char *font;
    unsigned char *str = (unsigned char *)a0;
    int c, k, i, x0, maxx, clut, w; /* FAKE(pad): unused local; purpose unknown */
    SPRT *p;

    maxx = 0;
    *(int *)(0x1F800000 + 0x2C) = 0;
    clut = 0x7A88;
    switch (D_800B83A8) {
    case 0:
        font = D_800AECA4;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x30) = 0;
        *(int *)(0x1F800000 + 0x20) = 0xE;
        break;
    case 1:
        font = D_800AED00;
        *(int *)(0x1F800000 + 0x30) = 0x2A;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x20) = 0x14;
        break;
    case 2:
        font = D_800AEE70;
        *(int *)(0x1F800000 + 0x30) = 0xC0;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x20) = 0x10;
        break;
    case 3:
        font = D_800AEDB8;
        *(int *)(0x1F800000 + 0x30) = 0x66;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x20) = 0x10;
        break;
    case 4:
        font = D_800AEE14;
        *(int *)(0x1F800000 + 0x30) = 0x86;
        *(int *)(0x1F800000 + 0x34) = 6;
        *(int *)(0x1F800000 + 0x2C) = 0;
        *(int *)(0x1F800000 + 0x20) = 0xC;
        break;
    case 5:
        font = D_800AEE70;
        *(int *)(0x1F800000 + 0x30) = 0x50;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x2C) = 0;
        *(int *)(0x1F800000 + 0x20) = 0x10;
        break;
    case 6:
        font = D_800AEE70;
        *(int *)(0x1F800000 + 0x30) = 0x30;
        *(int *)(0x1F800000 + 0x34) = 8;
        *(int *)(0x1F800000 + 0x20) = 8;
        break;
    }
    i = 0;
    x0 = x;
    clut += D_800B83AC;
    for (; (c = str[i]) != 0; i++) {
        if ((unsigned)(c - 0x21) < 0x5E) {
            if (c == 0x40) {
                x = (x / 8 + 1) * 8;
                continue;
            }
            w = font[c - 0x21];
            c = (c - 0x21) * 8;
            p = (SPRT *)(D_800B7EF0[D_800B7E14] + D_800B8158 * 20);
            p->u0 = *(int *)(0x1F800000 + 0x2C) + c;
            p->v0 = *(int *)(0x1F800000 + 0x30) + (c >> 8) * *(int *)(0x1F800000 + 0x20);
            p->x0 = x;
            p->y0 = y;
            p->w = *(int *)(0x1F800000 + 0x34);
            p->h = *(int *)(0x1F800000 + 0x20);
            if (D_800B8548 > 0) {
                if (str[i + 1] == 0) {
                    y -= *(int *)(0x1F800000 + 0x20) / 2;
                    p->clut = 0x7A8A;
                } else if (str[i + 2] == 0) {
                    p->clut = 0x7A89;
                } else {
                    p->clut = clut;
                }
            } else {
                p->clut = clut;
            }
            if (D_800B80CC == 1)
                x += w;
            else
                x += *(int *)(0x1F800000 + 0x34);
            if (D_800B85A0 > 0) {
                if (D_800B8158 != 0 && i == D_800B85A0 - 1)
                    CatPrim((int *)(p - 1), (int)p);
                if (i == D_800B85A0 - 1)
                    D_800B8158++;
            } else {
                if (D_800B8158 != 0)
                    CatPrim((int *)(p - 1), (int)p);
                D_800B8158++;
            }
        } else if (c == '\n') {
            y += *(int *)(0x1F800000 + 0x20) + *(int *)(0x1F800000 + 0x20) / 3;
            if (maxx < x)
                maxx = x;
            x = x0;
        } else if (c == ' ') {
            if (D_800B80CC == 1)
                x += font[0x5A];
            else
                x += *(int *)(0x1F800000 + 0x34);
        }
    }
    if (maxx < x)
        maxx = x;
    return maxx - x0;
}

int func_8008085C(int a, int b, int c, int d) { unsigned char *p = (unsigned char *)(a + d); unsigned char s = *p; *p = 0; D_800B8548 = d; func_80080428(a, b, c); D_800B8548 = 0; *p = s; return s == 0; }

/* Draw string a at (b, c) with D_800B85A0 set to d during the call; returns
   1 when the string ends at a[d], 2 otherwise (also when d is 0). */
int func_800808A8(int a, int b, int c, int d) {
    if (d == 0)
        return 2;
    D_800B85A0 = d;
    func_80080428(a, b, c);
    D_800B85A0 = 0;
    if (*(unsigned char *)(a + d) == 0)
        return 1;
    return 2;
}

/* Allocate the two buffers of ten textured quads at D_800B83F0 and set them up
   as a row of 14-pixel cells (u 0..140, v 0xAA to 0xC0, tpage 7). */
void func_80080904(void) {
    int i, j;

    for (i = 0; i < 2; i++) {
        D_800B83F0[i] = (POLY_FT4 *)func_8006452C(0x190);
        for (j = 0; j < 10; j++) {
            POLY_FT4 *p = D_800B83F0[i] + j;
            *(unsigned *)p = 0x9000000;
            ((unsigned *)p)[1] = 0x2C808080;
            p->tpage = 7;
            p->u0 = j * 14;
            p->v0 = 0xAA;
            p->u1 = j * 14 + 14;
            p->v1 = 0xAA;
            p->u2 = j * 14;
            p->v2 = 0xC0;
            p->u3 = j * 14 + 14;
            p->v3 = 0xC0;
        }
    }
}

/* Place quad idx of the current buffer at (x, y) with clut 0x7918 for idx < 6,
   else 0x7916 (one higher when bright) and link it into the ordering table. */
void func_800809E0(int idx, int bright, short x, short y) {
    POLY_FT4 *p = D_800B83F0[D_800B7E14] + idx;

    if (idx < 6) {
        p->clut = 0x7918;
    } else {
        p->clut = 0x7916;
    }
    if (bright) {
        p->clut++;
    }
    p->x1 = x + 14;
    p->y2 = y + 0x16;
    p->x3 = x + 14;
    p->y3 = y + 0x16;
    p->x0 = x;
    p->x2 = x;
    p->y0 = y;
    p->y1 = y;
    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), p);
}

void func_80080AB0(void) {
    D_800B8594 = (int)func_8006452C(0x420);
    D_800B81CC = (int)func_8006452C(0x900);
    D_800B7CA0 = func_8006452C(0x2D0);
    func_8008154C();
    func_80080B0C();
    func_80080BBC();
    func_8008287C();
}

void func_80080B0C(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        D_800B8370[i] = (LINE_F2 *)func_8006452C(0x800);
        for (j = 0; j < 0x80; j++) {
            LINE_F2 *p = D_800B8370[i] + j;
            *(unsigned *)p = 0x3000000;
            ((unsigned *)p)[1] = 0x40000000;
            SetSemiTrans(p, 0);
            p->tag.g0 = 0xFF;
            p->tag.r0 = 0;
            p->tag.b0 = 0;
        }
    }
}

void func_80080BBC(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        D_800B8680[j] = (TILE *)func_8006452C(0xC00);
        for (i = 0; i < 0xC0; i++) {
            SetTile(D_800B8680[j] + i);
        }
    }
}

/* Steps the animation of the record at arg by its state byte (+7) and timer
   (+0x10): states 1 and 5 interpolate the position toward +0x14..+0x1A over
   16 steps, state 2 grows the size, states 3 and 4 shrink it; then calls
   func_800811B0 or func_80080EEC by flag 4. State 9 does nothing. Returns
   no value although declared int. */
/* PROTO: declared int although it returns no value */
int func_80080C38(char *arg)
{
    Unk51B54 *p = (Unk51B54 *)arg;
    unsigned char type;
    int t;

    type = p->state;
    t = p->timer;

    if (type == 9)
        return;

    if (type == 1 || type == 5) {
        p->x = p->a1C + ((p->a14 - p->a1C) * t >> 4);
        p->y = p->a1E + ((p->a16 - p->a1E) * t >> 4);
        if (p->z != 0) {
            p->z = p->a20 + ((p->a18 - p->a20) * t >> 4);
            p->w = p->a22 + ((p->a1A - p->a22) * t >> 4);
        }
        if (t == 0x10) {
            if (p->state != 5 && p->z == 0)
                p->state = 2;
            else
                p->state = 0;
            p->timer = 0;
            goto common; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
    } else if (type == 2) {
        if (t < 0x18) {
            if (t < 8) {
                p->z = 8 - t;
                p->w = (p->a1A * t) >> 3;
            } else if (t < 0x10) {
                p->w = 0x10 - ((t - 8) << 1);
                p->z = (p->a18 * (t - 8)) >> 3;
            } else if (t < 0x18) {
                p->z = (p->a18 * (t - 0x10)) >> 3;
                p->w = (p->a1A * (t - 0x10)) >> 3;
            }
        }
        if (t == 0x18) {
            p->timer = -1;
            p->state = 0;
            p->z = p->a18;
            p->w = p->a1A;
        }
    } else if (type == 3 || type == 4) {
        if (t < 0x10) {
            p->z = (p->z * 3) >> 2;
            p->w = (p->w * 3) >> 2;
        }
        if (t == 0x10) {
            p->timer = -1;
            p->z = 0;
            p->w = 0;
            if (p->state == 3) {
                p->state = 1;
            } else if (p->state == 4) {
                p->state = 0;
            }
        }
    } else {
        goto common;
    }

    p->timer = p->timer + 1;

common:
    if (p->flags & 4)
        func_800811B0((Unk51B54Box *)p);
    else
        func_80080EEC((Unk51B54Box *)p);
}

/* Draws the record's box as an outline with cross-hair lines: six TILEs
   taken from the current prim buffer at D_800B83EC (top, left, right and
   bottom edges, then a vertical and a horizontal line through the centre,
   which span the whole screen when the record's kind is 1), coloured from
   the record, chained and added to the back or front ordering-table entry
   by flag bit 0. */
void func_80080EEC(Unk51B54Box *src)
{
    int x0, y0;
    int w, h;
    int i;
    TILE *p;

    x0 = src->x0 - (s16)src->w0 / 2;
    y0 = src->y0 - (s16)src->h0 / 2;
    w = (s16)src->w0;
    h = (s16)src->h0;
    p = (TILE *)((u8 *)D_800B8680[D_800B7E14] + D_800B83EC * 0x10);

    for (i = 0; i < 6; i++) {
        p[i].tag.code &= 0xFD;
        p[i].tag.r0 = src->r0;
        p[i].tag.g0 = src->g0;
        p[i].tag.b0 = src->b0;
    }

    p->x0 = x0;
    p->y0 = y0;
    p->w = w;
    p->h = 2;
    p++;
    D_800B83EC++;

    p->x0 = x0;
    p->y0 = y0;
    p->w = 1;
    p->h = h;
    p++;
    D_800B83EC++;

    p->x0 = x0 + w;
    p->y0 = y0;
    p->w = 1;
    p->h = h;
    p++;
    D_800B83EC++;

    p->x0 = x0;
    p->y0 = y0 + h;
    p->w = w + 1;
    p->h = 2;
    p++;
    D_800B83EC++;

    if (src->kind == 1) {
        p->x0 = src->x0;
        p->y0 = 0;
        p->w = 1;
        p->h = 0x1E0;
    } else {
        p->x0 = src->x0;
        p->y0 = y0;
        p->w = 1;
        p->h = h;
    }

    D_800B83EC++;
    p++;

    if (src->kind == 1) {
        p->x0 = 0;
        p->y0 = src->y0;
        p->w = 0x140;
        p->h = 2;
    } else {
        p->x0 = x0;
        p->y0 = src->y0;
        p->w = w;
        p->h = 2;
    }

    setaddr(p - 5, p - 4);
    setaddr(p - 4, p - 3);
    setaddr(p - 3, p - 2);
    setaddr(p - 2, p - 1);
    setaddr(p - 1, p);

    D_800B83EC++;

    if (src->flag & 1) {
        AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 0x1FFC),
                      (P_TAG *)(p - 5), (P_TAG *)p);
    } else {
        AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 8),
                      (P_TAG *)(p - 5), (P_TAG *)p);
    }
}

/* Builds a four-TILE frame around the record's box (fill, inner shade and
 * two edge lines) and links the four prims with CatPrim/AddPrims, into the
 * front or back ordering-table entry by flag bits 1 and 0. */
void func_800811B0(Unk51B54Box *s)
{
    TILE *p;
    short sw, h;
    int wv, t0, yy, t1, w2, hv;
    u16 ux, uy;

    sw = s->w0;
    p = (TILE *)D_800B8680[D_800B7E14] + D_800B83EC;
    h = s->h0;
    t0 = s->x0 - sw / 2;
    wv = sw;
    yy = s->y0 - h / 2;

    p->x0 = t0;
    p->y0 = yy;
    w2 = wv;
    if (wv <= 0) w2 = 1;
    {
        int h1 = h > 0 ? h : 1;
        p->w = w2;
        p->h = h1;
    }
    p->tag.code &= 0xFD;
    p->tag.r0 = s->r0;
    p->tag.g0 = s->g0;
    p->tag.b0 = s->b0;

    p++;
    p->x0 = t0 + 1;
    p->y0 = yy + 2;
    D_800B83EC = D_800B83EC + 1;
    t1 = yy;
    w2 = wv - 2;
    if (w2 <= 0) w2 = 1;
    hv = h - 4;
    if (hv <= 0) hv = 1;
    p->w = w2;
    p->h = hv;
    p->tag.r0 = 0;
    p->tag.g0 = 0;
    p->tag.b0 = 0;
    p->tag.code &= 0xFD;

    D_800B83EC = D_800B83EC + 1;
    p++;

    if (s->kind == 1) {
        ux = s->x0;
        hv = 1;
        p->w = hv;
        hv = 0x1E0;
        p->y0 = 0;
        p->h = hv;
        p->x0 = ux;
    } else {
        ux = s->x0;
        hv = 1;
        p->w = hv;
        hv = yy + h;
        p->y0 = t1;
        p->h = hv;
        p->x0 = ux;
    }
    p->tag.code &= 0xFD;
    p->tag.r0 = s->r0;
    p->tag.g0 = s->g0;
    p->tag.b0 = s->b0;
    D_800B83EC = D_800B83EC + 1;
    p++;

    if (s->kind == 1) {
        p->x0 = 0;
        uy = s->y0;
        hv = 0x140;
        p->w = hv;
        hv = 2;
        p->h = hv;
        p->y0 = uy;
    } else {
        p->x0 = t0;
        uy = s->y0;
        hv = t0 + wv;
        p->w = hv;
        hv = 2;
        p->h = hv;
        p->y0 = uy;
    }
    p->tag.code &= 0xFD;
    p->tag.r0 = s->r0;
    p->tag.g0 = s->g0;
    p->tag.b0 = s->b0;
    D_800B83EC = D_800B83EC + 1;

    if (s->flag & 2) {
        TILE *a, *b, *d;
        d = p - 1;
        CatPrim((int *)d, (int)p);
        a = p - 3;
        b = p - 2;
        CatPrim((int *)a, (int)b);
        if (s->flag & 1) {
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 0x1FF8), (P_TAG *)a, (P_TAG *)b);
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 0x1FFC), (P_TAG *)d, (P_TAG *)p);
        } else {
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 8), (P_TAG *)a, (P_TAG *)b);
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 8), (P_TAG *)d, (P_TAG *)p);
        }
    } else {
        TILE *a, *b, *c;
        a = p - 3;
        b = p - 2;
        CatPrim((int *)a, (int)b);
        c = p - 1;
        CatPrim((int *)b, (int)c);
        CatPrim((int *)c, (int)p);
        if (s->flag & 1) {
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 0x1FFC), (P_TAG *)a, (P_TAG *)p);
        } else {
            AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 8), (P_TAG *)a, (P_TAG *)p);
        }
    }
}

/* Set bytes 4 to 6 of the twenty 0x24-byte records at D_800B7CA0 to 0, 0x80, 0x40. */
void func_8008154C(void) {
    int i;

    for (i = 0; i < 20; i++) {
        D_800B7CA0[i * 0x24 + 4] = 0;
        D_800B7CA0[i * 0x24 + 5] = 0x80;
        D_800B7CA0[i * 0x24 + 6] = 0x40;
    }
}

void func_800815A0(Tile16 *src, int a1, int a2)
{
    Tile16 *dst;
    u32 *prim; /* FAKE(pad): unused local; purpose unknown */
    int idx;
    int pos;
    int base; /* FAKE(pad): unused local; purpose unknown */
    int vx;
    int y;
    int ytop;

    if (src->code != 0) {
        return;
    }

    D_800B83AC = -0x174;
    idx = D_800B7E14;
    pos = D_800B83EC;
    D_800B83A8 = 0;
    D_800B80CC = 1;
    dst = (Tile16 *)D_800B8680[idx] + pos;

    vx = src->x0 - (s16)src->w / 2 + 1;

    if (a1 == 0) {
        y = src->y0 - (s16)src->h / 2 + 2;
        goto L_x; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    } else if (a1 == 1) {
        y = src->y0;
        dst->x0 = vx;
        goto L_y;
    } else {
        ytop = src->y0 + 4;
        y = ytop - src->h / 4;
    }

L_x:
    dst->x0 = vx;
L_y:
    dst->y0 = y;

    dst->w = src->w - 2;
    dst->h = src->h / 4 - 4;
    dst->code &= 0xFD;

    if (a2 == 5) {
        dst->r0 = 0xFF;
        dst->g0 = 0x9F;
        dst->b0 = 0x3F;
    } else if (a2 == 4) {
        dst->r0 = 0xFF;
        dst->g0 = 0x67;
        dst->b0 = 0x3F;
    } else if (a2 == 8) {
        dst->r0 = 0xE7;
        dst->g0 = 0xD7;
        dst->b0 = 0x3F;
    } else if (a2 == 0) {
        dst->r0 = 0;
        dst->g0 = 0xFF;
        dst->b0 = 0;
    } else if (a2 == 6) {
        dst->r0 = 0xFF;
        dst->g0 = 0xFF;
        dst->b0 = 0xFF;
    } else if (a2 == -0x16E) {
        dst->r0 = 0;
        dst->g0 = 0xEF;
        dst->b0 = 0xEF;
    }

    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, dst);
    D_800B83EC = D_800B83EC + 1;
}

void func_800817BC(void) {
    int i;
    if (D_800B8100 == 0) {
        D_800B85E0 = 0;
        return;
    }
    if (D_800B80F0 >= 0 && *(unsigned char *)(D_800B80F0 * 0x2C + D_800B8594 + 2) != 1) {
        func_8008188C(D_800B80F0 * 0x2C + D_800B8594);
    } else {
        D_800B80F0 = -1;
        for (i = 0; i < D_800B8100; i++) {
            func_8008188C(D_800B8594 + i * 0x2C);
        }
    }
    D_800B85E0++;
}

int func_8008188C(int p) {
    switch (((unsigned char *)p)[2]) {
    case 1:
        func_80082040((char *)p);
        break;
    case 3:
        func_8008198C((char *)p);
        break;
    case 2:
        func_8008191C((char *)p);
        break;
    case 5:
        func_80081A6C((char *)p);
        break;
    case 4:
        func_800819FC((char *)p);
        break;
    case 0:
        break;
    }
}
