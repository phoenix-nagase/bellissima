#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: this unit reaches D_800BD1FC and D_800BD200 as scalars,
   with lui at each access (plain_externs.txt); the other units index them. */
extern int D_800BD1FC;
extern int D_800BD200;

void func_80073D60(void)
{
    if (D_800B8280 == 1) {
        D_800B8280 = 0;
        func_80073D20();
    }

    switch (D_800B7C6C) {
    case 0:
        D_800B8084 = 0x17;
        break;
    case 1:
        func_80074650();
        return;
    case 2:
        func_80078EF4();
        return;
    case 3:
        func_80079C88();
        return;
    case 4:
        func_8007BB48();
        return;
    case 5:
        func_8007C48C();
        return;
    }

    func_80073E24();
}

int func_80073E24(void)
{
    D_800B8178 = 0x10;
    D_800B83A8 = 1;
    D_800B80CC = 1;

    if (D_800B85F4 == 0)
        D_800B83AC = 0;
    else
        D_800B83AC = 7;
    func_80080428((int)D_800B73E0, 0x20, 0x20);

    if (D_800B85F4 == 1)
        D_800B83AC = 0;
    else
        D_800B83AC = 7;
    func_80080428((int)D_80019BC8, 0x20, 0x40);

    if (D_800B85F4 == 2)
        D_800B83AC = 0;
    else
        D_800B83AC = 7;
    func_80080428((int)D_80019BD4, 0x20, 0x60);

    if (D_800B85F4 == 3)
        D_800B83AC = 0;
    else
        D_800B83AC = 7;
    func_80080428((int)D_80019BE0, 0x20, 0x80);

    if (((unsigned char *)D_800B8670)[0x201] & 8) {
        if (D_800B85F4 == 4)
            D_800B83AC = 0;
        else
            D_800B83AC = 7;
        func_80080428((int)D_80019BF0, 0x20, 0xA0);
    }
    if (((unsigned char *)D_800B8670)[0x201] & 4) {
        if (D_800B85F4 == 5)
            D_800B83AC = 0;
        else
            D_800B83AC = 7;
        func_80080428((int)D_80019C00, 0x20, 0xC0);
    }

    if (D_800B8304 == 0) {
        int keys = D_800B7D78;
        if (keys & 0x400000) {
            int st;
            int ns;
            func_80062984(0, 0x54, 0x54);
            st = D_800B85F4;
            ns = st + 1;
            D_800B85F4 = ns;
            if (!(((unsigned char *)D_800B8670)[0x201] & 8) && ns == 4)
                D_800B85F4 = st + 2;
            if (!(((unsigned char *)D_800B8670)[0x201] & 4) && D_800B85F4 == 5)
                D_800B85F4 = 6;
            if (D_800B85F4 >= 6)
                D_800B85F4 = 0;
        } else if (keys & 0x200000) {
            int ns;
            func_80062984(0, 0x54, 0x54);
            ns = D_800B85F4 - 1;
            D_800B85F4 = ns;
            if (ns < 0)
                D_800B85F4 = 5;
            if (!(((unsigned char *)D_800B8670)[0x201] & 4) && D_800B85F4 == 5)
                D_800B85F4 = 4;
            if (!(((unsigned char *)D_800B8670)[0x201] & 8) && D_800B85F4 == 4)
                D_800B85F4 = 3;
        }
    }

    {
        int k2 = D_800B7D78;
        if (k2 & 0x6000000) {
            int st;
            int a;
            st = D_800B85F4;
            D_800B8304 = 2;
            a = 1;
            if (st == 0) {
                D_800B85F4 = 0xF;
                a = 2;
            }
            func_80062984(a, 0x54, 0x54);
        } else if (k2 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            D_800B8304 = 2;
            D_800B85F4 = 0xF;
        }
    }

    if (D_800B8304 == 3) {
        int st = D_800B85F4;
        D_800B854C = 1;
        D_800B7C6C = st;
        if (st == 0xF) {
            D_800B8518 = 0;
            D_800B8280 = 1;
        }
    }
}

void func_800741A4(void)
{
    D_800B7B34 = 0;
    D_800B7B38 = 0;
    D_800B7B3C = 0;
    D_800B7B40 = 0;
    D_800B7AF8 = 0;
    D_800B7B1C = 0;
    D_800B7AE4 = 0;
    D_800B7AE0 = 0;
    D_800B7AEC = 0;
    D_800B7AF0 = 0;
    D_800B7B18 = 0;
    if (D_800B7D74 & 1)
    {
        D_800B7B0C = 0;
    }
    else
    {
        D_800B7B0C = 1;
    }
    func_800743CC();
    D_800B7B04 = 0;
    if (D_800B83D8 == 3 || D_800B83D8 == 4 || D_800B83D8 == 5)
    {
        if (D_800B7D74 & 4)
        {
            D_800B7B04 = 1;
        }
    }
    else
    {
        if (*D_800B7B4C & 0x10)
        {
            D_800B7B04 = 1;
        }
    }
    if (D_800B83D8 == 2)
    {
        if (*(D_800B7B4C + 2) & 0x80)
        {
            D_800B7B04 += 2;
        }
    }
    if (D_800B83D8 == 3 || D_800B83D8 == 5)
    {
        if (D_800B7B50[2] == 1)
        {
            D_800B7B04 += 2;
        }
        if (D_800B7D74 & 8)
        {
            D_800B7B04 = 4;
            D_800B7B68 = &D_800AE80C;
            D_800B7AE8 = 4;
        }
        if (D_800B8600 & 1)
        {
            D_800B7B18 = 1;
        }
    }
    if (D_800B83D8 != 0)
    {
        if (D_800B83D8 == 5)
        {
            D_800B7AFC = 3;
        }
        else
        {
            D_800B7AFC = D_800B83D8;
        }
    }
    D_800B7B10 = 1;
    if (D_800B8600 & 2)
    {
        D_800B7B10 = 0;
    }
    else if (D_800B8600 & 4)
    {
        D_800B7B10 = 2;
    }
    if (D_800B8600 & 8)
    {
        char *p = D_800B71A8;
        D_800B7B14 = 1;
        *(int *)(p + 0x4C) &= ~8;
    }
    else
    {
        char *p = D_800B71A8;
        int v = *(int *)(p + 0x4C);
        D_800B7B14 = 0;
        *(int *)(p + 0x4C) = v | 8;
    }
    func_80075F40();
}

/* Points D_800B7B4C to D_800B7B68 at the tables for mode D_800B83D8 (1 to
   5) after setting D_800BD1F8 to D_800BD210 to zero and D_800BD200 to
   -0xAF0. */
void func_800743CC(void)
{
    int state;
    char *base;
    unsigned char *b40;

    state = D_800B83D8;
    D_800BD200 = -0xAF0;
    D_800BD1F8[0] = 0;
    D_800BD1FC = 0;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;

    if (state == 1) {
        D_800B7B4C = (unsigned short *)D_800BD2D0;
        D_800B7B58 = (unsigned char *)D_800ADF14;
        D_800B7B5C = 0xE;
        D_800B7B08 = 2;
        D_800B7B28 = D_800ADF24;
        D_800B7B2C = D_800ADF24;
        D_800B7B30 = D_800ADF5C;
        D_800B7AE8 = 4;
        {
            void *ptr = D_800AE7F0;
            D_800B7B00 = 0;
            D_800B7B68 = ptr;
        }
    } else if (state == 2) {
        unsigned char t;

        base = (char *)D_800BD238;
        b40 = (unsigned char *)(base + 0x40);
        D_800B7B50 = b40;
        t = D_800B7B0C;
        D_800B7B4C = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        D_800B7B58 = (unsigned char *)D_800AE0E4;
        D_800B7B5C = 0xC;
        D_800B7B00 = 1;
        if (!t) {
            D_800B7B08 = 2;
        } else {
            D_800B7B08 = 4;
        }
        D_800B7B28 = D_800AE0F0;
        D_800B7B2C = D_800AE0F0;
        D_800B7B30 = D_800AE120;
        D_800B7AE8 = 5;
        D_800B7B68 = D_800AE7F4;
    } else if (state == 3 || state == 5) {
        int t;

        base = (char *)D_800BC708;
        b40 = (unsigned char *)(base + 0x40);
        D_800B7B4C = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        D_800B7B58 = (unsigned char *)D_800AE240;
        D_800B7B5C = 0x16;
        D_800B7B00 = 1;
        D_800B7B08 = 5;
        D_800B7B28 = D_800AE258;
        D_800B7B2C = D_800AE2B0;
        t = D_800B7D74;
        D_800B7B50 = b40;
        D_800B7B30 = D_800AE308;
        if (t & 8) {
            D_800B7AE8 = 4;
            D_800B7B68 = (void *)D_800AE80C;
        } else {
            if (!D_800B7B0C) {
                D_800B7AE8 = 5;
                D_800B7B68 = (void *)D_800AE7FC;
            } else {
                D_800B7AE8 = 6;
                D_800B7B68 = (void *)D_800AE804;
            }

        }
    } else if (state == 4) {
        base = (char *)D_800BC520;
        b40 = (unsigned char *)(base + 0x40);
        D_800B7B4C = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        D_800B7B58 = (unsigned char *)D_800AE570;
        D_800B7B5C = 0x16;
        D_800B7B00 = 1;
        D_800B7B28 = D_800AE588;
        D_800B7B2C = D_800AE588;
        D_800B7B30 = D_800AE5E0;
        D_800B7AE8 = 5;
        {
            void *ptr = D_800AE810;
            D_800B7B50 = b40;
            D_800B7B08 = 2;
            D_800B7B68 = ptr;
        }
    } else {
        return;
    }
}

void func_80074650(void)
{
    int mode;
    int i;

    mode = D_800B83D8;
    if (mode == 5)
        mode = 3;

    if (mode != D_800B7AFC && D_800B83D8 != 0)
        D_800B854C = 1;

    if (D_800B854C == 1) {
        D_800B854C = 0;
        func_800741A4();
    }

    D_800B8084 = 0x14;
    if (D_800B83D8 == 0) {
        if (D_800B7FA8 & 0x10)
            func_80080428((int)D_80019C10, 0x60, 0xC8);
        return;
    }

    if (D_800B7AE0 == 8) {
        D_800B8084 = 0x1B;
        func_80077554();
        func_80076FE0();
        return;
    }

    D_800B83A8 = 1;
    D_800B80CC = 1;
    func_8007491C();

    if ((D_800B7D78 & 0x8000000) && D_800B7AE0 == 0)
        func_80062984(2, 0x54, 0x54);

    switch (D_800B7AE0) {
    case 0:
        func_80077460();
        func_80075438();
        break;
    case 1:
        func_800754D4();
        break;
    case 2:
        func_8007567C();
        break;
    case 5:
        func_80075E04();
        break;
    case 3:
        func_80075AE8();
        break;
    case 4:
        func_80075C50();
        break;
    case 6:
        func_8007687C();
        break;
    case 7:
        D_800B7AE0 = 0;
        break;
    }

    func_80078364();
    i = 0;
    D_800B83A8 = 0;
    D_800B7B64 = 0x20;

    for (; i < D_800B7AE8; i++) {
        switch (((unsigned char *)D_800B7B68)[i]) {
        case 0:
            func_80075464();
            break;
        case 1:
            func_80075570();
            break;
        case 2:
            func_800759C4();
            break;
        case 3:
            func_80075B64();
            break;
        case 4:
            func_80075D18();
            break;
        case 5:
            func_80075E6C();
            break;
        case 6:
            func_80076D10();
            break;
        }
    }

    D_800B83A8 = 0;
    D_800B83AC = 0;
    if (D_800B7AE0 < 6)
        func_80075134();
    D_800B83A8 = 1;
}

void func_8007491C(void)
{
    D_800B7B1C = 0;
    if (D_800B7B3C == 0) {
        if (D_800B7AEC != 0 && (D_800B7D78 & 0x800000)) {
            func_80062984(0xB, 0x54, 0x54);
            D_800B7B1C = 1;
            D_800B7AEC = D_800B7AEC - 1;
        } else if (D_800B7AEC < D_800B7AF0 - 1 && (D_800B7D78 & 0x1000000)) {
            func_80062984(0xB, 0x54, 0x54);
            D_800B7B1C = 1;
            D_800B7AEC = D_800B7AEC + 1;
        }

        if (D_800B7AE4 < D_800B7AE8 - 1 && (D_800B7D78 & 0x400000)) {
            func_80062984(0, 0x54, 0x54);
            D_800B7AF4 = 1;
            D_800B7AE4 = D_800B7AE4 + 1;
        } else if (D_800B7AE4 != 0 && (D_800B7D78 & 0x200000)) {
            func_80062984(0, 0x54, 0x54);
            D_800B7AF4 = 1;
            D_800B7AE4 = D_800B7AE4 - 1;
        }

        {
            unsigned char v = ((unsigned char *)D_800B7B68)[D_800B7AE4];
            D_800B7AE0 = v;
            if (v == 6 && (D_800B7D78 & 0x2000000)) {
                func_80062984(1, 0x54, 0x54);
                D_800B7B3C = 1;
            }
        }
    } else {
        if (D_800B7D78 & 0x2000000) {
            unsigned char v;

            func_80062984(2, 0x54, 0x54);
            D_800B7B3C = 0;
            D_800B7AE4 = D_800B7AE4 - 1;
            v = ((unsigned char *)D_800B7B68)[D_800B7AE4];
            D_800B7AF4 = 1;
            D_800B7AE0 = v;
        }
    }
}

int func_80074B08(int idx)
{
    int i;
    int b;
    u16 *p;
    u32 mask;
    int t;

    t = D_800B7B58[idx];
    p = D_800B7B4C;
    mask = D_800ADB34[t];

    for (i = 0; i < 0x15; i++, p++) {
        if (mask & *p)
            return i;
    }

    if (t == 0x14) {
        if (D_800B7B04 < 2)
            return 0x15;
        return 0x16;
    } else if (t == 0x15) {
        i = 0;
        b = 0;
    } else if (t == 0x16) {
        i = 0;
        b = 1;
    } else if (t == 0x17) {
        i = 1;
        b = 0;
    } else if (t == 0x18) {
        i = 1;
        b = 1;
    } else if (t == 0x19) {
        i = 2;
        b = 0;
    } else if (t == 0x1A) {
        i = 2;
        b = 1;
    } else if (t == 0x1B) {
        i = 3;
        b = 0;
    } else if (t == 0x1C) {
        i = 3;
        b = 1;
    } else {
        return 0x17;
    }

    return func_80074C2C(i, b);
}

/* Returns b plus 4, 1 (0 while bit 2 of D_800B7D74 is set), 2 or 7 for
   kinds 0 to 3 of entry i of D_800B7B50 (b of 1 becomes -1 for kinds 1 and
   3), or -1 for any other kind. The unused far case keeps the compare tree:
   five cases spread over more than 50 values are not a jump table. */
int func_80074C2C(int i, int b)
{
    int r;

    switch (D_800B7B50[i]) {
    case 2:
        r = 2;
        break;
    case 3:
        r = 7;
        if (b == 1)
            b = -1;
        break;
    case 1:
        if (D_800B7D74 & 4) {
            r = 0;
            break;
        }
        r = 1;
        if (b == 1)
            b = -1;
        break;
    case 0:
        r = 4;
        break;
    case 0xFF: /* FAKE(dead): unused far case; keeps the compare tree (five cases over more than 50 values are not a jump table) */
    default:
        return -1;
    }
    return r + b;
}

/* Draws the label of entry idx of the current screen (D_800B83D8) and its
   pointer: looks up the entry's text number with func_80074B08 (0x17 when
   there is none, for 13..16, and for 0x14 while D_800B7B18 is 0; then only some entries are drawn, others
   return -1), adds the entry's offset from D_800B7B28 or D_800B7B2C to the
   screen's base position, draws the text with func_80080428, adds a dark
   TILE behind it and two green line TILEs (red-green when D_800B83AC is 5)
   from the entry's screen point in D_800B97E8 to the label. Returns the
   text number. */
int func_80074CCC(int idx)
{
    int x;
    int y;
    int t;
    int w;
    int lx;
    int ly;
    int j;
    int k;
    int s;
    TILE *p;

    if (D_800B83D8 == 1) {
        x = 0xA0;
        y = 0x118;
    } else if (D_800B83D8 == 2) {
        x = 0xA0;
        y = 0x118;
    } else if (D_800B83D8 == 3 || D_800B83D8 == 5) {
        x = 0xA0;
        y = 0x17C;
    } else if (D_800B83D8 == 4) {
        x = 0xA0;
        y = 0x12C;
    }
    D_800B80CC = 1;
    t = func_80074B08(idx);
    if (t < 0)
        t = 0x17;
    if ((unsigned)(t - 0xD) < 2 || (unsigned)(t - 0xF) < 2)
        t = 0x17;
    if (D_800B7B18 == 0 && t == 0x14)
        t = 0x17;
    if (t == 0x17 && D_800B7B3C == 0) {
        if (D_800B83D8 == 4) {
            if ((unsigned)(idx - 0xE) >= 4)
                return -1;
        } else if (D_800B83D8 == 1 || idx < 10) {
            return -1;
        }
    }
    s = 0; /* FAKE(dead): dead store: keeps the two D_800B7B3C tests apart */
    if (D_800B7B3C == 0) {
        x += ((Pair2 *)D_800B7B28)[idx].x;
        y += ((Pair2 *)D_800B7B28)[idx].y;
    } else {
        x += ((Pair2 *)D_800B7B2C)[idx].x;
        y += ((Pair2 *)D_800B7B2C)[idx].y;
    }
    if (D_800B7B0C == 0) {
        if (t == 3)
            s = (int)D_800B73E8;
        else if (t == 2)
            s = (int)D_800B73F0;
        else if (t == 0x15)
            s = (int)D_800B73F8;
        else
            goto def; /* FAKE(goto): reaches the final else arm from two branches; kept from the matched draft */
    } else if (D_800B7B18 == 1) {
        if (t == 2) {
            s = D_800ADA48[0];
            x -= 0x20;
        } else if (t == 3) {
            s = D_800ADA4C[0];
        } else if ((unsigned)(t - 6) < 2) {
            return t;
        } else {
            goto def;
        }
    } else {
    def:
        s = D_800AD9E8[t];
    }
    w = func_80080428(s, x, y);

    p = D_800B8680[D_800B7E14] + D_800B83EC;
    lx = *(short *)(D_800B97E8 + idx * 4);
    ly = *(short *)(D_800B97EA + idx * 4);
    p->x0 = x - 2;
    p->y0 = y - 4;
    p->w = w + 4;
    p->tag.r0 = 0;
    p->tag.g0 = 0;
    p->tag.b0 = 0;
    p->h = 0x14;
    p->tag.code |= 2;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 1, p);
    D_800B83EC++;
    if (x + w < lx)
        x = x + w;
    y += 8;
    j = 0;
    k = 2;
    do {
        p = D_800B8680[D_800B7E14] + D_800B83EC;
        p->tag.code &= ~2;
        if (D_800B83AC == 5) {
            p->tag.r0 = 0x80;
            p->tag.g0 = 0x80;
            p->tag.b0 = 0;
        } else {
            p->tag.r0 = 0;
            p->tag.g0 = 0x80;
            p->tag.b0 = 0;
        }
        if (j == 0) {
            if (ly < y) {
                w = y - ly;
                p->x0 = lx;
                p->y0 = ly;
            } else {
                w = ly - y;
                p->x0 = lx;
                p->y0 = y;
            }
            p->w = 2;
            p->h = w;
        } else {
            if (lx < x) {
                w = x - lx;
                p->x0 = lx;
            } else {
                w = lx - x + 1;
                p->x0 = x;
            }
            p->y0 = y;
            p->w = w;
            p->h = 2;
        }
        j++;
        addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + k, p);
        D_800B83EC++;
    } while (j < 2);
    return t;
}

void func_80075134(void) {
    int i, n, j;
    int a;
    if (D_800B83D8 == 3 || D_800B83D8 == 5) {
        a = D_800B7B04;
        if (a == 4) { func_800751E4(); return; }
        a = D_800B7AE0;
        if (a == 1) { i = 0xA; n = 0x16; } else { i = 2; n = 0x16; }
    } else { i = 1; n = D_800B7B5C; }
    j = i;
    for (; j < n; j++) func_80074CCC(j);
}

void func_800751E4(void)
{
    int i;
    int *pt;
    short *pb;
    short *ps1;
    short *ps2;
    int a0;
    int a1;
    int a2;

    i = 0;
    pt = D_800AD9E8;
    pb = D_800AE3B8;
    ps2 = pb + 1;
    ps1 = pb;

    for (; i < 0x16; i++) {
        a0 = func_80074B08(i);
        if (a0 < 0)
            a0 = 0x17;
        a1 = *ps1 + 0xA0;
        a2 = *ps2 + 0x118;
        if (D_800B7B0C != 0) {
            a0 = pt[a0];
        } else if (a0 == 3) {
            a0 = (int)D_800B73E8;
        } else if (a0 == 2) {
            a0 = (int)D_800B73F0;
        } else if ((unsigned)(a0 - 6) < 2) {
            a0 = (int)D_800B724C;
        } else {
            a0 = pt[a0];
        }
        func_80080428(a0, a1, a2);
        ps2 += 2;
        ps1 += 2;
    }

    func_800809E0(0, 1, 0x3C, 0x110);
    func_800809E0(1, 1, 0xC8, 0x110);
    func_800809E0(2, 1, 0xC8, 0x128);
    func_800809E0(3, 1, 0xC8, 0x158);
    func_800809E0(4, 1, 0xC8, 0x140);
    func_800809E0(5, 1, 0xC8, 0x170);

    D_800B83AC = 6;
    D_800B83A8 = 1;
    func_80080428((int)D_800B7400, 0xF0, 0xB8);
    func_80080428((int)D_800B7400, 0x50, 0xB8);
    func_80080428((int)D_800B7400, 0x9A, 0xE8);
    D_800B83A8 = 0;
    func_80080428((int)D_800B7404, 0x3C, 0x130);
    func_80080428((int)D_800B7408, 0x3C, 0x148);
    func_80080428((int)D_800B740C, 0x3C, 0x160);
    func_80080428((int)D_800B7410, 0x3C, 0x178);
    func_80080428((int)D_80019C20, 0x14, 0xE8);
    func_80080428((int)D_80019C2C, 0xF0, 0xE8);
    func_80080428((int)D_80019C38, 0x8C, 0xA0);
    D_800B83AC = 0;
}

void func_80075438(void) {
    D_800B7AF0 = 1;
    D_800B7AEC = 0;
    func_80076FE0();
}

void func_80075464(void) { if (D_800B7AE0 == 0) D_800B83AC = 0; else D_800B83AC = 7; func_80080428((int)D_800B73E0, 0x20, D_800B7B64); D_800B7B64 += 0x18; }

void func_800754BC(void) { D_800B7AF0 = 2; D_800B7AEC = D_800B7B0C; }

void func_800754D4(void) {
    if (D_800B7AF4 == 1) {
        func_800754BC();
        D_800B7AF4 = 0;
    }
    D_800B7B0C = D_800B7AEC;
    if (D_800B83D8 == 2) {
        if (D_800B7AEC == 0) {
            D_800B7B08 = D_800B83D8;
        } else {
            D_800B7B08 = 4;
        }
    }
    if (D_800B7B0C == 0) {
        D_800B7D74 |= 1;
    } else {
        D_800B7D74 &= ~1;
    }
    func_80076474();
    func_80075F40();
}

void func_80075570(void) {
    if (D_800B7AE0 == 1) D_800B83AC = 0; else D_800B83AC = 7;
    func_80080428((int)D_800B7424, 0x20, D_800B7B64);
    if (D_800B7D74 & 1) {
        D_800B83AC = 0;
        func_80080428(D_800AE818[0], 0x78, D_800B7B64);
        D_800B83AC = 7;
        func_80080428(D_800AE818[1], 0xB8, D_800B7B64);
    } else {
        D_800B83AC = 7;
        func_80080428(D_800AE818[0], 0x78, D_800B7B64);
        D_800B83AC = 0;
        func_80080428(D_800AE818[1], 0xB8, D_800B7B64);
    }
    D_800B7B64 += 0x18;
}

void func_80075648(void) { unsigned a = D_800B7B08; D_800B7AF0 = a; if (D_800B7B04 >= (a & 0xFF)) D_800B7B04 = a - 1; D_800B7AEC = D_800B7B04; }

void func_8007567C(void)
{
    int i;
    int j;
    unsigned short h;

    if (D_800B7AF4 == 1) {
        func_80075648();
        D_800B7AF4 = 0;
    }

    if ((D_800B83D8 == 3 || D_800B83D8 == 5) && D_800B7B1C == 1) {
        if (D_800B7AEC == 4 && (D_800B7D78 & 0x1000000)) {
            for (i = 0; i < 0x15; i++)
                D_800B9840[i] = D_800B7B4C[i];
            for (i = 0; i < 4; i++)
                D_800B7B60[i] = D_800B7B50[i];
        } else if (D_800B7AEC == 3 && (D_800B7D78 & 0x800000)) {
            for (i = 0; i < 0x15; i++)
                D_800B7B4C[i] = D_800B9840[i];
            for (i = 0; i < 4; i++)
                D_800B7B50[i] = D_800B7B60[i];
        }

        if ((D_800B7AEC == 2 && (D_800B7D78 & 0x1000000)) ||
            (D_800B7AEC == 1 && (D_800B7D78 & 0x800000))) {
            for (i = 0; i < 0x15; i++)
                D_800B9840[i] = D_800B7B4C[i];

            for (i = 0; i < 0x15; i++) {
                for (j = 6; j < 0xA; j++) {
                    h = D_800B9840[i];
                    if (h & D_800ADB34[j]) {
                        if ((h & D_800ADB34[0x13 - j]) == 0)
                            D_800B7B4C[i] &= ~D_800ADB34[j];
                        D_800B7B4C[i] |= D_800ADB34[0x13 - j];
                    }
                }
                for (j = 0xA; j < 0xE; j++) {
                    h = D_800B9840[i];
                    if (h & D_800ADB34[j]) {
                        if ((h & D_800ADB34[0x13 - j]) == 0)
                            D_800B7B4C[i] &= ~D_800ADB34[j];
                        D_800B7B4C[i] |= D_800ADB34[0x13 - j];
                    }
                }
            }
        }
    }

    D_800B7B04 = D_800B7AEC;
    if (D_800B83D8 == 3 || D_800B83D8 == 5) {
        if (D_800B7B04 == 4)
            D_800B7D74 |= 8;
        else
            D_800B7D74 &= ~8;
    }

    func_80075F40();
}

/* Draws the list of entries, highlighting the current one. */
void func_800759C4(void) {
    int i;
    if (D_800B7AE0 == 2) {
        D_800B83AC = 0;
    } else {
        D_800B83AC = 7;
    }
    func_80080428((int)D_800B7440, 0x20, D_800B7B64);
    for (i = 0; i < D_800B7B08; i++) {
        if (D_800B7B04 == i) {
            D_800B83AC = 0;
        } else {
            D_800B83AC = 7;
        }
        if (D_800B83D8 == 3 || D_800B83D8 == 5) {
            func_80080428(D_800AE820[i], 0x78 + i * 0x18, D_800B7B64);
        } else {
            func_80080428(D_800AE820[i], 0x78 + i * 0x30, D_800B7B64);
        }
    }
    D_800B7B64 += 0x18;
}

void func_80075AD0(void) { D_800B7AF0 = 3; D_800B7AEC = D_800B7B10; }

/* Latches D_800B7AEC into D_800B7B10 and sets bits 1 and 2 of D_800B8600
   from it. Returns nothing but is not void, as func_80071E00. */
int func_80075AE8(void) {
    if (D_800B7AF4 == 1) {
        func_80075AD0();
        D_800B7AF4 = 0;
    }
    D_800B7B10 = D_800B7AEC;
    D_800B8600 &= ~6;
    if (D_800B7B10 == 0) {
        D_800B8600 |= 2;
    } else if (D_800B7B10 == 1) {
        D_800B8600 &= ~6;
    } else if (D_800B7B10 == 2) {
        D_800B8600 |= 4;
    }
}

void func_80075B64(void)
{
    int i;

    if (D_800B7AE0 == 3) {
        D_800B83AC = 0;
    } else {
        D_800B83AC = 7;
    }

    func_80080428((int)D_80019C4C, 0x20, D_800B7B64);

    for (i = 0; i < 3; i++) {
        if (D_800B7B10 == i) {
            D_800B83AC = 0;
        } else {
            D_800B83AC = 7;
        }
        func_80080428(D_800AE834[i], 0x78 + i * 0x40, D_800B7B64);
    }

    D_800B7B64 += 0x18;
}

void func_80075C38(void) { D_800B7AF0 = 2; D_800B7AEC = D_800B7B14; }

void func_80075C50(void) {
    if (D_800B7AF4 == 1) {
        func_80075C38();
        D_800B7AF4 = 0;
    }
    D_800B7B14 = D_800B7AEC;
    if ((D_800B7D78 & 0x800000) && (D_800B8600 & 8)) {
        func_8005F220(1, 0x10);
    }
    if (D_800B7B14 == 0) {
        int *q = (int *)(D_800B71A8 + 0x4C);
        int t = *q;
        D_800B8600 &= ~8;
        *q = t | 8;
    } else {
        D_800B8600 |= 8;
        *(int *)(D_800B71A8 + 0x4C) &= ~8;
    }
}

/* Draws the label D_80019C58 and the two strings of D_800AE840, the one
 * selected by D_800B7B14 in colour 0 and the other in colour 7, then
 * advances the line position D_800B7B64. */
void func_80075D18(void)
{
    int i;

    if (D_800B7AE0 == 4) {
        D_800B83AC = 0;
    } else {
        D_800B83AC = 7;
    }

    func_80080428((int)D_80019C58, 0x20, D_800B7B64);

    for (i = 0; i < 2; i++) {
        if (D_800B7B14 == i) {
            D_800B83AC = 0;
        } else {
            D_800B83AC = 7;
        }
        func_80080428(D_800AE840[i], i * 0x40 + 0x78, D_800B7B64);
    }

    D_800B7B64 += 0x18;
}

void func_80075DEC(void) { D_800B7AF0 = 2; D_800B7AEC = D_800B7B18; }

void func_80075E04(void) {
    if (D_800B7AF4 == 1) {
        func_80075DEC();
        D_800B7AF4 = 0;
    }
    D_800B7B18 = D_800B7AEC;
    if (D_800B7AEC == 0) {
        D_800B8600 &= ~1;
    } else {
        D_800B8600 |= 1;
    }
    func_80075F40();
}

/* Draws the label D_80019C64 and the two strings of D_800AE848, the one
 * selected by D_800B7B18 in colour 0 and the other in colour 7, then
 * advances the line position D_800B7B64. */
void func_80075E6C(void) {
    int i;

    if (D_800B7AE0 == 5) {
        D_800B83AC = 0;
    } else {
        D_800B83AC = 7;
    }

    func_80080428((int)D_80019C64, 0x20, D_800B7B64);
    for (i = 0; i < 2; i++) {
        if (D_800B7B18 == i) {
            D_800B83AC = 0;
        } else {
            D_800B83AC = 7;
        }
        func_80080428(D_800AE848[i], i * 0x40 + 0x78, D_800B7B64);
    }

    D_800B7B64 += 0x18;
}

void func_80075F40(void)
{
    int i;

    if (D_800B83D8 == 1) {
        if (D_800B7B0C == 1)
            D_800B7B20 = D_800ADC10 + 21 * D_800B7B04;
        else
            D_800B7B20 = D_800ADBBC + 21 * D_800B7B04;
        for (i = 0; i < 8; i++)
            D_800B7B4C[i] = D_800B7B20[i];
        for (i = 13; i < 17; i++)
            D_800B7B4C[i] = D_800B7B20[i];
    }
    else if (D_800B83D8 == 2) {
        for (i = 0; i < 4; i++) {
            unsigned char *p = D_800ADD60 + 4 * D_800B7B04;
            D_800BD278[i] = p[i];
        }
        if (D_800B7B0C == 1)
            D_800B7B20 = D_800ADCB8 + 21 * D_800B7B04;
        else
            D_800B7B20 = D_800ADC64 + 21 * D_800B7B04;
        for (i = 0; i < 4; i++)
            D_800B7B4C[i] = D_800B7B20[i];
        for (i = 6; i < 8; i++)
            D_800B7B4C[i] = D_800B7B20[i];
        for (i = 13; i < 17; i++)
            D_800B7B4C[i] = D_800B7B20[i];
    }
    else if (D_800B83D8 == 3 || D_800B83D8 == 5) {
        D_800B7B20 = D_800ADD70 + 21 * D_800B7B04;
        if (D_800B7B0C == 1)
            D_800B7B24 = D_800ADE58 + 4 * D_800B7B04;
        else
            D_800B7B24 = D_800ADE44 + 4 * D_800B7B04;
        for (i = 0; i < 4; i++)
            D_800BC748[i] = D_800B7B24[i];
        if (D_800B7B04 == 1 || D_800B7B04 == 3)
            D_800B7D74 |= 4;
        else
            D_800B7D74 &= ~4;
        if (D_800B7B04 == 4) {
            for (i = 0; i < 21; i++)
                D_800B7B4C[i] = D_800B7B20[i];
            D_800B7AE8 = 4;
            D_800B7B68 = D_800AE80C;
        }
        else if (D_800B7B0C == 1) {
            unsigned short *src = D_800B7B20;
            unsigned short *dst = D_800B7B4C;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            if (D_800B8600 & 1)
                dst[20] = src[20];
            else
                dst[20] = 0;
            D_800B7AE8 = 6;
            D_800B7B68 = D_800AE804;
        }
        else {
            unsigned short *src = D_800B7B20;
            unsigned short *dst = D_800B7B4C;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            dst[20] = 0;
            D_800B7AE8 = 5;
            D_800B7B68 = D_800AE7FC;
        }
    }
    else if (D_800B83D8 == 4) {
        if (D_800B7B0C == 1)
            D_800B7B20 = D_800ADEC0 + 21 * D_800B7B04;
        else
            D_800B7B20 = D_800ADE6C + 21 * D_800B7B04;
        D_800B7B24 = D_800B73D8 + 4 * D_800B7B04;
        for (i = 0; i < 4; i++)
            D_800BC560[i] = D_800B7B24[i];
        if (D_800B7B04 == 1 || D_800B7B04 == 3)
            D_800B7D74 |= 4;
        else
            D_800B7D74 &= ~4;
        for (i = 0; i < 8; i++)
            D_800B7B4C[i] = D_800B7B20[i];
        for (i = 13; i < 17; i++)
            D_800B7B4C[i] = D_800B7B20[i];
    }
}

/* Copies entries of the constant tables at D_800ADBBC..D_800ADEC0 into the
 * work areas at D_800BD238, D_800BC714 and D_800BC52C, choosing the tables
 * by D_800B7B0C and by flag bits. */
void func_80076474(void)
{
    int i;
    int type;
    int f;
    int mask;
    u16 m, n;
    u8 *bp;

    if (D_800B7B0C == 1)
        D_800B7B20 = D_800ADC10;
    else
        D_800B7B20 = D_800ADBBC;

    for (i = 6; i < 8; i++)
        D_800BD2DC[i - 6] = D_800B7B20[i];

    m = D_800BD238[0] & 0x10;
    n = D_800BD23C[0] & 0x80;
    type = (m != 0);
    if (n)
        type += 2;

    for (i = 0, bp = D_800ADD60, bp += type * 4; i < 4; i++)
        D_800BD278[i] = bp[i];

    if (D_800B7B0C == 1)
        D_800B7B20 = D_800ADCB8 + type * 21;
    else
        D_800B7B20 = D_800ADC64 + type * 21;

    for (i = 0; i < 4; i++)
        D_800BD238[i] = D_800B7B20[i];

    for (i = 6; i < 8; i++)
        D_800BD244[i - 6] = D_800B7B20[i];

    f = D_800B7D74;
    mask = f & 4;
    type = (mask != 0);
    if (D_800BC74A[0] == 1)
        type += 2;
    mask = f & 8;
    if (mask)
        type = 4;

    if (D_800B7B0C == 1)
        D_800B7B24 = D_800ADE58 + type * 4;
    else
        D_800B7B24 = D_800ADE44 + type * 4;

    for (i = 0; i < 4; i++)
        D_800BC748[i] = D_800B7B24[i];

    D_800B7B20 = D_800ADD70 + type * 21;

    for (i = 6; i < 8; i++)
        D_800BC714[i - 6] = D_800B7B20[i];

    if (D_800B7B0C == 0 && (D_800B8600 & 1))
        D_800BC730[0] = D_800B7B20[20];
    else
        D_800BC730[0] = 0;

    if (D_800B7B0C == 1)
        D_800B7B20 = D_800ADEC0;
    else
        D_800B7B20 = D_800ADE6C;

    for (i = 6; i < 8; i++)
        D_800BC52C[i - 6] = D_800B7B20[i];
}

void func_80076760(void) { D_800B7B44 = 10; D_800B7B48 = D_800ADFCC; D_800B7B34 = 1; }

void func_80076784(void) { D_800B7B44 = 8; D_800B7B48 = D_800AE180; D_800B7B34 = 9; }

void func_800767A8(void) { D_800B7B44 = 8; D_800B7B48 = D_800AE410; D_800B7B34 = 6; }

void func_800767CC(void) { D_800B7B44 = 8; D_800B7B48 = D_800AE690; D_800B7B34 = 1; }

int func_800767F0(void) {
    D_800B7AF0 = 1;
    D_800B7AEC = 0;
    D_800B7B38 = 0;
    switch (D_800B83D8) {
    case 1:
        func_80076760();
        break;
    case 2:
        func_80076784();
        break;
    case 3:
    case 5:
        func_800767A8();
        break;
    case 4:
        func_800767CC();
        break;
    case 0:
        break;
    }
}

/* List menu step: rows chosen by D_800B83D8, up/down moves the row,
   left/right the row's setting, whose bit is moved between the D_800B7B4C
   masks; then func_80074CCC runs for each row, flagged for the current one. */
void func_8007687C(void)
{
    int i;
    int n;
    int v3;
    int *p;
    int r;
    int k;
    int m;
    int val;

    if (D_800B7AF4 == 1) {
        func_800767F0();
        D_800B7AF4 = 0;
    }
    if (D_800B7B3C == 0)
        return;
    if (D_800B83D8 == 1) {
        p = D_800AE850;
        n = 5;
    } else if (D_800B83D8 == 2) {
        p = D_800AE864;
        n = 6;
        if (D_800BCE28[0][0] > 0x50)
            D_800BC760[0] |= 0x4000;
        if ((short)D_800BCE2E[0] > 0x50)
            D_800BC760[0] |= 0x8000;
    } else if (D_800B83D8 == 3 || D_800B83D8 == 5) {
        if (D_800B7B04 < 2) {
            p = D_800AE89C;
            n = 7;
        } else {
            p = D_800AE8B8;
            n = 7;
        }
    } else if (D_800B83D8 == 4) {
        p = D_800AE8D4;
        n = 5;
    }
    D_800B83A8 = 0;
    i = 0;
    if ((D_800B7D78 & 0x40000000) ||
        ((D_800B7FB0 & 0x10000000) && (D_800B7D78 & 0x20000000) && D_800B83D8 == 2)) {
        for (; i < 0x15; i++)
            D_800B7B4C[i] = D_800B7B20[i];
    }
    if (D_800B81E4 & 0x400000) {
        func_80062984(0, 0x54, 0x54);
        D_800B7B38++;
    } else if (D_800B81E4 & 0x200000) {
        func_80062984(0, 0x54, 0x54);
        D_800B7B38--;
    }
    if (D_800B7B38 >= n)
        D_800B7B38 = 0;
    if (D_800B7B38 < 0)
        D_800B7B38 = n - 1;
    D_800B7B34 = p[D_800B7B38];
    v3 = D_800B7B58[D_800B7B34];
    i = 0;
    m = func_80074B08(D_800B7B34);
    for (; i < D_800B7B44; i++) {
        if (m == ((short *)D_800B7B48)[D_800B7B34 * D_800B7B44 + i]) {
            D_800B7B40 = i;
            break;
        }
    }
    for (i = 0; i < D_800B7B44; i++) {
        if (((short *)D_800B7B48)[D_800B7B34 * D_800B7B44 + i] == 0x17)
            break;
    }
    if (D_800B81E4 & 0x1000000) {
        func_80062984(0xB, 0x54, 0x54);
        D_800B7B40++;
    } else if (D_800B81E4 & 0x800000) {
        func_80062984(0xB, 0x54, 0x54);
        D_800B7B40--;
    }
    if (i < D_800B7B40)
        D_800B7B40 = 0;
    if (D_800B7B40 < 0)
        D_800B7B40 = i;
    val = ((short *)D_800B7B48)[D_800B7B34 * D_800B7B44 + D_800B7B40];
    for (r = 0; r < 0x15; r++) {
        if (D_800B7B4C[r] & D_800ADB34[v3])
            D_800B7B4C[r] &= ~D_800ADB34[v3];
    }
    if (val != 0x17)
        D_800B7B4C[val] |= D_800ADB34[v3];
    for (i = 0; i < n; i++) {
        k = *p;
        if (D_800B7B34 == k)
            D_800B83AC = 5;
        else
            D_800B83A8 = 0;
        func_80074CCC(k);
        p++;
        D_800B83A8 = 0;
        D_800B83AC = 0;
    }
}

/* In mode 6, passes strings to func_80080428 (chosen by D_800B7B3C and
   D_800B83D8) and adds a semi-transparent black tile; then one more
   string at D_800B7B64, which advances by 0x18. */
void func_80076D10(void)
{
    TILE *t;
    int c; /* FAKE(pad): unused local; purpose unknown */
    if (D_800B7AE0 == 6) {
        D_800B83AC = 0;
        D_800B83A8 = 0;
        if (D_800B7B3C == 0) {
            func_80080428((int)D_80019C70, 0xA0, D_800B7B64 + 8);
        } else {
            func_80080428((int)D_80019C8C, 0xA0, D_800B7B64 + 8);
            if (D_800B83D8 == 2)
                func_80080428((int)D_80019CA8, 0xA0, 0x184);
            else
                func_80080428((int)D_80019CC4, 0xA0, 0x184);
            t = D_800B8680[D_800B7E14] + D_800B83EC;
            t->x0 = 0xA0;
            t->y0 = 0x184;
            t->w = 0xA0;
            t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
            t->h = 0xC;
            t->tag.code |= 2;
            addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, t);
            D_800B83EC++;
        }
    } else {
        D_800B83AC = 7;
    }
    func_80080428((int)D_80019CE4, 0x20, D_800B7B64);
    D_800B7B64 += 0x18;
}

void func_80076E80(void) { D_800B7B00 = 1; }

void func_80076E90(u8 *p)
{
    int i;
    u16 *s1, *s2, *s3, *s4;
    u8 *sA, *sB, *sC;
    u8 *pA, *pB, *pC;
    u8 *row, *d1, *d2, *d3, *end;
    u8 c;

    i = 0;
    s1 = D_800ADE6C;
    s2 = D_800ADD70;
    s3 = D_800ADC64;
    s4 = D_800ADBBC;
    for (; i < 0x15; i++) {
        u8 *q = p + i * 2;
        *(u16 *)(q + 0x220) = *s4++;
        *(u16 *)(q + 0x260) = *s3++;
        *(u16 *)(q + 0x2B4) = *s2++;
        *(u16 *)(q + 0x308) = *s1++;
    }

    i = 0;
    for (; i < 4; i++) {
        u8 *q = p + i;
        q[0x2A0] = D_800ADD60[i];
        q[0x2F4] = D_800ADE44[i];
        q[0x348] = D_800B73D8[i];
    }

    i = 0;
    sA = D_800AE908;
    sB = D_800AE8F8;
    sC = D_800AE8E8;
    row = p;
    do {
        d3 = row + 0x34C;
        pA = sA;
        d2 = row + 0x2F8;
        pB = sB;
        d1 = row + 0x2A4;
        pC = sC;
        end = row + 0x350;
        do {
            c = *pC++;
            *d1 = c;
            c = *pB++;
            d1++;
            *d2 = c;
            c = *pA++;
            *d3 = c;
            d3++;
            d2++;
        } while ((int)d3 < (int)end);
        sA += 4;
        sB += 4;
        sC += 4;
        i++;
        row += 4;
    } while (i < 4);

    *(int *)(p + 0x218) = 1;
    *(int *)(p + 0x21C) = 0;
}

/* Copies the input tables (21 halfwords each, and 4-byte rows) into the
 * record at D_800B8670, choosing between two sources by bit 3 of D_800B7D74. */
void func_80076FE0(void)
{
    Rec5BD60 *r;
    int flag, i, j, k;
    u8 *q;
    u8 *src0, *src1, *src2;
    u8 *r0, *r1, *r2;

    r = (Rec5BD60 *)D_800B8670;
    flag = D_800B7D74 & 8;
    r->f218 = D_800B7D74;
    r->f21C = D_800B8600;

    for (i = 0; i < 21; i++) {
        r->a220[i] = D_800BD2D0[i];
        r->a260[i] = D_800BD238[i];
        if (flag != 0) {
            r->a2B4[i] = D_800B9840[i];
        } else {
            r->a2B4[i] = D_800BC708[i];
        }
        r->a308[i] = D_800BC520[i];
    }

    for (i = 0; i < 4; i++) {
        *((u8 *)D_800B8670 + i + 0x2A0) = D_800BD278[i];
        if (D_800B7D74 & 8) {
            *((u8 *)D_800B8670 + i + 0x2F4) = D_800B7B60[i];
        } else {
            *((u8 *)D_800B8670 + i + 0x2F4) = D_800BC748[i];
        }
        *((u8 *)D_800B8670 + i + 0x348) = D_800BC560[i];
    }

    i = 0;
    src0 = D_800BC564;
    src1 = D_800BC74C;
    src2 = D_800BD27C;
    for (; i < 4; i++) {
        j = 0;
        k = i * 4;
        r0 = src0;
        r1 = src1;
        r2 = src2;
        for (; j < 4; j++) {
            q = (u8 *)(k + (int)D_800B8670 + 0x2A4);
            q[j] = *r2++;
            q = (u8 *)(k + (int)D_800B8670 + 0x2F8);
            q[j] = *r1++;
            q = (u8 *)(k + (int)D_800B8670 + 0x34C);
            q[j] = *r0++;
        }
        src0 += 4;
        src1 += 4;
        src2 += 4;
    }
}

void func_800771B4(void)
{
    unsigned short *out;
    unsigned short *d1;
    unsigned short *d2;
    unsigned short *d3;
    unsigned short *d4;
    unsigned short *p;
    unsigned short *pend;
    int *base;
    int flags;
    int x;
    int mask;
    int k;
    unsigned char *q;
    int i;
    int j;
    int off;
    unsigned char *s1;
    unsigned char *s2;
    unsigned char *s3;
    unsigned char *a1;
    unsigned char *a2;
    unsigned char *a3;

    out = D_800BC520;
    k = 0;
    d1 = D_800BC708;
    d2 = D_800B9840;
    d3 = D_800BD238;
    d4 = D_800BD2D0;
    base = D_800B8670;
    flags = base[0x86];
    x = base[0x87];
    p = (unsigned short *)base;
    pend = out + 21;

    mask = flags & 8;
    D_800B7D74 = flags;
    D_800B8600 = x;

top:
    {
        *d4 = p[0x110];
        *d3 = p[0x130];
        if (mask) {
            *d2 = p[0x15A];
            *d1 = *(unsigned short *)(D_800ADE18 + k);
        } else {
            *d1 = p[0x15A];
        }
        *out = p[0x184];
        p++;
        k += 2;
        d1++;
        d2++;
        d3++;
        out++;
        d4++;
    }
    if ((int)out < (int)pend) goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    i = 0;
    q = D_800BC748;
    do {
        D_800BD278[i] = *((unsigned char *)D_800B8670 + i + 0x2A0);
        if (D_800B7D74 & 8) {
            D_800B7B60[i] = *((unsigned char *)D_800B8670 + i + 0x2F4);
            if (D_800B7D74 & 1)
                *q = D_800ADE54[i];
            else
                *q = D_800ADE68[i];
        } else {
            *q = *((unsigned char *)D_800B8670 + i + 0x2F4);
        }
        D_800BC560[i] = *((unsigned char *)D_800B8670 + i + 0x348);
        q++;
        i++;
    } while (i < 4);

    i = 0;
    s1 = D_800BC564;
    s2 = D_800BC74C;
    s3 = D_800BD27C;
    do {
        j = 0;
        off = i << 2;
        a3 = s1;
        a2 = s2;
        a1 = s3;
        do {
            *a1 = *((unsigned char *)(off + (int)D_800B8670) + j + 0x2A4);
            a1++;
            *a2 = *((unsigned char *)(off + (int)D_800B8670) + j + 0x2F8);
            a2++;
            *a3 = *((unsigned char *)(off + (int)D_800B8670) + j + 0x34C);
            a3++;
            j++;
        } while (j < 4);
        s1 += 4;
        s2 += 4;
        s3 += 4;
        i++;
    } while (i < 4);
}

int func_800773F8(void) {
    if (D_800B7B00 == 1) {
        int v = D_800B83D8;
        if ((unsigned)(v - 2) < 2 || (unsigned)(v - 4) < 2) {
            func_80077554();
            return 1;
        }
    }
    return 0;
}

void func_80077454(void) { D_800B7AF0 = 0; }

void func_80077460(void) {
    if (D_800B7AF4 == 1) {
        func_80077454();
        D_800B7AF4 = 0;
    }
    if (D_800B7D78 & 0xE000000) {
        func_80062984(2, 0x54, 0x54);
        if (D_800B7B00 == 0) {
            D_800B8304 = 2;
            D_800B7AE4 = 0;
            D_800B7AE0 = 0;
        } else if (D_800B83D8 == 1) {
            D_800B8304 = 2;
            D_800B7AE4 = 0;
            D_800B7AE0 = 0;
        } else {
            D_800B7AE0 = 8;
            func_80077518();
        }
    }
    if (D_800B8304 == 3) {
        func_80076FE0();
        D_800B7C6C = 0;
    }
}

void func_80077518(void) { int i; for (i = 0; i < 4; i++) { D_800B7B70[i] = 0x90; D_800B7B74[i] = 0x70; } }

#define OT(i) (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + (i))

/* Tracks the lowest and highest value seen on each input axis (D_800BCE28),
   draws the prompt and, on confirm with every axis near 0x80 and its range
   wide enough, stores low, centre, high and dead zone per axis. */
int func_80077554(void)
{
    unsigned char start, n, hi, lo, c;
    int i, y;
    int v; /* FAKE(var): holds the tile index, then the 1 stored to D_800B83A8; the reuse keeps that store below the tile address */
    TILE *t;
    int w; /* FAKE(var): one variable for the tile table offset and the calibration table address */
    char pad[8]; /* FAKE(pad): frame size */

    D_800BD200 = -0xAF0;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    if (D_800B83D8 == 2) {
        start = 1; n = 2; hi = 0xC0; lo = 0x40; c = 0x10;
    } else if (D_800B83D8 == 3) {
        n = 4; hi = 0xD0; lo = 0x30; start = 0; c = 0x10;
    } else if (D_800B83D8 == 5) {
        n = 3; hi = 0xB0; start = 0; c = 0x10;
        D_800B7B73[0] = 0xFF;
        D_800B7B77[0] = 0;
        lo = 0x50;
    } else if (D_800B83D8 == 4) {
        start = 0; n = 4; hi = 0xD0; lo = 0x30; c = 0x20;
    }
    for (i = start; i < n; i++) {
        if (D_800B7B70[i] < D_800BCE28[0][i]) {
            if (D_800B83D8 == 2) {
                if (D_800B7D78 & 0x2000000) {
                    D_800B7B70[i] = D_800BCE28[0][i];
                    if (D_800B7B70[i] < hi) func_80062984(4, 0x54, 0x54); else func_80062984(7, 0x54, 0x54);
                }
            } else {
                if (D_800B7B70[i] < hi && D_800BCE28[0][i] >= hi)
                    func_80062984(7, 0x54, 0x54);
                D_800B7B70[i] = D_800BCE28[0][i];
            }
        }
        if (D_800BCE28[0][i] < D_800B7B74[i]) {
            if (D_800B83D8 == 2) {
                if (D_800B7D78 & 0x2000000) {
                    D_800B7B74[i] = D_800BCE28[0][i];
                    if (lo < D_800B7B74[i]) func_80062984(4, 0x54, 0x54); else func_80062984(7, 0x54, 0x54);
                }
            } else {
                if (lo < D_800B7B74[i] && D_800BCE28[0][i] <= lo)
                    func_80062984(7, 0x54, 0x54);
                D_800B7B74[i] = D_800BCE28[0][i];
            }
        }
    }
    if (D_800B83D8 == 2)
        func_80077C00(D_800B7AF8);
    else if (D_800B83D8 == 3 || D_800B83D8 == 5 || D_800B83D8 == 4)
        func_80077CC4(D_800B7AF8);
    if (D_800B7AF8 == 0) {
        for (i = start; i < n; i++) {
            if (lo < D_800B7B74[i] || D_800B7B70[i] < hi) {
                D_800B7AF8 = 0;
                break;
            }
            D_800B7AF8 = 1;
        }
    }
    D_800B83A8 = 0;
    y = 0x1B8;
    if (D_800B83D8 == 2)
        y = 0x1A4;
    func_80080428((int)D_80019CF4, 200, y);
    if (D_800B83D8 == 2)
        func_800809E0(9, 1, 0xFA, y - 4);
    else
        func_800809E0(5, 1, 0xFA, y - 4);
    func_80080428((int)D_800B7470, 0x10E, y);
    w = D_800B7E14;
    v = D_800B83EC;
    w <<= 2;
    v <<= 4;
    t = (TILE *)(*(int *)((int)D_800B8680 + w) + v);
    v = 1;
    D_800B83A8 = v;
    t->x0 = 0xC4;
    t->y0 = y - 4;
    t->w = 0x78;
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->h = 0x18;
    t->tag.code |= 2;
    addPrim(OT(1), t);
    D_800B83EC++;
    if (D_800B7D78 & 0x8000000) {
        func_80062984(2, 0x54, 0x54);
        D_800B8304 = 2;
        return;
    }
    if (D_800B8304 == 0 && (D_800B7D78 & 0x2000000)) {
        for (i = start; i < n; i++) {
            D_800B7B6C[i] = D_800BCE28[0][i];
            if (D_800B83D8 == 5 && i == 2)
                D_800B7B6E[0] = (D_800B7B76[0] + D_800B7B72[0]) >> 1;
            if (D_800B7B6C[i] < 0x80 - c)
                return;
            if (0x80 + c < D_800B7B6C[i])
                return;
            if (D_800B7B74[i] > lo)
                return;
            if (D_800B7B70[i] < hi)
                return;
        }
        func_80062984(1, 0x54, 0x54);
        D_800B8304 = 2;
        D_800B7B00 = 0;
        if (D_800B83D8 == 2)
            w = (int)D_800BD27C;
        else if (D_800B83D8 == 3 || D_800B83D8 == 5)
            w = (int)D_800BC74C;
        else if (D_800B83D8 == 4)
            w = (int)D_800BC564;
        else
            return;
        for (i = start; i < n; i++) {
            ((unsigned char *)w)[i * 4 + 0] = D_800B7B74[i];
            ((unsigned char *)w)[i * 4 + 1] = D_800B7B6C[i];
            ((unsigned char *)w)[i * 4 + 2] = D_800B7B70[i];
            ((unsigned char *)w)[i * 4 + 3] = c;
        }
    }
    if (D_800B8304 == 3) {
        func_80076FE0();
        D_800B7C6C = 0;
    }
}

void func_80077C00(int a0) {
    if (a0 == 0) {
        if (D_800B7B71[0] < 0xC0) {
            func_80080428((int)D_80019D00, 0x40, 0x78);
            func_80080428((int)D_80019D24, 0x68, 0x96);
        } else if (D_800B7B75[0] >= 0x41) {
            func_80080428((int)D_80019D3C, 0x40, 0x78);
            func_80080428((int)D_80019D24, 0x68, 0x96);
        }
    } else {
        if (D_800B7FA8 & 0x30) {
            func_80080428((int)D_80019D60, 0x50, 0x78);
            func_80080428((int)D_80019D24, 0x78, 0x96);
        }
    }
    func_80078548();
}

/* Draw the analog stick calibration panel: in mode 0 a prompt ("Move both
   sticks to the top !" and the like) for the first direction not yet
   reached, otherwise the prompt to release them and press Start; a marker
   per stick and the triangles showing both sticks' range; then the scene's
   camera in modes 3 and 4. */
int func_80077CC4(int mode)
{
    int lo, hi;
    int a[4];
    int b[4];
    int i;
    TILE *t;
    POLY_G3 *p;

    switch (D_800B83D8) {
    case 3:
        hi = 0x30;
        lo = 0x30;
        break;
    case 5:
        hi = 0x50;
        lo = 0x50;
        break;
    default:
        hi = 0x30;
        lo = 0x30;
        break;
    }
    D_800B83A8 = 1;
    if (mode == 0) {
        if (lo < D_800B7B74[0] || lo < D_800B7B76[0])
            func_80080428((int)D_80019D78, 0x48, 0xBC);
        else if (D_800B7B70[0] < 0x100 - hi || D_800B7B72[0] < 0x100 - hi)
            func_80080428((int)D_80019D98, 0x48, 0xBC);
        else if (lo < D_800B7B75[0] || lo < D_800B7B77[0])
            func_80080428((int)D_80019DBC, 0x48, 0xBC);
        else if (D_800B7B71[0] < 0x100 - hi || D_800B7B73[0] < 0x100 - hi)
            func_80080428((int)D_80019DDC, 0x48, 0xBC);
    } else if (D_800B7FA8 & 0x30) {
        func_80080428((int)D_80019DFC, 0x20, 0xBC);
    }
    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = 0x1C;
    t->y0 = 0xB4;
    t->w = 0x108;
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->h = 0x20;
    t->tag.code |= 2;
    addPrim(OT(1), t);
    D_800B83EC++;

    b[0] = (D_800B7B74[0] - 0x80) / 2;
    b[1] = (D_800B7B70[0] - 0x80) / 2;
    b[2] = (D_800B7B76[0] - 0x80) / 2;
    b[3] = (D_800B7B72[0] - 0x80) / 2;
    a[0] = (D_800B7B75[0] - 0x80) / 4;
    a[1] = (D_800B7B71[0] - 0x80) / 4;
    a[2] = (D_800B7B77[0] - 0x80) / 4;
    a[3] = (D_800B7B73[0] - 0x80) / 4;
    for (i = 0; i < 4; i += 2) {
        int x, q;
        x = (((short *)D_800BCE2A)[i] - 0x80) / 4 - (i - 5) * 40 - 2;
        q = (((short *)D_800BCE2A)[i - 1] - 0x80) / 2 + 0x74;
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->tag.r0 = 0xFF; t->tag.g0 = 0xFF; t->tag.b0 = 0xFF;
        t->x0 = x;
        t->y0 = q;
        t->w = 4;
        t->h = 8;
        t->tag.code &= ~2;
        addPrim(OT(0x7FC), t);
        D_800B83EC++;
    }
    for (i = 0; i < 8; i++) {
        int x, q;
        p = D_800B7E50[D_800B7E14] + i;
        addPrim(OT(0x7FE), p);
        p = D_800B7E00[D_800B7E14] + i;
        if (i < 4) {
            x = 0xC8;
            p->x0 = 0xC8;
        } else {
            x = 0x78;
            p->x0 = 0x78;
        }
        p->y0 = 0x78;
        q = i / 4;
        switch (i & 3) {
        case 0:
            p->x1 = x;
            p->y1 = a[q*2+4] + 0x78;
            p->x2 = x + a[q*2+0];
            p->y2 = 0x78;
            break;
        case 1:
            p->x1 = x + a[q*2+0];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = b[q*2+1] + 0x78;
            break;
        case 2:
            p->x1 = x;
            p->y1 = b[q*2+1] + 0x78;
            p->x2 = x + a[q*2+1];
            p->y2 = 0x78;
            break;
        case 3:
            p->x1 = x + a[q*2+1];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = a[q*2+4] + 0x78;
            break;
        }
        addPrim(OT(0x7FD), p);
    }
    if (D_800B83D8 == 3) {
        if (mode == 1) {
            D_800BD1F8[0] = 0;
            if (D_800BD1FC < -600)
                D_800BD1FC += 100;
            if (D_800BD200 >= -0xAEF)
                D_800BD200 -= 100;
        } else {
            D_800BD1FC = -0xAF0;
            D_800BD1F8[0] = 0;
            D_800BD200 = -100;
        }
        func_80078700();
    } else if (D_800B83D8 == 5) {
    } else if (D_800B83D8 == 4) {
        func_80078A60();
    }
}

void func_80078364(void)
{
    switch (D_800B83D8) {
    case 1:
        func_800783F0();
        break;
    case 2:
        func_80078548();
        break;
    case 3:
    case 5:
        if (D_800B7B04 != 4) {
            func_80078700();
        }
        break;
    case 4:
        func_80078A60();
        break;
    }
}

void func_800783F0(void) {
    int buf[22];
    int i;

    SetGeomOffset(0xA0, 0x118);
    func_800A3DD4(0x180);
    func_80078D2C(0, 0);
    func_80093F08((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));

    buf[16] = buf[17] = buf[18] = 0;

    if (D_800B7FB0 & 0x30000000) {
        if (D_800B7B78 < 0x1C0)
            D_800B7B78 += 0x40;
    } else {
        D_800B7B78 -= 0x40;
    }
    if (D_800B7B78 < 0)
        D_800B7B78 = 0;

    D_800B7B7A = 0;
    D_800B7B7C = 0;
    func_80093F98((int *)&D_800BD1D8, &buf[16], &D_800B7B78);

    func_800918C8(((DK2 *)D_800B8144)->f4);
    func_800918C8(((DK2 *)D_800B8144)->f0);

    for (i = 0; i < D_800B7B5C; i++) {
        RotTransPers((short *)(D_800B7B30 + i * 8), (short *)((int *)D_800B97E8 + i), &buf[20], &buf[21]);
    }

    SetGeomOffset(0xA0, 0xF0);
}

void func_80078548(void)
{
    int pad[15]; /* FAKE(pad): frame size */
    int local[3];
    int x;
    int y;
    int b;
    int i;

    SetGeomOffset(0xA0, 0x118);
    func_800A3DD4(0x180);
    func_80078D2C(0, 0);
    func_80093F08((S32 *)(&D_800BD1D8), (int)((char *)&D_800BD1D8 + 0x20));
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    D_800B7B7A = 0;
    D_800B7B7C = 0;
    D_800B7B78 = (D_800BCE2A[0] - 0x80) * 8;
    func_80093F98((int *)(&D_800BD1D8), local, &D_800B7B78);
    func_800918C8(D_800B8150[2]);
    func_800918C8(D_800B8150[0]);
    for (i = 0; i < 6; i++) {
        b = D_800AE918[i];
        RotTransPers((short *)(D_800B7B30 + b * 8), (short *)(D_800B97E8 + b * 4), &x, &y);
    }
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    D_800B7B78 = (0x80 - D_800BCE2A[0]) * 8;
    func_80093F98((int *)(&D_800BD1D8), local, &D_800B7B78);
    func_800918C8(D_800B8150[3]);
    func_800918C8(D_800B8150[1]);
    for (i = 0; i < 5; i++) {
        b = D_800AE920[i];
        RotTransPers((short *)(D_800B7B30 + b * 8), (short *)(D_800B97E8 + b * 4), &x, &y);
    }
    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the stick and trigger indicators: projects the model points with
   RotTransPers and eases D_800B7B8A and D_800B7B82 by 0x80 per frame. */
void func_80078700(void)
{
    int buf[24];
    int i;
    unsigned short a;
    unsigned short b;
    int s0;
    int s1;
    int v;
    int x, y;

    if (D_800B7AE0 != 8) {
        D_800BD200 = -0xE10;
        D_800BD208[0] = 0;
        D_800BD20C[0] = 0;
        D_800BD210[0] = 0;
        func_80078D2C(0, -0x600);
    }

    SetGeomOffset(0xA0, 0x17C);
    func_800A3DD4(0x180);
    func_80093F08((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));

    i = 0;
    do {
        unsigned char idx = D_800AE928[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 10);

    s0 = 0;
    s1 = 0;
    if (D_800B7AE0 != 6) {
        func_800918C8(D_800B8340[1]);
        func_800918C8(D_800B8340[0]);
        if (D_800B7FB0 & 0x20000) {
            s0 = 1;
            s1 = 1;
        }
    } else {
        v = D_800B7B34;
        if ((unsigned)(v - 8) < 2) {
            s0 = 1;
        }
        if ((unsigned)(v - 4) < 2) {
            s1 = 1;
        }
    }

    a = D_800BCE2C[0];
    b = D_800BCE2E[0];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    D_800B7B88 = x;
    D_800B7B8C = y;

    if (s0 == 1) {
        if (D_800B7B8A < 0x800)
            D_800B7B8A = D_800B7B8A + 0x80;
    } else {
        D_800B7B8A = D_800B7B8A - 0x80;
    }
    if (D_800B7B8A < 0) {
        D_800B7B8A = 0;
    }

    a = *(unsigned short *)D_800BCE28;
    b = D_800BCE2A[0];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    D_800B7B80 = x;
    D_800B7B84 = y;

    if (s1 == 1) {
        if (D_800B7B82 >= -0x7FF)
            D_800B7B82 = D_800B7B82 - 0x80;
    } else {
        D_800B7B82 = D_800B7B82 + 0x80;
    }
    if (D_800B7B82 > 0) {
        D_800B7B82 = 0;
    }

    buf[16] = 0x264;
    buf[17] = 0x7E;
    buf[18] = -0x54;
    func_80093F98((int *)&D_800BD1D8, &buf[16], &D_800B7B88);

    func_800918C8(D_800B8340[2]);
    i = 0;
    do {
        unsigned char idx = D_800AE934[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 4);

    buf[16] = -0x26D;
    buf[17] = 0x76;
    buf[18] = -0x54;
    func_80093F98((int *)&D_800BD1D8, &buf[16], &D_800B7B80);

    func_800918C8(D_800B8340[3]);
    i = 0;
    do {
        unsigned char idx = D_800AE938[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 8);

    SetGeomOffset(0xA0, 0xF0);
}

void func_80078A60(void)
{
    struct {
        char pad0[0x40];
        int v[3];
        int pad2;
        short c[4];
        int o68;
        int o6c;
    } s;
    short t;
    int i;

    SetGeomOffset(0xA0, 0x12C);
    func_800A3DD4(0x180);
    func_80078D2C(0, 0);
    func_80093F08((S32 *)&D_800BD1D8, (int)((S32 *)&D_800BD1D8 + 1));

    s.v[0] = s.v[1] = s.v[2] = 0;

    if (D_800B7FB0 & 0x30000000) {
        t = D_800B7B78;
        if (t < 0x1C0) {
            D_800B7B78 = t + 0x40;
        }
    } else {
        D_800B7B78 = *(unsigned short *)&D_800B7B78 - 0x40;
    }
    if (D_800B7B78 < 0) {
        D_800B7B78 = 0;
    }

    D_800B7B7A = 0;
    D_800B7B7C = 0;
    func_80093F98((int *)&D_800BD1D8, s.v, (void *)&D_800B7B78);

    func_800918C8(D_800B8254[2]);
    func_800918C8(D_800B8254[1]);
    func_800918C8(D_800B8254[0]);

    for (i = 0; i < 14; i++) {
        int idx = D_800AE940[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }

    s.v[0] = 0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&D_800B7B78 + (((unsigned short *)D_800BCE28)[2] - 0x80) * 2;
    s.c[1] = (0x80 - ((unsigned short *)D_800BCE28)[3]) * 2;
    s.c[2] = 0;
    func_80093F98((int *)&D_800BD1D8, s.v, s.c);

    func_800918C8(D_800B8254[3]);

    for (i = 0; i < 4; i++) {
        int idx = D_800AE950[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }

    s.v[0] = -0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&D_800B7B78 + (((unsigned short *)D_800BCE28)[0] - 0x80) * 2;
    s.c[1] = (0x80 - D_800BCE2A[0]) * 2;
    s.c[2] = 0;
    func_80093F98((int *)&D_800BD1D8, s.v, s.c);

    func_800918C8(D_800B8254[4]);

    for (i = 0; i < 4; i++) {
        int idx = D_800AE954[i];
        RotTransPers((short *)(D_800B7B30 + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }
}

void func_80078D2C(int x, int y)
{
    int step;

    if (D_800B83D8 == 2)
        step = 0x200;
    else
        step = 0x400;

    if (D_800B7FB0 & 0x1000000)
        D_800BD1F8[0] -= 0x80;
    else if (D_800B7FB0 & 0x800000)
        D_800BD1F8[0] += 0x80;

    if (x < D_800BD1F8[0])
        D_800BD1F8[0] -= 0x40;
    if (x + step < D_800BD1F8[0])
        D_800BD1F8[0] = x + step;
    if (D_800BD1F8[0] < x)
        D_800BD1F8[0] += 0x40;
    if (D_800BD1F8[0] < x - step)
        D_800BD1F8[0] = x - step;

    if (D_800B7FB0 & 0x400000)
        D_800BD1F8[1] -= 0x80;
    else if (D_800B7FB0 & 0x200000)
        D_800BD1F8[1] += 0x80;

    if (y < D_800BD1F8[1])
        D_800BD1F8[1] -= 0x40;
    if (y + step < D_800BD1F8[1])
        D_800BD1F8[1] = y + step;
    if (D_800BD1F8[1] < y)
        D_800BD1F8[1] += 0x40;
    if (D_800BD1F8[1] < y - step)
        D_800BD1F8[1] = y - step;
}

void func_80078EB8(void) { *(int *)(D_800B71A8 + 0x4C) = 0xB0C; D_800B71A8[0x49] = 0; D_800B71A8[0x48] = 1; }

void func_80078EE0(void) { D_800B8084 = 0x18; D_800B7D54 = 0; }

/* Options screen: moves the cursor (D_800B7D54, rows 0-8), toggles the byte
   options at 0x210-0x215 of D_800B8670, steps the two levels at 0x208 and
   0x20A, copies them into D_800B71A8 and draws the rows. */
void func_80078EF4(void)
{
    int changed;
    int up, down;
    int pad[4]; /* FAKE(pad): frame size */

    if (D_800B854C == 1) {
        D_800B854C = 0;
        func_80078EE0();
    }
    if (D_800B7D78 & 0x06000000) {
        if (D_800B7D54 == 0) {
            D_800B8304 = 2;
            func_80062984(2, 0x54, 0x54);
        }
    } else if (D_800B7D78 & 0x08000000) {
        func_80062984(2, 0x54, 0x54);
        D_800B8304 = 2;
    }
    if ((unsigned char)D_800B8304 == 3) {
        D_800B7C6C = 0;
        if (func_8006903C() != -1) {
            func_80068DD4(2, 0, 0);
        }
    }
    if ((D_800B7D78 & 0x400000) && D_800B7D54 < 8) {
        func_80062984(0, 0x54, 0x54);
        D_800B7D54++;
    } else if ((D_800B7D78 & 0x200000) && D_800B7D54 > 0) {
        func_80062984(0, 0x54, 0x54);
        D_800B7D54--;
    }
    D_800B7F18 = ((Opt8670 *)D_800B8670)->f208;
    changed = 0;
    up = D_800B7D78 & 0x1000000;
    down = D_800B7D78 & 0x800000;
    D_800B8200 = ((Opt8670 *)D_800B8670)->f20A;
    switch (D_800B7D54) {
    case 1:
        if (up && ((Opt8670 *)D_800B8670)->f212 == 1) {
            ((Opt8670 *)D_800B8670)->f212 = 0;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f212 == 0) {
            ((Opt8670 *)D_800B8670)->f212 = 1;
            changed = 1;
        }
        break;
    case 2:
        if (up && ((Opt8670 *)D_800B8670)->f214 == 0) {
            ((Opt8670 *)D_800B8670)->f214 = 1;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f214 == 1) {
            ((Opt8670 *)D_800B8670)->f214 = 0;
            changed = 1;
        }
        break;
    case 3:
        if (up && ((Opt8670 *)D_800B8670)->f215 == 0) {
            ((Opt8670 *)D_800B8670)->f215 = 1;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f215 == 1) {
            ((Opt8670 *)D_800B8670)->f215 = 0;
            changed = 1;
        }
        break;
    case 4:
        if (up && ((Opt8670 *)D_800B8670)->f211 == 1) {
            ((Opt8670 *)D_800B8670)->f211 = 0;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f211 == 0) {
            ((Opt8670 *)D_800B8670)->f211 = 1;
            changed = 1;
        }
        break;
    case 5:
        if (up && ((Opt8670 *)D_800B8670)->f213 == 1) {
            ((Opt8670 *)D_800B8670)->f213 = 0;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f213 == 0) {
            ((Opt8670 *)D_800B8670)->f213 = 1;
            changed = 1;
        }
        break;
    case 6:
        if (up && ((Opt8670 *)D_800B8670)->f210 == 0) {
            ((Opt8670 *)D_800B8670)->f210 = 1;
            changed = 1;
        } else if (down && ((Opt8670 *)D_800B8670)->f210 == 1) {
            ((Opt8670 *)D_800B8670)->f210 = 0;
            changed = 1;
        }
        break;
    }
    up = D_800B81E4 & 0x1000000;
    down = D_800B81E4 & 0x800000;
    switch (D_800B7D54) {
    case 7:
        if (up) {
            if (D_800B7F18 < 0x3FFF) {
                D_800B7F18 += 0x200;
                changed = 1;
            }
            if (D_800B7F18 >= 0x4000) {
                D_800B7F18 = 0x3FFF;
            }
        } else if (down) {
            if (D_800B7F18 > 0) {
                D_800B7F18 -= 0x200;
                changed = 1;
            }
            if (D_800B7F18 < 0) {
                D_800B7F18 = 0;
            }
        }
        break;
    case 8:
        if (up) {
            if (D_800B8200 < 0x7FFF) {
                D_800B8200 += 0x400;
            }
            if (D_800B8200 > 0x7FFF) {
                D_800B8200 = 0x7FFF;
            }
            func_80062664(1);
        } else if (down) {
            if (D_800B8200 > 0) {
                D_800B8200 -= 0x400;
            }
            if (D_800B8200 < 0) {
                D_800B8200 = 0;
            }
            func_80062664(1);
        }
        break;
    }
    if (changed == 1) {
        func_80062984(0xB, 0x54, 0x54);
    }
    ((Sys71A8 *)D_800B71A8)->f49 = ((Opt8670 *)D_800B8670)->f215;
    ((Sys71A8 *)D_800B71A8)->f48 = ((Opt8670 *)D_800B8670)->f214;
    if (((Opt8670 *)D_800B8670)->f212 == 1) {
        ((Sys71A8 *)D_800B71A8)->f4C |= 0x100;
    } else {
        ((Sys71A8 *)D_800B71A8)->f4C &= ~0x100;
    }
    if (((Opt8670 *)D_800B8670)->f211 == 1) {
        ((Sys71A8 *)D_800B71A8)->f4C |= 0x200;
    } else {
        ((Sys71A8 *)D_800B71A8)->f4C &= ~0x200;
    }
    if (((Opt8670 *)D_800B8670)->f213 == 1) {
        ((Sys71A8 *)D_800B71A8)->f4C |= 0x800;
    } else {
        ((Sys71A8 *)D_800B71A8)->f4C &= ~0x800;
    }
    D_800B8554 = ((Opt8670 *)D_800B8670)->f210;
    func_80068B4C(D_800B8554);
    D_800B83A8 = 1;
    D_800B80CC = 1;
    ((Opt8670 *)D_800B8670)->f20C = ((Sys71A8 *)D_800B71A8)->f4C;
    D_800B83AC = 7;
    ((Opt8670 *)D_800B8670)->f208 = D_800B7F18;
    ((Opt8670 *)D_800B8670)->f20A = D_800B8200;
    if (D_800B7D54 == 0) {
        D_800B83AC = 0;
    }
    func_80080428((int)D_800B73E0, 0x20, 0x20);
    func_800796E4(1, ((Opt8670 *)D_800B8670)->f212, 1, 0x40, (int)D_800B7464, (int)D_800B7460);
    func_800796E4(3, ((Opt8670 *)D_800B8670)->f215, 0, 0x80, (int)D_800B7490, (int)D_800B7498);
    func_800796E4(2, ((Opt8670 *)D_800B8670)->f214, 0, 0x60, (int)D_800B74A0, (int)D_800B74A8);
    func_800796E4(4, ((Opt8670 *)D_800B8670)->f211, 1, 0xA0, (int)D_800B7464, (int)D_800B7460);
    func_800796E4(5, ((Opt8670 *)D_800B8670)->f213, 1, 0xC0, (int)D_80019E68, (int)D_800B74B0);
    func_800796E4(6, ((Opt8670 *)D_800B8670)->f210, 0, 0x100, (int)D_800B74B4, (int)D_800B74BC);
    func_80079848(7, D_800B7F18 >> 7, 0x128);
    func_80079848(8, D_800B8200 >> 8, 0x150);
    if (D_800B7D54 == 8 && func_8006903C() == -1) {
        func_80068DD4(0, 0xB40, 0x400);
        func_80068DD4(1, 0, 3);
    }
}
