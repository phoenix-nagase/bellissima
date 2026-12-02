#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Scratchpad word i, and the record D_800B8228 points to. */
#define SPW(i) (*(int *)(0x1F800000 + (i) * 4))
#define REC66A4 ((Rec66A4 *)D_800B8228)

/* Fills D_800B8C48 with seven fixed entries and one or three more chosen by
   D_800B7D14, and stores the count in D_800B7F38. */
void func_800665E0(void) {
    int n = 0;
    D_800B8C48[n++] = 0;
    D_800B8C48[n++] = 2;
    D_800B8C48[n++] = 4;
    D_800B8C48[n++] = 5;
    D_800B8C48[n++] = 6;
    D_800B8C48[n++] = 7;
    D_800B8C48[n++] = 10;
    switch (D_800B7D14) {
    case 2:
        D_800B8C48[n++] = 1;
        break;
    case 4:
        D_800B8C48[n++] = 8;
        D_800B8C48[n++] = 11;
        D_800B8C48[n++] = 1;
        break;
    default:
        D_800B8C48[n++] = 1;
        break;
    }
    D_800B7F38 = n;
}

/* Handles the list of entries in D_800B8C48 when the flags at
   D_800B7EC0 + 0x214C have bit 1 set: loads the scratchpad words from the
   record at 0x2184, picks the entry whose band (height word 8 from word 3)
   holds D_800B8724, acts on it when the input bit 0x200000 is set, and
   prints the entries with markers around the picked one. Otherwise, on
   input 0x400000 while D_800B8544 is negative, sets bit 0x200, positions
   the block from D_800B7EF8 and D_800B7F04 and calls func_80065CFC. */
int func_800666A4(void)
{
    u8 *b = D_800B7EC0;
    int fl = *(int *)(b + 0x214C);
    u8 *rec = b + 0x2148;
    int sel;
    int i;

    if (fl & 2) {
        int *save = (int *)D_800B8228;
        int *src;
        int v2, v3, v7, v8, v14, v18;

        save[0] = SPW(0);
        save[1] = SPW(1);
        save[2] = SPW(2);
        save[3] = SPW(3);
        save[4] = SPW(4);
        save[5] = SPW(5);
        save[6] = SPW(6);
        save[8] = SPW(8);
        save[9] = SPW(9);
        save[10] = SPW(10);
        save[11] = SPW(11);
        save[12] = SPW(12);
        save[13] = SPW(13);
        save[14] = SPW(14);
        save[15] = SPW(15);
        save[16] = SPW(16);
        save[17] = SPW(17);
        save[18] = SPW(18);

        src = *(int **)(b + 0x2184);
        SPW(0) = src[0];
        SPW(1) = src[1];
        v2 = src[2];
        SPW(2) = v2;
        v3 = src[3];
        SPW(3) = v3;
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        v8 = src[8];
        v7 = src[7];
        SPW(8) = v8;
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        SPW(13) = src[13];
        v14 = src[14];
        D_800B8008 = (int)rec;
        D_800B8228 = (int)src;
        SPW(7) = v7;
        SPW(14) = v14;
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        v18 = src[18];
        SPW(0) = v2;
        SPW(1) = v3;
        SPW(18) = v18;

        sel = -1;
        if (D_800B8544 == *(int *)(b + 0x2148) && D_800B84DC == 0) {
            int j;
            for (j = 0; j < D_800B7F38; j++) {
                if (D_800B8724 >= SPW(3) + j * SPW(8) && D_800B8724 < SPW(3) + j * SPW(8) + SPW(8)) {
                    sel = j;
                    break;
                }
            }
            if ((D_800B85F0 & 0x200000) && sel >= 0) {
                switch (D_800B8C48[sel]) {
                case 2: {
                    u8 *e = D_800B7EC0;
                    int f = *(int *)(e + 0x1AA4);
                    if (f & 2)
                        func_8006646C((char *)(e + 0x1AA0));
                    else
                        *(int *)(e + 0x1AA4) = f | 0x200;
                    break;
                }
                case 3:
                    if (++D_800B8484 >= 2)
                        D_800B8484 = 0;
                    break;
                case 4: {
                    int *s;

                    {
                        int *save = (int *)D_800B8228;
                        save[0] = SPW(0);
                        save[1] = SPW(1);
                        save[2] = SPW(2);
                        save[3] = SPW(3);
                        save[4] = SPW(4);
                        save[5] = SPW(5);
                        save[6] = SPW(6);
                        save[8] = SPW(8);
                        save[9] = SPW(9);
                        save[10] = SPW(10);
                        save[11] = SPW(11);
                        save[12] = SPW(12);
                        save[13] = SPW(13);
                        save[14] = SPW(14);
                        save[15] = SPW(15);
                        save[16] = SPW(16);
                        save[17] = SPW(17);
                        save[18] = SPW(18);
                    }
                    s = *(int **)(D_800B7EC0 + 0x1ADC);
                    SPW(0) = s[0];
                    SPW(1) = s[1];
                    SPW(2) = s[2];
                    SPW(3) = s[3];
                    SPW(4) = s[4];
                    SPW(5) = s[5];
                    SPW(6) = s[6];
                    SPW(7) = s[7];
                    SPW(8) = s[8];
                    SPW(9) = s[9];
                    SPW(10) = s[10];
                    SPW(11) = s[11];
                    SPW(12) = s[12];
                    D_800B8008 = (int)(D_800B7EC0 + 0x1AA0);
                    D_800B8228 = (int)s;
                    SPW(13) = s[13];
                    SPW(14) = s[14];
                    SPW(15) = s[15];
                    SPW(16) = s[16];
                    SPW(17) = s[17];
                    SPW(18) = s[18];
                    if (++s[6] >= 4)
                        s[6] = 0;

                    REC66A4->f14 = (Ent66A4 *)((char *)D_800B8110 + REC66A4->f18 * 0x18);
                    REC66A4->f18 = REC66A4->f18;
                    REC66A4->f1C = REC66A4->f14->fC->w[6];
                    REC66A4->f20 = REC66A4->f14->f8;
                    REC66A4->f24 = REC66A4->f14->fC->w[5];
                    REC66A4->f38 = REC66A4->f14->f10->w[5];
                    REC66A4->f28 = REC66A4->f14->fC->w[2];
                    REC66A4->f3C = REC66A4->f14->f10->w[2];
                    REC66A4->f2C = REC66A4->f14->fC->w[3];
                    REC66A4->f30 = REC66A4->f14->fC->w[4];
                    REC66A4->f34 = REC66A4->f14->f0;
                    REC66A4->f40 = REC66A4->f14->f10->w[3];
                    REC66A4->f44 = REC66A4->f14->f10->w[4];
                    REC66A4->f48 = REC66A4->f14->f4;

                    {
                        Rec66A4 *r = REC66A4;
                        SPW(5) = (int)r->f14;
                        SPW(6) = r->f18;
                        SPW(7) = r->f1C;
                        SPW(9) = r->f24;
                        SPW(10) = r->f28;
                        SPW(8) = r->f20;
                        SPW(11) = r->f2C;
                        SPW(12) = r->f30;
                        SPW(13) = r->f34;
                        SPW(14) = r->f38;
                        SPW(15) = r->f3C;
                        SPW(16) = r->f40;
                        SPW(17) = r->f44;
                        SPW(18) = r->f48;
                        r->w[0] = SPW(0);
                        r->w[1] = SPW(1);
                        r->w[2] = SPW(2);
                        r->w[3] = SPW(3);
                        r->w[4] = SPW(4);
                        r->f14 = (Ent66A4 *)SPW(5);
                        r->f18 = SPW(6);
                        r->f20 = SPW(8);
                        r->f24 = SPW(9);
                        r->f28 = SPW(10);
                        r->f2C = SPW(11);
                        r->f30 = SPW(12);
                        r->f34 = SPW(13);
                        r->f38 = SPW(14);
                        r->f3C = SPW(15);
                        r->f40 = SPW(16);
                        r->f44 = SPW(17);
                        r->f48 = SPW(18);
                    }
{
                    int *t = *(int **)(D_800B7EC0 + 0x2184);
                    D_800B8008 = (int)(D_800B7EC0 + 0x2148);
                    D_800B8228 = (int)t;
                    SPW(0) = t[0];
                    SPW(1) = t[1];
                    SPW(2) = t[2];
                    SPW(3) = t[3];
                    SPW(4) = t[4];
                    SPW(5) = t[5];
                    SPW(6) = t[6];
                    SPW(7) = t[7];
                    SPW(8) = t[8];
                    SPW(9) = t[9];
                    SPW(10) = t[10];
                    SPW(11) = t[11];
                    SPW(12) = t[12];
                    SPW(13) = t[13];
                    SPW(14) = t[14];
                    SPW(15) = t[15];
                    SPW(16) = t[16];
                    SPW(17) = t[17];
                    SPW(18) = t[18];
                    }
                    break;
                }
                case 5:
                    D_800B84BC = 1;
                    D_800B7F8C = 2;
                    break;
                case 6:
                    D_800B84BC = 1;
                    D_800B7F8C = 3;
                    break;
                case 7:
                    D_800B84BC = 1;
                    D_800B7F8C = 4;
                    break;
                case 10:
                    D_800B84BC = 1;
                    D_800B7F8C = 5;
                    break;
                case 8: {
                    u8 *e = (u8 *)(D_800B84B4 * 0x6A8 + (int)D_800B7EC0);
                    int f = *(int *)(e + 4);
                    if (f & 2)
                        func_8006646C((char *)e);
                    else
                        *(int *)(e + 4) = f | 0x200;
                    break;
                }
                case 11:
                    D_800B868C = 0;
                    D_800B80C0 = 0;
                    return;
                case 1:
                    func_8006646C((char *)rec);
                    return;
                }
            }
        }
        for (i = 0; i < D_800B7F38; i++) {
            if (sel > 0 && i == sel)
                func_80060F3C(D_800B7114);
            func_80060F3C(D_800ACED8[D_800B8C48[i]]);
            if (sel > 0 && i == sel)
                func_80060F3C(D_800B711C);
        }
    } else if (D_800B8544 < 0 && (D_800B85F0 & 0x400000)) {
        ((Base66A4 *)b)->f214C = fl | 0x200;
        ((Base66A4 *)b)->f2158 = D_800B7EF8 / 256 - 3;
        ((Base66A4 *)b)->f215C = D_800B7F04 / 256 - 3;
        func_80065CFC(rec);
    }
}

void func_8006728C(void) { D_800B8448 ^= 0xE; }

void func_800672A4(void)
{
    int *save;
    int *src;
    u8 *base;
    int v2, v3, v7, v8, v13, v18;

    save = (int *)D_800B8228;

    save[0] = *(int *)0x1F800000;
    save[1] = *(int *)0x1F800004;
    save[2] = *(int *)0x1F800008;
    save[3] = *(int *)0x1F80000C;
    save[4] = *(int *)0x1F800010;
    save[5] = *(int *)0x1F800014;
    save[6] = *(int *)0x1F800018;
    save[8] = *(int *)0x1F800020;
    save[9] = *(int *)0x1F800024;
    save[10] = *(int *)0x1F800028;
    save[11] = *(int *)0x1F80002C;
    save[12] = *(int *)0x1F800030;
    save[13] = *(int *)0x1F800034;
    save[14] = *(int *)0x1F800038;
    save[15] = *(int *)0x1F80003C;
    save[16] = *(int *)0x1F800040;
    save[17] = *(int *)0x1F800044;
    save[18] = *(int *)0x1F800048;

    base = D_800B7EC0;
    src = *(int **)(base + 0x1ADC);

    *(int *)0x1F800000 = src[0];
    *(int *)0x1F800004 = src[1];
    v2 = src[2];
    *(int *)0x1F800008 = v2;
    v3 = src[3];
    *(int *)0x1F80000C = v3;
    *(int *)0x1F800010 = src[4];
    *(int *)0x1F800014 = src[5];
    *(int *)0x1F800018 = src[6];
    v8 = src[8];
    v7 = src[7];
    *(int *)0x1F800020 = v8;
    *(int *)0x1F800024 = src[9];
    *(int *)0x1F800028 = src[10];
    *(int *)0x1F80002C = src[11];
    *(int *)0x1F800030 = src[12];
    v13 = src[13];
    D_800B8008 = (int)(base + 0x1AA0);
    D_800B8228 = (int)src;
    *(int *)0x1F80001C = v7;
    *(int *)0x1F800034 = v13;
    *(int *)0x1F800038 = src[14];
    *(int *)0x1F80003C = src[15];
    *(int *)0x1F800040 = src[16];
    *(int *)0x1F800044 = src[17];
    v18 = src[18];
    *(int *)0x1F800000 = v2;
    *(int *)0x1F800004 = v3;
    *(int *)0x1F800048 = v18;

    if (D_800B8544 == *(int *)(base + 0x1AA0)) {
        if (D_800B84DC == 0) {
            if ((D_800B85F0 & 0x200000) != 0) {
                D_800B8484 = D_800B8484 + 1;
                if (D_800B8484 >= 2) {
                    D_800B8484 = 0;
                }
            }
        }
    }

    func_80060F3C(D_80018D50, D_800B7C8C, D_800B8774);
    func_80060F3C(D_80018D60, D_800B8598, D_800B851C);

    if (D_800B81C0 != 0) {
        func_80060F3C(D_80018D70, D_800B81C0);
    }

    switch (D_800B8484) {
    case 0:
        func_800675F4();
        break;
    case 1:
        func_80067A7C();
        break;
    }
}

/* Debug statistics page: six counters (format chosen by bit 1 of
 * D_800B8448), two frame counts as m:ss.t, then, while the line limit of the
 * current view allows, memory figures and per-buffer primitive usage. */
void func_800675F4(void)
{
    int limit;
    int i;
    int sum;

    if (D_800B8448 & 2) {
        func_80060F3C(D_800B7120, D_800B82C4);
        func_80060F3C(D_800B7120, D_800B82D0);
        func_80060F3C(D_800B7120, D_800B82DC);
        func_80060F3C(D_800B7120, D_800B82E4);
        func_80060F3C(D_800B7120, D_800B82F0);
        func_80060F3C(D_800B7120, D_800B82F4);
    } else {
        func_80060F3C(D_800B7128, D_800B82C4);
        func_80060F3C(D_800B7128, D_800B82D0);
        func_80060F3C(D_800B7128, D_800B82DC);
        func_80060F3C(D_800B7128, D_800B82E4);
        func_80060F3C(D_800B7128, D_800B82F0);
        func_80060F3C(D_800B7128, D_800B82F4);
    }
    func_80060F3C(D_80018D7C, D_800B7FA8 / 3600, D_800B7FA8 / 60 - D_800B7FA8 / 3600 * 60, D_800B7FA8 / 6 - D_800B7FA8 / 60 * 10);
    func_80060F3C(D_80018D7C, D_800B84E0 / 1800, D_800B84E0 / 30 - D_800B84E0 / 1800 * 60, D_800B84E0 / 3 - D_800B84E0 / 30 * 10);
    limit = *(int *)(D_800B8008 + 0x1C);
    if (*(int *)0x1F800004 >= limit)
        return;
    if (D_800B8448 & 4)
        func_80060F3C(D_80018D8C, (u32)D_800B85A8 >> 10, (((u32)D_800B85A8 & 0x3FF) * 1000) >> 10);
    else
        func_80060F3C(D_80018DA0, D_800B85A8);
    if (*(int *)0x1F800004 >= limit)
        return;
    if (D_800B8448 & 4)
        func_80060F3C(D_80018DAC, (u32)D_800B7F28 >> 10, (((u32)D_800B7F28 & 0x3FF) * 1000) >> 10);
    else
        func_80060F3C(D_80018DBC, D_800B7F28);
    if (*(int *)0x1F800004 >= limit)
        return;
    for (i = 0, sum = 0; i < 25; i++)
        sum += ((int *)D_800B82C0)[i];
    sum *= 4;
    func_80060F3C(D_80018DC8, sum / 10, sum % 10);
    if (*(int *)0x1F800004 >= limit)
        return;
    func_80060F3C(D_800B7130, ((u32)D_800B869C[0] - (u32)D_800B7CB0[D_800B7E14]) >> 5);
    func_80060F3C(D_800B7138, ((u32)D_800B86B0 - (u32)D_800B7CC0[D_800B7E14]) / 40);
    func_80060F3C(D_800B7140, ((u32)D_800B86AC - (u32)D_800B7CB8[D_800B7E14]) / 40);
    func_80060F3C(D_800B7148, ((u32)D_800B86B8 - (u32)D_800B7CD0[D_800B7E14]) / 52);
    func_80060F3C(D_800B7150, ((u32)D_800B843C - (u32)D_800B8578[D_800B7E14]) / 20);
    func_80060F3C(D_800B7158, ((u32)D_800B8444 - (u32)D_800B8588[D_800B7E14]) / 24);
    func_80060F3C(D_800B7160, D_800B8624);
}

/* Prints the debug readout of the current D_800BC790 entry and a set of globals. */
void func_80067A7C(void)
{
    int *s0;
    char *fmt;
    int s1;

    if (D_800B868C == 0) {
        int *q = D_800BC790[0];
        s0 = D_800BC130;
        s1 = q[6];
    } else {
        int *q = D_800BC790[D_800B80C0];
        s0 = q + 9;
        s1 = q[6];
    }

    switch (D_800B868C) {
    case 0:
        func_80060F3C(D_80018DDC);
        break;
    case 1:
        func_80060F3C(D_800B7168);
        break;
    case 5:
        func_80060F3C(D_80018DE8);
        break;
    default:
        func_80060F3C(D_800B7170, D_800B80C0);
        break;
    }

    func_80060F3C(D_800B7178, s1);
    func_80060F3C(D_80018DF4, s0[0] >> 11, s0[1] >> 11, s0[2] >> 11);
    func_80060F3C(D_80018E08, s0[4], s0[5], s0[6]);

    fmt = D_800B7180;
    func_80060F3C(fmt, D_800B82C4, D_800B82D0);
    func_80060F3C(fmt, D_800B82DC, D_800B82E4);
    func_80060F3C(fmt, D_800B82F0, D_800B82F4);

    if ((unsigned)(D_800B7D14 - 4) < 2) {
        if (*(int *)0x1F800004 < *(int *)(D_800B8008 + 0x1C)) {
            func_80060F3C(D_80018E1C, D_800B8690);

            func_80060F3C(D_80018E28, D_800B7D8C, abs(D_800B7DD0 / 10) >> 11, D_800B82E8);

            if (D_800B8448 & 8) {
                func_80060F3C(D_80018E38, D_800B7E6C, D_800B7F70,
                              D_800B835C);
            } else {
                func_80060F3C(D_80018E38, D_800B7E6C / 30,
                              D_800B7F70 / 30, D_800B835C / 30);
            }

            func_80060F3C(D_800B7188, D_800BCDD4);
            func_80060F3C(D_800B7190, D_800BCDD8);
            func_80060F3C(D_800B7198, D_800BCDDC[0]);
            func_80060F3C(D_800B71A0, D_800BCDD0[0]);
        }
    }
}

void func_80067D98(void) {
}

void func_80067DA0(void) {
}
