#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define OTP ((u32 *)(*(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 8))

void func_80072F00(void) { D_800B8280 = 1; D_800B8518 = 0; }

void func_80072F14(void) { R4 r; r.y = 0; r.x = 0; r.h = 0x1E0; r.w = D_800B80D4; ClearImage((RECT *)(&r), 0, 0, 0); DrawSync(0); }

void func_80072F60(void) {
    D_800B8610 = 10;
    D_800B8390.w = 0x140;
    D_800B8304 = 0;
    D_800B8390.x = 0;
    D_800B8390.y = 0;
    D_800B8390.h = 0x1E0;
    SetDrawArea((DR_AREA *)D_800BCE98, &D_800B8390);
}

/* Checks the 32-byte header of the D_800B71A8 block against D_800AD93C. On a
   match only D_800B8670 and D_800B863C are set and func_80073150 is called
   (returns 0); otherwise the header is rewritten, the block's fields are reset
   and the setup calls run. */
int func_80072FC0(int pad)
{
    char *p, *q;
    Work71A8 *s, *h, *t;
    int i;

    h = (Work71A8 *)D_800B71A8;
    p = (char *)h;
    for (i = 0; i < 0x20; i++, p++) {
        if (*p != D_800AD93C[i])
            break;
    }
    if (i == 0x20) {
        D_800B8670 = (int *)((char *)h + 0x8B4);
        D_800B863C = (int *)((char *)h + 0xC14);
        func_80073150();
        return 0;
    }
    for (i = 0; i < 0x20; i++)
        D_800B71A8[i] = D_800AD93C[i];

    s = (Work71A8 *)D_800B71A8;
    s->w[0x20 / 4] = 1;
    s->w[0x44 / 4] = -1;
    s->w[0x40 / 4] = -1;
    s->w[0x3C / 4] = -1;
    s->w[0x38 / 4] = -1;
    s->w[0x34 / 4] = 0;
    s->w[0x30 / 4] = 0;
    s->w[0x2C / 4] = 0;
    s->w[0x28 / 4] = 0;
    s->w[0x24 / 4] = 0;
    s->w[0x8A8 / 4] = 0;
    if (s->w[0x8AC / 4] == 2)
        s->w[0x8AC / 4] = 1;
    else
        s->w[0x8AC / 4] = 0;
    func_80078EB8();

    t = (Work71A8 *)D_800B71A8;
    q = (char *)t + 0x8B4;
    D_800B8670 = (int *)q;
    D_800B863C = (int *)((char *)t + 0xC14);
    if (t->w[0x8AC / 4] == 0)
        func_8007F910(q);
    func_8007F1CC((char *)D_800B863C);
    func_80073150();
}

void func_8007310C(void) { unsigned char *p = (unsigned char *)D_800B863C; char *q = D_800B71A8; int w; *(int *)(q + 0x20) = p[0]; *(int *)(q + 0x24) = p[1]; *(int *)(q + 0x28) = p[2]; w = *(int *)(p + 4); D_800B84A8 = p[3]; *(int *)(q + 0x2C) = w; }

/* Copies the first bytes of D_800B863C and fields of D_800B8670 into the
   D_800B71A8 block and into D_800B84A8, D_800B7F18, D_800B8200 and
   D_800B8554, calling func_8007A2DC, func_80062664(1) and cdvol_set_mono on
   the way. */
void func_80073150(void)
{
    unsigned char *p;
    Work71A8 *q;
    int w;
    int v;
    int a;
    int b;
    unsigned char c;
    char *o;
    char *r;

    func_800771B4();
    p = (unsigned char *)D_800B863C;
    q = (Work71A8 *)D_800B71A8;
    q->w[0x20 / 4] = p[0];
    q->w[0x24 / 4] = p[1];
    q->w[0x28 / 4] = p[2];
    w = *(int *)(p + 4);
    c = p[3];
    q->w[0x2C / 4] = w;
    o = (char *)D_800B8670;
    v = *(int *)(o + 0x20C);
    D_800B84A8 = c;
    q->w[0x4C / 4] = v;
    ((char *)q)[0x49] = o[0x215];
    D_800B71A8[0x48] = ((char *)D_800B8670)[0x214];
    func_8007A2DC();
    r = (char *)D_800B8670;
    a = *(unsigned short *)(r + 0x208);
    b = *(unsigned short *)(r + 0x20A);
    D_800B7F18 = a;
    D_800B8200 = b;
    func_80062664(1);
    D_800B8554 = ((unsigned char *)D_800B8670)[0x210];
    cdvol_set_mono(D_800B8554);
}

void func_8007321C(void)
{
    int i;

    i = *(int *)(D_800B71A8 + 0x30) + 1;

    if (D_800B81E4 & 0x1000000) {
        func_80062984(0xB, 0x54, 0x54);
        if (i < 0x22) {
            do {
                i++;
                if (i == 0xE || i == 0x12 || i == 0x14)
                    i++;
                if (*((unsigned char *)D_800B8670 + i - 1) & 3)
                    break;
            } while (i < 0x22);
        }
    } else if (D_800B81E4 & 0x800000) {
        func_80062984(0xB, 0x54, 0x54);
        if (i > 0) {
            do {
                i--;
                if (i == 0xE || i == 0x12 || i == 0x14)
                    i--;
                if (*((unsigned char *)D_800B8670 + i - 1) & 3)
                    break;
            } while (i > 0);
        }
    }

    if (i >= 0x22)
        i = 1;
    if (i <= 0)
        i = 0x21;

    if (i == 0x18 || i == 0x1B || i == 0x15 || i == 0x1D)
        *(int *)(D_800B71A8 + 0x2C) = 1;
    else
        *(int *)(D_800B71A8 + 0x2C) = 0;

    *(int *)(D_800B71A8 + 0x30) = i - 1;
    *(int *)(D_800B71A8 + 0x28) = D_800AD960[i] - 1;
}

void func_800733D8(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)func_8006452C(0x50);
    D_800B7EDC = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        ((int *)p)[0] = 0x09000000;
        ((int *)p)[1] = 0x2C808080;
        p->x0 = 0x38;
        p->y0 = 0xD0;
        p->x1 = 0x78;
        p->y1 = 0xD0;
        p->x2 = 0x38;
        p->y2 = 0x130;
        p->x3 = 0x78;
        p->y3 = 0x130;
    }
}

/* Sets the texture page and UVs of the current POLY_FT4 for entry a1
   and links it, then fills and links two TILEs. */
void func_80073458(int a1)
{
    int a0;
    int t0;
    int k;
    int x;
    int y;
    int th;
    int v;
    int i;
    POLY_FT4 *prim;
    u8 *p;
    u8 *tp;

    if (a1 >= 0xE)
        a1 -= 1;
    if (a1 >= 0x11)
        a1 -= 1;
    if (a1 >= 0x12)
        a1 -= 1;

    y = (a1 % 15) + 0x1F0;
    a0 = y << 6;
    t0 = ((a1 & 3) << 5) + 0x300;
    y = (a1 >> 2) * 48;
    prim = D_800B7EDC + D_800B7E14;
    k = a1 >= 0xF;
    x = a0 + (k << 4);

    p = (u8 *)prim;
    *(short *)(p + 0xE) = x;
    if (y >= 0xF0) {
        y += 0x10;
    }

    th = t0 >> 6;
    t0 = (t0 & 0x3F) << 1;
    v = ((y >> 8) << 4) | (th | 0x80);
    y &= 0xFF;

    *(short *)(p + 0x16) = v;
    p[0xD] = y;
    p[0x15] = y;
    p[0xC] = t0;
    p[0x14] = t0 + 0x3F;
    p[0x1C] = t0;
    p[0x1D] = y + 0x2F;
    p[0x24] = t0 + 0x3F;
    p[0x25] = y + 0x2F;

    addPrim(OTP, prim);

    i = 0;
    while (i < 2) {
        tp = (u8 *)(D_800B8680[D_800B7E14] + D_800B83EC);

        tp[7] = tp[7] & 0xFD;

        if (i == 1) {
            *(short *)(tp + 8) = 0x34;
            *(short *)(tp + 0xA) = 0xC8;
            *(short *)(tp + 0xC) = 0x48;
            *(short *)(tp + 0xE) = 0x70;
            tp[4] = 0;
            tp[5] = 0x40;
            tp[6] = 0;
        } else {
            *(short *)(tp + 8) = 0x36;
            *(short *)(tp + 0xA) = 0xCA;
            *(short *)(tp + 0xC) = 0x44;
            *(short *)(tp + 0xE) = 0x6C;
            tp[4] = 0;
            tp[5] = 0;
            tp[6] = 0;
        }
        i++;

        {
            int *b = (int *)(D_800B7E14 * 4 + D_800B8008);
            setaddr(tp, getaddr((u32 *)(b[94] + 8)));
            D_800B83EC = D_800B83EC + 1;
            setaddr((u32 *)(b[94] + 8), tp);
        }
    }
}

void func_800736B8(void)
{
    int i;
    int n;
    int *src;
    int *s0;

    D_800B8144 = (int *)func_8006452C(8);
    D_800B8150 = (int *)func_8006452C(0x10);
    D_800B8340 = (int *)func_8006452C(0x10);
    D_800B8254 = (int *)func_8006452C(0x14);
    D_800B81A4 = (int *)func_8006452C(0x2c);
    *(int **)&D_800B81B0 = (int *)func_8006452C(8);
    D_800B7FA4 = (int *)func_8006452C(0x58);

    src = (int *)D_800BC0F0[0];
    n = src[0];
    for (i = 0; i < n; i++) {
        if (i < 2)
            D_800B8144[i] = (int)D_800BC0F0[0] + src[i + 1];
        else if (i < 6)
            D_800B8150[i - 2] = (int)D_800BC0F0[0] + src[i + 1];
        else if (i < 10)
            D_800B8340[i - 6] = (int)D_800BC0F0[0] + src[i + 1];
        else if (i < 15)
            D_800B8254[i - 10] = (int)D_800BC0F0[0] + src[i + 1];
        else if (i < 26)
            D_800B81A4[i - 15] = (int)D_800BC0F0[0] + src[i + 1];
        else if (i < 28)
            D_800B81B0[i - 26] = (int)D_800BC0F0[0] + src[i + 1];
        else
            s0 = (int *)((int)D_800BC0F0[0] + src[i + 1]);
    }

    n = s0[0];
    for (i = 0; i < n; i++)
        D_800B7FA4[i] = (int)s0 + s0[i + 1];
}

/* Writes a primitive's first two words whole: length with a null link, then
   grey 0x80 with the GP0 code. */
#define INIT_PRIM(p, len, rgbc) (*(u32 *)(p) = (len) << 24, *(u32 *)((char *)(p) + 4) = (rgbc))

/* Calls func_800797C4, then allocates with func_8006452C, for each of the
   two frame buffers, the screen's primitive pools (4 POLY_F3 in D_800B85D8,
   2 POLY_F4 in D_800B7E90, 4 POLY_G4 in D_800B80F8, 8 POLY_G3 each in
   D_800B7E50 and D_800B7E00) and fills in their fixed parts: four vertical
   gradient bars 16 wide from x 0xF0 (red, green, blue, white at the top,
   black at the bottom), a full-screen and an inset flat quad, and two sets
   of eight triangles around (0xC8, 0x78) and (0x78, 0x78). */
void func_800738C0(void)
{
    int i, j;
    int x;
    POLY_G4 *g4;
    POLY_F4 *f4;
    POLY_F3 *f3;
    POLY_G3 *g3;

    func_800797C4();

    for (i = 0; i < 2; i++) {
        D_800B85D8[i] = (POLY_F3 *)func_8006452C(0x50);
        D_800B7E90[i] = func_8006452C(0x30);
        D_800B80F8[i] = (POLY_G4 *)func_8006452C(0x90);
        D_800B7E50[i] = (POLY_G3 *)func_8006452C(0xE0);
        D_800B7E00[i] = (POLY_G3 *)func_8006452C(0xE0);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g4 = &D_800B80F8[i][j];
            INIT_PRIM(g4, 8, 0x38808080);
            g4->x0 = 0xF0 + j * 16;
            g4->y0 = 0x20;
            g4->x1 = 0x100 + j * 16;
            g4->y1 = 0x20;
            g4->x2 = 0xF0 + j * 16;
            g4->y2 = 0x1C0;
            g4->x3 = 0x100 + j * 16;
            g4->y3 = 0x1C0;
            if (j == 0) {
                g4->tag.r0 = 0xFF; g4->tag.g0 = 0; g4->tag.b0 = 0;
                g4->r1 = 0xFF; g4->g1 = 0; g4->b1 = 0;
            } else if (j == 1) {
                g4->tag.r0 = 0; g4->tag.g0 = 0xFF; g4->tag.b0 = 0;
                g4->r1 = 0; g4->g1 = 0xFF; g4->b1 = 0;
            } else if (j == 2) {
                g4->tag.r0 = 0; g4->tag.g0 = 0; g4->tag.b0 = 0xFF;
                g4->r1 = 0; g4->g1 = 0; g4->b1 = 0xFF;
            } else if (j == 3) {
                g4->tag.r0 = 0xFF; g4->tag.g0 = 0xFF; g4->tag.b0 = 0xFF;
                g4->r1 = 0xFF; g4->g1 = 0xFF; g4->b1 = 0xFF;
            }
            g4->r2 = 0; g4->g2 = 0; g4->b2 = 0;
            g4->r3 = 0; g4->g3 = 0; g4->b3 = 0;
        }

        for (j = 0; j < 2; j++) {
            f4 = &((POLY_F4 *)D_800B7E90[i])[j];
            INIT_PRIM(f4, 5, 0x28808080);
            if (j == 0) {
                setXYWH(f4, 0, 2, 0x140, 0x1DE);
                f4->tag.r0 = 0x20;
                f4->tag.g0 = 0x40;
                f4->tag.b0 = 0x20;
            } else {
                setXYWH(f4, 8, 0x20, 0x130, 0x1A0);
                f4->tag.r0 = 0;
                f4->tag.g0 = 0;
                f4->tag.b0 = 0;
            }
        }

        for (j = 0; j < 4; j++) {
            f3 = &D_800B85D8[i][j];
            INIT_PRIM(f3, 4, 0x20808080);
        }

        for (j = 0; j < 8; j++) {
            g3 = &D_800B7E50[i][j];
            INIT_PRIM(g3, 6, 0x30808080);
            g3->tag.r0 = 0; g3->tag.g0 = 0; g3->tag.b0 = 0;
            g3->r1 = 0xFF; g3->g1 = 0; g3->b1 = 0;
            g3->r2 = 0xFF; g3->g2 = 0; g3->b2 = 0;
            if (j < 4) {
                x = 0xC8;
                g3->x0 = 0xC8;
            } else {
                x = 0x78;
                g3->x0 = 0x78;
            }
            g3->y0 = 0x78;
            switch (j & 3) {
            case 0:
                g3->x1 = x;
                g3->y1 = 0x40;
                g3->x2 = x + 0x1C;
                g3->y2 = 0x78;
                break;
            case 1:
                g3->x1 = x + 0x1C;
                g3->y1 = 0x78;
                g3->x2 = x;
                g3->y2 = 0xB0;
                break;
            case 2:
                g3->x1 = x;
                g3->y1 = 0xB0;
                g3->x2 = x - 0x1C;
                g3->y2 = 0x78;
                break;
            case 3:
                g3->x1 = x - 0x1C;
                g3->y1 = 0x78;
                g3->x2 = x;
                g3->y2 = 0x40;
                break;
            }
            g3 = &D_800B7E00[i][j];
            INIT_PRIM(g3, 6, 0x30808080);
            g3->tag.r0 = 0; g3->tag.g0 = 0xFF; g3->tag.b0 = 0;
            g3->r1 = 0; g3->g1 = 0; g3->b1 = 0;
            g3->r2 = 0; g3->g2 = 0; g3->b2 = 0;
            if (j < 4)
                g3->x0 = 0x78;
            else
                g3->x0 = 0xC8;
            g3->y0 = 0x78;
        }
    }
}

void func_80073D20(void) {
    D_800B8178 = 0x50;
    D_800B7C6C = 0;
    D_800B85F4 = 0;
    D_800B8180 = 0x140;
    func_80068DD4(2, 0, 0);
}
