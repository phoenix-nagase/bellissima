#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Runs the stage in D_800B7DB0 of a scripted sequence; most stages fall
   through to the next when done. Sets the start values of the object in
   D_800B803C and of the block at D_800BC130, spawns effects at random
   scratchpad points while D_800B7DE4 counts, then copies the position at
   s2 + 0x24 into the block and drives it with func_800330AC until
   D_800B7DE4 reaches 0x3A3 or the pad state is 0x802F.
   D_800BC130[5] and [6] are D_800BC144 and D_800BC148. */
void func_80031078(int *s2)
{
    typedef struct { int a[9]; } Blk9;
    typedef struct { int a[8]; } Blk8;
    short h[2];
    short h2[2];
    int i;
    int *p;
    int *q;

    switch (D_800B7DB0) {
    case 0:
        func_80062E20();
        for (i = 1; i < 64; i++) {
            if (D_800BC790[i][0] & 0x100) {
                D_800BC790[i][0] &= ~0x100;
            }
        }
        {
            Obj472CC *q = (Obj472CC *)D_800B7DF4;
            q->w[0x5C / 4] = 0x103;
            D_800B868C = 0;
            D_800B80C0 = 0;
            q->w[0xA4 / 4] = 0x104;
            D_800B7DB0++;
            q->w[0x48 / 4] |= 0x4000000;
            q->w[0x90 / 4] |= 0x4000000;
        }
    case 1:
        func_800352D0();
        D_800B7F70 = D_800B7FC4 + 0x5A;
        if (D_800B7F70 >= D_800B835C) {
            D_800B7F70 -= D_800B835C;
        }
        D_800BC130[0] = 0xFA39E000;
        D_800BC134[0] = 0xFFFE0000;
        D_800BC138[0] = 0x61A8000;
        D_800B7DB0++;
    case 2:
        func_80034968();
        D_800B7F70++;
        if (D_800B7DE4 < 0x78) {
            *(int *)0x1F800088 = 0;
            *(int *)0x1F800084 = 0;
            *(int *)0x1F800080 = 0;
            func_80027040((int *)0x1F800080, D_800BC130, s2 + 9, h);
            D_800BC148[0] = 0;
            D_800BC130[4] = h[0];
            D_800BC144[0] = h[1];
            func_80060080(D_800BC130 + 4, D_800BC130 + 25, (short *)(D_800BC130 + 43));
        }
        if (D_800B7DE4 >= 0x79) {
            func_800352D0();
            goto next; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
        return;
    case 3:
        D_800B803C[9] = 0xFA3F7800;
        D_800B803C[10] = 0xFFE0C000;
        D_800B803C[11] = 0x7B44000;
        D_800B803C[13] = 0x328;
        D_800B803C[14] = 0x7F8;
        D_800B803C[15] = -0x800;
        func_80060080((int *)&((PS *)D_800B803C)->f34, (int *)&((PS *)D_800B803C)->f88, (short *)&((PS *)D_800B803C)->fD0);
        ((PS *)D_800B803C)->fAC = ((PS *)D_800B803C)->f88;
        *(Blk8 *)&((PS *)D_800B803C)->fF0 = *(Blk8 *)&((PS *)D_800B803C)->fD0;
        ((PS *)D_800B803C)->f68 = ((PS *)D_800B803C)->f34;
        ((PS *)D_800B803C)->f54 = 0x3C000;
        func_8006022C((int)&((PS *)D_800B803C)->fF0, &((PS *)D_800B803C)->f58, ((PS *)D_800B803C)->f54);
        D_800BC130[0] = 0xFA444000;
        D_800BC134[0] = 0xFEC78000;
        D_800BC138[0] = 0x7524000;
        D_800BC130[4] = -0x32A;
        D_800BC144[0] = 0;
        D_800BC148[0] = 0x100;
        func_80060080(D_800BC130 + 4, D_800BC130 + 25, (short *)(D_800BC130 + 43));
        *(Blk9 *)(D_800BC130 + 34) = *(Blk9 *)(D_800BC130 + 25);
        *(Blk8 *)D_800BC1FC = *(Blk8 *)(D_800BC1FC - 8);
        D_800BC160[0] = 0x25800;
        func_8006022C((int)D_800BC1FC, D_800BC1FC - 38, 0x25800);
        D_800B7DE4 = 0;
        D_800B7DB0++;
    case 4:
        D_800B803C[15] += 0x10;
        func_80060080(D_800B803C + 13, D_800B803C + 34, (short *)(D_800B803C + 52));
        func_80060690(D_800B803C + 9);
        func_800606C4(D_800BC130);
        if (D_800B8230 % 3 == 0) {
            {
                int t, u;
                *(int *)0x1F800080 = -(((rand() / 16) % 2048 + 0xB3FC) << 11);
                t = -(((rand() / 64) % 512 + 0x3E8) << 11);
                *(int *)0x1F800084 = t;
                u = ((rand() / 16) % 2048 + 0xF0D8) << 11;
                *(int *)0x1F800088 = u;
            }
            func_800327F4((int *)0x1F800080, 0x12C, 0x80, 0x20);
        }
        if (D_800B7DE4 == 0x78) {
            func_80062984(0x25, 0x40, 0x40);
        }
        if (D_800B8230 % 9 == 0) {
            {
                int t, u;
                *(int *)0x1F800080 = -(((rand() / 16) % 2048 + 0xB3FC) << 11);
                t = -(((rand() / 64) % 512 + 0x3E8) << 11);
                *(int *)0x1F800084 = t;
                u = ((rand() / 16) % 2048 + 0xF0D8) << 11;
                *(int *)0x1F800088 = u;
            }
            func_800327F4((int *)0x1F800080, 0x190, 0x60, 2);
            if (D_800B8230 % 27 == 0) {
                func_80062984(0x26, 0x40, 0x40);
            } else if ((D_800B8230 + 9) % 27 == 0) {
                func_80062984(0x2C, 0x40, 0x40);
            } else {
                func_80062984(0x2D, 0x40, 0x40);
            }
        }
        func_8003203C();
        if (D_800B7DE4 >= 0x8D) {
            goto next;
        }
        return;
    case 5:
        D_800B803C[10] = 0xFBEC4000;
        D_800B803C[9] = 0;
        D_800B803C[11] = 0;
        D_800B803C[13] = 0;
        D_800B803C[14] = -0x136;
        D_800B803C[15] = 0;
        func_80060080((int *)&((PS *)D_800B803C)->f34, (int *)&((PS *)D_800B803C)->f88, (short *)&((PS *)D_800B803C)->fD0);
        ((PS *)D_800B803C)->fAC = ((PS *)D_800B803C)->f88;
        *(Blk8 *)&((PS *)D_800B803C)->fF0 = *(Blk8 *)&((PS *)D_800B803C)->fD0;
        ((PS *)D_800B803C)->f68 = ((PS *)D_800B803C)->f34;
        ((PS *)D_800B803C)->f54 = 0x18000;
        func_8006022C((int)&((PS *)D_800B803C)->fF0, &((PS *)D_800B803C)->f58, ((PS *)D_800B803C)->f54);
        p = D_800BC164;
        q = p - 9;
        p[0] = s2[9];
        D_800BC168[0] = s2[10];
        D_800B868C = 0;
        D_800B80C0 = 0;
        D_800B7938 = 0x3E8;
        D_800BC16C[0] = s2[11];
        D_800B86F0 = 0x2000;
        D_800B8474 = 0x3E8 - (s2[10] >> 11);
        D_800BC148[0] = 0;
        D_800BC144[0] = 0;
        *q = 0;
        func_80027040(q, p - 13, s2 + 9, h2);
        D_800BC130[6] = 0;
        *q = h2[0];
        D_800BC130[5] = h2[1];
        func_80060080(q, p + 12, (short *)(p + 30));
        D_800B7DE4 = 0;
        D_800B7DB0++;
    case 6:
        if (D_800B7DE4 < 0x70) {
            D_800B86F0 -= 0x40;
            D_800B7938 -= 0x10;
            D_800B8474 = D_800B7938 - (s2[10] >> 11);
            func_800330AC((int)D_800BC130, (int)(s2 + 9));
            return;
        }
        if (D_800B7938 >= 0xC8) {
            if (D_800B86F0 >= 0x400) {
                goto stop;
            }
        } else {
            D_800B7938 += 8;
            D_800B8474 = D_800B7938 - (s2[10] >> 11);
        }
        if (D_800B86F0 < 0x400) {
            D_800B86F0 += 0x20;
        }
        func_800330AC((int)D_800BC130, (int)(s2 + 9));
        return;
    stop:
        func_800330AC((int)D_800BC130, 0);
    next:
        D_800B7DE4 = 0;
        D_800B7DB0++;
        return;
    case 7:
        func_800330AC((int)D_800BC130, 0);
        if (D_800B7DE4 >= 0x3A3 || D_800B8278 == 0x802F) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
        }
        return;
    }
}

void func_80031AD8(void) {
    int i;
    int off;
    int *p;
    u32 flags;
    struct E3F24 *node;

    for (i = 0, off = 0; i < 0x40; i++, off += 0xA8) {
        p = (int *)(off + D_800B8564);
        flags = *p;
        if (flags & 0x100) {
            node = (struct E3F24 *)p;
            if (!(flags & 0x40000000)) {
                node->x += node->vx;
                node->y += node->vy;
                node->z += node->vz;
                if (!(node->flags & 0x20000000)) {
                    node->vy += 0x744;
                }
                if ((node->flags & 0x0F000000) == 0x03000000) {
                    int *q = &node->x;
                    if (func_800266B4(0, q, 1) == 1) {
                        func_800327F4(q, 0xA, 0x80, 3);
                        node->flags = 0;
                        goto after; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
                    }
                }
                if (node->y >= 0) {
                    node->flags = 0;
                }
            }
after:
            if (!(node->flags & 0x10000000)) {
                node->angle1 += 0x20 + ((i & 3) << 5);
                if (node->angle1 >= 0x1000) {
                    node->angle1 &= 0xFFF;
                }
                if (i & 1) {
                    node->angle2 += 0x40;
                }
                if (node->angle2 >= 0x1000) {
                    node->angle2 &= 0xFFF;
                }
            }
            node->unk4 -= node->unk8;
            if (node->unk4 <= 0) {
                node->flags = 0;
            }
        }
    }
}

/* Spawns a particle in the first free 0xA8-byte slot of D_800B8564 at pos
   (logging the call to D_800B7F60 while D_800B7EA4 is set), with a random
   angle, a velocity from angles a1/a2 and a size from bits 8-15 of flags;
   returns the slot, or 0 when the table is full. */
int func_80031C9C(int *pos, int a1, int a2, unsigned int flags)
{
    int i;
    int r;
    int d;
    int m;
    int val;
    int cc;
    Prim31C9C_ *p;
    Rec31C9C_ *rec;
    Vtx31C9C_ *g;
    Prim31C9C_ *q;

    i = 0;
    for (i = 0; i < D_800B8124; i++) {
        if ((*(u32 *)((char *)D_800B8564 + i * 0xA8) & 0x100) == 0)
            break;
    }
    if (i == 0x40)
        return 0;

    if (D_800B7EA4 != 0) {
        if (D_800B85AC < 0x30) {
            rec = (Rec31C9C_ *)((char *)D_800B7F60 + D_800B85AC * 0x18);
            rec->f00 = 5;
            rec->f04 = pos[0];
            rec->f08 = pos[1];
            rec->f0C = pos[2];
            *(short *)((char *)rec + 0x10) = a1;
            *(short *)((char *)rec + 0x12) = a2;
            *(int *)((char *)rec + 0x14) = flags;
            D_800B85AC = D_800B85AC + 1;
        }
    }

    p = (Prim31C9C_ *)((char *)D_800B8564 + i * 0xA8);

    p->f00 = (flags & 0xFFF00000) | 0x500;
    p->f04 = flags & 0xFF;
    p->f08 = 1;
    *(V16 *)&p->f10 = *(V16 *)pos;

    r = rand();
    d = r / 8;
    m = d % 4096;
    val = m - 0x800;
    p->f64 = val;
    p->f62 = val;
    p->f60 = val;

    if ((flags & 0x0F000000) == 0) {
        p->f00 = p->f00 | 0x40000000;
    }

    if (!(p->f00 & 0x40000000)) {
        g = (Vtx31C9C_ *)0x1F800090;
        g->a = a1;
        g->b = p->f62;
        g->c = 0;

        RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
        SetRotMatrix((void *)0x1F800098);
        *(int *)0x1F8000B4 = 0;
        *(int *)0x1F8000B0 = 0;
        *(int *)0x1F8000AC = 0;
        SetTransMatrix((void *)0x1F800098);

        g->b = 0;
        g->a = 0;
        g->c = a2;
        RotTrans((short *)0x1F800090, (int *)0x1F800080, (int *)0x1F8000D8);

        *(int *)((char *)p + 0x20) = *(int *)0x1F800080 << 11;
        *(int *)((char *)p + 0x24) = *(int *)0x1F800084 << 11;
        *(int *)((char *)p + 0x28) = *(int *)0x1F800088 << 11;
    } else {
        p->f28 = 0;
        p->f24 = 0;
        p->f20 = 0;
    }

    if ((flags & 0x0F000000) == 0x03000000) {
        p->f80 = 0x20DDDDDD;
        p->f6C = 0x20DDDDDD;
        p->fA0 = 0x68DDDDDD;
        p->f94 = 0x68DDDDDD;
    } else {
        cc = 0x111111;
        if (D_800B83B4 & 0x800)
            cc = 0x444444;
        p->f80 = cc | 0x20000000;
        p->f6C = cc | 0x20000000;
        p->fA0 = cc | 0x68000000;
        p->f94 = cc | 0x68000000;
    }

    q = p;
    i = ((int)flags >> 8) & 0xFF;
    q->f34 = q->f38 = i * 2;
    q->f40 = -i;
    q->f3C = q->f44 = -i;
    q->f5A = 0;
    q->f52 = 0;
    q->f4A = 0;
    q->f48 = 0;
    q->f42 = 0;
    q->f3A = 0;
    q->f32 = 0;
    q->f30 = 0;
    q->f4C = q->f34 * 4;
    q->f50 = q->f38 * 4;
    q->f58 = q->f40 * 4;
    q->f54 = q->f5C = q->f3C * 4;
    return (int)p;
}

/* Steps the 32 0xCC-byte records at D_800B85D0: advances the timer, clears
   expired records, decays f24, and for type 1 grows and refills the corner
   offsets in s88 from f34. */
void func_8003203C(void)
{
    int i;
    int off;
    int neg;
    Entry8003203C *q;
    Entry8003203C *p;

    for (i = 0, off = 0; i < 0x20; i++, off += 0xCC) {
        q = (Entry8003203C *)(off + (u32)D_800B85D0);
        if ((q->flags & 0x100) == 0)
            continue;
        p = q;

        p->f14 += p->f1C;
        if (p->f18 != 0 && p->f14 >= p->f18) {
            p->flags = 0;
            continue;
        }

        if (p->f28 != 0) {
            p->f24 -= p->f28;
            if (p->f24 < 0)
                p->f24 = 0;
        }

        if ((p->flags & 0xF) != 1)
            continue;

        neg = -0x8000;
        if (p->f30 & 0x100) {
            p->f04 += 0x2000;
            p->f08 += neg;
            p->f0C += 0x2000;
        }

        if (p->f30 & 0x200) {
            p->f34 += p->f10;
        }

        if (p->f30 & 0x400) {
            int s, t, co; short a, na, b, nb, e, ne, g, ng;

            s = rcos(p->f14 << 4) * p->f34;
            t = rsin(p->f14 << 4);

            a = s >> 20;
            na = -a;
            b = s >> 18;
            co = t * p->f34;
            p->s88[5] = na;
            p->s88[0] = na;
            p->s88[9] = a;
            p->s88[12] = a;
            nb = -b;
            p->s88[21] = nb;
            p->s88[16] = nb;
            p->s88[25] = b;
            p->s88[28] = b;

            e = co >> 20;
            ne = -e;
            g = co >> 18;
            ng = -g;
            p->s88[8] = ne;
            p->s88[1] = ne;
            p->s88[4] = e;
            p->s88[13] = e;
            p->s88[24] = ng;
            p->s88[17] = ng;
            p->s88[20] = g;
            p->s88[29] = g;
        } else if (p->f30 & 0x200) {
            short a, b, c, d;

            a = -(p->f34 >> 8);
            b = (unsigned)p->f34 >> 8;
            c = (unsigned)p->f34 >> 6;
            d = -(p->f34 >> 6);

            p->s88[5] = a;
            p->s88[1] = a;
            p->s88[8] = a;
            p->s88[0] = a;
            p->s88[13] = b;
            p->s88[9] = b;
            p->s88[12] = b;
            p->s88[4] = b;
            p->s88[29] = c;
            p->s88[25] = c;
            p->s88[28] = c;
            p->s88[20] = c;
            p->s88[21] = d;
            p->s88[17] = d;
            p->s88[24] = d;
            p->s88[16] = d;
        }
    }
}

/* Initialises the record p for variant n: fixed words, the entry n of the
   48-byte table D_800AAA50, and two 0x28-byte packet entries whose four
   coordinate words depend on n (0, 1, or 2 and above). */
void func_80032290(char *p, int n)
{
    int i;

    *(int *)(p + 0x2C) = 2;
    *(int *)(p + 0x18) = 0x200;
    *(int *)(p + 0x1C) = 0x100;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x14) = 0;
    *(char **)(p + 0xC8) = D_800AAA50 + n * 48;
    for (i = 0; i < 2; i++) {
        char *q = p + i * 0x28;

        *(int *)(q + 0x38) = 0x9000000;
        *(int *)(q + 0x3C) = 0x2E808080;
        if (n >= 2) {
            *(int *)(q + 0x40) = 0xB20088;
            *(int *)(q + 0x48) = 0xB200B7;
            *(int *)(q + 0x50) = 0xF10088;
            *(int *)(q + 0x58) = 0xF100B7;
        } else if (n != 0) {
            *(int *)(q + 0x40) = 0xB200E1;
            *(int *)(q + 0x48) = 0xB20130;
            *(int *)(q + 0x50) = 0xF100E1;
            *(int *)(q + 0x58) = 0xF10130;
        } else {
            *(int *)(q + 0x40) = 0xB2000F;
            *(int *)(q + 0x48) = 0xB2005E;
            *(int *)(q + 0x50) = 0xF1000F;
            *(int *)(q + 0x58) = 0xF1005E;
        }
    }
}

/* Starts an effect in the first free one of the 32 0xCC-byte slots at
   D_800B85D0 (flag 0x100 clear) at position v, size a, duration b and flags c,
   logging it to D_800B7F60 when D_800B7EA4 is set; returns the slot or 0. */
void *func_80032394(int *v, int a, int b, int c)
{
    int i;
    Eff32394 *p;
    Eff32394 *t0;
    Rec24 *q;
    int n;
    int d;

    i = 0;
    p = (Eff32394 *)D_800B85D0;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    if (D_800B7EA4 != 0) {
        n = D_800B85AC;
        if (n < 0x30) {
            q = D_800B7F60 + n;
            q->w0 = 1;
            q->x = v[0];
            q->y = v[1];
            q->z = v[2];
            q->a = a;
            q->b = b;
            *(int *)&q->c = c;
            D_800B85AC = n + 1;
        }
    }

    if (b <= 0)
        b = 1;

    t0 = (Eff32394 *)D_800B85D0 + i;
    t0->flags = 0x10000501;
    *(Four32394 *)&t0->v0 = *(Four32394 *)v;

    d = a * 0x40 / 100;

    t0->f2C = 1;
    t0->f14 = 0;
    t0->f18 = 0x100;
    t0->f1C = b;

    t0->v[0].vz = t0->v[1].vz = t0->v[2].vz = t0->v[3].vz = 0;

    t0->v[0].vx = t0->v[2].vx = -d;
    t0->v[1].vx = t0->v[3].vx = d;
    t0->v[0].vy = t0->v[1].vy = -d;
    t0->v[2].vy = t0->v[3].vy = d;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = 0;
    }

    if ((c & 0xF) == 1)
        t0->cb = D_800AAAE0;
    else
        t0->cb = D_800AAB20;

    t0->f20 = 0x2E000000;
    t0->f24 = 0x8000;
    t0->f30 = c;
    t0->f28 = 0x8000 / (t0->f18 / t0->f1C + 1);

    if (c & 0x600) {
        t0->f34 = d << 8;
        if (c & 0x200)
            t0->v3 = (d << 9) / (t0->f18 / t0->f1C + 1);
    }

    return t0;
}

/* Starts an effect in the first free one of the 32 0xCC-byte slots at
   D_800B85D0 at position v with size a: a single textured quad whose 45x45
   texture rectangle (written to D_800B8780) starts at the two shorts at
   0x2A4 of the D_800B803C block; returns the slot or 0. b is only clamped,
   as in func_80032394, and not used. */
int func_80032608(int *v, int a, int b)
{
    int i;
    Eff32394 *p;
    Eff32394 *t0;
    Eff32394 *base;
    int d;

    base = (Eff32394 *)D_800B85D0;
    i = 0;
    p = base;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    /* FAKE(dead): dead, but keeps b live to here, which is what puts v and a in t1/t2 */
    if (b <= 0)
        b = 1;

    t0 = base + i;
    t0->flags = 0x503;
    *(Four32394 *)&t0->v0 = *(Four32394 *)v;
    t0->f2C = 1;
    t0->f14 = 0;
    t0->f18 = 0;
    t0->f1C = 0;

    D_800B8780[0].clut = 0x7A84;
    D_800B8780[0].tpage = 0x1B;
    D_800B8780[0].u0 = *(u16 *)((char *)D_800B803C + 0x2A4);
    D_800B8780[0].v0 = *(u16 *)((char *)D_800B803C + 0x2A6);
    D_800B8780[0].u1 = *(u16 *)((char *)D_800B803C + 0x2A4) + 0x2D;
    D_800B8780[0].v1 = *(u16 *)((char *)D_800B803C + 0x2A6);
    D_800B8780[0].u2 = *(u16 *)((char *)D_800B803C + 0x2A4);
    D_800B8780[0].v2 = *(u16 *)((char *)D_800B803C + 0x2A6) + 0x2D;
    D_800B8780[0].u3 = *(u16 *)((char *)D_800B803C + 0x2A4) + 0x2D;
    D_800B8780[0].v3 = *(u16 *)((char *)D_800B803C + 0x2A6) + 0x2D;
    t0->cb = (int *)D_800B8780;

    d = a * 0x40 / 100;

    t0->v[2].vy = t0->v[3].vy = 0;
    t0->v[0].vx = t0->v[2].vx = -d;
    t0->v[1].vx = t0->v[3].vx = d;
    t0->v[0].vy = t0->v[1].vy = 0;
    t0->v[0].vz = t0->v[1].vz = d;
    t0->v[2].vz = t0->v[3].vz = -d;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = t0->v[i].vz * 4;
    }

    t0->f20 = 0x2E808080;
    t0->f28 = 0;
    return (int)t0;
}

/* Starts a particle in the first free one of the 32 0xCC-byte slots at
   D_800B85D0 at position v, size a, duration b and kind c (which picks the
   animation table and frame count), logging it to D_800B7F60 when D_800B7EA4
   is set; returns the slot or 0. */
void *func_800327F4(int *v, int a, int b, int c)
{
    int i;
    Eff32394 *p;
    Eff32394 *t0;
    Rec24 *q;
    int n;
    int d;
    int e;

    i = 0;
    p = (Eff32394 *)D_800B85D0;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    if (D_800B7EA4 != 0) {
        n = D_800B85AC;
        if (n < 0x30) {
            q = D_800B7F60 + n;
            q->w0 = 2;
            q->x = v[0];
            q->y = v[1];
            q->z = v[2];
            q->a = a;
            q->b = b;
            *(int *)&q->c = c;
            D_800B85AC = n + 1;
        }
    }

    if (b <= 0)
        b = 1;

    t0 = (Eff32394 *)D_800B85D0 + i;
    t0->flags = 0x10000502;
    *(Four32394 *)&t0->v0 = *(Four32394 *)v;
    t0->f14 = 0;

    switch (c) {
    case 1:
        t0->cb = (int *)D_800AACE0;
        t0->f2C = 8;
        break;
    case 2:
        t0->cb = (int *)D_800AAB60;
        t0->f2C = 0xC;
        break;
    case 3:
        t0->cb = (int *)D_800AAEE0;
        t0->f2C = 8;
        break;
    case 4:
        t0->cb = (int *)D_800AAE20;
        t0->f2C = 6;
        break;
    case 5:
        t0->cb = (int *)D_800AAE80;
        t0->f2C = 6;
        break;
    case 16:
        t0->cb = (int *)D_800AAD60;
        t0->f2C = 8;
        break;
    case 32:
        t0->cb = (int *)D_800AAC20;
        t0->f2C = 0xC;
        break;
    case 48:
    default:
        t0->cb = (int *)D_800AADE0;
        t0->f2C = 4;
        break;
    }

    t0->f1C = b;
    t0->f18 = t0->f2C << 8;

    if ((unsigned)(c - 4) < 2) {
        e = a * 0x40 / 100;
        d = e * 2;
        t0->v[3].vx = t0->v[2].vx = e;
        t0->v[1].vx = t0->v[0].vx = -e;
        t0->v[1].vy = t0->v[3].vy = -d;
        t0->v[0].vy = t0->v[2].vy = d;
    } else {
        d = a * 0x40 / 100;
        t0->v[0].vx = t0->v[2].vx = -d;
        t0->v[1].vx = t0->v[3].vx = d;
        t0->v[0].vy = t0->v[1].vy = -d;
        t0->v[2].vy = t0->v[3].vy = d;
    }

    t0->v[0].vz = t0->v[1].vz = t0->v[2].vz = t0->v[3].vz = 0;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = t0->v[i].vz * 4;
    }

    t0->f20 = (c & 0xF) ? 0x2E808080 : 0x2C808080;
    t0->f28 = 0;

    return t0;
}

/* Takes a free entry (flag 0x100 of +0x48 clear) of the 16-entry table at
   D_800B8760, links it to `a` (whose count at +0x14 goes up) and fills it from
   b, c and the bit fields of d; returns 0 when the table is full. The other
   paths return nothing. */
int func_80032B00(char *a, void *b, void *c, int d)
{
    Slot8760 *p;
    unsigned *bp;
    struct { short v[3]; int m[8]; } S;
    int idx;
    Slot8760 *base;
    int sd;

    bp = (unsigned *)((char *)b + 0x10);

    base = (Slot8760 *)D_800B8760;
    idx = 0;
top:
    if ((base[idx].w48 & 0x100) == 0)
        goto out; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    idx++;
    if (idx < 0x10)
        goto top;
out:

    if (idx == 0x10)
        return 0;

    p = &base[idx];
    p->p44 = a;
    ((Owner32B00 *)a)->f14 = ((Owner32B00 *)a)->f14 + 1;

    sd = (signed char)d;
    p->w54 = sd;
    if (sd < 0) {
        S.v[0] = bp[0];
        S.v[1] = bp[1];
        S.v[2] = bp[2];
        RotMatrixYXZ(S.v, S.m);
        SetRotMatrix(S.m);
        S.m[7] = 0;
        S.m[6] = 0;
        S.m[5] = 0;
        SetTransMatrix(S.m);
        S.v[1] = 0;
        S.v[0] = 0;
        S.v[2] = 0x1000;
        RotTrans(S.v, (int *)((char *)p + 0x34), &idx);
        p->w34 = p->w34 * 4;
        p->w38 = p->w38 * 4;
        p->w3C = p->w3C * 4;
        p->w34 = p->w34 + ((Src32B00 *)b)->w34;
        p->w38 = p->w38 + ((Src32B00 *)b)->w38;
        p->w3C = p->w3C + ((Src32B00 *)b)->w3C;
    }

    switch (((unsigned)d >> 8) & 0xF) {
    case 1: p->w4C = 0x64; break;
    case 2: p->w4C = 0x6E; break;
    case 3: p->w4C = 0x3C; break;
    default: p->w4C = 0x50; break;
    }

    switch (((unsigned)d >> 16) & 0xF) {
    case 1:
        p->s5C = 0x1E;
        p->s5E = 0x3C;
        break;
    case 2:
        p->s5C = 0x1E;
        p->s5E = 0xFF;
        break;
    default:
        p->s5C = 0x5;
        p->s5E = 0xFF;
        break;
    }

    p->w48 = (((Owner32B00 *)a)->w00 & 0xF0000) | 0x500 | (((Owner32B00 *)a)->w10 & 0x3F);

    p->q0 = *(Words16 *)c;

    p->w10 = ((Src32B00 *)b)->w10;
    p->w14 = ((Src32B00 *)b)->w14;
    p->w18 = 0;
    p->s50 = 0;
    p->s52 = 0x5A;

    p->w30 = ((Owner32B00 *)a)->f54 + 0x2000;
    idx = (unsigned)d >> 24;
    if (idx < 4)
        idx = 0x11C;
    p->w58 = ((Owner32B00 *)a)->f54 + (idx << 11);
}

int func_80032DD0(char *a, char *b, char *c, int d)
{
    short vec[3];
    SM m;
    int i;
    SP *p;
    int *bp;
    u32 tmp;
    u32 x;
    u32 k;
    int y;

    bp = (int *)(b + 0x10);

    for (i = 0; i < 0x40; i++) {
        if (!(((SP *)D_800B8494)[i].f0 & 0x100))
            break;
    }
    if (i == 0x40)
        return 0;

    vec[0] = bp[0];
    vec[1] = bp[1];
    vec[2] = bp[2];

    p = &((SP *)D_800B8494)[i];

    RotMatrixYXZ(vec, (int *)&m);
    SetRotMatrix(&m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    SetTransMatrix(&m);

    vec[1] = 0;
    vec[0] = 0;
    vec[2] = 0x1000;
    RotTrans(vec, &p->f14, &i);

    k = 0x500;
    p->f24 = p->f14 >> 5;
    p->f28 = p->f18 >> 5;
    p->f2C = p->f1C >> 5;
    p->f14 = p->f14 << 8;
    p->f18 = p->f18 << 8;
    p->f1C = p->f1C << 8;
    p->f14 += ((SB *)b)->f34;
    p->f18 += ((SB *)b)->f38;
    p->f1C += ((SB *)b)->f3C;

    x = ((SA *)a)->f0;
    y = ((SA *)a)->f10;
    tmp = (x & 0xF0000) | ((y & 0x3F) | k);
    p->f0 = tmp;
    if (((SA *)a)->f0 & 0x10000000)
        p->f0 = tmp | 0x40;

    *(SC *)&p->f4 = *(SC *)c;

    p->f34 = 0;
    p->f38 = 0x16;
    if (d <= 0)
        d = 7;
    p->f3C = d;
}

/* Switches object n into state 3 when the mode flags and its status allow it. */
void func_80032FEC(int n) {
    int r = 0;
    int fl;
    int *p;
    if (n != 0) {
        fl = D_800B8698;
        if ((fl & 3) && D_800B868C != 3 && !(D_800B7FB0 & 0x800) && !(D_800B8278 & 0x400000)) {
            p = D_800BC790[n];
            if (p[6] <= 0) {
                if (p[2] < 0x34) {
                    r = fl & 1;
                } else if (fl & 2) {
                    r = 1;
                }
                if (r) {
                    int old = D_800B868C;
                    D_800B868C = 3;
                    D_800B80C0 = n;
                    D_800B82C8 = 0;
                    D_800B7FD0 = old;
                }
            }
        }
    }
}

void func_800330AC(int a0, int a1)
{
    int a;
    int b;
    int c;
    short h;
    char *p;

    a = (rcos((D_800B7D98 << 3) & 0xFF8) * D_800B86F0 >> 12) << 11;

    b = rsin((D_800B7D98 << 3) & 0xFF8) * D_800B86F0;

    p = (char *)D_800BC130;

    D_800BC17C[0] = 0;
    D_800BC178[0] = 0;
    D_800BC174[0] = 0;

    c = (D_800B7D98 << 3) & 0xFFF;

    *(int *)p = D_800BC164[0] + a;
    D_800BC134[0] = -(D_800B8474 << 11);
    D_800BC138[0] = D_800BC16C[0] + ((b >> 12) << 11);

    if (c < 0x400)
        c += 0x1000;
    D_800BC144[0] = 0xC00 - c;

    if (a1 != 0) {
        func_80027040((int *)(p + 0x44), (int *)p, (int *)a1, &h);
        D_800BC140[0] = h;
    }

    D_800BC148[0] = 0;
    func_80060080((int *)(p + 0x10), (int *)(p + 0x64), (short *)(p + 0xAC));

    D_800B7D98++;
}

/* Advances the mode counter D_800B868C (period 6); in mode 2 it scans for the next object with bit 0x100 set. */
void func_800331FC(void) {
    int i;
    if (D_800B868C != 2) {
        D_800B868C = (D_800B868C + 1) % 6;
        if (D_800B868C == 2) {
            D_800B80C0 = 0;
        }
    } else {
        for (i = D_800B80C0 + 1; i < 0x40; i++) {
            if (D_800BC790[i][0] & 0x100) {
                D_800B80C0 = i;
                break;
            }
        }
        if (i >= 0x40) {
            D_800B868C = 1;
            D_800B80C0 = 0;
        }
    }
}

void func_800332C4(void)
{
    typedef struct { int a[25]; } Blk25;
    typedef struct { int a[9]; } Blk9;
    typedef struct { int a[8]; } Blk8;
    int *p;
    int *srcp;
    int *sp2;
    int *base;
    int *end4;
    short v[2];
    int *pp;

    {
        int *q = D_800BC790[D_800B80C0];
        *(Blk25 *)D_800BC130 = *(Blk25 *)(q + 9);
    }

    p = D_800BC160;
    srcp = p + 13;
    p[0] = ((int *)D_800BC790[0])[21];
    func_80060080(p - 8, srcp, (short *)(p + 31));

    *(Blk9 *)(p + 22) = *(Blk9 *)srcp;

    base = D_800BC1FC;
    *(Blk8 *)base = *(Blk8 *)(base - 8);
    end4 = base - 8;

    if (D_800B868C == 2) {
        {
            short *s = (short *)0x1F800000;
            int *q = D_800BC790[D_800B80C0];
            s[0x48] = q[13];
            s[0x49] = q[14];
            s[0x4A] = q[15];
        }
        RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
        SetRotMatrix((void *)0x1F800098);
        *(int *)0x1F8000B4 = 0;
        *(int *)0x1F8000B0 = 0;
        *(int *)0x1F8000AC = 0;
        SetTransMatrix((void *)0x1F800098);

        sp2 = base - 51;
        if (D_800B80C0 == 0) {
            short *sv = (short *)0x1F800090;
            int *m = D_800B803C;
            sv[1] = m[0x178 / 4] >> 1;
            sv[2] = m[0x17C / 4] >> 1;
        } else {
            short *sv = (short *)0x1F800090;
            sv[1] = 0x20;
            sv[2] = 0x12C;
        }
        {
            short *s = (short *)0x1F800000;
            s[0x48] = 0;
        }
        RotTrans((short *)0x1F800090, sp2 + 13, (int *)0x1F8000D8);

        sp2[0] -= sp2[13] << 11;
        sp2[1] -= sp2[14] << 11;
        sp2[2] -= sp2[15] << 11;
    } else if (D_800B868C == 3) {
        int *m = D_800B803C;
        sp2 = base - 34;
        D_800BC17C[0] = 0;
        D_800BC178[0] = 0;
        D_800BC174[0] = 0;

        func_80027040(sp2, m + 9, D_800BC790[D_800B80C0] + 9, v);

        {
            short *sv = (short *)0x1F800090;
            sv[2] = 0;
            sv[0] = v[0];
            sv[1] = v[1];
        }

        RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
        SetRotMatrix((void *)0x1F800098);
        *(int *)0x1F8000B4 = 0;
        *(int *)0x1F8000B0 = 0;
        *(int *)0x1F8000AC = 0;
        SetTransMatrix((void *)0x1F800098);

        {
            short *sv = (short *)0x1F800090;
            sv[1] = 0;
            sv[0] = 0;
            sv[2] = 0x180;
        }
        RotTrans((short *)0x1F800090, (int *)0x1F800080, (int *)0x1F8000D8);

        pp = base - 51;
        pp[0] = m[9] - (*(int *)0x1F800080 << 11);
        D_800BC134[0] = m[10] - ((*(int *)0x1F800084 + 0x32) << 11);
        D_800BC138[0] = m[11] - (*(int *)0x1F800088 << 11);

        func_80027040(sp2, base - 51, D_800BC790[D_800B80C0] + 9, v);

        D_800BC148[0] = 0;
        D_800BC140[0] = v[0];
        D_800BC144[0] = v[1];

        func_80060080(base - 0xBC / 4, base - 0x68 / 4, (short *)end4);
    }
}

/* ALIAS: D_800BEBB8..C4 as one 16-byte block, not small data, so the block copies keep their own address */
extern Blk16 BEBB8_blk __asm__("D_800BEBB8");
#define W(p, o) (*(int *)((char *)(p) + (o)))

/* Stage machine (D_800B7DB0 0..8) for the object at s2 and the block D_800BC130;
   stage 2 picks the Blk16 of D_800AAF74 whose id in D_800AAF60 equals D_800B8690. */
int func_800336EC(int *s2)
{
    short h[2];
    int sp[3];
    int *q;
    int s3;
    int s4;
    int r;
    int v;

    switch (D_800B7DB0) {
    case 0:
        q = s2 + 9;
        D_800B7E18 = 0x1000000;
        D_800B8474 = 0xBB8;
        D_800B7C90 = 0;
        D_800B84F8 = 0;
        D_800B86F0 = 0x800;
        q[12] = 0x18000;
        s2[9] = 0x5DC000;
        s2[10] = 0xFBEC4000;
        s2[11] = 0xFF448000;
        if (D_800B84E0 & 0x10) {
            s2[10] = 0xFBF8C000;
        }
        W(s2, 0x3C) = 0;
        W(s2, 0x34) = 0;
        if (!(D_800B84E0 & 0x11)) {
            W(s2, 0x38) = -0x131;
        } else {
            W(s2, 0x38) = -0x136;
        }
        func_80060080(q + 4, s2 + 34, (short *)(s2 + 52));
        *(Blk36 *)(s2 + 43) = *(Blk36 *)(s2 + 34);
        *(Blk32 *)(s2 + 60) = *(Blk32 *)(s2 + 52);
        *(Blk16 *)(q + 17) = *(Blk16 *)(q + 4);
        q[23] = 0;
        q[22] = 0;
        q[21] = 0;
        q[10] = 0;
        q[9] = 0;
        q[8] = 0;
        s2[73] = 0;
        s2[72] = 0;
        s2[71] = 0;
        D_800B868C = 0;
        D_800B80C0 = 0;
        q = D_800BC130;
        q[0] = 0;
        D_800BC134[0] = 0xFBF28000;
        D_800BC138[0] = 0;
        D_800BC140[0] = 0;
        D_800BC144[0] = 0;
        D_800BC148[0] = 0;
        func_80060080(q + 4, q + 25, (short *)(q + 43));
        *(Blk36 *)(q + 34) = *(Blk36 *)(q + 25);
        D_800B7DB0 = 1;
    case 1:
        if (D_800B7DE4 < 0x78) {
            int *c;
            D_800BC17C[0] = 0;
            D_800BC178[0] = 0;
            D_800BC174[0] = 0;
            c = D_800BC130;
            func_80027040(c + 17, c, s2 + 9, h);
            D_800BC148[0] = 0;
            D_800BC144[0] = h[1];
            D_800BC140[0] = h[0];
            func_80060080(c + 4, c + 25, (short *)(c + 43));
        }
        if (D_800B7DE4 >= 0x97) {
            D_800B7DB0 = 2;
            D_800B7DE4 = 0;
        }
        break;
    case 2:
        {
            func_80062984(0x18, 0x30, 0x30);
            func_80062984(0x19, 0x30, 0x30);
            func_80062984(0x1A, 0x30, 0x30);
            {
                int i;
                Blk16 *t = D_800AAF74;
                BEBB8_blk = *t;
                /* FAKE(var): v shared by the constants, the table guard and the rand() results keeps the guard load below the stores and in v0 */
                v = 1;
                D_800B868C = v;
                v = 0xE000;
                D_800B80B4 = v;
                D_800B80C0 = 0;
                q = s2 + 9;
                for (i = 0; (v = D_800AAF60[i]) != 0; i++, t++) {
                    if (D_800B8690 == D_800AAF60[i]) {
                        BEBB8_blk = *t;
                        if (D_800B83B4 & 0x200) {
                            D_800B7E18 |= 0x10000000;
                        }
                        break;
                    }
                }
            }
            D_800BC0D0[0] = D_800BEBB8 + 0xFD8F0000;
            D_800BC0D4[0] = D_800BEBBC + 0xFD8F0000;
            D_800BC0D8[0] = D_800BEBC0 + 0x2710000;
            D_800BC0DC[0] = D_800BEBC4 + 0x2710000;
            if (D_800B7E18 & 0x10000000) {
                D_800B8700 = 0xFFF80000;
            } else {
                D_800B8700 = 0xFFFE0000;
            }
            q[12] = 0xE000;
            q[1] = 0xFF98E000;
            q[6] = 0;
            q[4] = 0;
            {
            int c = *(int *)(D_800B71A8 + 0x20);
            if (c == 0) {
                q[0] = (D_800BEBB8 + D_800BEBC0) / 2;
                q[2] = D_800BEBC4 + 0x4000000;
                W(q, 0x14) = 0x800;
            } else if ((D_800B83B4 & 0x200) && c >= 2) {
                v = rand() / 0x4000;
                if (v & 1) {
                    q[0] = D_800BEBB8 + 0x1380000;
                    W(q, 0x14) = -0xCF;
                } else {
                    q[0] = D_800BEBB8 + 0xFEC80000;
                    W(q, 0x14) = 0xCF;
                }
                q[2] = D_800BEBC4 + 0xFC000000;
            } else {
                v = rand() / 0x4000;
                if (v & 1) {
                    q[0] = D_800BEBB8 + 0x1380000;
                    W(q, 0x14) = -0x76C;
                } else {
                    q[0] = D_800BEBB8 + 0xFEC80000;
                    W(q, 0x14) = 0x76C;
                }
                q[2] = D_800BEBC4 + 0x4000000;
            }
            }
            func_80060080(q + 4, s2 + 34, (short *)(s2 + 52));
            *(Blk36 *)(s2 + 43) = *(Blk36 *)(s2 + 34);
            *(Blk32 *)(s2 + 60) = *(Blk32 *)(s2 + 52);
            *(Blk16 *)(q + 17) = *(Blk16 *)(q + 4);
            q[23] = 0;
            q[22] = 0;
            q[21] = 0;
            q[10] = 0;
            q[9] = 0;
            q[8] = 0;
            s2[73] = 0;
            s2[72] = 0;
            s2[71] = 0;
            D_800B7DB0++;
        }
    case 3:
        if (D_800B7DE4 >= 0x1C3) {
            D_800B7DE4 = 0;
            D_800B7DB0++;
        }
        break;
    case 4:
        func_8002D3DC((PS *)s2);
        if ((D_800B7FB0 & 0x10) || ((D_800B7F1C & 1) && D_800BCDD0[0] < 0)) {
            D_800B80B4 += 0x40;
        } else if ((D_800B7FB0 & 0x20) || ((D_800B7F1C & 1) && D_800BCDD0[0] > 0)) {
            D_800B80B4 -= 0x40;
        } else if (D_800B80B4 < 0xE000) {
            D_800B80B4 += 0x20;
        } else if (D_800B80B4 > 0xE000) {
            D_800B80B4 -= 0x20;
        }
        if (D_800B80B4 < 0xD000) {
            D_800B80B4 = 0xD000;
        } else if (D_800B80B4 > 0xF000) {
            D_800B80B4 = 0xF000;
        }
        s2[21] = D_800B80B4;
        if (D_800B7DE4 > 0x960 || s2[10] < (int)0xFEC78000) {
            D_800B820C = 0x10;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
        }
        break;
    case 5:
        s2[15] = 0;
        s2[13] = 0;
        s2[73] = 0;
        s2[72] = 0;
        s2[71] = 0;
        s2[32] = 0;
        s2[31] = 0;
        s2[30] = 0;
        s2[19] = 0;
        s2[18] = 0;
        s2[17] = 0;
        s2[10] = D_800B8700;
        func_80060080(s2 + 13, s2 + 34, (short *)(s2 + 52));
        *(Blk36 *)(s2 + 43) = *(Blk36 *)(s2 + 34);
        *(Blk32 *)(s2 + 60) = *(Blk32 *)(s2 + 52);
        *(Blk16 *)(s2 + 26) = *(Blk16 *)(s2 + 13);
        s2[0] |= 0x1000000;
        func_80062DD0(0x18);
        func_80062DD0(0x19);
        func_80062DD0(0x1A);
        func_8005F220(2, 4);
        D_800B868C = 0;
        D_800B80C0 = 0;
        D_800B7DE4 = 0;
        D_800B7DB0++;
    case 6:
        {
            s3 = 0;
            s4 = 0;
            if (D_800B7DE4 == 0 || D_800B7DE4 == 2) {
                func_80062984(0x27, 0x40, 0x40);
            }
            q = s2 + 9;
            if (s2[9] > D_800BEBB8 && s2[9] < D_800BEBC0 && s2[11] > D_800BEBBC && s2[11] < D_800BEBC4) {
                s3 = 1;
            }
            if (s3 != 0) {
                if ((D_800B7FB0 & 0x20) || ((D_800B7F1C & 1) && D_800BCDD0[0] > 0)) {
                    s4 = 0x180;
                    if ((D_800B7D78 & 0x20) && s2[21] > 0x5000) {
                        func_80062984(0x27, 0x40, 0x40);
                    }
                }
                if ((D_800B7E18 & 0x20000000) && D_800B7DE4 < 8) {
                    s4 += 0xC00;
                }
                if ((D_800B7FB0 & 4) || ((D_800B7F1C & 4) && D_800BCDD8 < 0)) {
                    s3 = 2;
                    q[5] -= 4;
                } else if ((D_800B7FB0 & 8) || ((D_800B7F1C & 4) && D_800BCDD8 > 0)) {
                    s3 = 2;
                    q[5] += 4;
                }
                if (s3 == 2) {
                    func_80060080(s2 + 13, s2 + 34, (short *)(s2 + 52));
                    *(Blk36 *)(s2 + 43) = *(Blk36 *)(s2 + 34);
                    *(Blk32 *)(s2 + 60) = *(Blk32 *)(s2 + 52);
                    *(Blk16 *)(s2 + 26) = *(Blk16 *)(s2 + 13);
                }
                {
                    int t = q[12] - 0x80;
                    q[12] = t - s4;
                }
                D_800B84F8++;
            } else {
                if (!(D_800B83B4 & 0x200) && !(D_800B84E0 & 7) && s2[21] > 0x2800) {
                    func_8005F220(2, 4);
                }
                q[12] -= 0x200;
                D_800B7C90++;
            }
            if (q[12] < 0) {
                do { /* FAKE(block): loop depth adds a ref to q so it outranks s2 in global-alloc */
                    q[12] = 0;
                } while (0);
            }
            if (D_800B7DE4 < 0xF && !(D_800B7DE4 & 1)) {
                func_80032394(q, 0x28, 0x17, 0x201);
            } else if (s3 == 0 && !(D_800B7DE4 & 3) && s2[21] > 0x2800) {
                func_80032394(q, 0x28, 0x17, 0x201);
            } else if (s4 != 0 && !(D_800B7DE4 & 2) && s2[21] > 0x2800) {
                func_80032394(q, 0x28, 0x17, 0x201);
            }
            D_800BC164[0] = s2[9];
            D_800BC168[0] = s2[10];
            D_800BC16C[0] = s2[11];
            q = D_800BC130;
            if (D_800B7DE4 == 0) {
                func_800330AC((int)q, (int)(D_800BC790[0] + 9));
            } else {
                func_800330AC((int)q, 0);
            }
            r = func_80026EA8(s2 + 9);
            if (D_800B83B4 & 0x200) {
                if (s2[9] > 0x301800 && s2[9] < 0x32A800 && s2[11] > (int)0xCB535800 && s2[11] < (int)0xCB5A6800) {
                    D_800B820C = 8;
                    D_800B7DE4 = 0;
                    D_800B7DB0 = 0;
                    D_800B8230 = 0;
                    return;
                }
            } else {
                sp[0] = s2[9];
                sp[1] = 0;
                sp[2] = s2[11];
                if (func_800266B4(0, sp, 0) == 1) {
                    s2[10] = 0;
                    D_800B820C = 8;
                    D_800B7DE4 = 0;
                    D_800B7DB0 = 0;
                    D_800B8230 = 0;
                    return;
                }
            }
            if (r < D_800B8700 || func_800266B4(0, s2 + 9, 1) != 0) {
                if (s2[21] < 0x2800) {
                    s2[21] = 0;
                } else {
                    D_800B820C = 8;
                    D_800B7DE4 = 0;
                    D_800B7DB0 = 0;
                    D_800B8230 = 0;
                }
            } else if (D_800B8700 < r) {
                func_800330AC((int)D_800BC130, (int)(D_800BC790[0] + 9));
                D_800B7DB0 = 8;
                D_800B7DE4 = 0;
            }
            if (s2[21] == 0) {
                D_800B7DE4 = 0;
                D_800B7DB0++;
                if (s3 != 0) {
                    D_800B7E18 |= 0x8000000;
                }
            }
            break;
        }
    case 7:
        func_800330AC((int)D_800BC130, 0);
        if ((D_800B7D78 & 0x2000000) || D_800B7DE4 >= 0x1C3) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
        }
        break;
    case 8:
        if (s2[13] >= -0x383) {
            s2[13] -= 0x20;
            func_80060080(s2 + 13, s2 + 34, (short *)(s2 + 52));
            *(Blk36 *)(s2 + 43) = *(Blk36 *)(s2 + 34);
            *(Blk32 *)(s2 + 60) = *(Blk32 *)(s2 + 52);
            *(Blk16 *)(s2 + 26) = *(Blk16 *)(s2 + 13);
        }
        D_800BC164[0] = s2[9];
        D_800BC168[0] = s2[10];
        D_800B868C = 0;
        D_800B80C0 = 0;
        D_800BC16C[0] = s2[11];
        func_800330AC((int)D_800BC130, 0);
        s2[10] += abs(D_800BC140[0]);
        if (s2[10] > (int)0xFFFE0000) {
            D_800B820C = 8;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
        }
        break;
    }
    func_8002D270((PS *)s2);
    {
        int n;
        int *p;
        int ta;
        int tb;
        int h;

        func_8002F608((Actor *)s2, (u8 *)(s2 + 9));
        if (D_800B7DB0 >= 5) {
            return;
        }
        if (!(s2[68] & 4)) {
            return;
        }
        n = 0;
        p = s2 + 9;
        if (s2[9] > D_800BEBB8 && s2[9] < D_800BEBC0 && s2[11] > D_800BEBBC && s2[11] < D_800BEBC4) {
            ta = 0x80;
            n = 1;
            tb = 0x100;
        } else {
            ta = 0x21;
            tb = 0x21;
        }
        h = func_80026EA8(s2 + 9);
        if (h == D_800B8700 && abs(p[1] - h) < 0x5000 && abs(s2[13]) < ta && abs(s2[15]) < tb
            && func_800266B4(0, s2 + 9, 0) != 1) {
            D_800B7DB0 = 5;
            D_800B7E18 |= 0x2000000;
            if (n != 0) {
                D_800B7E18 |= 0x4000000;
            }
            if ((D_800B7E18 & 0x10000000) && abs(s2[14]) > 0x700 && abs(p[2] - D_800BEBC4) < 0x1F4000) {
                D_800B7E18 |= 0x20000000;
            }
            return;
        }
    }
    D_800B820C = 8;
    D_800B7DE4 = 0;
    D_800B7DB0 = 0;
    D_800B8230 = 0;
}
