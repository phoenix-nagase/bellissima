#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: other units reach D_800B83E8 as a scalar with $gp; this
   one indexes it with lui and reads element 0 with $gp. */
/* ALIAS: the common D_800B83E8, read through $gp as a scalar */
unsigned char b83e8 __asm__("D_800B83E8");
/* ALIAS: D_800B83E8 indexed; as D_800B83E8+0 maspsx does not take an indexed
   access of this file's small common for a $gp one and put a nop before it */
extern unsigned char D_800B83E8[] __asm__("D_800B83E8+0");

/* Declared per unit: 5BD60.c reaches D_800BD1FC and D_800BD200 as scalars
   with lui at each access (extern there, not a common), this unit as arrays. */
extern int D_800BD1FC[];
extern int D_800BD200[];

/* FAKE(block): state change for func_80087D18.  The do-while(0) doubles the weight of
 * arg's references, which orders the saved registers as in the original. */
#define NEXT_STATE(n) do { D_800B8100 = 0; D_800B8198 = (n); arg = 0; } while (0)
#define OT(i) (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + (i))

void func_80083530(void)
{
    if (D_800B8620 == 1) {
        func_80083090();
    }

    switch (D_800B7DEC) {
    case 1:
        func_800839F0();
        break;
    case 2:
        func_80083DA0();
        break;
    case 3:
        func_80084F30();
        break;
    case 4:
        func_80087A08();
        break;
    case 5:
        func_800840A8();
        return;
    case 6:
        func_8008537C();
        return;
    case 7:
        func_80087CCC();
        return;
    }

    func_8008977C();

    if (D_800B7D78 & 0x1000000) {
        if (D_800B8511 < 3 && D_800B7DEC < 5) {
            D_800B8511 = D_800B8511 + 1;
            D_800B865C = 1;
            D_800B8570 = 0;
            D_800B7DEC = D_800B8511 + 1;
            D_800B7D68 |= 1;
        }
    } else if (D_800B7D78 & 0x800000) {
        if (D_800B8511 != 0 && D_800B7DEC < 5) {
            D_800B8511 = D_800B8511 - 1;
            D_800B865C = 1;
            D_800B8570 = 0;
            D_800B7DEC = D_800B8511 + 1;
            D_800B7D68 |= 1;
        }
    }

    if (*(unsigned char *)(D_800B7CA0 + 7) == 0) {
        func_8008342C();
    }

    func_800836D4();
    func_80080C38(D_800B7CA0);
}

void func_800836D4(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (i == D_800B8511) {
            *(char *)(i * 0x2C + D_800B8594 + 1) = 1;
        } else {
            *(char *)(i * 0x2C + D_800B8594 + 1) = 0;
        }
        if (*(unsigned char *)(D_800B8594 + 0x86) == 1 && *(short *)(i * 0x2C + D_800B8594 + 0x14) < 0) {
            *(short *)(i * 0x2C + D_800B8594 + 0x14) = 2;
        }
    }
}

void func_8008375C(void)
{
    int i;
    int a1v;
    int w1;
    int y1;
    int v1;
    int p1;
    int a2v;
    int w2;
    int y2;
    int v2;
    int p2;
    int off;

    i = 0;
    a1v = 0xF;
    w1 = 0x1E0;
    y1 = 0xA;
    off = 0;

    for (; i < 17; i++) {
        ((u8 *)(off + D_800B81CC))[4] = 0;
        ((u8 *)(off + D_800B81CC))[5] = 0;
        ((u8 *)(off + D_800B81CC))[6] = a1v;
        ((u8 *)(off + D_800B81CC))[7] = 0;

        v1 = y1;
        y1 = y1 + 20;
        p1 = D_800B81CC;

        *(s16 *)(off + p1 + 0x1C) = v1;
        *(s16 *)(off + p1 + 0x08) = v1;
        *(s16 *)(off + p1 + 0x14) = v1;
        *(s16 *)(off + p1 + 0x1E) = 0;
        *(s16 *)(off + p1 + 0x0A) = 0;
        *(s16 *)(off + p1 + 0x16) = 0;
        *(s16 *)(off + p1 + 0x20) = v1;
        *(s16 *)(off + p1 + 0x0C) = v1;
        *(s16 *)(off + p1 + 0x18) = v1;
        *(s16 *)(off + p1 + 0x22) = 0;
        *(s16 *)(off + p1 + 0x0E) = 0;
        *(s16 *)(off + p1 + 0x1A) = w1;
        *(s16 *)(off + p1 + 0x10) = 0;

        off += 0x24;
    }

    i = 0;
    a2v = 0xF;
    w2 = 0x140;
    off = 0x264;
    y2 = 0x14;

    for (; i < 17; i++) {
        ((u8 *)(off + D_800B81CC))[4] = 0;
        ((u8 *)(off + D_800B81CC))[5] = 0;
        ((u8 *)(off + D_800B81CC))[6] = a2v;
        ((u8 *)(off + D_800B81CC))[7] = 0;

        v2 = y2;
        y2 = y2 + 40;
        p2 = D_800B81CC;

        *(s16 *)(off + p2 + 0x1C) = 0;
        *(s16 *)(off + p2 + 0x08) = 0;
        *(s16 *)(off + p2 + 0x14) = 0;
        *(s16 *)(off + p2 + 0x1E) = v2;
        *(s16 *)(off + p2 + 0x0A) = v2;
        *(s16 *)(off + p2 + 0x16) = v2;
        *(s16 *)(off + p2 + 0x20) = 0;
        *(s16 *)(off + p2 + 0x0C) = 0;
        *(s16 *)(off + p2 + 0x22) = v2;
        *(s16 *)(off + p2 + 0x0E) = v2;
        *(s16 *)(off + p2 + 0x1A) = v2;
        *(s16 *)(off + p2 + 0x18) = w2;
        *(s16 *)(off + p2 + 0x10) = 0;

        off += 0x24;
    }

    *(s16 *)(p2 + 0x10) = 1;
    *(s16 *)(p2 + 0x274) = 1;
}

/* For each of the 0x22 records at D_800B81CC: when field 0x10 is 4 (except
   record 0x10) set field 0x10 of the next record to 1, count byte 6 down to 3,
   and update the record with func_80082564. */
void func_800838AC(void) {
    int i;

    for (i = 0; i < 0x22; i++) {
        if (*(s16 *)(i * 0x24 + D_800B81CC + 0x10) == 4 && i != 0x10) {
            *(s16 *)(i * 0x24 + D_800B81CC + 0x34) = 1;
        }
        if (((u8 *)(i * 0x24 + D_800B81CC))[6] >= 4) {
            ((u8 *)(i * 0x24 + D_800B81CC))[6]--;
        }
        func_80082564(D_800B81CC + i * 0x24);
    }
}

void func_80083944(void) {
    D_800B865C = 0;
    D_800B7FAC = D_800B83E8[D_800B7CD8];
    func_80089664();
    func_80089E04(D_800B83E8[D_800B7CD8]);
    *(B21C *)(D_800B71A8 + 0x27D0) = *(B21C *)(D_800B71A8 + 0xC14);
}

void func_800839F0(void)
{
    int i;
    int off;
    int tmp;

    if (D_800B865C == 1) {
        func_80083944();
    }

    for (i = 4; i < 6; i++) {
        off = i * 0x2C;
        if (i == D_800B7CD8 + 4) {
            *(char *)(off + D_800B8594 + 1) = 2;
        } else {
            *(char *)(off + D_800B8594 + 1) = 0;
        }
        if (*(u8 *)(D_800B8594 + 0xDE) == 1) {
            if (*(short *)(off + D_800B8594 + 0x14) < 0) {
                *(short *)(off + D_800B8594 + 0x14) = 0;
            }
        }
    }

    if (D_800B7E48 == 0) {
        func_80089C6C();
        D_800B7EFC = D_800B8040[D_800B7CD8];
        if (D_800B7D78 & 0x4000000) {
            D_800B8620 = 1;
            D_800B7EBC = 1;
            D_800B7D68 |= 2;
        } else if (D_800B7D78 & 0x2000000) {
            func_8008B604();
            tmp = *(int *)(D_800B7EFC + 0xC28);
            D_800B8620 = 1;
            if (tmp == 0) {
                D_800B7EBC = 3;
            } else {
                if (*(u8 *)((char *)D_800B863C + 0x5A) == 0) {
                    D_800B7EBC = 2;
                } else if (*(u8 *)((char *)D_800B863C + 0x5B) != 0) {
                    D_800B7EBC = 3;
                } else {
                    D_800B7EBC = 2;
                }
            }
            D_800B7D68 |= 2;
        }
    }

    D_800B8100 = D_800B7CCC + 4;
}

/* Moves the cursor of entries 4-5 on button bits and refreshes their state. */
void func_80083B84(void) {
    int i;
    if (D_800B8521 != 0 && (D_800B7D78 & 0x200000)) {
        D_800B8521 = D_800B8521 - 1;
        D_800B7D68 |= 1;
    } else if (D_800B8521 < D_800B8510 - 1 && (D_800B7D78 & 0x400000)) {
        D_800B8521 = D_800B8521 + 1;
        D_800B7D68 |= 1;
    }
    for (i = 4; i < 6; i++) {
        if (i == D_800B8521 + 4) {
            EN(i)->c1 = 2;
        } else {
            EN(i)->c1 = 0;
        }
        if (*(unsigned char *)(D_800B8594 + 0xDE) == 1 && EN(i)->s14 < 0) {
            EN(i)->s14 = 0;
        }
    }
}

void func_80083C7C(void) { D_800B865C = 0; D_800B8510 = 2; if (D_800B8570 == 0) D_800B8521 = 0; else D_800B8521 = 1; func_80083CC4(); }

/* Set up records 4 and 5 of D_800B8594 (state 3, positions, sizes and flags)
   and point them at D_800B7534 and D_800B752C. */
void func_80083CC4(void) {
    E *p;
    E *q;
    int i;

    for (i = 4; i < 6; i++) {
        EN(i)->c2 = 3;
        p = EN(i);
        p->s20 = 0x5A;
        p->s4 = 0x5A;
        p->s22 = 0x28;
        p->s6 = 0x28;
        p->s8 = 0x3C;
        p->s24 = 0x3C;
        p->sA = 0x28;
        p->s26 = 0x28;
        p->s18 = 0x5A;
        p->s1C = 0x3C;
        p->s1E = 0x28;
        p->sC = 0;
        p->sE = 7;
        p->c11 = 0xC;
        p->c10 = 0xC;
        EN(i)->c13 = 0;
        q = EN(i);
        q->c3 = 10;
        q->s14 = 0;
        q->s16 = 0;
    }
    EN(4)->s1A_ = 0x64;
    EN(5)->s1A_ = 0xA0;
    EN(4)->w28 = (int)D_800B7534;
    EN(5)->w28 = (int)D_800B752C;
}

void func_80083DA0(void) {
    if (D_800B865C == 1) {
        func_80083C7C();
    }
    D_800B8100 = 6;
    func_80083B84();
    if (D_800B7D78 & 0x6000000) {
        D_800B8094 = 1;
        D_800B7DEC = 5;
        D_800B7D68 |= 2;
    }
}

/* Stores `mode` (5 or 6 into D_800B8084 by whether it is zero), runs
   func_80083F50 and func_80084644, then sets the two view vectors at
   D_800BD1F8 and their copies and step values at D_800BC5A8. */
void func_80083E0C(int mode)
{
    int v;
    int k;

    D_800B8570 = mode;
    v = 5;
    if (mode == 0)
        v = 6;
    D_800B8084 = v;
    D_800B7BD8 = 0;
    D_800B814C = 0;
    func_80083F50();
    func_80084644();

    D_800BD1F8[0] = 400;
    D_800BD1F8[1] = -400;
    D_800BD1F8[2] = 800;
    D_800BD1F8[4] = 0;
    D_800BD1F8[5] = -100;
    D_800BD1F8[6] = 100;

    do { D_800BC5A8 = *(V16 *)D_800BD1F8; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
    D_800BC5CC = *(V16 *)D_800BD208;

    D_800B86E8 = -1;
    D_800B8268 = -1;
    D_800BC5BC = -800;
    D_800BC5C0 = 1600;

    k = 384;
    D_800B7ED8 = 0;
    D_800B83E4 = 0;
    D_800B82A0 = 0;
    do { D_800BC5B8[0] = 800; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
    D_800BC5DC[0] = 0;
    D_800BC5E0[0] = -100;
    D_800BC5E4[0] = 100;
    D_800B819C = k;
    D_800B81A0 = k;
}

void func_80083F50(void) {
    int i;
    int n;
    int count;

    i = 0;
    D_800B838C = 0;
    D_800B86E4 = -1;
    for (; i < 0x10; i++) {
        D_800BC0C0[i] = 0;
        D_800BC780[i] = 0;
    }

    if (D_800B8570 == 1) {
        unsigned char *p;

        i = 0;
        n = 0;

        for (;;) {
            p = (unsigned char *)D_800B863C + i;
            if (p[0x30] != 0) {
                D_800B838C = D_800B838C + 1;
                D_800BC780[n] = i;
                D_800BC0C0[n] = 1;
                n++;
            }
            i++;
            if (i >= 0x10)
                break;
        }
    } else {
        unsigned char *p;

        i = 0;
        n = 0;

        for (; i < 0x10; i++) {
            p = (unsigned char *)D_800B863C + i;
            if (p[0x30] == 0 && p[0x20] != 0) {
                D_800B838C = D_800B838C + 1;
                D_800BC780[n] = i;
                D_800BC0C0[n] = 1;
                n++;
            }
        }
    }

    count = D_800B838C;
    D_800B872C = count;
    if (count == 0)
        D_800B872C = -1;

    func_80083368();
}

/* Score panel step: prints the total, the change and the new total, one of
 * two closing strings, then updates the record bytes at D_800B863C + idx
 * from the D_800B7D78 bits. Declared int: retail keeps v0 live at its end. */
/* PROTO: declared int although it returns no value; retail keeps v0 live at its end */
int func_800840A8(void)
{
    char buf[16];
    int score;
    int idx;
    unsigned char *e;

    if (D_800B8094 == 1) {
        func_80083E0C((unsigned char)D_800B8521);
        D_800B8094 = 0;
    }
    func_800847C0();
    ((void (*)(int, int))func_800849CC)(D_800B814C, 0);
    if (D_800B872C < 0) {
        score = 0;
    } else if (D_800B8570 == 1 && D_800B872C == D_800B8570) {
        score = 0;
    } else if (D_800BC0C0[D_800B814C] == 1) {
        score = ((int *)D_800B7FBC)[(unsigned char)D_800B837C[D_800BC780[D_800B814C]]];
        if (D_800B8570 == D_800BC0C0[D_800B814C])
            score = score * 10;
        else
            score = -(score * 20);
    } else {
        score = 0;
    }
    if (D_800B7BD8 == 1)
        func_80088B50(3);
    func_80080C38(D_800B7CA0);
    func_80098258(0);
    if (D_800B7CA0[7] == 0) {
    D_800B80CC = 0;
    D_800B83A8 = 4;
    func_80082FF4(D_800B863C[2], buf, 9);
    func_80080428((int)buf, 0xF0, 0x78);
    func_80082FF4(score, buf, 9);
    if (score < 0) {
        D_800B83AC = 5;
    } else {
        if (score > 0)
            buf[0] = '+';
        D_800B83AC = 0;
    }
    func_80080428((int)buf, 0xF0, 0x8C);
    score += D_800B863C[2];
    if (score > 0x989676) {
        D_800B83AC = 4;
        score = 0x989676;
    } else if (score < 0) {
        D_800B83AC = 5;
    } else {
        D_800B83AC = 0;
    }
    func_80082FF4(score, buf, 9);
    func_80080428((int)buf, 0xF0, 0xC0);
    D_800B83AC = 0;
    D_800B83A8 = 0;
    D_800B80CC = 1;
    if (score <= 0 || D_800BC0C0[D_800B814C] == 0
        || (D_800B8570 == 1 && D_800B872C == D_800B8570)
        || D_800B872C < 0) {
        func_800815A0((Tile16 *)D_800B7CA0, 1, 4);
        D_800B83AC = -0x178;
        func_80080428((int)D_800B753C, 0xFE, 0xA6);
        if (D_800B7D78 & 0x6000000)
            D_800B7D68 |= 0x10;
    } else {
        func_800815A0((Tile16 *)D_800B7CA0, 1, 0);
        D_800B83AC = -0x175;
        func_80080428((int)D_800B7540, 0xFC, 0xA6);
    }
    D_800B83A8 = 1;
    } else {
        D_800B83A8 = 1;
        return;
    }
    if (D_800B7D78 & 0x6000000) {
        idx = D_800BC780[D_800B814C];
        if (D_800B8570 == 1) {
            e = (unsigned char *)D_800B863C + idx;
            if (e[0x30] == 1 && D_800BC0C0[D_800B814C] == 1 && D_800B872C >= 2) {
                D_800B7D68 |= 2;
                if (D_800B7BD8 != 0) {
                    e[0x30] = 0;
                    D_800B863C[2] += ((int *)D_800B7FBC)[(unsigned char)D_800B837C[idx]] * 10;
                    if (D_800B863C[2] > 0x989676)
                        D_800B863C[2] = 0x989676;
                    D_800BC0C0[D_800B814C] = 0;
                    D_800B7BD8 = 0;
                    D_800B872C--;
                } else {
                    D_800B7BD8 = 1;
                }
            } else {
                D_800B7D68 |= 0x10;
            }
        } else {
            e = (unsigned char *)D_800B863C + idx;
            if (e[0x30] == 0 && e[0x20] == 1 && D_800BC0C0[D_800B814C] == e[0x20]) {
                if (score >= 0) {
                    D_800B7D68 |= 2;
                    if (D_800B7BD8 == 0) {
                        D_800B7BD8 = 1;
                    } else {
                        e[0x30] = 1;
                        D_800B863C[2] -= ((int *)D_800B7FBC)[(unsigned char)D_800B837C[idx]] * 20;
                        {
                            unsigned char *e2 = (unsigned char *)D_800B863C + idx;
                            if (e2[0x40] == 0xFF)
                                e2[0x40] = 0;
                        }
                        if (((short *)((char *)D_800B8670 + 0x1D0))[(unsigned char)D_800B837C[idx]] < 0)
                            ((short *)((char *)D_800B8670 + 0x1D0))[(unsigned char)D_800B837C[idx]] = 0;
                        ((short *)D_800B863C)[0x28] = idx;
                        D_800BC0C0[D_800B814C] = 0;
                        D_800B7BD8 = 0;
                        D_800B872C--;
                    }
                }
            } else {
                D_800B7D68 |= 0x10;
            }
        }
    }
    if (D_800B7D78 & 0x1800000)
        D_800B7BD8 = 0;
    if (D_800B7D78 & 0x8000000) {
        D_800B7D68 |= 4;
        if (D_800B7BD8 == 1) {
            D_800B7BD8 = 0;
        } else {
            D_800B7DEC = 2;
            func_8008958C();
        }
    }
}

/* Sets up the D_800B838C 0x2C-byte menu entries at D_800B8594: spaced 100
   apart around entry D_800B814C, entry 4 taking its position from entry 0
   and the others from entry 0's x and their own fields, with the fixed
   fields and the table pointer of each. */
void func_80084644(void)
{
    int i;
    int j;

    D_800B80F0 = 4;
    j = 0;
    for (i = 0; i < D_800B838C; i++) {
        *(char *)(i * 0x2C + D_800B8594 + 2) = 4;
        {
            E *d = EN(i);
            d->s18 = (i - D_800B814C) * 100 + 120;
            d->s1A_ = 0x28;
            d->s1C = 0x50;
            d->s1E = 0x28;
            if (i == 4) {
                E *s = EN(j);
                E *e = (E *)D_800B8594 + 4;
                e->s20 = e->s4 = s->s4;
                e->s22 = e->s6 = s->s6;
                e->s24 = e->s8 = s->s8;
                e->s26 = e->sA = s->sA;
            } else {
                E *s = (E *)D_800B8594;
                d->s20 = d->s4 = s->s18;
                d->s22 = d->s6 = d->s1A_;
                d->s24 = d->s8 = d->s1C;
                d->s26 = d->sA = d->s1E;
            }
        }
        {
            E *e = EN(i);
            e->c11 = 0xC;
            e->c10 = 0xC;
            e->sC = 0;
            e->sE = 7;
        }
        *(char *)(i * 0x2C + D_800B8594 + 0x13) = 0;
        {
            E *e = EN(i);
            e->s14 = 1;
            e->s16 = 0;
            e->w28 = ((int *)D_800B8388)[((unsigned char *)D_800B837C)[D_800BC780[i]]];
        }
    }
}

void func_800847C0(void)
{
    int moved;
    int i;

    moved = 0;
    if (D_800B814C < D_800B838C - 1 && (D_800B7D78 & 0x1000000)) {
        D_800B814C++;
        D_800B7D68 |= 1;
        moved = 1;
    } else if (D_800B814C > 0 && (D_800B7D78 & 0x800000)) {
        D_800B814C--;
        D_800B7D68 |= 1;
        moved = 1;
    }

    if (D_800B814C > 0 && ((Ent847 *)(char *)D_800B8594)[D_800B814C].f2 == 1)
        func_8009882C(1, 0xC, 0x60);

    if (D_800B814C < D_800B838C - 1 && ((Ent847 *)(char *)D_800B8594)[D_800B814C].f2 == 1)
        func_8009882C(0, 0x12C, 0x60);

    if (moved == 1) {
        for (i = 0; i < D_800B838C; i++) {
            ((Ent847 *)(char *)D_800B8594)[i].f2 = 3;
            ((Ent847 *)(char *)D_800B8594)[i].f18 = (i - D_800B814C) * 100 + 120;
            ((Ent847 *)(char *)D_800B8594)[i].fC = 0;
            ((Ent847 *)(char *)D_800B8594)[i].f20 = ((Ent847 *)(char *)D_800B8594)[i].f4;
        }
    }

    for (i = 0; i < D_800B838C; i++) {
        if (i == D_800B814C)
            ((Ent847 *)(char *)D_800B8594)[i].f1 = 2;
        else
            ((Ent847 *)(char *)D_800B8594)[i].f1 = 0;
    }

    D_800B8100 = D_800B838C;
}

/* Draws entry `id` of a row of models spaced 3000 units apart: on a change of entry sets up a 16-step move of the two view vectors towards it, advances that move, then draws the model nearest the view position with its own matrix. */
void func_800849CC(int id)
{
    int t;
    int step;
    int *p;
    int *base;
    S1 *s;
    S32 copy;
    int pad[12]; /* FAKE(pad): frame size */
    int pt[4];
    VecI out1;
    VecI out2;

    if (id != D_800B86E4) {
        D_800BC5A8 = *(V16 *)D_800BD1F8;
        D_800BC5CC = *(V16 *)D_800BD208;

        t = -id * 3000;
        D_800B83E4 = 0;
        D_800B82A0 = 0;
        D_800B86E4 = id;
        D_800BC5DC[0] = t;
        D_800BC5E0[0] = -100;
        D_800BC5E4[0] = 100;
        D_800BC5B8[0] = t + 800;
        D_800BC5BC = -800;
        D_800BC5C0 = 1600;
        D_800B819C = 0x180;
        D_800B81A0 = 0x180;
    }

    if (D_800B82A0 < 0x60)
        step = 0x10;

    if (step >= D_800B83E4) {
        p = (int *)&D_800BC5CC;
        out1 = func_800943D0((VecI *)p, (VecI *)(p + 4), D_800B83E4, step);
        *(V16 *)D_800BD208 = *(V16 *)&out1;
        out2 = func_800943D0((VecI *)(p - 9), (VecI *)(p - 5), D_800B83E4, step);
        D_800B8068 = ((D_800B81A0 - D_800B819C) * D_800B83E4) / step + D_800B819C;
        D_800B83E4 = D_800B83E4 + 1;
        *(V16 *)D_800BD1F8 = *(V16 *)&out2;
    }

    base = D_800BD208;
    id = (0x5DC - base[0]) / 3000;
    D_800B82A0 = D_800B82A0 + 1;
    func_800A3DD4(D_800B8068);
    SetGeomOffset(0xA0, 0x12C);
    s = (S1 *)(base - 12);
    func_80093F08((S32 *)s, (int)(base - 4));
    copy = *(S32 *)(base - 12);
    pt[0] = base[-4] + id * 3000;
    pt[1] = D_800BD1FC[0];
    pt[2] = D_800BD200[0];
    func_80093E8C((int *)s, pt);
    SetTransMatrix(s);
    SetRotMatrix(&copy);

    if (D_800B86E8 != id) {
        func_80090910(D_800BC780[id], id);
        D_800B86E8 = id;
    }

    if (D_800B872C < 0) {
        func_80090660();
        func_800908C0();
    } else {
        if (D_800BC0C0[id] == 1) {
            func_80090660();
            func_800908C0();
            func_80091CA0(D_800BC780[id], id, 0);
            func_80091CA0(D_800BC780[id] + 0x10, id, 0);
            func_80091CA0(D_800BC780[id] + 0x20, id, 0);
        } else {
            func_800915A0(D_800B8164[2]);
            func_80091F3C(D_800BC780[id], id, 0);
        }
        func_80090D58(D_800BC780[id]);
    }

    SetRotMatrix(&D_800BD1D8);
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);
}

void func_80084E04(void) { D_800B865C = 0; if (D_800B8204 == 1) { D_800B8521 = 1; D_800B8204 = 0; } else { D_800B8521 = 0; } D_800B8510 = 2; func_80084E54(); }

/* Sets up menu entries 4 and 5 of the 0x2C-byte records at D_800B8594 and
   the two table pointers of the record. */
void func_80084E54(void)
{
    int i;

    for (i = 4; i < 6; i++) {
        *(char *)(i * 0x2C + D_800B8594 + 2) = 3;
        {
            E *d = EN(i);
            d->s4 = d->s20 = 0xA0;
            d->s6 = d->s22 = 0x28;
            d->s24 = d->s8 = 0x3C;
            d->s26 = d->sA = 0x28;
            d->s18 = 0xA0;
            d->s1C = 0x6C;
            d->s1E = 0x28;
            d->c10 = d->c11 = 0xC;
            d->sC = 0;
            d->sE = 7;
        }
        *(char *)(i * 0x2C + D_800B8594 + 0x13) = 0;
        {
            E *e = EN(i);
            e->c3 = 0xA;
            e->s14 = 0;
            e->s16 = 0;
        }
    }
    *(short *)(D_800B8594 + 0xCA) = 0x64;
    *(short *)(D_800B8594 + 0xF6) = 0xA0;
    *(char **)(D_800B8594 + 0xD8) = D_800AEFC4;
    *(char **)(D_800B8594 + 0x104) = D_800AEFD4;
}

void func_80084F30(void) {
    if (D_800B865C == 1) {
        func_80084E04();
    }
    func_80083B84();
    D_800B8100 = 6;
    if (D_800B7D78 & 0x6000000) {
        func_80084FA0(D_800B8521);
        D_800B7DEC = 6;
        D_800B7D68 |= 2;
    }
}

/* Enters state 7 or 9 by a, records the matching value in D_800B8490 and
   starts the screen. */
void func_80084FA0(int a) {
    D_800B8204 = a;
    if (a == 0) {
        D_800B8084 = 7;
        D_800B8490 = func_8009D060(D_800B863C[3]);
    } else {
        D_800B8084 = 9;
        D_800B8490 = D_800B8670[0x6D];
    }
    D_800B8028 = 0;
    D_800B8458 = 0;
    D_800B7FB8 = 1;
    func_80085028();
    func_80085130(D_800B8521 + 4);
}

#define R ((R7CA0 *)D_800B7CA0)

/* Sets up the two 0x24-byte records at D_800B7CA0: type 7, the halfwords at
   8..0xE of the first copied to 0x1C..0x22 of each, then state and position
   of each (the second with 0x20 and 0x22 cleared). */
void func_80085028(void)
{
    int i;
    R7CA0 *r, *q;

    for (i = 0; i < 2; i++) {
        R[i].s0 = 7;
        R[i].s2 = 1;
        R[i].s10 = 0;
        R[i].s1C = R->s8;
        R[i].s1E = R->sA;
        R[i].s20 = R->sC;
        R[i].s22 = R->sE;
    }
    R->c7 = 3;
    r = R;
    r->s14 = 0x104;
    r->s16 = 0x50;
    r->s18 = 0x48;
    r[1].c7 = 1;
    q = R;
    /* FAKE(expr): a plain halfword store, not a member: it has to stay below the reload of
       D_800B7CA0 above it, which a member store does not */
    *(short *)((char *)r + 0x1A) = 0x6C;
    q[1].s14 = 0xA0;
    q[1].s16 = 0x118;
    q[1].s18 = 0x64;
    q[1].s20 = 0;
    q[1].s22 = 0;
    q[1].s1A = 0xC8;
}

void func_800850EC(void) { func_80085028(); D_800B7CA0[0x2B] = 1; *(short *)(D_800B7CA0 + 0x40) = 0x140; *(short *)(D_800B7CA0 + 0x42) = 0x1E0; *(short *)(D_800B7CA0 + 0x44) = 0; *(short *)(D_800B7CA0 + 0x46) = 0; }

/* Sets up the four 0x2C-byte menu entries at D_800B8594 (entry 0 takes its
   position from entry a0, the others from entry 0) and the fixed fields and
   tables of the rest of the record. */
void func_80085130(int a0)
{
    int i;
    int off;
    int t;
    int y;

    D_800B80F0 = 0;
    i = 0;
    t = a0 * 0x2C;
    y = 0x20;
    off = 0;

    for (; i < 4; i++, off += 0x2C, y += 0x40) {
        *(char *)(off + D_800B8594 + 2) = 3;
        if (i == 0) {
            E *d = (E *)D_800B8594;
            E *s = (E *)(t + D_800B8594);
            d->s4 = d->s20 = s->s4;
            d->s6 = d->s22 = s->s6;
            d->s8 = d->s24 = s->s8;
            d->sA = d->s26 = s->sA;
        } else {
            E *s = (E *)D_800B8594;
            E *d = (E *)(off + D_800B8594);
            d->s4 = d->s20 = s->s18;
            d->s6 = d->s22 = s->s1A_;
            d->s8 = d->s24 = s->s1C;
            d->sA = d->s26 = s->s1E;
        }
        {
            E *e = (E *)(off + D_800B8594);
            *((char *)e + 0x13) = 0;
            e->s18 = 0x10;
            e->s1C = 0x48;
            e->s1E = 0x28;
            e->sE = 7;
            e->s1A_ = y;
            e->sC = 0;
        }
        *(char *)(off + D_800B8594 + 0x10) = 6;
        *(char *)(off + D_800B8594 + 0x11) = 0xC;
        {
            E *e = (E *)(off + D_800B8594);
            *((char *)e + 3) = 0xA;
            e->s14 = 0;
            e->s16 = 0;
        }
    }

    *(char *)(D_800B8594 + 0xB2) = 0;
    *(char *)(D_800B8594 + 0xB1) = 1;
    {
        short *q = (short *)D_800B8594;
        q[0x68] = q[0x5A] = 0x140;
        q[0x64] = 0x70;
        q[0x69] = q[0x5B] = q[0x65] = 0x90;
        q[0x6A] = q[0x5C] = q[0x66] = 0xC0;
        *((char *)q + 0xC0) = 4;
        q[0x6B] = q[0x5D] = q[0x67] = 0x18;
        q[0x5E] = 0;
        q[0x5F] = 0;
        *(char *)(D_800B8594 + 0xC1) = 6;
    }
    {
        short *q = (short *)D_800B8594;
        q[0x62] = 1;
        *((char *)q + 0xC3) = 1;
        q[0x63] = 0;
        *(char *)(D_800B8594 + 0xC2) = 2;
    }
    ((int *)D_800B8594)[0x36] = ((int *)D_800B7D34)[D_800B8490];
    ((int *)D_800B8594)[0xA] = (int)D_800B7544;
    ((int *)D_800B8594)[0x15] = (int)D_800AEFE4;
    ((int *)D_800B8594)[0x20] = (int)D_800AEFF0;
    if (D_800B8204 == 0)
        ((int *)D_800B8594)[0x2B] = (int)D_800AEFFC;
    else
        ((int *)D_800B8594)[0x2B] = (int)D_800AF008;
}

void func_8008537C(void) {
    switch (D_800B8458) {
    case 0:
        func_80085438();
        func_80098258(0);
        break;
    case 1:
        func_800858FC();
        func_80098258(0);
        break;
    case 2:
        func_80086214();
        func_80098258(0);
        break;
    case 3:
        if (D_800B8204 == 0) {
            func_80086C70();
        } else {
            func_800870A4();
        }
        break;
    }
}

/* Menu page step: moves the index D_800B8028 (0..3) by bits 0x400000 and
   0x200000 of D_800B7D78 and marks that record of D_800B8594, queues a TILE
   and the page texts (two layouts by D_800B8204), then on bits 0x6000000 or
   0x8000000 sets flags and leaves through func_8008958C. */
void func_80085438(void)
{
    char buf[16];
    int i;
    unsigned char s1;
    int sel;
    TILE *t;

    s1 = 0;
    D_800B83A8 = 1;
    D_800B8100 = 5;
    if ((D_800B7D78 & 0x400000) && D_800B8028 < 3) {
        D_800B8028++;
        D_800B7D68 |= 1;
    } else if ((D_800B7D78 & 0x200000) && D_800B8028 > 0) {
        D_800B8028--;
        D_800B7D68 |= 1;
    }
    for (i = 0; i < D_800B8100 - 1; i++) {
        if (i == D_800B8028)
            *((char *)EN(i) + 1) = 2;
        else
            *((char *)EN(i) + 1) = 0;
    }
    if (*((unsigned char *)EN(3) + 2) == 1 && *((unsigned char *)EN(3) + 0x2E) == 0)
        *((unsigned char *)EN(3) + 0x2E) = 3;
    if (D_800B7CA0[7] == 0) {
        D_800B83A8 = 0;
        func_80080428(D_800AF014[D_800B8204], 0xE0, 0xCC);
        D_800B83A8 = 1;
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->x0 = 0xD8;
        t->y0 = 0xC4;
        t->w = 4;
        t->h = 0x16;
        t->tag.b0 = 0;
        t->tag.r0 = 0;
        t->tag.g0 = 0x80;
        t->tag.code &= 0xFD;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), t);
        D_800B83EC++;
        func_800815A0((Tile16 *)D_800B7CA0, 0, 5);
        D_800B83A8 = 0;
        D_800B80CC = 1;
        D_800B83AC = -0x174;
        if (D_800B8204 == 0) {
            D_800B83A8 = 0;
            func_80080428((int)D_800B7554, 0xF6, 0x22);
            func_800815A0((Tile16 *)D_800B7CA0, 1, 8);
            D_800B83AC = -0x177;
            func_80080428((int)D_800B755C, 0xF5, 0x56);
            D_800B83A8 = 0;
            D_800B83AC = 0;
            sel = *(unsigned char *)D_800B863C;
            if (sel == 0)
                func_80080428((int)D_800B7564, 0xF8, 0x3C);
            else if (sel == 1)
                func_80080428((int)D_800B756C, 0xF0, 0x3C);
            else if (sel == 2)
                func_80080428((int)D_800B7574, 0xF8, 0x3C);
            D_800B83A8 = 4;
            func_80082FF4(D_800B863C[2], buf, 0xC);
            D_800B80CC = 0;
            func_80080428((int)buf, 0xDC, 0x72);
        } else {
            D_800B83A8 = 0;
            func_80080428((int)D_8001A2CC, 0xEE, 0x22);
            func_800815A0((Tile16 *)D_800B7CA0, 1, 4);
            D_800B83AC = -0x178;
            func_80080428((int)D_8001A2D8, 0xE6, 0x56);
            D_800B83AC = 0;
            sel = D_800B8670[0x1C8 / 4];
            D_800B80CC = 0;
            D_800B83A8 = 4;
            func_80082FF4(sel, buf, 9);
            func_80080428((int)buf, 0xF4, 0x3C);
            func_80082FF4(D_800B8670[0x1CC / 4], buf, 9);
            func_80080428((int)buf, 0xF4, 0x72);
        }
    }
    if (D_800B7CA0[0x2B] == 0)
        func_8009CAEC(0xA0, 0x118, D_800B8490, 0x7D0);
    func_80080C38(D_800B7CA0);
    func_80080C38(D_800B7CA0 + 0x24);
    if (D_800B7D78 & 0x6000000) {
        D_800B7D68 |= 2;
        if (D_800B8028 == 0)
            s1 = 1;
        D_800B8458 = D_800B8028;
        D_800B7FB8 = 1;
    }
    if ((D_800B7D78 & 0x8000000) || s1 == 1) {
        D_800B7DEC = 3;
        D_800B7D68 |= 4;
        func_8008958C();
    }
    D_800B83A8 = 1;
}

void func_800858C4(void) { func_8009C11C(); if (D_800B8204) D_800B8084 = 10; else D_800B8084 = 8; }

void func_800858FC(void) {
    if (D_800B7FB8 == 1) {
        func_800858C4();
        D_800B7FB8 = 0;
    }
    D_800B83A8 = 2;
    func_8009C440();
    if (D_800B7D78 & 0xA000000) {
        D_800B7D68 |= 4;
        func_800878B8();
    }
}

/* Allocate the two buffers of 24 textured quads at D_800B8298 and set them up
   as 24x48 cells, eight to a row (tpage 0x18); the first sixteen take cluts
   0x7C50 up, the rest 0x7C90 up. */
void func_80085968(void)
{
    int i;
    int j;
    POLY_FT4 *p;
    short c;

    for (i = 0; i < 2; i++) {
        D_800B8298[i] = (POLY_FT4 *)func_8006452C(0x3C0);
        for (j = 0; j < 24; j++) {
            p = &D_800B8298[i][j];
            *(int *)p = 0x09000000;
            *(int *)&p->tag.r0 = 0x2C808080;
            p->tpage = 0x18;
            if (j < 16) {
                c = ((j * 16 + 0x100) >> 4) + 0x7C40;
                p->clut = c;
            } else {
                c = ((j * 16) >> 4) + 0x7C80;
                p->clut = c;
            }
            p->u0 = (j & 7) * 24;
            p->v0 = (j >> 3) * 48;
            p->u1 = (j & 7) * 24 + 24;
            p->v1 = (j >> 3) * 48;
            p->u2 = (j & 7) * 24;
            p->v2 = (j >> 3) * 48 + 48;
            p->u3 = (j & 7) * 24 + 24;
            p->v3 = (j >> 3) * 48 + 48;
        }
    }
}

void func_80085A6C(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        D_800B8310[j] = (POLY_F4 *)func_8006452C(0x1E0);
        for (i = 0; i < 20; i++) {
            SetPolyF4(D_800B8310[j] + i);
        }
    }
}

/* Draws a bar of width a2 at (0x68, a1) as two flat quads from D_800B8310:
   a 4-pixel strip above y, slanted at its right end, and a 6-pixel strip
   below at half brightness; the colour is computed from a2.
   The 0xFFFFFF mask is a variable set before the colour bytes: that is where
   retail loads it. */
void func_80085AF0(int a0, int a1, int a2)
{
    POLY_F4 *p;
    int r, g, b;
    int x0, x1;
    short y;
    u32 m; /* FAKE(var): the 0xFFFFFF mask is a variable set before the colour bytes, where retail loads it */

    if (a2 == 0)
        return;
    r = 0xA0 - a2;
    x0 = 0x68;
    x1 = a2 + 0x68;
    y = a1;

    p = D_800B8310[D_800B7E14] + D_800B8678;
    p->x0 = x0;
    p->y0 = a1 - 4;
    p->x1 = x1;
    p->y1 = a1 - 4;
    p->x2 = x0;
    p->y2 = y;
    p->x3 = x1;
    p->y3 = y;
    p->x1 -= 4;

    if (r < 0)
        r = 0;
    g = a2 * 2;
    if (g >= 0x100)
        g = 0xFF;
    b = 0xFF - a2;
    if (b < 0)
        b = 0;
    m = 0xFFFFFF;
    p->tag.r0 = r;
    r >>= 1;
    p->tag.g0 = g;
    g >>= 1;
    p->tag.b0 = b;
    b >>= 1;
    setaddr(p, getaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2) & m);
    setaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2, p);
    D_800B8678++;

    p = D_800B8310[D_800B7E14] + D_800B8678;
    p->x0 = x0;
    p->y0 = y;
    p->x1 = x1;
    p->y1 = y;
    p->x2 = x0;
    p->y2 = a1 + 6;
    p->x3 = x1;
    p->y3 = a1 + 6;
    p->tag.r0 = r;
    p->tag.g0 = g;
    p->tag.b0 = b;
    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2, p);
    D_800B8678++;
}

void func_80085CB8(void) { D_800B8514 = 0; D_800B7CF8 = 0; func_80085CF0(); func_80085F1C(); func_80085ED4(); }

/* Collects the valid entries (index, value) of the table selected by
 * D_800B8204, sorts them by value, largest first, and stores each value's
 * share of the total, scaled by 10000. */
void func_80085CF0(void)
{
    int sum;
    int count;
    int flag;
    int f2;
    int m;
    int n;
    int i;
    int j;
    int off;
    unsigned short u;
    short s;
    Ent85CF0 tmp;
    int pad[2]; /* FAKE(pad): frame size */
    char *tab;
    char *rec;

    sum = 0;
    count = 0;
    flag = D_800B8204;
    n = 0x18;
    if (flag == 0)
        n = 0x10;

    i = 0;
    if (n > 0) {
        f2 = flag;
        m = n;
        off = 0;
        tab = (char *)D_800B863C;
        rec = (char *)D_800B8670;
        do {
            if (f2 == 0) {
                u = *(unsigned char *)(tab + i + 0x40);
                if (u >= 0xFB)
                    continue;
            } else {
                s = *(short *)(rec + i * 2 + 0x1D0);
                u = *(unsigned short *)(rec + i * 2 + 0x1D0);
                if (s < 0)
                    continue;
            }
            sum += (short)u;
            *(short *)((char *)D_800BC000 + off) = i;
            *(short *)((char *)D_800BC000 + off + 2) = u;
            off += 8;
            count++;
        } while (++i < m);
    }

    if (sum == 0)
        sum = 1;

    D_800B8498 = count;

    for (i = 0; i < D_800B8498; i++) {
        for (j = i + 1; j < D_800B8498; j++) {
            if (D_800BC000[i].val < D_800BC000[j].val) {
                tmp = D_800BC000[i];
                D_800BC000[i] = D_800BC000[j];
                D_800BC000[j] = tmp;
            }
        }
    }

    n = D_800B8498;
    for (i = 0; i < n; i++) {
        D_800BC000[i].w = D_800BC000[i].val * 10000 / sum;
    }
}

void func_80085ED4(void) {
    char *p = D_800B7CA0;
    char *q;
    p[7] = 3;
    q = D_800B7CA0;
    *(short *)p = 7;
    *(short *)(q + 2) = 1;
    *(short *)(q + 0x10) = 0;
    *(short *)(q + 0x1C) = *(unsigned short *)(q + 8);
    *(short *)(q + 0x1E) = *(unsigned short *)(q + 0xA);
    *(short *)(q + 0x20) = *(unsigned short *)(q + 0xC);
    *(short *)(q + 0x22) = *(unsigned short *)(q + 0xE);
}

/* Sets up the D_800B8498 0x2C-byte menu entries at D_800B8594: the first
   nine in a column at y = 0x30 + 52 * i taking their position from entry 0,
   the rest at the same spacing with fixed size, alternating colour 0x18 and
   0xC, and the table pointer of each picked by D_800BC000[i] (through
   D_800B837C when D_800B8204 is 0). Entry 0 is selected. */
void func_80085F1C(void)
{
    int i;

    D_800B80F0 = -1;
    for (i = 0; i < D_800B8498; i++) {
        EN(i)->c2 = 5;
        EN(i)->c1 = 0;
        if (i < 9) {
            E *base = (E *)D_800B8594;
            E *p = (E *)(i * 0x2C + (int)base);
            p->s18 = 0x20;
            p->s1A_ = (i * 52 + 0x30);
            p->s1C = 0x48;
            p->s1E = 0x18;
            p->s4 = p->s20 = base->s18;
            p->s6 = p->s22 = base->s1A_;
            p->s8 = p->s24 = base->s1C;
            p->sA = p->s26 = base->s1E;
            p->s14 = 0;
        } else {
            unsigned short t = (i * 52 + 0x30);
            E *p = EN(i);
            p->s1A_ = t;
            p->s22 = t;
            p->s6 = t;
            p->s18 = 0x20;
            p->s20 = 0x20;
            p->s4 = 0x20;
            p->s1C = 0x48;
            p->s24 = 0x48;
            p->s8 = 0x48;
            p->s1E = 0x18;
            p->s26 = 0x18;
            p->sA = 0x18;
            p->s14 = 1;
        }
        {
            E *p = EN(i);
            p->sC = 0;
            p->sE = 7;
            p->c13 = 0;
        }
        if (i & 1)
            EN(i)->c10 = 0x18;
        else
            EN(i)->c10 = 0xC;
        EN(i)->c11 = 6;
        {
            E *p = EN(i);
            p->c3 = 0xA;
            p->s16 = 0;
        }
        if (D_800B8204 == 0)
            EN(i)->w28 = ((int *)D_800B8388)[((unsigned char *)D_800B837C)[D_800BC000[i].idx]];
        else
            EN(i)->w28 = ((int *)D_800B8388)[D_800BC000[i].idx];
    }
    EN(0)->c1 = 1;
    D_800B8100 = D_800B8498;
}

/* Lays the entries out as a scrolled list and marks entry a as selected. */
void func_80086114(int a) {
    int i, n, k;
    E *p;
    unsigned short x, y, z, w;
    if (D_800B8498 < 9) {
        k = 0;
    } else {
        n = D_800B8498 - 8;
        k = a;
        if (n < a) {
            k = n;
        }
    }
    D_800B80F0 = -1;
    for (i = 0; i < D_800B8498; i++) {
        EN(i)->c2 = 5;
        p = EN(i);
        x = p->s18;
        y = p->s1A_;
        z = p->s1C;
        w = p->s1E;
        p->s1A_ = (i - k) * 52 + 0x30;
        p->sC = 0;
        p->s14 = 1;
        p->s20 = x;
        p->s4 = x;
        p->s22 = y;
        p->s6 = y;
        p->s24 = z;
        p->s8 = z;
        p->s26 = w;
        p->sA = w;
        if (i == a) {
            p->c1 = 1;
        } else {
            p->c1 = 0;
        }
    }
    D_800B8100 = D_800B8498;
}

/* Draws the ranked entries of D_800BC000 (a bar and an icon each), prints
 * the selected entry's value and its share as a percentage, and steps the
 * selection (D_800B8514) on bits 0x400000 and 0x200000 of D_800B81E4. */
void func_80086214(void)
{
    char buf[16];
    int i;
    int y;
    int c;
    int t;
    int div;
    int k;
    int moved;
    POLY_FT4 *spr;

    if (D_800B7FB8 == 1) {
        func_80085CB8();
        D_800B7FB8 = 0;
    }
    div = D_800BC000[0].w / 100;
    D_800B8678 = 0;
    D_800B83A8 = 2;
    if (div == 0)
        div = 1;
    for (i = 0; i < D_800B8498; i++) {
        y = EN(i)->s6 + (short)*(unsigned short *)&EN(i)->sA / 2;
        if ((unsigned)y < 0x1E0) {
            c = D_800BC000[i].w / div;
            if (D_800B7CF8 < c)
                c = D_800B7CF8;
            func_80085AF0(i, y, c);
            t = (i & 1) * 12 + 0x10;
            if (D_800B8204 == 0)
                spr = &D_800B8298[D_800B7E14][(unsigned char)D_800B837C[D_800BC000[i].idx]];
            else
                spr = &D_800B8298[D_800B7E14][D_800BC000[i].idx];
            spr->x0 = t; spr->y0 = y - 0x18;
            spr->x1 = t + 0x18; spr->y1 = y - 0x18;
            spr->x2 = t; spr->y2 = y + 0x18;
            spr->x3 = t + 0x18; spr->y3 = y + 0x18;
            addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), spr);
        }
    }
    if (D_800B7CA0[7] == 0) {
        func_800815A0((Tile16 *)D_800B7CA0, 0, 5);
        func_800815A0((Tile16 *)D_800B7CA0, 1, 8);
        D_800B83AC = -0x174;
        D_800B83A8 = 0;
        D_800B80CC = 1;
        func_80080428((int)D_8001A2E8, 0xE3, 0x22);
        D_800B83AC = -0x177;
        func_80080428((int)D_800B757C, 0xFC, 0x56);
        D_800B83AC = 0;
        D_800B80CC = 0;
        D_800B83A8 = 4;
        func_80082FF4(D_800BC000[D_800B8514].val, buf, 8);
        func_80080428((int)buf, 0xE8, 0x3C);
        func_80082FF4(D_800BC000[D_800B8514].w, buf, 8);
        for (k = 0; k < 5; k++)
            buf[k] = buf[k + 1];
        buf[4] = '.';
        buf[7] = '%';
        buf[8] = 0;
        for (k = 3; k < 7; k++)
            if (buf[k] == ' ')
                buf[k] = '0';
        func_80080428((int)buf, 0xE8, 0x72);
        D_800B83A8 = 2;
    }
    if (EN(D_800B8514)->c2 == 1) {
        moved = 0;
        if (D_800B81E4 & 0x400000) {
            if (D_800B8514 < D_800B8498 - 1) {
                moved = 1;
                D_800B8514 = D_800B8514 + 1;
                D_800B7D68 |= 1;
            }
        } else if (D_800B81E4 & 0x200000) {
            if (D_800B8514 > 0) {
                moved = 1;
                D_800B8514 = D_800B8514 - 1;
                D_800B7D68 |= 1;
            }
        }
        if (moved == 1)
            func_80086114(D_800B8514);
    }
    if (EN(D_800B8498 - 1)->c2 == 1 || D_800B7CF8 > 0)
        D_800B7CF8++;
    func_80080C38(D_800B7CA0);
    if (D_800B7D78 & 0xA000000) {
        D_800B7D68 |= 4;
        func_800878B8();
    }
}

int func_80086700(void) {
    int i;
    D_800B7DA0 = 0;
    for (i = 0; i < 0x15; i++) {
        if (*((unsigned char *)D_800B863C + i + 0x5C) != 0xFF) {
            D_800B7DA0 = i;
            break;
        }
    }
    if (i == 0x15) {
        D_800B7D68 |= 0x10;
        D_800B8458 = 0;
        return -1;
    }
    D_800B8300 = *((unsigned char *)D_800B863C + D_800B7DA0 + 0x5C);
    func_800867B8();
    func_8008682C();
    func_80089E04(D_800B8300);
    return 0;
}

/* Sets up the first record at D_800B7CA0: type 6, enabled, and copies the
   halfwords at 8..0xE (with 0xA and 0xC cleared) to 0x1C..0x22. */
void func_800867B8(void)
{
    char *p;
    unsigned short *q;

    p = D_800B7CA0;
    *(short *)p = 6;
    p[7] = 1;
    q = (unsigned short *)D_800B7CA0;
    q[5] = 0;
    q[6] = 0;
    q[1] = 1;
    q[10] = 0x30;
    q[11] = 0xC8;
    q[12] = 0x48;
    q[8] = 0;
    q[13] = 0x6C;
    q[14] = q[4];
    q[15] = q[5];
    q[16] = q[6];
    q[17] = q[7];
}

/* Fills the twelve menu entries of the list at D_800B8594: a title, a text
 * entry, and rows whose labels come from the non-zero bytes of a 12-byte
 * record (their values go to D_800BF610), then three fixed strings. */
void func_8008682C(void)
{
    int i;
    int k;
    int off;
    int y;
    int *tbl;
    int *out;
    int n;
    int c;
    char *str;
    char *s;
    unsigned char *dp;
    E *r;
    E *q;
    E *z;

    k = 0;
    tbl = D_800BF610;
    str = func_80098B68(D_800B8300);
    for (i = 11; i >= 0; i--) {
        D_800BF644[i - 11] = 0;
    }
    for (i = 0; i < 12; i++) {
        *((char *)EN(i) + 2) = 3;
        EN(i)->s14 = 1;
        if (i == 0) {
            *((char *)EN(0) + 1) = 2;
            *((char *)EN(0) + 0x11) = 0xC;
            z = EN(0);
            *((char *)z + 0x13) = 1;
            z->s18 = 0x15;
            z->s20 = 0x15;
            z->s4 = 0x15;
            z->s22 = -0x2A;
            z->s6 = -0x2A;
            z->s1C = 0x113;
            z->s24 = 0x113;
            z->s8 = 0x113;
            z->s1A_ = 0x20;
            z->s1E = 0x28;
            z->s26 = 0x28;
            z->sA = 0x28;
            r = EN(0);
            *((char *)r + 0x12) = 1;
            EN(0)->w28 = ((int *)D_800B8404)[D_800B8300];
            EN(0)->c10 = 4;
        } else if (i == 1) {
            *((char *)EN(1) + 1) = 1;
            r = EN(1);
            *((char *)r + 0x13) = 0;
            r->s20 = -0x54;
            r->s4 = -0x54;
            r->s1A_ = 0x50;
            r->s22 = 0x50;
            r->s6 = 0x50;
            r->s18 = 0x20;
            r->s1C = 0x64;
            r->s24 = 0x64;
            r->s8 = 0x64;
            *((char *)EN(1) + 0x10) = 6;
            EN(1)->w28 = ((int *)D_800B8288)[D_800B8300];
            for (n = 0; ((char *)EN(i)->w28)[n] != 0; n++) {
                if (((char *)EN(i)->w28)[n] == 10) {
                    n = -1;
                    break;
                }
            }
            if (n < 0) {
                EN(i)->s1E = 0x30;
                EN(i)->s26 = 0x30;
                EN(i)->sA = 0x30;
                EN(i)->c11 = 8;
            } else {
                EN(i)->s1E = 0x20;
                EN(i)->s26 = 0x20;
                EN(i)->sA = 0x20;
                EN(i)->c11 = 10;
            }
            goto next; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        full:
            EN(i)->s14 = -1;
            goto next;
        } else {
            if (i >= 3) {
                *((char *)EN(i) + 2) = 0;
            }
            *((char *)EN(i) + 1) = 0;
            *((char *)EN(i) + 0x13) = 0;
            *((char *)EN(i) + 0x10) = 6;
            *((char *)EN(i) + 0x11) = 6;
            q = EN(i);
            q->s20 = 0x140;
            q->s4 = 0x140;
            q->s18 = 0x90;
            q->s6 = q->s22 = q->s1A_ = i * 0x1C + 0x18;
            q->s1C = 0x78;
            q->s24 = 0x78;
            q->s8 = 0x78;
            q->s1E = 0x18;
            q->s26 = 0x18;
            q->sA = 0x18;
            if (i < 9) {
                out = &tbl[i];
                r = q;
                s = (char *)(k + (int)str);
                off = D_800B7DA0 * 12 + (int)D_800B863C + 0xB4;
                dp = (unsigned char *)(k + off);
            top:
                if (k == 12)
                    goto full;
                y = *dp++;
                if (y != 0) {
                    /* FAKE(block): weighted: out is allocated before i */
                    do { *out = y; } while (0);
                    c = *s;
                    if ((unsigned)(c - 0x4B) < 0x11) {
                        r->w28 = ((int *)D_800B7E64)[c - 0x4B];
                    } else if (c < 0x37) {
                        r->w28 = ((int *)D_800B8388)[c];
                    } else if ((unsigned)(c - 0x5D) < 3) {
                        r->w28 = ((int *)D_800B7E64)[0x12];
                    } else {
                        r->s14 = -1;
                    }
                    k++;
                    goto next;
                }
                s++;
                k++;
                goto top;
            }
        }
    next:
        EN(i)->sC = 0;
        EN(i)->sE = 0;
        EN(i)->s16 = 0;
        EN(i)->c3 = 10;
    }
    EN(0)[9].w28 = (int)D_800AF01C;
    EN(0)[10].w28 = (int)D_800AF028;
    EN(0)[11].w28 = (int)D_800AF038;
    D_800BF634[0] = *((unsigned char *)D_800B863C + D_800B7DA0 + 0x9E);
    D_800BF638[0] = *((unsigned char *)D_800B863C + D_800B7DA0 + 0x72);
    D_800BF63C[0] = *((unsigned char *)D_800B863C + D_800B7DA0 + 0x88);
    D_800B8100 = 0xC;
}

void func_80086C70(void)
{
    char buf[0x18];
    int flag;
    int i;
    int state;
    int tmp;
    int base2;
    int xoff;
    char *buf8;

    flag = 0;
    if (D_800B7FB8 == 1) {
        if (func_80086700() < 0)
            return;
        D_800B7FB8 = 0;
        D_800B7BC8 = 0;
    }

    D_800B83A8 = 2;
    if (D_800B7DA0 < 0x14) {
        if (*(unsigned char *)(D_800B7DA0 + (char *)D_800B863C + 0x5D) < 0x21) {
            func_8009882C(0, 0x130, 0x3C);
            if ((D_800B81E4 & 0x1000000) && D_800B7BC8 == 0) {
                flag = 1;
                D_800B7D68 |= 1;
                D_800B7DA0 = D_800B7DA0 + 1;
            }
        }
    }

    if (D_800B7DA0 > 0) {
        if (*(unsigned char *)(D_800B7DA0 + (char *)D_800B863C + 0x5B) != 0xFF) {
            func_8009882C(1, 0x10, 0x3C);
            if ((D_800B81E4 & 0x800000) &&
                (D_800B7FB0 & 0x1000000) == 0 &&
                D_800B7BC8 == 0) {
                flag = 1;
                D_800B7D68 |= 1;
                D_800B7DA0 = D_800B7DA0 - 1;
            }
        }
    }

    D_800B8300 = *(unsigned char *)(D_800B7DA0 + (char *)D_800B863C + 0x5C);

    i = 3;
    if (flag == 1)
        func_80089E04(D_800B8300);

    for (; i < 12; i++) {
        if (*(unsigned char *)(i * 0x2C + (char *)D_800B8594 - 0x2A) == 3) {
            if (*(short *)(i * 0x2C + (char *)D_800B8594 - 0x20) == 4)
                *(unsigned char *)(i * 0x2C + (char *)D_800B8594 + 2) = 3;
        }
    }

    i = 0;
    if (flag == 1) {
        func_8008682C();
        func_800867B8();
    }

    for (; i < 10; i++) {
        if (D_800BF618[i] > 0) {
            if (*(unsigned char *)(i * 0x2C + (char *)D_800B8594 + 0x5A) == 1) {
                func_80082FF4(D_800BF618[i], buf, 4);
                buf[0] = 0x78;
                func_80080428((int)buf, 0x10C,
                    *(short *)(i * 0x2C + (char *)D_800B8594 + 0x72) + 8);
            }
        }
    }

    if (D_800B7CA0[7] == 0 && D_800B7BC8 == 0) {
        func_800815A0((Tile16 *)D_800B7CA0, 0, 5);
        func_800815A0((Tile16 *)D_800B7CA0, 1, 4);

        D_800B80CC = 1;
        D_800B83A8 = 0;
        D_800B83AC = -0x174;
        func_80080428((int)D_800B7580, 0x25, 0x9A);

        D_800B83AC = -0x178;
        func_80080428((int)D_8001A2F8, 0x1C, 0xCE);

        buf8 = buf + 8;
        D_800B83AC = 0;
        tmp = *(int *)(D_800B7DA0 * 4 + (char *)D_800B863C + 0x1C0);
        D_800B83A8 = 4;
        func_80082E0C(tmp, buf8);
        func_80080428((int)buf8, 0x1C, 0xB4);

        base2 = ((unsigned char *)D_800B863C)[0] * 0x84;
        xoff = base2 + (int)D_800B8670;
        xoff += D_800B8300 * 4;
        func_80082E0C(*(int *)(xoff + 0x24), buf8);
        func_80080428((int)buf8, 0x1C, 0xE8);
    }

    func_80080C38(D_800B7CA0);
    func_8008A404();

    state = D_800B7BC8;
    D_800B83A8 = 2;

    if (state == 0) {
        if (D_800B7D78 & 0xA000000) {
            D_800B7BC8 = 1;
            for (i = 0; i < 12; i++)
                *(unsigned char *)(i * 0x2C + (char *)D_800B8594 + 2) = 1;
            D_800B7CA0[7] = 0;
        }
    } else if (state == 3) {
        D_800B7D68 |= 4;
        func_800878B8();
    } else {
        D_800B7BC8 = state + 1;
    }

    func_80098258(0);
    D_800B80CC = 1;
}

void func_8008709C(void) {
}

/* Finds the first of 30 entries (in D_8001A304 order) with a non-zero count
   in D_800B8670, moves the first shown entry with the 0x400000/0x200000 bits
   of D_800B81E4, then draws the headings, four marker tiles, up to four rows
   of a name and three counts, and two bar tiles offset by D_800B7BCC. */
void func_800870A4(void)
{
    char buf[20];
    Order30 order;
    int i;
    int c;
    int j;
    int y;
    int w;
    TILE *t;

    order = D_8001A304;
    i = 0;
    if (D_800B7FB8 == 1) {
        for (; i < 30; i++) {
            c = order.c[i];
            if (D_800B8670[c + 9] > 0 || D_800B8670[c + 0x2A] > 0 || D_800B8670[c + 0x4B] > 0) {
                D_800B86D8 = i;
                break;
            }
        }
        if (i == 30) {
            D_800B8458 = 0;
            D_800B7D68 |= 0x10;
            return;
        }
        func_8008709C();
        D_800B7FB8 = 0;
        D_800B7BD0 = 0;
    }
    D_800B8100 = 0;
    if (D_800B81E4 & 0x400000) {
        for (i = D_800B86D8 + 1; i < 30; i++) {
            c = order.c[i];
            if (D_800B8670[c + 9] > 0 || D_800B8670[c + 0x2A] > 0 || D_800B8670[c + 0x4B] > 0) {
                D_800B86D8 = i;
                D_800B7BCC += 6;
                D_800B7D68 |= 1;
                break;
            }
        }
    } else if (D_800B81E4 & 0x200000) {
        for (i = D_800B86D8 - 1; i >= 0; i--) {
            c = order.c[i];
            if (D_800B8670[c + 9] > 0 || D_800B8670[c + 0x2A] > 0 || D_800B8670[c + 0x4B] > 0) {
                D_800B86D8 = i;
                D_800B7BCC -= 6;
                D_800B7D68 |= 1;
                break;
            }
        }
    }
    if (D_800B7BCC > 6)
        D_800B7BCC = 6;
    if (D_800B7BCC < -6)
        D_800B7BCC = -6;
    D_800B83A8 = 0;
    D_800B83AC = 0;
    func_80080428((int)D_8001A324, 0x16, 0x28);
    func_80080428((int)D_800B7564, 0x56, 0x40);
    func_80080428((int)D_800B756C, 0xA2, 0x40);
    func_80080428((int)D_800B7574, 0xEE, 0x40);
    D_800B83A8 = 1;
    for (i = 0; i < 4; i++) {
        Short4 xs = *(Short4 *)D_800B7588;
        Short4 ys = *(Short4 *)D_800B7590;

        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->x0 = xs.v[i];
        t->y0 = ys.v[i];
        t->w = 4;
        t->h = 0x14;
        t->tag.b0 = 0;
        t->tag.r0 = 0;
        t->tag.g0 = 0x3F;
        t->tag.code &= ~2;
        addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 1, t);
        D_800B83EC++;
    }
    for (j = 0, i = 0; i < 4; i++, j++) {
        int m;

        c = j + D_800B86D8;
        if (c >= 30)
            break;
        c = order.c[c];
        if (D_800B8670[c + 9] <= 0 && D_800B8670[c + 0x2A] <= 0 && D_800B8670[c + 0x4B] <= 0) {
            i--;
            continue;
        }
        y = i * 72 + 0x60;
        for (m = 0; m < 20; m++) {
            buf[m] = ((char **)D_800B8288)[c][m];
            if (buf[m] == '\n')
                buf[m] = ' ';
            if (buf[m] == 0)
                break;
        }
        if (i == 0) {
            D_800B83AC = 0;
            w = func_80080428((int)buf, 0x10, y);
        } else {
            D_800B83AC = 7;
            func_80080428((int)buf, 0x10, y);
        }
        func_80082E0C(D_800B8670[c + 9], (u8 *)buf);
        func_80080428((int)buf, 0x50, y + 0x1C);
        func_80082E0C(D_800B8670[c + 0x2A], (u8 *)buf);
        func_80080428((int)buf, 0x9C, y + 0x1C);
        func_80082E0C(D_800B8670[c + 0x4B], (u8 *)buf);
        func_80080428((int)buf, 0xE8, y + 0x1C);
    }
    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = 0;
    t->y0 = D_800B7BCC + 0x74;
    if (D_800B7BCC > 0)
        D_800B7BCC--;
    else if (D_800B7BCC < 0)
        D_800B7BCC++;
    t->w = w + 0x14;
    t->h = 2;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.g0 = 0xC0;
    t->tag.code &= ~2;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 1, t);
    D_800B83EC++;
    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = 0x50;
    t->y0 = D_800B7BCC + 0x90;
    if (D_800B7BCC > 0)
        D_800B7BCC--;
    else if (D_800B7BCC < 0)
        D_800B7BCC++;
    t->w = 0xF0;
    t->h = 2;
    t->tag.b0 = 0;
    t->tag.r0 = 0;
    t->tag.g0 = 0xC0;
    t->tag.code &= ~2;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 1, t);
    D_800B83EC++;
    D_800B83A8 = 2;
    if (D_800B7BD0 == 0) {
        if (D_800B7D78 & 0x0A000000)
            D_800B7BD0 = 1;
    } else if (D_800B7BD0 == 3) {
        D_800B7D68 |= 4;
        func_800878B8();
    } else
        D_800B7BD0++;
    func_80098258(0);
}

void func_800878B8(void) { func_800850EC(); func_80085130(0); D_800B8458 = 0; if (D_800B8204) D_800B8084 = 9; else D_800B8084 = 7; }

void func_800878F8(void) {
    D_800B865C = 0;
    D_800B8510 = 2;
    D_800B8521 = 0;
    func_80087928();
}

/* Sets up menu entries 4 and 5 of the 0x2C-byte records at D_800B8594 and
   the two table pointers of the record (second layout). */
void func_80087928(void)
{
    int i;

    for (i = 4; i < 6; i++) {
        *(char *)(i * 0x2C + D_800B8594 + 2) = 5;
        {
            E *d = EN(i);
            d->c13 = 0;
            d->s4 = d->s20 = 0xE6;
            d->s6 = d->s22 = 0x28;
            d->s24 = d->s8 = 0x3C;
            d->s26 = d->sA = 0x28;
            d->s18 = 0xC8;
            d->s1C = 0x5A;
            d->s1E = 0x28;
            d->sC = 0;
            d->sE = 7;
        }
        {
            E *e = EN(i);
            e->c10 = e->c11 = 0xC;
        }
        {
            E *e = EN(i);
            e->c3 = 0xA;
            e->s14 = 0;
            e->s16 = 0;
        }
    }
    *(short *)(D_800B8594 + 0xCA) = 0x64;
    *(short *)(D_800B8594 + 0xF6) = 0xA0;
    *(char **)(D_800B8594 + 0xD8) = D_800B7598;
    *(char **)(D_800B8594 + 0x104) = D_800AF048;
}

void func_80087A08(void) {
    unsigned char c;
    int pad[22]; /* FAKE(pad): frame size */

    if (D_800B865C == 1) {
        func_800878F8();
    }
    func_80083B84();
    D_800B8100 = 6;
    if (D_800B7D78 & 0x6000000) {
        c = D_800B8521;
        if (c == 0) {
            D_800B7DEC = 7;
            D_800B861C = 1;
            D_800B7D68 |= 2;
        } else if (c == 1) {
            func_80062984(2, 0x54, 0x54);
            ((Work71A8 *)D_800B71A8)->w[0x4C / 4] &= ~0x400;
            D_800B84BC = c;
            D_800B7F8C = 2;
            D_800B8670[0x20C / 4] &= ~0x400;
        }
    }
}

void func_80087ADC(void) { unsigned char *p = (unsigned char*)D_800B8670; D_800B8084 = -1; D_800B8468 = p[0x216]; if ((unsigned)D_800B8468 >= 8) D_800B8468 = 0; D_800B7D50 = 0; D_800B8198 = 0; D_800B847C = 0; }

void func_80087B18(void)
{
    int i;
    int x;
    int y;
    int z;
    int w;
    int b;
    int b2;
    int b3;
    int b4;
    int t;
    int v;
    char *p2;
    char *q;

    i = 0;
    x = 0x40;
    y = 0;
    z = 0;
    w = 0x1390;
    D_800B80F0 = 0;

    for (; i < 8; i++) {
        p2 = D_800B71A8;

        ((struct S87B18 *)(y + D_800B8594))->f02 = 3;
        ((struct S87B18 *)(y + D_800B8594))->f01 = 0;
        ((struct S87B18 *)(y + D_800B8594))->f00 = 0;

        b = D_800B8594;
        ((struct S87B18 *)(y + b))->f18 = 0x10;
        ((struct S87B18 *)(y + b))->f1A = x;
        ((struct S87B18 *)(y + b))->f1C = 0x48;
        ((struct S87B18 *)(y + b))->f1E = 0x1C;

        t = ((struct S87B18 *)b)->f18;
        ((struct S87B18 *)(y + b))->f20 = t;
        ((struct S87B18 *)(y + b))->f04 = t;
        t = ((struct S87B18 *)b)->f1A;
        ((struct S87B18 *)(y + b))->f22 = t;
        ((struct S87B18 *)(y + b))->f06 = t;
        t = ((struct S87B18 *)b)->f1C;
        ((struct S87B18 *)(y + b))->f24 = t;
        ((struct S87B18 *)(y + b))->f08 = t;
        t = ((struct S87B18 *)b)->f1E;
        ((struct S87B18 *)(y + b))->f26 = t;
        ((struct S87B18 *)(y + b))->f0A = t;

        ((struct S87B18 *)(y + b))->f13 = 0;
        ((struct S87B18 *)(y + b))->f14 = 0;
        ((struct S87B18 *)(y + b))->f0C = 0;

        b2 = D_800B8594;
        ((struct S87B18 *)(y + b2))->f10 = 0xC;
        ((struct S87B18 *)(y + b2))->f0E = 7;

        b3 = D_800B8594;
        ((struct S87B18 *)(y + b3))->f11 = 9;

        b4 = D_800B8594;
        ((struct S87B18 *)(y + b4))->f16 = 0;
        ((struct S87B18 *)(y + b4))->f03 = 0xA;

        p2 += w;
        v = *(int *)(p2 + 0x1BC);
        if (v == 0) {
            ((struct S87B18 *)(y + D_800B8594))->f28 = D_800B75A0;
        } else {
            q = D_800B9870 + z;
            func_80082C20(v, q);
            ((struct S87B18 *)(y + D_800B8594))->f28 = q;
        }

        x += 0x24;
        y += 0x2C;
        z += 0xC;
        w += 0x21C;
    }

    D_800B8100 = 8;
}

void func_80087CCC(void) { func_80087D18(1); }

int func_80087CEC(int a) {
    if (a == 1) {
        D_800B861C = a;
    }
    func_80087D18(0);
}

/* Mission-select state machine stepped once per frame (state in
 * D_800B8198); draws the bottom TILE bar and returns 0, 1 or 2. */
int func_80087D18(int mode)
{
    int flag = 0;
    int ret = 0;
    int arg = 0;
    int one;
    int v;
    TILE *t;

    if (D_800B861C == 1) {
        func_80087ADC();
        D_800B861C = 0;
    }
    switch (D_800B8198) {
    case 0:
        if (D_800B847C < 4) {
            D_800B8100 = 0;
            func_80098258(arg);
            D_800B847C++;
            return ret;
        }
        func_80080428((int)D_800AF058, 0x3C, 0xB4);
        D_800B847C = 0;
        D_800B8198 = 1;
        break;
    case 1:
        if (D_800B847C < 4) {
            func_80080428((int)D_800AF058, 0x3C, 0xB4);
            func_80098258(arg);
            D_800B847C++;
            return ret;
        }
        flag = func_8007AFAC();
        D_800B7BD4 = flag;
        if (mode == 1 && flag == 7) {
            D_800B7BD4 = func_8007B23C();
            if (D_800B7BD4 == 4) {
                D_800B8198 = flag;
                D_800B847C = 0;
                break;
            }
            func_8007F8D8();
            func_8007F16C();
            D_800B7BD4 = 0;
        }
        if (D_800B7BD4 == 0) {
            D_800B8198 = 2;
            func_80087B18();
            break;
        }
        D_800B8198 = 7;
        D_800B847C = 0;
        return ret;
    case 2:
        if (mode == 0) {
            D_800B8084 = 0x10;
        } else if (mode == 1) {
            D_800B8084 = 0xB;
        }
        D_800B83A8 = 2;
        if (*(u8 *)(D_800B8594 + 0x136) != 1) {
            func_80098258(arg);
            D_800B847C = 0;
            return ret;
        }
        D_800B8198 = 3;
        break;
    case 3:
        if (D_800B81E4 & 0x400000) {
            func_80062984(0, 0x54, 0x54);
            flag = 1;
            D_800B8468++;
        } else if (D_800B81E4 & 0x200000) {
            func_80062984(0, 0x54, 0x54);
            flag = 1;
            D_800B8468--;
        }
        if (D_800B8468 == 8) {
            D_800B8468 = 0;
        }
        if (D_800B8468 < 0) {
            D_800B8468 = 7;
        }
        func_8008866C();
        if (D_800B847C >= 4 && (D_800B7FA8 & 0x3F) == 0) {
            D_800B7BD4 = func_8007AF88();
            if (D_800B7BD4 != 0) {
                D_800B8198 = 7;
                D_800B847C = 0;
                return ret;
            }
        } else {
            D_800B847C++;
        }
        if (D_800B7D78 & 0x8000000) {
            if (mode == 0) {
                func_80062984(2, 0x54, 0x54);
            }
            ret = 2;
            D_800B8198 = 0xA;
            D_800B847C = 0;
        } else if (D_800B7D78 & 0x6000000) {
            if (mode == 0 && *(int *)(D_800B71A8 + (v = D_800B8468 * 0x21C) + 0x154C) == 0) {
                func_80062984(4, 0x54, 0x54);
            } else {
                func_80062984(1, 0x54, 0x54);
                D_800B8198 = 4;
                D_800B847C = 0;
            }
        }
        if (flag == 1) {
            D_800B847C = 0;
        }
        break;
    case 4:
        if (D_800B847C < 3) {
            func_8008866C();
            D_800B847C++;
            break;
        }
        func_80088B50(mode);
        flag = 1;
        D_800B83A8 = 1;
        arg = -1;
        if (mode == 0) {
            func_80080428((int)D_8001A330, 0x10, 0x1A0);
        } else if (*(int *)(D_800B71A8 + (v = D_800B8468 * 0x21C) + 0x154C) == 0) {
            func_80080428((int)D_8001A344, 0x40, 0x1A0);
        } else if (D_800B7FA8 & 0x18) {
            D_800B83AC = 5;
            func_80080428((int)D_8001A358, 0x40, 0x1A0);
            D_800B83AC = flag;
        }
        D_800B83A8 = 2;
        if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            v = 3;
        } else if (D_800B7D78 & 0x2000000) {
            func_80062984(1, 0x54, 0x54);
            v = 5;
        } else {
            break;
        }
        D_800B8198 = v;
        D_800B847C = 0;
        break;
    case 5:
        D_800B83A8 = one = 1;
        func_80080428((int)D_8001A370, 0x40, 0x1A0);
        func_80080428((int)D_8001A38C, 0x20, 0x1B8);
        func_80088B50(mode);
        arg = -1;
        if (D_800B847C < 6) {
            D_800B847C++;
            break;
        }
        if (mode == 0) {
            D_800B7BD4 = func_800892EC(D_800B8468);
            D_800B847C = 0;
            if (D_800B7BD4 != 0) {
                goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
            }
            func_80073150();
            ret = 2;
            ((int *)D_800B71A8)[0x13] &= ~0x3400;
            *((u8 *)D_800B8670 + 0x216) = D_800B8468;
            D_800B8198 = 0xA;
        } else if (mode == one) {
            D_800B7BD4 = func_80088DCC(D_800B8468);
            D_800B847C = 0;
            if (D_800B7BD4 != 0) {
                goto fail;
            }
            D_800B8198 = 6;
        }
        break;
    case 6:
        if (D_800B847C < 4) {
            D_800B847C++;
            goto idle;
        }
        func_80088B50(mode);
        arg = -1;
        if (D_800B7D78 & 0x6000000) {
            ret = 1;
            func_80062984(1, 0x54, 0x54);
        } else if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            D_800B84BC = 1;
            D_800B7F8C = 2;
        }
        break;
    case 7:
        if (D_800B847C >= 4) {
            flag = D_800B7BD4;
            if (flag == 1 && func_8007AF88() != flag) {
                D_800B861C = flag;
            }
        }
        flag = 1;
        D_800B8100 = 0;
        D_800B83AC = 0;
        D_800B83A8 = flag;
        D_800B80CC = flag;
        D_800B847C++;
        func_8007B75C(D_800B7BD4);
        D_800B83A8 = 2;
        func_80080428((int)D_8001A3BC, 0x50, 0x118);
        if (D_800B8078 & 0x8F0) {
            if (D_800B7BD4 == 2 && mode == flag) {
                func_80062984(1, 0x54, 0x54);
                D_800B8198 = 8;
                break;
            }
            if (mode == 0) {
                func_80062984(2, 0x54, 0x54);
            }
            D_800B8198 = 0xA;
            ret = 2;
            break;
        }
        func_80098258(arg);
        return ret;
    case 8:
        func_80088B50(mode);
        arg = -1;
        if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            D_800B8198 = 0xA;
            ret = 2;
        } else if (D_800B7D78 & 0x2000000) {
            D_800B8198 = 9;
            D_800B847C = 0;
            func_80062984(1, 0x54, 0x54);
        }
        break;
    case 9:
        D_800B83A8 = 1;
        func_80080428((int)D_8001A3D0, 0x10, 0x1A0);
        func_80080428((int)D_8001A3E0, 0x20, 0x1B8);
        func_80088B50(mode);
        arg = -1;
        if (D_800B847C < 4) {
            D_800B847C++;
            break;
        }
        D_800B7BD4 = func_8007B218();
        D_800B847C = 0;
        if (D_800B7BD4 == 0) {
            NEXT_STATE(0);
        } else {
        fail:
            NEXT_STATE(7);
        }
        break;
    case 10:
        arg = 0;
        if (D_800B7BD4 == 0) {
        idle:
            func_8008866C();
        }
        break;
    }
    func_80098258(arg);
    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = 0;
    t->y0 = 0x198;
    t->w = 0x140;
    t->h = 0x47;
    t->tag.b0 = 0; t->tag.g0 = 0; t->tag.r0 = 0;
    t->tag.code &= ~2;
    addPrim(OT(2), t);
    D_800B83EC++;
    if (ret > 0) {
        if (mode == 1) {
            D_800B7DEC = 4;
            func_8008958C();
        } else if (mode == 0) {
            func_80070AFC();
        }
        if (ret == 2) {
            ret = 0;
        }
    }
    return ret;
}

/* Draws the eight-row menu screen: the header texts and four column tiles,
   the rows through func_800889A0 (the row D_800B8468 selected, its record's
   byte 1 set to 2), a footer tile and the footer texts (the second chosen by
   bit 0 of the word at D_800B71A8 + 0x1248). */
void func_8008866C(void)
{
    int pos[4];
    int i;
    TILE *t;
    int j;

    *(PosCopy4 *)pos = *(PosCopy4 *)D_8001A410;

    D_800B83A8 = 0;
    D_800B83AC = 0;
    D_800B80CC = 1;

    func_80080428((int)D_800B75A8, 0x20, 0x24);
    func_80080428((int)D_800B75B0, 0x64, 0x18);
    func_80080428((int)D_800B75B8, 0x64, 0x28);
    func_80080428((int)D_800B75C0, 0xB0, 0x24);
    func_80080428((int)D_800B75C8, 0xE8, 0x24);

    i = 0;
    j = 0;
    do {
        i++;
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->tag.code &= 0xFD;
        t->x0 = pos[j] - 6;
        t->y0 = 0x14;
        t->w = 4;
        t->h = 0x20;
        t->tag.r0 = 0;
        t->tag.g0 = 0x3C;
        t->tag.b0 = 0;
        addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, t);
        D_800B83EC++;
        j++;
    } while (i < 4);

    D_800B83A8 = 2;

    for (i = 0; i < 8; i++) {
        func_800889A0(i, 0x48 + i * 0x24, i == D_800B8468);
        if (i == D_800B8468)
            *(u8 *)(D_800B8594 + i * 0x2C + 1) = 2;
        else
            *(u8 *)(D_800B8594 + i * 0x2C + 1) = 0;
    }

    t = D_800B8680[D_800B7E14] + D_800B83EC;
    t->x0 = 0x1A;
    t->y0 = 0x168;
    t->w = 4;
    t->h = 0x20;
    t->tag.g0 = 0x3C;
    t->tag.r0 = 0;
    t->tag.b0 = 0;
    t->tag.code &= 0xFD;

    D_800B83AC = 0;
    D_800B80CC = 1;
    D_800B83A8 = 2;

    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, t);
    D_800B83EC++;

    func_80080428((int)D_8001A420, 0x20, 0x176);

    if (*(int *)(D_800B71A8 + 0x1248) & 1)
        func_80080428((int)D_800B75D0, 0x5A, 0x176);
    else
        func_80080428((int)D_800B75D8, 0x5A, 0x176);
}

/* Prints two numbers and a table string for record arg0 at height arg1,
   and for the record D_800B8468 selects one or two more strings. */
void func_800889A0(int arg0, int arg1, int arg2)
{
    char buf[0x40];
    char *s;

    D_800B83A8 = 2;
    s = (arg0 * 540 + 0x1390) + D_800B71A8;

    if (arg2 == 1)
        D_800B83AC = 0;
    else
        D_800B83AC = 7;

    D_800B80CC = 0;
    func_80082FF4(*(unsigned char *)(s + 2), buf, 5);
    func_80080428((int)buf, 0x64, arg1);
    func_80082FF4(*(int *)(s + 8), buf, 9);
    func_80080428((int)buf, 0x98, arg1);

    if (*(unsigned char *)s >= 3)
        *(unsigned char *)s = 2;
    func_80080428(D_800AF09C[*(unsigned char *)s], 0xE8, arg1);

    D_800B80CC = 1;
    D_800B83A8 = 1;

    if (arg0 == D_800B8468) {
        unsigned char idx = *(unsigned char *)(s + 2);
        if (idx != 0) {
            unsigned char c = *(unsigned char *)(s + idx + 0x5B);
            if (c != 0xFF) {
                func_80080428((int)D_8001A42C, 0x10, 0x1A0);
                func_80080428(((int *)D_800B8404)[c], 0x20, 0x1B8);
            } else {
                func_80080428(((int *)D_800B8404)[b83e8], 0x10, 0x1A0);
            }
        } else {
            if (*(int *)(s + 0x1BC) == 0)
                func_80080428((int)D_800B75E0, 0x10, 0x1A0);
            else
                func_80080428(((int *)D_800B8404)[0], 0x10, 0x1A0);
        }
    }

    D_800B80CC = 0;
}

void func_80088B50(int arg0)
{
    int s0;
    int sel;
    int i;
    int w;
    TILE *p;

    D_800B83AC = -0x176;
    D_800B83A8 = 2;
    D_800B80CC = 1;
    s0 = 0;

    if (arg0 == 3) {
        sel = (int)D_800B75F0;
        if (D_800B8570 == 0)
            sel = (int)D_800B75E8;
        func_80080428(sel, 0x8C, 0xC8);
        s0 = 1;
    } else if (D_800B8198 == 6) {
        func_80080428((int)D_8001A438, 0x8C, 0xC8);
        s0 = 1;
    } else if ((unsigned)(D_800B8198 - 8) < 2) {
        func_80080428((int)D_8001A444, 0x70, 0xC8);
    } else if (arg0 == 1) {
        func_80080428((int)D_8001A45C, 0x8C, 0xC8);
    } else {
        func_80080428((int)D_8001A468, 0x8C, 0xC8);
    }

    func_80080428((int)D_800B75F8, 0x78, 0xF0);

    if (s0 == 0) {
        func_80080428((int)D_800B7600, 0x98, 0xF0);
    } else {
        func_800809E0((D_800B83D8 == 2) ? 8 : 4, 0, 0xA0, 0xEC);
    }

    func_80080428((int)D_800B7608, 0xC4, 0xF0);
    func_80080428((int)D_800B7610, 0x78, 0x10C);
    func_800809E0((D_800B83D8 == 2) ? 9 : 5, 0, 0xA0, 0x108);
    func_80080428((int)D_800B7608, 0xC4, 0x10C);

    for (i = 0; i < 2; i++) {
        p = D_800B8680[D_800B7E14] + D_800B83EC;
        p->x0 = 0x64 + i * 2;
        p->y0 = 0xB8 + i * 4;
        p->w = 0x8C - i * 4;
        p->h = 0x88 - i * 8;
        p->tag.r0 = 0xA0;
        p->tag.g0 = 0xC0;
        p->tag.b0 = 0xA0;
        p->tag.code |= 2;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, p);
        D_800B83EC++;
    }

    D_800B83AC = 0;
}
