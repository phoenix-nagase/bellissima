#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Commons of this file: func_8006B6B0 reaches them through $gp, while
   51B54.c, which only declares them extern (dat00/variables.h), reaches them
   with lui (docs/toolchain.md). */
int D_800B8104;
int D_800B8580;

/* Builds the text items for the 21 missions ("1ST MISSION" .. "FINAL
   MISSION") and three further entries, then copies fields of the header at
   D_800BC124[0] into globals and sets up the display. */
#define H ((u8 *)D_800BC124[0])
void func_8006B6B0(void)
{
    int depth[8];
    int i, n;

    func_800276C4();
    func_8006C8C8();
    {
        int m = ((u8 *)D_800BC110[0])[3];
        D_800B8690 = m;
        D_800B83B4 = D_800AA9B4[m];
    }
    func_8006BF70();
    func_800637BC();
    func_80027AFC();
    func_8006C2D8();
    for (i = 7; i >= 0; i--)
        depth[i] = 3;
    depth[3] = 0x880;
    func_80065034(D_800B80D4, D_800B8058, 8, (int)depth);
    func_80027BC4();
    func_80065834();
    func_80027C68();
    func_800288BC();
    func_8006C378();
    func_80024880();
    func_80028824();
    func_8006C4E0();
    D_800B7F00 = (Item38 *)func_8006452C(0x498);
    D_800B8358 = (Item38 *)func_8006452C(0x498);
    D_800B83A0 = (Item38 *)func_8006452C(0x498);
    D_800B8344 = 0;
    for (i = 0; i < 21; i++) {
        Item38 *it;
        MisRow *r;
        char *s;
        int k;

        it = &D_800B7F00[i];
        it->kind = 0x104;
        r = &D_800ACF60[i];
        it->x = r->x << 8;
        it->y = r->y << 8;
        it->f10 = 0;
        it->fC = 0;
        it->f14 = r->f8;
        it->f18 = r->fC;
        {
            int t = r->f10;
            it->f1C = t;
            it->f1E = t + r->f14;
        }
        n = i + 1;
        if (n < 10) {
            it->str[0] = i + '1';
            k = 3;
            if (i < 3) {
                it->str[1] = D_800AD524[i][0];
                it->str[2] = D_800AD524[i][1];
            } else {
                it->str[1] = 'T';
                it->str[2] = 'H';
            }
        } else if (n == 21) {
            k = 5;
            it->str[0] = 'F';
            it->str[3] = 'A';
            it->str[1] = 'I';
            it->str[2] = 'N';
            it->str[4] = 'L';
        } else {
            k = 4;
            it->str[2] = 'T';
            it->str[3] = 'H';
            it->str[0] = n / 10 + '0';
            it->str[1] = n % 10 + '0';
        }
        it->str[k++] = ' ';
        it->str[k++] = 'M';
        it->str[k++] = 'I';
        it->str[k++] = 'S';
        it->str[k++] = 'S';
        it->str[k++] = 'I';
        it->str[k++] = 'O';
        it->str[k++] = 'N';
        it->str[k] = 0;
        D_801F7EA0[D_800B8344++] = (Ent8006B3CC *)it;
    }
    for (i = 0; i < 21; i++) {
        Item38 *it, *f;
        MisRow *r;
        char *s;
        int k;

        it = &D_800B8358[i];
        it->kind = 0x104;
        r = &D_800ACF60[i];
        f = &D_800B7F00[i];
        it->x = f->x + (r->x2 << 8);
        it->y = f->y + (r->y2 << 8);
        it->f10 = 0;
        it->fC = 0;
        it->f14 = r->f20;
        it->f18 = r->f24;
        {
            int t = f->f1C;
            it->f1C = t;
            it->f1E = t + r->f28;
        }
        k = (D_800B71A8 + i)[0xC70];
        if ((unsigned)k > 0x20)
            k = 0;
        s = D_800AD4A0[k];
        for (k = 0; s[k] != 0; k++)
            it->str[k] = s[k];
        it->str[k] = 0;
        D_801F7EA0[D_800B8344++] = (Ent8006B3CC *)it;
    }
    for (i = 0; i < 21; i++) {
        Item38 *it, *f;
        MisRow *r;
        char *s;
        int k;

        it = &D_800B83A0[i];
        it->kind = 0x104;
        r = &D_800ACF60[i];
        f = &D_800B7F00[i];
        it->x = f->x + (r->x3 << 8);
        it->y = f->y + (r->y3 << 8);
        it->f10 = 0;
        it->fC = 0;
        it->f14 = r->f34;
        it->f18 = r->f38;
        {
            int t = f->f1C;
            it->f1C = t;
            it->f1E = t + r->f3C;
        }
        func_80082E0C(((int *)D_800B71A8)[0xDD4 / 4 + i], (u8 *)it->str);
        if (it->str[0] == ' ')
            it->x -= 0x800;
        D_801F7EA0[D_800B8344++] = (Ent8006B3CC *)it;
    }
    {
    Item38 *it;
    char *s;
    int k;

    it = (Item38 *)func_8006452C(0xA8);
    it->kind = 0x107;
    it->x = 0x6000;
    it->y = 0x6400;
    it->f14 = -0x80;
    it->f1C = 0x852;
    it->f10 = 0;
    it->fC = 0;
    it->f18 = 0;
    it->f1E = 0x960;
    D_800B8714 = it;
    s = D_800AD530[0];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    D_801F7EA0[D_800B8344] = (Ent8006B3CC *)it;
    D_800B8714[1].kind = 0x107;
    D_800B8714[1].x = 0x4C00;
    D_800B8714[1].y = 0x6E00;
    D_800B8714[1].f14 = 0x80;
    D_800B8714[1].f1C = 0x852;
    D_800B8714[1].f10 = 0;
    D_800B8714[1].fC = 0;
    D_800B8714[1].f18 = 0;
    D_800B8714[1].f1E = 0x960;
    D_800B8344++;
    it = &D_800B8714[1];
    s = D_800AD530[1];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    D_801F7EA0[D_800B8344] = (Ent8006B3CC *)it;
    D_800B8714[2].kind = 0x187;
    D_800B8714[2].x = 0x4800;
    D_800B8714[2].y = 0x8200;
    D_800B8714[2].f18 = 0x80;
    D_800B8714[2].f1C = 0x852;
    D_800B8714[2].f10 = 0;
    D_800B8714[2].fC = 0;
    D_800B8714[2].f14 = 0;
    D_800B8714[2].f1E = 0x960;
    D_800B8344++;
    it = &D_800B8714[2];
    s = D_800AD530[2];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    D_801F7EA0[D_800B8344] = (Ent8006B3CC *)it;
    }
    {
    int f = *(int *)(D_800B71A8 + 0x4C);
    D_800B8344++;
    if (!(f & 0x2000)) {
        D_800B8714->kind = 0x187;
        D_800B8714->y = 0x6E00;
        D_800B8714->f14 = 0;
        D_800B8714->f18 = -0x80;
        D_800B8714[1].kind = 0;
    }
    }
    D_800B820C = 2;
    D_800B7DE4 = 0;
    D_800B7DB0 = 0;
    D_800B8230 = 0;
    D_800B7D98 = H[2] * 2;
    {
        int t = *(short *)(H + 6);
        D_800B80F4 = (t & 0x3F) % 49;
    }
    D_800B8580 = H[7];
    D_800B7E6C = *(unsigned short *)H;
    D_800B7F60 = (Rec24 *)(H + 8);
    D_800B8540 = (char *)(H + 8);
    D_800B835C = *(unsigned short *)H;
    if (D_800B7E6C < D_800B835C) {
        D_800B835C = D_800B7E6C;
        D_800B81C0 = 0x50;
    }
    D_800B839C = 0;
    D_800B8104 = 0;
    D_800B7C64 = 0;
    D_800B85AC = 0;
    D_800B7EA0 = 0;
    D_800B7E58 = 0;
    D_800B7F70 = D_800B7FC4 = ((Hdr *)H)->f4;
    VSyncCallback((int)func_800644A4);
    {
        int off = D_800B7E14 * 0x5C + 0x40;
        PutDrawEnv(D_800B8008 + off);
    }
    PutDispEnv((DISPENV *)D_800B7FF8);
    D_800B868C = 0;
    D_800B80C0 = 0;
    SetDispMask(1);
}
#undef H

/* Display setup: both display environments, geometry offset, and the
   primitive pools of both frame buffers with their fixed tag bytes. */
void func_8006BF70(void)
{
    char **p0;
    char **p1;
    char **p2;
    char **p3;
    char **p4;
    char **p5;
    char *p;
    int i;
    int j;
    char **q;
    char *t0, *t1, *t2, *t3, *t4, *t5;
    int n;

    SetDefDispEnv((DISPENV *)(D_800BC250 + 0x18), 0, 0, D_800B80D4, D_800B8058);
    SetDefDispEnv((DISPENV *)D_800BC250, 0, D_800B8058, D_800B80D4, D_800B8058);
    func_8007A2DC();
    SetGeomOffset(D_800B80D4 / 2, D_800B8058 / 2);
    func_800A3DD4(0x180);
    D_800B85A8 = 0;
    for (i = 0, p = D_800BC250; i < 2; i++) {
        *(void **)(p + 0x14) = func_8006452C(0x4000);
        p += 0x18;
    }

    p5 = D_800B7CD0;
    n = 0;
    p4 = D_800B7CB8;
    p3 = D_800B7CC0;
    p2 = D_800B7CB0;
    p1 = D_800B8588;
    p0 = D_800B8578;

top:
    {
        p0[0] = func_8006452C(0x140);
        p1[0] = func_8006452C(0x180);
        p2[0] = func_8006452C(0xA000);
        p3[0] = func_8006452C(0xA000);
        p4[0] = func_8006452C(0x4600);
        p5[0] = func_8006452C(0x5B00);

        for (j = 0; j < 16; j++) {
            p0[0][j * 0x14 + 3] = 4;
            p0[0][j * 0x14 + 7] = 0x20;
        }
        j = 0;
        q = p1;
        for (; j < 16; j++) {
            q[0][j * 0x18 + 3] = 5;
            q[0][j * 0x18 + 7] = 0x28;
        }
        j = 0;
        q = p2;
        for (; j < 0x500; j++) {
            q[0][j * 0x20 + 3] = 7;
            q[0][j * 0x20 + 7] = 0x24;
        }
        j = 0;
        q = p3;
        for (; j < 0x400; j++) {
            q[0][j * 0x28 + 3] = 9;
            q[0][j * 0x28 + 7] = 0x2C;
        }
        j = 0;
        q = p4;
        for (; j < 0x1C0; j++) {
            q[0][j * 0x28 + 3] = 9;
            q[0][j * 0x28 + 7] = 0x34;
        }
        j = 0;
        q = p5;
        for (; j < 0x1C0; j++) {
            q[0][j * 0x34 + 3] = 0xC;
            q[0][j * 0x34 + 7] = 0x3C;
        }

        p5++;
        n += 4;
        p4++;
        p3++;
        p2++;
        p1++;
        p0++;
    }
    if (n < 8) goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    t0 = D_800B8578[D_800B7E14];
    t1 = D_800B8588[D_800B7E14];
    t2 = D_800B7CB0[D_800B7E14];
    t3 = D_800B7CC0[D_800B7E14];
    t4 = D_800B7CB8[D_800B7E14];
    t5 = D_800B7CD0[D_800B7E14];
    D_800B843C = t0;
    D_800B8444 = t1;
    D_800B869C[0] = (POLY_FT3 *)t2;
    D_800B86B0 = t3;
    D_800B86AC = t4;
    D_800B86B8 = t5;
}

void func_8006C2D8(void) { D_800B8258 = 0; D_800B7DD0 = 0; D_800B7D8C = 0; D_800B82E8 = 0; D_800B8688 = 0; D_800B7E18 = 0; }

/* Sets the three halfwords at D_800BCE68 and the first of each triple at
   D_800BCEA8, by bit 11 of D_800B83B4, and passes each on. */
void func_8006C2F8(void) {
    D_800BCE68[1] = -0x1000;
    D_800BCE68[2] = 0x1000;
    D_800BCE68[0] = 0x1000;
    SetLightMatrix(D_800BCE68);
    if (D_800B83B4 & 0x800) {
        D_800BCEA8[6] = 0xC8;
        D_800BCEA8[3] = 0xC8;
        D_800BCEA8[0] = 0xC8;
    } else {
        D_800BCEA8[6] = 0x44C;
        D_800BCEA8[3] = 0x44C;
        D_800BCEA8[0] = 0x44C;
    }
    SetColorMatrix(D_800BCEA8);
}

/* Allocates the offset tables at D_800B873C and D_800B828C and fills them
   with the entries of the data blocks at D_800BC10C and D_800BC0F8 made
   absolute, then allocates D_800B7DF4 and clears 24 of its 0x48-byte
   records. Shorter form of func_800289A0. */
void func_8006C378(void)
{
    char *s;
    u32 **pp;
    u32 *q;
    u32 *t;
    u32 *r;
    u32 *w;
    int i;
    int n;

    q = (u32 *)func_8006452C(0x40);
    D_800B873C = (unsigned char **)q;
    for (i = 0, s = (char *)D_800BC10C[0] + 4, pp = D_800BC10C; i < 16; i++, s += 4)
        q[i] = *(u32 *)s + (u32)pp[0];

    D_800B86A8 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);
    s += 4;
    D_800B86B4 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);

    r = (u32 *)func_8006452C(0x460);
    D_800B828C = (short **)r;
    t = D_800BC0F8[0];
    s = (char *)t + 4;
    n = (int)t[0] - 1;
    for (i = 0; i < 0x100; i++, s += 4)
        r[i] = *(u32 *)s + (u32)D_800BC10C[-5];
    D_800B84D8 = (unsigned char *)(*(u32 *)s + (u32)D_800BC0F8[0]);
    s += 4;
    for (; i < n; i++, s += 4)
        ((u32 *)D_800B828C)[i] = *(u32 *)s + (u32)D_800BC0F8[0];

    D_800B7DF4 = func_8006452C(0x6C0);
    for (i = 0x17, w = (u32 *)(D_800B7DF4 + 0x678); i >= 0; i--) {
        *w = 0;
        w -= 0x12;
    }
}

/* Allocates and initialises the object pools: the 64 records at D_800B8564,
 * the D_800B808C table built from the D_800BC0FC data, the D_800B803C and
 * D_800B82D8 slots indexed by D_800BC790, and the prim pools at D_800B85D0,
 * D_800B8494 and D_800B8760. */
void func_8006C4E0(void)
{
    char *p;
    Rec808C *r;
    int *s1;
    int i;
    int j;
    int m;
    int n;
    int o;
    int *q;

    D_800B8270 = func_8006452C(0x40);
    D_800B803C = (int *)func_8006452C(0x3F8);
    D_800B82D8 = func_8006452C(0x5B8C);
    D_800B8564 = (u32)func_8006452C(0x2A00);
    D_800B8124 = 0x40;
    for (i = 0; i < D_800B8124; i++) {
        ((Rec8564 *)D_800B8564)[i].w[0] = 0;
        ((Rec8564 *)D_800B8564)[i].w[0x7C / 4] = 0x04000000;
        ((Rec8564 *)D_800B8564)[i].w[0x68 / 4] = 0x04000000;
        ((Rec8564 *)D_800B8564)[i].w[0x9C / 4] = 0x02000000;
        ((Rec8564 *)D_800B8564)[i].w[0x90 / 4] = 0x02000000;
    }
    D_800B86CC = 0;
    D_800B8730 = 0;

    n = *D_800BC0FC[0] / 3;
    s1 = D_800BC0FC[0] + 1;
    D_800B808C = func_8006452C((n + 2) * 0x1C);
    for (i = 0; i < n + 2; i++) {
        ((Rec808C *)D_800B808C)[i].w[0] = 7;
        ((Rec808C *)D_800B808C)[i].w[4] = 0x17D78400;
        ((Rec808C *)D_800B808C)[i].w[5] = 0x895440;
        ((Rec808C *)D_800B808C)[i].w[6] = 0xF4240;
    }
    for (i = 0; i < n; i++, s1 += 3) {
        ((Rec808C *)D_800B808C)[i].w[1] = s1[0] + (int)D_800BC0FC[0];
        ((Rec808C *)D_800B808C)[i].w[2] = s1[1] + (int)D_800BC0FC[0];
        ((Rec808C *)D_800B808C)[i].w[3] = s1[2] + (int)D_800BC0FC[0];
    }
    D_800B86F8 = i;
    D_800B8264 = i;
    r = (Rec808C *)D_800B808C + D_800B86F8;
    D_800B86F8++;
    s1 = (int *)D_800BC0F4[0];
    r->w[1] = (int)s1 + s1[2];
    r->w[2] = (int)D_800BC0F4[0] + s1[3];
    r->w[3] = (int)D_800BC0F4[0] + s1[4];

    ((Rec803C *)D_800B803C)->w[0] = 0;
    for (i = 0x3E; i >= 0; i--)
        ((Rec82D8 *)D_800B82D8)[i].w[0] = 0;

    i = 0;
    for (j = 0; j < 1; j++) {
        D_800BC790[i] = (int *)&((Rec803C *)D_800B803C)[j];
        ((Rec803C *)D_800B803C)[j].w[4] = i;
        i++;
    }
    for (j = 0; j < 0x3F; j++) {
        D_800BC790[i] = (int *)&((Rec82D8 *)D_800B82D8)[j];
        ((Rec82D8 *)D_800B82D8)[j].w[4] = i;
        i++;
    }
    /* PROTO: called with an argument it does not take */
    ((void (*)(int))func_800472CC)(0);

    p = D_800B7DF4;
    D_800B8470 = 0;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)p & 0x100)
            D_800B8470++;
        p += 0x48;
    }
    func_80029780(D_800B803C);

    D_800B85D0 = func_8006452C(0x1980);
    for (i = 0; i < 32; i++) {
        *(int *)(D_800B85D0 + i * 0xCC) = 0;
        for (m = 0; m < 2; m++) {
            o = m * 40 + 0x38;
            q = (int *)(D_800B85D0 + i * 0xCC + o);
            q[0] = 0x09000000;
            q[1] = 0x2C808080;
        }
    }
    D_800B8758 = (int *)func_80032608(D_800B803C + 9, 0x32, 0x80);

    D_800B8494 = func_8006452C(0x1800);
    for (i = 0; i < 64; i++) {
        *(int *)(D_800B8494 + i * 0x60) = 0;
        for (m = 0; m < 2; m++) {
            o = m * 16 + 0x40;
            q = (int *)(D_800B8494 + i * 0x60 + o);
            q[0] = 0x03000000;
            q[1] = 0x4060F0FF;
        }
    }

    D_800B8760 = func_8006452C(0x600);
    for (i = 0xF; i >= 0; i--)
        ((Rec8760 *)D_800B8760)[i].w[0x48 / 4] = 0;
}

void func_8006C8C8(void) {
    func_8006D50C();
    switch (D_800B7D14) {
    case 2:
        func_8006C9C4();
        break;
    case 3:
        func_8006CA08();
        break;
    case 4:
        func_8006CA78();
        break;
    case 5:
        func_8006CEAC();
        break;
    case 1:
    default:
        func_8006C968();
        break;
    }
    func_8006DB4C();
}

void func_8006C968(void) {
    int v[2];
    v[0] = 2;
    func_8006D130(v, 1, 3, 0);
    func_800625C4();
    func_8006D250(D_800BC0F4[0]);
    func_8006D250(D_800BC0F8[0]);
}

void func_8006C9C4(void) { int v[2]; v[0] = 3; func_8006D130(v, 1, 1, 0); func_8006D250(D_800BC0F4[0]); }

void func_8006CA08(void) {
    int a[2];
    int o1;
    int o2;
    func_8007EDAC(&o1, &o2, 0, 0);
    a[0] = o2;
    a[1] = o1;
    func_8006D130(a, 2, 2, 0);
    func_8006D250(D_800BC10C[0]);
    func_8006D250(D_800BC110[0]);
}

/* File set for D_800B7D14 == 4: one file picked by the work block's field 0x34, one by 0x3C and one by 0x30; D_800B7F28 is moved back by the part of each of the first two buffers left unused. */
void func_8006CA78(void) {
    int v[2];
    int *p;
    int x;

    v[0] = ((Work71A8 *)D_800B71A8)->w[13] + 0x1E;
    func_8006D130(v, 1, -1, 0);
    p = (int *)D_800BC0F0[0];
    func_80064F0C((int *)(p[0] + (int)p));
    func_8006452C(0x10000);
    {
        int t = p[0];
        p = (int *)0x10000;
        D_800B7F28 -= (int)p - t;
    }
    x = ((Work71A8 *)D_800B71A8)->w[15];
    if (x < 0)
        v[0] = 0x36;
    else
        v[0] = x + 0x36;
    func_8006D130(v, 1, -1, 1);
    p = (int *)D_800BC0F4[0];
    func_80064F0C((int *)(p[5] + (int)p));
    func_8006452C(0x8000);
    {
        int t = p[5];
        p = (int *)0x8000;
        D_800B7F28 -= (int)p - t;
    }
    switch (((Work71A8 *)D_800B71A8)->w[12]) {
    case 1:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x51;
        break;
    case 2:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x54;
        break;
    case 3:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x57;
        break;
    case 4:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x5A;
        break;
    case 5:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x5D;
        break;
    case 6:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x60;
        break;
    case 7:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x63;
        break;
    case 8:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x66;
        break;
    case 9:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x69;
        break;
    case 10:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x6C;
        break;
    case 11:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x6F;
        break;
    case 12:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x72;
        break;
    case 14:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x75;
        break;
    case 15:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x78;
        break;
    case 16:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x7B;
        break;
    case 18:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x7E;
        break;
    case 20:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x81;
        break;
    case 21:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x84;
        break;
    case 22:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x87;
        break;
    case 23:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x8A;
        break;
    case 24:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x8D;
        break;
    case 25:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x90;
        break;
    case 26:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x93;
        break;
    case 27:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x96;
        break;
    case 28:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x99;
        break;
    case 29:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x9C;
        break;
    case 30:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x9F;
        break;
    case 31:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0xA2;
        break;
    case 32:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0xA5;
        break;
    case 0:
    default:
        v[0] = ((Work71A8 *)D_800B71A8)->w[8] + 0x4E;
        break;
    }
    func_8006D130(v, 1, 3, 2);
    func_8006D250(D_800BC118[0]);
    func_8006D250(D_800BC11C[0]);
    func_80062770(D_800BC120[0], 0x128E0);
}

void func_8006CEAC(void)
{
    int code;
    int id;
    int flags;
    int size;
    int st;
    int off;
    char *p;
    char *ptr;

    p = D_800B71A8;
    flags = *(int *)(p + 0x4C);
    if (flags & 0x1000) {
        st = *(int *)(p + 0x20);
        if (st == 2) {
            if (flags & 0x2000)
                code = 0xB0;
            else
                code = 0xB2;
        } else if (st == 1) {
            code = 0xB1;
        }
    } else {
        switch (*(int *)(p + 0x8A8)) {
        case 3:
            code = 0xAF;
            break;
        case 5:
            code = 0xAA;
            break;
        case 7:
            code = 0xAE;
            break;
        case 9:
            code = 0xAC;
            break;
        case 11:
            code = 0xAB;
            break;
        case 13:
            code = 0xAD;
            break;
        case 15:
            code = 0xA8;
            break;
        default:
        case 1:
            code = 0xA9;
            break;
        }
    }
    id = code;
    func_8006D130(&code, 1, 2, 2);

    D_800BC124[0] = D_800BC114[0];
    func_8006D250(D_800BC118[0]);
    func_8006D250(D_800BC11C[0]);

    p = D_800B71A8;
    if (*(int *)(p + 0x4C) & 0x1000) {
        code = *(int *)(p + 0x34) + 0x1E;
    } else if (id == 0xA8) {
        code = 0x2B;
    } else {
        switch (rand() % 5) {
        case 1:
            code = 0x1F;
            break;
        case 2:
            code = 0x26;
            break;
        case 3:
            code = 0x22;
            break;
        case 4:
            code = 0x2B;
            break;
        default:
        case 0:
            code = 0x1E;
            break;
        }
    }
    func_8006D130(&code, 1, -1, 0);

    ptr = D_800BC0F0[0];
    size = 0x10000;
    func_80064F0C((int *)(*(int *)ptr + (int)ptr));
    func_8006452C(0x10000);
    off = *(int *)ptr;
    code = 0x43;
    D_800B7F28 = D_800B7F28 - (size - off);
    func_8006D130(&code, 1, -1, 1);

    ptr = (char *)D_800BC0F4[0];
    size = 0x8000;
    func_80064F0C((int *)(*(int *)(ptr + 0x14) + (int)ptr));
    func_8006452C(0x8000);
    D_800B7F28 = D_800B7F28 - (size - *(int *)(ptr + 0x14));
}

/* Loads a pack with func_8006452C and func_8006D664, then records in
   D_800BC0F0 from slot d either the pack itself (c < 0) or every entry of
   each of the b sections it lists; with c > 0 the size up to the entry c
   from the end is taken from D_800B7F28. Declared int, but returns no
   value. */
/* PROTO: declared int although it returns no value */
int func_8006D130(void *a, int b, int c, int d)
{
    int i, j;
    char *s1;
    char *elem;
    int *offsets;
    int count;

    s1 = func_8006452C(0);
    func_8006D664(a, b, s1);

    if (c < 0) {
        D_800BC0F0[d] = s1;
        return;
    }

    for (i = 0; i < b; i++) {
        elem = ((char **)a)[i];
        count = *(int *)(elem + 4);
        offsets = (int *)(elem + 8);
        for (j = 0; j < count; j++)
            D_800BC0F0[d++] = (char *)(*offsets++ + (int)elem);
    }

    if (c != 0) {
        D_800B7F28 = D_800B7F28 + ((int)D_800BC0F0[d - c] - (int)((char **)a)[0]);
    }
}

/* Load every TIM in a pack: a count, then that many offsets from the start of
   the pack. */
void func_8006D250(u32 *pack) {
    int count;
    int i;
    u32 *offset;

    offset = pack + 1;
    count = *pack;
    for (i = 0; i < count; i++, offset++) {
        func_80064F0C((int *)(*offset + (u32)pack));
    }
}

void func_8006D2C0(void) { D_800B82B0 = 1; }

void func_8006D2D0(void *a)
{
    u8 *arg0 = a;
    int clut;
    SPRT *sp;
    int i;
    int c0;
    int c1;
    int c2;
    int c3;
    volatile u8 *q;
    TILE *tp;
    int j;
    int d1;
    int d2;
    int d3;
    volatile u8 *p;

    clut = 0x780C;
    sp = (SPRT *)(arg0 + 0x70);
    i = 0;
    c0 = 0xD8;
    c1 = 0x6F;
    c2 = 4;
    c3 = 0x80;
    q = (volatile u8 *)(arg0 + 0x76); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */

    arg0[0x18] = 1;
    arg0[0x1A] = 0x10;
    arg0[0x19] = 0;
    arg0[0x1B] = 0;
    *(s16 *)(arg0 + 0xC) = 0;
    *(s16 *)(arg0 + 0x10) = 0;
    *(s16 *)(arg0 + 0xE) = 0;
    *(s16 *)(arg0 + 0x12) = 0;
    *(s16 *)(arg0 + 0x14) = 0x15;

    do {
        SetSprt(sp);
        SetSemiTrans(sp, 0);
        i++;
        q[6] = c0;
        q[7] = c1;
        *(volatile s16 *)(q + 0xA) = c2; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        *(volatile s16 *)(q + 0xC) = c2;
        *(volatile s16 *)(q + 0x8) = clut;
        q[-2] = c3;
        q[-1] = c3;
        q[0] = c3;
        q += 0x14;
        sp++;
    } while (i < 16);

    tp = (TILE *)(arg0 + 0x208);
    j = 0;
    d1 = 0x140;
    d2 = 0xF0;
    d3 = 8;
    p = (volatile u8 *)(arg0 + 0x20E); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */

    do {
        SetTile(tp);
        *(volatile s16 *)(p + 2) = 0; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        *(volatile s16 *)(p + 4) = 0;
        *(volatile s16 *)(p + 6) = d1;
        *(volatile s16 *)(p + 8) = d2;
        p[-2] = d3;
        p[-1] = d3;
        *(u8 *)p = d3;
        SetSemiTrans(tp, 1);
        j++;
        p += 0x10;
        tp++;
    } while (j < 2);

    SetDrawMode((DR_MODE *)(arg0 + 0x1B0), 0, 0, 0x55, 0);
    SetDrawMode((DR_MODE *)(arg0 + 0x1BC), 0, 0, 0x15, 0);
}

void func_8006D458(short *p) {
    int i;
    for (i = 0; i < 16; i++, p += 4) {
        p[0] = (rand() % 80) * 4;
        p[1] = (rand() % 60) * 4;
    }
}

void func_8006D50C(void)
{
    int h = 0xF0;
    unsigned char *p = D_800BC900;

    func_8006DB4C();
    SetDispMask(0);
    ResetGraph(1);

    SetDefDrawEnv((DRAWENV *)p, 0, 0, 0x140, h);
    SetDefDrawEnv((DRAWENV *)(p + 0x228), 0, 0xF0, 0x140, h);
    SetDefDispEnv((DISPENV *)(p + 0x5C), 0, 0xF0, 0x140, h);
    SetDefDispEnv((DISPENV *)(p + 0x284), 0, 0, 0x140, h);

    if (D_800B7D14 != 1) {
        char *q = D_800B71A8;
        unsigned int t;

        t = *(unsigned short *)(q + 0xAB8);
        if (((t + 0xC) & 0xFFFF) < 0x2D) {
            D_800BC964[0] = t;
            D_800BCB8C[0] = *(unsigned short *)(q + 0xAB8);
        }
        t = *(unsigned short *)(q + 0xABA);
        if (t < 0x21) {
            D_800BC966[0] = t;
            D_800BCB8E[0] = *(unsigned short *)(q + 0xABA);
        }
    }

    func_8006D2D0(D_800BC900);
    func_8006D2D0(D_800BC900 + 0x228);
    func_8006D458((short *)D_800BD158);
    func_80080000();
    SetDispMask(1);
    D_800B85A4 = 0;
}

/* Loading screen: starts the load of a2 with func_8006D2C0 as its completion
   callback, then until D_800B82B0 is set draws the 16 sprites at the
   positions of D_800BD158 and a caption chosen by D_800B7D14 (modes 4 and 5
   draw it a character at a time, each sliding in from alternate sides). */
void func_8006D664(void *a0, int a1, char *a2)
{
    char name[64];
    char text[8];
    int count;
    int mode;
    int n;
    unsigned char *q;
    unsigned short u0, u1;
    char *str;
    int px;
    int py;
    unsigned char *bf;
    unsigned char *sp;
    unsigned char *ot;
    short *pos;
    int i;

    int cx;
    int cy;
    unsigned char *p;

    count = 0;
    n = 16;
    D_800B82B0 = 0;
    if (D_800B7D14 == 5)
        func_80069068((int)a2, 0, 0x120000, 0);
    else
        func_80069068((int)a2, 0, 0x100000, 0);
    func_80069228((int *)a0, a1, (int)func_8006D2C0);

    while (D_800B82B0 == 0) {
        mode = D_800B7D14;
        if (mode == 3) {
            if (*(int *)(D_800B71A8 + 0x5C) == 0)
                str = D_800AD5A8;
            else
                str = D_800AD578;
            px = 0x20;
            py = 0x20;
        } else if (mode == 4) {
            __builtin_memcpy(name, D_800190C0, 13);
            px = 0x30;
            strcat(name, ((char **)D_800B8288)[*(int *)(D_800B71A8 + 0x30)]);
            str = name;
            py = 0x70;
        } else if (mode == 2) {
            if (*(int *)(D_800B71A8 + 0x8A4) == 1) {
                str = D_800B7200;
            } else {
                str = D_800AD53C;
                px = 0x64;
                py = 0x60;
            }
        } else if (mode == 5) {
            if (*(int *)(D_800B71A8 + 0x4C) & 0x1000)
                str = D_800AD568;
            else
                str = D_800AD558;
            px = 0x6C;
            py = 0x60;
        } else {
            str = D_800B7200;
        }

        q = D_800BC900;
        if (D_800B8334 == q)
            q += 0x228;
        D_800B8334 = q;
        ClearOTag((u32 *)(q + 0x1C8), 0x10);

        pos = (short *)D_800BD158;
        i = 0;
        bf = D_800B8334;
        sp = bf + 0x70;
        addPrim(bf + 0x1C8, bf + 0x208);
        addPrim(bf + 0x1C8, bf + 0x1B0);
        func_8006D458(pos);
        ot = bf + 0x1C8;
        for (; i < n; i++, pos += 4) {
            u0 = pos[0];
            u1 = pos[1];
            ((SPRT *)sp)->x0 = u0;
            ((SPRT *)sp)->y0 = u1;
            addPrim(ot, sp);
            sp += 0x14;
        }
        addPrim(ot, D_800B8334 + 0x1BC);
        func_80080258();

        mode = D_800B7D14;
        D_800B83A8 = 6;
        if (mode == 2 || mode == 3) {
            D_800B80CC = 0;
            if (D_800B85A4 == 2) {
                func_80080428((int)str, px, py);
                D_800B85A4 = 1;
            } else {
                D_800B85A4 = func_8008085C((int)str, px, py, count / 2);
            }
        } else if (mode == 4 || mode == 5) {
            for (i = 0, p = (unsigned char *)str; i < 0x40; i++, p++) {
                D_800B80CC = 0;
                text[1] = 0;
                if (*p == 0)
                    break;
                if (*p == '\n')
                    *p = ' ';
                text[0] = *p;
                if (*p >= D_800B85A4) {
                    if (i & 1)
                        cx = px - (*p - D_800B85A4);
                    else
                        cx = px + (*p - D_800B85A4);
                    if ((unsigned)cx > 0x140)
                        continue;
                    cy = py;
                } else {
                    cx = px;
                    cy = py;
                }
                if (text[0] == '-') {
                    text[0] = 0;
                    px -= 8;
                }
                px += func_80080428((int)text, cx, cy);
            }
        }
        func_8008039C((int)ot);
        if (D_800B85A4 < 0xBA)
            D_800B85A4++;
        DrawSync(0);
        VSync(0);
        PutDispEnv((DISPENV *)(D_800B8334 + 0x5C));
        PutDrawEnv((int)D_800B8334);
        DrawOTag((u32 *)(D_800B8334 + 0x1C8));
        D_800B8334[0x18] = 0;
        count++;
    }
    DrawSync(0);
    VSync(0);
}

