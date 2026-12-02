#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define O803C ((Obj803C *)D_800B803C)
#define SP(o) (*(int *)(0x1F800000 + (o)))
#define CUR ((Ctx *)D_800B8228)
#define P(i, j) (((int **)q->f[5])[i][j])
#define F(i) (((int *)q->f[5])[i])
#define SET(o, k) \
    q->f[5] = (int)(o); q->f[6] = k; q->f[7] = P(3, 6); q->f[8] = F(2); q->f[9] = P(3, 5); q->f[14] = P(4, 5); \
    q->f[10] = P(3, 2); q->f[15] = P(4, 2); q->f[11] = P(3, 3); q->f[12] = P(3, 4); q->f[13] = F(0); \
    q->f[16] = P(4, 3); q->f[17] = P(4, 4); q->f[18] = F(1); \
    SP(0x14) = q->f[5]; SP(0x18) = q->f[6]; SP(0x1C) = q->f[7]; SP(0x24) = q->f[9]; SP(0x28) = q->f[10]; \
    SP(0x20) = q->f[8]; SP(0x2C) = q->f[11]; SP(0x30) = q->f[12]; SP(0x34) = q->f[13]; SP(0x38) = q->f[14]; \
    SP(0x3C) = q->f[15]; SP(0x40) = q->f[16]; SP(0x44) = q->f[17]; SP(0x48) = q->f[18];
#define OT (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178))
#define DRAW(c) \
    if ((c) > 0) { \
        POLY_F4 *q = &D_800B7F44[D_800B7E14]; \
        u32 *ot = OT; \
        ((int *)q)[1] = (c) | 0x2A000000; \
        addPrim(ot, q); \
        addPrim(ot, (DR_MODE *)(D_800B7C74 + D_800B7E14 * 8)); \
    }
#define SAVE() \
    CUR->f[0] = SP(0x00); CUR->f[1] = SP(0x04); CUR->f[2] = SP(0x08); CUR->f[3] = SP(0x0C); \
    CUR->f[4] = SP(0x10); CUR->f[5] = SP(0x14); CUR->f[6] = SP(0x18); \
    CUR->f[8] = SP(0x20); CUR->f[9] = SP(0x24); CUR->f[10] = SP(0x28); CUR->f[11] = SP(0x2C); \
    CUR->f[12] = SP(0x30); CUR->f[13] = SP(0x34); CUR->f[14] = SP(0x38); CUR->f[15] = SP(0x3C); \
    CUR->f[16] = SP(0x40); CUR->f[17] = SP(0x44); CUR->f[18] = SP(0x48);
#define LOAD(q) \
    SP(0x00) = q->f[0]; SP(0x04) = q->f[1]; SP(0x08) = q->f[2]; SP(0x0C) = q->f[3]; \
    SP(0x10) = q->f[4]; SP(0x14) = q->f[5]; SP(0x18) = q->f[6]; SP(0x1C) = q->f[7]; \
    SP(0x20) = q->f[8]; SP(0x24) = q->f[9]; SP(0x28) = q->f[10]; SP(0x2C) = q->f[11]; \
    SP(0x30) = q->f[12]; SP(0x34) = q->f[13]; SP(0x38) = q->f[14]; SP(0x3C) = q->f[15]; \
    SP(0x40) = q->f[16]; SP(0x44) = q->f[17]; SP(0x48) = q->f[18];

void func_80069B54(int arg) {
    int record[4];

    record[0] = (int) func_8006804C(1, arg);
    record[1] = 1;
    func_800688B0(record);
}

int func_80069B8C(void) {
    RECT r;

    func_8006B6B0();
    func_8005F508();
    VSync(0);
    D_800B84E0 = 0;
    D_800B7D30 = 0;

    for (;;) {
        if (D_800B7D30 >= 2)
            goto set; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

        if (!(*(int *)(D_800B71A8 + 0x4C) & 0x1000)) {
            if (D_800B8078 & 0x800)
                goto set;
            goto skip;
        } else {
            if (D_800B8278 != 0x802F)
                goto skip;
        }

set:
        D_800B84BC = 1;
        D_800B7F8C = 2;

skip:
        if (D_800B84BC == 1)
            break;

        func_8005F508();
        func_80069CC4();
    }

    VSync(0);
    SetDispMask(0);

    r.y = 0;
    r.x = 0;
    r.h = 0x1E0;
    r.w = D_800B80D4;

    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(2);
    func_80062E20();
    func_80062F54();

    return D_800B7F8C;
}

/* Frame end: unless D_800B84D4 is set, steps the game and moves
 * D_800B8114/D_800B8120 by a rotated vector; then waits for VSync, puts the
 * display environment, passes each 0x6A8-byte view record with flag 2 to
 * func_800659DC, flips D_800B7E14, clears the records' ordering tables for
 * the new buffer and selects that buffer's primitive pools. */
void func_80069CC4(void)
{
    u8 *pp;
    u8 *q;
    Vec3S *v;
    int t;
    int z;
    int i;
    int k;
    int m;
    int *e;

    func_80063CA0();
    pp = 0;
    if (D_800B84D4 == 0) {
        func_80034968();
        func_80034EC8();

        {
        int f = *(int *)(D_800B71A8 + 0x4C);
        D_800B7F70 = D_800B7F70 + 1;
        if (f & 0x1000) {
            func_8006B3CC();
        }
        }

        SetRotMatrix((char *)D_800B803C + 0xD0);

        {
        z = 0x200 - (abs(D_800BC134[0] + 0x3A98000) >> 16);
        }
        if (z < 0x40) {
            z = 0x40;
        }

        v = (Vec3S *)0x1F800090;
        v->y = 0;
        v->x = 0;
        v->z = z << 3;
        ApplyRotMatrix(v, (int *)0x1F800080);

        D_800B8114 = (D_800B8114 - (*(int *)0x1F800080 >> 3)) % 0x8000;
        D_800B8120 = (D_800B8120 - (*(int *)0x1F800088 >> 3)) % 0x8000;

        D_800B84E0 = D_800B84E0 + 1;
        D_800B8230 = D_800B8230 + 1;
        D_800B7DE4 = D_800B7DE4 + 1;
    }

    D_800B7EE8 = D_800B7C98;
    if (D_800BC134[0] < -0x3A98000) {
        D_800B7C98 = 1;
    } else {
        D_800B7C98 = 0;
    }

    func_8006A290();
    DrawSync(0);
    /* FAKE(dead): pp is still 0 here, so this call never runs. */
    if (pp) {
        func_80065CFC(pp);
    }

    D_800B8770 = D_800B8770 + 1;
    D_800B8774 = GetRCnt(0xF2000001);
    D_800B7C8C = D_800B8420;

    VSync(2);
    D_800B8420 = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);
    PutDispEnv((DISPENV *)D_800B7FF8);

    if (D_800B7C98 != D_800B7EE8) {
        q = D_800B7EC0;
        pp = q + 0x6A8;

        if (D_800B7C98) {
            t = D_800AA880[(D_800B83B4 & 7) * 4];
            *(int *)(q + 0x75C) = t;
        } else {
            t = *(int *)(q + 0x6D4);
            *(int *)(q + 0x75C) = t;
        }
        *(int *)(q + 0x700) = t;

        SetDrawEnv(pp + 0xF8, pp + 0x40);
        SetDrawEnv(pp + 0x138, pp + 0x9C);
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

    for (i = D_800B852C - 1; i >= 0; i--) {
        e = (int *)D_800B7ECC[i];
        if (*(int *)((char *)e + 4) & 2) {
            func_800659DC(e);
        }
    }

    {
        int oldstate;
        int oldcount;

        oldstate = D_800B7E14;
        oldcount = D_800B82D4;
        D_800B82D4 = 0;
        D_800B7E14 = oldstate ^ 1;
        D_800B8360 = oldcount;
    }

    for (k = 0; k < 8; k++) {
        pp = D_800B7EC0 + k * 0x6A8;

        if (*(int *)(pp + 4) & 0x102) {
            ClearOTagR(*(void **)(pp + 0x178 + D_800B7E14 * 4), *(int *)(pp + 0xC));

            if (*(int *)(pp + 4) & 4) {
                for (z = 0, i = 0; z < 1; z++, i += 0x1C) {
                    if (*(int *)(i + *(int *)(pp + 0x180 + D_800B7E14 * 4)) == 1) {
                        ClearOTagR((u32 *)((char *)(i + *(int *)(pp + 0x180 + D_800B7E14 * 4)) + 0x10), 2);
                        *(int *)(i + *(int *)(pp + 0x180 + D_800B7E14 * 4)) = 0;
                    }
                }
            }

            if (*(int *)(pp + 4) & 8) {
                ClearOTagR((u32 *)(pp + 0x568 + D_800B7E14 * 4), 1);
            }

            *(int *)(*(int *)(pp + 0x3C) + 0) = *(int *)(*(int *)(pp + 0x3C) + 8);
            *(int *)(*(int *)(pp + 0x3C) + 4) = *(int *)(*(int *)(pp + 0x3C) + 12);

            if (*(int *)(pp + 4) & 0x100) {
                *(int *)(pp + 4) = *(int *)(pp + 4) & ~0x100;
            }
        }

        if (*(int *)(pp + 4) & 0x200) {
            int flags;
            u32 *p;
            int *elem;
            int *head;

            flags = *(int *)(pp + 4) & ~0x200;
            m = D_800B852C;
            *(int *)(pp + 4) = flags | 3;

            if (m > 0) {
                p = (u32 *)(m * 4 + (int)D_800B7ECC);
                do {
                    elem = (int *)p[-1];
                    *p = (u32)elem;
                    elem[2] = elem[2] + 1;
                    p--;
                    m--;
                } while (m > 0);
            }

            D_800B7ECC[0] = (u32)pp;
            head = (int *)D_800B7ECC[0];
            D_800B852C = D_800B852C + 1;
            head[2] = 0;
        }
    }

    D_800B85A8 = 0;
    D_800B8624 = 0;
    {
    int t = D_800B7E14;
    D_800B7FF8 = (int)(D_800BC250 + t * 24);
    D_800B843C = D_800B8578[t];
    D_800B8444 = D_800B8588[t];
    { POLY_FT3 **p9 = D_800B869C; *p9 = (POLY_FT3 *)D_800B7CB0[t]; }
    D_800B86B0 = D_800B7CC0[t];
    D_800B86AC = D_800B7CB8[t];
    D_800B86B8 = D_800B7CD0[t];
    }

    DrawSyncCallback((int)func_800644F4);
}

/* Per-frame scene pass: switches the scratchpad draw context between the
 * three views under D_800B7EC0 (saving and reloading the 19-word record at
 * D_800B8228 each time), draws a full-screen fade whose level comes from
 * D_800BC134 or D_800B84E0, then the overlay text and the input-sequence
 * counter D_800B8104. */
void func_8006A290(void) {
    Ctx *p; /* FAKE(pad): unused local; purpose unknown */
    Ctx *q;
    int v;
    int t;
    int *a; /* FAKE(pad): unused local; purpose unknown */
    int *b; /* FAKE(pad): unused local; purpose unknown */
    int *c;
    int *bc;

    if (O803C->f[0] & 0x400) {
        ((Obj803C *)D_800B8758)->f[0] |= 0x400;
        ((Obj803C *)D_800B8758)->f[1] = O803C->f[9];
        ((Obj803C *)D_800B8758)->f[2] = O803C->f[7] + 0x10000;
        ((Obj803C *)D_800B8758)->f[3] = O803C->f[11];
    } else {
        ((Obj803C *)D_800B8758)->f[0] &= ~0x400;
    }
    SAVE();
    {
        Ctx *np = *(Ctx **)(D_800B7EC0 + 0x6E4);
        D_800B8008 = (int)(D_800B7EC0 + 0x6A8);
        D_800B8228 = (int)np;
        LOAD(np);
    }
    ((void (*)(int))func_80024F64)(D_800B8008);
    SAVE();
    {
        Ctx *np = *(Ctx **)(D_800B7EC0 + 0x1434);
        D_800B8008 = (int)(D_800B7EC0 + 0x13F8);
        D_800B8228 = (int)np;
        LOAD(np);
    }
    SAVE();
    bc = D_800BC130;
    func_8001E954((void *)bc[1]);
    func_80020D08();
    LOAD(CUR);
    if (bc[1] < (int)0xFCD68000 ||
        ((((int *)D_800B71A8)[0x4C / 4] & 0x1000) && D_800B84E0 >= 0x9B7)) {
        if ((((int *)D_800B71A8)[0x4C / 4] & 0x1000) && D_800B84E0 >= 0x9B7) {
            v = (D_800B84E0 - 0x9B6) * 4;
            if (v >= 0x100) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            goto tail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        } else if ((D_800B83B4 & 0x400800) == 0x800) {
            v = abs(bc[1] + 0x3A98000);
            v = 0xFF - (v >> 14);
        tail:
            if (v > 0) {
                v = v + (((v << 8) + v) << 8);
                SetDrawTPage((DR_MODE *)((int)D_800B7C74 + D_800B7E14 * 8), 0, 1, 0x41);
                DRAW(v)
            }
        } else {
            v = abs(bc[1] + 0x3A98000);
            v = 0xFF - (v >> 15);
            if (!(D_800B83B4 & 0x400000) && D_800B7C98 != 0) {
                if (v < 0x25) {
                    v = 0x25;
                }
                if (D_800BC140[0] > 0x200) {
                    t = (D_800BC140[0] >> 2) - 0xC0;
                    if (t > 0) {
                        v += t;
                        if (v >= 0x100) {
                            v = 0xFF;
                        }
                    }
                }
            }
            v = v + (((v << 8) + v) << 8);
            DRAW(v)
        }
    }
    SAVE();
    {
        Ctx *np = *(Ctx **)(D_800B7EC0 + 0xD8C);
        D_800B8008 = (int)(D_800B7EC0 + 0xD50);
        D_800B8228 = (int)np;
        LOAD(np);
    }
    if (((int *)D_800B71A8)[0x4C / 4] & 0x1000) {
        func_8006B5FC();
    } else if (D_800B84E0 & 0xC) {
        SP(0x10) = 0xB;
        func_800622D0(D_800ACF48, 0xFC, 0x10);
    }
    if (D_800B8078 == 0x40) {
        D_800B8104 = D_800B8104 + 1;
    } else if ((D_800B8278 & ~0x4F) == 0) {
        if (D_800B8104 != 7 && (D_800B8278 & ~0x40)) {
            D_800B8104 = 8;
        }
    } else {
        D_800B8104 = 8;
    }
    if ((D_800B8278 & 0xF) == 0xF && D_800B8104 == 7) {
        if ((unsigned)(D_800B8580 - 1) < 4) {
            SP(0x10) = 0xC;
            {
                Ctx *q = CUR;
                SET(D_800B8110, 0);
            }
            func_800622D0(D_800B71CC, 0x108, 0xD8);
            func_800622D0(D_800ACF4C + D_800B8580 * 4, SP(0), 0xD8);
            {
                Ctx *q = CUR;
                SET(D_800B8110 + 2, 2);
            }
        }
    }
    SP(0x10) = 7;
    func_80067D98();
    func_800666A4();
}

void func_8006B3CC(void)
{
    int i;
    Ent8006B3CC *p;

    for (i = 0; i < D_800B8344; i++) {
        p = D_801F7EA0[i];
        if (p->flags & 0x100) {
            if (D_800B84E0 < p->field_1C) {
                int d = p->field_1C - D_800B84E0;

                if (p->field_14 != 0)
                    p->field_C = p->field_14 * (d + 1) * (d / 2);
                if (p->field_18 != 0)
                    p->field_10 = p->field_18 * (d + 1) * (d / 2);
                if (d & 1) {
                    p->field_C += p->field_14 * ((d + 1) / 2);
                    p->field_10 += p->field_18 * ((d + 1) / 2);
                }
            } else if (D_800B84E0 > p->field_1E) {
                int e = D_800B84E0 - p->field_1E;

                if (p->field_14 != 0)
                    p->field_C = -(p->field_14 * (e + 1)) * (e / 2);
                if (p->field_18 != 0)
                    p->field_10 = -(p->field_18 * (e + 1)) * (e / 2);
                if (e & 1) {
                    p->field_C -= p->field_14 * ((e + 1) / 2);
                    p->field_10 -= p->field_18 * ((e + 1) / 2);
                }
                if (p->flags & 0x80) {
                    p->field_C = ~p->field_C + 1;
                    p->field_10 = ~p->field_10 + 1;
                }
            } else {
                p->field_C = 0;
                p->field_10 = 0;
            }
        }
    }
}

/* Draws the text of each visible entry of D_801F7EA0 at its position, in the
   colour of its low three flag bits. */
void func_8006B5FC(void)
{
    int i;
    Ent8006B3CC *p;
    int x;
    int y;

    for (i = 0; i < D_800B8344; i++) {
        p = D_801F7EA0[i];
        x = (p->unk4 + p->field_C) >> 8;
        y = (p->unk8 + p->field_10) >> 8;
        if ((p->flags & 0x100) && (unsigned int)(x + 0x9F) < 0x1DF
            && (unsigned int)(y + 7) < 0xF7) {
            *(int *)0x1F800010 = p->flags & 7;
            func_800622D0((unsigned char *)(p + 1), x, y);
        }
    }
}
