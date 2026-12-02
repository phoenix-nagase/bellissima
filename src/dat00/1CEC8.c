#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Steps the mode in D_800B7E58 (0-3) on input bits 0x800/0x400 and fills
   the position and angle block at D_800BC130 for that mode. */
void func_80034EC8(void)
{
    short loc[4];
    int *s1;
    int a1;

    s1 = D_800B803C;
    if (D_800B7D14 != 5) {
        if (D_800B7D78 & 0x800) {
            D_800B7E58++;
        } else if (D_800B7D78 & 0x400) {
            D_800B7E58--;
        }
    }
    a1 = D_800B7E58 & 3;
    D_800B7E58 = a1;

    if (a1 == 0) {
        *(V4 *)&D_800BC130[13] = *(V4 *)&s1[9];
        D_800B86F0 = 0x400;
        D_800B8474 = 0xC8 - (s1[10] >> 11);
        if (D_800B7F70 == D_800B7FC4 || D_800B82A8 != D_800B7E58 ||
            (D_800B7D78 & 0xC00))
            func_800330AC((int)D_800BC130, (int)(D_800BC790[0] + 9));
        else
            func_800330AC((int)D_800BC130, 0);
    } else if (a1 == 1 || (a1 >= 2 && !(*D_800BC790[0] & 0x400))) {
        D_800BC130[0] = s1[9] + 0x2EE000;
        D_800BC130[1] = s1[10] - 0x2EE000;
        D_800BC130[2] = s1[11];
        if (D_800B7F70 == D_800B7FC4 || (D_800B7D78 & 0xC00) ||
            D_800B82A8 != a1 || D_800B82A8 >= 2) {
            *(int *)0x1F800088 = 0;
            *(int *)0x1F800084 = 0;
            *(int *)0x1F800080 = 0;
            func_80027040((int *)0x1F800080, D_800BC130, s1 + 9, loc);
            D_800BC130[6] = 0;
            D_800BC130[4] = loc[0];
            D_800BC130[5] = loc[1];
            func_80060080(D_800BC130 + 4, D_800BC130 + 25, (short *)(D_800BC130 + 43));
        }
    } else {
        *(V4 *)&D_800BC130[0] = *(V4 *)&s1[9];
        D_1F800080[8] = s1[13];
        D_1F800080[9] = s1[14];
        D_1F800080[10] = s1[15];
        RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
        SetRotMatrix((void *)0x1F800098);
        *(int *)0x1F8000B4 = 0;
        *(int *)0x1F8000B0 = 0;
        *(int *)0x1F8000AC = 0;
        SetTransMatrix((void *)0x1F800098);
        if (D_800B7E58 & 1) {
            D_800BC130[4] = -s1[13];
            D_800BC130[5] = s1[14] + 0x800;
            D_800BC130[6] = -s1[15];
            D_1F800080[9] = 0x30;
            D_1F800080[10] = -0x17C;
        } else {
            *(V4 *)&D_800BC130[4] = *(V4 *)&s1[13];
            D_1F800080[9] = 0x20;
            D_1F800080[10] = 0xA0;
        }
        D_1F800080[8] = 0x20;
        RotTrans((short *)0x1F800090, D_800BC130 + 13, (int *)0x1F8000D8);
        D_800BC130[0] -= D_800BC130[13] << 11;
        D_800BC130[1] -= D_800BC130[14] << 11;
        D_800BC130[2] -= D_800BC130[15] << 11;
        func_80060080(D_800BC130 + 4, D_800BC130 + 25, (short *)(D_800BC130 + 43));
    }
    D_800B82A8 = D_800B7E58;
}

/* Per-frame reset: advances two counters and clears the first word of
   entries in several object tables (some kept by their flags). */
void func_800352D0(void)
{
    int pad[2]; /* FAKE(pad): frame size */
    int i;
    int n;
    int k;
    char *p, *p2, *p3, *p5, *p6;

    D_800B7F70 = D_800B7FC4;
    if (D_800B7D14 != 5) {
        if ((D_800B7FB0 & 0x1000) == 0)
            D_800B7E58 = (D_800B7E58 + 1) & 3;
    }

    p = D_800B85D0;
    D_800B7D30 = D_800B7D30 + 1;
    *D_800B7C94 = 0;
    for (i = 0; i < 0x20; i++) {
        if ((*(int *)p & 0xF) != 3)
            *(int *)p = 0;
        p += 0xCC;
    }

    p2 = D_800B8494;
    p2 += 0x17A0;
    for (i = 0x3F; i >= 0; i--) {
        *(int *)p2 = 0;
        p2 -= 0x60;
    }

    p3 = D_800B8760;
    p3 += 0x5A0;
    for (i = 0xF; i >= 0; i--) {
        *(int *)(p3 + 0x48) = 0;
        p3 -= 0x60;
    }

    for (i = 1; i < 0x40; i++)
        *D_800BC790[i] = 0;

    if (D_800B8470 > 0) {
        k = 0x4000100;
        n = D_800B8470;
        p5 = D_800B7DF4;
        i = 0;
        do {
            if ((*(int *)p5 & k) != k)
                *(int *)p5 = 0;
            i++;
            p5 += 0x48;
        } while (i < n);
    }

    p6 = (char *)D_800B8564;
    p6 += 0x2958;
    for (i = 0x3F; i >= 0; i--) {
        *(int *)p6 = 0;
        p6 -= 0xA8;
    }
}

void func_80035428(int arg0)
{
    S_35428 *p;
    S_35428 *rec;
    A_35428 args;
    int base, g4, g8, gC, g14, idx;
    int r0, r4, r8, rC;
    int x, t, y;

    D_800B8074 = (Gfx8074 *)func_8006452C(0xB38);
    D_800B7F48 = func_8006452C(0x400);

    p = D_800BC114[0];

    if (p->unk0 == 0) {
        p->unk0 = 1;
        p->unk4 = (int)p + p->unk4;
        p->unk8 = (int)p + p->unk8;
        p->unkC = (int)p + p->unkC;
        p->unk10 = (int)p + p->unk10;
        p->unk14 = (int)p + p->unk14;
    }

    base = p->unk10;
    g4 = p->unk4;
    g8 = p->unk8;
    gC = p->unkC;
    idx = D_800BC790[0][2];
    g14 = p->unk14;

    rec = (S_35428 *)(base + idx * 20);

    rC = rec->unkC;
    r0 = rec->unk0;
    args.f1 = 0x1199;
    args.f0 = r0;
    r4 = rec->unk4;
    D_800B8718 = (char *)g4;
    D_800B8744 = g8;
    D_800B8060 = gC;
    D_800B8480 = (Glyph *)g14;
    args.f2 = r4;
    r8 = rec->unk8;

    args.f4 = rC;
    x = rC / 2 + 7;
    t = (0x4D - x) / 2 + 0xE;
    args.f6 = x;
    y = x + t;
    args.f5 = arg0;
    args.f7 = y;
    args.f8 = y;
    args.f3 = r8;

    func_80035834(&args, rec->unk10);
    func_80035D00();
}

/* Builds the flag word at D_800B8074 from the button state D_800B820C and
   other globals, then runs the per-frame calls, two of them only when flags
   0x10 or 8 are set. */
void func_80035574(int *arg)
{
    int c;

    D_800B7F20 = *(P_TAG **)((D_800B7E14 << 2) + D_800B8008 + 0x178);

    ((G8074 *)D_800B8074)->f0 = 0;
    if (D_800B820C & 0x19F)
        ((G8074 *)D_800B8074)->f0 = 1;

    c = D_800B820C;
    if (c & 0x83) {
        ((G8074 *)D_800B8074)->f0 |= 0x6E;
        if ((((D_800B7FB0 & 0x1000) && (c & 1)) && D_800B80C0 == 0)
            || D_800BD12C[0] != 0)
            ((G8074 *)D_800B8074)->f0 |= 0x10;
    } else if (c & 0x100) {
        int t = ((G8074 *)D_800B8074)->f0;
        ((G8074 *)D_800B8074)->f0 = t | 0x20;
        if ((unsigned)(D_800B7DB0 - 3) < 2)
            ((G8074 *)D_800B8074)->f0 = t | 0x6C;
    } else {
        if (((c & 0x10) && D_800BC8C0[0] != 0 && !(((G8074 *)D_800B8074)->f4 & 4))
            || ((D_800B820C & 4) && D_800BC8BC[0] != 0))
            ((G8074 *)D_800B8074)->f0 |= 0x20;
    }

    if (D_800B7DB0 < 2 && (D_800B820C & 0x100))
        ((G8074 *)D_800B8074)->f0 &= ~1;

    if ((D_800B820C & 4) && D_800B8690 == 0x21 && D_800B7DB0 < 6)
        ((G8074 *)D_800B8074)->f0 = 0;

    if (((G8074 *)D_800B8074)->f0 & 0x10)
        ((G8074 *)D_800B8074)->f0 &= ~8;

    if (D_800B868C == 3 || (D_800B8698 & 0x404) == 0x400)
        ((G8074 *)D_800B8074)->f0 = 0;

    func_80038740();
    func_8003A158(arg);

    if (((G8074 *)D_800B8074)->f0 & 0x10)
        func_8003F860();

    if (((G8074 *)D_800B8074)->f0 & 8)
        func_80040D00(((G8074 *)D_800B8074)->f94, ((G8074 *)D_800B8074)->f98, ((G8074 *)D_800B8074)->f9C, ((G8074 *)D_800B8074)->fA0);

    func_80039260();
}

/* Sets up the block at D_800B8074 and the flag word D_800B8218 from the
   record a, the count b (times 30) and settings in D_800B7F64 and
   D_800B71A8, clears D_800BD108[0..19] and allocates two buffers. */
void func_80035834(A_35428 *a, int b)
{
    int *t4;
    Gfx8074 *g;
    Gfx8074 *h;
    unsigned char *c;
    unsigned char *s;
    int f49;
    int f48;
    int t2;
    int i;
    int *p; /* FAKE(pad): unused local; purpose unknown */
    int vv;
    int v18;
    int t;
    int v48;

    t4 = D_800BC790[0];
    g = D_800B8074;
    c = D_800B7F64;
    D_800B8720 = 0xA0;
    D_800B8728 = 0x78;
    *(int *)((char *)g + 4) = 3;
    s = (unsigned char *)D_800B71A8;
    D_800B8218 = 0;
    *(int *)((char *)g + 0) = -1;
    *(int *)((char *)g + 0xB4) = 0;
    *(int *)((char *)g + 0x10) = 0;
    *(int *)((char *)g + 0x14) = 0;
    *(int *)((char *)g + 0x18) = 0;
    f49 = s[0x49] != 0;
    f48 = s[0x48] != 0;
    t = *(int *)(c + 0x20);
    *(int *)((char *)g + 0x28) = t;
    *(int *)((char *)g + 0x2C) = *(int *)(c + 0x24);
    *(int *)((char *)g + 0x30) = *(int *)(c + 0x20) * 1800;
    *(int *)((char *)g + 0x34) = *(int *)(c + 0x24) * 30;
    t2 = c[0x40];
    v48 = c[0x48];
    *(int *)((char *)g + 0x94) = 0;
    *(int *)((char *)g + 0x98) = -1;
    *(int *)((char *)g + 0x9C) = -1;
    *(int *)((char *)g + 0xA0) = -1;
    *(int *)((char *)g + 0x80) = 0;
    *(int *)((char *)g + 0x84) = 0;
    *(int *)((char *)g + 0x88) = 0;
    *(int *)((char *)g + 0x7C) = v48;
    if (D_800B83B4 & 0x1000) {
        int av = D_800B7ED4;
        int m = D_800B8690;
        *(int *)((char *)g + 0x8C) = 0xFFE70000;
        *(int *)((char *)g + 0x90) = (av + 0x384) << 11;
        if (m == 6 || m == 0x10) {
            *(int *)((char *)g + 0x90) = (av + 0x3E8) << 11;
            *(int *)((char *)g + 0x8C) = 0xFFEA2000;
        }
    } else {
        *(int *)((char *)g + 0x90) = 0x80000000;
        *(int *)((char *)g + 0x8C) = 0xFFDA8000;
    }

    h = D_800B8074;
    *(int *)((char *)h + 0xA4) = a->f1;
    *(int *)((char *)h + 0xA8) = a->f2;
    *(int *)((char *)h + 0xAC) = a->f3;
    *(int *)((char *)h + 0x74) = a->f4;
    *(int *)((char *)h + 0x78) = a->f5;
    *(short *)((char *)h + 0x50) = a->f6;
    *(short *)((char *)h + 0x48) = a->f8;
    *(short *)((char *)h + 0x46) = -a->f8;
    *(short *)((char *)h + 0x44) = -a->f7;
    *(short *)((char *)h + 0x4A) = a->f8 - 8;
    *(short *)((char *)h + 0x4C) = (a->f8 - 2) * 2;
    *(short *)((char *)h + 0x4E) = (a->f7 - 0x12) * 2;
    *(short *)((char *)h + 0x52) = (a->f8 + 0x10) / 2;
    *(short *)((char *)h + 0x54) = (a->f8 + 0x10) / 2;
    *(int *)((char *)h + 0x38) = b * 30;
    if (a->f0 & 1)
        D_800B8218 |= 1;
    if (a->f0 & 2)
        D_800B8218 |= 2;
    if (a->f0 & 4)
        D_800B8218 |= 4;
    if (a->f0 & 8)
        D_800B8218 |= 0x400;
    if (a->f0 & 0x10)
        D_800B8218 |= 0x800;
    if (a->f0 & 0x20)
        D_800B8218 |= 0x1000;
    if (a->f0 & 0x40)
        D_800B8218 |= 0x2000;
    if (a->f0 & 0x80)
        D_800B8218 |= 0x8000;
    if (a->f0 & 0x100)
        D_800B8218 |= 0x4000;
    v18 = t4[6];
    *(int *)((char *)h + 0x24) = 0x1000;
    *(int *)((char *)h + 0x3C) = 0x1000;
    D_800B81F0 = 0x7880;
    D_800B807C = 0x8000;
    *(int *)((char *)h + 0x58) = 0;
    *(int *)((char *)h + 0x5C) = 0;
    D_800B7F5C = 1;
    *(int *)((char *)h + 0x40) = v18;
    if (f48)
        D_800B8218 |= 0x80000000;
    if (!f49)
        D_800B8218 |= 0x40000100;
    else if (a->f0 & 1)
        D_800B8218 |= 0x100;
    if (D_800B8690 != 0x19)
        t2 = 0;
    if (t2 == 0)
        D_800B8218 |= 0x40000;
    else if (t2 == 1)
        D_800B8218 |= 0x20000;
    vv = D_800B8218;
    D_800B8754 = 0;
    D_800B8704 = 0;
    vv |= 0x10000;
    vv |= 0x200000;
    D_800B8218 = vv;
    for (i = 0x13; i >= 0; i--)
        D_800BD108[i] = 0;
    t = (int)func_8006452C(0xFA0);
    *(int *)((char *)D_800B8074 + 0xB8) = t;
    *(int *)((char *)D_800B8074 + 0x8) = (int)func_8006452C(0x1860);
    *(int *)((char *)D_800B8074 + 0xBC) = *(int *)((char *)D_800B8074 + 0xB8) + 0x7D0;
    *(int *)((char *)D_800B8074 + 0xC) = *(int *)((char *)D_800B8074 + 0x8) + 0xC30;
}

/* Initialises the packets of D_800B8074: 200 sprites, 120 semi-transparent
   POLY_GT4s alternating two texture pages and CLUTs, the two draw-mode
   entries and two tile/sprite pairs; then calls seven set-up functions. */
void func_80035D00(void)
{
    int i;
    u8 *p;

    for (i = 0, p = (u8 *)D_800B8074->rec[0]; i < 200; i++, p += 0x14) {
        SetSprt((SPRT *)p);
        p[4] = 0x80;
        p[5] = 0x80;
        p[6] = 0x80;
        *(u32 *)(p + 0x10) = 0x60004;
        *(u16 *)(p + 0xE) = 0x7903;
    }

    for (i = 0, p = *(u8 **)((u8 *)D_800B8074 + 8); i < 0x78; i++, p += 0x34) {
        SetPolyGT4((POLY_GT4 *)p);
        SetSemiTrans((void *)p, 1);
        if (i & 1) {
            *(u16 *)(p + 0x1A) = 0x458;
            *(u16 *)(p + 0xE) = 0x790C;
        } else {
            *(u16 *)(p + 0x1A) = 0x438;
            *(u16 *)(p + 0xE) = 0x7905;
        }
    }

    ((u8 *)&D_800B8074->ent[0].tag)[3] = 1;
    D_800B8074->ent[0].w = 0xE1000439;
    ((u8 *)&D_800B8074->ent[1].tag)[3] = 1;
    D_800B8074->ent[1].w = 0xE1000439;

    for (i = 0; i < 2; i++) {
        TILE *tile;
        u8 *ent;
        SPRT *spr;

        tile = (TILE *)((u8 *)D_800B8074 + 0xC0 + i * 0x10);
        ent = (u8 *)D_800B8074 + 0x108 + i * 0x10;
        spr = (SPRT *)((u8 *)D_800B8074 + 0xE0 + i * 0x14);

        SetTile(tile);
        SetSemiTrans((void *)tile, 1);
        *(u32 *)((u8 *)tile + 8) = 0x00DB004F;
        *(u32 *)((u8 *)tile + 0xC) = 0x000C00A1;
        ent[3] = 1;
        *(u32 *)(ent + 4) = 0xE1000439;
        ent += 8;
        ent[3] = 1;
        *(u32 *)(ent + 4) = 0xE1000459;
        SetSprt(spr);
        ((u8 *)spr)[4] = 0x80;
        ((u8 *)spr)[5] = 0x80;
        ((u8 *)spr)[6] = 0x80;
        *(u32 *)((u8 *)spr + 8) = 0x00DD0050;
        *(u32 *)((u8 *)spr + 0xC) = 0x780700F0;
        *(u32 *)((u8 *)spr + 0x10) = 0x00D00010;
    }

    func_8003A8B0();
    func_8003F50C();
    func_8003E928();
    func_800403B8();
    func_80042064();
    func_80044F84();
    func_80035F40();
}
