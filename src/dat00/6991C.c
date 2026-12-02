#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: other units reach D_800B83E8 as a scalar with $gp; this
   one indexes it with lui. */
extern unsigned char D_800B83E8[];
#define OT (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178))

int func_8008191C(char *p) {
    if (func_80082314(p) != 0) {
        return 0;
    }
    if (func_800823A8(p) != 0) {
        return 0;
    }
    if (func_8008243C(p) != 0) {
        return 0;
    }
    if (func_800824D0(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return func_80082040(p);
}

int func_8008198C(char *p) {
    if (func_8008243C(p) != 0) {
        return 0;
    }
    if (func_800824D0(p) != 0) {
        return 0;
    }
    if (func_80082314(p) != 0) {
        return 0;
    }
    if (func_800823A8(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return func_80082040(p);
}

int func_800819FC(char *p) {
    if (func_80082314(p) != 0) {
        return 0;
    }
    if (func_800823A8(p) != 0) {
        return 0;
    }
    if (func_800824D0(p) != 0) {
        return 0;
    }
    if (func_8008243C(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return func_80082040(p);
}

int func_80081A6C(char *p) {
    if (func_800824D0(p) != 0) {
        return 0;
    }
    if (func_8008243C(p) != 0) {
        return 0;
    }
    if (func_80082314(p) != 0) {
        return 0;
    }
    if (func_800823A8(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return func_80082040(p);
}

#define OTS(i) (((Disp8008 *)D_800B8008)->ot[D_800B7E14] + (i))

void func_80081ADC(void *p)
{
    S82040 *s = (S82040 *)p;
    TILE *t;

    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = s->h4;
    t->y0 = s->h6;
    t->w = s->h8;
    t->h = 2;
    t->tag.g0 = s->b3 << 4;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.code &= ~2;
    D_800B83EC++;

    t++;
    t->x0 = s->h4;
    t->y0 = s->h6;
    t->w = 1;
    t->h = s->hA;
    t->tag.g0 = s->b3 << 4;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.code &= ~2;
    CatPrim((int *)(D_800B8680[D_800B7E14] + (D_800B83EC - 1)), (int)t);
    D_800B83EC++;

    t++;
    t->x0 = s->h4 + s->h8;
    t->y0 = s->h6;
    t->w = 1;
    t->h = s->hA;
    t->tag.g0 = s->b3 << 4;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.code &= ~2;
    CatPrim((int *)(D_800B8680[D_800B7E14] + (D_800B83EC - 1)), (int)t);
    D_800B83EC++;

    t++;
    t->x0 = s->h4;
    t->y0 = s->h6 + s->hA;
    t->w = s->h8 + 1;
    t->h = 2;
    t->tag.g0 = s->b3 << 4;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.code &= ~2;
    CatPrim((int *)(D_800B8680[D_800B7E14] + (D_800B83EC - 1)), (int)t);
    AddPrims((P_TAG *)((Disp8008 *)D_800B8008)->ot[D_800B7E14], (P_TAG *)(D_800B8680[D_800B7E14] + (++D_800B83EC - 4)), (P_TAG *)t);

    t++;
    t->tag.code |= 2;
    if (s->b1 == 0) {
        t->tag.r0 = 0;
        t->tag.g0 = 0;
        t->tag.b0 = 0;
    } else {
        t->tag.r0 = 0;
        t->tag.g0 = (15 - (s->b3 >> 2)) << 4;
        t->tag.b0 = 0;
    }
    t->x0 = s->h4;
    t->y0 = s->h6;
    t->w = s->h8;
    t->h = s->hA;
    addPrim(OTS(1), t);
    D_800B83EC++;

    t++;
    t->tag.r0 = 0;
    t->tag.g0 = 0;
    t->tag.b0 = 0;
    t->tag.code |= 2;
    t->x0 = s->h4;
    t->y0 = s->h6;
    t->w = s->h8;
    t->h = s->hA;
    addPrim(OTS(1), t);
    D_800B83EC++;
}

/* Adds two TILEs for the rectangle at arg + 4 (x, y, w, h): an inset one
   whose green is (15 - arg[3] / 4) * 16 when arg[1] is set (black
   otherwise), then the full rectangle with green arg[3] * 16. The second
   word of the ordering-table entry is updated in place, the second time
   through the tag view. */
void func_80081EA4(void *arg)
{
    TILE *prim;
    u8 *tp;

    prim = D_800B8680[D_800B7E14] + D_800B83EC;
    prim->tag.code &= 0xFD;
    tp = arg;
    if (tp[1] == 0) {
        prim->tag.r0 = 0;
        prim->tag.g0 = 0;
        prim->tag.b0 = 0;
    } else {
        prim->tag.r0 = 0;
        prim->tag.g0 = (0xF - (tp[3] >> 2)) << 4;
        prim->tag.b0 = 0;
    }
    prim->x0 = *(u16 *)(tp + 4) + 1;
    prim->y0 = *(u16 *)(tp + 6) + 2;
    prim->w = *(u16 *)(tp + 8) - 2;
    prim->h = *(u16 *)(tp + 10) - 4;
    setaddr(prim, getaddr(OT + 1));
    {
        u32 *ot = OT;
        D_800B83EC++;
        *(u32 *)((char *)ot + 4) = (*(u32 *)((char *)ot + 4) & 0xFF000000) | ((u32)prim & 0xFFFFFF);
    }

    prim++;
    prim->tag.code &= 0xFD;
    prim->tag.r0 = 0;
    prim->tag.g0 = tp[3] << 4;
    prim->tag.b0 = 0;
    prim->x0 = *(u16 *)(tp + 4);
    prim->y0 = *(u16 *)(tp + 6);
    prim->w = *(u16 *)(tp + 8);
    prim->h = *(u16 *)(tp + 10);
    setaddr(prim, getaddr(OT + 1));
    {
        u32 *ot = OT;
        D_800B83EC++;
        setaddr(ot + 1, prim);
    }
}

int func_80082040(char *p)
{
    S82040 *s = (S82040 *)p;
    int old;

    if (s->h4 >= 0x141) goto end; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    if (s->h4 + s->h8 < 0) goto end;
    if (s->h6 >= 0x1E1) goto end;
    if (s->h6 + s->hA < 0) goto end;

    if (s->h14 >= 0) {
        if (s->b13 == 1) {
            old = D_800B83A8;
            D_800B83A8 = s->b12;
        }

        D_800B83AC = 0;
        D_800B80CC = 1;

        if (s->h14 == 0 && s->b2 == 1) {
            if (s->b1 != 0)
                D_800B83AC = 3;
            s->h14 = func_8008085C(s->ptr, s->h4 + s->b10,
                                   s->h6 + s->b11, s->h16);
            if (D_800B7FA8 & 1) {
                if (*(u8 *)(s->ptr + s->h16) != 0x20)
                    func_80062984(6, 0x54, 0x54);
                s->h16 = (s16)(*(u16 *)&s->h16 + 1);
            }
        } else if (s->h14 == 2 && s->b2 == 1) {
            if (s->b1 != 0)
                D_800B83AC = 3;
            s->h14 = func_800808A8(s->ptr, s->h4 + s->b10,
                                   s->h6 + s->b11, s->h16);
            if (D_800B7FA8 & 1) {
                if (*(u8 *)(s->ptr + s->h16) != 0x20)
                    func_80062984(6, 0x54, 0x54);
                s->h16 = (s16)(*(u16 *)&s->h16 + 1);
            }
        } else if (s->h14 == 1) {
            if (s->b1 != 0)
                D_800B83AC = 3;
            else
                D_800B83AC = s->hE;
            func_80080428(s->ptr, s->h4 + s->b10, s->h6 + s->b11);
        }

        if (s->b13 == 1)
            D_800B83A8 = old;
    }

    if (s->b1 >= 3) goto end;

    if (s->b1 == 0) {
        if (s->b3 < 8)
            s->b3 = 7;
        else if (D_800B85E0 & 1)
            s->b3 = s->b3 - 1;
        else
            s->b3 = 7;
    } else if (s->b1 == 1) {
        s->b3 = 0xF;
    } else if (s->b1 == 2) {
        int flags = D_800B85E0;
        if (flags & 0x20)
            s->b3 = 0xF - ((flags & 0x1F) >> 1);
        else
            s->b3 = (flags & 0x1F) >> 1;
    }

    if (s->b0 == 0)
        func_80081ADC(s);
    else
        func_80081EA4(s);

end:
    ;
}

int func_80082314(char *p) {
    short *q = (short *)p;
    if (q[4] == q[14]) return 0;
    q[4] = q[18] + (q[14] - q[18]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    func_80082040(p);
    return 1;
}

int func_800823A8(char *p) {
    short *q = (short *)p;
    if (q[5] == q[15]) return 0;
    q[5] = q[19] + (q[15] - q[19]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    func_80082040(p);
    return 1;
}

int func_8008243C(char *p) {
    short *q = (short *)p;
    if (q[2] == q[12]) return 0;
    q[2] = q[16] + (q[12] - q[16]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    func_80082040(p);
    return 1;
}

int func_800824D0(char *p) {
    short *q = (short *)p;
    if (q[3] == q[13]) return 0;
    q[3] = q[17] + (q[13] - q[17]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    func_80082040(p);
    return 1;
}

void func_80082564(int arg)
{
    S82564 *p = (S82564 *)arg;
    Prim82564 *prim;

    if (p->f10 != 0) {
        if (p->f10 == 16) {
            p->f10 = 0;
            p->f08 = p->f14;
            p->f0C = p->f18;
            p->f0A = p->f16;
            p->f0E = p->f1A;
        } else {
            p->f08 = p->f1C + (p->f14 - p->f1C) * p->f10 / 16 + (p->f14 - p->f1C) * (16 - p->f10) / 32;
            p->f0C = p->f20 + (p->f18 - p->f20) * p->f10 / 16 + (p->f18 - p->f20) * (16 - p->f10) / 32;
            p->f0A = p->f1E + (p->f16 - p->f1E) * p->f10 / 16 + (p->f16 - p->f1E) * (16 - p->f10) / 32;
            p->f0E = p->f22 + (p->f1A - p->f22) * p->f10 / 16 + (p->f1A - p->f22) * (16 - p->f10) / 32;
            p->f10 = p->f10 + 1;
        }
    }

    if (p->f0A >= 0x1E1) return;
    if (p->f0E >= 0x1E1) return;
    if (p->f08 >= 0x141) return;
    if (p->f0C >= 0x141) return;

    prim = (Prim82564 *)(D_800B8370[D_800B7E14] + D_800B81FC);

    prim->x0 = p->f08;
    prim->y0 = p->f0A;
    prim->x1 = p->f0C;
    prim->y1 = p->f0E;
    prim->r = p->unk5 << 4;
    prim->g = p->unk6 << 4;
    prim->b = p->unk7 << 4;

    if (p->unk4 == 0) {
        addPrim((u32 *)(*(int *)((char *)(D_800B7E14 * 4 + D_800B8008) + 0x178) + 0x1FFC), (u32 *)prim);
    }
    if (p->unk4 == 1) {
        addPrim((u32 *)(*(int *)((char *)(D_800B7E14 * 4 + D_800B8008) + 0x178) + 0x8), (u32 *)prim);
    }

    D_800B81FC = D_800B81FC + 1;
}

/* Allocates the work buffers and sets up two 64x32 grey sprites. */
void func_8008287C(void) {
    int i;
    SPRT *s;
    D_800B8400 = 0;
    D_800B875C = 9;
    D_800B80B0 = (SPRT *)func_8006452C(0x28);
    for (i = 0; i < 2; i++) {
        D_800B7DC0[i] = (int)func_8006452C(0x18);
    }
    for (i = 0; i < 2; i++) {
        SetDrawMode((DR_MODE *)D_800B7DC0[i], 0, 0, 8, 0);
        SetDrawMode((DR_MODE *)(D_800B7DC0[i] + 0xC), 0, 0, 8, 0);
        s = D_800B80B0 + i;
        SetSprt(s);
        s->w = 0x40;
        s->h = 0x20;
        s->tag.r0 = 0x80;
        s->tag.g0 = 0x80;
        s->tag.b0 = 0x80;
    }
}

void func_80082984(int idx)
{
    int off;
    int val;
    SPRT *spr;

    if (idx < 0) {
        D_800B8400 = idx;
        return;
    }

    if (idx != D_800B8400) {
        val = D_800B875C * 8 + 0xF8;
        if (D_800B7D14 == 2)
            D_800B875C = 9;
        if (D_800B875C < 9)
            D_800B875C = D_800B875C + 1;
        else
            D_800B8400 = idx;
        idx = D_800B8400;
        off = idx * 8;
    } else {
        int x;
        x = D_800B875C;
        D_800B8400 = idx;
        val = x * 8 + 0xF8;
        if (x > 0)
            D_800B875C = x - 1;
        off = idx * 8;
    }

    SetDrawMode((DR_MODE *)D_800B7DC0[D_800B7E14], 0, 1,
                  *(short *)(D_800AEECE + off), 0);
    SetDrawMode((DR_MODE *)(D_800B7DC0[D_800B7E14] + 0xC), 0, 0,
                  *(short *)(D_800AEECE + off), 0);

    spr = D_800B80B0 + D_800B7E14;

    if (D_800B875C != 0)
        D_800B7BC0 = 0x7C;

    if (D_800B7BC0 != 0)
        D_800B7BC0 = D_800B7BC0 - 4;

    spr->tag.r0 = D_800B7BC0 - 0x80;
    spr->tag.g0 = D_800B7BC0 - 0x80;
    spr->tag.b0 = D_800B7BC0 - 0x80;
    spr->x0 = val;
    spr->y0 = *(u16 *)(D_800AEECC + off);
    spr->u0 = *(u16 *)(D_800AEED0 + off);
    spr->v0 = *(u16 *)(D_800AEED2 + off);
    spr->clut = (idx == 0xE) ? 0x798A : 0x7950;

    setaddr(D_800B7DC0[D_800B7E14] + 0xC, spr);
    setaddr(spr, D_800B7DC0[D_800B7E14]);
    setaddr(D_800B7DC0[D_800B7E14],
            getaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178)));
    setaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178),
            D_800B7DC0[D_800B7E14] + 0xC);
}

void func_80082C00(void) {
}

void func_80082C08(void) {
}

void func_80082C10(void) {
}

void func_80082C18(void) {
}

/* Formats a frame count (clamped, 60 per second) as a 10-byte string "HHH:MM'SS\""
 * (hours, minutes, seconds), blank-padding the first two digits. */
void func_80082C20(int a0, void *out)
{
    char *a1 = out;
    int v = a0;
    int h, m, s, c;

    if (v > 0xCDFE5FF)
        v = 0xCDFE5FF;
    if (v < 0)
        v = 0;

    v /= 60;
    h = v / 3600;
    m = v / 60 % 60;
    s = v % 60;

    if (h < 100)
        c = ' ';
    else
        c = h / 100 + '0';
    a1[0] = c;
    if (h < 10)
        a1[1] = ' ';
    else
        a1[1] = (h / 10) % 10 + '0';
    a1[2] = h % 10 + '0';
    a1[3] = ':';
    a1[4] = m / 10 + '0';
    a1[5] = m % 10 + '0';
    a1[6] = '\'';
    a1[7] = s / 10 + '0';
    a1[8] = s % 10 + '0';
    a1[9] = '"';
    a1[10] = '\0';
}

void func_80082E0C(int frames, u8 *out) {
    int q;
    int r;
    int seconds;
    int minutes;
    int centis;

    if (frames > 0x34BBF) {
        frames = 0x34BBF;
    }
    out[2] = 0x27;
    out[5] = 0x22;
    out[8] = 0;
    if (frames <= 0) {
        out[7] = 0x2D;
        out[6] = 0x2D;
        out[4] = 0x2D;
        out[3] = 0x2D;
        out[1] = 0x2D;
        out[0] = 0x2D;
        return;
    }

    q = frames / 60;
    r = frames - q * 60;
    frames = q;

    seconds = frames / 60;
    minutes = seconds;
    seconds = frames - minutes * 60;
    centis = r * 100 / 60;

    if (minutes < 10) {
        out[0] = 0x20;
    } else {
        out[0] = (minutes / 10) % 10 + 0x30;
    }
    out[1] = minutes % 10 + 0x30;
    out[3] = seconds / 10 + 0x30;
    out[4] = seconds % 10 + 0x30;
    out[6] = centis / 10 + 0x30;
    out[7] = centis % 10 + 0x30;
}

/* Write n right-aligned in width - 1 characters: the sign (space or minus) in
   buf[0], digits ending at buf[width - 2], spaces before them, a terminating
   zero; 0 shows as a single 0. */
void func_80082FF4(int n, char *buf, int width) {
    int start;

    if (n < 0) {
        n = -n;
        buf[0] = '-';
    } else {
        buf[0] = ' ';
    }
    buf[width - 1] = 0;
    width -= 2;
    for (start = width; width > 0; width--) {
        if (n == 0) {
            if (width == start) {
                buf[width] = '0';
            } else {
                buf[width] = ' ';
            }
        } else {
            buf[width] = n % 10 + '0';
            n /= 10;
        }
    }
}

/* Resets menu state and reads the saved selection. */
void func_80083090(void) {
    D_800B8620 = 0;
    D_800B82AC = 0;
    D_800B865C = 1;
    D_800B7DEC = 1;
    D_800B8084 = 0;
    D_800B8511 = 0;
    D_800B8100 = 0;
    D_800B80F0 = 0;
    D_800B7F28 = D_800B84CC;
    func_8008319C();
    func_8008375C();
    func_8008962C();
    func_800832E0(0);
    D_800B7CD8 = D_800B7CD8 & 1;
    if (D_800B7CCC == 1) {
        D_800B7CD8 = 0;
    }
    func_80068DD4(1, 1, 0);
    if (((Work71A8 *)D_800B71A8)->w[0x4C / 4] & 0x400) {
        D_800B8620 = 1;
        D_800B7EBC = 1;
        if (D_800B7CCC == 2 && ((Work71A8 *)D_800B71A8)->w[0x30 / 4] == D_800B83E8[1]) {
            D_800B7CD8 = 1;
        } else {
            D_800B7CD8 = 0;
        }
        D_800B7FAC = D_800B83E8[D_800B7CD8];
    }
}

/* Clears byte 0 of the sixteen D_800B8594 records, then sets up entries 0-3
   with fixed sizes and the words of D_800AEFAC..D_800B7524. */
void func_8008319C(void)
{
    int i;
    E *e, *p1, *p2, *p3;

    for (i = 0; i < 16; i++)
        EN(i)->c0 = 0;

    for (i = 0; i < 4; i++) {
        EN(i)->c2 = 4;
        EN(i)->c3 = 0xB;
        p1 = EN(i);
        p1->s18 = i * 0x46 + 0x14;
        p1->s4 = p1->s20 = 0x14;
        p1->s6 = p1->s22 = 0x28;
        p1->s1C = p1->s8 = p1->s24 = 0x3C;
        p1->s1A_ = p1->s1E = p1->sA = p1->s26 = 0x28;
        p1->sC = 0;
        p1->c11 = 0xC;
        p2 = EN(i);
        p2->c13 = 0;
        p2->s14 = -1;
        p3 = EN(i);
        p3->sE = 7;
        p3->s16 = 0;
    }
    e = EN(0);
    e->c10 = 8;
    e->s6 = e->s22 = -0x29;
    e->w28 = (int)D_800AEFAC;
    EN(1)->w28 = (int)D_800AEFB8;
    EN(1)->c10 = 8;
    EN(2)->w28 = (int)D_800B751C;
    EN(2)->c10 = 0xC;
    EN(3)->w28 = (int)D_800B7524;
    EN(3)->c10 = 8;
}

void func_800832E0(int a) {
    char *p = D_800B7CA0;
    short *q;
    short *r;
    p[7] = 3;
    q = (short *)D_800B7CA0;
    *(short *)p = 0;
    q[1] = 1;
    q[8] = 0;
    if (a == 0) {
        q[4] = 0x140;
        q[5] = 0x1E0;
        q[6] = 0;
        q[7] = 0;
    }
    r = (short *)D_800B7CA0;
    r[10] = 0x104;
    r[11] = 0x118;
    r[12] = 0x44;
    r[13] = 0x68;
    r[14] = (unsigned short)r[4];
    r[15] = (unsigned short)r[5];
    r[16] = (unsigned short)r[6];
    r[17] = (unsigned short)r[7];
}

void func_80083368(void) {
    char *p = D_800B7CA0;
    char *q;
    *(short *)p = 6;
    p[7] = 3;
    q = D_800B7CA0;
    *(short *)(q + 2) = 1;
    *(short *)(q + 0x14) = 0x104;
    *(short *)(q + 0x16) = 0xA0;
    *(short *)(q + 0x18) = 0x44;
    *(short *)(q + 0x10) = 0;
    *(short *)(q + 0x1A) = 0x68;
    *(short *)(q + 0x1C) = *(unsigned short *)(q + 8);
    *(short *)(q + 0x1E) = *(unsigned short *)(q + 0xA);
    *(short *)(q + 0x20) = *(unsigned short *)(q + 0xC);
    *(short *)(q + 0x22) = *(unsigned short *)(q + 0xE);
}

void func_800833D4(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)func_8006452C(0x50);
    D_800B8734 = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        ((int *)p)[0] = 0x09000000;
        ((int *)p)[1] = 0x2C808080;
        p->tpage = 0x8B;
    }
}

/* Fills this frame's POLY_FT4 at D_800B8734 (texture half chosen by
   D_800B7CD8) and links it into the ordering table. */
void func_8008342C(void)
{
    POLY_FT4 *p = &D_800B8734[D_800B7E14];

    if (D_800B7CD8 == 0) {
        p->clut = 0x7850;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0x40;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0x60;
        p->u3 = 0x40;
        p->v3 = 0x60;
    } else {
        p->clut = 0x7890;
        p->u0 = 0x40;
        p->v0 = 0;
        p->u1 = 0x80;
        p->v1 = 0;
        p->u2 = 0x40;
        p->v2 = 0x60;
        p->u3 = 0x80;
        p->v3 = 0x60;
    }
    p->x0 = 0xE4;
    p->y0 = 0xE8;
    p->x1 = 0x124;
    p->y1 = 0xE8;
    p->x2 = 0xE4;
    p->y2 = 0x148;
    p->x3 = 0x124;
    p->y3 = 0x148;
    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), p);
}
