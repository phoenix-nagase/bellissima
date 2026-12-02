#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: 5BD60.c reaches D_800BD1FC and D_800BD200 as scalars
   with lui at each access (plain_externs.txt), this unit as arrays. */
extern int D_800BD1FC[];
extern int D_800BD200[];

void func_8006DB4C(void) {
    R4 r;
    int i;
    r.y = 0;
    r.x = 0;
    r.h = 0x1E0;
    r.w = D_800B80D4;
    for (i = 0; i < 2; i++) {
        ClearImage((RECT *)(&r), 0, 0, 0);
        DrawSync(0);
        VSync(0);
    }
}

/* Runs frames until D_800B84BC becomes 1, then blanks and clears the display
   and returns the next state, D_800B7F8C. */
int func_8006DBBC(void)
{
    RECT r;
    int one;

    one = 1;
    func_8006E624();
    func_8005F508();
    VSync(0);
loop:
    if (D_800B84BC != one) {
        func_8005F508();
        func_8006E5C0();
        func_80067DA0();
        func_80062808();
        func_8006DC88();
        goto loop; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }
    VSync(0);
    SetDispMask(0);
    r.x = r.y = 0;
    r.w = D_800B80D4;
    r.h = 0x1E0;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(2);
    func_80062F54();
    return D_800B7F8C;
}

/* End of frame: saves the scratchpad words 0x00-0x48 to D_800B8228 and loads them from the buffer that slot 3 points to at +0x3C, flips the buffer index D_800B7E14, clears the order tables of the eight 0x6A8-byte slots, resets the per-frame counters and selects the next buffer's tables. */
void func_8006DC88(void) {
    int *save;
    int *src;
    int v7;
    u8 *base;
    u8 *s0;
    u8 *r;
    int d;
    int n;
    int off;
    int s1; /* FAKE(pad): unused local; purpose unknown */
    int s2;
    int s3;
    int s4;
    int s5;
    int v0;
    int v1;
    int i;
    int j;
    u32 *p;
    u32 t;

    func_80063CA0();
    func_80064008();
    D_800B84D4 = 0;
    func_8006E34C();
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
    D_800B84E0 = D_800B84E0 + 1;
    save[16] = *(int *)0x1F800040;
    save[17] = *(int *)0x1F800044;
    save[18] = *(int *)0x1F800048;
    base = D_800B7EC0;
    src = *(int **)(base + 0x1434);
    *(int *)0x1F800000 = src[0];
    *(int *)0x1F800004 = src[1];
    *(int *)0x1F800008 = src[2];
    *(int *)0x1F80000C = src[3];
    *(int *)0x1F800010 = src[4];
    *(int *)0x1F800014 = src[5];
    *(int *)0x1F800018 = src[6];
    v7 = src[7];
    *(int *)0x1F800020 = src[8];
    *(int *)0x1F800024 = src[9];
    *(int *)0x1F800028 = src[10];
    *(int *)0x1F80002C = src[11];
    D_800B8008 = (int)(base + 0x13F8);
    D_800B8228 = (int)src;
    *(int *)0x1F80001C = v7;
    *(int *)0x1F800030 = src[12];
    *(int *)0x1F800034 = src[13];
    *(int *)0x1F800038 = src[14];
    *(int *)0x1F80003C = src[15];
    *(int *)0x1F800040 = src[16];
    *(int *)0x1F800044 = src[17];
    *(int *)0x1F800048 = src[18];
    func_8006E354();
    r = (u8 *)(func_80064000());

    if (*(int *)(D_800B7EC0 + 0x1AA4) & 2) {
        func_800672A4();
    }

    DrawSync(0);

    if (r) {
        func_80065CFC(r);
    }

    D_800B8770 = D_800B8770 + 1;
    D_800B8774 = GetRCnt(0xF2000001);
    D_800B7C8C = D_800B8420;
    VSync(D_800B7D38);
    D_800B8420 = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);

    if (D_800B7E7C == 1) {
        d = (int)D_800BC6F0;
        SetDefDispEnv((DISPENV *)d, D_800B833C >> 8, D_800B8348 >> 8, 0x140, 0xF0);
        PutDispEnv((DISPENV *)d);
    } else {
        PutDispEnv((DISPENV *)D_800B7FF8);
    }

    if (*(int *)(D_800B7EC0 + 0x6AC) & 2) {
        func_800659DC(D_800B7EC0 + 0x6A8);
    }
    if (*(int *)(D_800B7EC0 + 0x13FC) & 2) {
        func_800659DC(D_800B7EC0 + 0x13F8);
    }
    if (*(int *)(D_800B7EC0 + 0xD54) & 2) {
        func_800659DC(D_800B7EC0 + 0xD50);
    }

    for (n = D_800B852C - 1; n >= 0; n--) {
        if (*(int *)((u8 *)D_800B7ECC[n] + 4) & 2) {
            func_800659DC((void *)D_800B7ECC[n]);
        }
    }

    if (*(int *)(D_800B7EC0 + 4) & 2) {
        func_800659DC(D_800B7EC0);
    }

    s4 = 0;
    s5 = 1;
    v0 = *(volatile int *)&D_800B7E14 ^ 1; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    v1 = *(volatile int *)&D_800B82D4;
    s3 = 0;
    D_800B82D4 = 0;
    D_800B7E14 = v0;
    D_800B8360 = v1;

    do {
        s0 = D_800B7EC0 + s3;

        if (*(int *)(s0 + 4) & 0x102) {
            ClearOTagR((void *)*(u32 *)(s0 + D_800B7E14 * 4 + 0x178),
                          *(int *)(s0 + 0xC));

            if (*(int *)(s0 + 4) & 4) {
                s2 = 0;
                off = 0;
                do {
                    p = (u32 *)(off + *(int *)(s0 + D_800B7E14 * 4 + 0x180));
                    if (*p == s5) {
                        ClearOTagR((void *)(p + 4), 2);
                        *(int *)(off + *(int *)(s0 + D_800B7E14 * 4 + 0x180)) = 0;
                    }
                    s2++;
                    off += 0x1C;
                } while (s2 <= 0);
            }

            if (*(int *)(s0 + 4) & 8) {
                ClearOTagR((void *)(s0 + (D_800B7E14 * 4 + 0x568)), 1);
            }

            v1 = *(int *)(s0 + 0x3C);
            *(int *)v1 = *(int *)(v1 + 8);
            v1 = *(int *)(s0 + 0x3C);
            *(int *)(v1 + 4) = *(int *)(v1 + 0xC);

            v1 = *(int *)(s0 + 4);
            if (v1 & 0x100) {
                *(int *)(s0 + 4) = v1 & ~0x100;
            }
        }

        v1 = *(int *)(s0 + 4);
        if (v1 & 0x200) {
            i = D_800B852C;
            *(int *)(s0 + 4) = (v1 & ~0x200) | 3;
            if (i > 0) {
                p = (u32 *)((i << 2) + (int)D_800B7ECC);
                do {
                    t = p[-1];
                    i--;
                    *p = t;
                    *(int *)(t + 8) += 1;
                    p--;
                } while (i > 0);
            }
            D_800B7ECC[0] = (u32)s0;
            v1 = D_800B7ECC[0];
            D_800B852C = D_800B852C + 1;
            *(int *)(v1 + 8) = 0;
        }

        s4++;
        s3 += 0x6A8;
    } while (s4 < 8);

    D_800B85A8 = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    D_800B8624 = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;

    j = D_800B7E14;

    D_800B7FF8 = (int)(D_800BC250 + j * 24);
    D_800B843C = D_800B8578[j];
    D_800B8444 = D_800B8588[j];
    *(char **)D_800B869C = D_800B7CB0[j];
    D_800B86B0 = D_800B7CC0[j];
    D_800B86AC = D_800B7CB8[j];
    D_800B86B8 = D_800B7CD0[j];

    ((void (*)(void *, void *))DrawSyncCallback)((void *)func_800644F4,
                                              (void *)D_800BC250);

}

void func_8006E34C(void) {
}

/* Saves scratchpad words 0..0x48 (all but 0x1C) to the buffer D_800B8228
   points to, loads them from the one at 0x1434 of D_800B7EC0, makes that
   buffer the current one with D_800B8008 at 0x13F8, then calls
   func_800708E8 and func_800666A4. */
void func_8006E354(void)
{
    int *p;
    int *q;

    p = (int *)D_800B8228;

    p[0] = *(int *)0x1F800000;
    p[1] = *(int *)0x1F800004;
    p[2] = *(int *)0x1F800008;
    p[3] = *(int *)0x1F80000C;
    p[4] = *(int *)0x1F800010;
    p[5] = *(int *)0x1F800014;
    p[6] = *(int *)0x1F800018;
    p[8] = *(int *)0x1F800020;
    p[9] = *(int *)0x1F800024;
    p[10] = *(int *)0x1F800028;
    p[11] = *(int *)0x1F80002C;
    p[12] = *(int *)0x1F800030;
    p[13] = *(int *)0x1F800034;
    p[14] = *(int *)0x1F800038;
    p[15] = *(int *)0x1F80003C;
    p[16] = *(int *)0x1F800040;
    p[17] = *(int *)0x1F800044;
    p[18] = *(int *)0x1F800048;

    q = *(int **)((char *)D_800B7EC0 + 0x1434);

    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    D_800B8008 = (int)D_800B7EC0 + 0x13F8;
    D_800B8228 = (int)q;
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];


    func_800708E8();
    func_800666A4();
}

void func_8006E5C0(void) {
    int a;
    int t;
    D_800B81E4 = 0;
    if (D_800B7D78 != 0) {
        D_800B81E4 = D_800B7D78;
        D_800B8220 = 0;
    } else {
        a = D_800B7FB0;
        if (a != 0) {
            t = D_800B8220;
            D_800B8220 = t + 1;
            if (t + 1 >= 10 && ((t - 9) & 3) == 0) {
                D_800B81E4 = a;
            }
        }
    }
}

/* Initialises the display, sets up the packet buffers and installs the vertical-blank callback. */
void func_8006E624(void) {
    int v[8];
    int i;
    int t;
    int k;
    func_8006E760();
    func_8006C8C8();
    func_8006E824();
    func_800637BC();
    func_8006EB04();
    k = 3;
    for (i = 7; i >= 0; i--) {
        v[i] = k;
    }
    v[3] = 0x880;
    func_80065034(D_800B80D4, D_800B8058, 8, (int)v);
    func_8006EB0C();
    func_80065834();
    VSyncCallback((int)func_800644A4);
    func_8006E70C();
    func_80070540();
    t = D_800B7E14 * 92 + 0x40;
    PutDrawEnv(D_800B8008 + t);
    PutDispEnv((DISPENV *)D_800B7FF8);
    SetDispMask(1);
}

void func_8006E70C(void) { int v[4]; v[0] = 0x1C; v[1] = 0x17; v[2] = 0x1D; v[3] = 0x20; func_80068F54(v, 4); func_80068DD4(0, 0x800, 0x100); }

void func_8006E760(void) { D_800B7E60 = 1; D_800B80D4 = 0x140; D_800B82F4 = 0; D_800B82F0 = 0; D_800B82E4 = 0; D_800B82DC = 0; D_800B82D0 = 0; D_800B82C4 = 0; D_800B8058 = 0x1E0; D_800B7F28 = D_800B8188; }

/* Allocates a buffer of the size at offset D_800B7F28 of D_800BF6A0 (rounded
   down to a word), stores the two section pointers its header gives in
   D_800BC0F0 and moves D_800B7F28 back by the header's first minus fourth
   word. */
void func_8006E7A0(void)
{
    char *buf;
    int i;

    buf = func_8006452C(*(unsigned int *)(D_800BF6A0 + D_800B7F28) >> 2 << 2);
    for (i = 0; i < 2; i++)
        D_800BC0F0[i] = buf + ((int *)buf)[i + 2];
    do { /* FAKE(block): kept from the matched draft; purpose unknown */
        D_800B7F28 -= ((int *)buf)[0] - ((int *)buf)[3];
    } while (0);
}

/* Sets up the two display environments, the geometry offset and the two
   0x4000-byte buffers of D_800BC250, then allocates the six per-buffer
   primitive lists (the 0x20-byte one sized by D_800B8558) and writes the
   length and code bytes of the 0x28- and 0x34-byte primitives. */
void func_8006E824(void)
{
    int i;
    int size;
    int mode;
    int idx;
    char *a, *b, *c, *d, *e, *f;
    char **p0, **p1, **p2, **p3, **p4, **p5, **base, **q;

    SetDefDispEnv((DISPENV *)D_800BC268, 0, 0, D_800B80D4, D_800B8058);

    if (D_800B7E60 == 0) {
        SetDefDispEnv((DISPENV *)(D_800BC268 - 0x18), 0,
                      D_800B8058, D_800B80D4, D_800B8058);
    } else {
        SetDefDispEnv((DISPENV *)(D_800BC268 - 0x18), 0,
                      0, D_800B80D4, D_800B8058);
        D_800BC278[0] = 1;
        D_800BC260[0] = 1;
    }

    func_8007A2DC();
    SetGeomOffset(D_800B80D4 / 2, D_800B8058 / 2);
    func_800A3DD4(0x180);
    D_800B85A8 = 0;

    for (i = 0; i < 2; i++)
        ((T800BC250 *)D_800BC250)[i].field = func_8006452C(0x4000);

    mode = 4;
    p5 = D_800B7CD0;
    base = p5;
    p4 = D_800B7CB8;
    p3 = D_800B7CC0;
    p2 = D_800B7CB0;
    p1 = D_800B8588;
    p0 = D_800B8578;

top:
    if (D_800B8558 == mode)
        size = 0x600;
    else
        size = 0x9E8;

    *p0 = func_8006452C(0);
    *p1 = func_8006452C(0);
    *p2 = func_8006452C(size << 5);
    *p3 = func_8006452C(0);
    *p4 = func_8006452C(0x5000);
    *p5 = func_8006452C(0x6800);
    /* FAKE(dead): never entered: the first list is allocated with no entries. (The
       loop still has to be here; an empty do { } while (0) gives the same
       code.) */
    for (size = 0; size < 0; size++) {
        p0[0][size * 0x14 + 3] = 4;
        p0[0][size * 0x14 + 7] = 0x20;
    }

    size = 0;
    q = p4;
    for (; size < 0x200; size++) {
        q[0][size * 0x28 + 3] = 9;
        q[0][size * 0x28 + 7] = 0x34;
    }
    size = 0;
    q = p5;
    for (; size < 0x200; size++) {
        q[0][size * 0x34 + 3] = 0xC;
        q[0][size * 0x34 + 7] = 0x3C;
    }
    p5++;
    p4++;
    p3++;
    p2++;
    p1++;
    p0++;
    if ((int)p5 < (int)(base + 2))
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    idx = D_800B7E14;
    a = D_800B8578[idx];
    b = D_800B8588[idx];
    c = D_800B7CB0[idx];
    d = D_800B7CC0[idx];
    e = D_800B7CB8[idx];
    f = D_800B7CD0[idx];
    D_800B843C = a;
    D_800B8444 = b;
    D_800B869C[0] = (POLY_FT3 *)c;
    D_800B86B0 = d;
    D_800B86AC = e;
    D_800B86B8 = f;
}

void func_8006EB04(void) {
}

/* Initialises the draw-slot records of the frame's packet buffers (mode words, size and offset fields), points each slot's source record at D_800B8110 + 0x48 and copies it into the scratchpad words 0x10-0x48, then sets up the two semi-transparent sprite strips. */
void func_8006EB0C(void)
{
    int *fp;
    int *a0;
    int *t9;
    int *p;
    char *cp;
    int a1;
    int *q;
    int *xp;
    int e1;
    int c1;
    int d1;
    int a2;
    int a3;
    int t0;
    int t1;
    int s1;
    int s2;

    a2 = 7;
    t1 = 3;
    fp = (int *)D_800B7EC0;
    a3 = D_800B80D4;
    t0 = D_800B8058;
    a1 = (int)D_800B8110;
    a0 = fp;
    t9 = (int *)fp[15];
    D_800B8008 = (int)fp;
    fp[1] = a2;
    fp[4] = 0;
    fp[5] = 0;
    fp[6] = a3;
    fp[7] = t0;
    fp = (int *)((char *)fp + 0x6A8);
    D_800B8228 = (int)t9;
    t9 = (int *)fp[15];
    fp[1] = t1;
    fp[4] = 0;
    fp[5] = 0;
    fp[6] = a3;
    fp[7] = t0;
    D_800B8228 = (int)t9;

    /* block 2: first context at a0 */
    t9 = (int *)a0[0x1434 / 4];
    e1 = a1 + 0x48;
    a0[0x13FC / 4] = a2;
    a0[0x1408 / 4] = 0;
    a0[0x140C / 4] = 0;
    a0[0x1410 / 4] = a3;
    a0[0x1414 / 4] = t0;
    t9[5] = e1;
    t9[6] = t1;
    xp = (int *)((int *)t9[5])[3];
    *(volatile int *)&D_800B8008 = (int)fp; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    fp = (int *)((char *)a0 + 0x13F8);
    D_800B8008 = (int)fp;
    D_800B8228 = (int)t9;
    t9[7] = xp[6];
    t9[8] = ((int *)t9[5])[2];
    t9[9] = ((int *)((int *)t9[5])[3])[5];
    t9[14] = ((int *)((int *)t9[5])[4])[5];
    t9[10] = ((int *)((int *)t9[5])[3])[2];
    t9[15] = ((int *)((int *)t9[5])[4])[2];
    t9[11] = ((int *)((int *)t9[5])[3])[3];
    t9[12] = ((int *)((int *)t9[5])[3])[4];
    t9[13] = ((int *)t9[5])[0];
    t9[16] = ((int *)((int *)t9[5])[4])[3];
    t9[17] = ((int *)((int *)t9[5])[4])[4];
    t9[18] = ((int *)t9[5])[1];
    *(int *)0x1F800014 = t9[5];
    *(int *)0x1F800018 = t9[6];
    *(int *)0x1F80001C = t9[7];
    *(int *)0x1F800024 = t9[9];
    *(int *)0x1F800028 = t9[10];
    *(int *)0x1F800020 = t9[8];
    *(int *)0x1F80002C = t9[11];
    *(int *)0x1F800030 = t9[12];
    *(int *)0x1F800034 = t9[13];
    *(int *)0x1F800038 = t9[14];
    *(int *)0x1F80003C = t9[15];
    *(int *)0x1F800040 = t9[16];
    *(int *)0x1F800044 = t9[17];
    *(int *)0x1F800048 = t9[18];
    *(int *)0x1F800010 = a2;

    /* block 3: context at a0 + 0xD8C */
    t9 = (int *)a0[0xD8C / 4];
    a0[0xD54 / 4] = a2;
    a0[0xD60 / 4] = 0;
    a0[0xD64 / 4] = 0;
    a0[0xD68 / 4] = a3;
    a0[0xD6C / 4] = t0;
    t9[5] = e1;
    t9[6] = t1;
    t9[7] = ((int *)((int *)t9[5])[3])[6];
    t9[8] = ((int *)t9[5])[2];
    t9[9] = ((int *)((int *)t9[5])[3])[5];
    t9[14] = ((int *)((int *)t9[5])[4])[5];
    t9[10] = ((int *)((int *)t9[5])[3])[2];
    fp = (int *)((char *)a0 + 0xD50);
    D_800B8008 = (int)fp;
    D_800B8228 = (int)t9;
    t9[15] = ((int *)((int *)t9[5])[4])[2];

    /* block 4 */
    t9[11] = ((int *)((int *)t9[5])[3])[3];
    t9[12] = ((int *)((int *)t9[5])[3])[4];
    t9[13] = ((int *)t9[5])[0];
    t9[16] = ((int *)((int *)t9[5])[4])[3];
    t9[17] = ((int *)((int *)t9[5])[4])[4];
    t9[18] = ((int *)t9[5])[1];
    *(int *)0x1F800014 = t9[5];
    *(int *)0x1F800018 = t9[6];
    *(int *)0x1F80001C = t9[7];
    *(int *)0x1F800024 = t9[9];
    *(int *)0x1F800028 = t9[10];
    *(int *)0x1F800020 = t9[8];
    *(int *)0x1F80002C = t9[11];
    *(int *)0x1F800030 = t9[12];
    *(int *)0x1F800034 = t9[13];
    *(int *)0x1F800038 = t9[14];
    *(int *)0x1F80003C = t9[15];
    *(int *)0x1F800040 = t9[16];
    *(int *)0x1F800044 = t9[17];
    *(int *)0x1F800048 = t9[18];
    *(int *)0x1F800010 = 1;

    /* block 5: pending sprite/prim setup at a0 + 0x1AA0 */
    fp = (int *)((char *)a0 + 0x1AA0);
    s2 = 0x188;
    s1 = 0;
    D_800B8008 = (int)fp;
    t9 = (int *)a0[0x1ADC / 4];
    a0[0x1AA4 / 4] = 12;
    a0[0x1AB8 / 4] = 0x50;
    a0[0x1ABC / 4] = 0x60;
    a0[0x1AB0 / 4] = 2;
    a0[0x1AB4 / 4] = 0x20;
    a0[0x1AD4 / 4] = (int)func_8006728C;
    D_800B8228 = (int)t9;
    a0[0x1AA4 / 4] = a0[0x1AA4 / 4] | 0x40;

    cp = (char *)fp;
    for (s1 = 0; s1 < 2; s1++) {
        cp[s1 * 16 + 0x18C] = 0;
        cp[s1 * 16 + 0x18D] = 0;
        cp[s1 * 16 + 0x18E] = 0;
        SetSemiTrans((char *)fp + s2, 1);
        s2 += 0x10;
    }

    /* block 6: at D_800B8228 */
    c1 = (int)D_800B8110;
    q = (int *)D_800B8228;
    q[5] = c1 + 0x48;
    q[6] = 3;
    q[7] = ((int *)((int *)q[5])[3])[6];
    q[8] = ((int *)q[5])[2];
    q[9] = ((int *)((int *)q[5])[3])[5];
    q[14] = ((int *)((int *)q[5])[4])[5];
    q[10] = ((int *)((int *)q[5])[3])[2];
    q[15] = ((int *)((int *)q[5])[4])[2];
    q[11] = ((int *)((int *)q[5])[3])[3];
    q[12] = ((int *)((int *)q[5])[3])[4];
    q[13] = ((int *)q[5])[0];
    q[16] = ((int *)((int *)q[5])[4])[3];
    q[17] = ((int *)((int *)q[5])[4])[4];
    q[18] = ((int *)q[5])[1];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];

    /* block 7: second primitive set at D_800B7EC0 */
    c1 += 0x18;
    p = (int *)D_800B7EC0;
    t9 = (int *)p[0x2184 / 4];
    p[0x214C / 4] = 12;
    p[0x2158 / 4] = 0xA0;
    p[0x215C / 4] = 0x78;
    p[0x2160 / 4] = 0x48;
    p[0x2164 / 4] = D_800B7F38 * 12;
    t9[5] = c1;
    d1 = 1;
    t9[6] = d1;
    t9[7] = ((int *)((int *)t9[5])[3])[6];
    t9[8] = ((int *)t9[5])[2];
    t9[9] = ((int *)((int *)t9[5])[3])[5];
    fp = (int *)((char *)p + 0x2148);
    *(int *)0x1F800010 = d1;
    D_800B8008 = (int)fp;
    D_800B8228 = (int)t9;
    t9[14] = ((int *)((int *)t9[5])[4])[5];
    t9[10] = ((int *)((int *)t9[5])[3])[2];
    t9[15] = ((int *)((int *)t9[5])[4])[2];
    t9[11] = ((int *)((int *)t9[5])[3])[3];
    t9[12] = ((int *)((int *)t9[5])[3])[4];
    t9[13] = ((int *)t9[5])[0];
    t9[16] = ((int *)((int *)t9[5])[4])[3];
    t9[17] = ((int *)((int *)t9[5])[4])[4];
    t9[18] = ((int *)t9[5])[1];
    *(int *)0x1F800014 = t9[5];
    *(int *)0x1F800018 = t9[6];
    *(int *)0x1F80001C = t9[7];
    *(int *)0x1F800024 = t9[9];
    *(int *)0x1F800028 = t9[10];
    *(int *)0x1F800020 = t9[8];
    *(int *)0x1F80002C = t9[11];
    *(int *)0x1F800030 = t9[12];
    *(int *)0x1F800034 = t9[13];
    *(int *)0x1F800038 = t9[14];
    *(int *)0x1F80003C = t9[15];
    *(int *)0x1F800040 = t9[16];
    *(int *)0x1F800044 = t9[17];
    *(int *)0x1F800048 = t9[18];
    p[0x214C / 4] = p[0x214C / 4] | 0x40;

    /* final clear loop over fp */
    cp = (char *)fp;
    for (s1 = 0; s1 < 2; s1++) {
        cp[s1 * 16 + 0x18C] = 0;
        cp[s1 * 16 + 0x18D] = 0;
        cp[s1 * 16 + 0x18E] = 0;
    }
}

/* Resets the menu state: widths 0x140 and 0x50, counters cleared, and
   D_800B82BC 0 when word 0x6F of D_800B863C is positive, else 2. */
void func_8006F37C(void)
{
    D_800B810C = 0x140;
    D_800B8364 = 1;
    D_800B8574 = 0;
    D_800B8528 = 0;
    D_800B8178 = 0x50;
    D_800B8180 = 0x140;
    if (D_800B863C[0x1BC / 4] > 0)
        D_800B82BC = 0;
    else
        D_800B82BC = 2;
    D_800B83D4 = 0;
    D_800B8070 = 0;
    D_800B7C58 = 0;
    D_800B83BC = 0;
}

/* Allocates the menu's primitive buffers, one of each per draw buffer, and
 * fills in their constant fields: 3 background quads (D_800B7EE0), 48 tiles
 * cut 32x63 from an 8-column texture grid (D_800B7C80), 4 quads of which the
 * last is a full-width strip (D_800B8130), one quad each in D_800B84F4 and
 * D_800B85CC, and 1024 green lines (D_800B8538). */
void func_8006F3D8(void)
{
    int i, j;
    int u, v;
    PolyFT4W *p;
    LINE_F2 *l;

    for (i = 0; i < 2; i++)
        D_800B7EE0[i] = func_8006452C(0x78);
    for (i = 0; i < 2; i++)
        D_800B7C80[i] = (POLY_FT4 *)func_8006452C(0x780);
    for (i = 0; i < 2; i++)
        D_800B8130[i] = (POLY_FT4 *)func_8006452C(0xA0);
    D_800B85CC = func_8006452C(0x50);
    D_800B84F4 = func_8006452C(0x50);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = (PolyFT4W *)(D_800B7EE0[i] + j * 0x28);
            p->tag = 0x09000000;
            p->code = 0x2C808080;
            p->clut = 0x7850;
            p->tpage = 0x8E;
            if (j == 0) {
                setUVWH(p, 0, 0, 0x7C, 0x40);
                setXYWH(p, 0x8D, 0xF4, 0x7C, 0x40);
            } else if (j == 1) {
                setUVWH(p, 0x7C, 0, 0x83, 0x74);
                setXYWH(p, 0x98, 0x1A, 0x83, 0x74);
            } else {
                setUVWH(p, 0, 0x74, 0xFF, 0x66);
                setXYWH(p, 0x1C, 0x8E, 0xFF, 0x66);
            }
        }

        for (j = 0; j < 0x30; j++) {
            p = (PolyFT4W *)&D_800B7C80[i][j];
            p->tag = 0x09000000;
            p->code = 0x2C808080;
            if ((j & 0xF) >= 8) {
                p->tpage = 0x8A;
                p->clut = 0x7890;
            } else {
                p->tpage = 0x88;
                p->clut = 0x7890;
            }
            u = (j << 5) & 0xE0;
            v = (j & 0xF0) << 2;
            if (u == 0xE0) {
                setUVWH(p, u, v, 0x1F, 0x3F);
            } else {
                setUVWH(p, u, v, 0x20, 0x3F);
            }
        }

        for (j = 0; j < 4; j++) {
            p = (PolyFT4W *)&D_800B8130[i][j];
            p->tag = 0x09000000;
            p->code = 0x2C808080;
            if (j < 3) {
                SetSemiTrans(p, 1);
                p->tpage = 0x28;
                p->clut = 0x7A8E;
                setUVWH(p, 0, 0xC0, 0xFF, 0x3F);
            } else {
                p->tpage = 0x88;
                p->clut = 0x7890;
                setUVWH(p, 0, 0xBE, 1, 1);
                setXYWH(p, 0, 0x1B6, 0x140, 0x2A);
            }
        }

        p = (PolyFT4W *)(D_800B84F4 + i * 0x28);
        p->tag = 0x09000000;
        p->code = 0x2C808080;
        p->tpage = 0x18;
        p->clut = 0x7915;
        setUVWH(p, 0, 0, 0x50, 0x14);
        setXYWH(p, 0x7A, 0x198, 0x50, 0x14);

        p = (PolyFT4W *)(D_800B85CC + i * 0x28);
        p->tag = 0x09000000;
        p->code = 0x2C606060;
        p->tpage = 0x18;
        p->clut = 0x7A8E;
        setUVWH(p, 0, 0x40, 0xE4, 0x10);
        setXYWH(p, 0x2E, 0x1B8, 0xE4, 0x10);
    }

    for (i = 0; i < 2; i++) {
        D_800B8538[i] = (int)func_8006452C(0x4000);
        for (j = 0; j < 0x400; j++) {
            l = &((LINE_F2 *)D_800B8538[i])[j];
            SetLineF2(l);
            ((u8 *)l)[4] = 0;
            ((u8 *)l)[5] = 0xFF;
            ((u8 *)l)[6] = 0;
        }
    }
}

/* Per-frame fade step: starts the sequence through func_800700B8 while idle; otherwise
 * sets the brightness of three quads, links them and two more into the ordering
 * table, advances D_800B8574 and runs func_8006FB6C. Returns D_800B82BC. */
int func_8006F990(void)
{
    u32 *ot;
    u32 *p;
    int color;
    int i;
    int c;
    int off;

    ot = (u32 *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 8);

    if (D_800B82BC == 0) {
        D_800B82BC = func_800700B8();
        if (D_800B7D78 != 0) {
            D_800B7D78 = 0;
            D_800B82BC = 1;
            D_800B8574 = 0;
        }
    } else {
        color = D_800B8574;
        if (color < 0)
            color = 0;
        if (color >= 0x100)
            color = 0x80;

        for (i = 0; i < 3; i++) {
            p = (u32 *)(D_800B7EE0[D_800B7E14] + i * 0x28);
            ((u8 *)p)[4] = color;
            ((u8 *)p)[5] = color;
            ((u8 *)p)[6] = color;
            addPrim(ot, p);
        }

        c = D_800B8574;
        D_800B8574 = c + 1;
        if ((unsigned)(c - 0x80) < 0x7F)
            D_800B8574 = c + 8;

        off = D_800B7E14 * 0x28;
        p = (u32 *)(D_800B85CC + off);
        addPrim(ot, p);

        p = (u32 *)(D_800B84F4 + off);
        addPrim(ot, p);

        if (D_800B82BC == 1)
            func_80098258(0);
        if (D_800B82BC > 0)
            func_8006FB6C();
    }

    return D_800B82BC;
}

/* Places the 48 scrolling tiles and four more textured quads, with brightness from D_800B8574, links the visible ones into the ordering table and advances the two scroll counters. */
void func_8006FB6C(void)
{
    int unused[4]; /* FAKE(pad): frame size */
    int i;
    int mode;
    int x;
    int y;
    int z;
    int v;
    POLY_FT4 *p;
    int *q;

    mode = D_800B8574 - 0x100;
    if (mode < 0)
        mode = 0;
    if (mode >= 0x41)
        mode = 0x40;

    q = D_800BD1F8;
    q[0] = 0;
    D_800BD1FC[0] = -0x26C;
    D_800BD200[0] = -0x172;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    D_800BD218[0] = 0;

    SetGeomOffset(0xA0, 0x15C);
    func_800A3DD4(0x180);

    ((void (*)(int *))func_80093C60)(q - 8);
    func_80093E8C(q - 8, q);
    SetTransMatrix(q - 8);
    SetRotMatrix(q - 8);

    for (i = 0; i < 0x30; i++) {
        p = D_800B7C80[D_800B7E14] + i;
        if (func_8006FF78((short *)p, (D_800B83BC + ((i & 0xF) << 5)) & 0x1FF,
                          (i & 0xF0) << 2) != 1) {
            p->tag.r0 = mode;
 p->tag.g0 = mode;
 p->tag.b0 = mode;
            addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 3, p);
        }
    }

    p = D_800B8130[D_800B7E14] + 3;
    p->tag.r0 = mode;
 p->tag.g0 = mode;
 p->tag.b0 = mode;
    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 4, p);

    mode = mode >> 2;

    for (i = 0; i < 3; i++) {
        p = D_800B8130[D_800B7E14] + i;
        p->tag.r0 = mode;
 p->tag.g0 = mode;
 p->tag.b0 = mode;

        if (i == 0) {
            y = D_800B7C58;
            z = 0;
            x = 0x140 - y;
        } else if (i == 1) {
            v = D_800B7C58;
            y = v + 0xFF;
            if (y >= 0x1FE)
                y = v - 0xFF;
            x = 0x140 - y;
            z = 0;
        } else if (i == 2) {
v = D_800B7C58; if (v < 0xFF) x = v; else x = v - 0xFF;
            y = 0;
            z = 0xFF - x;
        }

        if (x >= 0xFF)
            x = 0xFF;

        if (x > 0) {
            p->x0 = y; p->y0 = 0; p->x1 = y + x; p->y1 = 0; p->x2 = y; p->y2 = 0x80; p->x3 = y + x; p->y3 = 0x80;
            p->u0 = z; p->v0 = 0xC0; p->u1 = z + x; p->v1 = 0xC0; p->u2 = z; p->v2 = 0xFF; p->u3 = z + x; p->v3 = 0xFF;
            addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2, p);
        }
    }

    if (!(D_800B7FA8 & 1))
        D_800B83BC = D_800B83BC + 1;

    D_800B7C58 = D_800B7C58 + 1;
    if (D_800B83BC >= 0x200)
        D_800B83BC = 0;
    if (D_800B7C58 >= 0x1FE)
        D_800B7C58 = 0;

    SetGeomOffset(0xA0, 0xF0);
}

int func_8006FF78(short *s, int x, int y)
{
    short in[4][4];
    short out[4][2];
    int p, q;
    int i;

    x -= 0x100;
    x = x * 3;
    y -= 0x78;
    y = y * 3;
    in[0][0] = x;
    in[0][1] = y;
    in[0][2] = 0;
    in[1][0] = x + 0x60;
    in[1][1] = y;
    in[1][2] = 0;
    in[2][0] = x;
    in[2][1] = y + 0xC0;
    in[2][2] = 0;
    in[3][0] = x + 0x60;
    in[3][1] = y + 0xC0;
    in[3][2] = 0;
    for (i = 0; i < 4; i++)
        RotTransPers(in[i], out[i], &p, &q);
    s[4] = out[0][0];
    s[5] = out[0][1];
    s[8] = out[1][0];
    s[9] = out[1][1];
    s[12] = out[2][0];
    s[13] = out[2][1];
    s[16] = out[3][0];
    s[17] = out[3][1];
    if (s[16] < 0 || s[12] > 0x140)
        return 1;
    return 0;
}

/* Steps a two-phase sequence driven by D_800B8070 and the counter
   D_800B8528; returns 1 when it has finished. */
int func_800700B8(void)
{
    int s0;
    int s1;
    int flag;
    int r;

    func_80098258(0x10);
    flag = *(int *)(D_800B71A8 + 0x34);
    D_800B7E3C = 0;

    if (flag & 1) {
        r = func_80070258(0, D_800B8070, D_800B8528);
        s0 = 0x118 - D_800B8528;
        if (s0 < 0)
            s0 = 0;

        if (D_800B8070 == 0)
            func_80070258(1, 2, s0);
        else
            func_80070258(1, 1, D_800B8528);

        if (r == 1) {
            D_800B83D4++;
            if (D_800B83D4 == 0x18) {
                D_800B8070 = 1;
                D_800B8528 = 0;
            }
            return 0;
        }

        if (D_800B8070 == 0) {
            D_800B8528++;
        } else if (D_800B8070 == 1 && D_800B8528 >= 0x80) {
            D_800B8070 = 0;
            D_800B8528 = 0;
            D_800B8574 = 0;
            D_800B83D4 = 0;
            return 1;
        }

        D_800B8528++;
        return 0;
    } else {
        s0 = 0x78 - D_800B8528;
        if (s0 >= 0)
            s1 = 1;
        else {
            s0 = 0;
            s1 = 2;
        }
        func_80070258(0, s1, s0);
        func_80070258(1, s1, s0);
        D_800B8528++;
        D_800B8574 += 2;
        return D_800B8528 >= 0xA8;
    }
}

/* Queues the line primitives of shape idx (D_800B81B0[idx]: point count,
   line count, packed x/y points, then index pairs) into the ordering table,
   up to scale lines in mode 0; modes 1 and 2 stretch the points by scale.
   Lines off the 320x480 area are skipped. Returns 1 when the shape's lines
   run out before the limit, 0 otherwise. */
int func_80070258(int idx, int mode, int scale)
{
    int *s;
    int *tab;
    short *p;
    int n;
    int n1;
    int limit;
    int i;

    s = (int *)D_800B81B0[idx];
    tab = s + 2;
    n1 = s[1];
    n = s[0];
    limit = n1;
    p = (short *)(s + (n + 2));
    if (mode == 0)
        limit = scale;
    for (i = 0; i < limit; i++) {
        int q1;
        int q2;
        short x1;
        short x2;
        short y1;
        short y2;
        int b1;
        int b2;
        u32 *prim;

        if (i >= n1)
            return 1;

        q1 = tab[p[i * 2]];
        q2 = tab[p[i * 2 + 1]];
        prim = (u32 *)(D_800B8538[D_800B7E14] + (D_800B7E3C << 4));

        x1 = q1;
        x2 = q2;

        if (mode == 1) {
            int d = (short)q1 * scale;
            x2 = q1 + (d >> 2);
            x1 = x2;
        } else if (mode == 2) {
            x1 = q1 + (((short)q1 * scale) >> 4);
            x2 = q2 + (((short)q2 * scale) >> 4);
        }

        x1 += 0xA0;
        x2 += 0xA0;

        if (x1 < 0x141 && x2 < 0x141 &&
            x1 >= 0 && x2 >= 0) {
            b1 = q1 >> 16;
            b2 = q2 >> 16;
            y1 = b1;
            y2 = b2;

            if (mode == 1) {
                int d = b1 * scale;
                y2 = b1 + (d >> 2);
                y1 = y2;
            } else if (mode == 2) {
                y1 = b1 + ((b1 * scale) >> 4);
                y2 = b2 + ((b2 * scale) >> 4);
            }

            y1 += 0xC8;
            y2 += 0xC8;

            if (y1 < 0x1E1 && y2 < 0x1E1 &&
                y1 >= 0 && y2 >= 0) {
                ((short *)prim)[4] = x1;
                ((short *)prim)[5] = y1;
                ((short *)prim)[6] = x2;
                ((short *)prim)[7] = y2;

                setaddr(prim, getaddr(*(u32 **)((u8 *)(D_800B7E14 * 4 + D_800B8008) + 0x178) + 1));
                setaddr(*(u32 **)((u8 *)(D_800B7E14 * 4 + D_800B8008) + 0x178) + 1, prim);
                D_800B7E3C = D_800B7E3C + 1;
            }
        }
    }

    return 0;
}

void func_800704F8(void) { func_80070520(); func_8007EE0C(); }

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_80072FC0 untouched, in the same register. */
void func_80070520(int pad) {
    func_80072FC0(pad);
}

/* Points D_800B863C into the D_800B71A8 block, runs func_8007310C, clears
   flag bits 0x1000 and 0x2000 (calling func_8007F1CC) if 0x1000 was set,
   picks D_800B8518 from bit 0x400 and the word at 0x8A4, runs the per-mode
   setup calls and, for mode 0 with D_800B82BC == 2, two func_80068DD4
   calls. */
void func_80070540(void)
{
    int tmp;
    int *q;
    int *r;
    int m;
    int k;

    D_800B8280 = 1;
    D_800B863C = (int *)(D_800B71A8 + 0xC14);
    func_8007310C();

    q = (int *)D_800B71A8;
    tmp = q[0x4C / 4];
    if (tmp & 0x1000) {
        m = tmp & ~0x1000;
        q[0x4C / 4] = m & ~0x2000;
        q[0x8A4 / 4] = 0;
        func_8007F1CC((char *)D_800B863C);
    }

    r = (int *)D_800B71A8;
    if (r[0x4C / 4] & 0x400) {
        D_800B8518 = 1;
        r[0x8A4 / 4] = 0;
    } else {
        k = r[0x8A4 / 4];
        if (k == 1) {
            r[0x8A4 / 4] = 0;
            D_800B8518 = 6;
        } else if (k != 0) {
            D_800B8518 = 7;
        } else {
            D_800B8518 = 0;
        }
    }
    D_800B8364 = 1;

    func_80072F60();
    func_800706A0();
    func_80098164();
    func_800736B8();
    func_80077518();
    func_80098A6C();
    func_8006F37C();

    if (D_800B8518 == 0 && D_800B82BC == 2) {
        func_80068DD4(0, 0x800, 0x100);
        func_80068DD4(1, 0, 0);
    }
    D_800B85E4 = 0;
}

void func_800706A0(void) { func_8006F3D8(); func_800706F8(); func_80080AB0(); func_8007FEE4(); func_800738C0(); func_80080904(); func_800733D8(); func_8007B874(); }

/* Allocates two buffers of four textured quads (one per draw buffer) and
 * fills them in: three 80x16 labels stacked at x 120, cut from one row of
 * the texture page, and a fourth quad left without coordinates. */
void func_800706F8(void)
{
    int i, j;
    POLY_FT4 *p;

    for (i = 0; i < 2; i++)
        D_800B85C0[i] = func_8006452C(0xA0);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p = (POLY_FT4 *)(D_800B85C0[i] + j * 0x28);
            ((u32 *)p)[0] = 0x09000000;
            ((u32 *)p)[1] = 0x2C808080;
            p->tpage = 0x38;
            SetSemiTrans(p, 1);

            if (j < 3) {
                p->clut = 0x7A8E;
                if (j == 0) {
                    setUVWH(p, 0, 0x30, 0x50, 0x10);
                    setXYWH(p, 0x78, 0x144, 0x50, 0x10);
                } else if (j == 1) {
                    setUVWH(p, 0x50, 0x30, 0x50, 0x10);
                    setXYWH(p, 0x78, 0x15C, 0x50, 0x10);
                } else if (j == 2) {
                    setUVWH(p, 0xA0, 0x30, 0x50, 0x10);
                    setXYWH(p, 0x78, 0x173, 0x50, 0x10);
                }
            } else {
                p->clut = 0x7A8D;
            }
        }
    }
}
