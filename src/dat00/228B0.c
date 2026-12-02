#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define F50 (*(short *)((char *)D_800B8074 + 0x50))

void func_8003A8B0(void)
{
    int mat[8];
    Uv10 uv;
    int out[4];
    int rot[2];
    int flag;
    char *base;
    char *p;
    char *q;
    char *t;
    char *f;
    char *l;
    char *g3;
    int i;
    int j;
    int k;
    /* ALIAS: sized as one pointer here: the first of the pair is reached through
       $gp, the second is not. */
    extern char *D_800B8190;

    base = func_8006452C(0x2074);
    __asm__(""); /* FAKE(asm): emits nothing; keeps the stores below the constants that follow the call */
    D_800B8190 = base;
    (&D_800B8190)[1] = base + 0xFD8;
    D_800B8000 = (Pair2 *)(base + 0x1FB0);

    for (i = 0; i < 2; i++) {
        p = (&D_800B8190)[i];

        SetSprt((SPRT *)p);
        SetSemiTrans(p, 1);
        p[4] = 0x40;
        p[5] = 0x40;
        p[6] = 0x40;
        *(int *)(p + 0x10) = 0x940006;
        q = p;
        {
        int u;
        if (D_800B8218 & 2) {
            u = 0x6CDE;
        } else {
            u = 0xE4;
            if (D_800B8218 < 0) {
                u = 0xEA;
            }
            u |= 0x6C00;
        }
        *(int *)(p + 0xC) = u;
        }
        q += 0x14;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 3; k++, q += 0x14) {
                SetSprt((SPRT *)q);
                SetSemiTrans(q, 1);
                q[4] = 0x40;
                q[5] = 0x40;
                q[6] = 0x40;
                if (k < 2) {
                    *(int *)(q + 0x10) = 0x60004;
                } else {
                    *(int *)(q + 0x10) = 0x60006;
                }
                if (k != 0) {
                    CatPrim((int *)(q - 0x14), (int)q);
                }
            }
        }
        for (j = 0; j < 5; j++, q += 0x14) {
            SetSprt((SPRT *)q);
            SetSemiTrans(q, 1);
            q[4] = 0x40;
            q[5] = 0x40;
            q[6] = 0x40;
            *(int *)(q + 0x10) = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 0x14), (int)q);
            }
        }
        l = p + 0x1A4;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (int)l);
            }
            l += 0x18;
        }
        SetLineF2((LINE_F2 *)(p + 0x1D4));
        SetLineF2((LINE_F2 *)(p + 0x1E4));
        p[0x1F7] = 2;
        {
        int y = i ? 0xF0 : 0;
        *(int *)(p + 0x1F8) = 0xE3000000 | (y << 10);
        *(int *)(p + 0x1FC) = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        q = p + 0x224;

        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x228] = 0x40;
        p[0x229] = 0x40;
        p[0x22A] = 0x40;
        *(int *)(p + 0x234) = 0x940006;
 {
        int u;
        if (D_800B8218 & 2) {
            u = 0x6CCC;
        } else {
            u = 0xD2;
            if (D_800B8218 < 0) {
                u = 0xD8;
            }
            u |= 0x6C00;
        }
        *(int *)(p + 0x230) = u;
        }
        q += 0x14;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 4; k++, q += 0x14) {
                SetSprt((SPRT *)q);
                SetSemiTrans(q, 1);
                q[4] = 0x40;
                q[5] = 0x40;
                q[6] = 0x40;
                *(int *)(q + 0x10) = 0x60004;
                if (k != 0) {
                    CatPrim((int *)(q - 0x14), (int)q);
                }
            }
        }
        for (j = 0; j < 4; j++, q += 0x14) {
            SetSprt((SPRT *)q);
            SetSemiTrans(q, 1);
            q[4] = 0x40;
            q[5] = 0x40;
            q[6] = 0x40;
            *(int *)(q + 0x10) = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 0x14), (int)q);
            }
        }
        l = p + 0x418;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (int)l);
            }
            l += 0x18;
        }
        SetLineF2((LINE_F2 *)(p + 0x448));
        SetLineF2((LINE_F2 *)(p + 0x458));
        p[0x46B] = 2;
        {
        int y = i ? 0xF0 : 0;
        *(int *)(p + 0x46C) = 0xE3000000 | (y << 10);
        *(int *)(p + 0x470) = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        q = p + 0x498;

        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x49C] = 0x40;
        p[0x49D] = 0x40;
        p[0x49E] = 0x40;
        *(int *)(p + 0x4A8) = 0x600C5;
        if (D_800B8218 & 0x400) {
            *(int *)(p + 0x4A4) = 0x2C00;
        } else {
            *(int *)(p + 0x4A4) = 0x2600;
        }
        q += 0x14;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 3; k++, q += 0x14) {
                SetSprt((SPRT *)q);
                SetSemiTrans(q, 1);
                q[4] = 0x40;
                q[5] = 0x40;
                q[6] = 0x40;
                if (D_800B8218 & 0x40000000) {
                    *(int *)(q + 0x10) = 0x70010;
                } else {
                    *(int *)(q + 0x10) = 0x60004;
                }
                if (k != 0) {
                    CatPrim((int *)(q - 0x14), (int)q);
                }
            }
        }
        for (j = 0; j < 3; j++, q += 0x14) {
            SetSprt((SPRT *)q);
            SetSemiTrans(q, 1);
            q[4] = 0x40;
            q[5] = 0x40;
            q[6] = 0x40;
            *(int *)(q + 0x10) = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 0x14), (int)q);
            }
        }
        l = p + 0x614;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (int)l);
            }
            l += 0x18;
        }
        SetLineF2((LINE_F2 *)(p + 0x644));
        SetLineF2((LINE_F2 *)(p + 0x654));
        p[0x667] = 2;
        {
        int y = i ? 0xF0 : 0;
        *(int *)(p + 0x668) = 0xE3000000 | (y << 10);
        *(int *)(p + 0x66C) = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }

        q = p + 0x694;
        for (j = 0; j < 14; j++, q += 0x14) {
            SetSprt((SPRT *)q);
            SetSemiTrans(q, 1);
            q[4] = 0x40;
            q[5] = 0x40;
            q[6] = 0x40;
            *(int *)(q + 0x10) = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 0x14), (int)q);
            }
        }
        {
        char *a = p + 0x7AC;
        k = (int)(p + 0x7BC);
        SetLineF2((LINE_F2 *)a);
        SetLineF2((void *)k);
        CatPrim((int *)a, k);
        }
        l = p + 0x7CC;
        for (j = 0; j < 28; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j & 1) {
                CatPrim((int *)(l - 0x18), (int)l);
            }
            l += 0x18;
        }
        p[0xA6F] = 2;
        {
        int y = i ? 0xF0 : 0;
        *(int *)(p + 0xA70) = 0xE3000000 | (y << 10);
        *(int *)(p + 0xA74) = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        k = (int)(p + 0xA84);
        for (j = 0; j < 2; j++) {
            SetLineF2((void *)k);
            if (j != 0) {
                CatPrim((int *)(k - 0x10), k);
            }
            k += 0x10;
        }
        l = p + 0xAA4;
        for (j = 0; j < 16; j++) {
            SetLineF4((LINE_F4 *)l);
            CatPrim((int *)(l - 0x1C), (int)l);
            l += 0x1C;
        }
        q = p + 0xD1C;
        t = p + 0xC7C;
        for (j = 0; j < 10; j++, q += 0x14, t += 0x10) {
            uv = D_8001825C;
            SetSprt((SPRT *)q);
            SetTile((TILE *)t);
            SetSemiTrans(q, 1);
            SetSemiTrans(t, 1);
            q[4] = 0xBE;
            q[5] = 0xBE;
            q[6] = 0xBE;
            t[4] = 8;
            t[5] = 0x20;
            t[6] = 8;
            *(int *)(q + 0xC) = uv.w[j];
            *(int *)(t + 8) = 0x900078;
            *(int *)(t + 0xC) = 0x100050;
            *(int *)(q + 8) = 0x900078;
            *(int *)(q + 0x10) = 0x100050;
        }
        *(short *)(p + 0xD3A) = 0x50;
        *(short *)(p + 0xC96) = 0x50;
        *(short *)(p + 0xD4E) = 0x50;
        *(short *)(p + 0xCA6) = 0x50;
        *(short *)(p + 0xD62) = 0x50;
        *(short *)(p + 0xCB6) = 0x50;
        *(short *)(p + 0xD60) = 0x70;
        *(short *)(p + 0xCB4) = 0x70;
        *(short *)(p + 0xD68) = 0x60;
        *(short *)(p + 0xCB8) = 0x60;
        *(short *)(p + 0xDC4) = 0x70;
        *(short *)(p + 0xD04) = 0x70;
        *(short *)(p + 0xDCC) = 0x60;
        *(short *)(p + 0xD08) = 0x60;
        *(short *)(p + 0xDD8) = 0x70;
        *(short *)(p + 0xD14) = 0x70;
        *(short *)(p + 0xDE0) = 0x60;
        *(short *)(p + 0xD18) = 0x60;
        p[0xC67] = 1;
        *(int *)(p + 0xC68) = 0xE1000439;
        p[0xC6F] = 1;
        *(int *)(p + 0xC70) = 0xE1000439;
        p[0xC77] = 1;
        *(int *)(p + 0xC78) = 0xE1000419;

        q = p + 0xDE4;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0xDE8] = 0x40;
        p[0xDE9] = 0x40;
        p[0xDEA] = 0x40;
        *(int *)(p + 0xDF0) = 0xA490;
        *(int *)(p + 0xDF4) = 0x7001E;
        q = p + 0xDF8;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0xDFC] = 0x40;
        p[0xDFD] = 0x40;
        p[0xDFE] = 0x40;
        *(int *)(p + 0xE04) = 0xAB90;
        *(int *)(p + 0xE08) = 0x7001E;
        CatPrim((int *)(p + 0xDE4), (int)q);
        q = p + 0xE0C;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0xE10] = 0x40;
        p[0xE11] = 0x40;
        p[0xE12] = 0x40;
        *(int *)(p + 0xE18) = 0x9090;
        *(int *)(p + 0xE1C) = 0x7001E;
        q = p + 0xE20;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0xE24] = 0x40;
        p[0xE25] = 0x40;
        p[0xE26] = 0x40;
        *(int *)(p + 0xE2C) = 0xABAE;
        *(int *)(p + 0xE30) = 0x7001E;
        CatPrim((int *)(p + 0xE0C), (int)q);

        t = p + 0xE34;
        for (j = 0; j < 10; j++, t += 0x10) {
            SetTile((TILE *)t);
            SetSemiTrans(t, 1);
            *(int *)(t + 0xC) = 0x10001;
            if (j != 0) {
                CatPrim((int *)(t - 0x10), (int)t);
            }
        }
        {
        char *g = (char *)D_800B8074;
        *(short *)(p + 0xE40) = *(short *)(g + 0x50) * 2 - 0x25;
        *(short *)(p + 0xE52) = 5;
        *(short *)(p + 0xE62) = 5;
        *(short *)(p + 0xE72) = 3;
        *(short *)(p + 0xE82) = 3;
        *(short *)(p + 0xE92) = *(short *)(g + 0x50) * 2 - 0x25;
        *(short *)(p + 0xEA0) = 5;
        *(short *)(p + 0xEB0) = 5;
        *(short *)(p + 0xEC0) = 3;
        *(short *)(p + 0xED0) = 3;
        }

        f = p + 0xED4;
        SetPolyFT4((POLY_FT4 *)f);
        SetSemiTrans(f, 1);
        p[0xED8] = 0x40;
        p[0xED9] = 0x40;
        p[0xEDA] = 0x40;
        p[0xEE0] = 0xDE;
        ((POLY_FT4 *)(p + 0xED4))->tpage = 0x439;
        p[0xEE1] = -0x38 - F50;
        p[0xEE8] = 0xDF;
        p[0xEE9] = -0x38 - F50;
        p[0xEF0] = 0xDE;
        p[0xEF1] = F50 - 0x60;
        p[0xEF8] = 0xDF;
        p[0xEF9] = F50 - 0x60;
        f = p + 0xEFC;
        SetPolyFT4((POLY_FT4 *)f);
        SetSemiTrans(f, 1);
        p[0xF00] = 0x40;
        p[0xF01] = 0x40;
        p[0xF02] = 0x40;
        p[0xF08] = 0xE0;
        ((POLY_FT4 *)(p + 0xEFC))->tpage = 0x439;
        p[0xF09] = -0x38 - F50;
        p[0xF10] = 0xE0;
        p[0xF11] = F50 - 0x60;
        p[0xF18] = 0xDE;
        p[0xF19] = -0x38 - F50;
        p[0xF20] = 0xDE;
        p[0xF21] = F50 - 0x60;
        CatPrim((int *)(p + 0xED4), (int)f);

        g3 = p + 0xF24;
        SetPolyF3((POLY_F3 *)g3);
        SetSemiTrans(g3, 1);
        g3 = p + 0xF38;
        SetPolyF3((POLY_F3 *)g3);
        SetSemiTrans(g3, 1);

        q = p + 0xF4C;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xF54) = 0xC9007D;
        *(int *)(p + 0xF58) = 0xB950;
        *(int *)(p + 0xF5C) = 0x7004C;
        q = p + 0xF60;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xF68) = 0xD40085;
        *(int *)(p + 0xF6C) = 0xB280;
        *(int *)(p + 0xF70) = 0x70030;
        q = p + 0xF74;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xF7C) = 0xD400BD;
        *(int *)(p + 0xF80) = 0xB250;
        *(int *)(p + 0xF84) = 0x70030;
        q = p + 0xF88;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xF90) = 0xD40066;
        *(int *)(p + 0xF94) = 0xC2A0;
        *(int *)(p + 0xF98) = 0x7000A;
        q = p + 0xF9C;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xFA4) = 0xD40059;
        *(int *)(p + 0xFA8) = 0xBBA0;
        *(int *)(p + 0xFAC) = 0x7000A;
        q = p + 0xFB0;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xFB8) = 0xD40073;
        *(int *)(p + 0xFBC) = 0xC9A0;
        *(int *)(p + 0xFC0) = 0x7000A;
        q = p + 0xFC4;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xFCC) = 0xC900CD;
        *(int *)(p + 0xFD0) = 0x634;
        *(int *)(p + 0xFD4) = 0x70020;
    }

    mat[5] = 0;
    mat[6] = 0;
    mat[7] = 0;
    SetTransMatrix(mat);
    for (i = 0; i < 7; i++) {
        rot[0] = 0;
        ((short *)rot)[2] = (i << 8) / 3;
        RotMatrix(rot, mat);
        SetRotMatrix(mat);
        rot[0] = -F50 << 16;
        ((short *)rot)[2] = 0;
        RotTrans((short *)rot, out, &flag);
        D_800B8000[i].x = out[0];
        D_800B8000[i].y = out[1];
    }
    for (i = 7; i < 13; i++) {
        D_800B8000[i].x = -(D_800B8000 - (i - 12))->y;
        D_800B8000[i].y = -(D_800B8000 - (i - 12))->x;
    }
    for (i = 13; i < 25; i++) {
        D_800B8000[i].x = (D_800B8000 - (i - 24))->x;
        D_800B8000[i].y = -(D_800B8000 - (i - 24))->y;
    }
    for (i = 25; i < 49; i++) {
        D_800B8000[i].x = -(D_800B8000 - (i - 48))->x;
        D_800B8000[i].y = (D_800B8000 - (i - 48))->y;
    }
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/228B0", func_8003B700);

/* Links the prepared HUD prims of the current buffer into the ordering table:
   seven sprites for flag bits 13..19 (when enabled), a draw-mode prim,
   then two rows of ten prims for flag bits 0..9, each row closed by an 8-byte
   entry. */
void func_8003DD50(void)
{
    int base;
    Ent8 *ent;
    u32 *p;
    u32 *p2;
    int i;
    extern char *D_800B8190; /* ALIAS: block-scope extern, sized as one pointer for this function too (see func_8003A8B0) */

    if (D_800B8704 == 0)
        return;

    base = (int)(&D_800B8190)[D_800B7E14];

    if ((*(int *)D_800B8074 & 4) && D_800B868C != 2) {
        SPRT *q;

        p = (u32 *)(base + 0xF4C);
        for (i = 0xD; i < 0x14; i++, p += 5) {
            int m = 1 << i;
            q = (SPRT *)p;
            if (D_800B8704 & m) {
                int c = D_800BD13C[i - 13];

                q->clut = D_800B81F0;
                q->tag.r0 = c;
                q->tag.g0 = c;
                q->tag.b0 = c;
                addPrim(D_800B7F20, q);
            }
        }
    }

    p = (u32 *)(base + 0xD1C);
    p2 = (u32 *)(base + 0xC7C);
    ent = (Ent8 *)(base + 0xC64);

    setlen(ent, 1);
    ent->w = (D_800B7F5C << 5) | 0xE1000419;

    addPrim(D_800B7F20, ent);
    ent = (Ent8 *)(base + 0xC6C);

    {
        u32 flags = D_800B8704;

        for (i = 0; i < 10; i++) {
            int m = 1 << i;
            if (flags & m)
                addPrim(D_800B7F20, p);
            p += 5;
        }
    }

    addPrim(D_800B7F20, ent);
    ent++;

    {
        u32 flags = D_800B8704;

        for (i = 0; i < 10; i++) {
            int m = 1 << i;
            if (flags & m)
                addPrim(D_800B7F20, p2);
            p2 += 4;
        }
    }

    addPrim(D_800B7F20, ent);
}

/* Fills the sprites of one numeric readout at p and returns the sprite after
   the last one written. mode's low half selects the layout (1 to 3: five,
   four or three digits with blanked leading zeros; 4: one signed glyph;
   5: three digits or a fixed three-glyph text above 100; 6: minutes and
   seconds; 7: 0..100 and a unit glyph; 8: two digits, 0..99), its high half
   is the CLUT. pos holds x in its low half and y in its high half. */
NumSprt *func_8003DFE4(NumSprt *p, u32 mode, u32 pos, int v)
{
    int x = pos & 0xFFFF;
    u32 clut;
    int i, d, n;

    pos &= 0xFFFF0000;
    clut = mode >> 16;
    switch (mode & 0xFFFF) {
    case 1:
        d = 10000;
        for (i = 0; i < 5; i++, x += 5, p++) {
            n = (v / d) % 10;
            if (n != 0 || i >= 4 || d < v)
                p->uvclut = (n << 2) | (clut << 16);
            else
                p->uvclut = (clut << 16) | 0x30;
            p->xy = x | pos;
            d /= 10;
        }
        break;
    case 2:
        d = 1000;
        for (i = 0; i < 4; i++, x += 5, p++) {
            n = (v / d) % 10;
            if (n != 0 || i >= 3 || d < v)
                p->uvclut = (n << 2) | (clut << 16);
            else
                p->uvclut = (clut << 16) | 0x30;
            p->xy = x | pos;
            d /= 10;
        }
        break;
    case 3:
        d = 100;
        x -= 5;
        for (i = 0; i < 3; i++, p++) {
            n = (v / d) % 10;
            if (n == 0 && i < 2 && d >= v) {
                p->uvclut = (clut << 16) | 0x30;
                if (i != 0)
                    x += 2;
                else
                    x += 3;
            } else {
                p->uvclut = (n << 2) | (clut << 16);
                x += 5;
            }
            p->xy = x | pos;
            d /= 10;
        }
        break;
    case 4:
        i = 0xB8;
        d = 0xB0;
        x -= 4;
        pos += 0xFFFD0000;
        if (v < 0) {
            v = -v;
            p->wh = 0x6000D;
            x -= 4;
        } else {
            d = 0xB4;
            p->wh = 0x60009;
        }
        if (v < 2)
            i += 0x3C;
        if (v >= 10) {
            d += 0xE;
            v -= 10;
        }
        i += v * 6;
        p->uvclut = d | (i << 8) | (clut << 16);
        p->xy = x | pos;
        break;
    case 5:
        if (v < 101) {
                d = 100;
            x -= 5;
            for (i = 0; i < 3; i++, p++) {
                n = (v / d) % 10;
                if (n == 0 && i < 2 && d >= v) {
                    p->uvclut = (clut << 16) | 0x30;
                } else {
                    p->uvclut = (n << 2) | (clut << 16);
                    x += 5;
                }
                p->xy = x | pos;
                d /= 10;
            }
        } else {
            p->uvclut = (clut << 16) | 0x600;
            p->xy = x | pos;
            x += 5;
            p++;
            p->uvclut = (clut << 16) | 0x614;
            p->xy = x | pos;
            x += 5;
            p++;
            p->uvclut = (clut << 16) | 0xC18;
            p->xy = x | pos;
            p++;
        }
        break;
    case 6: {
        u32 c;
        d = (v / 60) % 60;
        p->xy = x | pos;
        x += 0xD;
        i = d / 10;
        p->uvclut = (i * 12) | (c = (clut << 16) | 0x9200); /* FAKE(expr): c is assigned inside the expression; kept from the matched draft */
        p++;
        i = d % 10;
        p->uvclut = (i * 12) | c;
        p->xy = x | pos;
        x += 0x15;
        p++;
        d = v % 60;
        p->xy = x | pos;
        x += 0xD;
        i = d / 10;
        p->uvclut = (i * 12) | c;
        p++;
        i = d % 10;
        p->uvclut = (i * 12) | c;
        p->xy = x | pos;
        p++;
        break;
    }
    case 7:
        if (v > 100)
            v = 100;
        if (v < 0)
            v = 0;
        d = 100;
        x -= 5;
        for (i = 0; i < 3; i++, p++) {
            n = (v / d) % 10;
            if (n == 0 && i < 2 && d >= v)
                p->uvclut = (clut << 16) | 0x30;
            else
                p->uvclut = (n << 2) | (clut << 16);
            x += 5;
            p->xy = x | pos;
            d /= 10;
        }
        x += 5;
        p->uvclut = (clut << 16) | 0x123C;
        p->xy = x | pos;
        break;
    case 8: {
        u32 c;
        if (v >= 100)
            v = 99;
        if (v < 0)
            v = 0;
        p->xy = x | pos;
        x += 0xD;
        i = v / 10;
        p->uvclut = (i * 12) | (c = (clut << 16) | 0x9200); /* FAKE(expr): c is assigned inside the expression; kept from the matched draft */
        p++;
        i = v % 10;
        p->uvclut = (i * 12) | c;
        p->xy = x | pos;
        p++;
        break;
    }
    }
    return p;
}

int func_8003E6BC(int idx, unsigned short *v)
{
    int pad0[4]; /* FAKE(pad): frame size */
    short pos[3];
    int mat[8];
    int out[2];
    int pad1[8]; /* FAKE(pad): frame size */
    short rot[3];
    int out3;
    int **arr;
    Obj3E6BC *obj;
    Obj3E6BC *o;
    int q;
    int ret;
    int t;
    int j;
    int *base;
    int *rec;

    arr = D_800BC790;
    obj = (Obj3E6BC *)arr[0];

    if (D_800B84D4 != 1) {
        D_800B79B0 = D_800B79B0 + 1;
    }
    t = D_800B79B0 % D_800B79A8;

    pos[2] = -obj->f3c;
    pos[0] = -obj->f34;
    pos[1] = -obj->f38;
    D_800B79B0 = t;

    func_8004BB4C(pos, (Blk32 *)mat);
    SetRotMatrix(mat);
    SetTransMatrix(&D_800AB1BC);

    if (idx >= 0) {
        Obj3E6BC *p;
        p = (Obj3E6BC *)arr[idx];
        q = (p->f0c << 4) / D_800B79AC;
        if (D_800B79A8 < q) {
            q = -1;
        }
        ret = p->f0c;
    } else {
        q = -1;
        ret = 0x100000;
    }

    j = D_800B79B0 + D_800B79A8;
    j -= 1;
    j -= q;
    j = j % D_800B79A8;

    base = (int *)D_800B8910;
    rec = (int *)((char *)base + j * 16);

    pos[0] = (rec[0] - obj->f24) >> 11;
    pos[1] = (rec[1] - obj->f28) >> 11;
    pos[2] = (rec[2] - obj->f2c) >> 11;
    RotTransPers(pos, (short *)v, &out[0], &out[1]);

    rec = (int *)((char *)base + D_800B79B0 * 16);
    o = (Obj3E6BC *)D_800B803C;
    SetRotMatrix((char *)o + 0xD0);
    SetTransMatrix(&D_800AB1BC);

    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0x300;
    RotTrans(rot, rec, &out3);

    rec[0] = rec[0] << 16;
    rec[1] = rec[1] << 16;
    rec[2] = rec[2] << 16;

    rec[0] += o->f24;
    rec[1] += o->f28;
    rec[2] += o->f2c;

    v[0] = v[0] - 0xA0;
    v[1] = v[1] - 0x78;
    return ret;
}

void func_8003E928(void)
{
    int i;
    char *p;
    char *q;
    char *base;
    int pad[8]; /* FAKE(pad): frame size */
    short v[4];
    int out;

    base = func_8006452C(0x2B0);
    i = 0;
    D_800B79A0 = base;
    D_800B79A4 = base + 0x158;

    do {
        p = ((char **)&D_800B79A0)[i];
        i++;

        SetSprt((SPRT *)p);
        SetSemiTrans(p, 1);
        p[4] = 0x40;
        p[5] = 0x40;
        p[6] = 0x40;
        *(int *)(p + 0xC) = 0x6A;
        *(int *)(p + 0x10) = 0x170017;

        q = p + 0x14;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x18] = 0x40;
        p[0x19] = 0x40;
        p[0x1A] = 0x40;
        *(int *)(p + 0x20) = 0xB0;
        *(int *)(p + 0x24) = 0x110009;

        q = p + 0x28;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x2C] = 0x40;
        p[0x2D] = 0x40;
        p[0x2E] = 0x40;
        *(int *)(p + 0x34) = 0xA6;
        *(int *)(p + 0x38) = 0x110009;

        q = p + 0x3C;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x40] = 0x40;
        p[0x41] = 0x40;
        p[0x42] = 0x40;
        *(int *)(p + 0x48) = 0x94;
        *(int *)(p + 0x4C) = 0x110011;

        q = p + 0x50;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x54] = 0x40;
        p[0x55] = 0x40;
        p[0x56] = 0x40;
        *(int *)(p + 0x5C) = 0x82;
        *(int *)(p + 0x60) = 0x110011;

        q = p + 0x64;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x68] = 0x40;
        p[0x69] = 0x40;
        p[0x6A] = 0x40;
        *(int *)(p + 0x70) = 0x5C;
        *(int *)(p + 0x74) = 0xD000D;

        q = p + 0x78;
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0x84) = 0x10004;

        q = p + 0x88;
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0x94) = 0x10004;

        q = p + 0x98;
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xA4) = 0x10004;

        q = p + 0xA8;
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)(p + 0xB4) = 0x470001;

        q = p + 0xB8;
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);

        q = p + 0xC8;
        SetLineF3((LINE_F3 *)q);
        SetSemiTrans(q, 1);

        q = p + 0xE0;
        SetPolyF3((POLY_F3 *)q);
        SetSemiTrans(q, 1);

        q = p + 0xF4;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0xF8] = 0x40;
        p[0xF9] = 0x40;
        p[0xFA] = 0x40;
        *(int *)(p + 0x100) = 0x1056;
        *(int *)(p + 0x104) = 0x50005;

        q = p + 0x108;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x10C] = 0x40;
        p[0x10D] = 0x40;
        p[0x10E] = 0x40;
        *(int *)(p + 0x114) = 0x1040;
        *(int *)(p + 0x118) = 0x80015;

        q = p + 0x11C;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x120] = 0x40;
        p[0x121] = 0x40;
        p[0x122] = 0x40;
        *(int *)(p + 0x124) = 0xC90059;
        *(int *)(p + 0x128) = 0x55D0;
        *(int *)(p + 0x12C) = 0x80020;

        q = p + 0x130;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x134] = 0x40;
        p[0x135] = 0x40;
        p[0x136] = 0x40;
        *(int *)(p + 0x138) = 0xC90059;
        *(int *)(p + 0x13C) = 0x5CD0;
        *(int *)(p + 0x140) = 0x80020;

        q = p + 0x144;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p[0x148] = 0x40;
        p[0x149] = 0x40;
        p[0x14A] = 0x40;
        *(int *)(p + 0x14C) = 0xC90059;
        *(int *)(p + 0x150) = 0x63D0;
        *(int *)(p + 0x154) = 0x80020;
    } while (i < 2);

    i = 0;
    D_800B79A8 = 0x18;
    D_800B79AC = 0x1000;
    D_800B79B0 = 0;

    do {
        p = (char *)(i * 0x10);
        p += (int)D_800B8910;
        q = (char *)D_800B803C;
        SetRotMatrix(q + 0xD0);
        SetTransMatrix((void *)D_800AB1BC);
        i++;

        v[0] = 0;
        v[1] = 0;
        v[2] = 0x300;
        RotTrans(v, (int *)p, &out);

        ((int *)p)[0] <<= 16;
        ((int *)p)[1] <<= 16;
        ((int *)p)[2] <<= 16;
        ((int *)p)[0] += *(int *)(q + 0x24);
        ((int *)p)[1] += *(int *)(q + 0x28);
        ((int *)p)[2] += *(int *)(q + 0x2C);
    } while (i < 0x18);

    D_800B79B4 = 0;
}

/* Links the five tiles of a bar into the ordering table and, while the
   scaled first argument is under 0x49 and the indexed record's bit 2 is
   clear, a three-point marker (line strip or triangle). */
void func_8003EDB4(int xy, int flag, int idx)
{
    Gfx8074 *g;
    short x, y, h, q;
    char *p;
    int x0, x1, y0, y1, y2;
    int n;

    g = D_800B8074;
    x = *(unsigned short *)&D_800B8720 + *(unsigned short *)((char *)g + 0x4A);
    y = *(unsigned short *)&D_800B8728 - 0x11;
    if (idx < 0)
        return;

    p = ((char **)&D_800B79A0)[D_800B7E14];
    n = 486;
    h = (flag ? *(int *)((char *)g + 0xA8) : *(int *)((char *)g + 0xAC)) / n;
    q = xy / n;

    if (q < 0x49 && !(*D_800BC790[idx] & 4)) {
        int sx, sy;
        sx = x;
        x0 = sx - 5;
        sy = y;
        { int d = q - 0x44; y0 = sy - d; }
        x1 = sx - 1;
        { int d = q - 0x48; y1 = sy - d; }
        { int d = q - 0x4C; y2 = sy - d; }
        if (D_800B8218 & 0x1000) {
            int c = D_800B807C;
            *(int *)(p + 0xD0) = (y0 << 16) | x0;
            *(int *)(p + 0xD4) = (y1 << 16) | x1;
            *(int *)(p + 0xD8) = (y2 << 16) | x0;
            *(int *)(p + 0xCC) = c | 0x4A000000;
            addPrim(D_800B7F20, (u32 *)(p + 0xC8));
        } else {
            int c = D_800B807C;
            *(int *)(p + 0xE8) = (y0 << 16) | x0;
            *(int *)(p + 0xEC) = (y1 << 16) | x1;
            *(int *)(p + 0xF0) = (y2 << 16) | x0;
            *(int *)(p + 0xE4) = c | 0x22000000;
            addPrim(D_800B7F20, (u32 *)(p + 0xE0));
        }
    }

    {
    int sy, xs, ya, color;
    u32 *t;
    sy = y;
    xs = x;
    color = D_800B807C;
    *(int *)(p + 0x80) = (sy << 16) | xs;
    color |= 0x62000000;
    { int d = h - 0x48; ya = sy - d; }
    *(int *)(p + 0x7C) = color;
    t = (u32 *)(p + 0x78);
    addPrim(D_800B7F20, t);

    *(int *)(p + 0x8C) = color;
    *(int *)(p + 0x90) = (ya << 16) | xs;
    t = (u32 *)(p + 0x88);
    addPrim(D_800B7F20, t);

    *(int *)(p + 0x9C) = color;
    *(int *)(p + 0xA0) = ((sy + 0x48) << 16) | xs;
    t = (u32 *)(p + 0x98);
    addPrim(D_800B7F20, t);

    *(int *)(p + 0xAC) = color;
    *(int *)(p + 0xB0) = ((sy + 1) << 16) | xs;
    t = (u32 *)(p + 0xA8);
    addPrim(D_800B7F20, t);

    *(int *)(p + 0xBC) = color;
    *(int *)(p + 0xC0) = ((ya + 1) << 16) | (xs + 1);
    *(int *)(p + 0xC4) = ((h - 1) << 16) | 1;
    t = (u32 *)(p + 0xB8);
    addPrim(D_800B7F20, t);
    }
}

/* Positions and queues sprites of the current buffer (D_800B79A0): two
   when the value from func_8003E6BC exceeds the limit at D_800B8074 + 0xA4,
   otherwise one chosen by value * 52 / limit (when a1 is set) or a single
   one, then the sprite at +0x130. */
void func_8003F118(int a0, int a1)
{
    short xy[2];
    short v[4];
    char *p;
    char *q;
    int s0;
    int n;
    int code;
    int c; /* FAKE(pad): unused local; purpose unknown */

    s0 = func_8003E6BC(a0, (unsigned short *)v);
    if (!(D_800B8218 & 0x100000)) {
        func_8003EDB4(s0, a1, a0);
    }
    n = *(int *)((char *)D_800B8074 + 0xA4);
    p = ((char **)&D_800B79A0)[D_800B7E14];
    if (n < s0) {
        if (D_800B8218 & 0x2000) {
            q = p + 0xF4;
            *(int *)(p + 0xFC) = (D_800B8720 - 2) | ((D_800B8728 - 2) << 16);
        } else {
            q = p + 0x108;
            *(int *)(p + 0x110) = (D_800B8720 - 0xA) | (D_800B8728 << 16);
        }
        ((SPRT *)q)->clut = D_800B81F0;
        addPrim(D_800B7F20, q);
        if (D_800B820C == 0x100)
            q = p + 0x144;
        else
            q = p + 0x11C;
        ((SPRT *)q)->clut = D_800B81F0;
        addPrim(D_800B7F20, q);
    } else {
        if (D_800B8218 & 0x10000000)
            code = 0x78C0;
        else
            code = 0x7880;
        if (a1) {
            n = (s0 * 52) / n - 8;
            if (n < 0)
                n = 0;
            if (n > 0x20)
                n = 0x20;
            q = p;
            xy[0] = D_800B8720 - 0xB + v[0];
            xy[1] = D_800B8728 - 0xB + v[1];
            *(int *)(q + 8) = *(int *)xy;
            ((SPRT *)q)->clut = D_800B81F0;
            addPrim(D_800B7F20, q);
            if (n <= 0) {
                q += 0x50;
                xy[0] += 3;
                xy[1] += 3;
                ((SPRT *)q)->clut = code + 1;
                *(int *)(q + 8) = *(int *)xy;
                addPrim(D_800B7F20, q);
            } else if (n < 0x10) {
                q += 0x3C;
                xy[0] += 3;
                xy[1] += 3;
                ((SPRT *)q)->clut = code - (n - 0x10);
                *(int *)(q + 8) = *(int *)xy;
                addPrim(D_800B7F20, q);
            } else if (n == 0x10) {
                q += 0x28;
                xy[0] += 0xB;
                xy[1] += 3;
                ((SPRT *)q)->clut = code + 1;
                *(int *)(q + 8) = *(int *)xy;
                addPrim(D_800B7F20, q);
            } else if (n < 0x20) {
                q += 0x14;
                xy[0] += 0xB;
                xy[1] += 3;
                ((SPRT *)q)->clut = code - (n - 0x20);
                *(int *)(q + 8) = *(int *)xy;
                addPrim(D_800B7F20, q);
            } else {
                goto draw_marker; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
            }
        } else {
            q = p + 0x64;
            *(int *)(p + 0x6C) = ((D_800B8720 - 6 + v[0]) & 0xFFFF) |
                                 ((D_800B8728 - 6 + v[1]) << 16);
            ((SPRT *)q)->clut = D_800B81F0;
            addPrim(D_800B7F20, q);
        }
draw_marker:
        q = p + 0x130;
        ((SPRT *)q)->clut = D_800B81F0;
        addPrim(D_800B7F20, q);
    }
}

/* Allocates a 0x7B8-byte primitive buffer, splits it into two 0x3DC-byte
 * halves (D_800B79B8, D_800B79BC) and initialises the polygons, lines,
 * sprites, tile and draw areas in each. */
void func_8003F50C(void)
{
    RECT r;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 *t;
    u8 *u;
    u8 *base;
    int i;
    int j;

    base = (u8 *)func_8006452C(0x7B8);
    D_800B79B8 = base;
    D_800B79BC = base + 0x3DC;

    for (i = 0; i < 2; i++) {
        p = ((u8 **)&D_800B79B8)[i];

        SetPolyFT4((POLY_FT4 *)p);
        SetSemiTrans((void *)p, 1);

        *(u8 *)(p + 4) = 0x94;
        *(u8 *)(p + 5) = 0x94;
        *(u8 *)(p + 6) = 0x94;
        *(u16 *)(p + 0x16) = 5;
        SetLineF4((LINE_F4 *)(p + 0x28));

        *(u32 *)(p + 0x2C) = 0x4EFFFFFF;
        *(u8 *)(p + 0x3CF) = 1;
        *(u32 *)(p + 0x3D0) = 0xE1000039;
        *(u8 *)(p + 0x3D7) = 1;
        *(u32 *)(p + 0x3D8) = 0xE1000019;
        SetSprt((SPRT *)(p + 0xD4));

        t = p + 0xE8;

        *(u8 *)(p + 0xE0) = 0x54;
        *(u8 *)(p + 0xE1) = 6;
        *(u16 *)(p + 0xE4) = 7;
        *(u16 *)(p + 0xE6) = 9;
        *(u8 *)(p + 0xD8) = 0x80;
        *(u8 *)(p + 0xD9) = 0x80;
        *(u8 *)(p + 0xDA) = 0x80;
        *(u16 *)(p + 0xE2) = 0x7903;
        {
            u16 x = D_800B70F0;
            u16 y = D_800B70F2;

            *(u16 *)(p + 0xDC) = x - 3;
            *(u16 *)(p + 0xDE) = y - 4;
        }

        for (j = 0; j < 0x22;) {
            SetSprt((SPRT *)t);
            j++;
            *(u8 *)(t + 4) = 0x80;
            *(u8 *)(t + 5) = 0x80;
            *(u8 *)(t + 6) = 0x80;
            *(u8 *)(t + 0xC) = 0;
            *(u8 *)(t + 0xD) = 0;
            *(u16 *)(t + 0x10) = 3;
            *(u16 *)(t + 0x12) = 3;
            t += 0x14;
        }

        u = p + 0x390;
        SetPolyF3((POLY_F3 *)u);
        *(u8 *)(p + 0x394) = 0x20;
        *(u8 *)(p + 0x395) = 0x80;
        *(u8 *)(p + 0x396) = 0x20;
        SetSemiTrans((void *)u, 1);

        q = p + 0x44;
        SetLineF3((LINE_F3 *)q);
        q = p + 0x5C;
        *(u32 *)(p + 0x48) = 0x4A10FF30;
        {
            u16 x = D_800B70F0;
            u16 y = D_800B70F2;

            *(u16 *)(p + 0x4C) = x - 0x3C;
            *(u16 *)(p + 0x4E) = y - 0x3C;
            *(u16 *)(p + 0x50) = x + 0x3C;
            *(u16 *)(p + 0x52) = y - 0x3C;
            *(u16 *)(p + 0x54) = x + 0x3C;
            *(u16 *)(p + 0x56) = y + 0x3C;
        }

        SetLineF3((LINE_F3 *)q);
        s = p + 0x3B4;
        *(u32 *)(p + 0x60) = 0x4A10FF30;
        {
            u16 x = D_800B70F0;
            u16 y = D_800B70F2;

            *(u16 *)(p + 0x64) = x + 0x3C;
            *(u16 *)(p + 0x66) = y + 0x3C;
            *(u16 *)(p + 0x68) = x - 0x3C;
            *(u16 *)(p + 0x6A) = y + 0x3C;
            *(u16 *)(p + 0x6C) = x - 0x3C;
            *(u16 *)(p + 0x6E) = y - 0x3C;
        }

        CatPrim((int *)(p + 0x44), (int)q);

        q = p + 0x74;
        SetLineF3((LINE_F3 *)q);
        q = p + 0x8C;
        *(u32 *)(p + 0x78) = 0x4A10FF30;
        SetLineF3((LINE_F3 *)q);
        *(u32 *)(p + 0x90) = 0x4A10FF30;
        CatPrim((int *)(p + 0x74), (int)q);

        q = p + 0xA4;
        SetLineF3((LINE_F3 *)q);
        q = p + 0xBC;
        *(u32 *)(p + 0xA8) = 0x4A10FF30;
        SetLineF3((LINE_F3 *)q);
        *(u32 *)(p + 0xC0) = 0x4A10FF30;
        CatPrim((int *)(p + 0xA4), (int)q);

        SetTile((TILE *)(p + 0x3A4));
        *(u16 *)(p + 0x3B0) = 0x77;
        *(u16 *)(p + 0x3B2) = 0x77;
        *(u32 *)(p + 0x3A8) = D_800B70F4 | 0x62000000;
        {
            u16 x = D_800B70F0;
            u16 y = D_800B70F2;

            *(u16 *)(p + 0x3AC) = x - 0x3B;
            *(u16 *)(p + 0x3AE) = y - 0x3B;
        }

        r.x = 0;
        if (i != 0) {
            r.y = 0xF0;
        } else {
            r.y = 0;
        }
        r.w = 0x140;
        r.h = 0xF0;
        SetDrawArea((DR_AREA *)s, &r);

        s += 0xC;
        r.x = D_800B70F0 - 0x3B;
        {
            int y = *(s16 *)&D_800B70F2;

            if (i != 0) {
                r.y = y + 0xB5;
            } else {
                r.y = y - 0x3B;
            }
        }
        r.w = 0x77;
        r.h = 0x77;
        SetDrawArea((DR_AREA *)s, &r);
    }
}

#define addPrims(ot, p0, p1) setaddr(p1, getaddr(ot)), setaddr(ot, p0)

/* Radar update: places the view rectangle and the marker of the tracked
   target on the scratchpad, collects a blip (position, colour, shape) for each
   visible object, rotates all the points by the view heading and links the
   radar primitives of this frame. */
void func_8003F860(void)
{
    short xy[2];
    short off[2];
    int d;
    u8 *p;
    short *s;
    int x;
    int y;
    int k;
    int i;
    int a;
    int a0;
    int c;
    int sn;
    int *e;
    int t;
    int *pt;
    int *col;
    short *v;
    u8 *q;
    u8 *r;
    short *pxy;
    XY16 *w;
    RadarEnv1 *m;

    s = (short *)0x1F800200;
    pxy = xy;
    D_800B79C0 = 0;
    p = (&D_800B79B8)[D_800B7E14];
    r = p + 0x3B4;
    addPrim(D_800B7F20, r);
    r = p + 0x3C0;
    x = D_800B8568[0];
    y = -D_800B8568[2];
    x >>= 11;
    y >>= 11;
    x += 0x80000;
    y += 0x80000;
    x /= 4096;
    y /= 4096;
    off[0] = 0;
    off[1] = 0;
    if (x < 0x56) {
        off[0] = 0x56 - x;
        x = 0x56;
    } else if (x >= 0xAA) {
        off[0] = 0xA9 - x;
        x = 0xA9;
    }
    if (y < 0x56) {
        off[1] = 0x56 - y;
        y = 0x56;
    } else if (y >= 0xAA) {
        off[1] = 0xA9 - y;
        y = 0xA9;
    }
    if (x & 1) {
        x--;
        off[0]--;
    }
    pxy[0] = x;
    pxy[1] = y;
    s[8] = -4;
    s[9] = -0x31;
    s[10] = 4;
    s[11] = -0x31;
    s[12] = 0;
    s[13] = -0x37;
    s[14] = 0;
    s[15] = -0x25;
    s[0] = off[0] - 0x56;
    s[1] = off[1] - 0x56;
    s[2] = off[0] + 0x56;
    s[3] = off[1] - 0x56;
    s[4] = off[0] + 0x56;
    s[5] = off[1] + 0x56;
    s[6] = off[0] - 0x56;
    s[7] = off[1] + 0x56;
    s[0x10] = off[0] - 0x66;
    s[0x11] = off[1] - 0x66;
    s[0x12] = off[0] + 0x66;
    s[0x13] = off[1] - 0x66;
    s[0x14] = off[0] + 0x66;
    s[0x15] = off[1] + 0x66;
    s[0x16] = off[0] - 0x66;
    s[0x17] = off[1] + 0x66;
    i = func_80059CB4(3, &d);
    if (i >= 0 && d > 0x33A60) {
        int cx, cy;
        int *o;
        int ex;
        int *e;
        k = i;
        e = D_800BC790[k];
        o = D_800BC790[0];
        ex = e[9];
        a = -ratan2(e[11] - o[11], ex - o[9]) - D_800B8754;
        a0 = a;
        if (a > 0x1000)
            a -= 0x1000;
        if (a < 0)
            a += 0x1000;
        c = rcos(a);
        sn = rsin(a);
        cx = (c * 24 >> 12) + *(short *)&D_800B70F0;
        cy = (sn * 24 >> 12) + *(short *)&D_800B70F2;
        a = a0 + 0x400;
        c = rcos(a);
        sn = rsin(a);
        /* FAKE(dead): generates no code (the store is dead and the branch around it goes
           with it), but it ends the basic block here: retail allocates cx and
           cy as values that live across blocks, after a, c, p and s. */
        if (sn < 0)
            t = 0;
        s[0x5C] = (sn * 8 >> 12) + cx;
        s[0x5D] = (-(c * 8) >> 12) + cy;
        s[0x5E] = ((-(c * 4) - sn * 8) >> 12) + cx;
        s[0x5F] = ((c * 8 - sn * 4) >> 12) + cy;
        s[0x60] = ((c * 4 - sn * 8) >> 12) + cx;
        s[0x61] = ((sn * 4 + c * 8) >> 12) + cy;
    } else
        k = -1;

    v = s + 0x18;
    pt = D_800B8A90;
    col = D_800B8B18;
    for (i = 2; i < D_800B80AC + 1; i++) {
        if (D_800B79C0 >= 0x22)
            break;
        e = D_800BC790[i];
        if ((e[0] & 0x140) != 0x140)
            continue;
        if (e[3] > 0x40000)
            continue;
        if ((e[0] & 0x20) && !((D_800B84E0 & 0x3F) == *(short *)(e + 0x23) && D_800B8590 >= e[3])
            && (e[0] & 0x60000))
            continue;
        if (e[6] <= 0)
            continue;
        if ((e[0] & 0x20800) != 0x20800 && !(e[0] & 0x10000))
            continue;
        if (e[0] & 0x10800)
            *col = 0x64808080;
        else
            *col = 0x66202020;
        {
            int x, y;
            x = e[9] - D_800B8568[0];
            y = D_800B8568[2] - e[11];
            x >>= 11;
            y >>= 11;
            x /= 4096;
            y /= 4096;
            v[0] = x - 1;
            v[1] = y - 1;
        }
        t = (e[0] & 0x20000) ? 3 : 0;
        if (e[0] & 0x40000)
            t = 6;
        else if (e[0] & 2) {
            t++;
            if (e[0] & 4)
                t++;
        }
        v += 2;
        col++;
        *pt = D_800AB1DC[t];
        pt++;
        D_800B79C0++;
    }

    {
        int unused[6]; /* FAKE(pad): retail's frame has room for locals the code never touches */
    }
    c = rcos(-D_800B8754);
    sn = rsin(-D_800B8754);
    w = (XY16 *)s;
    for (i = 0; i < D_800B79C0 + 0xC; i++) {
        int x, y;
        x = w[i].x;
        y = w[i].y;
        w[i].x = *(short *)&D_800B70F0 + ((x * c - y * sn) >> 12);
        w[i].y = *(short *)&D_800B70F2 + ((x * sn + y * c) >> 12);
    }

    if (k >= 0 && (D_800B84E0 & 8)) {
        int t;
        t = D_800B84E0 & 7;
        p[0x394] = t * 4;
        p[0x395] = t << 5;
        p[0x396] = t * 4;
        *(int *)(p + 0x398) = *(int *)(s + 0x5C);
        *(int *)(p + 0x39C) = *(int *)(s + 0x5E);
        *(int *)(p + 0x3A0) = *(int *)(s + 0x60);
        addPrim(D_800B7F20, p + 0x390);
    }
    *(int *)(p + 0x30) = *(int *)(s + 8);
    *(int *)(p + 0x34) = *(int *)(s + 10);
    *(int *)(p + 0x38) = *(int *)(s + 12);
    *(int *)(p + 0x3C) = *(int *)(s + 14);
    addPrim(D_800B7F20, p + 0x28);
    if (((int *)D_800B8074)[0x7C / 4] || ((int *)D_800B8074)[0x80 / 4]) {
        q = p + 0xE8;
        v = s + 0x18;
        pt = D_800B8A90;
        col = D_800B8B18;
        for (i = 0; i < D_800B79C0; i++, col++, v += 2, pt++, q += 0x14) {
            *(int *)(q + 4) = *col;
            *(int *)(q + 8) = *(int *)v;
            *(int *)(q + 0xC) = *pt;
            addPrim(D_800B7F20, q);
        }
    }
    q = p + 0xD4;
    addPrim(D_800B7F20, q);
    m = (RadarEnv1 *)(p + 0x3CC);
    setlen(m, 1);
    m->code[0] = GetTPage(0, D_800B7F5C, 0x240, 0x100) | 0xE1000000;
    addPrim(D_800B7F20, m);
    *(int *)(p + 0x7C) = *(int *)(s + 0);
    *(int *)(p + 0x80) = *(int *)(s + 2);
    *(int *)(p + 0x84) = *(int *)(s + 4);
    *(int *)(p + 0x94) = *(int *)(s + 4);
    *(int *)(p + 0x98) = *(int *)(s + 6);
    *(int *)(p + 0x9C) = *(int *)(s + 0);
    setaddr(p + 0x8C, getaddr(D_800B7F20));
    d = 0xFF;
    setaddr(D_800B7F20, p + 0x74);
    *(int *)(p + 0xA8) = 0x480000FF;
    *(int *)(p + 0xAC) = *(int *)(s + 0x10);
    *(int *)(p + 0xB0) = *(int *)(s + 0x12);
    *(int *)(p + 0xB4) = *(int *)(s + 0x14);
    *(int *)(p + 0xC0) = 0x480000FF;
    *(int *)(p + 0xC4) = *(int *)(s + 0x14);
    *(int *)(p + 0xC8) = *(int *)(s + 0x16);
    *(int *)(p + 0xCC) = *(int *)(s + 0x10);
    addPrims(D_800B7F20, p + 0xA4, p + 0xBC);
    *(short *)(p + 0xC) = (xy[0] - 0x56) | ((xy[1] - 0x56) << 8);
    *(short *)(p + 0x14) = (xy[0] + 0x56) | ((xy[1] - 0x56) << 8);
    *(short *)(p + 0x24) = (xy[0] + 0x56) | ((xy[1] + 0x56) << 8);
    *(short *)(p + 0x1C) = (xy[0] - 0x56) | ((xy[1] + 0x56) << 8);
    *(int *)(p + 0x8) = *(int *)(s + 0);
    *(int *)(p + 0x10) = *(int *)(s + 2);
    *(int *)(p + 0x20) = *(int *)(s + 4);
    *(int *)(p + 0x18) = *(int *)(s + 6);
    *(short *)(p + 0xE) = 0x7B40;
    addPrim(D_800B7F20, p);
    addPrim(D_800B7F20, r);
    addPrim(D_800B7F20, p + 0x3A4);
    addPrims(D_800B7F20, p + 0x44, p + 0x5C);
    m = (RadarEnv1 *)(p + 0x3D4);
    addPrim(D_800B7F20, m);
}

/* Allocates the two radar primitive buffers (one per frame, 0xC9C bytes each)
   and sets up their fixed primitives. */
void func_800403B8(void)
{
    int i;
    int j;
    unsigned int a;
    char *p, *q;
    SPRT *sp;
    TILE *tp;
    int y;

    D_800B79C8[0] = func_8006452C(0x1938);
    D_800B79CC = D_800B79C8[0] + 0xC9C;
    D_800B8BA0[0] = 0x7902;
    D_800B8BA4[0] = 0x7901;
    D_800B8BA2[0] = 0x7903;
    D_800B8BA6[0] = 0x78C0;
    D_800B8BA8[0] = 0x7900;
    D_800B8BAC[0] = 0xF06E00;
    D_800B8BB4[0] = 0xF0F0;
    D_800B8BB0[0] = 0xF0F0F0;
    D_800B8BB8[0] = 0xF0;
    D_800B8BBC[0] = 0xF000F0;

    for (i = 0; i < 2; i++) {
        p = D_800B79C8[i];
        SetSprt((SPRT *)p);
        SetSemiTrans(p, 1);
        p[4] = 0x80;
        p[5] = 0x80;
        p[6] = 0x80;
        *(unsigned int *)(p + 0x8) = 0x220000;
        *(unsigned int *)(p + 0xC) = 0x79011C82;
        *(unsigned int *)(p + 0x10) = 0x50049;
        sp = (SPRT *)(p + 0x14);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x18] = 0x80;
        p[0x19] = 0x80;
        p[0x1A] = 0x80;
        *(unsigned int *)(p + 0x1C) = 0x22;
        *(unsigned int *)(p + 0x20) = 0x7901330C;
        *(unsigned int *)(p + 0x24) = 0x490005;
        CatPrim((int *)p, (int)sp);
        sp = (SPRT *)(p + 0x28);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x2C] = 0x80;
        p[0x2D] = 0x80;
        p[0x2E] = 0x80;
        *(unsigned int *)(p + 0x30) = 0x410001;
        *(unsigned int *)(p + 0x34) = 0x79019E94;
        *(unsigned int *)(p + 0x38) = 0x60021;
        CatPrim((int *)(p + 0x14), (int)sp);
        sp = (SPRT *)(p + 0x3C);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x40] = 0x80;
        p[0x41] = 0x80;
        p[0x42] = 0x80;
        *(unsigned int *)(p + 0x44) = 0x290000;
        *(unsigned int *)(p + 0x48) = 0x79011782;
        *(unsigned int *)(p + 0x4C) = 0x50049;
        sp = (SPRT *)(p + 0x50);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x54] = 0x80;
        p[0x55] = 0x80;
        p[0x56] = 0x80;
        *(unsigned int *)(p + 0x58) = 0x22;
        *(unsigned int *)(p + 0x5C) = 0x79013306;
        *(unsigned int *)(p + 0x60) = 0x490005;
        CatPrim((int *)(p + 0x3C), (int)sp);
        sp = (SPRT *)(p + 0x64);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x68] = 0x80;
        p[0x69] = 0x80;
        p[0x6A] = 0x80;
        *(unsigned int *)(p + 0x6C) = 0x410001;
        *(unsigned int *)(p + 0x70) = 0x79019E72;
        *(unsigned int *)(p + 0x74) = 0x60021;
        CatPrim((int *)(p + 0x50), (int)sp);
        sp = (SPRT *)(p + 0x78);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x7C] = 0x80;
        p[0x7D] = 0x80;
        p[0x7E] = 0x80;
        *(unsigned int *)(p + 0x80) = 0x300000;
        *(unsigned int *)(p + 0x84) = 0x79011282;
        *(unsigned int *)(p + 0x88) = 0x50049;
        sp = (SPRT *)(p + 0x8C);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0x90] = 0x80;
        p[0x91] = 0x80;
        p[0x92] = 0x80;
        *(unsigned int *)(p + 0x94) = 0x22;
        *(unsigned int *)(p + 0x98) = 0x79013300;
        *(unsigned int *)(p + 0x9C) = 0x490005;
        CatPrim((int *)(p + 0x78), (int)sp);
        sp = (SPRT *)(p + 0xA0);
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p[0xA4] = 0x80;
        p[0xA5] = 0x80;
        p[0xA6] = 0x80;
        *(unsigned int *)(p + 0xA8) = 0x410001;
        *(unsigned int *)(p + 0xAC) = 0x79019E50;
        *(unsigned int *)(p + 0xB0) = 0x60021;
        CatPrim((int *)(p + 0x8C), (int)sp);
        SetLineF3((void *)((p + 0xB4)));
        *(unsigned int *)(p + 0xB8) = 0x4A00FF00;
        *(unsigned int *)(p + 0xBC) = 0xF;
        *(unsigned int *)(p + 0xC0) = 0x240024;
        *(unsigned int *)(p + 0xC4) = 0x39;
        SetLineF3((void *)((p + 0xCC)));
        *(unsigned int *)(p + 0xD0) = 0x4A00FF00;
        *(unsigned int *)(p + 0xD4) = 0xA;
        *(unsigned int *)(p + 0xD8) = 0x2B0024;
        *(unsigned int *)(p + 0xDC) = 0x3E;
        SetLineF3((void *)((p + 0xE4)));
        *(unsigned int *)(p + 0xE8) = 0x4A00FF00;
        *(unsigned int *)(p + 0xEC) = 0x7;
        *(unsigned int *)(p + 0xF0) = 0x320024;
        *(unsigned int *)(p + 0xF4) = 0x41;
        sp = (SPRT *)(p + 0xFC);
        SetLineF4((void *)sp);
        *(unsigned int *)(p + 0x100) = 0x4E00FF00;
        *(unsigned int *)(p + 0x104) = 0x14001B;
        *(unsigned int *)(p + 0x108) = 0x13001D;
        *(unsigned int *)(p + 0x10C) = 0x12001F;
        *(unsigned int *)(p + 0x110) = 0x120024;
        q = p + 0x118;
        SetLineF4((void *)q);
        *(unsigned int *)(p + 0x11C) = 0x4E00FF00;
        *(unsigned int *)(p + 0x120) = 0x14002D;
        *(unsigned int *)(p + 0x124) = 0x13002B;
        *(unsigned int *)(p + 0x128) = 0x120029;
        *(unsigned int *)(p + 0x12C) = 0x120024;
        CatPrim((int *)sp, (int)q);
        q = p + 0x134;
        SetLineF4((void *)q);
        *(unsigned int *)(p + 0x138) = 0x4E00FF00;
        *(unsigned int *)(p + 0x13C) = 0xC0012;
        *(unsigned int *)(p + 0x140) = 0x90017;
        *(unsigned int *)(p + 0x144) = 0x8001E;
        *(unsigned int *)(p + 0x148) = 0x70024;
        q = p + 0x150;
        SetLineF4((void *)q);
        *(unsigned int *)(p + 0x154) = 0x4E00FF00;
        *(unsigned int *)(p + 0x158) = 0xC0036;
        *(unsigned int *)(p + 0x15C) = 0x90031;
        *(unsigned int *)(p + 0x160) = 0x8002A;
        *(unsigned int *)(p + 0x164) = 0x70024;
        CatPrim((int *)(p + 0x134), (int)q);
        q = p + 0x16C;
        SetLineF4((void *)q);
        *(unsigned int *)(p + 0x170) = 0x4E00FF00;
        *(unsigned int *)(p + 0x174) = 0x5000A;
        *(unsigned int *)(p + 0x178) = 0x3000E;
        *(unsigned int *)(p + 0x17C) = 0x10012;
        *(unsigned int *)(p + 0x180) = 0x17;
        q = p + 0x188;
        SetLineF4((void *)q);
        *(unsigned int *)(p + 0x18C) = 0x4E00FF00;
        *(unsigned int *)(p + 0x190) = 0x5003E;
        *(unsigned int *)(p + 0x194) = 0x3003A;
        *(unsigned int *)(p + 0x198) = 0x10036;
        *(unsigned int *)(p + 0x19C) = 0x31;
        CatPrim((int *)(p + 0x16C), (int)q);
        q = p + 0x1A4;
        SetTile((void *)(p + 0x1D4));
        *(unsigned int *)(p + 0x1D8) = 0x62000200;
        *(unsigned int *)(p + 0x1DC) = 0x0;
        *(unsigned int *)(p + 0x1E0) = 0x490049;
        SetLineF3((void *)q);
        *(unsigned int *)(p + 0x1A8) = 0x4A00FF00;
        *(unsigned int *)(p + 0x1AC) = 0x9C0008;
        *(unsigned int *)(p + 0x1B0) = 0x9C0052;
        *(unsigned int *)(p + 0x1B4) = 0xE60052;
        sp = (SPRT *)(p + 0x1BC);
        SetLineF3((void *)sp);
        *(unsigned int *)(p + 0x1C0) = 0x4A00FF00;
        *(unsigned int *)(p + 0x1C4) = 0xE60052;
        *(unsigned int *)(p + 0x1C8) = 0xE60008;
        *(unsigned int *)(p + 0x1CC) = 0x9C0008;
        CatPrim((int *)q, (int)sp);
        a = (i != 0) ? 0xF0 : 0;
        setlen(&((RadarPrims *)p)->area[0], 2);
        y = a;
        ((RadarPrims *)p)->area[0].code[0] = (y << 10) | 0xE3000000;
        ((RadarPrims *)p)->area[0].code[1] = ((y + 0xEF) << 10) | 0xE400013F;
        setlen(&((RadarPrims *)p)->area[1], 2);
        y = a + 0x9D;
        ((RadarPrims *)p)->area[1].code[0] = (y << 10) | 0xE3000009;
        ((RadarPrims *)p)->area[1].code[1] = ((y + 0x48) << 10) | 0xE4000051;
        setlen(&((RadarPrims *)p)->ofs[0], 1);
        y = a;
        ((RadarPrims *)p)->ofs[0].code[0] = (y << 11) | 0xE5000000;
        setlen(&((RadarPrims *)p)->ofs[1], 1);
        y = a + 0x9D;
        ((RadarPrims *)p)->ofs[1].code[0] = (y << 11) | 0xE5000009;
        setlen(&((RadarPrims *)p)->mode[0], 1);
        ((RadarPrims *)p)->mode[0].code[0] = 0xE1000439;
        setlen(&((RadarPrims *)p)->mode[1], 1);
        ((RadarPrims *)p)->mode[1].code[0] = 0xE1000419;
        setlen(&((RadarPrims *)p)->mode[2], 1);
        ((RadarPrims *)p)->mode[2].code[0] = 0xE1000439;
        setlen(&((RadarPrims *)p)->mode[3], 1);
        ((RadarPrims *)p)->mode[3].code[0] = 0xE1000419;
        sp = ((RadarPrims *)p)->s1;
        for (j = 0; j < 0x20; j++, sp++) {
            SetSprt(sp);
            SetSemiTrans(sp, 1);
            sp->tag.r0 = 0x80;
            sp->tag.g0 = 0x80;
            sp->tag.b0 = 0x80;
        }
        tp = ((RadarPrims *)p)->t1;
        for (j = 0; j < 0x20; j++, tp++) {
            SetTile(tp);
            *(unsigned int *)&tp->w = 0x30003;
        }
        tp = ((RadarPrims *)p)->t2;
        for (j = 0; j < 0x10; j++, tp++) {
            SetTile(tp);
            ((unsigned int *)tp)[1] = 0x60D0D080;
            *(unsigned int *)&tp->w = 0x20002;
        }
        sp = ((RadarPrims *)p)->s2;
        for (j = 0; j < 0x20; j++, sp++) {
            SetSprt(sp);
            SetSemiTrans(sp, 1);
            sp->tag.r0 = 0x80;
            sp->tag.g0 = 0x80;
            sp->tag.b0 = 0x80;
            *(unsigned int *)&sp->u0 = 0xF3C;
            *(unsigned int *)&sp->w = 0x30003;
        }
        SetLineF2(&((RadarPrims *)p)->la);
        ((unsigned int *)&((RadarPrims *)p)->la)[1] = 0x40F06E00;
        SetLineF2(&((RadarPrims *)p)->lb);
        ((RadarPrims *)p)->lb.tag.r0 = 0xFF;
        ((RadarPrims *)p)->lb.tag.g0 = 0;
        ((RadarPrims *)p)->lb.tag.b0 = 0;
        SetLineF3(&((RadarPrims *)p)->lc);
        ((RadarPrims *)p)->lc.tag.r0 = 0xFF;
        ((RadarPrims *)p)->lc.tag.g0 = 0;
        ((RadarPrims *)p)->lc.tag.b0 = 0;
        tp = ((RadarPrims *)p)->t0;
        for (j = 0; j < 0x23; j++, tp++) {
            SetTile(tp);
            ((unsigned int *)tp)[1] = 0x6000FF00;
            if (j % 7) {
                *(unsigned int *)&tp->w = 0x10001;
            } else {
                *(unsigned int *)&tp->w = 0x10003;
            }
            if (j != 0) {
                CatPrim((int *)(tp - 1), (int)tp);
            }
        }
    }
}

/* Radar display: links this frame's primitives from D_800B79C8[D_800B7E14]
   for scale `mode` (0..2), projects fixed points into line primitives,
   collects up to 42 blips (12-byte records at 0x1F800200) from the
   D_800BC790 actors and the D_800B8760 entries flagged 0x100, rotated by
   -D_800B8754, and links a sprite or tile per blip by its type. The blips
   of actors `tgt`, `lock` and `sel` are marked. */
void func_80040D00(int mode, int tgt, int lock, int sel)
{
    Pt40D00 pt[2];
    Pt40D00 pt4[4];
    char *A;
    char *B;
    char *T;
    unsigned int n;
    int uu, vv, w, h;
    char *p;
    char *q;
    int c, s;
    int cy;
    int i;
    int x, y, z;
    int *e;
    int fl;
    int ang;
    Blip40D00 *b;
    char *m;
    char *spr;
    char *s16;
    char *tile;
    char *t8;
    int type;
    unsigned char col;
    int v;
    int clut;
    int X, Y;

    n = 0;
    b = (Blip40D00 *)0x1F800200;
    p = D_800B79C8[D_800B7E14];
    T = p + 0x214;
    setlen(T, 1);
    ((int *)T)[1] = (D_800B7F5C << 5) | 0xE1000419;
    addPrim(D_800B7F20, T);
    q = p + 0x1A4;
    setaddr(p + 0x1BC, getaddr(D_800B7F20)), setaddr(D_800B7F20, q);
    A = p + 0x1E4;
    B = p + 0x1FC;
    addPrim(D_800B7F20, B);
    T = p + 0x21C;
    addPrim(D_800B7F20, A);
    B = p + 0x208;
    A = p + 0x1F0;
    if (D_800B8074->f7C == 0 && D_800B8074->f88 != 0) {
        tile = p + 0x234;
        setaddr(p + 0x454, getaddr(D_800B7F20)), setaddr(D_800B7F20, tile);
        if (D_800B84D4 != 0) {
            srand(D_800B84E0 * 5 - 1);
        }
        i = 0;
        do {
            int r;
            i++;
            r = rand() / 442 % 73 + 1;
            *(int *)(tile + 8) = ((rand() / 442 % 73 + 1) << 16) | r;
            tile += 0x10;
        } while (i < 0x23);
    }
    c = rcos(-D_800B8754);
    s = rsin(-D_800B8754);
    if (mode != 0) {
        cy = 0x2B;
        if (mode == 2) {
            cy = 0x32;
        }
    } else {
        cy = 0x24;
    }
    spr = p + 0xC64;
    if (D_800B820C == 0x100) {
        type = (D_800BEBB8 + D_800BEBC0) >> 1;
        pt[0].y = D_800BEBBC;
        pt[0].x = type;
        pt[1].x = type;
        pt[1].y = D_800BEBC4;
        if (D_800B7E18 & 0x10000000) {
            int t = type + 0x42000;
            pt[0].x = t;
            pt[1].x = t;
        }
        for (i = 0; i < 2; i++) {
            int x, y;
            x = ((pt[i].x - D_800B8568[0]) >> 11) / (0x71D >> mode);
            y = ((D_800B8568[2] - pt[i].y) >> 11) / (0x71D >> mode);
            pt[i].x = ((x * c - y * s) >> 12) + 0x24;
            pt[i].y = cy + ((x * s + y * c) >> 12);
            pt[i].x = (unsigned short)pt[i].x;
            pt[i].y = (unsigned short)pt[i].y;
        }
        *(int *)(spr + 8) = (pt[0].y << 16) | pt[0].x;
        *(int *)(spr + 0xC) = (pt[1].y << 16) | pt[1].x;
        addPrim(D_800B7F20, spr);
    }
    if (D_800B8074->f4 & 8) {
        char *q = p + 0xC74;
        if (D_800B84E0 & 0x10) {
            spr = p + 0xC84;
            if (D_800B8690 == 0x19) {
                pt4[0].x = 0x073FE800;
                pt4[0].y = 0xFC950000;
                pt4[1].x = 0x073FE800;
                pt4[1].y = 0xFA240000;
                pt4[2].x = 0x077E6800;
                pt4[2].y = 0xFAA10000;
                pt4[3].x = 0x07016800;
                pt4[3].y = 0xFAA10000;
            } else {
                pt4[0].x = 0xFA41F800;
                pt4[0].y = 0x01D4C000;
                pt4[1].x = 0xFA41F800;
                pt4[1].y = 0x0445C000;
                pt4[2].x = 0xFA807800;
                pt4[2].y = 0x03C8C000;
                pt4[3].x = 0xFA037800;
                pt4[3].y = 0x03C8C000;
            }
            for (i = 0; i < 4; i++) {
                int x, y;
                x = ((pt4[i].x - D_800B8568[0]) >> 11) / (0x71D >> mode);
                y = ((D_800B8568[2] - pt4[i].y) >> 11) / (0x71D >> mode);
                pt4[i].x = ((x * c - y * s) >> 12) + 0x24;
                pt4[i].y = cy + ((x * s + y * c) >> 12);
                pt4[i].x = (unsigned short)pt4[i].x;
                pt4[i].y = (unsigned short)pt4[i].y;
            }
            *(int *)(q + 8) = (pt4[0].y << 16) | pt4[0].x;
            *(int *)(q + 0xC) = (pt4[1].y << 16) | pt4[1].x;
            *(int *)(spr + 8) = (pt4[2].y << 16) | pt4[2].x;
            *(int *)(spr + 0xC) = (pt4[1].y << 16) | pt4[1].x;
            *(int *)(spr + 0x10) = (pt4[3].y << 16) | pt4[3].x;
            addPrim(D_800B7F20, q);
            addPrim(D_800B7F20, spr);
        }
    }
    for (i = 2; i < D_800B80AC + 1; i++) {
        if (n >= 0x2A)
            break;
        e = D_800BC790[i];
        fl = e[0];
        if ((fl & 0x140) != 0x140)
            continue;
        if (e[6] <= 0)
            continue;
        if (e[3] > 0x16A09)
            continue;
        if ((fl & 0x20) && D_800B8590 < e[3] && (fl & 0x60000))
            continue;
        x = (e[9] - D_800B8568[0]) >> 11;
        x /= 0x71D >> mode;
        z = (e[10] - D_800B8568[1]) >> 11;
        y = (D_800B8568[2] - e[11]) >> 11;
        if ((unsigned int)(x + 0x3A) >= 0x75)
            continue;
        y /= 0x71D >> mode;
        if ((unsigned int)(y + 0x3A) >= 0x75)
            continue;
        ang = (e[14] - D_800B8754 + 0x2080) & 0xFFF;
        ang >>= 8;
        if (z < -0xFA0)
            z = 2;
        else
            z = z < 0xFA1;
        b->x = ((x * c - y * s) >> 12) + 0x24;
        b->y = cy + ((x * s + y * c) >> 12);
        if (e[0] & 0x10000)
            b->kind = 0;
        else if ((unsigned short)(((unsigned short *)e)[0x48] - 2) < 2)
            b->kind = 2;
        else
            b->kind = 1;
        {
            int f = e[0];
            if (f & 1) {
                if ((f & 0x20) && e[5] == 0 && !(f & 0x10000))
                    b->type = 2;
                else
                    b->type = 1;
            } else if (f & 4)
                b->type = 0x10;
            else
                b->type = 4;
        }
        if (i == tgt)
            b->type |= 0x80;
        if (i == lock && !(e[0] & 0x20))
            b->type |= 0x40;
        if (i == sel)
            b->kind = 4;
        if (e[0] & 0x800)
            b->kind = 3;
        b->zc = z;
        b->ang = ang;
        b->d = e[3];
        b++;
        n++;
    }
    for (i = 0; i < 16; i++) {
        int y;
        if (n >= 0x2A)
            break;
        m = D_800B8760 + i * 0x60;
        if (!(*(int *)(m + 0x48) & 0x100))
            continue;
        x = ((*(int *)m - D_800B8568[0]) >> 11) / (0x71D >> mode);
        y = (D_800B8568[2] - *(int *)(m + 8)) >> 11;
        if ((unsigned int)(x + 0x3A) >= 0x75)
            continue;
        y /= 0x71D >> mode;
        if ((unsigned int)(y + 0x3A) >= 0x75)
            continue;
        n++;
        b->x = ((x * c - y * s) >> 12) + 0x24;
        b->y = cy + ((x * s + y * c) >> 12);
        b->type = 8;
        b++;
    }
    spr = p + mode * 0x3C;
    q = p + (mode * 0x18 + 0xB4);
    setaddr(spr + 0x28, getaddr(D_800B7F20)), setaddr(D_800B7F20, spr);
    addPrim(D_800B7F20, q);
    if (mode != 2) {
        char *r = p + (mode * 0x38 + 0xFC);
        setaddr(r + 0x1C, getaddr(D_800B7F20)), setaddr(D_800B7F20, r);
    }
    b = (Blip40D00 *)0x1F800200;
    spr = p + 0x464;
    s16 = p + 0x9E4;
    tile = p + 0x6E4;
    t8 = p + 0x8E4;
    addPrim(D_800B7F20, T);
    T += 8;
    if (D_800B8074->f7C != 0 || D_800B8074->f80 != 0) {
        for (i = 0; i < (int)n; i++, b++) {
            type = b->type;
            col = 0x80;
            if ((type & 0x80) && (D_800B84E0 & 1))
                continue;
            switch (type & 0x1F) {
            case 1:
                clut = D_800B8BA0[b->kind];
                if (type & 0x40) {
                    if (D_800B84E0 * 8 % 128 < 0x40)
                        col = D_800B84E0 * 8 % 64 + 0x40;
                    else
                        col = 0x80 - D_800B84E0 * 8 % 64;
                }
                spr[4] = col;
                spr[5] = col;
                spr[6] = col;
                switch (b->zc) {
                case 0:
                    vv = 0x22;
                    w = 4;
                    h = 4;
                    X = (b->x - 2) & 0xFFFF;
                    Y = b->y - 2;
                    uu = b->ang * 4 + 0x80;
                    break;
                case 1:
                    vv = 0x18;
                    w = 6;
                    h = 6;
                    X = (b->x - 3) & 0xFFFF;
                    Y = b->y - 3;
                    uu = b->ang * 6;
                    break;
                case 2:
                    vv = 0x1E;
                    w = 8;
                    h = 8;
                    X = (b->x - 4) & 0xFFFF;
                    Y = b->y - 4;
                    uu = b->ang * 8;
                    break;
                }
                *(int *)(spr + 8) = (Y << 16) | X;
                *(int *)(spr + 0xC) = (clut << 16) | (vv << 8) | uu;
                *(int *)(spr + 0x10) = (h << 16) | w;
                addPrim(D_800B7F20, spr);
                spr += 0x14;
                break;
            case 2:
                v = 0x100 - (b->d << 8) / D_800B8590;
                clut = D_800B8BA0[b->kind];
                if (v < 0)
                    v = 0;
                if (v > 0x80)
                    v = 0x80;
                spr[4] = v;
                spr[5] = v;
                spr[6] = v;
                switch (b->zc) {
                case 0:
                    vv = 0x22;
                    w = 4;
                    h = 4;
                    X = (b->x - 2) & 0xFFFF;
                    Y = b->y - 2;
                    uu = b->ang * 4 + 0x80;
                    break;
                case 1:
                    vv = 0x18;
                    w = 6;
                    h = 6;
                    X = (b->x - 3) & 0xFFFF;
                    Y = b->y - 3;
                    uu = b->ang * 6;
                    break;
                case 2:
                    vv = 0x1E;
                    w = 8;
                    h = 8;
                    X = (b->x - 4) & 0xFFFF;
                    Y = b->y - 4;
                    uu = b->ang * 8;
                    break;
                }
                *(int *)(spr + 8) = (Y << 16) | X;
                *(int *)(spr + 0xC) = (clut << 16) | (vv << 8) | uu;
                *(int *)(spr + 0x10) = (h << 16) | w;
                addPrim(D_800B7F20, spr);
                spr += 0x14;
                break;
            case 4:
                *(int *)(tile + 4) = D_800B8BAC[b->kind] | 0x60000000;
                X = (b->x - 1) & 0xFFFF;
                Y = b->y - 1;
                *(int *)(tile + 8) = (Y << 16) | X;
                addPrim(D_800B7F20, tile);
                tile += 0x10;
                break;
            case 8:
                *(int *)(t8 + 8) = *(int *)&b->x;
                addPrim(D_800B7F20, t8);
                t8 += 0x10;
                break;
            case 16:
                clut = D_800B8BA0[b->kind];
                X = (b->x - 1) & 0xFFFF;
                Y = b->y - 1;
                *(int *)(s16 + 8) = (Y << 16) | X;
                ((SPRT *)s16)->clut = clut;
                addPrim(D_800B7F20, s16);
                s16 += 0x14;
                break;
            }
        }
    }
    addPrim(D_800B7F20, T);
    tile = p + 0x1D4;
    addPrim(D_800B7F20, tile);
    addPrim(D_800B7F20, B);
    addPrim(D_800B7F20, A);
    T += 8;
    addPrim(D_800B7F20, T);
}

