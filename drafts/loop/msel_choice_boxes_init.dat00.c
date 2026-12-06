/* deepseek/deepseek-v4.1-flash, round 2 of 8: size differs: retail 280, built 276 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern unsigned char msel_choice_missions[2];

typedef struct {
    u8  pad00;
    u8  f1;
    u8  f2;
    u8  f3;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8  f10;
    u8  f11;
    u8  pad12;
    u8  f13;
    s16 f14;
    s16 f16;
    s16 f18;
    u8  pad1A[2];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
    s16 f26;
} T70;

void msel_choice_boxes_init(void)
{
    int i, off;
    int c3, c14, c28, c3c;
    int v, w;
    T70 *p, *q, *r;
    char *base;
    int *tbl;
    int idx;

    i = 4;
    c3 = 3;
    c14 = 0x14;
    c28 = 0x28;
    c3c = 0x3C;
    off = 0xB0;

    for (; i < 6; i++, off += 0x2C) {
        p = (T70 *)(win_recs + off);
        p->f2 = c3;

        p = (T70 *)(win_recs + off);
        v = 0x118;
        p->f1C = v;
        v = 8;
        p->f10 = v;

        q = (T70 *)(win_recs + off);
        v = 7;

        p->f20 = c14;
        p->f4 = c14;
        p->f22 = c28;
        p->f6 = c28;
        p->f8 = c3c;
        p->f24 = c3c;
        p->fA = c28;
        p->f26 = c28;
        p->f18 = c14;
        p->f1E = c28;
        p->fC = 0;
        p->fE = v;

        w = 0xC;
        q->f11 = w;

        p = (T70 *)(win_recs + off);
        p->f13 = 0;

        r = (T70 *)(win_recs + off);
        w = 0xA;
        r->f3 = w;
        r->f14 = 0;
        r->f16 = 0;

        p = (T70 *)(win_recs + off);
        p->f1 = 0;
    }

    base = (char *)win_recs;
    *(s16 *)(base + 0xCA) = 0x64;
    *(s16 *)(base + 0xF6) = 0xA0;

    idx = msel_choice_missions[0];
    tbl = (int *)msel_choice_names;
    *(int *)(base + 0xD8) = tbl[idx];

    idx = msel_choice_missions[1];
    *(int *)(base + 0x104) = tbl[idx];
}
