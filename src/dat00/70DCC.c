#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/inline_c.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: other units reach D_800B83E8 as a scalar with $gp; this
   one indexes it with lui. */
extern unsigned char D_800B83E8[];

/* Declared per unit: 5BD60.c reaches D_800BD1FC and D_800BD200 as scalars
   with lui at each access (plain_externs.txt), this unit as arrays. */
extern int D_800BD1FC[];
extern int D_800BD200[];

/* Declared per unit: 62720.c reaches D_800B8040 as a scalar with $gp and its
   second word with lui; this unit indexes it. */
extern int D_800B8040[];
/* Corner fields of a quad from its top-left and size (func_8009BE7C).
   SETBOX assigns the caller's x0 and y0. */
#define SETBOX(p, X0, Y0, W, H) \
    x0 = (X0); \
    y0 = (Y0); \
    p->x0 = x0; \
    p->y0 = y0; \
    p->x1 = x0 + (W); \
    p->y1 = y0; \
    p->x2 = x0; \
    p->y2 = y0 + (H); \
    p->x3 = x0 + (W); \
    p->y3 = y0 + (H)
#define SETUV(p, U, V, W, H) \
    p->u0 = (U); \
    p->v0 = (V); \
    p->u1 = (U) + (W); \
    p->v1 = (V); \
    p->u2 = (U); \
    p->v2 = (V) + (H); \
    p->u3 = (U) + (W); \
    p->v3 = (V) + (H)
#define OTP (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178))
#define SH(p, o) (*(short *)((char *)(p) + (o)))
#define SX(p, o) ((short)*(u16 *)((char *)(p) + (o)) >> 7)
#define STEP_UP()                                                         \
    if (++D_800B8330 == ((N12F8 *)D_800B7EFC)->n) {                  \
        if (D_800B7D78 & 0x4000000) {                                     \
            func_8008CAC4();                                              \
            return;                                                       \
        }                                                                 \
        D_800B8330 = 0;                                                   \
    }                                                                     \
    q = (unsigned char *)D_800B7EFC + D_800B8330 * 64;
#define STEP_DOWN()                                                       \
    if (--D_800B8330 < 0) {                                               \
        D_800B8330 = ((N12F8 *)D_800B7EFC)->n - 1;                   \
    }                                                                     \
    q = (unsigned char *)D_800B7EFC + D_800B8330 * 64;
#define PUT_NUM2(base, k) do { int *b = (base); int *q = b + (k); D_800B7BFA = *q / 10 + 0x30; D_800B7BFB = *q % 10 + 0x30; func_80080428((int)out, x + 0x70, y); } while (0)
/* The 0x24-byte records at D_800B7CA0. */
#define REC ((R7CA0 *)D_800B7CA0)
#define SCR(a) (*(int *)(0x1F800000 + (a)))
#define BASE ((int *)0x1F800000)
#define TBL ((short *)0x1F80027C)
/* The two camera records starting at D_800BC5A8. */
#define CAM ((Cam5A8 *)&D_800BC5A8)
#define MB ((Big_8B7B4 *)D_800B8594)
#define BP ((char *)D_800B863C)
#define B(o) (*(unsigned char *)(BP + o))
#define W(o) (*(int *)(BP + o))

/* Records id in D_800B8670, clears bits 0x3400 of a flag word, copies two
   blocks of D_800B71A8 into the slots for id, and returns func_8007B1EC(). */
int func_80088DCC(int id)
{
    int ret;
    int x;
    char *p;

    func_80076FE0();
    ((char *)D_800B8670)[0x200] = id;
    ((char *)D_800B8670)[0x216] = id;
    *(int *)((char *)D_800B8670 + 0x20C) = *(int *)(D_800B71A8 + 0x4C) & ~0x3400;
    func_8007F548(D_800B71A8 + 0x1030);
    func_8007F0F4(D_800B71A8 + 0xC14);
    func_8007F860((u8 *)(D_800B71A8 + 0x8B4));

    *(S540 *)(D_800B71A8 + id * 540 + 0x1390) = *(S540 *)(D_800B71A8 + 0xC14);
    *(S540 *)(D_800B71A8 + 0x27D0) = *(S540 *)(D_800B71A8 + 0xC14);
    *(S864 *)(D_800B71A8 + 0x1030) = *(S864 *)(D_800B71A8 + 0x8B4);
    *(S864 *)(D_800B71A8 + 0x2470) = *(S864 *)(D_800B71A8 + 0x8B4);

    ret = func_8007B1EC();
    x = *(int *)(D_800B71A8 + 0xDD0);
    if (x == 0) {
        *(void **)((char *)D_800B8594 + id * 44 + 0x28) = (void *)D_800B7618;
    } else {
        p = (char *)D_800B98D0 + id * 12;
        func_80082C20(x, p);
        *(void **)((char *)D_800B8594 + id * 44 + 0x28) = p;
    }
    return ret;
}

int func_80089044(int a0)
{
    CpA buf;
    int r;
    r = func_8007AFAC();
    if (r != 0) {
        if (r != 7)
            return r;
        buf = *(CpA *)(D_800B71A8 + 0x27D0);
        func_8007F16C();
        if (a0 == 0) {
            *(CpA *)(D_800B71A8 + 0x1390) = buf;
        } else if (a0 == 1) {
            *(int *)(D_800B71A8 + 0x154C) = a0;
        }
        func_8007F0F4(D_800B71A8 + 0x1390);
        *(CpA *)(D_800B71A8 + 0x27D0) = *(CpA *)(D_800B71A8 + 0x1390);
        *((char *)D_800B8670 + 0x200) = 0;
        *((char *)D_800B8670 + 0x216) = 0;
    }
    *(int *)((char *)D_800B8670 + 0x20C) = *(int *)(D_800B71A8 + 0x4C) & ~0x3400;
    if (func_8007F898(D_800B71A8 + 0x1030) == 1) {
        func_8007F548(D_800B71A8 + 0x1030);
    } else if (func_8007F898(D_800B71A8 + 0x2470) == 1) {
        func_8007F548(D_800B71A8 + 0x2470);
    }
    func_8007F860(D_800B71A8 + 0x8B4);
    *(CpB *)(D_800B71A8 + 0x1030) = *(CpB *)(D_800B71A8 + 0x8B4);
    *(CpB *)(D_800B71A8 + 0x2470) = *(CpB *)(D_800B71A8 + 0x8B4);
    return func_8007B1EC();
}

/* Loads the 0x360-byte block from the first of two slots that validates,
 * then the 0x21C-byte entry `id` (or the backup entry when it is the one
 * recorded at +0xAB4). Returns 0, 8 or 0xA, or the error of the opening call. */
int func_800892EC(int id) {
    int r = func_8007AF88();
    if (r) return r;

    if (func_8007F898(D_800B71A8 + 0x1030) == 1) {
        func_8007F548(D_800B71A8 + 0x1030);
        *(Tbl360 *)(D_800B71A8 + 0x8B4) = *(Tbl360 *)(D_800B71A8 + 0x1030);
    } else if (func_8007F898(D_800B71A8 + 0x2470) == 1) {
        func_8007F548(D_800B71A8 + 0x2470);
        *(Tbl360 *)(D_800B71A8 + 0x8B4) = *(Tbl360 *)(D_800B71A8 + 0x2470);
    } else {
        return 0xA;
    }

    if (func_8007F12C(D_800B71A8 + (id * 0x21C + 0x1390)) == 1) {
        *(Tbl21C *)(D_800B71A8 + 0xC14) = *(Tbl21C *)(D_800B71A8 + id * 0x21C + 0x1390);
    } else if (id == *(u8 *)(D_800B71A8 + 0xAB4)) {
        if (func_8007F12C(D_800B71A8 + 0x27D0) == 1) {
            *(Tbl21C *)(D_800B71A8 + 0xC14) = *(Tbl21C *)(D_800B71A8 + 0x27D0);
            *(Tbl360 *)(D_800B71A8 + 0x1030) = *(Tbl360 *)(D_800B71A8 + 0x2470);
        } else {
            return 8;
        }
    } else {
        return 0xA;
    }
    return r;
}

void func_8008958C(void) {
    D_800B865C = 1;
    D_800B8084 = 0;
    func_8008319C();
    func_8008375C();
    D_800BD1F8[0] = 0x320;
    D_800BD1F8[1] = -0x320;
    D_800BD1F8[2] = -0x640;
    D_800BD1F8[4] = 0;
    D_800BD1F8[5] = 0;
    D_800BD210[0] = 0;
    func_80089E04(D_800B83E8[D_800B7CD8]);
    D_800B7D68 |= 4;
    func_800832E0(1);
}

void func_8008962C(void) { D_800B7E48 = 1; D_800B7DE0 = 0; D_800B7D20 = 0; func_8008A1F4(); func_8008B184(); }

/* ALIAS: D_800B83E8 is seen sized ($gp) in two functions of this unit and unsized
   elsewhere in it. */
extern unsigned char b83e8 __asm__("D_800B83E8");
extern unsigned char D_800B83E9[];

/* Initialises the two entries E 4 and 5 (box geometry, flags), then points
 * two fields of D_800B8594 at D_800B8404 entries chosen by D_800B83E8/E9. */
void func_80089664(void)
{
    int i;
    E *p, *q, *r;

    for (i = 4; i < 6; i++) {
        EN(i)->c2 = 3;
        p = EN(i);
        p->s20 = 0x14;
        p->s4 = 0x14;
        p->s22 = 0x28;
        p->s6 = 0x28;
        p->s8 = 0x3C;
        p->s24 = 0x3C;
        p->sA = 0x28;
        p->s26 = 0x28;
        p->s1C = 0x118;
        p->c10 = 8;
        q = EN(i);
        p->s18 = 0x14;
        p->s1E = 0x28;
        p->sC = 0;
        p->sE = 7;
        q->c11 = 0xC;
        EN(i)->c13 = 0;
        r = EN(i);
        r->c3 = 0xA;
        r->s14 = 0;
        r->s16 = 0;
        EN(i)->c1 = 0;
    }
    *(short *)(D_800B8594 + 0xCA) = 0x64;
    *(short *)(D_800B8594 + 0xF6) = 0xA0;
    *(int *)(D_800B8594 + 0xD8) = ((int *)D_800B8404)[b83e8];
    *(int *)(D_800B8594 + 0x104) = ((int *)D_800B8404)[D_800B83E9[0]];
}

/* Per-frame camera update: advances the D_800B7E48 mode (2 raises
   D_800B7D20 to 0x100 by 4 and moves to 3; 3, or a button in D_800B8078 in
   any non-zero mode, resets both camera records to the current points with
   the target at the selected point and returns to mode 0), runs
   func_80089B20 in mode 0, and calls func_80098258 with 8 in modes 1 and 2. */
void func_8008977C(void)
{
    V16 pos;
    int idx;
    int sel;
    Vec2s *v;

    func_8008A404();
    if (func_8008B358() == 1)
        D_800B7E48 = 2;

    if ((unsigned)(D_800B7D20 - 1) < 0xFF) {
        idx = ((D_800B7D20 >> 4) + 0x11) * 36;
        *(unsigned char *)(idx + D_800B81CC + 0x2A) = 10;
        *(unsigned char *)(idx + D_800B81CC + 0x28) = 1;
        *(unsigned char *)(idx + D_800B81CC + 0x4) = 0;
    }

    if (D_800B7E48 == 2) {
        if (D_800B7D20 < 0x100)
            D_800B7D20 += 4;
        if (D_800B7D20 == 0x100)
            D_800B7E48 = 3;
    }

    v = (Vec2s *)(D_800B83E8[D_800B7CD8] * 4 + (int)D_800B7D1C);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;

    if (D_800B7E48 == 3) {
        sel = *(unsigned char *)(D_800B7CCC * 0x2C + D_800B8594 + 0x86);
        if (sel == 1) {
            CAM[1].pos = *(V16 *)D_800BD208;
            CAM[1].tgt = pos;
            CAM[1].n = sel;
            CAM[0].pos = *(V16 *)D_800BD1F8;
            CAM[0].tgt = pos;
            CAM[0].n = sel;
            D_800BC5BC -= 0x640;
            D_800BC5C0 -= 0x708;
            func_8008B4A0();
            D_800B7E48 = 0;
        }
    }

    if (D_800B7E48 == 0)
        func_80089B20();

    if ((D_800B8078 & 0x8F0) && D_800B7E48 != 0) {
        CAM[1].pos = *(V16 *)D_800BD208;
        CAM[1].tgt = pos;
        CAM[1].n = 1;
        CAM[0].pos = *(V16 *)D_800BD1F8;
        CAM[0].tgt = pos;
        CAM[0].n = 1;
        D_800B7D20 = 0x100;
        D_800BC5BC -= 0x640;
        D_800BC5C0 -= 0x708;
        func_8008B4A0();
        D_800B7E48 = 0;
    }

    if ((unsigned)(D_800B7E48 - 1) < 2)
        func_80098258(8);
    else
        func_80098258(0);
}

/* Calls func_8009882C at a height taken from a 33-byte table indexed by
   D_800B7FAC, then links this frame's D_800B8148 packet into the ordering
   table. */
void func_80089B20(void)
{
    unsigned char buf[0x28];

    memcpy(buf, D_8001A4C4, 0x21);

    func_8009882C(1, 0x20, 0x190 - buf[D_800B7FAC] * 9);

    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), D_800B8148 + D_800B7E14 * 40);
}

void func_80089C6C(void)
{
    int idx;
    int newv;

    idx = D_800B7CD8;
    if (idx != 0 && (D_800B7D78 & 0x200000)) {
        newv = idx - 1;
    } else {
        idx = D_800B7CD8;
        if (D_800B7CCC - 1 > idx && (D_800B7D78 & 0x400000)) {
            newv = idx + 1;
        } else {
            goto notset; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
    }

    D_800B7CD8 = newv;
    func_800832E0(1);
    D_800B7D68 |= 1;
    goto tail;

notset:
    {
        int *p;
        unsigned char val;

        if (D_800B7D78 & 0x20000) {
            newv = D_800B8038 + 1;
            D_800B8038 = newv;
            if (newv < 3)
                goto tail;
            D_800B8038 = 0;
            goto tail;
        }

        p = D_800B863C;
        val = D_800B83E8[D_800B7CD8];
        D_800B7FAC = val;
        if (*((unsigned char *)p + 2) == 0xD) {
            if (val == 0x16) {
                *(int *)(D_800B71A8 + 0x2C) = 1;
                ((int *)p)[1] = 1;
            } else {
                *(int *)(D_800B71A8 + 0x2C) = 0;
                ((int *)p)[1] = 0;
            }
        }
        return;
    }

tail:
    {
        int *p;
        unsigned char val;

        p = D_800B863C;
        val = D_800B83E8[D_800B7CD8];
        D_800B7FAC = val;
        if (*((unsigned char *)p + 2) == 0xD) {
            if (val == 0x16) {
                *(int *)(D_800B71A8 + 0x2C) = 1;
                ((int *)p)[1] = 1;
            } else {
                *(int *)(D_800B71A8 + 0x2C) = 0;
                ((int *)p)[1] = 0;
            }
        }
        func_80089E04(D_800B7FAC);
    }
}

/* Starts both camera moves: record 1 from the vector at D_800BD208 towards
   the point D_800B7D1C[arg] at count 1, record 0 from D_800BD1F8 (its target
   too when idle) with the target x of record 1, the offsets at D_800BC5BC and
   D_800BC5C0 chosen by D_800B8038. */
void func_80089E04(int arg)
{
    V16 pos;
    Vec2s *v;

    v = (Vec2s *)(arg * 4 + (int)D_800B7D1C);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;
    CAM[1].pos = *(V16 *)D_800BD208;
    CAM[1].tgt = pos;
    CAM[1].n = 1;
    CAM[0].pos = *(V16 *)D_800BD1F8;
    if (CAM[0].n == 0)
        /* ALIAS: D_800BD1F8, named from D_800BD208 so its address is not shared */
        CAM[0].tgt = ((V16 *)D_800BD208)[-1];
    CAM[0].tgt.w[0] = CAM[1].tgt.w[0];
    if (D_800B8038 == 0) {
        D_800BC5BC = -0x640;
        D_800BC5C0 = D_800BC5E4[0] - 0x708;
    } else if (D_800B8038 == 1) {
        D_800BC5BC = -0x352;
        D_800BC5C0 = D_800BC5E4[0] - 0x3E8;
    } else if (D_800B8038 == 2) {
        D_800BC5BC = -0xC80;
        D_800BC5C0 = D_800BC5E4[0] - 0x190;
    }
    CAM[0].n = 1;
}

void func_80089FA4(void)
{
    u8 *p;
    int i, j;

    D_800B8148 = (void *)func_8006452C(0x50);
    for (i = 0; i < 2; i++) {
        p = D_800B8148 + i * 0x28;
        *(u32 *)(p + 0x0) = 0x09000000;
        *(u32 *)(p + 0x4) = 0x2C606060;
        *(u16 *)(p + 0xE) = 0x7951;
        *(u16 *)(p + 0x16) = 0x1C;
        *(u16 *)(p + 0x8) = 0x10;
        *(u16 *)(p + 0xA) = 0x104;
        *(u16 *)(p + 0x10) = 0x18;
        *(u16 *)(p + 0x12) = 0x104;
        *(u16 *)(p + 0x18) = 0x10;
        *(u16 *)(p + 0x1A) = 0x198;
        *(u16 *)(p + 0x20) = 0x18;
        *(u16 *)(p + 0x22) = 0x198;
        *(u8 *)(p + 0xC) = 0x0;
        *(u8 *)(p + 0xD) = 0xC8;
        *(u8 *)(p + 0x14) = 0x0;
        *(u8 *)(p + 0x15) = 0xC0;
        *(u8 *)(p + 0x1C) = 0x4A;
        *(u8 *)(p + 0x1D) = 0xC8;
        *(u8 *)(p + 0x24) = 0x4A;
        *(u8 *)(p + 0x25) = 0xC0;
    }

    for (i = 0; i < 2; i++) {
        D_800B7DA8[i] = (void *)func_8006452C(0x2800);
        for (j = 0; j < 0x100; j++) {
            int t, v, w;

            p = D_800B7DA8[i] + j * 0x28;
            *(u32 *)(p + 0x0) = 0x09000000;
            *(u32 *)(p + 0x4) = 0x2C606060;
            *(u16 *)(p + 0xE) = 0x7810;
            *(u16 *)(p + 0x16) = 0x85;

            t = j & 0xF;
            v = j & -0x10;
            w = (t << 4) + 0xF;

            *(u8 *)(p + 0xC) = t << 4;
            *(u8 *)(p + 0xD) = v;
            *(u8 *)(p + 0x14) = w;
            *(u8 *)(p + 0x15) = v;
            *(u8 *)(p + 0x1C) = t << 4;
            *(u8 *)(p + 0x1D) = v + 0xF;
            *(u8 *)(p + 0x24) = w;
            *(u8 *)(p + 0x25) = v + 0xF;
        }
    }

    for (i = 0; i < 2; i++) {
        D_800B8640[i] = (void *)func_8006452C(0x370);
        for (j = 0; j < 0x16; j++) {
            p = D_800B8640[i] + j * 0x28;
            *(u32 *)(p + 0x0) = 0x09000000;
            *(u16 *)(p + 0xE) = 0x7950;
            *(u32 *)(p + 0x4) = 0x2C808080;
            *(u16 *)(p + 0x16) = 0x8;
            SetSemiTrans(p, 0);
            *(u8 *)(p + 0xC) = 0x10;
            *(u8 *)(p + 0xD) = 0x0;
            *(u8 *)(p + 0x14) = 0x1F;
            *(u8 *)(p + 0x15) = 0x0;
            *(u8 *)(p + 0x1C) = 0x10;
            *(u8 *)(p + 0x1D) = 0xF;
            *(u8 *)(p + 0x24) = 0x1F;
            *(u8 *)(p + 0x25) = 0xF;
        }
    }
}

/* ALIAS: D_800BD208 is cleared through its own symbol and copied
   through a cached address. */
extern int bd208[] __asm__("D_800BD208");

/* The two camera moves at D_800BC5A8 and D_800BC5CC, as one array. */
#define CAM_MOVE ((CamMove *)&D_800BC5A8)

/* Sets up the ground grid: allocates the 17 rows of 17 vertices at
   D_800BCDE0 (x from -0x800 in steps of 0x100, z = (8 - row) << 8), clears
   the vectors at D_800BD1F8 and D_800BD208, and starts both camera moves
   towards the point D_800B7D1C[D_800B83E8], the first one at count 1. */
void func_8008A1F4(void)
{
    VecI v;
    Vec2s *q;
    int i, j, a, y;
    char *w;
    int *p;

    D_800B7D1C = (Vec2s *)D_800B8478;
    D_800B86A0 = (int)D_800B8478 + 0x88;

    for (i = 0; i < 17; i++) {
        D_800BCDE0[i] = func_8006452C(0x88);
    }

    i = 0;
    do {
        j = 0;
        a = (8 - i) << 8;
        y = -0x800;
        do {
            w = D_800BCDE0[i] + j * 8;
            j++;
            *(short *)(w + 0) = y;
            y += 0x100;
            *(short *)(w + 2) = 0;
            *(short *)(w + 4) = a;
        } while (j < 17);
        i++;
    } while (i < 17);

    p = D_800BD1F8;
    p[0] = 0;
    D_800BD1FC[0] = -0x1F40;
    D_800BD200[0] = 0;
    bd208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    D_800BD218[0] = 0;

    q = (Vec2s *)(b83e8 * 4 + (int)D_800B7D1C);
    D_800B8038 = 0;
    v.vx = q->x;
    v.vy = 0;
    v.vz = q->z;

    CAM_MOVE[1].from = *(V16 *)D_800BD208;
    CAM_MOVE[1].to = *(V16 *)&v;
    CAM_MOVE[1].count = 1;
    CAM_MOVE[0].from = *(V16 *)p;
    CAM_MOVE[0].to = *(V16 *)&v;
    CAM_MOVE[0].count = 1;
    CAM_MOVE[0].to.w[1] -= 0x640;
    CAM_MOVE[0].to.w[2] -= 0x708;
}

/* Draws the 16x16 ground grid: while D_800B7D20 is 0x100 it steps the two
   camera moves (D_800BC5CC towards D_800BC5DC, D_800BC5A8 towards D_800BC5B8,
   over 20 frames) into D_800BD1D8, eases the geometry offset, projects the
   17x17 vertices at D_800BCDE0 and links each on-screen quad of D_800B7DA8
   into the ordering table by its mean depth. Below 0x100 each quad's width
   is scaled by (2 * D_800B7D20 - index) / 16, clamped to 0..1. */
void func_8008A404(void)
{
    int unused[8]; /* FAKE(pad): frame size */
    Pair2 sxy[17][17];
    int z[17][17];
    VecI tmp;
    int p, flag;
    int i, j;
    u32 *ot;

    if (D_800B7D20 == 0x100) {
        {
        int *c = D_800BC5EC;
        if (D_800BC5EC[0] > 0) {
            if (D_800BC5EC[0] >= 20) {
                *(V16 *)((char *)&D_800BD1D8 + 0x30) = *(V16 *)D_800BC5DC;
                *c = 0;
                D_800BC5A4[0] = func_80094294((int *)&D_800BD1D8);
            } else {
                tmp = func_800943D0((VecI *)(c - 8), (VecI *)(c - 4), *c, 20);
                *(VecI *)D_800BD208 = tmp;
                *c = *c + 1;
            }
        }
        }
        {
        int *c = D_800BC5C8;
        if (D_800BC5C8[0] > 0) {
            if (D_800BC5C8[0] >= 20) {
                *(V16 *)((char *)&D_800BD1D8 + 0x20) = *(V16 *)D_800BC5B8;
                *c = 0;
                D_800BC5A4[0] = func_80094294((int *)&D_800BD1D8);
            } else {
                tmp = func_800943D0((VecI *)(c - 8), (VecI *)(c - 4), *c, 20);
                *(VecI *)D_800BD1F8 = tmp;
                *c = *c + 1;
            }
        }
        }
    }
    func_80093F08((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));
    func_800A3DD4(0xC0);
    if (D_800B7DEC == 6) {
        if (D_800B7BE0 > 0x78)
            D_800B7BE0 -= 2;
        if (D_800B7BE4 < 0x140)
            D_800B7BE4 += 2;
    } else if (D_800B7D20 == 0x100) {
        if (D_800B7BE0 < 0xB4)
            D_800B7BE0 += 2;
        if (D_800B7BE0 > 0xB4)
            D_800B7BE0 -= 2;
        if (D_800B7BE4 > 0x10E)
            D_800B7BE4 -= 2;
    } else {
        D_800B7BE0 = 0xA0;
        D_800B7BE4 = 0x140;
    }
    SetGeomOffset(D_800B7BE0, D_800B7BE4);
    for (j = 0; j < 17; j++)
        for (i = 0; i < 17; i++)
            z[j][i] = RotTransPers((short *)(D_800BCDE0[j] + i * 8), (short *)&sxy[j][i], &p, &flag);

    ot = *(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 3;
    for (j = 0; j < 256; j++) {
        int d;
        POLY_FT4 *q;
        int x = j & 15;
        int y = j >> 4;
        if (D_800B7D20 == 0)
            break;
        q = (POLY_FT4 *)D_800B7DA8[D_800B7E14] + j;
        if (!(((u16)sxy[y][x].x < 0x141 && sxy[y][x].y < 0x1E1)
              || ((u16)sxy[y][x + 1].x < 0x141 && sxy[y][x + 1].y < 0x1E1)
              || ((u16)sxy[y + 1][x].x < 0x141 && sxy[y + 1][x].y < 0x1E1)
              || ((u16)sxy[y + 1][x + 1].x < 0x141 && sxy[y + 1][x + 1].y < 0x1E1)))
            continue;
        if (D_800B7D20 < 0x100) {
            int dx, dy;
            int t = D_800B7D20 * 2 - j;
            if (t > 16)
                t = 16;
            if (t < 0)
                t = 0;
            dx = sxy[y + 1][x + 1].x - sxy[y][x].x;
            dx = dx * t >> 4;
            dy = sxy[y + 1][x + 1].y - sxy[y][x].y;
            if (D_800B7D20 - 0x60 < j / 2)
                dy = dy / 2;
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x].x + dx;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y][x].y + dy;
            q->x3 = sxy[y + 1][x].x + dx;
            q->y3 = sxy[y][x + 1].y + dy;
        } else {
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x + 1].x;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y + 1][x].y;
            q->x3 = sxy[y + 1][x + 1].x;
            q->y3 = sxy[y + 1][x + 1].y;
        }
        d = (z[y][x] + z[y][x + 1] + z[y + 1][x] + z[y + 1][x + 1]) >> 2;
        if ((u32)(d - 2) < 0x7FC)
            addPrim(ot + d, q);
    }
    if (D_800B7D20 == 0x100) {
        func_8008AC28();
        if (D_800B7DEC != 6)
            func_8008B074();
    }
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);
}

Pair2 *func_8008AB04(Pair2 *out, int idx, int n)
{
    int a;
    int b;
    short proj[8];
    Vec8 sv;
    Vec16 vec;
    int *m;
    int *t;

    m = D_800BD1F8;
    t = m - 8;

    sv.vx = D_800B7D1C[idx].x;
    sv.vy = -100;
    sv.vz = D_800B7D1C[idx].z;

    vec.vx = m[0] - D_800B7D1C[idx].x;
    vec.vy = D_800BD1FC[0];
    vec.vz = D_800BD200[0] - D_800B7D1C[idx].z;

    func_80093E8C(t, (int *)&vec);
    SetTransMatrix(t);
    SetRotMatrix(t);

    if (n >= 0)
        func_80091274(D_800B8164[n + 9]);

    func_80093E8C(t, m);
    SetTransMatrix(t);
    SetRotMatrix(t);

    RotTransPers((short *)(&sv), proj, &a, &b);

    *out = *(Pair2 *)proj;
    return out;
}

#define OT_8008AC28 ((u32 *)*(int *)((char *)(D_800B7E14 * 4 + D_800B8008) + 0x178))
#define EMIT_8008AC28() \
    poly = D_800B8370[D_800B7E14] + D_800B81FC; \
    poly->x0 = prev.x; \
    poly->y0 = prev.y; \
    poly->x1 = cur.x; \
    poly->y1 = cur.y; \
    poly->tag.r0 = 0xFF; \
    poly->tag.g0 = 0; \
    poly->tag.b0 = 0; \
    addPrim(OT_8008AC28 + 3, poly); \
    D_800B81FC = D_800B81FC + 1

/* Links a red LINE_F2 between each two consecutive points of the list at
 * D_800B863C + 0x5C (positions from func_8008AB04), then, unless D_800B7DEC
 * is 6, one more to the point of a D_800B83E8 entry, and calls func_8008AF00. */
int func_8008AC28(void)
{
    Pair2 cur;
    int pad; /* FAKE(pad): unused local; purpose unknown */
    Pair2 prev;
    int i;
    int n;
    int flag;
    LINE_F2 *poly;
    int k;
    int idx;

    D_800B80A0 = *(int *)(D_800B71A8 + 0x28);
    n = 0;
    for (i = 0; i < D_800B80A0; i++) {
        if (((unsigned char *)D_800B863C + i)[0x5C] == 0xFF)
            continue;
        flag = 1;
        if (D_800B7DEC == 6)
            flag = (i != D_800B7DA0);
        func_8008AB04(&cur, ((unsigned char *)D_800B863C + i)[0x5C], flag);
        if (n != 0) {
            EMIT_8008AC28();
        }
        prev = cur;
        n++;
    }
    if (D_800B7DEC != 6) {
        if (D_800B7CCC == 2) {
            if (D_800B7CD8 == 1) {
                k = 1;
                idx = 0;
            } else {
                k = 0;
                idx = 1;
            }
            func_8008AB04(&cur, D_800B83E8[idx], 1);
        } else {
            k = 0;
        }
        func_8008AB04(&cur, D_800B83E8[k], -((D_800B7FA8 & 0x10) != 0));
        if (n != 0) {
            EMIT_8008AC28();
        }
        if (D_800B7DEC != 6)
            func_8008AF00();
    }
}

/* Draws a text line from the table D_800B8288 and a number scaled from
   D_800B82CC, both for the entry D_800B7FAC, and queues a black
   semi-transparent tile behind them as wide as the longer of the two. */
void func_8008AF00(void)
{
    int a, b;
    int str;
    u32 t;
    char buf[16];
    TILE *sp;

    D_800B83A8 = 4;
    D_800B83AC = 6;
    str = *(int *)(D_800B8288 + D_800B7FAC * 4);
    D_800B80CC = 1;
    a = ((int (*)(int, int, int))func_80080428)(str, 0x9C, 0x124);
    D_800B80CC = 0;

    func_80082FF4(*(unsigned char *)(D_800B82CC + D_800B7FAC) * 1000, buf, 9);

    b = ((int (*)(int, int, int))func_80080428)((int)buf, 0x9C, 0x148);
    if (a < b)
        a = b;

    sp = D_800B8680[D_800B7E14] + D_800B83EC;
    sp->x0 = 0x98;
    sp->y0 = 0x11C;
    sp->w = a + 8;
    sp->tag.r0 = 0;
    sp->tag.g0 = 0;
    sp->tag.b0 = 0;
    sp->tag.code = sp->tag.code | 2;
    sp->h = 0x40;

    t = getaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1);
    D_800B83AC = 0;
    D_800B83A8 = 1;
    setaddr(sp, t);
    setaddr(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, sp);
    D_800B83EC = D_800B83EC + 1;
}

void func_8008B074(void)
{
    L8008B074 local;
    int count;
    int i;
    unsigned short *p;

    D_800B83A8 = 0;
    D_800B83AC = 6;
    count = *(int *)((char *)D_800B8478 + 0x84);
    D_800B80CC = 1;
    for (i = 0; i < count; i++) {
        p = (unsigned short *)(i * 0x18 + D_800B86A0);
        local.in0 = p[0];
        local.in1 = 0;
        local.in2 = p[1];
        func_80093F08((S32 *)(&D_800BD1D8), (int)((char *)&D_800BD1D8 + 0x20));
        RotTransPers(&local.in0, &local.outx, &local.r30, &local.r34);
        if ((unsigned)(local.outy - 200) < 201
            && (unsigned)(local.outx - 24) < 137) {
            func_80080428(D_800B86A0 + i * 0x18 + 4,
                          (short)local.outx, (short)local.outy);
        }
    }
    D_800B83AC = 0;
    D_800B83A8 = 1;
}

void func_8008B184(void)
{
    unsigned short xy[4];
    int w;
    int h;
    int i;
    int off;

    func_80093F08((void *)&D_800BD1D8,
                  (int)((void *)((char *)&D_800BD1D8 + 0x20)));
    func_800A3DD4(0xC0);

    for (i = 0, off = 0; i < 0x11; i++, off += 0x24) {
        RotTransPers((short *)(D_800BCDE0[0] + i * 8), xy, &w, &h);

        *(unsigned char *)(off + D_800B81CC + 4) = 0;
        *(unsigned char *)(off + D_800B81CC + 5) = 0;
        *(unsigned char *)(off + D_800B81CC + 6) = 3;
        *(unsigned char *)(off + D_800B81CC + 7) = 0;

        {
            unsigned short *p = (unsigned short *)(off + D_800B81CC);

            p[14] = p[4];
            p[16] = p[6];
            p[15] = p[5];
            p[17] = p[7];
            p[10] = xy[0];
            p[12] = xy[0];
            p[8] = 0;
        }
    }

    for (i = 0, off = 0x264; i < 0x11; i++, off += 0x24) {
        RotTransPers((short *)(D_800BCDE0[i]), xy, &w, &h);

        *(unsigned char *)(off + D_800B81CC + 4) = 0;
        *(unsigned char *)(off + D_800B81CC + 5) = 0;
        *(unsigned char *)(off + D_800B81CC + 6) = 3;
        *(unsigned char *)(off + D_800B81CC + 7) = 0;

        {
            unsigned short *p = (unsigned short *)(off + D_800B81CC);

            p[14] = p[4];
            p[16] = p[6];
            p[15] = p[5];
            p[17] = p[7];
            p[11] = xy[1] + 0x50;
            p[13] = xy[1] + 0x50;
            p[8] = 0;
        }
    }

    *(unsigned short *)(D_800B81CC + 0x130) = 1;
    *(unsigned short *)(D_800B81CC + 0x400) = 1;
    func_800A3DD4(0x180);
}

int func_8008B358(void)
{
    int i;
    int ofs;
    int sum;
    int one;

    sum = 0;
    i = 0;
    one = 1;
    ofs = 0;

top:
    if (*(short *)((u8 *)(ofs + D_800B81CC) + 0x10) == 4) {
        if (i != 0x10 && *(short *)((u8 *)(ofs + D_800B81CC) + 0x58) == 0)
            *(short *)((u8 *)(ofs + D_800B81CC) + 0x34) = one;

        if (i != 0 && i != 0x11 &&
            *(short *)((u8 *)(ofs + D_800B81CC) - 0x38) == 0)
            *(short *)((u8 *)(ofs + D_800B81CC) - 0x14) = 1;

        if (i == one)
            *(short *)((u8 *)D_800B81CC + 0x10) = 1;

        if (i == 0x12)
            *(short *)((u8 *)D_800B81CC + 0x274) = 1;
    }

    {
        u8 c;

        c = *(u8 *)((u8 *)(ofs + D_800B81CC) + 6);
        if (c >= 4)
            *(u8 *)((u8 *)(ofs + D_800B81CC) + 6) = c - 1;
    }

    func_80082564(D_800B81CC + ofs);

    i++;
    sum += *(short *)((u8 *)(ofs + D_800B81CC) + 0x10);
    ofs += 0x24;

    if (i < 0x22)
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    if (sum == 0)
        return D_800B7E48 == 1;
    return 0;
}

/* Resets the 34 records at D_800B81CC: two rows of 17, positioned 30 and 60
   apart around the middle one, with the middle record of each row flagged. */
void func_8008B4A0(void)
{
    int i;
    int v; /* FAKE(pad): unused local; purpose unknown */
    int j;
    S8008B4A0 *base;
    unsigned short a, b, c, d; /* FAKE(pad): unused local; purpose unknown */

    for (i = 0; i < 17; i++) {
        ((S8008B4A0 *)D_800B81CC)[i].f4 = 0;
        ((S8008B4A0 *)D_800B81CC)[i].f5 = 0;
        ((S8008B4A0 *)D_800B81CC)[i].f6 = 3;
        ((S8008B4A0 *)D_800B81CC)[i].f7 = 0;
        ((S8008B4A0 *)D_800B81CC)[i].f14 = 0xA0 - (8 - i) * 30;
        ((S8008B4A0 *)D_800B81CC)[i].f18 = 0xA0 - (8 - i) * 30;
        ((S8008B4A0 *)D_800B81CC)[i].f10 = 0;
        ((S8008B4A0 *)D_800B81CC)[i].f1C = ((S8008B4A0 *)D_800B81CC)[i].f8;
        ((S8008B4A0 *)D_800B81CC)[i].f20 = ((S8008B4A0 *)D_800B81CC)[i].fC;
        ((S8008B4A0 *)D_800B81CC)[i].f1E = ((S8008B4A0 *)D_800B81CC)[i].fA;
        ((S8008B4A0 *)D_800B81CC)[i].f22 = ((S8008B4A0 *)D_800B81CC)[i].fE;
    }

    for (i = 0, j = 17; i < 17; i++, j++) {
        ((S8008B4A0 *)D_800B81CC)[j].f4 = 0;
        ((S8008B4A0 *)D_800B81CC)[j].f5 = 0;
        ((S8008B4A0 *)D_800B81CC)[j].f6 = 3;
        ((S8008B4A0 *)D_800B81CC)[j].f7 = 0;
        base = (S8008B4A0 *)D_800B81CC;
        base[j].f16 = 0xF0 - (8 - i) * 60;
        base[j].f1A = 0xF0 - (8 - i) * 60;
        base[j].f1C = base[j].f8;
        base[j].f20 = base[j].fC;
        base[j].f1E = base[j].fA;
        base[j].f22 = base[j].fE;
        base[i].f10 = 0;
    }

    base[8].f10 = 1;
    base[25].f10 = 1;
}

/* Resets the per-run state: clears and sets a run of globals, takes the
   entry D_800B8040[D_800B7CD8] and the record for D_800B7FAC, and picks
   D_800B8520 from bit 0x400 of the settings word. */
void func_8008B604(void)
{
    int t;

    D_800B8620 = 0;
    D_800B7F28 = D_800B84CC;
    t = D_800B8040[D_800B7CD8];
    ((Rec8008B604 *)D_800B71A8)->f30 = D_800B7FAC;
    ((Rec8008B604 *)D_800B71A8)->f38 = -1;
    ((Rec8008B604 *)D_800B71A8)->f3C = -1;
    ((Rec8008B604 *)D_800B71A8)->f40 = -1;
    D_800B8710 = D_800B7CD8;
    D_800B7EFC = t;
    D_800B8020 = (unsigned char *)func_80098B68(D_800B7FAC);
    D_800B8084 = 1;
    if (D_800B7DE0 != 0)
        D_800B7DE0 = 1;
    D_800B8098 = 0;
    D_800B7FE8 = 0;
    D_800B7FFC = 0;
    D_800B8014 = 0;
    D_800B7FC0 = 0;
    D_800B7FD8 = 0;
    D_800B7FC8 = ((Pair8008B604 *)D_800B7EFC)->f0;
    D_800B7FE0 = ((Pair8008B604 *)D_800B7EFC)->f4;
    if (((Rec8008B604 *)D_800B71A8)->f4C & 0x400)
        D_800B8520 = 3;
    else
        D_800B8520 = 2;
    D_800B864C = 1;
    D_800B7FDC = 1;
    D_800B86D4 = 8;
    D_800B80E4 = -1;
}

void func_8008B6F0(void) {
    if (D_800B8620 == 1) {
        func_8008B604();
    }
    func_800A3DD4(0x180);
    switch (D_800B7DE0) {
    case 0:
        func_8008B8D8();
        break;
    case 2:
        func_8008C2F0();
        break;
    case 1:
    default:
        func_8008BD88();
        break;
    }
    func_80098258(D_800B86D4);
    D_800B8098 = D_800B8098 + 1;
    func_800A3DD4(0x180);
}

void func_8008B7B4(void)
{
    Big_8B7B4 *p;
    Entry_8B7B4 *e;
    unsigned short va;

    func_80068DD4(1, 0, D_800B8710 + 3);

    D_800B864C = 0;
    D_800B80F0 = 0;

    ((Big_8B7B4 *)D_800B8594)->b1 = 0;
    ((Big_8B7B4 *)D_800B8594)->b2 = 3;

    e = (Entry_8B7B4 *)(*(unsigned char *)&D_800B8521 * 44 + D_800B8594);
    p = (Big_8B7B4 *)D_800B8594;

    p->h4 = p->h20 = e->f4;
    p->h6 = p->h22 = e->f6;
    p->h8 = p->h24 = e->f8;
    va = e->fa;

    p->h18 = 0x14;
    p->h1a = 0x28;
    p->h1c = 0x118;
    p->b10 = p->b11 = 0xC;
    p->h1e = 0x58;
    p->hc = 0;
    p->he = 0;
    p->ha = p->h26 = va;

    ((Big_8B7B4 *)D_800B8594)->b13 = 0;

    p = (Big_8B7B4 *)D_800B8594;
    p->h14 = -1;
    p->h16 = 0;
    p->w28 = D_800B7EFC + 8;
    p->b3 = 0xA;

    D_800B81D4 = 1;
    D_800B7EB8 = D_800B7EFC + 0x3500;

    func_80095C00();
}

/* Steps the D_800B8594 page: advances the D_800B7FC0/D_800B7FFC and
   D_800B7FD8/D_800B8014 counters, runs func_80094974 or func_80094FB8 by
   D_800B7FE8 and acts on the D_800B7D78 and D_800B81E4 bits. */
void func_8008B8D8(void)
{
    int t;
    int v;


    if (D_800B864C == 1) {
        func_8008B7B4();
    }

    if (func_8006903C() == -1) {
        func_80068DD4(1, 1, 1);
    }

    D_800B8100 = 1;
    if (MB->h14 == 1) {
        if (D_800B7FFC < D_800B7FC8 - 1) {
            D_800B7FC0++;
        }
    }

    if (D_800B8014 < D_800B7FE0 - 1) {
        func_8009882C(2, 0x12C, 0x1C0);
        D_800B7FD8++;
    }

    if (D_800B7FC0 == (D_800AF0A8[D_800B7FAC] / 2 + 0x78) / D_800B7FC8) {
        D_800B7FC0 = 0;
        D_800B7FFC++;
        t = D_800B7FFC * 0x90 + 8;
        MB->h14 = 0;
        MB->h16 = 0;
        MB->w28 = D_800B7EFC + t;
    }

    if (D_800B7FD8 == D_800AF0A8[D_800B7FAC] / D_800B7FE0) {
        D_800B7FD8 = 0;
        D_800B8014++;
    }

    if (D_800B7FE8 == 0) {
        D_800B7FE8 = func_80094974();
    } else if (D_800B7FE8 == 1) {
        func_80094FB8();
    }

    if (D_800B7FE8 == 1) {
        if (MB->h14 < 0) {
            MB->h14 = 0;
        }

        v = D_800B7FE8;
        if (v == 1) {
            if ((D_800B7D78 & 0x4000000) ? D_800B7FFC == D_800B7FC8 - 1
                                         : (D_800B7D78 & 0x2000000) != 0) {
                do { /* FAKE(block): kept from the matched draft; purpose unknown */
                D_800B8521 = 0;
                D_800B864C = v;
                D_800B7DE0++;
                D_800B7D68 |= 2;
                } while (0);
            }
                if (D_800B81E4 & 0x4000000) {
                    Big_8B7B4 *p = (Big_8B7B4 *)D_800B8594;

                    if (p->h14 == 1) {
                        if (D_800B7FFC < D_800B7FC8 - 1) {
                            int u;
                            D_800B7FFC++;
                            u = D_800B7FFC * 0x90 + 8;
                            p->h14 = 0;
                            p->h16 = 0;
                            D_800B7FC0 = 0;
                            p->w28 = D_800B7EFC + u;
                            D_800B7D68 |= 0x80;
                        }
                    } else {
                        p->h14 = 1;
                        D_800B7FC0 = 0;
                        D_800B7D68 |= 0x80;
                    }
                }
        }
    }

    if (D_800B7D78 & 0x8000000) {
        if (!(*(int *)(D_800B71A8 + 0x4C) & 0x400)) {
            D_800B7EBC = -1;
        }
        D_800B8620 = 1;
        D_800B7D68 |= 4;
    }
}

/* Sets up entries 0-2 of the D_800B8594 records: state bytes in a loop,
   then fixed positions and sizes, entries 1 and 2 copying entry 0's
   position. */
void func_8008BC18(void)
{
    E *p, *q, *r, *s;
    int i;

    D_800B864C = 0;
    D_800B80F0 = 0;

    for (i = 0; i < 3; i++) {
        EN(i)->c2 = 4;
        EN(i)->c3 = 0xB;
        p = EN(i);
        p->c13 = 0;
        p->sC = 0;
        q = EN(i);
        q->sE = 7;
        q->c11 = 0xC;
        q->c10 = 0xC;
        r = EN(i);
        r->s16 = 0;
        r->s14 = 0;
    }

    p = EN(0);
    p->s18 = 0x14;
    p->s1A_ = 0x28;
    p->s1C = 0x50;
    p->s1E = 0x28;
    p->w28 = (int)D_800AF12C;
    p[1].c10 = 8;
    p[1].s1C = p[1].s8 = p[1].s24 = 0x50;
    p[1].s1E = p[1].sA = p[1].s26 = 0x28;
    p[1].s18 = 0x78;
    p[1].s1A_ = 0x28;
    p->s20 = p->s4;
    p->s22 = p->s6;
    p->s24 = p->s8;
    p->s26 = p->sA;
    p[1].s4 = p[1].s20 = p->s18;
    p[1].s6 = p[1].s22 = p->s1A_;
    s = EN(0);
    s[1].w28 = (int)D_800AF138;
    s[2].s4 = s[2].s20 = s->s18;
    s[2].s6 = s[2].s22 = s->s1A_;
    s[2].s18 = 0xDC;
    s[2].s1C = s[2].s8 = s[2].s24 = 0x50;
    s[2].s1A_ = s[2].s1E = s[2].sA = s[2].s26 = 0x28;
    s[2].w28 = (int)D_800B7620;
}

/* Flags the selected entry D_800B8521 in the entry table, moves the
   selection on the up/down bits of D_800B7D78 and acts on a confirm. */
void func_8008BD88(void)
{
    int i, r;
    int d78;
    unsigned char sel;

    if (D_800B864C == 1)
        func_8008BC18();

    if (func_8006903C() != 1)
        func_80068DD4(1, 1, 1);

    if (D_800B86EC == *(short *)(D_800B7EB8 + 0xC)) {
        D_800B81D4 = 0;
        D_800B7EB8 = D_800B7EFC + 0x3900;
        func_80095C00();
    }

    if (*(int *)(D_800B71A8 + 0x4C) & 0x400)
        D_800B8100 = 3;
    else
        D_800B8100 = 2;

    for (i = 0; i < D_800B8100; i++) {
        if (i == *(unsigned char *)&D_800B8521)
            EN(i)->c1 = 2;
        else
            EN(i)->c1 = 0;
    }

    if (D_800B80E4 < 0) {
        func_80094FB8();
    } else {
        D_800B8100 = 1;
        D_800B86D4 = -1;
        if (func_800984B8(1, 0x10) == 1) {
            if (*(int *)(D_800B7EFC + 0xC28) == 0 || (*((unsigned char *)D_800B863C + 0x5A) != 0 && *((unsigned char *)D_800B863C + 0x5C) != 0))
                r = 2;
            else
                r = 1;
            *(volatile int *)&D_800B7EBC = r; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
            D_800B8620 = 1;
            D_800B81D4 = 0;
            D_800B7EB8 = *(volatile int *)&D_800B7EFC + 0x3900; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        }
    }

    if (D_800B80E4 < 0) {
        unsigned char c = *(unsigned char *)&D_800B8521;
        if (c != 0 && (D_800B7D78 & 0x800000)) {
            D_800B8521 = c - 1;
            D_800B7D68 |= 1;
        } else {
            unsigned char d = *(unsigned char *)&D_800B8521;
            if (d < D_800B8520 - 1 && (D_800B7D78 & 0x1000000)) {
                D_800B8521 = d + 1;
                D_800B7D68 |= 1;
            }
        }
    }

    d78 = D_800B7D78;
    if (d78 & 0x6000000) {
        sel = *(unsigned char *)&D_800B8521;
        if (sel == 0) {
            if (D_800B80E4 < 0) {
                D_800B7EBC = 9;
                D_800B7D68 |= 0x20;
            }
        } else if (sel == 1) {
            D_800B7DE0 = 2;
            D_800B864C = sel;
            D_800B7D68 |= 2;
        } else if (sel == 2) {
            D_800B84BC = 1;
            D_800B7F8C = sel;
            func_80062984(2, 0x54, 0x54);
        }
    } else if (d78 & 0x8000000) {
        if (D_800B80E4 < 0) {
            D_800B7EBC = -1;
        }
        D_800B8620 = 1;
        D_800B7D68 |= 4;
    }
}

/* Sets up entity 0's box and text fields, finds the first of the 0x40-byte
   records at D_800B7EFC + 0x12FC whose flag byte has the bit of the current
   slot (index left in D_800B8330), and places both camera moves from the
   record's three shorts and the positions at D_800BD1F8 and D_800BD208. */
void func_8008C078(void)
{
    int idx;
    int mask;
    unsigned char *rec;
    int s38, s3A, s3C;
    unsigned short w30, w32, w34, w36;
    Unk800B8594 *p;
    Unk800B8594 *q;

    idx = *(unsigned char *)D_800B863C;
    D_800B864C = 0;
    D_800B81D4 = 0;
    D_800B80F0 = 0;
    ((Unk800B8594 *)D_800B8594)->b1 = 1;
    ((Unk800B8594 *)D_800B8594)->b2 = 3;

    p = (Unk800B8594 *)D_800B8594;
    w30 = p->h30;
    w32 = p->h32;
    w34 = p->h34;
    w36 = p->h36;
    p->h18 = 0xDC;
    p->h1A = 0x28;
    p->hE = 3;
    p->b10 = 8;
    p->hC = 0;
    p->h20 = w30;
    p->h4 = w30;
    p->h22 = w32;
    p->h6 = w32;
    p->h24 = w34;
    p->h8 = w34;
    p->h1C = w34;
    p->h26 = w36;
    p->hA = w36;
    p->h1E = w36;

    ((Unk800B8594 *)D_800B8594)->b11 = 0xC;
    ((Unk800B8594 *)D_800B8594)->b13 = 0;

    q = (Unk800B8594 *)D_800B8594;
    q->h16 = 0;
    q->w28 = (int)&D_800AF144;
    q->h14 = 0;
    q->b3 = 0xA;

    mask = 1 << idx;
    D_800B7E1C = 1;
    D_800B8330 = 0;
    rec = (unsigned char *)D_800B7EFC + 0x12FC;
    while ((*rec & mask) == 0) {
        D_800B8330 = D_800B8330 + 1;
        rec = (unsigned char *)D_800B7EFC + 0x12FC + (D_800B8330 << 6);
    }

    D_800BC5CC.w[0] = D_800BD208[0] + D_800B7FEC;
    D_800BC5CC.w[1] = D_800BD20C[0];
    D_800BC5CC.w[2] = D_800B7FF4 - D_800BD210[0];
    s38 = *(short *)(rec + 0x38);
    D_800BC5DC[0] = s38;
    s3A = *(short *)(rec + 0x3A);
    D_800BC5E0[0] = s3A;
    s3C = *(short *)(rec + 0x3C);
    D_800BC5E4[0] = s3C;
    D_800BC5A8.w[0] = D_800BD1F8[0] + D_800B7FEC;
    D_800BC5A8.w[1] = D_800BD1FC[0];
    D_800BC5A8.w[2] = D_800B7FF4 - D_800BD200[0];
    D_800BC5B8[0] = s38;
    D_800BC5BC = s3A - 0x258;
    D_800BC5C0 = s3C + 0x190;
    D_800BC5E4[2] = 1;
    (&D_800BC5C0)[2] = 1;

    func_8008C288();
}

void func_8008C288(void) {
    char *p = D_800B7CA0;
    short *q;
    *(short *)p = 6;
    p[7] = 1;
    q = (short *)D_800B7CA0;
    q[1] = 1;
    q[10] = 0x38;
    q[11] = 0x60;
    q[12] = 0x44;
    q[8] = 0;
    q[4] = 0;
    q[14] = 0;
    q[5] = 0;
    q[15] = 0;
    q[6] = 0;
    q[16] = 0;
    q[7] = 0;
    q[17] = 0;
    q[13] = 0x74;
}

/* On input moves D_800B8330 up or down to the next
   record (of the count at D_800B7EFC + 0x12F8) that is not 0x55 and has the
   current bit set, then starts and steps the 20-frame interpolations
   towards its position. */
void func_8008C2F0(void) {
    /* ALIAS: The vectors at D_800BD1F8 and D_800BD20C seen sized (small data) in
       this function only; the rest of the unit reaches them unsized. */
    extern int bd1f8[2] __asm__("D_800BD1F8");
    extern int bd20c[1] __asm__("D_800BD20C");
    VecI tmp;
    unsigned char found = 0;
    unsigned char moving = 0;
    int m;
    unsigned char *r;
    unsigned char *q;
    unsigned char *b;

    m = 1 << *(unsigned char *)D_800B863C;
    if (D_800B864C == 1) {
        func_8008C078();
    }
    D_800B8100 = 1;
    if (D_800B7D78 & 0x5000000) {
        D_800B7D68 |= 0x80;
        if (++D_800B8330 == ((N12F8 *)D_800B7EFC)->n) {
            if (D_800B7D78 & 0x4000000) {
            quit:
                func_8008CAC4();
                return;
            }
            D_800B8330 = 0;
        }
        q = (unsigned char *)D_800B7EFC + D_800B8330 * 64;
        goto up_test; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    up_next:
        b = (unsigned char *)D_800B7EFC;
        if (++D_800B8330 == ((N12F8 *)b)->n) {
            if (D_800B7D78 & 0x4000000) goto quit;
            D_800B8330 = 0;
        }
        q = b + D_800B8330 * 64;
    up_test:
        if (q[0x12FD] == 0x55) goto up_next;
        if (!(q[0x12FC] & m)) goto up_next;
        found = 1;
    } else if (D_800B7D78 & 0x800000) {
        D_800B7D68 |= 0x80;
        STEP_DOWN();
        goto down_test;
    down_next:
        STEP_DOWN();
    down_test:
        if (q[0x12FD] == 0x55) goto down_next;
        if (!(q[0x12FC] & m)) goto down_next;
        found = 1;
    }
    r = (unsigned char *)D_800B7EFC + (D_800B8330 * 64 + 0x12FC);
    if (found == 1) {
        int x, y, z;
        D_800BC5CC.w[0] = D_800BD208[0] + D_800B7FEC;
        D_800BC5CC.w[1] = bd20c[0];
        D_800BC5CC.w[2] = D_800B7FF4 - D_800BD210[0];
        D_800BC5DC[0] = x = *(short *)(r + 0x38);
        D_800BC5E0[0] = y = *(short *)(r + 0x3A);
        D_800BC5E4[0] = z = *(short *)(r + 0x3C);
        D_800BC5A8.w[0] = bd1f8[0] + D_800B7FEC;
        D_800BC5A8.w[1] = bd1f8[1];
        D_800BC5A8.w[2] = D_800B7FF4 - bd1f8[2];
        D_800BC5B8[0] = x;
        D_800BC5BC = y - 600;
        D_800BC5C0 = z + 400;
        D_800BC5EC[0] = found;
        D_800BC5C8[0] = found;
    }
    {
        int *c = D_800BC5EC;
        if (D_800BC5EC[0] > 0) {
            moving = 1;
            if (D_800BC5EC[0] >= 20) {
                *(V16 *)((char *)&D_800BD1D8 + 0x30) = *(V16 *)D_800BC5DC;
                *c = 0;
                D_800BC5A4[0] = func_80094294((int *)&D_800BD1D8);
            } else {
                tmp = func_800943D0((VecI *)(c - 8), (VecI *)(c - 4), *c, 20);
                *(VecI *)D_800BD208 = tmp;
                *c = *c + 1;
            }
        }
    }
    {
        int *c = D_800BC5C8;
        if (D_800BC5C8[0] > 0) {
            moving = 1;
            if (D_800BC5C8[0] >= 20) {
                *(V16 *)((char *)&D_800BD1D8 + 0x20) = *(V16 *)D_800BC5B8;
                *c = 0;
                D_800BC5A4[0] = func_80094294((int *)&D_800BD1D8);
            } else {
                tmp = func_800943D0((VecI *)(c - 8), (VecI *)(c - 4), *c, 20);
                *(VecI *)bd1f8 = tmp;
                *c = *c + 1;
            }
        }
    }
    if (D_800B7CA0[7] == 0) {
        D_800B83AC = 0;
        D_800B83A8 = 0;
        func_80080428((int)(r + 4), 0x1B, 0x32);
        D_800B83A8 = 0;
        if ((r + *(unsigned char *)D_800B863C)[0x34] == 0) {
            func_80080428((int)D_800B7628, 0x1B, 0x80);
        } else if ((r + *(unsigned char *)D_800B863C)[0x34] == 1) {
            func_80080428((int)D_800B7630, 0x1B, 0x80);
        } else if ((r + *(unsigned char *)D_800B863C)[0x34] == 2) {
            func_80080428((int)D_800B7638, 0x1B, 0x80);
        } else if ((r + *(unsigned char *)D_800B863C)[0x34] == 3) {
            func_80080428((int)D_800B763C, 0x1B, 0x80);
        }
        D_800B83A8 = 4;
        func_80080428((int)(r + 0x2C), 0x1B, 0x6C);
        D_800B83A8 = 0;
        if (r[1] == 'T') {
            func_800815A0((Tile16 *)D_800B7CA0, 2, 4);
            D_800B83AC = -0x178;
            func_80080428((int)D_800B7644, 0x1B, 0x4F);
        } else if (r[1] == 'E') {
            func_800815A0((Tile16 *)D_800B7CA0, 2, 5);
            D_800B83AC = -0x174;
            func_80080428((int)D_800B764C, 0x1B, 0x4F);
        } else if (r[1] == 'G') {
            func_800815A0((Tile16 *)D_800B7CA0, 2, 0);
            D_800B83AC = -0x175;
            func_80080428((int)D_800B7654, 0x1B, 0x4F);
        } else if (r[1] == 'H') {
            func_800815A0((Tile16 *)D_800B7CA0, 2, 0);
            D_800B83AC = -0x175;
            func_80080428((int)D_8001A4E8, 0x1B, 0x4F);
        } else if (r[1] == 'F') {
            func_800815A0((Tile16 *)D_800B7CA0, 2, -0x16E);
            D_800B83AC = -0x16C;
            func_80080428((int)D_800B765C, 0x1B, 0x4F);
        }
        if (found == 1) {
            D_800B7CA0[7] = 3;
            *(short *)(D_800B7CA0 + 0x1C) = *(short *)(D_800B7CA0 + 0x8);
            *(short *)(D_800B7CA0 + 0x1E) = *(short *)(D_800B7CA0 + 0xA);
            *(short *)(D_800B7CA0 + 0x20) = *(short *)(D_800B7CA0 + 0xC);
            *(short *)(D_800B7CA0 + 0x22) = *(short *)(D_800B7CA0 + 0xE);
        }
    }
    D_800B83A8 = 1;
    if (!moving) {
        if (D_800B806C == 0) {
            func_800941F4(&D_800BD1D8, -4, D_800BC5A4[0]);
        }
    } else {
        int x = D_800BD208[0];
        int z = D_800BD208[2];
        int ox, oz;
        D_800B7FE4 = (x >> 7) - 8;
        D_800B7FF0 = (z >> 7) - 8;
        if (D_800B7FE4 < 0) D_800B7FE4 = 0;
        if (D_800B7FF0 < 0) D_800B7FF0 = 0;
        if (D_800B7FE4 >= 0x70) D_800B7FE4 = 0x6F;
        if (D_800B7FF0 >= 0x70) D_800B7FF0 = 0x6F;
        ox = (D_800B7FE4 + 8) << 7;
        oz = (D_800B7FF0 + 8) << 7;
        D_800B7FEC = ox;
        D_800B7FF4 = oz;
        D_800BD208[0] = x - ox;
        D_800BD208[2] = oz - z;
        bd20c[0] = bd20c[0];
        bd1f8[0] = bd1f8[0] - ox;
        bd1f8[2] = oz - bd1f8[2];
        bd1f8[1] = bd1f8[1];
    }
    func_80094FB8();
    if (D_800B7D78 & 0xA000000) {
        D_800B7D68 |= 4;
        func_8008CAC4();
    }
    func_80080C38(D_800B7CA0);
}

void func_8008CAC4(void) { D_800B864C = 1; D_800B7DE0 = 1; D_800B8521 = 0; D_800B7EB8 = D_800B7EFC + 0x3900; func_80095C00(); D_800B7D68 |= 4; }

/* Allocates the textured quads of the four HUD sprite sets, two buffers
   each, and fills in their fixed texture and screen coordinates. */
void func_8008CB10(void)
{
    POLY_FT4 *p;
    int i;
    int j;

    D_800B7FD4 = (POLY_FT4 *)func_8006452C(0x50);

    for (i = 0; i < 2; i++) {
        D_800B7D08[i] = (POLY_FT4 *)func_8006452C(0x78);
        D_800B8118[i] = (POLY_FT4 *)func_8006452C(0x78);
        D_800B83F8[i] = (POLY_FT4 *)func_8006452C(0x50);

        p = D_800B7FD4 + i;
        *(u32 *)p = 0x09000000;
        *(u32 *)((u8 *)p + 4) = 0x2C808080;
        p->tpage = 0x3C;
        SetSemiTrans(p, 1);
        p->clut = 0x7A8E;
        p->u0 = 0x78;
        p->v0 = 0xC0;
        p->u1 = 0x7F;
        p->v1 = 0xC0;
        p->u2 = 0x78;
        p->v2 = 0xCF;
        p->u3 = 0x7F;
        p->v3 = 0xCF;

        for (j = 0; j < 3; j++) {
            p = D_800B8118[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            p->clut = 0x7A88;
            p->u0 = 0;
            p->v0 = 0xC8;
            p->u1 = 0x10;
            p->v1 = 0xC8;
            p->u2 = 0;
            p->v2 = 0xE8;
            p->u3 = 0x10;
            p->v3 = 0xE8;
            if (j == 0) {
                p->x0 = 0x99;
                p->y0 = 0xFC;
                p->x1 = 0xA9;
                p->y1 = 0xFC;
                p->x2 = 0x99;
                p->y2 = 0x11C;
                p->x3 = 0xA9;
                p->y3 = 0x11C;
            } else if (j == 1) {
                p->x0 = 0x88;
                p->y0 = 0x13C;
                p->x1 = 0x98;
                p->y1 = 0x13C;
                p->x2 = 0x88;
                p->y2 = 0x15C;
                p->x3 = 0x98;
                p->y3 = 0x15C;
            } else if (j == 2) {
                p->x0 = 0xA8;
                p->y0 = 0x13C;
                p->x1 = 0xB8;
                p->y1 = 0x13C;
                p->x2 = 0xA8;
                p->y2 = 0x15C;
                p->x3 = 0xB8;
                p->y3 = 0x15C;
            }

            p = D_800B7D08[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x94;
                p->y0 = 0xF5;
                p->x1 = 0xAE;
                p->y1 = 0xF5;
                p->x2 = 0x94;
                p->y2 = 0x125;
                p->x3 = 0xAE;
                p->y3 = 0x125;
                p->u0 = 0x44;
                p->v0 = 0xC8;
                p->u1 = 0x5D;
                p->v1 = 0xC8;
                p->u2 = 0x44;
                p->v2 = 0xF7;
                p->u3 = 0x5D;
                p->v3 = 0xF7;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x2A;
                p->v0 = 0xC8;
                p->u1 = 0x43;
                p->v1 = 0xC8;
                p->u2 = 0x2A;
                p->v2 = 0xF7;
                p->u3 = 0x43;
                p->v3 = 0xF7;
            } else if (j == 2) {
                p->clut = 0x7A8C;
                p->x0 = 0xA3;
                p->y0 = 0x135;
                p->x1 = 0xBD;
                p->y1 = 0x135;
                p->x2 = 0xA3;
                p->y2 = 0x165;
                p->x3 = 0xBD;
                p->y3 = 0x165;
                p->u0 = 0x10;
                p->v0 = 0xC8;
                p->u1 = 0x29;
                p->v1 = 0xC8;
                p->u2 = 0x10;
                p->v2 = 0xF7;
                p->u3 = 0x29;
                p->v3 = 0xF7;
            }
        }

        for (j = 0; j < 2; j++) {
            p = D_800B83F8[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x84;
                p->y0 = 0xF8;
                p->x1 = 0x92;
                p->y1 = 0xF8;
                p->x2 = 0x84;
                p->y2 = 0x100;
                p->x3 = 0x92;
                p->y3 = 0x100;
                p->u0 = 0x60;
                p->v0 = 0xC8;
                p->u1 = 0x6D;
                p->v1 = 0xC8;
                p->u2 = 0x60;
                p->v2 = 0xCF;
                p->u3 = 0x6D;
                p->v3 = 0xCF;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x60;
                p->v0 = 0xC0;
                p->u1 = 0x73;
                p->v1 = 0xC0;
                p->u2 = 0x60;
                p->v2 = 0xC7;
                p->u3 = 0x73;
                p->v3 = 0xC7;
            }
        }
    }
}

/* Resets the state of a screen: counters and flags, copies of D_800B84CC,
   of the halfword at 0x58 of the D_800B863C record and of the word at 0xC28
   of the D_800B7EFC block, the two vectors at D_800BD1F8 and D_800BD208, and
   D_800BC5A4 from func_80094294; calls func_80068DD4(1, 1, 2) unless
   func_8006903C returns 2. */
void func_8008CF44(void)
{
    D_800B8620 = 0;
    D_800B86C8 = 1;
    D_800B7E78 = 0;
    D_800B7C68 = 0;
    D_800B8618 = 2;
    D_800B80DC = 0;
    D_800B7F28 = D_800B84CC;
    D_800B83E0 = ((Rec863C_58 *)D_800B863C)->s58;
    D_800B831C = ((Blk7EFC_C28 *)D_800B7EFC)->wC28;
    D_800B86E8 = -1;
    D_800B8268 = -1;
    D_800B82A0 = 1;
    D_800BD1F8[0] = 0;
    D_800BD1FC[0] = -100;
    D_800BD200[0] = 0x4B0;
    D_800BD208[0] = 0;
    D_800BD20C[0] = -100;
    D_800BD210[0] = 800;
    D_800BC5A4[0] = func_80094294(D_800BD1F8 - 8);
    if (func_8006903C() != 2)
        func_80068DD4(1, 1, 2);
}

/* Sets up entries 0-3 of the D_800B8594 records: 0 and 1 from entry 0,
   2 and 3 from entry 1, with fixed sizes and the words of D_800AF150 and
   D_800AF158. */
void func_8008D020(void)
{
    int i;
    E *p1, *p2;
    E *q1, *q2, *q3;
    unsigned short u;
    unsigned short t;

    D_800B86C8 = 0;
    D_800B80F0 = 0;
    for (i = 0; i < 2; i++) {
        EN(i)->c2 = 2;
        p1 = EN(i);
        p1->s20 = p1->s4 = EN(0)->s18;
        p1->s22 = p1->s6 = EN(0)->s1A_;
        p1->s24 = p1->s8 = EN(0)->s1C;
        t = EN(0)->s1E;
        p1->s1A_ = i * 60 + 0x28;
        p1->c13 = 0;
        p1->s18 = 0x78;
        p1->s1C = 0x50;
        p1->s1E = 0x28;
        p1->sC = 0;
        p1->sA = t;
        p1->s26 = t;
        p2 = EN(i);
        p2->sE = 7;
        p2->s14 = 0;
        p2->s16 = 0;
        p2->w28 = D_800AF150[i];
    }
    EN(0)->c10 = 8;
    EN(1)->c10 = 3;
    for (i = 2; i < 4; i++) {
        EN(i)->c2 = 0;
        q1 = EN(i);
        q1->s20 = q1->s4 = EN(1)->s18;
        q1->s22 = q1->s6 = EN(1)->s1A_;
        q1->s24 = q1->s8 = EN(1)->s1C;
        u = EN(1)->s1E;
        q1->c13 = 0;
        q1->s1A_ = 0x64;
        q1->s1C = 0x3C;
        q1->s1E = 0x28;
        q1->sC = 0;
        q1->sA = u;
        q1->s26 = u;
        q2 = EN(i);
        q2->sE = 7;
        q2->c11 = 0xC;
        q3 = EN(i);
        q3->s16 = 0;
        q3->s14 = 0;
        q3->w28 = D_800AF158[i - 2];
    }
    EN(2)->s18 = 0x28;
    EN(2)->c10 = 6;
    EN(3)->s18 = 0xDC;
    EN(3)->c10 = 0xA;
}

/* Fills in the three 0x24-byte records at D_800B7CA0. */
void func_8008D1F4(void) {
    int i;

    ((Rec7CA0 *)D_800B7CA0)[0].f0 = 3;
    ((Rec7CA0 *)D_800B7CA0)[1].f0 = 7;
    ((Rec7CA0 *)D_800B7CA0)[2].f0 = 7;
    ((Rec7CA0 *)D_800B7CA0)[0].f7 = 1;
    ((Rec7CA0 *)D_800B7CA0)[1].f7 = ((Rec7CA0 *)D_800B7CA0)[2].f7 = 5;
    for (i = 0; i < 3; i++) {
        ((Rec7CA0 *)D_800B7CA0)[i].f2 = 1;
        ((Rec7CA0 *)D_800B7CA0)[i].f10 = 0;
        ((Rec7CA0 *)D_800B7CA0)[i].f8 = 0x140;
        ((Rec7CA0 *)D_800B7CA0)[i].f1C = 0x140;
        ((Rec7CA0 *)D_800B7CA0)[i].fA = 0x1E0;
        ((Rec7CA0 *)D_800B7CA0)[i].f1E = 0x1E0;
        ((Rec7CA0 *)D_800B7CA0)[i].fC = 0;
        ((Rec7CA0 *)D_800B7CA0)[i].f20 = 0;
        ((Rec7CA0 *)D_800B7CA0)[i].fE = 0;
        ((Rec7CA0 *)D_800B7CA0)[i].f22 = 0;
    }
    ((Rec7CA0 *)D_800B7CA0)[0].f14 = 0xA0;
    ((Rec7CA0 *)D_800B7CA0)[0].f16 = 0x12C;
    ((Rec7CA0 *)D_800B7CA0)[0].f18 = 0x44;
    ((Rec7CA0 *)D_800B7CA0)[0].f1A = 0x88;
    ((Rec7CA0 *)D_800B7CA0)[1].f14 = 0x46;
    ((Rec7CA0 *)D_800B7CA0)[1].f16 = 0x12C;
    ((Rec7CA0 *)D_800B7CA0)[1].f18 = 0x48;
    ((Rec7CA0 *)D_800B7CA0)[1].f1A = 0x120;
    ((Rec7CA0 *)D_800B7CA0)[2].f14 = 0xFA;
    ((Rec7CA0 *)D_800B7CA0)[2].f16 = 0x12C;
    ((Rec7CA0 *)D_800B7CA0)[2].f18 = 0x48;
    ((Rec7CA0 *)D_800B7CA0)[2].f1A = 0x120;
}

/* Lays out the list screen's entry records (EN): the entry after the
   D_800B831C rows takes the rectangle of entry D_800B83E0 + 2 and the label
   D_800AF158[D_800B83E0], the one after it a fixed rectangle and the label of
   the selected row's byte 0x24 (through D_800B837C and D_800B8388); then each
   row entry gets the first one's rectangle, its own line 0x36 apart and the
   label D_800AF160[] of its 0x28-byte record at D_800B7EFC + 0xC2C. */
void func_8008D2CC(void)
{
    char *rec;
    char *base;
    E *p1, *p2, *p3, *p4;
    E *q1, *q2, *q3, *q4, *q5, *q6;
    int i;
    int n;
    unsigned short t;
    unsigned short u;

    base = (char *)D_800B7EFC;
    D_800B86C8 = 0;
    D_800B80F0 = D_800B831C;
    EN(D_800B831C)->c2 = 3;
    p1 = EN(D_800B831C);
    p1->s20 = p1->s4 = EN(D_800B83E0 + 2)->s4;
    p1->s22 = p1->s6 = EN(D_800B83E0 + 2)->s6;
    p1->s24 = p1->s8 = EN(D_800B83E0 + 2)->s8;
    t = EN(D_800B83E0 + 2)->sA;
    p1->s18 = 0x28;
    p1->s1A_ = 0x28;
    p1->s1C = 0x50;
    p1->s1E = 0x28;
    p1->c3 = 0xB;
    p1->sA = t;
    p1->s26 = t;
    p2 = EN(D_800B831C);
    p2->c13 = 0;
    p2->sC = 0;
    p3 = EN(D_800B831C);
    p3->c11 = 0xC;
    p3->c10 = 0xC;
    p4 = EN(D_800B831C);
    p4->s14 = 0;
    p4->s16 = 0;
    p4->w28 = D_800AF158[D_800B83E0];

    n = D_800B831C + 1;
    EN(n)->c2 = 3;
    q1 = EN(n);
    q1->c3 = 0xB;
    q1->s4 = 0x28;
    q1->s20 = 0x28;
    q1->s6 = 0x28;
    q1->s22 = 0x28;
    q1->s8 = 0x50;
    q1->s24 = 0x50;
    q1->sA = 0x28;
    q1->s26 = 0x28;
    q1->s18 = 0x82;
    q1->s1A_ = 0x28;
    q1->s1C = 0x50;
    q1->s1E = 0x28;
    q2 = EN(n);
    q2->c13 = 0;
    q2->sC = 0;
    q3 = EN(n);
    q3->c11 = 0xC;
    q3->c10 = 0xC;
    rec = base + 0xC2C;
    q4 = EN(n);
    q4->s14 = 0;
    q4->s16 = 0;
    q4->w28 = ((int *)D_800B8388)[(unsigned char)D_800B837C[*(unsigned char *)(rec + D_800B80DC * 0x28 + 0x24)]];

    for (i = 0; i < D_800B831C; i++) {
        EN(i)->c2 = 5;
        q5 = EN(i);
        q5->s20 = q5->s4 = EN(D_800B831C)->s18;
        q5->s22 = q5->s6 = EN(D_800B831C)->s1A_;
        q5->s24 = q5->s8 = EN(D_800B831C)->s1C;
        u = EN(D_800B831C)->s1E;
        q5->c11 = 0xC;
        q5->c10 = 0xC;
        q5->s18 = 0x3C;
        q5->s1C = 0xC8;
        q5->s1E = 0x28;
        q5->s1A_ = i * 0x36 + 0x64;
        q5->sC = 0;
        q5->sE = 7;
        q5->sA = u;
        q5->s26 = u;
        EN(i)->c13 = 0;
        q6 = EN(i);
        q6->s14 = 0;
        q6->s16 = 0;
        q6->w28 = D_800AF160[*(short *)(rec + 2)];
        rec += 0x28;
    }
}

void func_8008D618(void) {
    if (D_800B8620 == 1) {
        func_8008CF44();
    }
    if (D_800B7E78 == 1) {
        func_8008E154();
    } else {
        func_8008D730();
    }
    func_80098258(0);
}

void func_8008D67C(void) { func_8008D020(); D_800B8084 = 2; D_800B82A0 = 0; D_800B83E4 = 0; func_8008D1F4(); func_8008375C(); }

void func_8008D6BC(void) {
    int i;
    for (i = 2; i < 4; i++) {
        E *p;
        unsigned short x, y;
        EN(i)->c2 = 5;
        x = EN(1)->s18;
        p = EN(i);
        p->s4 = x;
        p->s20 = x;
        y = EN(1)->s1A_;
        p->c13 = 0;
        p->sC = 0;
        p->s16 = 0;
        p->s6 = y;
        p->s22 = y;
        EN(i)->s14 = 0;
    }
    D_800B83E4 = 0;
}

#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3)
#define OTD (((Disp8008 *)D_800B8008)->ot[D_800B7E14])

/* Two-entry selection screen: D_800B7D78 input bits move the page
   (D_800B7C68) and the cursor (D_800B83E0), the cursor prims get their clut
   and animation frame from D_800B7D18, the prims are linked, and 0x6000000 /
   0x8000000 end the screen. Declared int with no value returned. */
int func_8008D730(void)
{
    int sel;
    int i;
    int n;
    POLY_FT4 *p;

    sel = -1;
    if (D_800B86C8 == 1)
        func_8008D67C();
    n = D_800B7C68;
    if (n <= 0) {
        if (D_800B7D78 & 0x400000) {
            D_800B7C68 = n + 1;
            D_800B7D18 = 0;
            D_800B7D68 |= 1;
            func_8008D6BC();
        }
    } else if (D_800B7D78 & 0x200000) {
        D_800B7C68 = n - 1;
        D_800B83E4 = 0;
        D_800B7D68 |= 1;
    }
    if (D_800B7C68 == 1) {
        D_800B8100 = 4;
        if (((u8 *)D_800B863C)[0x5A] != 0) {
            D_800B83E0 = 1;
            sel = 0;
        } else if (((u8 *)D_800B863C)[0x5B] != 0) {
            D_800B83E0 = 0;
            sel = 1;
        } else if (D_800B83E0 == 1 && (D_800B7D78 & 0x800000)) {
            D_800B83E0 = 0;
            D_800B83E4 = 0;
            D_800B7D18 = 0;
            D_800B7D68 |= 1;
        } else if (D_800B83E0 == 0 && (D_800B7D78 & 0x1000000)) {
            D_800B83E0 = 1;
            D_800B83E4 = 0;
            D_800B7D18 = 0;
            D_800B7D68 |= 1;
        }
        if (D_800B83E0 == 0) {
            if (*(short *)(D_800B7CA0 + 0x30) == 0 &&
                *(short *)(D_800B7CA0 + 0x2C) == *(short *)(D_800B7CA0 + 0x38))
                D_800B7CA0[0x2B] = 2;
            if (*(short *)(D_800B7CA0 + 0x54) == *(short *)(D_800B7CA0 + 0x60))
                D_800B7CA0[0x4F] = 4;
        } else {
            if (*(short *)(D_800B7CA0 + 0x30) == *(short *)(D_800B7CA0 + 0x3C))
                D_800B7CA0[0x2B] = 4;
            if (*(short *)(D_800B7CA0 + 0x54) == 0 &&
                *(short *)(D_800B7CA0 + 0x50) == *(short *)(D_800B7CA0 + 0x5C))
                D_800B7CA0[0x4F] = 2;
        }
        func_8009882C(1, 0x74, 0x78);
        func_8009882C(0, 0xCC, 0x78);
    } else {
        D_800B8100 = 2;
        if (D_800B7CA0[0x2B] == 0)
            D_800B7CA0[0x2B] = 4;
        if (D_800B7CA0[0x4F] == 0)
            D_800B7CA0[0x4F] = 4;
    }
    if (D_800B7CA0[7] == 0) {
        for (i = 0; i < 3; i++) {
            p = D_800B8118[D_800B7E14] + i;
            if (i > 0) {
                if (D_800B7C68 == 1 && i == D_800B83E0 + 1) {
                    if (D_800B7D18 < 4)
                        p->clut = 0x7A8A;
                    else if (D_800B7D18 < 8)
                        p->clut = 0x7A89;
                    else
                        p->clut = 0x7A88;
                } else
                    p->clut = 0x7A8F;
            }
            addPrim(OTD + 1, p);
        }
        p = D_800B7D08[D_800B7E14];
        addPrim(OTD, p);
        p = D_800B83F8[D_800B7E14];
        addPrim(OTD, p);
        if (D_800B7C68 == 1) {
            if (D_800B7D18 > 0x10) {
                p = D_800B7D08[D_800B7E14] + 1;
                if (D_800B7D18 < 0x20)
                    setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                else
                    setUV4(p, 0x2A, 0xC8, 0x43, 0xC8, 0x2A, 0xF7, 0x43, 0xF7);
                if (D_800B83E0 == 0)
                    setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                else
                    setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                addPrim(OTD, p);
                if (sel >= 0) {
                    p = D_800B7D08[D_800B7E14] + 2;
                    if (D_800B7D18 < 0x20)
                        setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                    else
                        setUV4(p, 0x10, 0xC8, 0x29, 0xC8, 0x10, 0xF7, 0x29, 0xF7);
                    if (D_800B83E0 == 1)
                        setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                    else
                        setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                    addPrim(OTD, p);
                }
            }
            if (D_800B7D18 > 0x30) {
                p = D_800B83F8[D_800B7E14] + 1;
                if (D_800B83E0 == 0)
                    setXY4(p, 0x9C, 0x13C, 0xB0, 0x13C, 0x9C, 0x144, 0xB0, 0x144);
                else
                    setXY4(p, 0x90, 0x13C, 0xA4, 0x13C, 0x90, 0x144, 0xA4, 0x144);
                addPrim(OTD, p);
            }
            D_800B7D18++;
        }
    }
    for (i = 0; i < 4; i++) {
        *(char *)(i * 0x2C + D_800B8594 + 1) = 0;
        if (i == D_800B7C68) {
            if (i == 0)
                *(char *)(D_800B8594 + 1) = 2;
            else if (i == 1)
                *(char *)(D_800B8594 + 0x2D) = i;
        }
        if (i == D_800B83E0 + 2)
            *(char *)(i * 0x2C + D_800B8594 + 1) = 2;
    }
    if (D_800B7E78 == 2) {
        func_8008EBB0();
        return;
    }
    if (D_800B7C68 == 1 && *(u8 *)(D_800B83E0 * 0x24 + D_800B7CA0 + 0x2B) == 0)
        func_8008E7A4();
    D_800B83AC = 4;
    if (((u8 *)D_800B863C)[0x5A] != 0)
        func_80080428((int)D_800B7674, 0x32, 0xF0);
    if (((u8 *)D_800B863C)[0x5B] != 0)
        func_80080428((int)D_800B7674, 0xE6, 0xF0);
    D_800B83AC = 0;
    func_80080C38(D_800B7CA0 + 0x24);
    func_80080C38(D_800B7CA0 + 0x48);
    func_80080C38(D_800B7CA0);
    func_800838AC();
    if (D_800B7D78 & 0x6000000) {
        if (D_800B7C68 == 0) {
            D_800B7E78 = 2;
            ((int *)D_800B71A8)[0x38 / 4] = -1;
            ((int *)D_800B71A8)[0x3C / 4] = -1;
            ((int *)D_800B71A8)[0x40 / 4] = -1;
            D_800B7D68 |= 2;
        } else {
            D_800B7E78 = 1;
            D_800B86C8 = 1;
            D_800B7D68 |= 2;
            ((int *)D_800B71A8)[0x38 / 4] = D_800B83E0;
            *(short *)((char *)D_800B863C + 0x58) = D_800B83E0;
        }
    } else if (D_800B7D78 & 0x8000000) {
        D_800B7EBC = -1;
        D_800B8620 = 1;
        D_800B7D68 |= 4;
    }
}

/* Copies two vector blocks and sets the camera limits for the current side. */
void func_8008E05C(void) {
    func_8008D2CC();
    D_800BC5A8 = *(V16 *)D_800BD1F8;
    D_800BC5CC = *(V16 *)&D_800BD1F8[4];
    D_800B82A0 = 0;
    D_800B80DC = 0;
    D_800B8084 = 3;
    D_800B83E4 = 0;
    if (D_800B83E0 == 0) {
        D_800BC5DC[0] = 0x3C0;
        D_800BC5B8[0] = -0x7F8;
    } else {
        D_800BC5DC[0] = -0x3C0;
        D_800BC5B8[0] = 0x7F8;
    }
    D_800BC5E0[0] = -0x64;
    D_800BC5E4[0] = 0x3C0;
    D_800BC5BC = -0x428;
    D_800BC5C0 = 0x2F8;
}

/* Update of a list with a cursor: steps D_800B80DC up or down on bits of
   D_800B7D78, refreshes the row entries in D_800B8594, passes the selected
   row's item to func_8008E4C0 and stores the choice on two further bits. */
void func_8008E154(void)
{
    int n;
    char *p;
    int idx;
    unsigned char val;
    int i;

    n = 0;
    if (D_800B86C8 == 1) {
        func_8008E05C();
        n = 1;
    }

    p = (char *)D_800B7EFC + 0xC2C;

    if (D_800B80DC < D_800B831C - 1 && (D_800B7D78 & 0x400000)) {
        D_800B80DC = D_800B80DC + 1;
        D_800B7D68 = D_800B7D68 | 1;
        n++;
    }
    else if (D_800B80DC > 0 && (D_800B7D78 & 0x200000)) {
        D_800B80DC = D_800B80DC - 1;
        D_800B7D68 = D_800B7D68 | 1;
        n++;
    }

    if (((unsigned char *)D_800B863C)[1] == 0) {
        if (D_800B83E0 == 0) {
            idx = *(unsigned char *)(p + D_800B80DC * 0x28 + 0x24);
        }
        else if (D_800B83E0 == 1) {
            idx = *(unsigned char *)(p + D_800B80DC * 0x28 + 0x25);
        }
    }
    else {
        if (D_800B83E0 == 0) {
            idx = *(unsigned char *)(p + D_800B80DC * 0x28 + 0x26);
        }
        else if (D_800B83E0 == 1) {
            idx = *(unsigned char *)(p + D_800B80DC * 0x28 + 0x27);
        }
    }

    val = D_800B837C[idx];

    if (n > 0) {
        E *q;

        i = D_800B831C + 1;

        EN(i)->c2 = 3;
        q = EN(i);
        q->c13 = 0;
        q->s4 = 0x28;
        q->s20 = 0x28;
        q->sC = 0;
        EN(i)->s14 = 0;
        EN(i)->s16 = 0;
        EN(i)->w28 = ((int *)D_800B8388)[val];
    }

    for (i = 0; i < D_800B831C; i++) {
        if (i == D_800B80DC)
            *(unsigned char *)(D_800B8594 + i * 0x2C + 1) = 2;
        else
            *(unsigned char *)(D_800B8594 + i * 0x2C + 1) = 0;
    }

    *(unsigned char *)(D_800B8594 + D_800B831C * 0x2C + 1) = 1;
    *(unsigned char *)(D_800B8594 + D_800B831C * 0x2C + 0x2D) = 1;
    D_800B8100 = D_800B831C + 2;

    func_8008E4C0(idx, 1);

    if (D_800B7D78 & 0x6000000) {
        char *obj;
        int prod;

        obj = D_800B71A8;
        prod = *(int *)(obj + 0x38) * D_800B831C;

        D_800B8620 = 1;
        *(int *)(obj + 0x3C) = val;
        D_800B7EBC = 1;
        D_800B7D68 = D_800B7D68 | 2;
        *(int *)(obj + 0x40) = prod + D_800B80DC;
    }
    else if (D_800B7D78 & 0x8000000) {
        D_800B7E78 = 0;
        D_800B7C68 = 0;
        D_800B83E4 = 0;
        D_800B8620 = 1;
        D_800B86C8 = 1;
        D_800B7D68 = D_800B7D68 | 4;
    }
}

/* Per-frame view step: on a new entity resets the counters, interpolates two
   vectors for 16 frames, then sets the geometry and draws the entity parts. */
void func_8008E4C0(int entity, int unused)
{
    int pad[18]; /* FAKE(pad): frame size */
    int vec[4];
    short rot[4];
    VecI out1;
    VecI out2;
    int *p;


    if (D_800B8740 != entity) {
        D_800B83E4 = 0;
        D_800B82A0 = 0;
        if (D_800B8740 < entity)
            D_800BC5D4[0] = -0x3C0;
        else
            D_800BC5D4[0] = 0x780;
        D_800B8740 = entity;
    }

    if (D_800B83E4 < 0x11) {
        p = (int *)&D_800BC5CC;
        out1 = func_800943D0((VecI *)p, (VecI *)(p + 4), D_800B83E4, 0x10);
        *(V16 *)D_800BD208 = *(V16 *)&out1;
        out2 = func_800943D0((VecI *)(p - 9), (VecI *)(p - 5), D_800B83E4, 0x10);
        *(V16 *)D_800BD1F8 = *(V16 *)&out2;
        D_800B83E4 = D_800B83E4 + 1;
    }

    if (D_800B82A0 >= 0x41) {
        if (D_800B83E0 != 0)
            D_800B767C = 3;
        else
            D_800B767C = -3;
        D_800BD1FC[0] =
            func_80060B38(((D_800B82A0 - 0x40) << 3) & 0xFF8) / 24 - 0x460;
        func_800941F4(&D_800BD1FC[-9], D_800B767C, D_800BC5A4[0]);
    } else {
        D_800BC5A4[0] = func_80094294((int *)&D_800BD1D8);
    }

    D_800B82A0++;
    func_800A3DD4(D_800B7680 + 0x80);
    SetGeomOffset(0xA0, 0x140);
    func_80093F08((S32 *)&D_800BD1D8, (int)&D_800BD1D8 + 0x20);

    if (D_800B86E8 != entity) {
        func_80090910(entity, entity);
        D_800B86E8 = entity;
    }

    if (D_800B83E0 == 0) {
        vec[0] = -0x3C0;
        rot[1] = -0x400;
    } else {
        vec[0] = 0x3C0;
        rot[1] = 0x400;
    }
    vec[1] = 0;
    vec[2] = -0x3C0;
    rot[2] = 0;
    rot[0] = 0;

    func_80093F98((int *)&D_800BD1D8, vec, rot);

    if (D_800B82A0 >= 0x31) {
        func_80090660();
        func_800908C0();
        func_80091CA0(entity, entity, 1);
        func_80091CA0(entity + 0x10, entity, 1);
        func_80091CA0(entity + 0x20, entity, 1);
    } else {
        func_80091F3C(entity, entity, 1);
    }

    SetRotMatrix(&D_800BD1D8);
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);
}

/* Draws the two side models with the view matrix at D_800BD1D8, then a
   flickering bar and a black cover that shrinks as D_800B83E4 counts up. */
void func_8008E7A4(void)
{
    int pad[10]; /* FAKE(pad): frame size */
    VecI v;
    VecS c;
    int pad2[8]; /* FAKE(pad): frame size */
    int x, y, w, t;
    POLY_FT4 *p;
    TILE *tile;
    int *m;

    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    D_800BD1F8[0] = 0;
    D_800BD1FC[0] = 0;
    D_800BD200[0] = -0x690;

    SetGeomOffset(D_800B83E0 == 0 ? 0x46 : 0xFA, 0x1B8);
    func_800A3DD4(D_800B7680 + 0x80);

    m = (int *)&D_800BD1D8;
    func_80093F08((S32 *)m, (int)(m + 8));

    v.vy = 0;
    v.vz = 0;
    v.vx = -m[8];

    if ((unsigned)(D_800B83E4 - 0x119) < 0xFF)
        c.vy = 0xF80;
    else
        c.vy = (D_800B83E4 - 0x20) << 4;

    if (D_800B83E0 == 1)
        c.vy = -c.vy;

    c.vz = 0;
    c.vx = 0;
    func_80093F98((int *)&D_800BD1D8, (int *)&v, &c);

    if (D_800B83E0 == 0) {
        func_800918C8(D_800B8164[6]);
        func_800918C8(D_800B8164[5]);
    } else {
        func_800918C8(D_800B8164[7]);
        func_800918C8(D_800B8164[8]);
    }

    SetRotMatrix(&D_800BD1D8);
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);

    t = D_800B83E4;
    if (t < 0x118) {
        x = 0xD7;
        y = t + 0xA0;
        if (D_800B83E0 == 0)
            x = 0x23;

        w = D_800B7FA8 % 60 + (D_800B7FA8 & 0xF);

        if (D_800B7FA8 % 3 == 0) {
            p = D_800B7FD4 + D_800B7E14;
            p->x0 = x + w - 4;
            p->y0 = y - 8;
            p->x1 = x + w + 4;
            p->y1 = y - 8;
            p->x2 = x + w - 4;
            p->y2 = y + 8;
            p->x3 = x + w + 4;
            p->y3 = y + 8;
            addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14], p);
        }

        tile = D_800B8680[D_800B7E14] + D_800B83EC;
        tile->tag.code &= ~2;
        tile->x0 = x;
        tile->y0 = y;
        tile->w = w;
        tile->h = 2;
        tile->tag.r0 = 0xC0;
        tile->tag.g0 = 0xE0;
        tile->tag.b0 = 0xC0;
        addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, tile);
        D_800B83EC++;

        tile = D_800B8680[D_800B7E14] + D_800B83EC;
        tile->tag.code &= ~2;
        tile->x0 = x + 1;
        tile->y0 = y;
        tile->w = 0x3C;
        tile->h = 0x118 - D_800B83E4;
        tile->tag.r0 = tile->tag.g0 = tile->tag.b0 = 0;
        addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, tile);
        D_800B83EC++;
    }

    D_800B83E4 += D_800B83E4 < 0x218 ? 4 : 1;
}

void func_8008EBB0(void) {
    D_800BD210[0] -= 0x7D0;
    if (D_800BD210[0] < -0x707) {
        D_800B7EBC = 1;
        D_800B8620 = 1;
    }
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);
}

/* Starts the selection screen: lists the enabled entries of the D_800B863C
   record in D_800BC780 (D_800B8080 of them, D_800B7E44 the current one),
   clears the screen state, places the two camera vectors at D_800BD1F8 and
   D_800BD208 for the current entry and copies them to both camera records as
   position and target, then loads the current entry and a neighbour with
   func_80090910. The second vector's x is stored as p[4] and read back as
   D_800BD208 (one object under two symbols). */
void func_8008EC0C(void)
{
    int i;
    int n;
    char *base;
    int v;
    int *p;
    int neg;

    i = 0;
    n = 0;
    D_800B8620 = 0;
    D_800B8084 = 4;
    D_800B8080 = 0;
    D_800B7E44 = 0;
    D_800B7F28 = D_800B84CC;

    for (; i < 16; i++) {
        base = (char *)D_800B863C;
        if (*(base + i + 0x30) != 0) {
            if (*(short *)(base + 0x50) == i)
                D_800B7E44 = n;
            D_800BC780[n] = i;
            n++;
            D_800B8080++;
        }
    }

    D_800B7ED8 = 0;
    p = D_800BD1F8;

    D_800B7BE8 = 0xC0;
    D_800B7684 = 0;
    D_800B86A4 = 0;
    D_800B85B8 = 0;
    D_800B83E4 = 0;
    D_800B82A0 = 0;
    D_800B8308 = 0;
    D_800B7BEC = 0;
    D_800B8430 = 0;

    D_800BD1FC[0] = -800;
    D_800BD200[0] = 1800;
    D_800BD20C[0] = -100;
    D_800BD210[0] = 100;
    D_800B819C = 0x180;
    D_800B81A0 = 0x180;

    v = -D_800B7E44 * 3000;
    *p = v + 800;
    p[4] = v;
    CAM[0].pos = *(V16 *)p;

    CAM[1].pos = *(V16 *)D_800BD208;
    CAM[0].tgt.w[0] = -D_800B7E44 * 3000 + 800;
    CAM[0].tgt.w[1] = -800;
    CAM[0].tgt.w[2] = 1800;
    CAM[1].tgt.w[0] = -D_800B7E44 * 3000;
    CAM[1].tgt.w[1] = -100;
    CAM[1].tgt.w[2] = 100;

    D_800BC5A4[0] = func_80094294(p - 8);
    func_80090910(D_800BC780[D_800B7E44], D_800B7E44);

    if (D_800B8080 >= 2) {
        if (D_800B7E44 + 1 < D_800B8080)
            func_80090910(D_800BC780[D_800B7E44 + 1], D_800B7E44 + 1);
        else
            func_80090910(D_800BC780[D_800B7E44 - 1], D_800B7E44 - 1);
    }

    neg = -1;
    D_800B81E0 = neg;
    func_8008EEB0();
    D_800B80E4 = neg;
    if (func_8006903C() != 2)
        func_80068DD4(1, 1, 2);
    D_800B81E4 = 0;
}

/* Copies the position of menu entry D_800B80DC (entry 0 when D_800B83E0 is
   0) to the selected entry D_800B7E44, then sets up the D_800B8080 entries
   spaced 100 apart around the selected one, each other entry taking its
   position from the selected entry's x and its own fields. `idx`, `cd` and
   `b` are reused in the loop for the selected index, the entry address and
   the table base. */
void func_8008EEB0(void)
{
    int idx;
    int cd;
    int i;
    int b;

    if (D_800B83E0 == 0)
        idx = 0;
    else
        idx = D_800B80DC;
    cd = D_800B7E44;
    b = D_800B8594;
    {
        E *d = (E *)(cd * 0x2C + b);
        E *s = (E *)(idx * 0x2C + b);
        d->s20 = d->s4 = s->s4;
        d->s22 = d->s6 = s->s6;
        d->s24 = d->s8 = s->s8;
        D_800B80F0 = cd;
        d->s26 = d->sA = s->sA;
    }
    for (i = 0; i < D_800B8080; i++) {
        *(char *)(i * 0x2C + D_800B8594 + 2) = 4;
        {
            E *p;
            b = D_800B8594;
            cd = i * 0x2C + b;
            p = (E *)cd;
            idx = D_800B7E44;
            p->s18 = (i - idx) * 100 + 0x78;
            p->s1A_ = 0x28;
            p->s1C = 0x50;
            p->s1E = 0x28;
            if (i != idx) {
                E *s = (E *)(idx * 0x2C + b);
                p->s20 = p->s4 = s->s18;
                p->s22 = p->s6 = p->s1A_;
                p->s24 = p->s8 = p->s1C;
                p->s26 = p->sA = p->s1E;
            }
        }
        {
            E *e = EN(i);
            e->c13 = 0;
            e->sC = 0;
            e->sE = 7;
        }
        {
            E *e = EN(i);
            e->c11 = 0xC;
            e->c10 = 0xC;
        }
        {
            E *e = EN(i);
            e->s14 = 1;
            e->s16 = 0;
            e->w28 = ((int *)D_800B8388)[((unsigned char *)D_800B837C)[D_800BC780[i]]];
        }
    }
}

/* When func_800984B8(0, 0x20) reports 1, records entry D_800B7E44 (its byte
   at D_800BC780) in the work areas and bumps its two counters; input bits
   0x6000000 set D_800B7684, bits 0x8000000 set D_800B8620 and the
   D_800B7EBC request. Declared int: retail leaves v0 live at its exits. */
/* PROTO: declared int although it returns no value; retail leaves v0 live at its exits */
int func_8008F080(void)
{
    int i;
    int c;
    char *p;
    unsigned char *r;
    int t;
    int v;
    int a;
    int b;
    unsigned char u;
    unsigned char *q;

    if (D_800B8620 == 1)
        func_8008EC0C();

    if (D_800B80E4 < 0) {
        func_8008F2D0();
        func_8008F644(D_800B7E44, 0);
        func_80098258(0);
    } else if (func_800984B8(0, 0x20) == 1) {
        i = D_800B7E44;
        q = (unsigned char *)D_800B837C;
        p = D_800B71A8;
        c = D_800BC780[i];
        D_800B801C = i;
        do { } while (0); /* FAKE(block): keeps the loads below after the store */
        r = (unsigned char *)D_800B863C;
        *(int *)(p + 0x34) = q[c];
        r += c;
        u = r[0x40];
        if (u < 0xFA)
            r[0x40] = u + 1;

        c = ((unsigned char *)D_800B837C)[c];
        v = ((short *)((unsigned char *)D_800B8670 + 0x1D0))[c];
        if (v < 0x7FFF) {
            if (v < 0)
                ((short *)((unsigned char *)D_800B8670 + 0x1D0))[c] = 0;
            ((unsigned short *)((unsigned char *)D_800B8670 + 0x1D0))[c] =
                ((unsigned short *)((unsigned char *)D_800B8670 + 0x1D0))[c] + 1;
        }

        D_800B84BC = 1;
        do { } while (0); /* FAKE(block): as above */
        {
            unsigned char *r2 = (unsigned char *)D_800B863C;
            char *p2 = D_800B71A8;
            int *m2;
            a = *(int *)(r2 + 0x54);
            m2 = D_800B8670;
            b = *(int *)(p2 + 0x4C);
            D_800B7F8C = 4;
            *(int *)(p2 + 0x44) = a;
            m2[0x83] = b;
        }
    }

    if (D_800B7D78 & 0x6000000) {
        t = ((unsigned char *)D_800B8594)[2];
        if (t == 1) {
            D_800B7684 = t;
            *(short *)((char *)D_800B863C + 0x50) = D_800BC780[D_800B7E44];
            return;
        }
    }

    if (D_800B7D78 & 0x8000000) {
        t = ((unsigned char *)D_800B8594)[2];
        if (t == 1) {
            D_800B8620 = 1;
            if (D_800B80E4 < 0 && D_800B7684 == 0) {
                if (((unsigned char *)D_800B863C)[0x5A] != 0 && ((unsigned char *)D_800B863C)[0x5B] != 0)
                    D_800B7EBC = -2;
                else if (*(int *)(D_800B7EFC + 0xC28) == 0)
                    D_800B7EBC = -2;
                else
                    D_800B7EBC = -1;
            }
            func_80062DD0(0x18);
            func_80062DD0(0x1A);
            D_800B7D68 |= 4;
        }
    }
}

/* Update of a row of D_800B8080 entries with a cursor D_800B7E44: once every
   entry is in state 1 the bits of D_800B81E4 step the cursor, the entries
   are given new target positions and func_80090A08 is called for the row
   D_800B81E0 after a delay counted in D_800B86A4. */
void func_8008F2D0(void)
{
    int moved;
    int i;
    int count;
    E *p;

    moved = 0;

    if (D_800B7684 == 1) goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    if (EN(D_800B7E44)->c2 != 1) goto done;
    if (D_800B7EBC != 0) goto done;

    count = D_800B8080;
    for (i = 0; i < count; i++) {
        if (EN(i)->c2 != 1) break;
    }
    if (i != D_800B8080) goto done;

    if (D_800B81E4 & 0x1000000) {
        if (D_800B7E44 < i - 1) {
            moved = 1;
            D_800B7E44 = D_800B7E44 + 1;
            D_800B8290 = 1;
            D_800B85B8 = 0;
            D_800B81E0 = D_800B7E44 + 1;
            D_800B7D68 = D_800B7D68 | 1;
        }
    } else if (D_800B81E4 & 0x800000) {
        if (D_800B7E44 > 0) {
            moved = 1;
            D_800B7E44 = D_800B7E44 - 1;
            D_800B8290 = -1;
            D_800B85B8 = 0;
            D_800B81E0 = D_800B7E44;
            D_800B7D68 = D_800B7D68 | 1;
        }
    }

    if (D_800B7E44 > 0 &&
        EN(D_800B7E44)->c2 == 1) {
        func_8009882C(1, 0xC, 0x60);
    }
    if (D_800B7E44 < D_800B8080 - 1 &&
        EN(D_800B7E44)->c2 == 1) {
        func_8009882C(0, 0x12C, 0x60);
    }

done:
    if (D_800B86A4 == 1) {
        /* PROTO: the call passes a second argument the callee does not take. */
        ((void (*)(int, int))func_80090A08)(D_800BC780[D_800B81E0], D_800B81E0);
        D_800B86A4 = 0;
    } else if (D_800B86A4 == 0xF) {
        D_800B86A4 = 1;
    } else if (moved == 1) {
        if (D_800B81E0 >= 0 && D_800B81E0 < D_800B8080) {
            if (D_800B83E4 >= 2) D_800B83E4 = D_800B83E4 - 1;
            if (D_800B82A0 >= 2) D_800B82A0 = D_800B82A0 - 1;
            D_800B86A4 = 0xF;
        }
    }

    if (moved == 1) {
        for (i = 0; i < D_800B8080; i++) {
            EN(i)->c2 = 3;
            p = EN(i);
            p->s18 = 100 * (i - D_800B7E44) + 0x78;
            p->sC = 0;
            p->s20 = p->s4;
        }
    }

    for (i = 0; i < D_800B8080; i++) {
        if (i == D_800B7E44)
            EN(i)->c1 = 2;
        else
            EN(i)->c1 = 0;
    }

    D_800B8100 = D_800B8080;
}

#define BD(o) ((int *)((char *)&D_800BD1D8 + (o)))

/* Camera step for entry k: while D_800B8290 is set, slides the camera 3000
   units sideways over 12 frames (saving and restoring the camera records in
   D_800BF5C8); otherwise steps along the six-point path in D_800AF1B0 and
   D_800AF228. Then sets the view matrix, runs the D_800B7684 sequence and
   draws entry k and the next one. */
void func_8008F644(int k, int a1)
{
    Blk32 m;
    int gap[2]; /* FAKE(pad): frame size */
    short r[4];
    Blk32 m2;
    int v[4];
    VecI ra;
    VecI rb;
    S96 tab;
    int *cnt;
    int lim;
    int d;
    int i;
    int j;
    int t;
    int u;

    if (D_800B8290 != 0) {
        if (D_800B85B8 == 0) {
            D_800BF5C8 = D_800BC5A0;
            CAM[0].pos = *(V16 *)BD(0x20);
            CAM[1].pos = *(V16 *)BD(0x30);
            CAM[0].tgt = *(V16 *)BD(0x20);
            CAM[1].tgt = *(V16 *)BD(0x30);
            d = 3000;
            if (D_800B8290 > 0)
                d = -3000;
            CAM[0].tgt.w[0] += d;
            CAM[1].tgt.w[0] += d;
            D_800BF5C8.c[0].pos.w[0] += d;
            D_800BF5C8.c[1].pos.w[0] += d;
            D_800BF5C8.c[0].tgt.w[0] += d;
            D_800BF5C8.c[1].tgt.w[0] += d;
            D_800B7CE8 = D_800B819C;
            D_800B7CF4 = D_800B81A0;
            D_800B81A0 = D_800B8068;
            D_800B819C = D_800B8068;
        }
        cnt = &D_800B85B8;
        lim = 12;
        D_800B8308 = 0;
        if (D_800B85B8 == lim) {
            D_800B8290 = 0;
            D_800BC5A0 = D_800BF5C8;
            D_800B819C = D_800B7CE8;
            D_800B81A0 = D_800B7CF4;
        }
        if (D_800B8290 != 0)
            goto step; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }
    {
        i = D_800B8430;
        if (D_800B82A0 == D_800AF180[i]) {
            if (++D_800B8430 == 6)
                D_800B8430 = 0;
            D_800B83E4 = 0;
            CAM[0].pos = D_800AF1B0[i];
            CAM[1].pos = D_800AF228[i];
            CAM[0].tgt = D_800AF1B0[D_800B8430];
            CAM[1].tgt = D_800AF228[D_800B8430];
            CAM[0].pos.w[0] -= k * 3000;
            CAM[1].pos.w[0] -= k * 3000;
            CAM[0].tgt.w[0] -= k * 3000;
            CAM[1].tgt.w[0] -= k * 3000;
            D_800B819C = D_800AF210[i];
            D_800B81A0 = D_800AF210[D_800B8430];
        }
        if (D_800B82A0 >= D_800AF180[5])
            D_800B82A0 = 0;
        cnt = &D_800B83E4;
        lim = D_800AF198[D_800B8430];
        D_800B82A0++;
    }
step:
    D_800B8308++;
    if (*cnt <= lim) {
        ra = func_800943D0((VecI *)&CAM[1].pos, (VecI *)&CAM[1].tgt, *cnt, lim);
        *(VecI *)D_800BD208 = ra;
        rb = func_800943D0((VecI *)&CAM[0].pos, (VecI *)&CAM[0].tgt, *cnt, lim);
        *(VecI *)D_800BD1F8 = rb;
        D_800B8068 = (D_800B81A0 - D_800B819C) * *cnt / lim + D_800B819C;
        *cnt += 1;
    }

    k = (0x5DC - BD(0x30)[0]) / 3000;
    func_800A3DD4(D_800B8068);
    SetGeomOffset(0xA0, 0x140);
    func_80093F08((S32 *)BD(0), (int)BD(0x20));
    m = *(Blk32 *)BD(0);
    v[0] = BD(0x20)[0] + k * 3000;
    v[1] = D_800BD1D8.a;
    v[2] = D_800BD1D8.b;
    func_80093E8C((int *)&D_800BD1D8, v);
    SetTransMatrix(&D_800BD1D8);
    SetRotMatrix(&m);
    if (D_800B81E0 == k) {
        func_80090950(D_800BC780[k], k);
        D_800B81E0 = -1;
    }
    if (D_800B8308 == 0x10)
        D_800B7D68 |= 0x100;
    if (D_800B8308 > 0x10) {
        func_80090660();
        func_800908C0();
        if (D_800B7684 == 1) {
            tab = D_8001A5CC;
            if (D_800B7ED8 == 0) {
                func_80062984(0x18, 0x30, 0x30);
                func_80068DD4(2, 0, 0);
            }
            if (D_800B7ED8 < 0x40) {
                t = D_800B7ED8 * D_800B7ED8 >> 3;
                t = (t & 0x7F) + ((t & 0xFFF80) << 1);
                func_80062D2C(0x18, t + 0x2100);
            }
            if (D_800B7ED8 == 0x40)
                func_80062984(0x1A, 0x40, 0x40);
            v[0] = k * 3000;
            v[1] = 0;
            if (D_800B7ED8 > 0x40) {
                if (D_800B7ED8 == D_800B7BE8 - 1)
                    u = D_800B7BE8 - 0x42;
                else
                    u = D_800B7ED8 - 0x40;
                v[2] = -(u * u >> 3);
            } else
                v[2] = 0;
            if (D_800B7ED8 < 0x60)
                r[0] = tab.s[D_800B7ED8] / 8;
            else
                r[0] = 0;
            r[2] = 0;
            r[1] = 0;
            func_80093F98((int *)&D_800BD1D8, v, r);
            if (D_800B7ED8 >= 0x40 || (D_800B7FA8 & 1))
                D_800B7ED8++;
            if (D_800B7BEC < 3) {
                if (D_800B7D78 & 0x4000000)
                    D_800B7BEC++;
                if (D_800B7D78 & 0x2000000)
                    D_800B7BEC = 3;
            }
            if (D_800B7BEC == 3) {
                D_800B7BEC = 4;
                D_800B7BE8 = D_800B7ED8 + 1;
            }
            if (D_800B7ED8 == D_800B7BE8) {
                D_800B7EBC = 9;
                D_800B7D68 |= 0x20;
            }
        } else {
            D_800B7BEC = 0;
            D_800B7BE8 = 0xC0;
            func_80062DD0(0x18);
            func_80062DD0(0x1A);
        }
        if (D_800B806C == 1 && D_800B827C == D_800B806C) {
            D_800B7ED8 = 0;
            D_800B8100 = 0;
            D_800B7684 = 0;
        }
        func_80091CA0(D_800BC780[k], k, 0);
        r[2] = 0;
        r[1] = 0;
        r[0] = 0;
        RotMatrix(r, &m2);
        SetRotMatrix(&m);
        SetMulRotMatrix(&m2);
        func_80091CA0(D_800BC780[k] + 0x10, k, 0);
        func_80091CA0(D_800BC780[k] + 0x20, k, 0);
    } else {
        func_800915A0(D_800B8164[2]);
        func_80091F3C(D_800BC780[k], k, 0);
    }

    if (D_800B7ED8 == 0 && D_800B7EBC == 0
        && ((short *)D_800B8594)[3] == ((short *)D_800B8594)[0xD]) {
        func_80090D58(D_800BC780[k++]);
    } else {
        if (D_800B7ED8 == 1) {
            D_800B8084 = -1;
            for (j = 0; j < 16; j++) {
                D_800B80F0 = -1;
                if (j != k) {
                    E *e = EN(j);
                    *(short *)&e->s1A_ = -0x40;
                    e->c2 = 3;
                    e->s20 = e->s4;
                    e->s22 = e->s6;
                    e->s24 = e->s8;
                    e->s26 = e->sA;
                }
            }
        }
        k++;
    }

    v[0] = BD(0x20)[0] + k * 3000;
    if (k >= 0 && k < D_800B8080) {
        v[1] = D_800BD1D8.a;
        v[2] = D_800BD1D8.b;
        func_80093E8C((int *)&D_800BD1D8, v);
        SetTransMatrix(&D_800BD1D8);
        SetRotMatrix(&m);
        if (D_800B81E0 == k) {
            func_80090950(D_800BC780[k], k);
            D_800B81E0 = -1;
        }
        func_80091F3C(D_800BC780[k], k, 0);
        func_800915A0(D_800B8164[2]);
        if (D_800B802C & 0x20)
            func_8009029C(k, -0x3E8, -0x1388);
        else
            func_8009029C(k, 0x3E8, -0x1B58);
    }
    SetRotMatrix(&D_800BD1D8);
    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0x180);
}

void func_8009029C(int i, int x, int y) {
    int v[3];
    if (D_800BD1D8.n > 0) {
        v[0] = D_800BD1F8[0] + x + i * 3000;
    } else {
        v[0] = D_800BD1F8[0] + y + i * 3000;
    }
    v[1] = D_800BD1D8.a;
    v[2] = D_800BD1D8.b;
    func_80093E8C((int *)&D_800BD1D8, v);
    SetTransMatrix((S32 *)&D_800BD1D8);
    SetRotMatrix((S32 *)&D_800BD1D8);
    func_800915A0(D_800B8164[4]);
}

void func_80090374(void)
{
    int i;
    int j;
    int k;
    int n;
    int n0;
    unsigned char col[3][4];
    void **pp;
    void **pp2;
    char *p;
    char *base;
    char *q;

    j = 0;
    n0 = 0x400;
    pp = D_800B8768;

    while (j < 2) {
        *pp = func_8006452C(0x88);
        i = 0;
        pp2 = pp;
        n = n0;
        while (i < 0x10) {
            ((Rec800B8768 *)*pp2)[i].f0 = (func_80060B38(n) << j) >> 5;
            ((Rec800B8768 *)*pp2)[i].f1 = 0;
            ((Rec800B8768 *)*pp2)[i].f2 =
                (func_80060B38(i << 8) << j) >> 5;
            n -= 0x100;
            i++;
        }
        j++;
        pp++;
    }

    p = (char *)D_800B8768[0];
    base = (char *)D_800B7F50;
    *(short *)(p + 0x84) = 0;
    *(short *)(p + 0x82) = 0;
    *(short *)(p + 0x80) = 0;

    p = (char *)D_800B8768[1];
    k = 0;
    *(short *)(p + 0x84) = 0;
    *(short *)(p + 0x82) = 0;
    *(short *)(p + 0x80) = 0;

    col[0][0] = 0x80;
    col[0][1] = 0x80;
    col[0][2] = 0xB0;
    col[1][0] = 0x60;
    col[1][1] = 0x60;
    col[1][2] = 0x90;
    col[2][0] = 0;
    col[2][1] = 0;
    col[2][2] = 0;

    while (k < 8) {
        *(void **)base = func_8006452C(0x480);
        j = 0;
        while (j < 0x20) {
            q = (char *)(*(void **)base) + j * 0x24;
            *(u32 *)(q + 0) = 0x08000000;
            *(u32 *)(q + 4) = 0x38000000;

            if (j < 0x10) {
                q[4]    = col[0][0];
                q[5]    = col[0][1];
                q[6]    = col[0][2];
                q[0xC]  = col[1][0];
                q[0xD]  = col[1][1];
                q[0xE]  = col[1][2];
                q[0x14] = col[0][0];
                q[0x15] = col[0][1];
                q[0x16] = col[0][2];
                q[0x1C] = col[1][0];
                q[0x1D] = col[1][1];
                q[0x1E] = col[1][2];
            } else {
                q[4]    = col[1][0];
                q[5]    = col[1][1];
                q[6]    = col[1][2];
                q[0xC]  = col[2][0];
                q[0xD]  = col[2][1];
                q[0xE]  = col[2][2];
                q[0x14] = col[1][0];
                q[0x15] = col[1][1];
                q[0x16] = col[1][2];
                q[0x1C] = col[2][0];
                q[0x1D] = col[2][1];
                q[0x1E] = col[2][2];
            }

            if (j != 0) {
                *(u32 *)(q - 0x24) =
                    (*(u32 *)(q - 0x24) & 0xFF000000) |
                    ((u32)q & 0xFFFFFF);
            }
            j++;
        }
        k += 4;
        base += 4;
    }

    func_80090CAC();
}

/* Projects two rings of 17 points with the GTE and fills the 32 quad texture
   coordinates of the ring primitives, then links the last one into the
   current ordering table. */
void func_80090660(void)
{
    struct {
        u16 uv[2][17][2];
        u16 out[2][17];
    } s;
    int i, j, k, m;
    int t0, t1;
    u16 *p;
    int idx;
    u32 *ot;

    i = 0;
    for (; i < 2; i++) {
        for (j = 0; j < 17; j++) {
            s.out[i][j] = RotTransPers((short *)((u8 *)D_800B8768[i] + j * 8),
                                        s.uv[i][j], &t0, &t1);
        }
    }

    i = 0;
    for (; i < 32; i++) {
        p = (u16 *)((u8 *)D_800B7F50[D_800B7E14] + i * 0x24);
        if (i < 16) {
            m = i + 1;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][16][0];
            p[5] = s.uv[0][16][1];
            p[8] = s.uv[0][i][0];
            p[9] = s.uv[0][i][1];
            p[12] = s.uv[0][16][0];
            p[13] = s.uv[0][16][1];
            p[16] = s.uv[0][m][0];
            p[17] = s.uv[0][m][1];
        } else {
            k = i - 16;
            m = i - 15;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][k][0];
            p[5] = s.uv[0][k][1];
            p[8] = s.uv[1][k][0];
            p[9] = s.uv[1][k][1];
            p[12] = s.uv[0][m][0];
            p[13] = s.uv[0][m][1];
            p[16] = s.uv[1][m][0];
            p[17] = s.uv[1][m][1];
        }
    }

    idx = D_800B7E14;
    ot = (u32 *)(*(int *)(idx * 4 + D_800B8008 + 0x178) + 0x1FFC);
    setaddr(p, getaddr(ot));
    setaddr(*(int *)(idx * 4 + D_800B8008 + 0x178) + 0x1FFC, D_800B7F50[idx]);
}

void func_800908C0(void) { func_800915A0(D_800B8164[0]); func_800915A0(D_800B8164[1]); func_800915A0(D_800B8164[3]); }

void func_80090910(int a, int b) { func_80090A08(a); func_80090950(a, b); }

void func_80090950(int a0, int a1) {
    u8 *p = D_800B83D0;
    RECT r, r2;
    r.x = (a1 & 1) ? 0x180 : 0x100;
    r.y = 0x1EA;
    r.w = 0x80;
    r.h = 1;
    LoadImage(&r, (u32 *)(p + 0x14));
    r2.x = (a1 & 1) ? 0x340 : 0x300;
    r2.y = 0;
    r2.w = 0x40;
    r2.h = 0x100;
    LoadImage(&r2, (u32 *)(p + ((*(unsigned *)(p + 8) >> 2) << 2) + 0x14));
    DrawSync(0);
}

void func_80090A08(int a) { func_8007B790((u8 *)((int)D_800BC0F0[0] + *(int *)((char *)D_800BC0F0[0] + a * 4 + 4)), D_800B83D0); }

void func_80090A48(int x, int y, int w, int h)
{
    TILE *tile;
    int i;
    int code;

    for (i = 0; i < 6; i++) {
        tile = D_800B8680[D_800B7E14] + D_800B83EC;
        code = *((u8 *)tile + 7);
        *((u8 *)tile + 4) = 0;
        *((u8 *)tile + 5) = 0xFF;
        *((u8 *)tile + 6) = 0;

        code &= 0xFD;
        *((u8 *)tile + 7) = code;

        if (i == 0) {
            *((u16 *)((u8 *)tile + 8)) = x;
            *((u16 *)((u8 *)tile + 10)) = y + h;
            *((u16 *)((u8 *)tile + 12)) = w;
            *((u16 *)((u8 *)tile + 14)) = 2;
        } else if (i == 1) {
            *((u16 *)((u8 *)tile + 8)) = x + w / 2;
            *((u16 *)((u8 *)tile + 10)) = y + h - 8;
            *((u16 *)((u8 *)tile + 12)) = i;
            *((u16 *)((u8 *)tile + 14)) = 8;
        } else if (i == 2) {
            *((u16 *)((u8 *)tile + 8)) = x + w - 1;
            *((u16 *)((u8 *)tile + 10)) = y + h - 0x10;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 0x10;
        } else if (i == 3) {
            *((u16 *)((u8 *)tile + 8)) = x;
            *((u16 *)((u8 *)tile + 10)) = y;
            *((u16 *)((u8 *)tile + 12)) = w;
            *((u16 *)((u8 *)tile + 14)) = 2;
        } else if (i == 4) {
            *((u16 *)((u8 *)tile + 8)) = x + w / 2;
            *((u16 *)((u8 *)tile + 10)) = y + 2;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 8;
        } else if (i == 5) {
            *((u16 *)((u8 *)tile + 8)) = x + w - 1;
            *((u16 *)((u8 *)tile + 10)) = y + 2;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 0x10;
        }

        addPrim((u32 *)(*(u32 **)((D_800B7E14 << 2) + D_800B8008 + 0x178) + 2),
                (u32 *)tile);
        D_800B83EC++;
    }

    tile = D_800B8680[D_800B7E14] + D_800B83EC;
    *((u8 *)tile + 4) = 0;
    *((u8 *)tile + 5) = 0;
    *((u8 *)tile + 6) = 0;
    *((u16 *)((u8 *)tile + 8)) = x;
    *((u16 *)((u8 *)tile + 10)) = y;
    *((u16 *)((u8 *)tile + 12)) = w;
    *((u16 *)((u8 *)tile + 14)) = h;

    *((u8 *)tile + 7) |= 2;

    addPrim((u32 *)(*(u32 **)((D_800B7E14 << 2) + D_800B8008 + 0x178) + 3),
            (u32 *)tile);
    D_800B83EC++;
}

void func_80090CAC(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        D_800B7E30[i] = (POLY_F4 *)func_8006452C(0x150);
        for (j = 0; j < 14; j++) {
            SetPolyF4(D_800B7E30[i] + j);
        }
    }
    for (j = 6; j >= 0; j--) {
        D_800BC248[j - 6] = 0;
    }
}

/* Draws seven horizontal gauge bars with their labels: each bar's width
   in D_800BC230 moves towards value * 12 + 8 (the values come from row
   D_800B837C[arg0] of the D_800B8650 table) by 1 or 2 per call, and is
   drawn as two flat quads in the colour D_800AF288[i] and a darker shade.
   Rows 9, 14, 15 and 23 get the extra label D_8001A6F8. */
void func_80090D58(int arg0)
{
    int xs[7];
    int i;
    int y;
    int h;
    int id;
    unsigned char b, r, g;
    POLY_F4 *p;

    *(Blk28 *)xs = *(Blk28 *)D_8001A6DC;
    id = *(unsigned char *)(D_800B837C + arg0);
    func_80090A48(0, 0x118, 0x80, 0xA0);
    y = 0x118;
    for (i = 0; i < 7; i++) {
        h = *(unsigned char *)(D_800B8650 + (id * 7 + i)) * 12 + 8;
        if (D_800BC230[i] < h) {
            if (h - D_800BC230[i] < 0x11)
                D_800BC230[i] = D_800BC230[i] + 1;
            else
                D_800BC230[i] = D_800BC230[i] + 2;
        }
        if (h < D_800BC230[i]) {
            if (D_800BC230[i] - h < 0x11)
                D_800BC230[i] = D_800BC230[i] - 1;
            else
                D_800BC230[i] = D_800BC230[i] - 2;
        }
        h = D_800BC230[i];
        r = D_800AF288[i].r;
        g = D_800AF288[i].g;
        b = D_800AF288[i].b;
        p = &D_800B7E30[D_800B7E14][i * 2];
        p->y2 = y + 0x18;
        p->y3 = y + 0x18;
        p->tag.r0 = r - 0x50;
        p->tag.g0 = g - 0x50;
        p->tag.b0 = b - 0x50;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->x3 = h;
        addPrim((P_TAG *)(*(unsigned int **)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 2), p);
        p = &D_800B7E30[D_800B7E14][i * 2 + 1];
        if (h < 8)
            h = 8;
        p->tag.r0 = r;
        p->tag.g0 = g;
        p->tag.b0 = b;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->y2 = y + 0xE;
        p->x3 = h - 4;
        p->y3 = y + 0xE;
        addPrim((P_TAG *)(*(unsigned int **)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 2), p);
        D_800B83A8 = 4;
        D_800B83AC = 3;
        func_80080428(xs[i], 0x11, y + 0x14);
        D_800B83AC = 1;
        func_80080428(xs[i], 0x10, y + 0x12);
        y += 0x14;
    }
    if (id == 9 || id == 0xE || id == 0xF || id == 0x17)
        func_80080428((int)D_8001A6F8, 0x10, 0x104);
    D_800B83A8 = 1;
    D_800B83AC = 0;
}

void func_800910F0(void)
{
    int i;
    int n;
    int *p;

    D_800B8168 = (int *)func_8006452C(0x100);
    D_800B8164 = (int *)func_8006452C(0x40);
    D_800B7FA4 = (int *)func_8006452C(0x58);
    D_800B7F68 = (int *)func_8006452C(0x40);

    p = (int *)D_800BC108[0];
    n = *p;
    for (i = 0; i < n; i++) {
        D_800B8168[i] = D_800BC108[0] + p[i + 1];
    }

    p = (int *)D_800BC104[0];
    n = *p;
    for (i = 0; i < n; i++) {
        if (n < 0x10) {
            D_800B8164[i] = D_800BC104[0] + p[i + 1];
        }
    }

    p = ((int **)D_800B8164)[12];
    n = *p;
    for (i = 0; i < n; i++) {
        D_800B7FA4[i] = (int)((int **)D_800B8164)[12] + p[i + 1];
    }

    p = ((int **)D_800B8164)[13];
    n = *p;
    for (i = 0; i < n; i++) {
        D_800B7F68[i] = (int)((int **)D_800B8164)[13] + p[i + 1];
    }
}

/* Like func_800915A0, for func_80092970; also clears D_800B81DC before the call. */
void func_80091274(int arg)
{
    int *p;
    int *q;
    int t;
    int u;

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

    t = *(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178);
    u = *(int *)(D_800B7FF8 + 0x14);
    *(int *)0x1F8003E8 = 30000;
    D_800B81DC = 0;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    func_80092970((unsigned char *)arg);

    q = (int *)D_800B8228;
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
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Saves the scratchpad words 0..0x48 (except 0x1C) into D_800B8228, sets up
   the camera slots at 0x1F8003D8..E8, runs func_80092274 and restores them. */
void func_800915A0(int arg)
{
    int *p;
    int *q;
    int t;
    int u;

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

    t = *(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178);
    u = *(int *)(D_800B7FF8 + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    func_80092274((unsigned char *)arg);

    q = (int *)D_800B8228;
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
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

void func_800918C8(int a)
{
    int *p;
    int *q;
    int t;
    int u;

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

    t = *(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178);
    u = *(int *)(D_800B7FF8 + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    func_800935F0(a, -1, 0);

    q = (int *)D_800B8228;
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
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Allocates the D_800B8160 (32) and D_800B8154 (16) pointer tables and
   fills them with the entries of the table at D_800BC0F4[0], made absolute;
   entries from 32 on go to D_800B8154. */
void func_80091BF0(void)
{
    int *h;
    int n;
    int i;

    D_800B8160 = (int *)func_8006452C(0x80);
    D_800B8154 = (int *)func_8006452C(0x40);
    h = (int *)D_800BC0F4[0];
    n = h[0];
    for (i = 0; i < n; i++) {
        if (i < 32) {
            D_800B8160[i] = (int)D_800BC0F4[0] + h[i + 1];
        } else {
            D_800B8154[i - 32] = (int)D_800BC0F4[0] + h[i + 1];
        }
    }
}

/* Saves the scratchpad words to D_800B8228, sets the OT and primitive buffer
   pointers, draws D_800B8160 entry a with func_800935F0 (or, from 0x20 on,
   D_800B8154 entry a - 0x20 with func_80092970) and restores the scratchpad. */
void func_80091CA0(int a, int b, int c)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)D_800B8228;

    ((ScratchSave *)p)->w[0] = *(int *)0x1F800000;
    ((ScratchSave *)p)->w[1] = *(int *)0x1F800004;
    ((ScratchSave *)p)->w[2] = *(int *)0x1F800008;
    ((ScratchSave *)p)->w[3] = *(int *)0x1F80000C;
    ((ScratchSave *)p)->w[4] = *(int *)0x1F800010;
    ((ScratchSave *)p)->w[5] = *(int *)0x1F800014;
    ((ScratchSave *)p)->w[6] = *(int *)0x1F800018;
    ((ScratchSave *)p)->w[8] = *(int *)0x1F800020;
    ((ScratchSave *)p)->w[9] = *(int *)0x1F800024;
    ((ScratchSave *)p)->w[10] = *(int *)0x1F800028;
    ((ScratchSave *)p)->w[11] = *(int *)0x1F80002C;
    ((ScratchSave *)p)->w[12] = *(int *)0x1F800030;
    ((ScratchSave *)p)->w[13] = *(int *)0x1F800034;
    ((ScratchSave *)p)->w[14] = *(int *)0x1F800038;
    ((ScratchSave *)p)->w[15] = *(int *)0x1F80003C;
    ((ScratchSave *)p)->w[16] = *(int *)0x1F800040;
    ((ScratchSave *)p)->w[17] = *(int *)0x1F800044;
    ((ScratchSave *)p)->w[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178);
    u = ((int *)D_800B7FF8)[5];
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    if (a < 0x20) {
        func_800935F0(D_800B8160[a], b, c);
    } else {
        D_800B81DC = 1;
        func_80092970((unsigned char *)D_800B8154[a - 0x20]);
    }

    q = (int *)D_800B8228;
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
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Like func_800915A0, for func_80092F8C on the D_800B8160 entry a. */
void func_80091F3C(int a, int b, int c)
{
    int *p;
    int *q;
    int t;
    int u;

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

    t = *(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178);
    u = *(int *)(D_800B7FF8 + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    func_80092F8C((unsigned char *)D_800B8160[a], b, c);

    q = (int *)D_800B8228;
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
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Transforms a model's vertices three at a time with the GTE, writing the
   screen coordinates and a quarter of each depth to scratchpad tables, then
   hands the data at the header's halfword offset 6 to func_800923E0 and
   func_80092674 when header bytes 0 and 1 are non-zero. A model whose tag
   is not 0x5920 is only counted in D_800B82C4. The counter's two updates are in
   do { } while (0) blocks: that loop-depth weighting (7 references over 44
   insns) is what puts it in the register before the vertex offset's. */
void func_80092274(unsigned char *arg)
{
    int pad[2]; /* FAKE(pad): frame size */
    unsigned char *a;
    unsigned char *v;
    int i;
    int n;
    unsigned char *p;
    int zoff;
    int sxyoff;
    int sxybase;
    int z0;
    int sz0;
    int z1;
    int sz1;
    int z2;
    int sz2;
    unsigned char *q;

    a = arg;
    if (*(unsigned short *)(a + 2) != 0x5920) {
        D_800B82C4++;
        return;
    }
    i = 0;
    v = a + 8;
    n = a[4];
    if (n > 0) {
        sxybase = 0x1F800000;
        z0 = 0x1F80027C;
        sz0 = 0x1F8003B8;
        z1 = 0x1F80027E;
        sz1 = 0x1F8003BC;
        z2 = 0x1F800280;
        sz2 = 0x1F8003C0;
        zoff = -6;
        sxyoff = -0xC;
        p = v;
      top:
        gte_ldv3c(p);
        gte_rtpt();
        zoff += 6;
        sxyoff += 12;
        p += 24;
        do { i += 3; } while (0); /* FAKE(block): counter update; the do-while (0) loop-depth weighting puts the counter in the register before the vertex offset's */
        gte_stsxy3c((int *)(sxyoff + sxybase));
        gte_stsz3c((int *)0x1F8003B8);
        *(short *)(zoff + z0) = *(int *)sz0 >> 2;
        *(short *)(zoff + z1) = *(int *)sz1 >> 2;
        *(short *)(zoff + z2) = *(int *)sz2 >> 2;
        do { if (i < a[4]) goto top; } while (0); /* FAKE(block): counter update; as the do-while (0) above */ /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }
    q = arg + *(unsigned short *)(a + 6);
    if (a[0])
        q = (unsigned char *)func_800923E0((u32 *)q, a[0]);
    if (a[1])
        func_80092674((int *)q, a[1]);
}

/* Emits a 7-word primitive for each visible face of a list of 5-word
   records (three vertex indices, then four words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 4, linked into the ordering table.
   Returns the end of the list. */
int func_800923E0(u32 *p, int count)
{
    int i;
    u32 *pR;
    u32 *pG;
    u32 *pB;
    u32 *base;
    s16 *tbl;
    u32 color;
    int r;
    int g;
    int b;
    int ret;
    int d1;
    int d0;
    int a2;
    u32 *prim;
    int *e;
    int t;
    u32 w;

    for (i = 0; i < count; i++, p += 5) {
        pR = (u32 *)0x1F8003B8;
        pG = (u32 *)0x1F8003BC;
        base = (u32 *)0x1F800000;
        color = *p;
        r = color & 0xFF;
        g = (color >> 8) & 0xFF;
        b = (color >> 16) & 0xFF;

        *pR = r;
        *pG = g;
        *(u32 *)0x1F8003C0 = b;
        tbl = (s16 *)0x1F80027C;
        pB = (u32 *)0x1F8003C0;

        ret = NormalClip(base[r], base[g], base[b]);
        if (ret < 0)
            continue;

        d0 = tbl[*pR];
        d1 = tbl[*pG];
        if (d1 < d0)
            *(u32 *)0x1F8003E0 = d0;
        else
            *(u32 *)0x1F8003E0 = d1;

        e = (int *)0x1F8003E0;
        ret = tbl[*pB];
        if (*e < ret)
            *e = ret;

        a2 = *e >> 2;
        *e = a2;
        if ((u32)(a2 - 1) >= 0x87F)
            continue;

        prim = (u32 *)(*(u32 *)0x1F8003DC + D_800B85A8);
        t = D_800B85A8;
        *(u32 *)((char *)prim + 0) = 0x07000000;
        w = p[1];
        D_800B85A8 = t + 0x20;
        *(u32 *)((char *)prim + 4) = w;
        *(u32 *)((char *)prim + 12) = p[2];
        *(u32 *)((char *)prim + 20) = p[3];
        *(u32 *)((char *)prim + 28) = p[4];
        *(u32 *)((char *)prim + 8) = base[*(u32 *)0x1F8003B8];
        *(u32 *)((char *)prim + 16) = base[*(u32 *)0x1F8003BC];
        *(u32 *)((char *)prim + 24) = base[*pB];

        addPrim(*(u32 **)0x1F8003D8 + a2, prim);
    }
    return (int)p;
}

/* Emits n textured quads from 6-word records (four vertex indices, then the
 * colour/code and uv words): back-face test on the projected vertices in the
 * scratchpad, depth from the largest of the four table entries, and a 10-word
 * primitive linked into the ordering table. Returns the list's end. */
int *func_80092674(int *p, int n)
{
    int i;
    unsigned v;
    int *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p += 6) {
        v = *p;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        SCR(0x3C4) = v >> 24;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (TBL[SCR(0x3B8)] > TBL[SCR(0x3BC)])
            SCR(0x3E0) = TBL[SCR(0x3B8)];
        else
            SCR(0x3E0) = TBL[SCR(0x3BC)];
        if (TBL[SCR(0x3C0)] > SCR(0x3E0))
            SCR(0x3E0) = TBL[SCR(0x3C0)];
        if (SCR(0x3E0) < TBL[SCR(0x3C4)])
            SCR(0x3E0) = TBL[SCR(0x3C4)];
        SCR(0x3E0) = SCR(0x3E0) >> 2;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (int *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)((char *)prim + 0) = 0x09000000;
            w = p[1];
            D_800B85A8 = t + 0x28;
            *(int *)((char *)prim + 4) = w;
            *(int *)((char *)prim + 12) = p[2];
            *(int *)((char *)prim + 20) = p[3];
            *(int *)((char *)prim + 28) = p[4];
            *(int *)((char *)prim + 36) = p[5];
            *(int *)((char *)prim + 8) = BASE[SCR(0x3B8)];
            *(int *)((char *)prim + 16) = BASE[SCR(0x3BC)];
            *(int *)((char *)prim + 24) = BASE[SCR(0x3C0)];
            *(int *)((char *)prim + 32) = BASE[SCR(0x3C4)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return p;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depth halves) and then runs its two optional follow-up routines. */
void func_80092970(unsigned char *a)
{
    unsigned char *p;
    int i;
    unsigned char *t, *q;

    p = a;
    q = p + 8;
    for (i = 0; i < p[4]; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)0x1F800000 + i);
        gte_stsz3c((int *)0x1F8003B8);
        *((short *)0x1F80027C + i) = *(int *)0x1F8003B8 >> 2;
        *((short *)0x1F80027E + i) = *(int *)0x1F8003BC >> 2;
        *((short *)0x1F800280 + i) = *(int *)0x1F8003C0 >> 2;
    }
    t = a + *(unsigned short *)(p + 6);
    if (p[0] != 0)
        t = func_80092AA0((int *)t, p[0]);
    if (p[1] != 0)
        func_80092CFC((int *)t, p[1]);
}

/* Emits a 5-word primitive for each visible face of a list of 2-word
   records (three vertex indices, then one word copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   mean of the three table entries / 4 (or 0x7FE when D_800B81DC is set),
   linked into the ordering table. Returns the end of the list. The dead
   load of the depth slot keeps its address in a register for that store. */
unsigned char *func_80092AA0(int *p, int n)
{
    int i;
    unsigned v;
    int *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p += 2) {
        v = *p;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (D_800B81DC == 0) {
            d = SCR(0x3E0); /* FAKE(dead): read before its store; keeps that address in a register */
            SCR(0x3E0) = (TBL[SCR(0x3B8)] + TBL[SCR(0x3BC)] + TBL[SCR(0x3C0)]) / 3 >> 2;
        } else
            SCR(0x3E0) = 0x7FE;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (int *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)((char *)prim + 0) = 0x04000000;
            w = p[1];
            D_800B85A8 = t + 0x14;
            *(int *)((char *)prim + 4) = w;
            *(int *)((char *)prim + 8) = BASE[SCR(0x3B8)];
            *(int *)((char *)prim + 12) = BASE[SCR(0x3BC)];
            *(int *)((char *)prim + 16) = BASE[SCR(0x3C0)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Emits n flat quads from a list of (four vertex indices, colour/code word)
 * pairs: back-face test on the projected vertices in the scratchpad, depth
 * from the average of the four table entries (or fixed 0x7FE), and a 6-word
 * primitive linked into the ordering table. Returns the list's end.
 * The read of SCR(0x3E0) before its store is dead; it is what keeps that
 * address in a register of its own. */
int *func_80092CFC(int *p, int n)
{
    int i;
    unsigned v;
    int *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p += 2) {
        v = *p;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        SCR(0x3C4) = v >> 24;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (D_800B81DC == 0) {
            d = SCR(0x3E0); /* FAKE(dead): read before its store; keeps that address in a register */
            SCR(0x3E0) = (TBL[SCR(0x3B8)] + TBL[SCR(0x3BC)] + TBL[SCR(0x3C0)] + TBL[SCR(0x3C4)]) >> 4;
        } else
            SCR(0x3E0) = 0x7FE;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (int *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)((char *)prim + 0) = 0x05000000;
            w = p[1];
            D_800B85A8 = t + 0x18;
            *(int *)((char *)prim + 4) = w;
            *(int *)((char *)prim + 8) = BASE[SCR(0x3B8)];
            *(int *)((char *)prim + 12) = BASE[SCR(0x3BC)];
            *(int *)((char *)prim + 16) = BASE[SCR(0x3C0)];
            *(int *)((char *)prim + 20) = BASE[SCR(0x3C4)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return p;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad,
   then runs its two optional follow-up routines with flags selecting 0xC or
   0xD. */
void func_80092F8C(unsigned char *a, int flags, int arg)
{
    unsigned char *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *q;

    p = a;
    q = p + 8;
    n = p[4];
    m = n;
    for (i = 0; i < m; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)0x1F800000 + i);
        gte_stsz3c((int *)0x1F8003EC);
        *((short *)0x1F80027C + i) = *(int *)0x1F8003EC;
        *((short *)0x1F80027E + i) = *(int *)0x1F8003F0;
        *((short *)0x1F800280 + i) = *(int *)0x1F8003F4;
    }
    if (flags & 1)
        flags = 0xD;
    else
        flags = 0xC;
    t = a + *(unsigned short *)(p + 6);
    if (p[0] != 0)
        t = func_800930E0((u32 *)t, p[0], flags, arg);
    if (p[1] != 0)
        func_80093348((u32 *)t, p[1], flags, arg);
}

/* Emits a 0x20-byte primitive for each visible face of a list of 7-word
   records (three vertex indices, then three words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 16, tpage id in the packet, linked
   into the ordering table. Returns the end of the list. */
unsigned char *func_800930E0(u32 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec += 7) {
        u32 v = rec[0];
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *prim;
        int t;

        if (NormalClip(((u32 *)0x1F800000)[b0], ((u32 *)0x1F800000)[b1], ((u32 *)0x1F800000)[b2]) < 0)
            continue;

        if (((s16 *)0x1F80027C)[b0] > ((s16 *)0x1F80027C)[b1])
            v = ((s16 *)0x1F80027C)[b0];
        else
            v = ((s16 *)0x1F80027C)[b1];
        if (v < ((s16 *)0x1F80027C)[b2])
            v = ((s16 *)0x1F80027C)[b2];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = D_800B85A8;
        prim = (u32 *)(*(int *)0x1F8003DC + t);
        D_800B85A8 = t + 0x20;
        *(u32 *)((u8 *)prim + 0) = 0x07000000;
        *(u32 *)((u8 *)prim + 4) = 0x24101010;
        *(u32 *)((u8 *)prim + 12) = rec[4];
        *(u32 *)((u8 *)prim + 20) = rec[5];
        *(u32 *)((u8 *)prim + 28) = rec[6];
        *(u32 *)((u8 *)prim + 8) = ((u32 *)0x1F800000)[b0];
        *(u32 *)((u8 *)prim + 16) = ((u32 *)0x1F800000)[b1];
        *(u32 *)((u8 *)prim + 24) = ((u32 *)0x1F800000)[b2];
        *(u16 *)((u8 *)prim + 0x16) = id;
        if (id == 0xD)
            *(u16 *)((u8 *)prim + 0xE) += 8;
        if (flag == 1)
            *(u16 *)((u8 *)prim + 0xE) += 4;
        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x28-byte textured quads at the largest of the four depths, setting the
   tpage and blend bits from id/flag; returns the end of the records. */
unsigned char *func_80093348(u32 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec += 9) {
        u32 v = rec[0];
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 b3 = v >> 24;
        u32 *prim;
        int t;

        if (NormalClip(((u32 *)0x1F800000)[b0], ((u32 *)0x1F800000)[b1], ((u32 *)0x1F800000)[b2]) < 0)
            continue;

        if (((s16 *)0x1F80027C)[b0] > ((s16 *)0x1F80027C)[b1])
            v = ((s16 *)0x1F80027C)[b0];
        else
            v = ((s16 *)0x1F80027C)[b1];
        if (v < ((s16 *)0x1F80027C)[b2])
            v = ((s16 *)0x1F80027C)[b2];
        if (v < ((s16 *)0x1F80027C)[b3])
            v = ((s16 *)0x1F80027C)[b3];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = D_800B85A8;
        prim = (u32 *)(*(int *)0x1F8003DC + t);
        D_800B85A8 = t + 0x28;
        *(u32 *)((u8 *)prim + 0) = 0x09000000;
        *(u32 *)((u8 *)prim + 4) = 0x2C101010;
        *(u32 *)((u8 *)prim + 12) = rec[5];
        *(u32 *)((u8 *)prim + 20) = rec[6];
        *(u32 *)((u8 *)prim + 28) = rec[7];
        *(u32 *)((u8 *)prim + 36) = rec[8];
        *(u32 *)((u8 *)prim + 8) = ((u32 *)0x1F800000)[b0];
        *(u32 *)((u8 *)prim + 16) = ((u32 *)0x1F800000)[b1];
        *(u32 *)((u8 *)prim + 24) = ((u32 *)0x1F800000)[b2];
        *(u32 *)((u8 *)prim + 32) = ((u32 *)0x1F800000)[b3];
        *(u16 *)((u8 *)prim + 0x16) = id;
        if (id == 0xD)
            *(u16 *)((u8 *)prim + 0xE) += 8;
        if (flag == 1)
            *(u16 *)((u8 *)prim + 0xE) += 4;
        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depths), then runs its two optional follow-up routines with a
   mode of 0xC or 0xD from the low bit of a1 (when a1 >= 0). The unsigned
   entry test keeps a reference to i that the plain n != 0 drops. */
void func_800935F0(int a0, int a1, int a2)
{
    u8 *p;
    int n;
    u8 *src;
    int base;
    int i;

    i = 0;
    p = (u8 *)a0;
    n = p[4];
    src = p + 8;

    if ((unsigned)i < n) { /* FAKE(expr): the unsigned entry test keeps a reference to i that a plain n != 0 drops */
        do {
            gte_ldv3c(src + i * 8);
            gte_rtpt();
            gte_stsxy3c((u32 *)0x1F800000 + i);
            gte_stsz3c((u32 *)0x1F8003EC);
            ((u16 *)0x1F80027C)[i] = *(u32 *)0x1F8003EC;
            ((u16 *)0x1F80027E)[i] = *(u32 *)0x1F8003F0;
            ((u16 *)0x1F800280)[i] = *(u32 *)0x1F8003F4;
            i += 3;
        } while (i < n);
    }

    if (a1 >= 0) {
        if (a1 & 1)
            a1 = 0xD;
        else
            a1 = 0xC;
    }

    base = a0 + *(u16 *)((u8 *)p + 6);

    if (p[0] != 0)
        base = (int)func_8009374C((u32 *)base, p[0], a1, a2);

    if (p[1] != 0)
        func_800939BC((u32 *)base, p[1], a1, a2);
}

/* Takes n bytes from the primitive buffer at D_800B86AC. */
static inline char *GetPrim(int n)
{
    char *p = D_800B86AC;
    D_800B86AC = p + n;
    return p;
}

/* Draws the 0x1C-byte triangle records whose three scratchpad vertices face
   the camera as 0x28-byte primitives at the average depth, setting the tpage
   and blend bits from arg2/arg3; returns the end of the records. */
unsigned char *func_8009374C(u32 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec += 7) {
        u32 v = rec[0];
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = (u32 *)0x1F800000 + b0;
        u32 *p1 = (u32 *)0x1F800000 + b1;
        u32 *p2 = (u32 *)0x1F800000 + b2;
        Prim374C *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = ((((s16 *)0x1F80027C)[b0] + ((s16 *)0x1F80027C)[b1] + ((s16 *)0x1F80027C)[b2]) / 3);
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (Prim374C *)GetPrim(0x28);

        prim->f4 = rec[1]; do {} while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
        prim->f10 = rec[2];
        prim->f1C = rec[3];
        prim->fC = rec[4];
        prim->f18 = rec[5];
        prim->f24 = rec[6];
        prim->f8 = *p0;
        prim->f14 = *p1;
        prim->f20 = *p2;

        if (arg2 >= 0) {
            *(unsigned short *)((unsigned char *)prim + 0x1A) = arg2;
            if (arg2 == 0xD)
                *(unsigned short *)((unsigned char *)prim + 0xE) += 8;
            if (arg3 == 1)
                *(unsigned short *)((unsigned char *)prim + 0xE) += 4;
        }

        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Takes 0x34 bytes from the primitive buffer at D_800B86B8. */
static inline char *GetPrim34(void)
{
    char *p = D_800B86B8;
    D_800B86B8 = p + 0x34;
    return p;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x34-byte primitives at the average depth of the four vertices, setting
   the tpage and blend bits from arg2/arg3; returns the end of the records. */
unsigned char *func_800939BC(u32 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec += 9) {
        u32 v = rec[0];
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = (u32 *)0x1F800000 + b0;
        u32 *p1 = (u32 *)0x1F800000 + b1;
        u32 *p2 = (u32 *)0x1F800000 + b2;
        u32 b3 = v >> 24;
        Prim39BC *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = (((s16 *)0x1F80027C)[b0] + ((s16 *)0x1F80027C)[b1] + ((s16 *)0x1F80027C)[b2] + ((s16 *)0x1F80027C)[b3]) >> 2;
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (Prim39BC *)GetPrim34();

        prim->f4 = rec[1]; do {} while (0); /* FAKE(block): keeps the buffer-pointer store ahead of the copies, as in func_8009374C */
        prim->f10 = rec[2];
        prim->f1C = rec[3];
        prim->f28 = rec[4];
        prim->fC = rec[5];
        prim->f18 = rec[6];
        prim->f24 = rec[7];
        prim->f30 = rec[8];
        prim->f8 = *p0;
        prim->f14 = *p1;
        prim->f20 = *p2;
        prim->f2C = ((u32 *)0x1F800000)[b3];

        if (arg2 >= 0) {
            *(unsigned short *)((unsigned char *)prim + 0x1A) = arg2;
            if (arg2 == 0xD)
                *(unsigned short *)((unsigned char *)prim + 0xE) += 8;
            if (arg3 == 1)
                *(unsigned short *)((unsigned char *)prim + 0xE) += 4;
        }

        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

void func_80093C60(S32 *arg0, int arg1)
{
    Locals L;
    int t, d, s0v, s3v, c, a, b;

    t = ((Unit70DCC *)arg0)->c40;

    ((Unit70DCC *)arg0)->m[0] = 0x1000;
    ((Unit70DCC *)arg0)->m[1] = 0;
    ((Unit70DCC *)arg0)->m[2] = 0;
    ((Unit70DCC *)arg0)->m[3] = 0;
    ((Unit70DCC *)arg0)->m[4] = 0x1000;
    ((Unit70DCC *)arg0)->m[5] = 0;
    ((Unit70DCC *)arg0)->m[6] = 0;
    ((Unit70DCC *)arg0)->m[7] = 0;
    ((Unit70DCC *)arg0)->m[8] = 0x1000;

    RotMatrixZ(-t, (Blk32 *)arg0);

    L.dx = ((Unit70DCC *)arg0)->b30 - ((Unit70DCC *)arg0)->a20;
    L.dy = ((Unit70DCC *)arg0)->b34 - ((Unit70DCC *)arg0)->a24;
    L.dz = ((Unit70DCC *)arg0)->b38 - ((Unit70DCC *)arg0)->a28;

    d = SquareRoot0(L.dx * L.dx + L.dy * L.dy + L.dz * L.dz);
    if (d == 0)
        return;

    s0v = (L.dy << 12) / d;
    s3v = SquareRoot0(L.dx * L.dx + L.dz * L.dz);
    c = (s3v << 12) / d;

    L.m[0] = 0x1000;
    L.m[1] = 0;
    L.m[2] = 0;
    L.m[3] = 0;
    L.m[4] = c;
    L.m[5] = -s0v;
    L.m[6] = 0;
    L.m[7] = s0v;
    L.m[8] = c;
    MulMatrix((S32 *)arg0, (Blk32 *)L.m);

    if (s3v != 0) {
        a = (L.dz << 12) / s3v;
        b = (L.dx << 12) / s3v;
        L.m[0] = a;
        L.m[1] = 0;
        L.m[2] = -b;
        L.m[3] = 0;
        L.m[4] = 0x1000;
        L.m[5] = 0;
        L.m[6] = b;
        L.m[7] = 0;
        L.m[8] = a;
        MulMatrix((S32 *)arg0, (Blk32 *)L.m);
    }

    ((Unit70DCC *)arg0)->m[0] = (short)((Unit70DCC *)arg0)->m[0] >> 1;
    ((Unit70DCC *)arg0)->m[1] = (short)((Unit70DCC *)arg0)->m[1] >> 1;
    ((Unit70DCC *)arg0)->m[2] = (short)((Unit70DCC *)arg0)->m[2] >> 1;
    ((Unit70DCC *)arg0)->m[6] = (short)((Unit70DCC *)arg0)->m[6] >> 1;
    ((Unit70DCC *)arg0)->m[7] = (short)((Unit70DCC *)arg0)->m[7] >> 1;
    ((Unit70DCC *)arg0)->m[8] = (short)((Unit70DCC *)arg0)->m[8] >> 1;
}

void func_80093E8C(int *a, int *b) {
    int out[3];
    int neg[3];
    neg[0] = -b[0];
    neg[1] = -b[1];
    neg[2] = -b[2];
    ApplyMatrixLV(a, neg, out);
    a[5] = out[0];
    a[6] = out[1];
    a[7] = out[2];
}

void func_80093F08(S32 *p, int n) {
    S32 t;
    func_80093C60(p, n);
    func_80093E8C((int *)p, (int *)n);
    t = *p;
    SetTransMatrix(p);
    SetRotMatrix(&t);
}

void func_80093F98(int *a0, int *a1, void *a2)
{
    T20 r;
    T20 m;
    T44 s;

    r = *(T20 *)a0;
    s = *(T44 *)a0;

    a1[0] = a0[8] + a1[0];
    a1[1] = a0[9] + a1[1];
    a1[2] = a0[10] + a1[2];

    func_80093E8C((int *)&s, a1);
    SetTransMatrix(&s);
    RotMatrix(a2, &m);
    SetRotMatrix(&r);
    SetMulRotMatrix(&m);
}

/* Builds a rotation matrix from rot, transforms dst by it and adds the
   translation of the matrix at src, then loads the GTE from copies of the
   matrix at src and the new rotation. */
void func_800940B8(int *src, int *dst, void *rot)
{
    struct {
        Blk32 m0;
        Blk32 m1;
        T44 m2;
        int pad;
        V16 v;
    } s;

    s.m0 = *(Blk32 *)src;
    s.m2 = *(T44 *)src;

    RotMatrix(rot, &s.m1);
    ApplyMatrixLV((int *)&s.m1, dst, (int *)&s.v);

    dst[0] = src[8] + s.v.w[0];
    dst[1] = src[9] + s.v.w[1];
    dst[2] = src[10] + s.v.w[2];

    func_80093E8C((int *)&s.m2, dst);
    SetTransMatrix(&s.m2);
    SetRotMatrix(&s.m0);
    SetMulRotMatrix(&s.m1);
}

void func_800941F4(void *sp, int a1, int a2)
{
    int ret, s1, arg, prod, res, prod2;

    ret = ratan2(((int *)sp)[10] - ((int *)sp)[14],
                        ((int *)sp)[8] - ((int *)sp)[12]);
    s1 = ret + a1;

    prod = a2 * func_80060B38(s1);
    arg = 0x400 - s1;
    res = ((int *)sp)[14];
    ((int *)sp)[10] = res + (prod >> 14);

    prod2 = a2 * func_80060B38(arg);
    ((int *)sp)[8] = ((int *)sp)[12] + (prod2 >> 14);
}

int func_80094294(int *a) { int dx = a[8] - a[12]; int dz = a[10] - a[14]; return SquareRoot0(dx * dx + dz * dz); }

/* Moves the point at p+0x20 towards the point at p+0x30 by the fraction k/4096 of the offset. */
void func_800942E4(int *p, int k) {
    VecI d, r;
    d.vx = p[0x30 / 4] - p[0x20 / 4];
    d.vy = p[0x34 / 4] - p[0x24 / 4];
    d.vz = p[0x38 / 4] - p[0x28 / 4];
    VectorNormal(&d, &r);
    r.vx = r.vx * k >> 12;
    r.vy = r.vy * k >> 12;
    r.vz = r.vz * k >> 12;
    p[0x20 / 4] += r.vx;
    p[0x24 / 4] += r.vy;
    p[0x28 / 4] += r.vz;
}

/* Interpolates between two integer vectors: a + (b - a) * t / d. */
VecI func_800943D0(VecI *a, VecI *b, int t, int d) {
    VecI r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

/* Interpolates between two short vectors: a + (b - a) * t / d. */
VecS func_800944A0(VecS *a, VecS *b, int t, int d) {
    VecS r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

void func_80094570(void)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        D_800B7DD8[i] = func_8006452C(0x2800);

        for (j = 0; j < 0x200; j++) {
            char *p;

            p = D_800B7DD8[i] + j * 0x14;
            *(u32 *)p = 0x04000000;
            *(u32 *)(p + 4) = 0x20000000;
        }
    }

    for (i = 0; i < 2; i++) {
        D_800B7F80[i] = func_8006452C(0x1C00);

        for (j = 0; j < 0x100; j++) {
            char *p;

            p = D_800B7F80[i] + j * 0x1C;
            SetLineF4((LINE_F4 *)p);
            p[5] = 0x80;
            p[4] = 0;
            p[6] = 0;

            if (j < 0xFF) {
                CatPrim((int *)p,
                              (int)(D_800B7F80[i] + (j + 1) * 0x1C));
            }
        }
    }

    D_800B81A8 = func_8006452C(0x50);

    for (i = 0; i < 2; i++) {
        char *p;

        p = D_800B81A8 + i * 0x28;

        *(u32 *)(p + 0x00) = 0x09000000;
        *(u32 *)(p + 0x04) = 0x2C808080;
        *(short *)(p + 0x0E) = 0x7B50;
        *(short *)(p + 0x16) = 0x000E;
        *(short *)(p + 0x08) = 0x0030;
        *(short *)(p + 0x0A) = 0x0000;
        *(short *)(p + 0x10) = 0x00F0;
        *(short *)(p + 0x12) = 0x0000;
        *(short *)(p + 0x18) = 0x0030;
        *(short *)(p + 0x1A) = 0x0180;
        *(short *)(p + 0x20) = 0x00F0;
        *(short *)(p + 0x22) = 0x0180;
        p[0x0C] = 0x00;
        p[0x0D] = 0x00;
        p[0x14] = 0xBF;
        p[0x15] = 0x00;
        p[0x1C] = 0x00;
        p[0x1D] = 0xBF;
        p[0x24] = 0xBF;
        p[0x25] = 0xBF;
    }

    D_800B81F4 = func_8006452C(0x50);

    for (i = 0; i < 2; i++) {
        char *p;

        p = D_800B81F4 + i * 0x28;

        *(u32 *)(p + 0x00) = 0x09000000;
        *(u32 *)(p + 0x04) = 0x2C808080;
        *(short *)(p + 0x0E) = 0x7B50;
        *(short *)(p + 0x16) = 0x000E;
        *(short *)(p + 0x08) = 0x0008;
        *(short *)(p + 0x0A) = 0x00BF;
        *(short *)(p + 0x10) = 0x0069;
        *(short *)(p + 0x12) = 0x00BF;
        *(short *)(p + 0x18) = 0x0008;
        *(short *)(p + 0x1A) = 0x0181;
        *(short *)(p + 0x20) = 0x0069;
        *(short *)(p + 0x22) = 0x0181;
        p[0x0C] = 0x30;
        p[0x0D] = 0x2F;
        p[0x14] = 0x91;
        p[0x15] = 0x2F;
        p[0x1C] = 0x30;
        p[0x1D] = 0x90;
        p[0x24] = 0x91;
        p[0x25] = 0x90;
    }

    func_80095160();
    func_80096210();
    func_80097CFC();
}

/* Resets the D_800B7FDC..D_800B7FF4 state and the D_800BD1F8 block, and
   expands the sixteen 15-bit colours at D_800B7EFC + 0x3D00 into 8-bit
   R, G, B entries at D_800BCD90. */
void func_8009480C(void)
{
    int i;
    unsigned short c;

    D_800B7FDC = 0;
    D_800B7E38 = 0;
    D_800B7E28 = 0;
    D_800B7FE4 = 0;
    D_800B7FF0 = 0;
    D_800B7FEC = 0x400;
    D_800B7FF4 = 0x400;
    D_800B8030 = D_800B7EFC + 0x3D20;
    for (i = 0; i < 16; i++) {
        c = *(unsigned short *)(D_800B7EFC + i * 2 + 0x3D00);
        D_800BCD90[i].r = (c & 0x1F) << 3;
        D_800BCD90[i].g = (c & 0x3E0) >> 2;
        D_800BCD90[i].b = (c & 0x7C00) >> 7;
    }
    D_800BD1FC[0] = -0x4B0;
    D_800BD200[0] = -0x640;
    D_800BD1F8[0] = 0;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;
    D_800BD218[0] = 0;
    D_800B82FC = 1;
}

/* Resets two counters and sets the CLUT and texture page of the two pairs
   of textured quads according to D_800B8710. */
void func_800948EC(void) {
    int i;
    char *bp;
    char *bq;
    u8 flag;

    D_800B7FDC = 0;
    D_800B7D64 = 0;
    func_80094DBC();
    flag = D_800B8710;
    bp = D_800B81A8;
    bq = D_800B81F4;
    for (i = 0; i < 2; i++) {
        char *q = bq + i * 0x28;
        char *p = bp + i * 0x28;

        if (flag == 0) {
            *(u16 *)(p + 0x0E) = 0x7B50;
            *(u16 *)(q + 0x0E) = 0x7B50;
            *(u16 *)(p + 0x16) = 0x000E;
            *(u16 *)(q + 0x16) = 0x000E;
        } else {
            *(u16 *)(p + 0x0E) = 0x7B51;
            *(u16 *)(q + 0x0E) = 0x7B51;
            *(u16 *)(p + 0x16) = 0x000F;
            *(u16 *)(q + 0x16) = 0x000F;
        }
    }
}

int func_80094974(void)
{
    if (D_800B7FDC == 1) {
        func_800948EC();
    }

    if (D_800B7D64 >= 0x20) {
        if (D_800B7D64 == 0x20) {
            *(short *)((char *)D_800B81CC + 0x4D8) = 1;
        }
        if (D_800B7D64 == 0x22) {
            D_800B7D68 |= 0x400;
        }
        if (D_800B7D64 == 0x24) {
            *(short *)((char *)D_800B81CC + 0x4FC) = 1;
        }
        if (D_800B7D64 == 0x26) {
            D_800B7D68 |= 0x400;
        }
        if (D_800B7D64 == 0x30) {
            *(short *)((char *)D_800B81CC + 0x520) = 1;
        }
        if (D_800B7D64 == 0x32) {
            D_800B7D68 |= 0x400;
        }
        if (D_800B7D64 == 0x34) {
            *(short *)((char *)D_800B81CC + 0x544) = 1;
        }
        if (D_800B7D64 == 0x36) {
            D_800B7D68 |= 0x400;
        }
        func_80094F0C();
    }

    func_80094AE4();

    if (D_800B806C == 0) {
        D_800B7D64 = D_800B7D64 + 1;
    }

    if (D_800B7D64 == 0x50) {
        D_800B86D4 = 8;
        D_800B7FDC = 1;
        return 1;
    }
    return 0;
}

/* Draws a textured quad centred on x = 160 whose height follows
   func_80060B38 of the D_800B7D64 counter (clamped to 0x20), framed by four
   lines two pixels outside it; sets 0x800 in D_800B7D68 when the counter is
   exactly 0x20. */
void func_80094AE4(void) {
    int a;
    u32 *ot;
    POLY_FT4 *p;
    LINE_F2 *lp;
    int cy, w, h, res, d;
    int x0, x1, y0, y1;
    int l, r, t, b;

    a = D_800B7D64;
    ot = ((Disp8008 *)D_800B8008)->ot[D_800B7E14];
    if (a == 0x20) {
        D_800B7D68 |= 0x800;
    }
    if (a > 0x20) {
        a = 0x20;
    }
    p = (POLY_FT4 *)D_800B81A8 + D_800B7E14;
    cy = (-(a * 80) >> 5) + 320;
    w = a * 3;
    h = (w << 6) >> 5;
    res = func_80060B38(0x400 - ((a + 0x20) << 6));
    x0 = 160 - w;
    x1 = 160 + w;
    p->x0 = x0;
    p->x2 = x0;
    p->x1 = x1;
    p->x3 = x1;
    d = (h * res) >> 14;
    y0 = cy - d;
    y1 = cy + d;
    p->y0 = y0;
    p->y1 = y0;
    p->y2 = y1;
    p->y3 = y1;
    addPrim(ot + 2, p);
    l = x0 - 2;
    r = x1 + 2;
    t = y0 - 2;
    b = y1 + 2;

    lp = D_800B8370[D_800B7E14] + D_800B81FC;
    lp->x0 = l;
    lp->y0 = t;
    lp->x1 = r;
    lp->y1 = t;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    D_800B81FC++;
    lp++;
    lp->x0 = r;
    lp->y0 = b;
    lp->x1 = r;
    lp->y1 = t;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    D_800B81FC++;
    lp++;
    lp->x0 = r;
    lp->y0 = b;
    lp->x1 = l;
    lp->y1 = b;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    D_800B81FC++;
    lp++;
    lp->x0 = l;
    lp->y0 = t;
    lp->x1 = l;
    lp->y1 = b;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    D_800B81FC++;
}

void func_80094DBC(void)
{
    int i;
    int one;
    int fifteen;
    int height;
    int v;
    int off;
    int one2;
    int fifteen2;
    int height2;
    int v2;
    int off2;
    unsigned short h;

    i = 0;
    one = 1;
    fifteen = 0xF;
    height = 0x140;
    v = 0x8E;
    off = 0x4C8;
    for (; i < 2; i++) {
        *(unsigned char *)(off + D_800B81CC + 4) = one;
        *(unsigned char *)(off + D_800B81CC + 5) = 0;
        h = v;
        *(unsigned char *)(off + D_800B81CC + 6) = fifteen;
        v = v + 0xC1;
        *(unsigned char *)(off + D_800B81CC + 7) = 0;
        *(unsigned short *)(off + D_800B81CC + 8) = 0;
        *(unsigned short *)(off + D_800B81CC + 0x1C) = 0;
        *(unsigned short *)(off + D_800B81CC + 0xC) = 0;
        *(unsigned short *)(off + D_800B81CC + 0x20) = 0;
        *(unsigned short *)(off + D_800B81CC + 0x16) = h;
        *(unsigned short *)(off + D_800B81CC + 0xA) = h;
        *(unsigned short *)(off + D_800B81CC + 0x1E) = h;
        *(unsigned short *)(off + D_800B81CC + 0x1A) = h;
        *(unsigned short *)(off + D_800B81CC + 0xE) = h;
        *(unsigned short *)(off + D_800B81CC + 0x22) = h;
        *(unsigned short *)(off + D_800B81CC + 0x14) = 0;
        *(unsigned short *)(off + D_800B81CC + 0x18) = height;
        *(unsigned short *)(off + D_800B81CC + 0x10) = 0;
        off += 0x24;
    }

    i = 0;
    one2 = 1;
    fifteen2 = 0xF;
    height2 = 0x1E0;
    v2 = 0x70;
    off2 = 0x510;
    for (; i < 2; i++) {
        *(unsigned char *)(off2 + D_800B81CC + 4) = one2;
        *(unsigned char *)(off2 + D_800B81CC + 5) = 0;
        h = v2;
        *(unsigned char *)(off2 + D_800B81CC + 6) = fifteen2;
        v2 = v2 + 0x60;
        *(unsigned char *)(off2 + D_800B81CC + 7) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0x14) = h;
        *(unsigned short *)(off2 + D_800B81CC + 8) = h;
        *(unsigned short *)(off2 + D_800B81CC + 0x1C) = h;
        *(unsigned short *)(off2 + D_800B81CC + 0x18) = h;
        *(unsigned short *)(off2 + D_800B81CC + 0xC) = h;
        *(unsigned short *)(off2 + D_800B81CC + 0x20) = h;
        *(unsigned short *)(off2 + D_800B81CC + 0xA) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0x1E) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0xE) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0x22) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0x16) = 0;
        *(unsigned short *)(off2 + D_800B81CC + 0x1A) = height2;
        *(unsigned short *)(off2 + D_800B81CC + 0x10) = 0;
        off2 += 0x24;
    }
}

void func_80094F0C(void) { int i; for (i = 0x22; i < 0x26; i++) func_80082564(D_800B81CC + i * 0x24); }

void func_80094F58(void) {
    int i = 0;
    unsigned short *src = (unsigned short *)D_800B7EB8;
    short *dst = D_800BC280;
    for (; i < 16; i++) {
        *dst++ = src[i & 7];
    }
    D_800BC280[2] = -10000;
    D_800BC280[6] = 2;
    D_800BC280[14] = 0x20;
}

int func_80094FB8(void)
{
    S1 *p;
    int flag;

    if (D_800B7FDC == 1) {
        func_8009480C();
    }
    func_800962B4();
    if (D_800B806C == 0) {
        D_800B7E38++;
    }
    if (D_800B7DE0 < 2) {
        if (D_800B7E38 < 0x40) {
            goto end; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
        if (D_800B7E38 < 0x60) {
            D_800B86D4 = 0;
            if (D_800B7E38 == 0x40) {
                func_80094F58();
                func_80095C00();
            }
            func_80095F6C(D_800BC280);
        } else {
            D_800B86D4 = 0;
            if (D_800B7E38 == 0x60) {
                func_80095C00();
            }
            if (D_800B7DE0 != 4) {
                func_80095F6C((void *)D_800B7EB8);
            }
        }
    } else {
        D_800B86D4 = 0;
    }

    p = &D_800BD1D8;
    ((void (*)(void *))func_80093C60)(p);
    func_80093E8C((int *)p, (int *)((char *)p + 0x20));
    SetTransMatrix(p);
    SetRotMatrix(p);
    SetGeomOffset(0xB4, 0x104);
    func_80096BD8();
    flag = 1;
    if (D_800B81D4 == flag) {
        func_800953D4();
    }
    func_80097428();
    if (D_800B7E1C == flag) {
        func_80097650();
    }
    func_80097E38();
    SetGeomOffset(D_800B80D4 / 2, D_800B8058 / 2);

end:
    ;
}

void func_80095160(void)
{
    int i;
    int j;
    u8 *p;

    for (i = 0; i < 2; i++) {
        D_800B7CA8[i] = (u8 *)func_8006452C(0x200);
        D_800B7F98[i] = (u8 *)func_8006452C(0x600);

        for (j = 0; j < 0x40; j++) {
            p = D_800B7F98[i] + j * 0x18;
            *(u32 *)p = 0x05000000;
            *(u32 *)(p + 4) = 0x28808080;
            p[4] = 0xFF;
            p[5] = 0xFF;
            p[6] = 0;
        }
    }

    for (i = 0; i < 2; i++) {
        D_800B7F90[i] = (u8 *)func_8006452C(0x28);

        for (j = 0; j < 2; j++) {
            p = D_800B7F90[i] + j * 0x14;
            *(u32 *)p = 0x04000000;
            *(u32 *)(p + 4) = 0x20808080;
            p[4] = 0xFF;
            p[5] = 0xFF;
            p[6] = 0;
        }
    }
}

/* Writes the head record of each of the two 64-entry trails in D_800B7CA8
   from D_800BD208 (x offset by D_800B7FEC, y clamped to at most 0, z taken
   from D_800B7FF4) and copies each record over the one after it. */
void func_8009529C(void)
{
    int i;
    VecS *p;

    ((VecS *)D_800B7CA8[0])->vx = D_800BD208[0] + D_800B7FEC;
    ((VecS *)D_800B7CA8[0])->vy = D_800BD208[1];
    D_800B82FC = 0;
    p = (VecS *)D_800B7CA8[0];
    if (p->vy > 0)
        p->vy = 0;
    ((VecS *)D_800B7CA8[0])->vz = D_800B7FF4 - D_800BD208[2];

    ((VecS *)D_800B7CA8[1])->vx = D_800BD208[0] + D_800B7FEC;
    ((VecS *)D_800B7CA8[1])->vy = D_800BD208[1];
    p = (VecS *)D_800B7CA8[1];
    if (p->vy > 0)
        p->vy = 0;
    ((VecS *)D_800B7CA8[1])->vz = D_800B7FF4 - D_800BD208[2];

    for (i = 1; i < 0x40; i++) {
        ((VecS *)D_800B7CA8[0])[i] = ((VecS *)D_800B7CA8[0])[i - 1];
        ((VecS *)D_800B7CA8[1])[i] = ((VecS *)D_800B7CA8[1])[i - 1];
    }
}

/* Draws the two 64-point trails of D_800B7CA8 as a strip of 63 quads and a
   two-triangle marker at D_800BD208. Unless D_800B82FC asks for a reset, it
   first shifts the trails when the position has moved more than 0x40 and
   writes their head points either side of it along the heading D_800B8380.
   The scratchpad words 0..0x48 are saved to the D_800B8228 buffer around the
   projection (0x1C is restored but not saved). */
void func_800953D4(void)
{
    VecS v;
    VecS q[4];
    int p, f;
    int *ot;
    short sn;
    short cs;
    int h;
    int i, j;
    int dx, dz;
    Scr953D4 *sc;
    struct { int w[19]; } *sv;
    struct { int w[19]; } *rs;
    POLY_F3 *t2;
    /* ALIAS: D_800B86C0 seen sized here (reached through $gp); the header's is unsized. */
    extern short b86c0[4] __asm__("D_800B86C0");
    POLY_F4 *pr;
    POLY_F3 *tr;

    h = D_800BD208[1];
    if (h > 0) {
        h = 0;
    }
    sv = (void *)D_800B8228;
    sv->w[0] = *(int *)0x1F800000;
    sv->w[1] = *(int *)0x1F800004;
    sv->w[2] = *(int *)0x1F800008;
    sv->w[3] = *(int *)0x1F80000C;
    sv->w[4] = *(int *)0x1F800010;
    sv->w[5] = *(int *)0x1F800014;
    sv->w[6] = *(int *)0x1F800018;
    sv->w[8] = *(int *)0x1F800020;
    sv->w[9] = *(int *)0x1F800024;
    sv->w[10] = *(int *)0x1F800028;
    sv->w[11] = *(int *)0x1F80002C;
    sv->w[12] = *(int *)0x1F800030;
    sv->w[13] = *(int *)0x1F800034;
    sv->w[14] = *(int *)0x1F800038;
    sv->w[15] = *(int *)0x1F80003C;
    sv->w[16] = *(int *)0x1F800040;
    sv->w[17] = *(int *)0x1F800044;
    sv->w[18] = *(int *)0x1F800048;
    ot = *(int **)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 3;
    sc = (Scr953D4 *)0x1F800000;
    if (D_800B82FC == 1) {
        func_8009529C();
    } else {
        dx = D_800BD208[0] + D_800B7FEC - D_800BCED8[0];
        dz = D_800BCEE0[0] - D_800B7FF4 + D_800BD208[2];
        if ((u32)(dx + 0x40) >= 0x81 || (u32)(dz + 0x40) >= 0x81 || D_800B7DF0 == 1) {
            for (i = 0x3F; i > 0; i--) {
                ((VecS *)D_800B7CA8[0])[i] = ((VecS *)D_800B7CA8[0])[i - 1];
                ((VecS *)D_800B7CA8[1])[i] = ((VecS *)D_800B7CA8[1])[i - 1];
            }
            D_800BCED8[0] = D_800BD208[0] + D_800B7FEC;
            D_800BCEDC[0] = h;
            D_800BCEE0[0] = D_800B7FF4 - D_800BD208[2];
            if (D_800B86EC < *(short *)(D_800B7EB8 + 0xC)) {
                D_800B8380 = ratan2(b86c0[0], -D_800B86C4[0]);
            }
        }
        sn = func_80060B38(D_800B8380);
        cs = func_80060B38(0x400 - D_800B8380);
        ((VecS *)D_800B7CA8[0])->vx = D_800BD208[0] + D_800B7FEC - (cs >> 8);
        ((VecS *)D_800B7CA8[0])->vy = h;
        ((VecS *)D_800B7CA8[0])->vz = D_800B7FF4 - D_800BD208[2] - (sn >> 8);
        ((VecS *)D_800B7CA8[1])->vx = D_800BD208[0] + D_800B7FEC + (cs >> 8);
        ((VecS *)D_800B7CA8[1])->vy = h;
        ((VecS *)D_800B7CA8[1])->vz = D_800B7FF4 - D_800BD208[2] + (sn >> 8);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x40; j++) {
            v.vx = ((VecS *)D_800B7CA8[i])[j].vx - D_800B7FEC;
            v.vy = ((VecS *)D_800B7CA8[i])[j].vy;
            v.vz = D_800B7FF4 - ((VecS *)D_800B7CA8[i])[j].vz;
            sc->z[i][j] = RotTransPers((short *)&v, (short *)&sc->xy[i][j], &p, &f);
        }
    }
    for (i = 0; i < 0x3F; i++) {
        pr = &((POLY_F4 *)D_800B7F98[D_800B7E14])[i];
        *(int *)&pr->x0 = sc->xy[0][i];
        *(int *)&pr->x1 = sc->xy[1][i];
        *(int *)&pr->x2 = sc->xy[0][i + 1];
        *(int *)&pr->x3 = sc->xy[1][i + 1];
        addPrim(ot + ((sc->z[0][i] + sc->z[1][i + 1]) >> 1), pr);
    }
    q[0].vy = h;
    q[0].vx = D_800BD208[0] - (sn >> 12);
    q[0].vz = D_800BD208[2] - (cs >> 12);
    q[1].vx = D_800BD208[0] + (sn >> 7);
    q[1].vy = h + (D_800B86C2[0] >> 5);
    q[1].vz = D_800BD208[2] + (cs >> 7);
    q[2].vx = D_800BD208[0] - (cs >> 7) - (sn >> 7);
    q[2].vy = h - (D_800B86C2[0] >> 5);
    q[2].vz = D_800BD208[2] + (sn >> 7) - (cs >> 7);
    q[3].vx = D_800BD208[0] + (cs >> 7) - (sn >> 7);
    q[3].vy = h - (D_800B86C2[0] >> 5);
    q[3].vz = D_800BD208[2] - (sn >> 7) - (cs >> 7);
    for (i = 0; i < 4; i++) {
        sc->z[0][i] = RotTransPers((short *)&q[i], (short *)&sc->xy[0][i], &p, &f);
    }
    tr = (POLY_F3 *)D_800B7F90[D_800B7E14];
    tr->x0 = ((short *)sc)[0];
    tr->y0 = ((short *)sc)[1];
    tr->x1 = ((short *)sc)[2];
    tr->y1 = ((short *)sc)[3];
    tr->x2 = ((short *)sc)[4];
    tr->y2 = ((short *)sc)[5];
    addPrim(ot + sc->z[0][i], tr);
    t2 = (POLY_F3 *)D_800B7F90[D_800B7E14];
    t2[1].x0 = ((short *)sc)[2];
    t2[1].y0 = ((short *)sc)[3];
    t2[1].x1 = ((short *)sc)[0];
    t2[1].y1 = ((short *)sc)[1];
    t2[1].x2 = ((short *)sc)[6];
    t2[1].y2 = ((short *)sc)[7];
    tr = &t2[1];
    addPrim(ot + sc->z[0][i], tr);
    rs = (void *)D_800B8228;
    *(int *)0x1F800000 = rs->w[0];
    *(int *)0x1F800004 = rs->w[1];
    *(int *)0x1F800008 = rs->w[2];
    *(int *)0x1F80000C = rs->w[3];
    *(int *)0x1F800010 = rs->w[4];
    *(int *)0x1F800014 = rs->w[5];
    *(int *)0x1F800018 = rs->w[6];
    *(int *)0x1F80001C = rs->w[7];
    *(int *)0x1F800020 = rs->w[8];
    *(int *)0x1F800024 = rs->w[9];
    *(int *)0x1F800028 = rs->w[10];
    *(int *)0x1F80002C = rs->w[11];
    *(int *)0x1F800030 = rs->w[12];
    *(int *)0x1F800034 = rs->w[13];
    *(int *)0x1F800038 = rs->w[14];
    *(int *)0x1F80003C = rs->w[15];
    *(int *)0x1F800040 = rs->w[16];
    *(int *)0x1F800044 = rs->w[17];
    *(int *)0x1F800048 = rs->w[18];
}

void func_80095C00(void) { D_800B86EC = 1; D_800B7DF0 = 0; }

int func_80095C14(Frame80095C14 *base)
{
    VecS delta;
    VecS prev;
    VecS cur;
    Frame80095C14 *s0;
    Frame80095C14 *s1;
    int ret;
    int temp;

    ret = 0;
    if (base->duration <= D_800B86EC)
        goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    s0 = (Frame80095C14 *)((char *)base + (D_800B86EC - 1) * 16);
    prev.vx = (unsigned short)s0->dx;
    prev.vz = (unsigned short)s0->dy;
    s1 = base + D_800B86EC;
    prev.vy = (unsigned short)s0->dz;

    cur.vx = (unsigned short)s1->dx;
    cur.vz = (unsigned short)s1->dy;
    cur.vy = (unsigned short)s1->dz;

    delta.vx = cur.vx - prev.vx;
    delta.vz = cur.vz - prev.vz;
    delta.vy = cur.vy - prev.vy;

    if (delta.vx || delta.vy || delta.vz)
        VectorNormalSS((short *)&delta, D_800B86C0);

    D_800B7E1C = 1;

    if (*(short *)((char *)s1 + 12) == 0)
        s1->duration = 100;

    delta = func_800944A0(&prev, &cur, D_800B7DF0, s1->duration);

    if (cur.vx || cur.vz) {
        D_800BD208[0] = delta.vx;
        D_800BD20C[0] = delta.vy;
        D_800BD210[0] = delta.vz;
    } else {
        ret = 1;
    }

    if (D_800B86EC == 1 && D_800B7DF0 == 0) {
        unsigned short ta = s0->x;
        unsigned short tb = s0->y;
        unsigned short tc = s0->z;

        D_800B81BC = ta;
        D_800B81C4 = tb;
        D_800B81BE = tc;
    }

    prev.vx = D_800B81BC;
    prev.vz = D_800B81C4;
    prev.vy = D_800B81BE;

    cur.vx = (unsigned short)s1->x;
    cur.vz = (unsigned short)s1->y;
    cur.vy = (unsigned short)s1->z;

    if (s1->x == 0 && s1->y == 0 && s1->z == 0)
        s1->z = -1000;

    delta = func_800944A0(&prev, &cur, D_800B7DF0, s1->duration);

    if (cur.vx || cur.vz) {
        D_800BD1F8[0] = delta.vx;
        D_800BD1FC[0] = delta.vy;
        D_800BD200[0] = delta.vz;

        if (s1->unkE != 0) {
            temp = func_80094294(&D_800BD1F8[-8]);
            D_800BC5A4[0] = temp;
            func_800941F4(&D_800BD1F8[-8],
                          (s1->unkE * D_800B7DF0) / s1->duration, temp);
        }
    } else {
        ret = 1;
    }

    if (D_800B806C == 0)
        D_800B7DF0 = D_800B7DF0 + 1;

    if (D_800B7DF0 < s1->duration) {
        if (D_800B80A4 != 1)
            return ret;
    }

    D_800B7DF0 = 0;
    D_800B86EC = D_800B86EC + 1;
    D_800B81BC = D_800BD1F8[0];
    D_800B81C4 = D_800BD200[0];
    D_800B81BE = D_800BD1FC[0];

    goto out;

fail:
    ret = 1;
out:
    return ret;
}

/* Prints the three coordinates of D_800BD208 as X/Y/Z lines, then moves the
   map window (D_800B7FE4, D_800B7FF0) to them and makes D_800BD208 and
   D_800BD1F8 relative to it. */
void func_80095F6C(void *base)
{
    /* ALIAS: Words of the vectors at D_800BD1F8 and D_800BD208 that this function
       reaches as scalars (lui each time); the unit sees them as arrays. */
    extern int w1f8 __asm__("D_800BD1F8");
    extern int w20c __asm__("D_800BD20C");
    extern int w1fc __asm__("D_800BD1FC");
    extern int w200 __asm__("D_800BD200");
    int i, n;
    int ox, oz, vx, vz;
    int t20, t1f8, t1f2, t1fc;

    if (func_80095C14((Frame80095C14 *)base) == 1) return;

    n = D_800BD208[0];
    D_800B83A8 = 4;
    D_800B83AC = 0;
    D_800B80CC = 0;

    i = 6;
    do {
        D_800B7BF0[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    D_800B7BF1 = 0x20;
    D_800B7BF7 = 0;
    D_800B7BF0[0] = 0x58;
    func_80080428((int)D_800B7BF0, 10, 0x8C);

    n = (D_800B7BF6 & 0xF) - w20c;
    i = 6;
    do {
        D_800B7BF0[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    D_800B7BF0[0] = 0x59;
    func_80080428((int)D_800B7BF0, 10, 0x9A);

    n = D_800BD210[0];
    i = 6;
    do {
        D_800B7BF0[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    D_800B7BF0[0] = 0x5A;
    func_80080428((int)D_800B7BF0, 10, 0xA8);

    ox = D_800BD208[0];
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    oz = D_800BD208[2];
    D_800B83A8 = 1;
    D_800B80CC = 1;
    D_800B7FE4 = (ox >> 7) - 8;
    D_800B7FF0 = (oz >> 7) - 8;
    if (D_800B7FE4 < 0) D_800B7FE4 = 0;
    if (D_800B7FF0 < 0) D_800B7FF0 = 0;
    if (D_800B7FE4 >= 0x70) D_800B7FE4 = 0x6F;
    if (D_800B7FF0 >= 0x70) D_800B7FF0 = 0x6F;

    vx = D_800B7FE4 + 8;
    vx <<= 7;
    vz = (D_800B7FF0 + 8) << 7;

    D_800BD208[0] = ox - vx;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t20 = w20c;
    t1f8 = w1f8;
    D_800BD208[2] = vz - oz;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f2 = w200;
    D_800B7FEC = vx;
    do { D_800B7FF4 = vz; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f8 = t1f8 - vx;
    t1fc = w1fc;
    vz = vz - t1f2;
    w20c = t20;
    w1f8 = t1f8;
    w200 = vz;
    w1fc = t1fc;
}

void func_80096210(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        D_800B8240[i] = (TILE *)func_8006452C(0x400);
        for (j = 0; j < 0x40; j++) {
            TILE *t = D_800B8240[i] + j;
            SetTile(t);
            t->w = 2;
            t->h = 4;
        }
    }
}

/* Builds the map panel's primitives: the panel quad (unfolding while
   D_800B7E38 is below 0x40), one TILE per visible Blip, the LINE_F2 chain
   through the route points at +0x3506 of D_800B7EFC, and four position
   marker tiles. In the line loop `i + 1` is written out at both uses and the
   base is read before the index is scaled. */
void func_800962B4(void)
{
    int mask;
    char *q;
    TILE *t;
    TILE *last;
    int n;
    int i;
    u8 *e;
    LINE_F2 *l;
    int x0, y0, x1, y1;
    int cnt;
    short a, b, c;

    mask = 1 << *(u8 *)D_800B863C;
    q = D_800B81F4 + D_800B7E14 * 0x28;
    if (D_800B7E38 < 0x40) {
        if (D_800B7E38 == 0x30)
            D_800B7D68 |= 0x800;
        if (D_800B7E38 < 0x10) {
            c = 0x8E;
            SH(q, 0xA) = c;
            SH(q, 0x12) = c;
            a = 0x70;
            b = 0xD1;
            c = 0x150;
            goto set; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
        if (D_800B7E38 < 0x30) {
            int s, c2, d, a, b, a3, a0;
            s = func_80060B38((D_800B7E38 + 0x10) << 6) * 0x60 >> 15;
            c2 = func_80060B38(0x400 - ((D_800B7E38 + 0x10) << 6));
            d = D_800B7E38 - 0x10;
            a = -(d * 0x68) >> 5;
            b = d * 0x30 >> 5;
            SH(q, 0x8) = a + 0x70;
            a3 = a + 0xA0;
            SH(q, 0xA) = b + 0x90;
            SH(q, 0x10) = a3 + s;
            c2 = c2 * 0x60 >> 15;
            a0 = b + 0xF0;
            SH(q, 0x12) = a0 - c2 - c2;
            SH(q, 0x18) = a3 - s;
            SH(q, 0x1A) = a0 + c2 + c2;
            SH(q, 0x20) = a + 0xD0;
            SH(q, 0x22) = b + 0x150;
        } else {
            a = 8;
            c = 0xBE;
            b = 0x69;
            SH(q, 0xA) = c;
            SH(q, 0x12) = c;
            c = 0x180;
        set:
            SH(q, 0x8) = a;
            SH(q, 0x10) = b;
            SH(q, 0x18) = a;
            SH(q, 0x1A) = c;
            SH(q, 0x20) = b;
            SH(q, 0x22) = c;
        }
        addPrim(OTP + 1, q);
        return;
    }
    last = 0;
    n = 0;
    a = 8;
    c = 0xBE;
    e = (u8 *)D_800B7EFC;
    b = 0x69;
    do { /* FAKE(block): kept from the matched draft; purpose unknown */
        SH(q, 0xA) = c;
        SH(q, 0x12) = c;
        c = 0x180;
        SH(q, 0x8) = a;
        SH(q, 0x10) = b;
        SH(q, 0x18) = a;
        SH(q, 0x1A) = c;
        SH(q, 0x20) = b;
        SH(q, 0x22) = c;
    } while (0);
    for (i = 0; i < *(int *)(e + 0xCF4); e = (u8 *)D_800B7EFC, i++) {
        Blip *r = (Blip *)(e + 0xCF8 + i * 0xC);
        if (!(r->mask & mask))
            continue;
        if (!((r->type == 0x54 && !(D_800B84E0 & 8)) || (r->type != 0x54 && (D_800B84E0 & 0x18))))
            continue;
        if (r->type == 0x58)
            continue;
        t = D_800B8240[D_800B7E14] + n;
        {
            int xx = (((short)r->x >> 7) * 3 >> 2) + 7;
            int yy = (short)r->y;
            t->x0 = xx;
            t->y0 = ((yy >> 7) * 3 >> 1) + 0xBE;
        }
        if (r->type == 0x54) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0;
            t->tag.b0 = 0;
        } else if (r->type == 0x52 || r->type == 0x45 || r->type == 0x47) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0xFF;
            t->tag.b0 = 0xFF;
        } else if (r->type == 0x4D) {
            t->tag.r0 = 0;
            t->tag.g0 = 0;
            t->tag.b0 = 0xFF;
        } else if (r->type == 0x50) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0xFF;
            t->tag.b0 = 0;
        }
        CatPrim((int *)(last ? last : (TILE *)q), (int)t);
        last = t;
        n++;
    }
    {
    u8 *g = (u8 *)D_800B7EFC;
    x0 = SX(g, 0x3506) * 3 / 4 + 8;
    y0 = SX(g, 0x3508) * 3 / 2 + 0xC0;
    if (D_800B81D4 == 1) {
        cnt = 1;
        if (D_800B7E38 >= 0x80)
            cnt = D_800B86EC;
    } else {
        cnt = SH(g, 0x350C) - 1;
    }
    }
    for (i = 0; i < cnt; i++) {
        if (cnt == i + 1 && D_800B81D4 == 1) {
            x1 = D_800B7FE4 * 3 / 4 + 0xE;
            y1 = D_800B7FF0 * 3 / 2 + 0xCC;
        } else {
            char *g = (u8 *)D_800B7EFC;
            char *f = g + (i + 1) * 16;
            x1 = SX(f, 0x3506) * 3 / 4 + 8;
            y1 = SX(f, 0x3508) * 3 / 2 + 0xC0;
        }
        l = D_800B8370[D_800B7E14] + D_800B81FC;
        l->x0 = x0;
        l->y0 = y0;
        l->x1 = x1;
        l->y1 = y1;
        l->tag.r0 = 0xFF;
        l->tag.g0 = 0xFF;
        l->tag.b0 = 0;
        if (i == 0) {
            if (last == 0)
                CatPrim((int *)q, (int)l);
            else
                CatPrim((int *)t, (int)l);
        } else {
            CatPrim((int *)&D_800B8370[D_800B7E14][D_800B81FC - 1], (int)l);
        }
        x0 = x1;
        y0 = y1;
        D_800B81FC++;
    }
    x1 = D_800B7FE4 * 3 / 4 + 8;
    y1 = D_800B7FF0 * 3 / 2 + 0xC0;
    t = D_800B8680[D_800B7E14] + D_800B83EC;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = y1;
            t->w = 0x68;
            t->h = 2;
        } else if (i == 1) {
            t->x0 = x1;
            t->y0 = 0xB8;
            t->w = i;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = x1 + 0xC;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = y1 + 0x18;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 2;
        }
        t->tag.r0 = 0x40;
        t->tag.g0 = 0xC0;
        t->tag.b0 = 0x80;
        t->tag.code &= ~2;
        if (i == 0)
            setaddr(l, t);
        else
            setaddr(t - 1, t);
        t++;
        D_800B83EC++;
    }
    t->w = 0xC;
    t->h = 0x18;
    t->tag.r0 = 0x80;
    t->tag.g0 = 0x60;
    t->tag.b0 = 0x60;
    t->x0 = x1;
    t->y0 = y1;
    setaddr(t - 1, t);
    t->tag.code |= 2;
    t++;
    D_800B83EC++;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 0x68;
            t->h = 1;
        } else if (i == 1) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = 0x6C;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = 0x188;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 1;
        }
        t->tag.g0 = 0x80;
        t->tag.b0 = 0x40;
        t->tag.r0 = 0;
        t->tag.code &= ~2;
        setaddr(t - 1, t);
        t++;
        D_800B83EC++;
    }
    if (D_800B7DE0 == 2)
        AddPrims((P_TAG *)(OTP + 2), (P_TAG *)q, (P_TAG *)(t - 1));
    else
        AddPrims((P_TAG *)OTP, (P_TAG *)q, (P_TAG *)(t - 1));
}

#define SC ((Scr96BD8 *)D_800B81F8)

void func_80096BD8(void)
{
    short v[4];
    int p, flag;
    int *save;
    int map;
    int m, i, k, s;
    int off, t, z3;
    u8 *t6, *t5;
    u8 c, h0, h1, h2, h3;
    int g, z, sh0, sh1, lum, r, gg, b;
    short col, row;
    int ci;
    u8 us;
    u8 *prim;
    u8 *tri;
    int *a, *bb, *cc, *dd;
    u32 *ot;
    u32 *ote;
    int tz;

    ot = (u32 *)((int)((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 0x1000);
    ((ScrSave96BD8 *)D_800B8228)->w[0] = *(int *)0x1F800000;
    ((ScrSave96BD8 *)D_800B8228)->w[1] = *(int *)0x1F800004;
    ((ScrSave96BD8 *)D_800B8228)->w[2] = *(int *)0x1F800008;
    ((ScrSave96BD8 *)D_800B8228)->w[3] = *(int *)0x1F80000C;
    ((ScrSave96BD8 *)D_800B8228)->w[4] = *(int *)0x1F800010;
    ((ScrSave96BD8 *)D_800B8228)->w[5] = *(int *)0x1F800014;
    ((ScrSave96BD8 *)D_800B8228)->w[6] = *(int *)0x1F800018;
    ((ScrSave96BD8 *)D_800B8228)->w[8] = *(int *)0x1F800020;
    ((ScrSave96BD8 *)D_800B8228)->w[9] = *(int *)0x1F800024;
    ((ScrSave96BD8 *)D_800B8228)->w[10] = *(int *)0x1F800028;
    ((ScrSave96BD8 *)D_800B8228)->w[11] = *(int *)0x1F80002C;
    ((ScrSave96BD8 *)D_800B8228)->w[12] = *(int *)0x1F800030;
    ((ScrSave96BD8 *)D_800B8228)->w[13] = *(int *)0x1F800034;
    ((ScrSave96BD8 *)D_800B8228)->w[14] = *(int *)0x1F800038;
    ((ScrSave96BD8 *)D_800B8228)->w[15] = *(int *)0x1F80003C;
    D_800B81F8 = 0x1F800000;
    tz = D_800B7FF0;  /* FAKE(var): D_800B7FF0 read here and D_800B7FE4 two saves later; retail loads D_800B7FE4 between the 0x44 and 0x48 words */
    ((ScrSave96BD8 *)D_800B8228)->w[16] = *(int *)0x1F800040;
    ((ScrSave96BD8 *)D_800B8228)->w[17] = *(int *)0x1F800044;
    map = (tz << 7) + D_800B7FE4;
    ((ScrSave96BD8 *)D_800B8228)->w[18] = *(int *)0x1F800048;

    for (m = 0; m < 9; m += 8) {
        for (i = 0; i < 9; i++) {
            s = map + ((i + m) << 7);  /* FAKE(var): row offset kept in the triangle counter s; retail has both in s3, a separate local takes t1 from the ordering-table slot */
            t = 8 - m;
            for (k = 0; k < 17; k++) {
                v[0] = (k - 8) << 7;
                v[2] = (t - i) << 7;
                v[1] = -(*(u8 *)(D_800B8030 + s + k) & 0xF) << 6;
                SC->z[i][k] = RotTransPers(v, (short *)(D_800B81F8 + i * 0x44 + k * 4), &p, &flag);
            }
        }

        t6 = (u8 *)D_800B7EFC + (map + 0x3D20) + (m << 7);
        t5 = t6 + 0x81;
        for (i = 0, k = 0; i < 256; i++, k++) {
            ci = i >> 1;
            col = ci & 0xF;
            c = *t6;
            h0 = c & 0xF;
            h1 = t5[-0x80] & 0xF;
            h3 = t5[-1] & 0xF;
            h2 = t5[0] & 0xF;
            row = i >> 5;
            a = &SC->xy[row][col];
            bb = &SC->xy[row][col + 1];
            cc = &SC->xy[row + 1][col];
            dd = &SC->xy[row + 1][col + 1];
            prim = (u8 *)D_800B7F80[D_800B7E14] + (ci + m * 16) * 0x1C;
            if ((D_800B802C + (z >> 2)) * 2 % 256 < 0x80)
                us = (D_800B802C + (z >> 2)) * 2 % 128;
            else
                us = -0x80 - (D_800B802C + (z >> 2)) * 2 % 128;
            prim[5] = (us >> 1) + 0x60;
            if (h0 == h1 && h0 == h3 && h0 == h2) {
                *(int *)(prim + 8) = *cc;
                *(int *)(prim + 0xC) = *a;
                *(int *)(prim + 0x10) = *bb;
                *(int *)(prim + 0x14) = *bb;
            } else {
                *(int *)(prim + 8) = *a;
                *(int *)(prim + 0xC) = *bb;
                *(int *)(prim + 0x10) = *cc;
                *(int *)(prim + 0x14) = *a;
            }
            if (((u16 *)dd)[0] > 0x140 && ((u16 *)bb)[0] > 0x140 &&
                ((u16 *)cc)[0] > 0x140 && ((u16 *)a)[0] > 0x140 &&
                ((u16 *)a)[1] > 0x1E0 && ((u16 *)dd)[1] > 0x1E0 &&
                ((u16 *)bb)[1] > 0x1E0 && ((u16 *)cc)[1] > 0x1E0) {
                i++;
            } else {
                s = 0;
                b = h0 - h3;  /* FAKE(var): first difference through b; retail computes it first in a1 and adds it second */
                sh0 = ((h0 - h1) + b) << 5;
                g = h1 - h2;
                sh1 = ((h3 - h2) + g) << 5;
                off = (c >> 4) * 4;
                z = (SC->z[row][col] + SC->z[row + 1][col] + SC->z[row][col + 1] + SC->z[row + 1][col + 1]) >> 2;
                z3 = z * 3;
                ote = (u32 *)(z * 4 + (int)ot);
            stop:
                {
                    /* FAKE(block): loop-depth weight for the whole triangle body (s, i, z, m, the 0xFFFFFF mask, the offset chain); a real loop hoists the range test and the D_800B7DD8 address */
                    do {
                        lum = 0xA00 - z3;
                        if (s == 0)
                            lum += sh0;
                        else
                            lum += sh1;
                        r = (((u8 *)D_800BCD90)[off] * lum) >> 11;
                        if (r >= 0x100) r = 0xFF;
                        if (r < 0) r = 0;
                        gg = (((u8 *)D_800BCD90)[off + 1] * lum) >> 11;
                        if (gg >= 0x100) gg = 0xFF;
                        if (gg < 0) gg = 0;
                        b = (((u8 *)D_800BCD90)[off + 2] * lum) >> 11;
                        if (b >= 0x100) b = 0xFF;
                        if (b < 0) b = 0;
                        tri = (u8 *)D_800B7DD8[D_800B7E14] + (i + m * 32) * 0x14;
                        if (s == 0) {
                            *(int *)(tri + 8) = *a;
                            *(int *)(tri + 0xC) = *bb;
                            *(int *)(tri + 0x10) = *cc;
                            i++;
                        } else {
                            *(int *)(tri + 8) = *bb;
                            /* FAKE(block): loop-depth weight for dd; purpose unknown */
                            do {
                                *(int *)(tri + 0xC) = *dd;
                            } while (0);
                            *(int *)(tri + 0x10) = *cc;
                        }
                        tri[4] = r;
                        tri[5] = gg;
                        tri[6] = b;
                        if ((unsigned)(z - 2) < 0x3FE)
                            addPrim(ote, tri);
                        s++;
                    } while (0);
                    if (s < 2)
                        goto stop;  /* FAKE(goto): a real loop hoists the range test and the D_800B7DD8 address */
                }
            }
            if ((k & 0xF) == 0xF && k != 0) {
                t5 += 0x70;
                t6 += 0x70;
            }
            t5++;
            t6++;
        }
    }

    save = (int *)D_800B8228;
    *(int *)0x1F800000 = save[0];
    *(int *)0x1F800004 = save[1];
    *(int *)0x1F800008 = save[2];
    *(int *)0x1F80000C = save[3];
    *(int *)0x1F800010 = save[4];
    *(int *)0x1F800014 = save[5];
    *(int *)0x1F800018 = save[6];
    *(int *)0x1F80001C = save[7];
    *(int *)0x1F800020 = save[8];
    *(int *)0x1F800024 = save[9];
    *(int *)0x1F800028 = save[10];
    *(int *)0x1F80002C = save[11];
    *(int *)0x1F800030 = save[12];
    *(int *)0x1F800034 = save[13];
    *(int *)0x1F800038 = save[14];
    *(int *)0x1F80003C = save[15];
    *(int *)0x1F800040 = save[16];
    *(int *)0x1F800044 = save[17];
    *(int *)0x1F800048 = save[18];
    AddPrims((P_TAG *)(ot + 1), (P_TAG *)D_800B7F80[D_800B7E14], (P_TAG *)(D_800B7F80[D_800B7E14] + 0x1BE4));
}

void func_80097428(void)
{
    int i;
    int mask;
    int idx;
    int da;
    int pc;
    int offz; /* FAKE(pad): unused local; purpose unknown */
    Work_80097428 w;
    Rec_80097428 *p;

    mask = 1 << *(unsigned char *)D_800B863C;

    for (i = 0; i < *(int *)(D_800B7EFC + 0xCF4); i++) {
        p = (Rec_80097428 *)((unsigned char *)D_800B7EFC + 0xCF8 + i * 12);

        if (!(p->flags & mask))
            continue;

        idx = p->index;
        if (p->type == 1)
            idx += *(int *)((unsigned char *)D_800B863C + 0x54);

        da = ((short)p->a >> 7) - D_800B7FE4;
        pc = ((short)p->c >> 7) - D_800B7FF0;
        if ((unsigned)da >= 0x10)
            continue;
        if ((unsigned)pc >= 0x10)
            continue;

        w.t[0] = p->a - D_800B7FEC;
        w.t[1] = p->b;
        w.t[2] = D_800B7FF4 - p->c;
        w.v[0] = (D_800BD1F8[0] - w.t[0]) << 2;
        w.v[1] = (D_800BD1F8[1] - w.t[1]) << 2;
        w.v[2] = (D_800BD1F8[2] - w.t[2]) << 2;

        func_80093E8C((int *)(D_800BD1F8 - 8), w.v);
        SetTransMatrix((void *)(D_800BD1F8 - 8));

        w.rot[2] = 0;
        w.rot[0] = 0;
        w.rot[1] = p->d;
        RotMatrix(w.rot, w.m);

        SetRotMatrix((void *)(D_800BD1F8 - 8));
        SetMulRotMatrix(w.m);

        if (idx < 12)
            func_800915A0(D_800B8168[idx]);
        else
            func_80091274(D_800B8168[p->index]);

        SetRotMatrix((void *)&D_800BD1D8);
    }
}

/* For each 64-byte entry of the list at D_800B7EFC + 0x12FC that is shown
   for the current mode and lies in the 16 x 16 cells from (D_800B7FE4,
   D_800B7FF0), projects its position and draws a two-segment leader line and a dark box, with the
   entry's three text lines drawn by func_80080428 beside it. */
void func_80097650(void)
{
    short v[4];
    unsigned short sxy[2];
    short a[2];
    short b[2];
    int p;
    int flag;
    int i, j, w, w2, dx, dz, mask;
    unsigned char *r;
    LINE_F2 *l;
    TILE *t;

    i = 0;
    mask = 1 << *(unsigned char *)D_800B863C;
    D_800B83AC = 6;
    D_800B83A8 = 4;
    for (; i < *(int *)(D_800B7EFC + 0x12F8); i++) {
        if (D_800B7DE0 == 2 && i != D_800B8330)
            continue;
        r = (unsigned char *)D_800B7EFC + (i * 64 + 0x12FC);
        if (!(r[0] & mask))
            continue;
        dx = (*(short *)(r + 0x38) >> 7) - D_800B7FE4;
        dz = (*(short *)(r + 0x3C) >> 7) - D_800B7FF0;
        func_80093C60((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));
        func_80093E8C((int *)&D_800BD1D8, (int *)((char *)&D_800BD1D8 + 0x20));
        SetTransMatrix(&D_800BD1D8);
        SetRotMatrix(&D_800BD1D8);
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;
        v[0] = *(short *)(r + 0x38) - D_800B7FEC;
        v[1] = *(short *)(r + 0x3A);
        v[2] = D_800B7FF4 - *(short *)(r + 0x3C);
        RotTransPers(v, (short *)sxy, &p, &flag);
        if ((unsigned)(sxy[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(sxy[1] - 0x8C) >= 0xF1)
            continue;
        if (D_800B7DE0 == 2 && (unsigned)(sxy[0] - 0xAD) < 0xF)
            sxy[0] = 0xB4;
        if (r[2] == 0) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] - 0x28) & ~1;
            if (a[1] < 0xB4)
                continue;
        } else if (r[2] == 1) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] + 0x28) & ~1;
            if (a[1] >= 0x169)
                continue;
        } else if (r[2] == 2) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] + 0x28) & ~1;
            if (b[1] >= 0x169)
                continue;
        } else if (r[2] == 3) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] - 0x28) & ~1;
            if (b[1] < 0xB4)
                continue;
        }
        if (r[0x14] == 0x5A) {
            for (j = 0; j < 8; j++) {
                (r + j)[4] = D_800AF2A0[D_800B863C[21]][j];
                (r + j)[0x2C] = D_800AF2B4[D_800B863C[21]][j];
            }
        }
        if (r[2] < 2) {
            w = func_80080428((int)(r + 4), a[0], a[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += func_80080428((int)(r + 0x14), a[0] + w + 6, a[1] - 0x10);
            w += 6;
            w2 = func_80080428((int)(r + 0x24), a[0], a[1] + 4);
            if (w < w2)
                w = w2;
            b[0] = a[0] + w;
            b[1] = a[1];
        } else {
            w = func_80080428((int)(r + 4), b[0], b[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += func_80080428((int)(r + 0x14), b[0] + w + 6, b[1] - 0x10);
            w += 6;
            w2 = func_80080428((int)(r + 0x24), b[0], b[1] + 4);
            if (w < w2)
                w = w2;
            a[0] = b[0] + w;
            a[1] = b[1];
        }
        l = D_800B8370[D_800B7E14] + D_800B81FC;
        l->x0 = sxy[0];
        l->y0 = sxy[1];
        l->x1 = a[0];
        l->y1 = a[1];
        l->tag.g0 = 0xC0;
        l->tag.r0 = 0;
        l->tag.b0 = 0;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), l);
        D_800B81FC++;
        l = D_800B8370[D_800B7E14] + D_800B81FC;
        l->x0 = a[0];
        l->y0 = a[1];
        l->x1 = b[0];
        l->y1 = b[1];
        l->tag.g0 = 0xC0;
        l->tag.r0 = 0;
        l->tag.b0 = 0;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178), l);
        D_800B81FC++;
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->tag.r0 = 0;
        t->tag.g0 = 0;
        t->tag.b0 = 0;
        t->tag.code |= 2;
        if (r[2] < 2) {
            t->x0 = a[0] - 2;
            t->y0 = a[1] - 0x14;
        } else {
            t->x0 = b[0] - 2;
            t->y0 = b[1] - 0x14;
        }
        t->w = w + 4;
        t->h = 0x28;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, t);
        D_800B83EC++;
    }
    D_800B83AC = 0;
    D_800B83A8 = 1;
}

/* Allocates two sets of four semi-transparent grey sprites and a pair of work records for each. */
void func_80097CFC(void) {
    int i, j;
    SPRT *s;
    for (i = 0; i < 2; i++) {
        D_800B7E80[i] = (SPRT *)func_8006452C(0x50);
        D_800B8668[i] = (int)func_8006452C(0x18);
        SetDrawMode((DR_MODE *)D_800B8668[i], 0, 1, 0x28, 0);
        SetDrawMode((DR_MODE *)(D_800B8668[i] + 0xC), 0, 1, 8, 0);
        for (j = 0; j < 4; j++) {
            s = D_800B7E80[i] + j;
            SetSprt(s);
            s->w = 0x40;
            s->h = 0x40;
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            SetSemiTrans(s, 1);
        }
    }
}

void func_80097E04(S97 *p, int n) { p->a = (n & 3) << 6; p->b = (n >> 2) << 6; p->c = n < 4 ? 0x7953 : 0x7952; }

/* Projects the entries of the D_800B7EFC table whose flag matches the current
   mask and that lie near the camera, and links up to four sprites for them
   into the ordering table between two fixed primitives. */
void func_80097E38(void)
{
    struct {
        short a[4];
        unsigned short b[4];
        int c;
        int d;
    } L;
    Ent97E38 *e;
    int i;
    int j;
    int mask;
    SPRT *sp;
    int off;
    int dx, dz;
    short t2;
    int *p;
    int *q;
    S32 *work;

    j = 0;
    i = 0;

    p = (int *)((Disp8008 *)D_800B8008)->ot[D_800B7E14];
    mask = 1 << *(unsigned char *)D_800B863C;
    addPrim(p + 1, D_800B8668[D_800B7E14] + 0xC);

    q = p + 1;

    for (; i < *(int *)(D_800B7EFC + 0x32FC); i++) {
        off = i * 8 + 0x3300;
        e = (Ent97E38 *)(D_800B7EFC + off);
        if (!(e->flag & mask))
            continue;
        dx = ((short)e->x >> 7) - D_800B7FE4;
        dz = ((short)e->z >> 7) - D_800B7FF0;
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;

        work = (S32 *)&D_800BD1D8;
        func_80093C60(work, (int)(work + 1));
        func_80093E8C((int *)work, (int *)(work + 1));
        SetTransMatrix(work);
        SetRotMatrix(work);

        L.a[0] = e->x - D_800B7FEC;
        L.a[1] = e->y;
        t2 = D_800B7FF4;
        t2 -= e->z;
        L.a[2] = t2;
        RotTransPers(L.a, (short *)L.b, &L.c, &L.d);

        if ((unsigned)(L.b[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(L.b[1] - 0x8C) >= 0x105)
            continue;
        if (D_800B7DE0 == 2) {
            if ((unsigned)(L.b[0] - 0xB1) >= 5)
                continue;
            if ((unsigned)(L.b[1] - 0xFF) >= 7)
                continue;
            j += 3;
            L.b[0] = 0xF6;
            L.b[1] = 0x124;
        }

        sp = &D_800B7E80[D_800B7E14][j];
        func_80097E04((S97 *)sp, e->unk1);
        sp->x0 = L.b[0];
        sp->y0 = L.b[1];
        if (D_800B84E0 & 4) {
            addPrim(q, sp);
        }
        j++;
        if (j >= 4)
            break;
    }

    addPrim(q, D_800B8668[D_800B7E14]);
}

void func_8009815C(void) {
}

/* Allocates two semi-transparent grey full-screen rectangles and a pair of work records for each. */
void func_80098164(void) {
    int i;
    TILE *t;
    D_800B7E10 = (TILE *)func_8006452C(0x20);
    D_800B7DCC = (int)func_8006452C(0x18);
    D_800B8090 = (int)func_8006452C(0x18);
    for (i = 0; i < 2; i++) {
        t = D_800B7E10 + i;
        SetTile(t);
        SetSemiTrans(t, 1);
        t->tag.r0 = 8;
        t->tag.g0 = 8;
        t->tag.b0 = 8;
        t->w = 0x140;
        t->x0 = 0;
        t->y0 = 0;
        t->h = 0x1E0;
        SetDrawMode((DR_MODE *)(D_800B7DCC + i * 0xC), 0, 0, 0x40, 0);
        SetDrawMode((DR_MODE *)(D_800B8090 + i * 0xC), 0, 1, 0, 0);
    }
}

/* Links this frame's TILE at D_800B7E10 between the D_800B7DCC and
   D_800B8090 packets with grey level a (semi-transparent unless a is 0) and
   adds the chain to the ordering table; nothing when a is negative. */
void func_80098258(int a)
{
    int p, q;
    TILE *t;

    if (a >= 0) {
        p = D_800B7DCC + D_800B7E14 * 12;
        t = &D_800B7E10[D_800B7E14];
        q = D_800B8090 + D_800B7E14 * 12;
        if (a == 0) {
            SetSemiTrans(t, 0);
        } else {
            SetSemiTrans(t, 1);
        }
        t->tag.r0 = a;
        t->tag.g0 = a;
        t->tag.b0 = a;
        CatPrim((int *)p, (int)t);
        CatPrim((int *)t, q);
        AddPrims((P_TAG *)(*(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 0x1FFC), (P_TAG *)p, (P_TAG *)q);
    }
}

void func_8009832C(void) {
}

/* Allocates two banks of 30 TILE strips (8x16 semi-transparent grey and
   16x16 blue) for each of two buffers, then two DR_MODE packets. The colour
   variable set twice and the counter set inside do { } while (0) give the
   register choices of the original. */
void func_80098334(void)
{
    int c8;
    int c16;
    int i;
    int j;
    int y;
    TILE *t;
    int k;
    int c;
    unsigned char **p1;
    unsigned char **p2;
    unsigned char **q1;
    unsigned char **q2;

    c8 = 8;
    c16 = 0x10;
    p2 = D_800B8418;
    p1 = D_800B8328;

    for (i = 0; i < 8; i += 4) {
        *p1 = func_8006452C(0x1E0);
        *p2 = func_8006452C(0x1E0);

        j = 0;
        q1 = p1;
        q2 = p2;

        for (; j < 30; j++) {
            y = j << 4;

            t = (TILE *)(*q1 + y);
            SetTile(t);
            SetSemiTrans(t, 1);
            ((u8 *)t)[4] = c8;
            ((u8 *)t)[5] = c8;
            ((u8 *)t)[6] = c8;
            *(s16 *)((u8 *)t + 0x8) = 0;
            *(s16 *)((u8 *)t + 0xA) = y;
            *(s16 *)((u8 *)t + 0xC) = c8;
            *(s16 *)((u8 *)t + 0xE) = c16;

            t = (TILE *)(*q2 + y);
            SetTile(t);
            SetSemiTrans(t, 0);
            c = 0xA0;
            ((u8 *)t)[4] = c;
            ((u8 *)t)[5] = c;
            c = 0xFF;
            ((u8 *)t)[6] = c;
            *(s16 *)((u8 *)t + 0x8) = 0;
            *(s16 *)((u8 *)t + 0xA) = y;
            *(s16 *)((u8 *)t + 0xC) = c16;
            *(s16 *)((u8 *)t + 0xE) = c16;
        }

        p2++;
        p1++;
    }

    D_800B82E0 = (int)func_8006452C(0x18);

    do { k = 0; } while (0); /* FAKE(block): the counter set inside do { } while (0) gives the register choices of the original */
    for (; k < 2; k++) {
        SetDrawMode((DR_MODE *)(D_800B82E0 + k * 0xC), 0, 0, 0x48, 0);
    }
}

/* Steps a screen wipe: 30 strips of 16 bytes per buffer in D_800B8328 (and
   D_800B8418 when arg0 is 0) are widened with the counter D_800B80E4, tinted
   with arg1 and linked into the ordering table. Returns nonzero once the
   counter has passed 0x200 / arg1 + 0x28. */
int func_800984B8(int arg0, int arg1)
{
    int v10, v18;
    int size;
    int i, off, off2, s7, s72, t;
    unsigned char **base;
    unsigned char **base2;
    unsigned char *p;

    if (arg1 < 0)
        return;
    if (D_800B80E4 < 0)
        return;

    size = 0x150;
    t = D_800B7E14 * 12;
    v10 = D_800B82E0 + t;
    v18 = D_800B8090 + t;
    if (D_800B80E4 < 0x29) {
        size = D_800B80E4;
        size *= 8;
    }

    i = 0;
    if (arg0 == 0) {
        base = D_800B8418;
        s7 = 0x140 - size;
        off2 = -0x10;
        off = 0;
        do {
            p = base[D_800B7E14] + off;
            if (i & 1)
                *(short *)(p + 8) = s7;
            else
                *(short *)(p + 8) = size;
            if (i > 0)
                CatPrim((int *)(base[D_800B7E14] + off2), (int)p);
            off2 += 0x10;
            i++;
            off += 0x10;
        } while (i < 0x1E);
        if (i > 0) {
            CatPrim((int *)p, (int)D_800B8328[D_800B7E14]);
        }
        i = 0;
    }

    base2 = D_800B8328;
    s72 = 0x140 - size;
    off2 = -0x10;
    off = 0;
    do {
        p = base2[D_800B7E14] + off;
        if (i & 1)
            *(short *)(p + 8) = s72;
        else
            *(short *)(p + 8) = 0;
        *(short *)(p + 0xC) = size;
        if (arg1 == 0)
            SetSemiTrans(p, 0);
        else
            SetSemiTrans(p, 1);
        p[4] = arg1;
        p[5] = arg1;
        p[6] = arg1;
        if (i > 0)
            CatPrim((int *)(base2[D_800B7E14] + off2), (int)p);
        off2 += 0x10;
        i++;
        off += 0x10;
    } while (i < 0x1E);

    if (arg0 == 0) {
        CatPrim((int *)v10, (int)D_800B8418[D_800B7E14]);
    } else if (arg0 == 1) {
        CatPrim((int *)v10, (int)D_800B8328[D_800B7E14]);
    }

    CatPrim((int *)(D_800B8328[D_800B7E14] + 0x1D0), (int)v18);

    AddPrims((P_TAG *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x178) + 0x1FFC),
                  (P_TAG *)v10, (P_TAG *)v18);

    D_800B80E4 = D_800B80E4 + 1;
    return (0x200 / arg1 + 0x28) < D_800B80E4;
}

void func_80098790(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        D_800B8608[i] = (POLY_G3 *)func_8006452C(0x70);
        for (j = 0; j < 4; j++) {
            POLY_G3 *p = D_800B8608[i] + j;
            SetPolyG3(p);
            SetSemiTrans(p, 1);
        }
    }
}

/* Fills the Gouraud triangle i (28 bytes) of the current buffer's list at
   D_800B8608 with a point at x offset by i and two at (x, y -/+ d), d from
   func_80060B38 of D_800B802C; colours it by i and the sign of d and links
   it into the ordering table. */
void func_8009882C(int i, int x, int y)
{
    u8 *p;
    int d;

    p = (u8 *)D_800B8608[D_800B7E14] + i * 28;
    d = func_80060B38((D_800B802C & 0x1F) << 7) >> 11;

    if (i == 0) {
        *(s16 *)(p + 0x8) = x + 9, *(s16 *)(p + 0xA) = y,
        *(s16 *)(p + 0x10) = x, *(s16 *)(p + 0x12) = y - d,
        *(s16 *)(p + 0x18) = x, *(s16 *)(p + 0x1A) = y + d;
    } else if (i == 1) {
        *(s16 *)(p + 0x8) = x - 9, *(s16 *)(p + 0xA) = y,
        *(s16 *)(p + 0x10) = x, *(s16 *)(p + 0x12) = y - d,
        *(s16 *)(p + 0x18) = x, *(s16 *)(p + 0x1A) = y + d;
    } else if (i == 2) {
        *(s16 *)(p + 0x8) = x + 10, *(s16 *)(p + 0xA) = y,
        *(s16 *)(p + 0x10) = x, *(s16 *)(p + 0x12) = y - d,
        *(s16 *)(p + 0x18) = x, *(s16 *)(p + 0x1A) = y + d;
    }

    if (i < 2) {
        if (d > 0) {
            *(u8 *)(p + 0x4) = 0x20, *(u8 *)(p + 0x5) = 0xFF, *(u8 *)(p + 0x6) = 0x20;
            *(u8 *)(p + 0xC) = 0x20, *(u8 *)(p + 0xD) = 0xFF, *(u8 *)(p + 0xE) = 0x20;
            *(u8 *)(p + 0x14) = 0, *(u8 *)(p + 0x15) = 0xFF, *(u8 *)(p + 0x16) = 0;
        } else {
            *(u8 *)(p + 0x4) = 0xA0, *(u8 *)(p + 0x5) = 0xFF, *(u8 *)(p + 0x6) = 0xA0;
            *(u8 *)(p + 0xC) = 0xA0, *(u8 *)(p + 0xD) = 0xFF, *(u8 *)(p + 0xE) = 0xA0;
            *(u8 *)(p + 0x14) = 0x80, *(u8 *)(p + 0x15) = 0xFF, *(u8 *)(p + 0x16) = 0x80;
        }

        addPrim((u32 *)*(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, p);
    } else {
        if (d > 0) {
            *(u8 *)(p + 0x4) = 0x20, *(u8 *)(p + 0x5) = 0x80, *(u8 *)(p + 0x6) = 0x20;
            *(u8 *)(p + 0xC) = 0x20, *(u8 *)(p + 0xD) = 0x80, *(u8 *)(p + 0xE) = 0x20;
            *(u8 *)(p + 0x14) = 0, *(u8 *)(p + 0x15) = 0x80, *(u8 *)(p + 0x16) = 0;
        } else {
            *(u8 *)(p + 0x4) = 0, *(u8 *)(p + 0x5) = 0, *(u8 *)(p + 0x6) = 0;
            *(u8 *)(p + 0xC) = 0, *(u8 *)(p + 0xD) = 0, *(u8 *)(p + 0xE) = 0;
            *(u8 *)(p + 0x14) = 0, *(u8 *)(p + 0x15) = 0x10, *(u8 *)(p + 0x16) = 0;
        }

        addPrim((u32 *)*(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 0, p);
    }
}

void func_80098A6C(void) {
    D_800B8388 = D_800AF2E8;
    D_800B7E64 = D_800AF3C4;
    if (*(int *)(D_800B71A8 + 0x24) == 1) {
        D_800B837C = D_800AF2D8;
    } else {
        D_800B837C = D_800AF2C8;
    }
    D_800B8650 = D_800AF410;
    D_800B822C = D_800AF63C;
    D_800B7FBC = D_800AF4B8;
    D_800B8560 = D_800AF890;
    D_800B82CC = D_800AF8D4;
    D_800B8410 = D_800AF788;
    D_800B8404 = D_800AF700;
    D_800B8288 = D_800AF80C;
    D_800B7C9C = D_800AF94C;
    D_800B7D34 = D_800AF8F8;
}

void func_80098B38(int a) { D_800B837C = (a == 1) ? D_800AF2D8 : D_800AF2C8; }

char *func_80098B68(int a) { return D_800AF98C + a*16; }

void func_80098B7C(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)func_8006452C(0x50);
    D_800B7D60 = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        ((int *)p)[0] = 0x09000000;
        ((int *)p)[1] = 0x2C808080;
        p->tpage = 5;
        p->clut = 0x7B40;
        p->x0 = 0x10;
        p->y0 = 0xB0;
        p->x1 = 0x90;
        p->y1 = 0xB0;
        p->x2 = 0x10;
        p->y2 = 0x1B0;
        p->x3 = 0x90;
        p->y3 = 0x1B0;
    }
}

/* Clears three tables, points eight globals at the words of D_800BD32C, then
   scans the records at D_800B71A8 + 0x64 (x, y bytes, a 7-bit
   type at bit 18, bit 16 ends the list) for their bounding box and type
   counts, and sets D_800B8660 to 2, 1 or 0 from the box size.
   The scan is closed by a goto from outside the do { } while (0) that holds
   its body: the body's references weigh as in a loop (w ahead of p) while
   0x5F, 0x5B and 1 stay in the body. */
void func_80098C0C(void)
{
    int i;
    int m1;
    int v1max, a0max, v1min, a0min;
    int limit, mask;
    u32 w;
    int b0, b1;
    unsigned char t;
    int u;
    int base;
    int *p863;
    char *str;
    u32 *p;
    int sh;
    int k;

    D_800B8084 = 0xE;
    D_800B7EB0 = 0xA8;
    D_800B8620 = 0;
    D_800B7E08 = 0;
    D_800B80D0 = 0;
    D_800B8384 = 0;
    D_800B8100 = 0;
    D_800B7EB4 = 0x38;

    for (i = 0xF; i >= 0; i--)
        D_800BD290[i] = 0;
    m1 = -1;
    for (i = 7; i >= 0; i--)
        D_800BBFC0[i] = m1;
    for (i = 3; i >= 0; i--)
        D_800BC0E0[i] = 0;

    for (i = 0; i < 0x10; i++)
        D_800BD350[0].tag = 0;

    v1max = 0;
    a0max = 0;
    v1min = 0xFF;
    a0min = 0xFF;
    limit = 0x60;

    base = (int)D_800BD32C;
    D_800B7D9C = (int *)(base + 4);
    D_800B7D80 = (int *)(base + 8);
    D_800B7D7C = (int *)(base + 0xC);
    D_800B7E0C = (int *)(base + 0x10);
    D_800B7FB4 = (int *)(base + 0x14);
    D_800B7F2C = (int *)(base + 0x18);

    str = D_800B71A8;
    p863 = D_800B863C;
    mask = 0x10000;

    D_800B7F6C = (int *)base;
    D_800B859C = (int *)(base + 0x1C);
    D_800B83CC = 0;
    D_800B82F8 = 0;
    D_800B84C8 = 0;
    D_800B7DB8 = 0;

    D_800B8778 = (int)(str + 0x64);
    D_800B7DE8 = (unsigned char *)(str + 0x864);
    D_800B82EC = p863[3];
    p = (u32 *)D_800B8778;

    do { /* FAKE(block): holds the scan body; the goto below re-enters it, so its references weigh as in a loop */
    top:
        w = *p;
        b0 = *(u8 *)p;
        b1 = *((u8 *)p + 1);
        t = (w >> 18) & 0x7F;
        u = t;
        if (u == limit) {
            k = w & mask;
        } else {
            if (v1max < b0) v1max = b0;
            if (a0max < b1) a0max = b1;
            if (b0 < v1min) v1min = b0;
            if (b1 < a0min) a0min = b1;
            if (t == 0x48 || t == 0x49) D_800B83CC++;
            if (u == 0x5F) D_800B82F8++;
            if (u == 0x5B) D_800B84C8 = 1;
            k = *p & mask;
        }
        p++;
    } while (0);
    if (k == 0) goto top; /* FAKE(goto): jumps into the do-while (0) body above, which closes the scan */

    if (v1max - v1min < 0x20 && a0max - a0min < 0x20) {
        D_800B8660 = 2;
    } else if (v1max - v1min < 0x40 && a0max - a0min < 0x40) {
        D_800B8660 = 1;
    } else {
        D_800B8660 = 0;
    }

    sh = 0x40 >> D_800B8660;
    D_800B81C8 = ((u8 *)D_800B8778)[0] - sh;
    D_800B81D0 = ((u8 *)D_800B8778)[1] - sh;

    func_8009904C();
    func_80098EAC();
    func_80062984(0x69, 0x50, 0x50);
}

/* Fills in the 15 entries of the table at D_800B8594 (positions, sizes and, from entry 7 on, a pointer from D_800AFB94), sets a few fields of later entries and sets D_800B80F0 to -1 and D_800B8100 to 0xF. */
void func_80098EAC(void)
{
    int i;
    char *p;
    char *r;
    char *q;

    for (i = 0; i < 15; i++) {
        *(char *)(D_800B8594 + i * 0x2C + 0x0) = 1;
        *(char *)(D_800B8594 + i * 0x2C + 0x2) = 0;
        *(char *)(D_800B8594 + i * 0x2C + 0x1) = 0;

        if (i < 12 && i != 7) {
            EN(i)->s20 = 0xA0;
            EN(i)->s4 = 0xA0;
            EN(i)->s18 = 0x10;
        } else {
            EN(i)->s18 = 0x10;
            EN(i)->s20 = 0x10;
            EN(i)->s4 = 0x10;
        }

        EN(i)->s6 = EN(i)->s22 = EN(i)->s1A_ = 0x1E + i * 0x1C;
        EN(i)->s24 = 0x6C;
        EN(i)->s8 = 0x6C;
        EN(i)->s1C = 0x6C;
        EN(i)->s26 = 0x18;
        EN(i)->sA = 0x18;
        EN(i)->s1E = 0x18;
        EN(i)->sC = 0;
        if ((unsigned)(i - 11) < 3)
            EN(i)->sE = 5;
        else
            EN(i)->sE = 0;

        *(char *)(D_800B8594 + i * 0x2C + 0x10) = 4;
        *(char *)(D_800B8594 + i * 0x2C + 0x11) = 6;
        p = (char *)(i * 0x2C + D_800B8594);
        p[0x13] = 0;
        ((E *)p)->s14 = -1;
        EN(i)->s16 = 0;
        if (i >= 7)
            EN(i)->w28 = D_800AFB94[i];
    }

    r = (char *)D_800B8594;
    r[0x269] = 1;
    r[0x135] = 1;
    q = (char *)D_800B8594;
    *(short *)(q + 0x28C) = 0xC8;
    *(short *)(q + 0x270) = 0xC8;
    *(short *)(q + 0x284) = 0xC8;
    q[0x294] = 1;
    D_800B80F0 = -1;
    D_800B8100 = 0xF;
}

void func_8009904C(void) {
    char *p = D_800B7CA0;
    short *q;
    p[7] = 1;
    q = (short *)D_800B7CA0;
    *(short *)p = 0;
    q[1] = 1;
    q[10] = 0x50;
    q[11] = 0x130;
    q[12] = 0x84;
    q[8] = 0;
    q[17] = 0;
    q[16] = 0;
    q[15] = 0;
    q[14] = 0;
    q[7] = 0;
    q[6] = 0;
    q[5] = 0;
    q[4] = 0;
    q[13] = 0x108;
}

void func_800990B0(void) {
    char *p = D_800B7CA0;
    short *q;
    p[7] = 1;
    q = (short *)D_800B7CA0;
    *(short *)p = 0;
    q[1] = 1;
    q[10] = 0x108;
    q[11] = 0x70;
    q[12] = 0x54;
    q[8] = 0;
    q[13] = 0xA8;
    q[14] = (unsigned short)q[4];
    q[15] = (unsigned short)q[5];
    q[16] = (unsigned short)q[6];
    q[17] = (unsigned short)q[7];
}

void func_80099114(void)
{
    int x;
    int mode;
    int i;

    x = 1;
    if ((u8)D_800B8620 == x) {
        func_80098C0C();
    }
    func_80080C38(D_800B7CA0);

    if (D_800B7E08 == 0) {
        if (*(u8 *)(D_800B7CA0 + 7) == 0) {
            x = func_800993D0();
            if (D_800B8078 & 0x8F0) {
                D_800B80D0 = 0xE10;
            }
        }
        if (x == 0) {
            if (D_800B8078 & 0x8F0) {
                D_800B7E08 = 1;
                D_800B7D68 |= 2;
            }
        }
        mode = -(x != 0);
    } else {
        if (D_800B7E08 == x) {
            if (D_800B7EB0 >= 0x19) {
                D_800B7EB0 = D_800B7EB0 - 8;
                if (D_800B7EB0 == 0x18) {
                    func_800990B0();
                    D_800B8084 = 0xE;
                    D_800B7E08 = 2;
                    func_8009AA80();
                    func_8009AD20();
                    func_8009AD60();
                    func_8009ADEC();
                    func_8009AEEC();
                    for (i = 0; i < 12; i++) {
                        if (i != 7) {
                            *((u8 *)(D_800B8594 + i * 0x2C) + 2) = 2;
                        }
                    }
                }
                mode = 0;
            }
        }
    }

    if (mode > 0) {
        if (*(u8 *)(D_800B7CA0 + 7) == 0) {
            func_8009A188();
        }
    }

    if (D_800B7E08 == 2) {
        /* FAKE(expr): volatile access keeps the load out of the preceding delay slot */
        if (*(volatile int *)&D_800B8648 == 1) {
            D_800B7E08 = 3;
        }
        if (D_800B7E08 == 2) {
            mode = 1;
            goto mode_done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
    }
    if (D_800B7E08 >= 3) {
        mode = 2;
    }
mode_done:
    func_8009A550(mode);
    func_80098258(8);
    D_800B80D0 = D_800B80D0 + 1;

    x = 3;
    if (D_800B7E08 == 5) {
        if (*(int *)(D_800B71A8 + 0x4C) & 0x400) {
            D_800B84BC = 1;
            D_800B7F8C = 2;
        } else {
            D_800B7EBC = 1;
            D_800B8620 = 1;
            D_800B8488 = 2;
            func_8007E0FC();
        }
    } else {
        if (D_800B7E08 == 4) {
            D_800B7E08 = 5;
        }
        if (D_800B8078 & 0x8F0) {
            if (D_800B7E08 == x) {
                D_800B7E08 = 4;
                D_800B7D68 |= 2;
            }
        }
    }
}

int func_800993D0(void)
{
    u8 buf[16];
    int q, r, cnt;
    int px, py, half, x0, y0;
    int mask, lim;
    int i, idx;
    int c, s7, sx, sy, g;
    unsigned char k;
    POLY_FT4 *p;
    u32 *ot;
    int n, m;
    int one;

    cnt = 0;
    x0 = D_800B81C8;
    y0 = D_800B81D0;
    q = D_800B80D0 / 10;
    r = D_800B80D0 % 10;
    mask = (0x80 >> D_800B8660) - 1;
    half = 0x40 >> D_800B8660;
    if (x0 < 0)
        x0 = 0;
    lim = 0xFF - mask;
    if (x0 > lim)
        x0 = lim;
    if (y0 < 0)
        y0 = 0;
    if (y0 > lim)
        y0 = lim;
    p = &D_800B7D60[D_800B7E14];
    setUVWH(p, x0, y0, mask, mask);
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);
    idx = 1;
    px = ((((u8 *)D_800B8778)[0] - x0) << D_800B8660) + 0x10;
    py = (((((u8 *)D_800B8778)[1] - y0) * 2) << D_800B8660) + 0xB0;
    for (i = 15; i >= 0; i--)
        D_800BD290[i] = 0;
    for (i = 0; i < 16; i++) {
        D_800BCD50[i] = 0;
        D_800BD310[i] = 0;
    }
    for (i = 3; i >= 0; i--)
        D_800BC0EC[i - 3] = 0;
    D_800B7EA8 = 0;
    D_800B80CC = 1;
    if (D_800B7DB8 == 1) {
        i = 4; /* FAKE(var): the constant goes through i; a direct store differs by 2 words */
        D_800B83AC = i;
        if (D_800B7FA8 & 8)
            func_80080428((int)D_8001B164, 0x20, 0x6C);
        D_800B83AC = 0;
    }
    D_800B80CC = 0;
    n = (D_800B80D0 - 1) * 24;
    m = *(int *)(D_800B71A8 + 0x50) * 2;
    if (m < n)
        n = m;
    func_80082E0C(n, buf);
    func_80080428((int)buf, 0x55, 0x9C);
    one = 1; /* FAKE(var): the constant 1 of the record test and the D_800B7DB8 store in one local; written as literals the function is 4 bytes short */
    for (i = 0;; i++) {
        D_800B81C8 = ((px - 0x10) >> D_800B8660) - half + x0;
        D_800B81D0 = (((py - 0xB0) / 2) >> D_800B8660) - half + y0;
        while ((((u32 *)D_800B8778)[idx] >> 17 & 1) == one) {
            c = (((u32 *)D_800B8778)[idx] >> 18) & 0x7F;
            k = c;
            if (k == 0x5B)
                k = D_800AFB9C[D_800B863C[0x54 / 4]];
            else if (k == 0x60) {
                if (func_80099AE0(idx) == 0)
                    return 0;
                cnt++;
                idx++;
                continue;
            } else if (k == 0x61 || k == 0x62) {
                D_800B7DB8 = one;
                if (func_80099AE0(idx) == 0)
                    return 0;
                cnt++;
                idx++;
                continue;
            }
            s7 = D_800B7DE8[cnt];
            if ((u8)(k - 0x47) < 3)
                s7 = 1;
            sx = ((((u8 *)D_800B8778)[idx * 4] - x0) << D_800B8660) + 0x10;
            sy = (((((u8 *)D_800B8778)[idx * 4 + 1] - y0) * 2) << D_800B8660) + 0xB0;
            g = func_8009A004((((u32 *)D_800B8778)[idx] >> 18) & 0x1FF);
            D_800B7EA8 += func_8009AC90((((u32 *)D_800B8778)[idx] >> 18) & 0x1FF);
            func_80099ECC(((int *)D_800B7FBC)[k], k, g);
            func_8009A058(sx, sy, s7);
            if (i == q && r == 0)
                func_80062984(0x25, 0x3F, 0x3F);
            if (func_80099AE0(idx) == 0)
                return 0;
            cnt++;
            idx++;
        }
        if (i > q)
            break;
        sx = ((((u8 *)D_800B8778)[idx * 4] - x0) << D_800B8660) + 0x10;
        sy = (((((u8 *)D_800B8778)[idx * 4 + 1] - y0) * 2) << D_800B8660) + 0xB0;
        if (i == q) {
            sx = (sx - px) * r / 10 + px;
            sy = (sy - py) * r / 10 + py;
        }
        if (i == q - 19) {
            px = (px - sx) * (10 - r) / 10 + sx;
            py = (py - sy) * (10 - r) / 10 + sy;
        }
        if (q - i < 20)
            func_8009A3D4(px, py, sx, sy);
        px = sx;
        py = sy;
        if (func_80099AE0(idx) == 0)
            return 0;
        idx++;
    }
    return 1;
}

int func_80099AE0(int a) { int v; a = a * 4 + D_800B8778; v = *(unsigned short *)(a + 2) & 1; if (v == 1) { func_80062DD0(0x69); func_8009A4B4(); return 0; } return 1; }

/* Walks the command words at D_800B8778: resets the list state, then for
   each run marked by bit 17 dispatches every entry by its type (0x5B, 0x60
   and 0x61-0x62 handled specially) until bit 16 ends it, then runs the
   finishing passes and sets the flags in D_800B8670. */
void func_80099B2C(void)
{
    int i;
    int j;
    int *p;
    int *q;
    int base;
    unsigned w;
    int type;
    unsigned char idx;
    int stop;
    int s0;
    int t;
    unsigned *bp;

    i = 0;
    j = 15;
    D_800B7F6C = &D_800BD32C[0];
    D_800B7D9C = &D_800BD32C[1];
    D_800B7D80 = &D_800BD32C[2];
    D_800B7D7C = &D_800BD32C[3];
    D_800B7E0C = &D_800BD32C[4];
    D_800B7FB4 = &D_800BD32C[5];
    D_800B7F2C = &D_800BD32C[6];
    D_800B859C = &D_800BD32C[7];
    D_800B83CC = 0;
    D_800B82F8 = 0;
    D_800B84C8 = 0;
    D_800B7DB8 = 0;
    D_800B8778 = (int)(D_800B71A8 + 0x64);
    D_800B7DE8 = (unsigned char *)(D_800B71A8 + 0x864);
    D_800B82EC = D_800B863C[3];

    p = (int *)D_800BD2CC;
    for (; j >= 0; j--)
        *p-- = 0;

    for (j = 0; j < 16; j++) {
        D_800BCD50[j] = 0;
        D_800BD310[j] = 0;
    }

    j = 3;
    q = (int *)D_800BC0EC;
    for (; j >= 0; j--)
        *q-- = 0;

    D_800B7EA8 = 0;

    for (;;) {
        bp = (unsigned *)D_800B8778;
        t = bp[i] >> 17 & 1;
        if (t == 1) {
            do {
                w = bp[i];
                type = (w >> 18) & 0x7F;
                idx = type;
                if ((idx & 0xFF) == 0x5B) {
                    idx = (unsigned char)D_800AFB9C[((int *)D_800B863C)[21]];
                    goto call; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
                } else if ((idx & 0xFF) == 0x60) {
                    stop = (w >> 16) & 1;
                } else if ((unsigned)(type - 0x61) < 2) {
                    D_800B7DB8 = 1;
                    stop = ((unsigned short *)&bp[i])[1] & 1;
                } else {
                call:
                    s0 = func_8009A004((((unsigned *)D_800B8778)[i] >> 18) & 0x1FF);
                    D_800B7EA8 = D_800B7EA8 + func_8009AC90((((unsigned *)D_800B8778)[i] >> 18) & 0x1FF);
                    func_80099ECC(((int *)D_800B7FBC)[idx & 0xFF], idx & 0xFF, s0);
                    stop = ((unsigned short *)&((unsigned *)D_800B8778)[i])[1] & 1;
                }
                if (stop == 1)
                    goto done;
                do { i++; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
                bp = (unsigned *)D_800B8778;
                t = bp[i] >> 17 & 1;
            } while (t == 1);
        }
        t = ((unsigned short *)&((unsigned *)D_800B8778)[i])[1] & 1;
        if (t == 1)
            goto done;
        i++;
    }
done:
    func_8009A4B4();
    func_8009AA80();
    func_8009AD20();
    func_8009AD60();
    func_8009ADEC();
    func_8009AEEC();

    if (((unsigned char *)D_800B863C)[1] == 0) {
        ((unsigned char *)D_800B8670)[0x201] |= 1;
    }
    if (((unsigned char *)D_800B863C)[1] == 1) {
        ((unsigned char *)D_800B8670)[0x201] |= 2;
    }
    if (func_8009D060(D_800B863C[3]) >= 0xB) {
        ((unsigned char *)D_800B8670)[0x201] |= 4;
    }
    *(int *)(D_800B71A8 + 0x8B0) = func_8009D060(D_800B863C[3]);
}

void func_80099ECC(int a0, int a1, int a2)
{
    int v;
    int s;
    int *p;
    unsigned char *q;
    unsigned char c;

    if ((unsigned char)(a1 - 0x37) < 0x13) {
        c = a1;
        if (c < 0x3C) {
            D_800BC0E4[0]++;
            *D_800B7D80 += a0;
        } else if (c < 0x41) {
            D_800BC0E8[0]++;
            *D_800B7D7C += a0;
        } else if (c < 0x47) {
            D_800BC0E0[0]++;
            *D_800B7D9C += a0;
        } else if (c == 0x47) {
            D_800BC0EC[0]++;
            *D_800B7E0C += a0;
        } else {
            return;
        }
    } else {
        D_800BD290[a2]++;
        p = &D_800BCD50[a2];
        v = *p;
        q = D_800B8020;
        s = v + a0;
        *p = s;
        if (q[a2] == 0x5B)
            *p = s + 0x61A8;
    }
}

/* Maps a character code (0x5E and 0x5F as 0x5D) to its index in the
   12-entry table at D_800B8020; 0 when absent. */
int func_8009A004(int c)
{
    int k;
    int i;

    c &= 0x7F;
    k = c;
    c = (unsigned)(c - 0x5E) < 2;
    if (c) {
        k = 0x5D;
    }
    i = 0;
    c = k;
    for (; i < 12; i++) {
        if (c == D_800B8020[i]) {
            return i;
        }
    }
    return 0;
}

void func_8009A058(int x, int y, int mode)
{
    struct LineF2Raw *p;
    int i;

    if ((unsigned)(x - 0x10) >= 0x81)
        return;
    if ((unsigned)(y - 0xB0) >= 0x101)
        return;

    i = 0;
    while (i < 2) {
        p = (struct LineF2Raw *)D_800B8370[D_800B7E14] + D_800B81FC;

        if (i == 0) {
            p->x0 = x - 4;
            p->y0 = y - 8;
            p->x1 = x + 4;
            p->y1 = y + 8;
        } else {
            p->x0 = x - 4;
            p->y0 = y + 8;
            p->x1 = x + 4;
            p->y1 = y - 8;
        }

        if (mode == 0 || mode == 0x7F) {
            p->r0 = 0xFF;
            p->g0 = 0;
            p->b0 = 0;
        } else if (mode == 0x80) {
            p->r0 = 0;
            p->g0 = 0;
            p->b0 = 0xFF;
        } else {
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0;
        }

        i++;
        addPrim(*(u32 **)(D_800B8008 + D_800B7E14 * 4 + 0x178), (LINE_F2 *)p);
        D_800B81FC++;
    }
}

/* Draws a 2x4 marker tile for every drawable command word at D_800B8778:
   words with bit 17 set form a run; types 0x60-0x62 draw nothing, any other
   type places a tile from the word's two position bytes (relative to the
   panel origin in D_800B7CA0) coloured by D_800B7DE8[n] (types 0x47-0x49
   always 1). Bit 16 ends the list. */
int func_8009A188(void)
{
    int cnt;
    int idx;
    int base_x;
    int base_y;
    unsigned w;
    int op;
    int c;
    int t;
    int stop;
    int x;
    int y;
    unsigned char *p;
    TILE *tile;
    int bp;

    cnt = 0;
    idx = 0;
    base_x = *(short *)(D_800B7CA0 + 8) - 0x28;
    base_y = *(short *)(D_800B7CA0 + 10) - 0x50;

    for (;;) {
        while (bp = D_800B8778, t = *(unsigned *)(idx * 4 + bp) >> 17 & 1, t == 1) {
            p = (unsigned char *)(idx * 4 + bp);
            w = *(unsigned *)p;
            op = (w >> 18) & 0x7F;

            if (op == 0x60) {
                t = (w >> 16) & 1;
                if (t == 1)
                    goto ret; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
                idx++;
                cnt++;
                continue;
            }
            if ((unsigned)(op - 0x61) < 2) {
                t = (w >> 16) & 1;
                if (t == 1)
                    goto ret;
                idx++;
                cnt++;
                continue;
            }
            x = (p[0] * 5 >> 4) + base_x;
            tile = D_800B8680[D_800B7E14] + D_800B83EC;
            y = ((unsigned)p[1] * 5 >> 3) + base_y;
            tile->x0 = x - 1;
            tile->y0 = y - 2;
            tile->w = 2;
            tile->h = 4;
            tile->tag.code &= 0xFD;

            c = D_800B7DE8[cnt];
            if ((unsigned)(op - 0x47) < 3)
                c = 1;

            if (c == 0 || c == 0x7F) {
                tile->tag.r0 = 0xFF;
                tile->tag.g0 = 0;
                tile->tag.b0 = 0;
            } else if (c == 0x80) {
                tile->tag.r0 = 0;
                tile->tag.g0 = 0;
                tile->tag.b0 = 0xFF;
            } else {
                tile->tag.r0 = 0xFF;
                tile->tag.g0 = 0xFF;
                tile->tag.b0 = 0;
            }

            addPrim(*(u32 **)(D_800B8008 + D_800B7E14 * 4 + 0x178), tile);
            stop = *(unsigned short *)(idx * 4 + D_800B8778 + 2) & 1;
            D_800B83EC = D_800B83EC + 1;
            if (stop == 1)
                goto ret;
            idx++;
            cnt++;
        }
        t = *(unsigned short *)(idx * 4 + D_800B8778 + 2) & 1;
        if (t == 1)
            goto ret;
        idx++;
    }
ret:
    return 0;
}

/* Adds a green-cyan line to the ordering table if both endpoints are inside the screen window. */
void func_8009A3D4(int x0, int y0, int x1, int y1) {
    LINE_F2 *p;
    if ((unsigned)(x0 - 0x10) <= 0x80 && (unsigned)(y0 - 0xB0) <= 0x100 &&
        (unsigned)(x1 - 0x10) <= 0x80 && (unsigned)(y1 - 0xB0) <= 0x100) {
        p = D_800B8370[D_800B7E14] + D_800B81FC;
        p->tag.r0 = 0;
        p->tag.g0 = 0xFF;
        p->tag.b0 = 0xFF;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y1;
        addPrim(*(P_TAG **)(D_800B7E14 * 4 + D_800B8008 + 0x178), p);
        D_800B81FC++;
    }
}

void func_8009A4B4(void) {
    int i, j;

    for (i = 0; i < 16; i++) {
        if (D_800BD290[i] > 0) {
            unsigned c = D_800B8020[i];
            if (c - 0x37 >= 0x13 && c < 0x60) {
                for (j = 0; j < 7; j++) {
                    int v = D_800BBFC0[j];
                    if (v == i) break;
                    if (v < 0) {
                        D_800BBFC0[j] = i;
                        break;
                    }
                }
            }
        }
    }
}

/* Marks the menu entries at D_800B8594 visible and draws them with
   func_8009A858 (mode <= 0) or func_8009A988 (mode > 0), then shows the
   help text for the mode. */
void func_8009A550(int mode)
{
    int i;
    int id;
    unsigned idx;
    int x, y;

    if (mode < 0)
        func_8009A4B4();

    if (mode == 0) {
        for (i = 8; i < 12; i++) {
            if (*(unsigned char *)(i * 0x2C + D_800B8594 + 2) == 0) {
                *(unsigned char *)(i * 0x2C + D_800B8594 + 2) = 1;
                *(short *)(i * 0x2C + D_800B8594 + 0x14) = 1;
            }
        }
    }

    for (i = 0; i < 7; i++) {
        id = D_800BBFC0[i];
        if (id < 0)
            break;
        if (*(unsigned char *)(i * 0x2C + D_800B8594 + 2) == 0) {
            *(unsigned char *)(i * 0x2C + D_800B8594 + 2) = 1;
            ((short *)(i * 0x2C + D_800B8594))[10] = 1;
            idx = *(unsigned char *)(D_800B8020 + id);
            if (idx >= 0x4B)
                ((int *)(i * 0x2C + D_800B8594))[10] = ((int *)D_800B7E64)[idx - 0x4B];
            else
                ((int *)(i * 0x2C + D_800B8594))[10] = ((int *)D_800B8388)[idx];
        }
        y = *(short *)(i * 0x2C + D_800B8594 + 4);
        x = *(short *)(i * 0x2C + D_800B8594 + 6) + 4;
        if (mode <= 0)
            func_8009A858(i, id, y, x);
        else
            func_8009A988(i, y, x);
    }

    if (mode <= 0) {
        for (i = 8; i < 12; i++) {
            if (D_800BC0E0[i - 8] > 0 || mode == 0) {
                if (*(unsigned char *)(i * 0x2C + D_800B8594 + 2) == 0) {
                    *(unsigned char *)(i * 0x2C + D_800B8594 + 2) = 1;
                    *(short *)(i * 0x2C + D_800B8594 + 0x14) = 1;
                }
                func_8009A858(i, i, *(short *)(i * 0x2C + D_800B8594 + 4), *(short *)(i * 0x2C + D_800B8594 + 6) + 4);
            }
        }
    } else {
        for (i = 7; i < 15; i++)
            func_8009A988(i, *(short *)(i * 0x2C + D_800B8594 + 4), *(short *)(i * 0x2C + D_800B8594 + 6) + 6);
    }

    if (mode > 0) {
        *(unsigned char *)(D_800B8594 + 0x136) = 1;
        *(unsigned char *)(D_800B8594 + 0x212) = 1;
        *(unsigned char *)(D_800B8594 + 0x23E) = 1;
        *(unsigned char *)(D_800B8594 + 0x26A) = 1;
        *(short *)(D_800B8594 + 0x148) = 1;
        *(short *)(D_800B8594 + 0x224) = 1;
        *(short *)(D_800B8594 + 0x250) = 1;
        *(short *)(D_800B8594 + 0x27C) = 1;
    }

    D_800B83AC = 0;
    D_800B80CC = 1;

    if (mode == 0) {
        if (D_800B7FA8 & 0x20)
            func_80080428((int)D_8001B178, 0xC8, 0x188);
    } else if (mode == 1) {
        func_80080428((int)D_8001B18C, 0xE0, 0x188);
    } else if (mode == 2) {
        if (D_800B7FA8 & 0x20)
            func_80080428((int)D_8001B178, 0xC8, 0x188);
    }
}

/* Draws a two-digit count after an 'x' at (x + 0x70, y): from D_800BD290[idx]
   for type < 7, else from D_800BC0E0[type - 8] (types 8..11), first setting
   that entry's shown flag. Declared int: it returns nothing. */
/* PROTO: declared int although it returns nothing */
int func_8009A858(int type, int idx, int x, int y)
{
    char *out;

    D_800B7BF8 = 0x78;
    D_800B7BF9 = 0x20;
    out = &D_800B7BF8;
    D_800B7BFA = 0x30;
    D_800B7BFB = 0x30;
    D_800B7BFC = 0;
    if (type < 7) {
        PUT_NUM2(D_800BD290, idx);
    } else {
        int i = type - 8;

        if ((unsigned)i >= 4)
            return;
        if (*((unsigned char *)D_800B8594 + i * 44 + 0x162) == 0) {
            *((unsigned char *)D_800B8594 + i * 44 + 0x162) = 1;
            *(short *)((char *)D_800B8594 + i * 44 + 0x174) = 1;
        }
        PUT_NUM2(D_800BC0E0, i);
    }
}

/* Draws the label for entry i at (x + 0x78, y). Returns nothing but is not
   void: with void a delay slot before the exit is filled. */
int func_8009A988(int i, int x, int y) {
    char buf[8];

    if (i < 7) {
        if (D_800BBFC0[i] >= 0) {
            func_80082FF4(D_800BCD50[D_800BBFC0[i]], buf, 8);
            D_800B80CC = 0;
            func_80080428((int)buf, x + 0x78, y);
        }
    } else if (i < 15) {
        if (i == 14) {
            D_800B83AC = 3;
        } else if ((unsigned)(i - 11) < 3) {
            D_800B83AC = 5;
        } else {
            D_800B83AC = 0;
        }
        D_800B80CC = 0;
        func_80082FF4(D_800BD310[i], buf, 8);
        func_80080428((int)buf, x + 0x78, y);
    }
}

/* Compacts the positive entries of D_800BCD50 into D_800BD310, then adds
   selected entries and three computed terms to the total at *D_800B859C. */
void func_8009AA80(void)
{
    int i;
    int v;
    int *src;
    int *dst;
    int x;
    int b;
    int q1;
    int q;
    int scale;
    int prod;
    char *p;

    i = 0;
    src = D_800BCD50;
    dst = D_800BD310;
    for (; i < 16; i++, src++) {
        v = *src;
        if (v > 0) {
            *dst = v;
            dst++;
        }
    }

    for (i = 0; i < 7; i++)
        *D_800B859C += D_800BD310[i];

    for (i = 8; i < 12; i++)
        *D_800B859C += D_800BD310[i];

    *D_800B7F6C =
        ((unsigned char *)D_800B82CC)[*(int *)(D_800B71A8 + 0x30)] * 1000;

    if (*(int *)(D_800B71A8 + 0x38) != -1)
        *D_800B7FB4 = -(*D_800B7F6C >> 2);
    else
        *D_800B7FB4 = 0;

    p = D_800B71A8;
    x = *(int *)(p + 0x54);
    b = *(int *)(p + 0x34);

    if (x < 0)
        x = 0x1000;
    else
        x = 0x1000 - x;

    x = x * 100 / 4096;
    q1 = x * ((int *)D_800B7FBC)[b];
    q = (q1 + 999) / 1000;
    scale = (*(int *)(D_800B71A8 + 0x20) + 1) * 10;
    prod = q * scale;
    *D_800B7F2C = -prod;

    *D_800B859C += *D_800B7F6C + *D_800B7FB4 + *D_800B7F2C;
}

int func_8009AC90(unsigned a) {
    int extra = 0;
    unsigned mode = (a & 0x180) >> 7;
    int v = a & 0x7F;
    int r;
    if (v == 0x5B) {
        mode = 3;
        extra = 0x12C;
        v = D_800AFB9C[*(int *)((char *)D_800B863C + 0x54)];
    }
    r = D_800B822C[v];
    if (mode == 1) {
        r = r * 3 / 2;
    } else if (mode == 2) {
        r = r * 2;
    } else if (mode == 3) {
        r = r * 5 / 2;
    }
    return r + extra;
}

void func_8009AD20(void) { int *p = D_800B863C; p[3] += D_800B7EA8; p[3] += D_800B8560[*(int *)(D_800B71A8 + 0x30)]; }

void func_8009AD60(void) {
    int want;
    int mode = *(int *)(D_800B71A8 + 0x30);

    D_800B84A8 = 0;
    switch (mode) {
    case 5:
        D_800B82F8 = D_800BD290[0];
        want = 1;
        break;
    case 2:
    case 8:
        want = 2;
        goto check; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 21:
        D_800B82F8 = D_800B83CC;
        want = 0;
        break;
    case 23:
        D_800B82F8 = D_800BD2A0[0];
        want = 2;
        break;
    default:
        return;
    }
check:
    if (D_800B82F8 == want) {
        D_800B84A8 = 1;
    }
}

/* Over the twelve slots of D_800BD290 with types 0x4B-0x5C: sums the counts
   (type 0x5B excepted) and sets D_800B8428[0] from D_800AFBF4 when the sum
   matches D_800AFBD0; a type 0x5B slot with count 1 sets D_800B842C[0] from
   D_800AFC18. */
void func_8009ADEC(void)
{
    unsigned char found = 0;
    int sum = 0;
    int i;
    int k;
    int idx;
    unsigned c;

    D_800B8428[0] = -1;
    D_800B842C[0] = -1;
    for (i = 0; i < 12; i++) {
        if (D_800BD290[i] > 0) {
            c = D_800B8020[i];
            if (c - 0x4B < 0x12) {
                if (c == 0x5B) {
                    if (D_800BD290[i] == 1)
                        found = 1;
                } else {
                    sum += D_800BD290[i];
                }
            }
        }
    }
    k = *(int *)(D_800B71A8 + 0x30);
    c = D_800AFBF4[k];
    if (c < 0x10 && sum == D_800AFBD0[k])
        D_800B8428[0] = c;
    idx = D_800B863C[21];
    if (found == 1)
        D_800B842C[0] = D_800AFC18[idx];
}

void func_8009AEEC(void) { if (!(*(int *)(D_800B71A8 + 0x4C) & 0x400)) func_8009AF30(); func_8009B1AC(); }

void func_8009AF30(void)
{
    int a3 = 0;
    int i = 0;
    int c;
    char *d;
    int k;

    D_800B8638 = -1;
    c = B(2);
    *(char *)(BP + c + 0x5C) = *(int *)(D_800B71A8 + 0x30);
    B(3) = D_800B84A8;
    d = BP + (c * 12 + 0xB4);
    for (; i < 12; i++)
        d[i] = D_800BD290[i];
    *(char *)(BP + c + 0x72) = D_800BC0E4[0];
    *(char *)(BP + c + 0x88) = D_800BC0E8[0];
    *(char *)(BP + c + 0x9E) = D_800BC0E0[0];
    W(8) = W(8) + D_800BD348[0];
    if (W(8) > 0x989676)
        W(8) = 0x989676;
    W((c * 4) + 0x1C0) = *(int *)(D_800B71A8 + 0x50) * 2;
    W(0x1BC) += *(int *)(D_800B71A8 + 0x50) * 2;
    if (D_800B7DB8 == 1)
        B(*(short *)(BP + 0x58) + 0x5A) = c;
    switch (c) {
    case 0: a3 = 2; break;
    case 2: a3 = 4; break;
    case 4: a3 = 6; break;
    case 7: a3 = 8; break;
    case 11: a3 = 0xC; break;
    case 12: a3 = 0xD; break;
    }
    if (a3 > 0) {
        B(a3 + 0x20) = 1;
        D_800B8638 = a3;
    }
    if (D_800B8428[0] >= 0) {
        int b;
        B(D_800B8428[0] + 0x10) = 1;
        k = D_800B8428[0];
        b = D_800AFC1B[k];
        B(b + 0x20) = 1;
        D_800B8638 = b;
    }
    if (D_800B84C8 == 1)
        W(0x54)++;
    k = D_800B842C[0];
    if (k >= 0)
        B(k + 0x10) = 1;
    B(2) = B(2) + 1;
    if (B(2) == 0x15)
        B(2) = 0x14;
    *(int *)(D_800B71A8 + 0x28) = B(2);
}

void func_8009B1AC(void)
{
    int idx;
    int i;
    int t;
    int off;
    int x;
    int *q;
    int *p;
    u8 *pa;
    u8 *pb;
    u8 *pc;
    short *ps;

    idx = *(int *)(D_800B71A8 + 0x30);
    ((u8 *)D_800B8670)[idx] |= 2;

    off = ((u8 *)D_800B863C)[0] * 0x84 + 0x24;
    q = (int *)((char *)D_800B8670 + off) + idx;

    t = *(int *)(D_800B71A8 + 0x50) * 2;
    if (t < *q || *q == 0)
        *q = t;

    i = 0;
    D_800B8670[0x6C] += t;
    p = D_800BD290;
    q = (int *)((char *)D_800B8670 + 0x1C8);
    for (; i < 12; i++)
        *q += *p++;

    i = 0;
    p = D_800BC0E0;
    for (; i < 4; i++)
        *q += *p++;

    if ((*(int *)(D_800B71A8 + 0x4C) & 0x400) == 0) {
        x = func_8009D060(D_800B863C[3]);
        if (D_800B8670[0x6D] < x)
            D_800B8670[0x6D] = x;

        i = 0;
        for (; i < 16; i++) {
            ps = (short *)&((char *)D_800B8670)[((u8 *)D_800B837C)[i] * 2 + 0x1D0];
            if (((u8 *)D_800B863C + i)[0x20] == 1 && *ps < -1)
                *ps = -1;
        }

        i = 0;
        pa = (u8 *)D_800B8670 + 0x1B8;
        pb = (u8 *)D_800B863C + 0x10;
        for (; i < 16; i++, pa++, pb++) {
            if (*pa == 1 || *pb == 1)
                *pa = 1;
        }

        i = 0;
        pc = (u8 *)D_800B8670 + 0x1B8;
        for (; i < 16; i++, pc++) {
            if (*pc != 1)
                break;
        }
        if (i == 16)
            ((u8 *)D_800B8670)[0x201] |= 8;
    }
}

void func_8009B408(void) {
    int n;
    if (*(int *)(D_800B71A8 + 0x54) < 0) {
        short *s = (short *)((char *)D_800B863C + 0x52);
        if (*s < 0x7FFF) *s = *s + 1;
        D_800B8670[0x1CC / 4] = D_800B8670[0x1CC / 4] + 1;
    }
    n = *(int *)(D_800B71A8 + 0x50) * 2;
    if (!(*(int *)(D_800B71A8 + 0x4C) & 0x400)) D_800B863C[0x1BC / 4] += n;
    D_800B8670[0x1B0 / 4] += n;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_8009CC18 untouched, in the same register. */
void func_8009B4C8(int pad) {
    func_8009CC18(pad);
}

void func_8009B4E8(void) { D_800B8084 = 0xC; D_800B7EB0 = 0x18; D_800B7EB4 = 0x38; D_800B8620 = 0; D_800B7D88 = 0; D_800B8100 = 0; D_800B86E8 = -1; func_8009B53C(); func_8009B850(); }

/* Initialises the 16 entries of the list at D_800B8594: copies each entry's start
 * rectangle to its second set, places the rows' vertical positions (or marks the ones
 * to drop), and fills in the last entry. */
void func_8009B53C(void)
{
    int i, v, n, c, off;
    int *q;
    E *p;

    i = 0;
    c = 3;
    off = 0;
    q = (int *)D_800BC0C0;
    n = 0x1E;
    for (; i < 0xF; off += 0x2C, i++, q++) {
        {
            E *p0 = (E *)(off + D_800B8594);
            unsigned short a = p0->s4, b = p0->s6, d = p0->s8, e = p0->sA;
            p0->c13 = 0;
            p0->s20 = a;
            p0->s22 = b;
            p0->s24 = d;
            p0->s26 = e;
        }
        if (i == 7) {
            E *p7 = EN(7);
            v = (unsigned short)p7->s8;
            p7->c2 = c;
            p7->s18 = -v - 0x12;
        } else if (i < 7 && (p = (E *)(off + D_800B8594))->s14 == -1) {
            v = (unsigned short)p->s8;
            p->c2 = c;
            p->s18 = -v - 0x12;
        } else if (i >= 11 || ((unsigned)(i - 8) < 4 && *q == 0)) {
            E *p3 = (E *)(off + D_800B8594);
            v = (unsigned short)p3->s8;
            p3->c2 = c;
            p3->s18 = -v - 0x12;
        } else {
            ((E *)(off + D_800B8594))->s1A_ = n;
            n += 0x1C;
        }
    }

    EN(15)->c2 = 0;
    EN(15)->c1 = 1;
    p = EN(15);
    p->s18 = 0x10;
    p->s4 = 0x10;
    p->s20 = 0x10;
    p->s1A_ = 0x118;
    p->s6 = 0x118;
    p->s22 = 0x118;
    p->s1C = 0xA0;
    p->s8 = 0xA0;
    p->s24 = 0xA0;
    p->s1E = 0x18;
    p->sA = 0x18;
    p->s26 = 0x18;
    p->c13 = 0;
    p->sC = 0;
    p->sE = 0;
    EN(15)->c10 = 4;
    EN(15)->c11 = 6;
    p = EN(15);
    p->s14 = 1;
    p->s16 = 0;
    off = D_800B863C[3];
    v = func_8009D060(off);
    EN(15)->w28 = ((int *)D_800B7D34)[v];
}

/* Initialises entries 0-15 of the D_800B8594 table: the first 14 get their
   rectangle copied to the second set, the last two are filled with constants. */
void func_8009B728(void)
{
    int i;
    E *e;
    int x;

    for (i = 0; i < 14; i++) {
        EN(i)->c2 = 3;
        e = EN(i);
        e->s20 = e->s4;
        e->s22 = e->s6;
        e->s24 = e->s8;
        e->s26 = e->sA;
        e->c13 = 0;
        e->s18 = -e->s8 - 0x12;
    }
    EN(14)->c2 = 3;
    EN(14)->c1 = 1;
    e = EN(14);
    e->s4 = 0x140;
    e->s20 = 0x140;
    e->s18 = 0x1E;
    e->s1A_ = 0x1E;
    e->s6 = 0x1E;
    e->s22 = 0x1E;
    e->s1C = 0xA0;
    e->s8 = 0xA0;
    e->s24 = 0xA0;
    e->s1E = 0x18;
    e->sA = 0x18;
    e->s26 = 0x18;
    e->sE = 3;
    e->c10 = 4;
    e->sC = 0;
    EN(14)->c11 = 6;
    e = EN(14);
    e->s14 = 1;
    e->s16 = 0;
    e->c13 = 0;
    x = ((int *)D_800B7C9C)[D_800B8428[0]];
    e = EN(14);
    e[1].c1 = 0;
    e->w28 = x;
    EN(15)->sE = 0;
    EN(15)->c13 = 0;
}

void func_8009B850(void) {
    char *p = D_800B7CA0;
    char *q;
    *(short *)p = 7;
    p[7] = 3;
    q = D_800B7CA0;
    *(short *)(q + 2) = 1;
    *(short *)(q + 0x14) = 0xF4;
    *(short *)(q + 0x16) = 0xDC;
    *(short *)(q + 0x18) = 0x78;
    *(short *)(q + 0x10) = 0;
    *(short *)(q + 0x1A) = 0xF0;
    *(short *)(q + 0x1C) = *(unsigned short *)(q + 8);
    *(short *)(q + 0x1E) = *(unsigned short *)(q + 0xA);
    *(short *)(q + 0x20) = *(unsigned short *)(q + 0xC);
    *(short *)(q + 0x22) = *(unsigned short *)(q + 0xE);
}

/* Sets up the two 0x24-byte records at D_800B7CA0 (type 7, state 3, the
   halfwords at 8..0xE copied from the first record) and their positions. */
void func_8009B8BC(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        {
            R7CA0 *r = (R7CA0 *)(i * 0x24 + (int)D_800B7CA0);
            r->s0 = 7;
            r->c7 = 3;
        }
        {
            R7CA0 *r = (R7CA0 *)(i * 0x24 + (int)D_800B7CA0);
            r->s2 = 1;
            r->s10 = 0;
            r->s1C = REC->s8;
            r->s1E = REC->sA;
            r->s20 = REC->sC;
            r->s22 = REC->sE;
        }
    }
    REC->s14 = 0xFA;
    REC->s16 = 0x112;
    REC->s18 = 0x64;
    REC->s1A = 0xC4;
    REC[1].s14 = 0x44;
    REC[1].s16 = 0xA8;
    REC[1].s18 = 0x64;
    REC[1].s1A = 0xC8;
}

/* Per-frame update of a selection screen driven by the state in D_800B7D88
 * (0 set-up, 1 choose, 2/3 show the chosen entry, 4/5 follow-up, 6 leave);
 * a pad press in D_800B8078 & 0x8F0 advances the state. */
void func_8009B970(void)
{
    unsigned char found;
    int s1;
    int s0;
    int id;
    int n;
    int i;
    int v; /* FAKE(pad): unused local; purpose unknown */
    TILE *t;

    found = 0;
    if (D_800B8620 == 1)
        func_8009B4E8();
    if (D_800B7D88 == 0) {
        D_800B8100 = 0x10;
        id = func_8009CCB8(D_800B863C[3]);
        func_80090A48(0, 0x140, 0xB4, 0x78);
        if (D_800B7CA0[7] == 0) {
            n = func_8009D060(id);
            func_8009CAEC(0xF4, 0xF0, n, 0x640);
            *(int *)(D_800B8594 + 0x2BC) = ((int *)D_800B7D34)[n];
        }
        for (i = 0; i < 15; i++) {
            if (EN(i)->c2 != 1) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            for (i = 0; i < 16; i++)
                EN(i)->c2 = 3;
        }
        func_80080C38(D_800B7CA0);
    }
    if (D_800B7D88 == 1) {
        D_800B8084 = 0xD;
        func_8009B728();
        func_8009B8BC();
        if (D_800B8428[0] >= 0) {
            D_800B7D88 = 2;
        } else if (D_800B8638 > 0) {
            D_800B8084 = 0xF;
            D_800B7D88 = 2;
        } else if (D_800B842C[0] < 0) {
            D_800B7D88 = 6;
        } else {
            D_800B7D88 = 3;
        }
    }
    if (D_800B7D88 == 2 || D_800B7D88 == 3) {
        if (D_800B7D88 == 2) {
            s1 = D_800B8428[0];
            *(int *)(D_800B8594 + 0x290) = ((int *)D_800B7C9C)[s1];
        }
        if (D_800B7D88 == 3) {
            s1 = D_800B842C[0];
            D_800B8084 = 0xD;
            if (s1 < 0)
                D_800B7D88 = 4;
            *(int *)(D_800B8594 + 0x290) = ((int *)D_800B7C9C)[s1];
        }
        D_800B8100 = 0x10;
        if (s1 >= 0) {
            if (D_800B7CA0[0x2B] == 0)
                func_8009C8C4(s1, 0x44, 0xAC, 0x3E80);
            func_80080C38(D_800B7CA0 + 0x24);
            *(unsigned char *)(D_800B8594 + 0x26A) = 3;
        } else {
            *(unsigned char *)(D_800B8594 + 0x26A) = 0;
        }
        if (D_800B7D88 == 2) {
            if (D_800B7CA0[7] == 0)
                func_8009C9D0();
            func_80080C38(D_800B7CA0);
            D_800B83AC = 5;
            D_800B80CC = 1;
            func_80080428((int)D_8001B198, 0x90, 0x50);
            func_80080428(((int *)D_800B8388)[(unsigned char)D_800B837C[D_800B8638]], 0xA0, 0x68);
            D_800B83AC = 0;
        }
        func_8009CCB8(D_800B863C[3]);
        func_80090A48(0, 0x140, 0xB4, 0x78);
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->x0 = (unsigned char)D_800B7FA8 + 0x60;
        t->y0 = 0x64;
        t->w = 2;
        t->h = 2;
        t->tag.r0 = 0xC4;
        t->tag.g0 = 0xC4;
        t->tag.b0 = 0xFF;
        t->tag.code &= ~2;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 0x7FF, t);
        D_800B83EC++;
    }
    if (D_800B7D88 == 4) {
        if (D_800B8428[0] < 0 && D_800B842C[0] < 0) {
            D_800B7D88 = 6;
        } else {
            func_8009C11C();
            D_800B7D88 = 5;
        }
    }
    s0 = 5;
    if (D_800B7D88 == s0)
        func_8009C440();
    D_800B83AC = 0;
    D_800B80CC = 1;
    if (D_800B7FA8 & 0x20)
        func_80080428((int)D_8001B178, 0xC8, 0x188);
    if (D_800B7D88 == s0)
        func_80098258(0);
    else
        func_80098258(8);
    if (D_800B7D88 == 6) {
        D_800B7EBC = 1;
        D_800B8100 = 0;
        D_800B8620 = 1;
    }
    if (D_800B8078 & 0x8F0) {
        D_800B7D88++;
        D_800B7D68 |= 2;
    }
}

/* Allocates two buffers of 32 textured quads (D_800B7E70) and fills in both:
   quad j takes a 32-pixel-wide cell of texture page 9 (64 high for the first
   16, 32 high for the rest, with the CLUT at x = 0x100 + 16 * n in row 483 or
   486) and a screen position in rows of five, five, six, then five, five,
   six. */
void func_8009BE7C(void)
{
    int i;
    int j;
    POLY_FT4 *p;
    int x0, y0;
    int k;

    for (i = 0; i < 2; i++)
        D_800B7E70[i] = (POLY_FT4 *)func_8006452C(0x500);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            p = &D_800B7E70[i][j];
            *(u32 *)p = 0x09000000;
            p->tpage = 9;
            *(u32 *)&p->tag.r0 = 0x2C808080;
            if (j < 16)
                p->clut = ((j * 16 + 0x100) >> 4) + 0x78C0;
            else
                p->clut = (((j - 16) * 16 + 0x100) >> 4) + 0x7980;
            x0 = (j << 5) & 0xFF;
            if (j < 16)
                y0 = (j >> 3) << 6;
            else
                y0 = ((j >> 3) + 2) << 5;
            if (j < 16) {
                SETUV(p, x0, y0, 0x1F, 0x3F);
            } else {
                SETUV(p, x0, y0, 0x1F, 0x1F);
            }
            if (j < 10) {
                SETBOX(p, (j % 5) * 40 + 0x74, (j / 5) * 112 + 0x78, 0x20, 0x40);
            } else if (j < 16) {
                SETBOX(p, (j - 11) * 40 + 0x74, 0x158, 0x20, 0x40);
            } else if (j < 26) {
                k = j - 16;
                SETBOX(p, (k % 5) * 40 + 0x74, (k / 5) * 112 + 0x58, 0x20, 0x20);
            } else {
                SETBOX(p, (j - 27) * 40 + 0x74, 0x138, 0x20, 0x20);
            }
        }
    }
}

void func_8009C11C(void) {
    int i;
    unsigned char *p;
    D_800B8100 = 1;
    if (D_800B8488 == 3 && D_800B8204 == 1) {
        D_800B7DF8 = (unsigned char *)D_800B8670 + 0x1B8;
    } else {
        D_800B7DF8 = (unsigned char *)D_800B863C + 0x10;
    }
    D_800B867C = D_800B8428[0];
    if (D_800B867C < 0) {
        D_800B867C = D_800B8428[1];
        if (D_800B867C < 0) {
            D_800B867C = 0;
            p = D_800B7DF8;
            for (i = 0; i < 16; i++, p++) {
                if (*p != 0) {
                    D_800B867C = i;
                    break;
                }
            }
        }
    }
    func_8009C2D8();
    func_8009C1E8();
}

/* Sets up menu entry 0 of the 0x2C-byte records at D_800B8594; when the
   current D_800B7DF8 slot is 1 it also takes its word from D_800B7C9C. */
void func_8009C1E8(void)
{
    *(char *)(D_800B8594 + 2) = 3;
    *(char *)(D_800B8594 + 1) = 2;
    {
        E *e = (E *)D_800B8594;
        e->s20 = e->s4 = -0xA2;
        e->s18 = 0x10;
        e->s22 = e->s6 = e->s1A_ = 0x1E;
        e->s24 = e->s8 = e->s1C = 0xA0;
        e->s26 = e->sA = e->s1E = 0x18;
        e->sE = 3;
        e->c10 = 4;
        e->sC = 0;
    }
    *(char *)(D_800B8594 + 0x11) = 6;
    *(char *)(D_800B8594 + 0x13) = 0;
    if (D_800B7DF8[D_800B867C] == 1) {
        int *q = (int *)(D_800B867C * 4 + (int)D_800B7C9C);
        E *e = (E *)D_800B8594;
        int w = *q;

        e->s14 = 1;
        e->s16 = 0;
        e->w28 = w;
    } else {
        ((E *)D_800B8594)->s14 = -1;
    }
    D_800B8100 = 1;
}

/* Fills the 0x24-byte records at D_800B7CA0: the first gets a fixed rectangle
   and keeps its old one in two copies, then 16 records of 34x80 are placed on a
   grid (ten in two rows of five, the rest in one row below). */
void func_8009C2D8(void)
{
    typedef struct { short f0; short f2; short f4; char f6; char f7; short s[14]; } Rec;
    int i;
    int type;
    int w;
    int h;
    int xb;
    int off;
    int a3, a2, a1, a0;
    int x, y;
    char *p;
    char *q;

    i = 0;
    type = 3;
    w = 0x22;
    h = 0x50;
    xb = -0x1B8;

    p = D_800B7CA0;
    *(short *)p = 7;
    p[7] = 3;

    q = D_800B7CA0;
    off = 0x48;
    a3 = *(unsigned short *)(q + 0x14);
    a2 = *(unsigned short *)(q + 0x16);
    a1 = *(unsigned short *)(q + 0x18);
    a0 = *(unsigned short *)(q + 0x1A);

    *(short *)(q + 2) = 1;
    *(short *)(q + 0x14) = 0x3C;
    *(short *)(q + 0x16) = 0xB0;
    *(short *)(q + 0x18) = 0x5C;
    *(short *)(q + 0x10) = 0;
    *(short *)(q + 0x1A) = 0xC8;
    *(short *)(q + 8) = a3;
    *(short *)(q + 0x1C) = a3;
    *(short *)(q + 0xA) = a2;
    *(short *)(q + 0x1E) = a2;
    *(short *)(q + 0xC) = a1;
    *(short *)(q + 0x20) = a1;
    *(short *)(q + 0xE) = a0;
    *(short *)(q + 0x22) = a0;

top:
    {
        {
            char *r = (char *)(off + (int)D_800B7CA0);
            *(r + 7) = type;
            ((Rec *)r)->f0 = type;
        }
        ((Rec *)(off + (int)D_800B7CA0))->f2 = 0;
        ((Rec *)(off + (int)D_800B7CA0))->s[4] = 0;

        if (i < 10) {
            int t;
            t = i / 5;
            x = 0x84 + (i - t * 5) * 40;
            y = 0x78 + t * 112;
        } else {
            x = xb + 0x84;
            y = 0x158;
        }

        xb += 0x28;
        i++;

        {
        char *s = (char *)(off + (int)D_800B7CA0);
        off += 0x24;

        *(short *)(s + 0x1C) = *(short *)(s + 8) = *(short *)(s + 0x14) = x;
        *(short *)(s + 0x1E) = *(short *)(s + 0xA) = *(short *)(s + 0x16) = y;
        *(short *)(s + 0x18) = w;
        *(short *)(s + 0xC) = w;
        *(short *)(s + 0x20) = w;
        *(short *)(s + 0x1A) = h;
        *(short *)(s + 0xE) = h;
        *(short *)(s + 0x22) = h;
        if (i < 16)
            goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
    }
}

/* Selection screen step: the direction bits of D_800B81E4 move the cursor
   D_800B867C within and between the rows 0-4, 5-9 and 10-15, then the
   entries are dimmed and the available ones queued for drawing. */
void func_8009C440(void)
{
    int changed;
    int i;
    POLY_FT4 *p;

    changed = 0;

    if (D_800B81E4 & 0x01000000) {
        D_800B7D68 |= 1;
        if (D_800B867C == 4) {
            D_800B867C = 0;
        } else if (D_800B867C == 9) {
            D_800B867C = 5;
        } else if (D_800B867C == 15) {
            D_800B867C = 10;
        } else {
            D_800B867C = D_800B867C + 1;
        }
        changed = 1;
    } else if (D_800B81E4 & 0x00800000) {
        D_800B7D68 |= 1;
        if (D_800B867C == 0) {
            D_800B867C = 4;
        } else if (D_800B867C == 5) {
            D_800B867C = 9;
        } else if (D_800B867C == 10) {
            D_800B867C = 15;
        } else {
            D_800B867C = D_800B867C - 1;
        }
        changed = 1;
    }

    if (D_800B81E4 & 0x00200000) {
        D_800B7D68 |= 1;
        if (D_800B867C < 5) {
            D_800B867C = D_800B867C + 11;
        } else if (D_800B867C < 10) {
            D_800B867C = D_800B867C - 5;
        } else if (D_800B867C == 10) {
            D_800B867C = 5;
        } else {
            D_800B867C = D_800B867C - 6;
        }
        changed = 1;
    } else if (D_800B81E4 & 0x00400000) {
        D_800B7D68 |= 1;
        if (D_800B867C < 5) {
            D_800B867C = D_800B867C + 5;
        } else if (D_800B867C < 10) {
            D_800B867C = D_800B867C + 6;
        } else if (D_800B867C == 10) {
            D_800B867C = 0;
        } else {
            D_800B867C = D_800B867C - 11;
        }
        changed = 1;
    }

    if (changed == 1) {
        if (D_800B7DF8[D_800B867C] == 1) {
            EN(0)->w28 = *(int *)(D_800B7C9C + D_800B867C * 4);
            EN(0)->s14 = 1;
            EN(0)->s16 = 0;
        } else {
            EN(0)->s14 = -1;
        }
    }

    {
        int k = D_800B867C + 2;
        if (((Rec7CA0 *)D_800B7CA0)[k].f7 == 0) {
            ((Rec7CA0 *)D_800B7CA0)[k].f4[1] = 0xFF;
        }
    }

    if (((Rec7CA0 *)D_800B7CA0)->f7 == 0) {
        if (D_800B7DF8[D_800B867C] == 1) {
            func_8009C8C4(D_800B867C, 0x3C, 0xB0, 0x3E80);
        }

        for (i = 0; i < 16; i++) {
            int k = i + 2;
            ((Rec7CA0 *)D_800B7CA0)[k].f4[0] >>= 1;
            ((Rec7CA0 *)D_800B7CA0)[k].f4[1] >>= 1;
            ((Rec7CA0 *)D_800B7CA0)[k].f4[2] >>= 1;

            if (D_800B7DF8[i] == 1) {
                ((Rec7CA0 *)D_800B7CA0)[k].f4[0] >>= 1;
                ((Rec7CA0 *)D_800B7CA0)[k].f4[1] >>= 1;
                ((Rec7CA0 *)D_800B7CA0)[k].f4[2] >>= 1;

                p = D_800B7E70[D_800B7E14] + i;
                if (i == D_800B867C) {
                    *(u32 *)((u8 *)p + 4) = 0x2C808080;
                } else {
                    *(u32 *)((u8 *)p + 4) = 0x2C303030;
                }
                addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);

                p = D_800B7E70[D_800B7E14] + (i + 16);
                if (i == D_800B867C) {
                    *(u32 *)((u8 *)p + 4) = 0x2C808080;
                } else {
                    *(u32 *)((u8 *)p + 4) = 0x2C303030;
                }
                addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);
            }
        }
    }

    for (i = 0; i < 0x12; i++) {
        if (i != 1) {
            func_80080C38(D_800B7CA0 + i * 0x24);
        }
    }

    func_8008154C();
}

/* Loads the GTE with a view from distance d along z, turned about y by an
   angle from D_800B802C, and the screen offset (x, y); calls func_800915A0
   with D_800B7F68[idx], then puts the offset back to (0xA0, 0xF0). */
void func_8009C8C4(int idx, int x, int y, int d)
{
    short r[4];
    int m[8];
    Unit70DCC u;

    u.a20 = 0;
    u.a24 = 0;
    u.a28 = -d;
    u.b30 = 0;
    u.b34 = 0;
    u.b38 = 0;
    u.c40 = 0;
    ((void (*)(S32 *))func_80093C60)((S32 *)&u);
    func_80093E8C((int *)&u, &u.a20);
    SetTransMatrix(&u);
    r[1] = func_80060B38(0x400 - ((D_800B802C << 4) & 0xFFF)) >> 6;
    r[2] = 0;
    r[0] = 0;
    RotMatrix(r, m);
    SetRotMatrix(&u);
    SetMulRotMatrix(m);
    SetGeomOffset(x, y);
    func_800A3DD4(0x180);
    func_800915A0(D_800B7F68[idx]);
    SetGeomOffset(0xA0, 0xF0);
}

void func_8009C9D0(void)
{
    int s2;
    int *p;
    int *q;
    S32 m;
    short rot[3];

    s2 = D_800B8638;
    if (D_800B86E8 != s2) {
        func_80090910(s2, s2);
        D_800B86E8 = s2;
    }

    p = D_800BD1F8;
    q = p - 8;

    p[0] = 0;
    D_800BD1FC[0] = -0xBB8;
    D_800BD200[0] = 0x1B58;
    D_800BD208[0] = 0;
    D_800BD20C[0] = 0;
    D_800BD210[0] = 0;

    ((void (*)(S32 *))func_80093C60)((S32 *)q);
    func_80093E8C(q, p);
    SetTransMatrix(q);

    rot[1] = (D_800B802C << 3) & 0xFFF;
    rot[2] = 0;
    rot[0] = 0;
    RotMatrix(rot, &m);

    SetRotMatrix(q);
    SetMulRotMatrix(&m);

    SetGeomOffset(0xFA, 0x140);
    func_800A3DD4(0x180);

    func_80091CA0(s2, s2, 0);
    func_80091CA0(s2 + 0x10, s2, 0);

    SetGeomOffset(0xA0, 0xF0);
}

/* Like func_8009C8C4: sets the GTE matrices for a model at depth d, rotated
   by D_800B7FA8, with the screen offset (x, y), passes entry idx of
   D_800B7FA4 to func_80091274 (and entry 21 after entry 20), then restores
   the offset. */
void func_8009CAEC(int x, int y, int idx, int d)
{
    short r[4];
    int m[8];
    Unit70DCC u;

    u.a20 = 0;
    u.a24 = 0;
    u.a28 = -d;
    u.b30 = 0;
    u.b34 = 0;
    u.b38 = 0;
    u.c40 = 0;
    ((void (*)(S32 *))func_80093C60)((S32 *)&u);
    func_80093E8C((int *)&u, &u.a20);
    SetTransMatrix(&u);
    r[1] = func_80060B38(0x400 - ((D_800B7FA8 << 4) & 0xFFF)) >> 5;
    r[2] = 0;
    r[0] = 0;
    RotMatrix(r, m);
    SetRotMatrix(&u);
    SetMulRotMatrix(m);
    SetGeomOffset(x, y);
    func_800A3DD4(0x180);
    func_80091274(D_800B7FA4[idx]);
    if (idx == 0x14)
        func_80091274(D_800B7FA4[21]);
    SetGeomOffset(0xA0, 0xF0);
}

void func_8009CC18(int pad) {
    int i, j;
    for (i = 0; i < 2; i++) {
        D_800B8508[i] = (POLY_F4 *)func_8006452C(0x60);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            SetPolyF4(D_800B8508[i] + j);
        }
    }
}

/* Draws the two gauge bars (blue at y 400, green at y 360), each a quad plus a
   4-pixel bevel quad, from the value v; D_800B82EC steps toward v by v/128 per
   call. Returns D_800B82EC. */
int func_8009CCB8(int v)
{
    int h;
    int k;
    int y;
    int ya, yb;
    POLY_F4 *p;

    if (D_800B82EC < v) {
        h = v / 128;
        if (h == 0)
            h = 1;
        v = D_800B82EC;
        D_800B82EC = v + h;
    } else {
        D_800B82EC = v;
    }
    if (v > 40000)
        v = 40000;

    p = D_800B8508[D_800B7E14];
    h = v * 172 / 40000 + 8;
    y = 400;
    setXY4(p, 0, y, h, y, 0, y + 8, h, y + 8);
    p->tag.r0 = 0; p->tag.g0 = 0; p->tag.b0 = 0x60;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);

    p = D_800B8508[D_800B7E14] + 1;
    ya = 400;
    if (h < 4)
        h = 4;
    setXY4(p, 0, ya, h, ya, 0, ya - 4, h - 4, ya - 4);
    p->tag.r0 = 0; p->tag.g0 = 0; p->tag.b0 = 0xA0;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);

    k = func_8009D060(v);
    if (k != 0)
        v -= D_800AFC2C[k - 1];
    h = v * 172 / (D_800AFC2C[k] - D_800AFC2C[k - 1]) + 8;

    y = 360;
    p = D_800B8508[D_800B7E14] + 2;
    setXY4(p, 0, y, h, y, 0, y + 8, h, y + 8);
    p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);

    p = D_800B8508[D_800B7E14] + 3;
    yb = 360;
    if (h < 4)
        h = 4;
    setXY4(p, 0, yb, h, yb, 0, yb - 4, h - 4, yb - 4);
    p->tag.r0 = 0; p->tag.g0 = 0x80; p->tag.b0 = 0;
    addPrim(((Disp8008 *)D_800B8008)->ot[D_800B7E14] + 2, p);
    return D_800B82EC;
}

int func_8009D060(int a) { int i; if (a == 0) return 0; for (i = 0; i < 20; i++) { if (a < D_800AFC2C[i]) return i; } return i; }

void func_8009D0A8(int a0, int *a1) {
    int a2;

    a0 += 1;
    if (a0 == 4 || a0 == 6 || a0 == 8 || a0 == 0x10) {
        if (D_800B84A8 == 1)
            a1[0] = 2;
        else
            a1[0] = 1;
    } else {
        a1[0] = 1;
    }
    if (a0 == 0xE)
        a1[0] = 2;

    a2 = D_800AFC7C[a0];

    if ((unsigned)(a0 - 0xF) < 3 && *(int *)(D_800B71A8 + 0x2C) == 1) {
        if (a0 == 0xF) a2 = 0x18;
        if (a0 == 0x10) a2 = 0x1B;
        if (a0 == 0x11) a2 = 0x1D;
    }

    a1[1] = a2;
    if (a0 == 0xE) {
        a1[2] = 0x17;
    } else if (a0 == 0x10 && a2 == 0x1B) {
        a1[2] = 0x15;
    } else if (a1[0] == 2) {
        a1[2] = a2 + 1;
    } else {
        a1[2] = a2;
    }

    a1[1] = a1[1] - 1;
    a1[2] = a1[2] - 1;
}

void func_8009D1C4(void) {
    RECT r;
    r.x = 0x1B0;
    r.y = 0x1E4;
    r.w = 0x10;
    r.h = 1;
    LoadImage(&r, D_800AFC98);
    DrawSync(0);
    D_800B800C = 0;
    D_800B86D0 = 0;
    D_800B8434 = 0;
    D_800B8084 = -1;
    D_800B8100 = 0;
}

/* Result screen step: computes a score from D_800B71A8 on the first frame,
   prints it and, after a 0x8F0 input in D_800B8078, picks the next state. */
void func_8009D22C(void)
{
    char buf[8];
    int a54;
    int s;
    int neg;
    int idx;
    int q;
    int m;

    if (D_800B8620 == 1) {
        D_800B8620 = 0;
        func_8009D1C4();
        a54 = ((Work71A8 *)D_800B71A8)->w[0x54 / 4];
        idx = ((Work71A8 *)D_800B71A8)->w[0x34 / 4];
        if (a54 < 0)
            D_800B7C00 = 0x1000;
        else
            D_800B7C00 = 0x1000 - a54;
        s = D_800B7C00 * 100;
        if (s < 0)
            s += 0xFFF;
        s >>= 12;
        q = (s * ((int *)D_800B7FBC)[idx] + 999) / 1000;
        m = (((Work71A8 *)D_800B71A8)->w[0x20 / 4] + 1) * 10;
        D_800B7C00 = s;
        neg = -(q * m);
        D_800B7C04 = neg;
        if (((Work71A8 *)D_800B71A8)->w[0x5C / 4] == 0)
            D_800B863C[2] += neg;
        if (D_800B863C[2] < 0)
            D_800B863C[2] = 0;
    }

    func_80098258(0);
    D_800B80CC = 1;
    if (D_800B800C < 0x100) {
        if (D_800B8434 == 0) {
            D_800B8434 = func_8008085C((int)D_800AFC94[0], 0x20, 0x50, D_800B86D0);
            if (D_800B7FA8 & 1)
                D_800B86D0++;
        } else {
            func_80080428((int)D_800AFC94[0], 0x20, 0x50);
        }
        func_80080428(((int *)D_800B8388)[((Work71A8 *)D_800B71A8)->w[0x34 / 4]], 0x78, 0x120);
        D_800B83AC = 5;
        func_80080428((int)D_8001B2E8, 0x78, 0x140);
        D_800B80CC = 0;
        func_80082FF4(D_800B7C04, buf, 7);
        func_80080428((int)buf, 0xDC, 0x140);
        D_800B83AC = 0;
        if (((Work71A8 *)D_800B71A8)->w[0x54 / 4] >= 0) {
            func_80082FF4(D_800B7C00, buf, 7);
            func_80080428((int)buf, 0xDC, 0x160);
            func_80080428((int)D_800B7928, 0x114, 0x160);
        }
        {
        int k = D_800B800C;
        D_800B80CC = 1;
        if (k == 0xFF) {
            if (D_800B8648 == 0)
                func_80080428((int)D_8001B2F8, 0xC8, 0x180);
            else if (D_800B7FA8 & 0x10)
                func_80080428((int)D_8001B304, 0xC8, 0x180);
        }
        }
        if ((D_800B8078 & 0x8F0) && *(volatile int *)&D_800B8648 == 1) { /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
            func_80062984(1, 0x54, 0x54);
            D_800B800C = 0x100;
        }
    }

    if (D_800B800C != 0xFF)
        D_800B800C++;
    if (D_800B800C == 0x104) {
        if (((Work71A8 *)D_800B71A8)->w[0x5C / 4] == 0) {
            func_8009B408();
            func_8007E0FC();
            D_800B7EBC = 3;
            D_800B8620 = 1;
        } else if (((Work71A8 *)D_800B71A8)->w[0x54 / 4] < 0) {
            short *h = (short *)((char *)D_800B863C + 0x52);
            if (*h < 0x7FFF)
                *h = *h + 1;
            D_800B7EBC = 1;
            D_800B8620 = 1;
            D_800B8670[0x1CC / 4]++;
        }
    }
}
