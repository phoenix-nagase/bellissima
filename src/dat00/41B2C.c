#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Returns 1 when entry i of D_800BC790 has flag 0x100 set and a positive word 6. */
int func_80059B2C(int i)
{
    int *p = D_800BC790[i];
    int r;

    if (!(p[0] & 0x100))
        return 0;
    r = p[6];
    if (r > 0)
        r = 1;
    else
        r = 0;
    return r;
}

/* Returns the index of the nearest entry of D_800BC790 (0..D_800B80AC) that
   has bits 0x140 set, f18 > 0, no 0xF0000 bit shared with p or bits, and a
   bit of kind, closer than dist by func_800265A4; -1 if none. */
int func_80059B70(void *p, int dist, int kind, int bits)
{
    int idx = -1;
    int best = dist;
    unsigned int i = 0;
    int type = kind;
    int mask = bits;
    int skip = *(int *)p & 0xF0000;
    int *q;
    int w;
    int t;
    int d;

    for (; i < D_800B80AC + 1; i++) {
        q = D_800BC790[i];
        w = q[0];
        if ((w & 0x140) == 0x140 && q[6] > 0) {
            t = w & 0xF0000;
            if (!(t & (mask | skip)) && (type & w)) {
                d = func_800265A4((int *)p + 9, q + 9);
                if (!(q[0] & 0x20) || d <= D_800B8590) {
                    if (d < best) {
                        idx = i;
                        best = d;
                    }
                }
            }
        }
    }
    return idx;
}

/* Finds the live entry with the lowest priority (stored in *out) that matches mask; returns its index or -1. */
int func_80059CB4(int mask, int *out) {
    int best = -1;
    int minv = 0x7FFFFFFF;
    unsigned i;
    for (i = 2; i < D_800B80AC + 1; i++) {
        int *e = D_800BC790[i];
        int fl = e[0];
        if ((fl & 0x20940) == 0x20940 && e[6] > 0 && (mask & fl)) {
            if ((fl & 0x20) && D_800B8590 < e[3]) {
                continue;
            }
            if (e[3] < minv) {
                best = i;
                minv = e[3];
            }
        }
    }
    *out = minv;
    return best;
}

int func_80059D74(char *a) {
    int id = *(short *)(a + 0x8C);
    S58 *e = (S58 *)D_800B7F24 + id;
    int v = e->f[3];
    int *q;
    int r;
    if (v < 0) {
        r = 3;
    } else {
        q = D_800BC790[v];
        if (q[8] == id) {
            r = q[5] <= 0;
        } else {
            r = 2;
        }
    }
    return r;
}

/* Picks a target for the actor list: first an entry of the 16-slot table at
   D_800B8760 that is in view of D_800BC790[0] (returns 0), else one of
   D_800BC790[2..] within range (returns 1), else the entry named by the first
   D_800B7F24 record if close enough (returns 2); stores its key in *out
   (0x7FFFFFFF and return 3 when none). */
int func_80059DE4(int *out)
{
    int work[12];
    int i;
    int t;
    int ret;
    int val;
    char *p;
    char *q;
    char *obj;
    char *v;

    ret = 3;
    val = 0x7FFFFFFF;
    p = D_800B8760;
    i = 0;
    for (; i < 16; i++, p += 0x60) {
        q = p + 0x44;
        if (!(*(int *)(q + 4) & 0x100))
            continue;
        if (*(int *)(q + 0x10) != 0)
            continue;
        func_8004B8E0((S8004B8E0 *)p, (S8004B8E0 *)((char *)D_800BC790[0] + 0x24), (T8004B8E0 *)work);
        if (abs(work[0]) >= 0xAB) continue;
        if (abs(work[1]) >= 0xAB) continue;
        func_8004B8E0((S8004B8E0 *)((char *)D_800BC790[0] + 0x24), (S8004B8E0 *)p, (T8004B8E0 *)work);
        if (abs(work[0]) >= 0xE4) continue;
        if ((unsigned)(abs(work[1]) - 0xE4) < 0x639) continue;
        *out = *(int *)(*(int *)q + 0xC);
        return 0;
    }
    for (i = 2; i < D_800B80AC + 1; i++) {
        obj = (char *)D_800BC790[i];
        if ((*(unsigned *)obj & 0x20300) != 0x20300)
            continue;
        if (*(int *)(obj + 0x18) <= 0)
            continue;
        if (*(int *)(obj + 0x20) != 0)
            continue;
        v = D_800B7F24 + i * 0x58;
        if (abs(*(int *)(v + 0x44)) >= 0xCD) continue;
        if ((unsigned)(abs(*(int *)(v + 0x48)) - 0xCD) < 0x6AB) continue;
        func_8004B8E0((S8004B8E0 *)((char *)D_800BC790[0] + 0x24), (S8004B8E0 *)(obj + 0x24), (T8004B8E0 *)(work + 6));
        if (abs(work[6]) >= 0xCD) continue;
        if ((unsigned)(abs(work[7]) - 0x89) < 0x6AB) continue;
        *out = *(int *)(obj + 0xC);
        return 1;
    }
    i = *(int *)(D_800B7F24 + 0xC);
    if (i >= 0) {
        v = D_800B7F24 + i * 0x58;
        if (abs(*(int *)(v + 0x48)) < 0x155) {
            t = *(int *)(v + 0x54);
            if (t < 0x55F0) {
                val = t;
                ret = 2;
            }
        }
    }
    *out = val;
    return ret;
}

int func_8005A0F8(char *a) {
    int i;
    int v = *(short *)(a + 0x8C);
    for (i = 0; i < D_800B8284; i++) {
        if (v == D_801F7FA8[i]) {
            return i + 1;
        }
    }
    return 0;
}

/* For actor slot a1 against the slot in field 0x8C of a0: slot 0 looks the
   latter up in D_801F7FA8 and returns 0 for the first entry, 1 for a later
   one, 2 when absent; another slot returns 0 when its entry word 4 is 0 or
   word 3 matches the other's word 1, else 1 or 2 by comparing word 4 with
   the limit chosen by the flags of D_800BC790[a1]. Negative a1 gives 2. */
int func_8005A148(void *a0v, int a1)
{
    int a0 = (int)a0v;
    short f;
    int *q;
    int *pt;
    int *pe;
    int *p;
    int r;
    int t1;
    int n;
    int key;
    int x;
    int i;

    n = 0;
    if (a1 < 0)
        return 2;

    f = *(short *)(a0 + 0x8C);
    q = D_800BC790[a1];
    pt = (int *)(D_800B7F24 + f * 0x58);
    pe = (int *)(D_800B7F24 + a1 * 0x58);
    t1 = pe[4];

    if (a1 == 0) {
        i = 0;
        key = f;
        if (n < D_800B8284) {
            n = D_800B8284;
            p = D_801F7FA8;
            for (; i < n; i++, p++) {
                if (key == *p) {
                    r = i + 1;
                    goto check; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
                }
            }
        }
        r = 0;
    check:
        n = D_800B8284;
        if (r == 0)
            return 2;
        if (n < r)
            return 2;
        return r != 1;
    }

    if (t1 == 0)
        return 0;

    if (pe[3] != pt[1]) {
        x = *q;
        if (x & 0x20000)
            n = D_800B8010;
        else if (x & 0x10000)
            n = D_800B7D70;
        else if (x & 0x40000)
            n = D_800B8088;
        else
            n = D_800B809C;

        if (t1 >= n)
            return 2;
        return 1;
    }
    return 0;
}

/* Returns the D_800B7F24 record linked from p's record (word 3) when it is
   within range (word 11 up to 30000, words 5, 7 and 8 small), else -1;
   0 when p is record D_800B86E0 and its own word at 0xC is below 30000. */
int func_8005A2AC(Actor *p) {
    S58 *e = (S58 *)D_800B7F24 + p->s8C;
    S58 *t;
    int i;
    if (D_800B86E0 == p->s8C && *(int *)((char *)p + 0xC) < 30000)
        return 0;
    i = e->f[3];
    if (i >= 0) {
        t = (S58 *)D_800B7F24 + i;
        if (t->f[11] > 30000)
            return -1;
        if (abs(t->f[5]) >= 0x2E4)
            return -1;
        if (abs(t->f[7]) >= 0xFB)
            return -1;
        if (abs(t->f[8]) < 0xFB)
            return i;
    }
    return -1;
}

int func_8005A394(void) { return 1; }

/* Builds a segment from s1's position to object idx's, the far end led by
   that object's velocity, and submits it. */
void func_8005A39C(char *s1, int idx, int flag)
{
    int a[4];
    int c[22];
    int b[4];
    int sid;
    char *t0;
    char *base;
    int n;

    sid = *(short *)(s1 + 0x8C);
    t0 = (char *)D_800BC790[idx];

    *(Quad *)a = *(Quad *)(s1 + 0x24);
    *(Quad *)b = *(Quad *)(t0 + 0x24);

    base = D_800B7F24 + sid * 88;

    n = abs(*(int *)(base + 0x2C)) >> 10;
    if (n >= 6)
        n = 5;

    b[0] += *(int *)(t0 + 0x58) << n;
    b[1] += *(int *)(t0 + 0x5C) << n;
    b[2] += *(int *)(t0 + 0x60) << n;

    func_8004B7E8(a, b, c);

    if (flag != 0)
        c[1] = (c[1] & 0xFFE0) | 0x100;

    c[8] = 0;
    func_8006059C(a);
    func_80032DD0(s1, (char *)a, (char *)a, 0);
}

void func_8005A4F4(char *p, int i, int j) {
    V16 v;
    int m[22];
    v = *(V16 *)(p + 0x24);
    func_8004B7E8(&v, (int *)((char *)D_800BC790[i] + 0x24), m);
    m[8] = 0xC000;
    func_8006059C(&v);
    func_80032B00(p, &v, p + 0x24, (i & 0xFF) | D_800AB414[j]);
    func_80027280(0x20, 0x30, p + 0x24);
}

void func_8005A5C8(char *p, int i) {
    V16 v;
    int m[22];
    v = *(V16 *)(p + 0x24);
    func_8004B7E8(&v, (int *)((char *)D_800BC790[i] + 0x24), m);
    m[0] += 0xAA;
    if (m[0] >= 0x356) m[0] = 0x355;
    m[8] = 0x1800;
    func_8006059C(&v);
    func_80032B00(p, &v, p + 0x24, (i & 0xFF) | 0xFF000300);
    func_80027280(0x20, 0x30, p + 0x24);
}

#define AP ((Actor *)arg)
/* Rotates v by the actor's angles into out. */
static inline void RotateOffset(Actor *a, V16 *v, int *out)
{
    short r[4];
    int m[8];
    int flag;

    r[0] = a->f34;
    r[1] = a->f38;
    r[2] = a->f3C;
    RotMatrixYXZ(r, m);
    SetRotMatrix(m);
    m[7] = 0;
    m[6] = 0;
    m[5] = 0;
    SetTransMatrix(m);

    r[0] = v->w[0];
    r[1] = v->w[1];
    r[2] = v->w[2];
    RotTrans(r, out, &flag);
}

/* Spawns the shot from the actor's position offset by v, aimed at target. */
static inline void FireAt(Actor *a, V16 *v, int *target)
{
    int temp;
    struct {
        int pos[3];
        char pad1[4];
        int out38[8];
        int loc58;
        char pad2[0x34];
        int vec90[3];
        char pad3[4];
    } P;

    RotateOffset(a, v, P.vec90);

    P.pos[0] = a->vx + (P.vec90[0] << 11);
    P.pos[1] = a->vy + (P.vec90[1] << 11);
    P.pos[2] = a->vz + (P.vec90[2] << 11);
    func_8004B7E8(P.pos, target, P.out38);

    P.loc58 = -*(int *)((char *)a + 0x54) * 2;
    func_8006059C(P.pos);

    temp = D_800B84E0 + *(short *)((char *)a + 0x8C);
    if (temp % 6 != 0)
        func_80032DD0((char *)a, (char *)P.pos, (char *)P.pos, 0x1A);
    else
        func_80032DD0((char *)a, (char *)P.pos, (char *)P.pos, 1);
}

/* Actor fire check: picks a target (slot 0 when flag 0x20000 is set and
   func_8005B5C4 allows it, else the record's linked slot), requires it to be
   within the aiming window, runs the countdown at +0xCC and on every third
   tick spawns a shot from the offset v towards the target. Returns 1 when
   the target was in the window. */
int func_8005A6B0(void *arg, V16 *v)
{
    int idx = -1;
    char *base;
    int a;
    struct {
        short sp10[4];
        char pad0[0x10];
    } L;

    if (D_800B820C != 1)
        return 0;

    base = D_800B7F24 + (*(short *)((char *)arg + 0x8C) * 88);

    if (AP->flags & 0x20000) {
        if (func_8005B5C4((*(int *)((char *)arg + 0xC) * 70) / 100) == 0)
            idx = 0;
    }

    if (idx < 0) {
        if (*(int *)(base + 0xC) >= 0) {
            char *other = D_800B7F24 + (*(int *)(base + 0xC) * 88);
            if (func_8005B5C4(*(int *)(other + 0x2C)) == 0)
                idx = *(int *)(base + 0xC);
        }
        if (idx < 0)
            return 0;
    }

    func_80027040(&AP->f34, &AP->vx, &((Actor *)D_800BC790[idx])->vx, L.sp10);

    a = L.sp10[1];
    if (a < 0)
        a = -a;
    if (a < 0x7B0)
        return 0;

    a = L.sp10[0];
    if (a < 0)
        a = -a;

    if (a >= 0x50)
        return 0;

    {
        int cc, t;
        int temp;

        t = 0xA0 >> D_800B8398;
        cc = *(int *)((char *)arg + 0xCC);
        if (cc != 0)
            *(int *)((char *)arg + 0xCC) = cc - 1;
        else
            *(int *)((char *)arg + 0xCC) = t;

        if (*(int *)((char *)arg + 0xCC) < 0x1A) {
            temp = D_800B84E0 + *(short *)((char *)arg + 0x8C);
            if (temp % 3 != 0)
                return 1;

            FireAt(AP, v, &((Actor *)D_800BC790[idx])->vx);
        }
        return 1;
    }
}

int func_8005A9E0(char *p) {
    S58 *e;
    int c, v;
    if (D_800B820C != 1) return 0;
    e = (S58 *)D_800B7F24 + *(short *)(p + 0x8C);
    if (e->f[1] < 0) return 0;
    if (e->f[6] != 0) return 0;
    c = *(int *)(p + 0xCC);
    *(int *)(p + 0xCC) = c ? c - 1 : 15;
    if (*(int *)(p + 0xCC) < 6) return 1;
    v = D_800B84E0 + *(short *)(p + 0x8C);
    if (v & 1) {
        char *q = p + 0x24;
        if (v & 3) func_80032DD0(p, q, q, 0); else func_80032DD0(p, q, q, 1);
    }
    return 1;
}

int func_8005AAC0(S8005AAC0 *s, int a1)
{
    T8005AAC0 *s1;
    char *q;

    if (D_800B820C != 1)
        return 0;

    s1 = (T8005AAC0 *)(D_800B7F24 + 88 * s->f8C);
    q = (char *)(D_800B8208 + 28 * s->f92);

    if (s1->f4 < 0)
        return 0;

    if (s1->f18 >= 2) {
        if (s->f14 == 0) {
            if (a1)
                s->fD0 = *(unsigned short *)(q + 0x12);
            else
                s->fD0 = 0;
            return 0;
        }
        if (a1)
            s->fD0 = *(unsigned short *)(q + 0x14);
        else
            s->fD0 = 0x2D;
        return 0;
    }

    if (s->f14 >= 2)
        return 0;

    if (s->fD0 != 0) {
        s->fD0 = s->fD0 - 1;
        return 0;
    }

    if (a1)
        s->fD0 = *(unsigned short *)(q + 0x14);
    else
        s->fD0 = 0x2D;

    if ((s1->f4 | s->f14) == 0)
        func_80036190(2);

    if (s->f8C == D_800B86DC && s->f14 == 0)
        func_8003641C(0x1F);

    {
        int *p2;
        int v;
        char *p;

        p2 = (int *)(D_800B8138 + s->f94 * 52);
        v = p2[12];
        p = (char *)s + 0x24;
        func_80032B00((char *)s, p, p,
                      *(unsigned char *)((char *)s1 + 4) | D_800AB414[v]);
        func_80027280(0x20, 0x30, p);
    }

    return 1;
}

/* Returns 1 when the D_800B7F24 record linked from p's record (word 1) has a negative word 3. */
int func_8005AC88(char *p) {
    S58 *b = (S58 *)D_800B7F24;
    S58 *e = b + *(short *)(p + 0x8C);
    b += e->f[1];
    return (unsigned int)b->f[3] >> 31;
}

int func_8005ACD4(char *a, int i) {
    S58 *b = (S58 *)D_800B7F24;
    S58 *e = b + *(short *)(a + 0x8C);
    S58 *t;
    int v;
    e->f[1] = i;
    e->f[2] = 0;
    t = b + i;
    t->f[4] += 1;
    v = t->f[3];
    if (v < 0 || v == *(short *)(a + 0x8C)) {
        t->f[3] = *(short *)(a + 0x8C);
        return 1;
    }
    return 0;
}

/* Links D_800B7F24 record 0 to record a and counts it in a's word 4; when a's word 3 is
   negative or 0 it is set to 0 and 1 is returned. */
int func_8005AD50(int a) {
    S58 *b = (S58 *)D_800B7F24;
    S58 *t;
    int v;
    b->f[1] = a;
    t = b + a;
    t->f[4] += 1;
    v = t->f[3];
    if (v < 0 || v == 0) {
        t->f[3] = 0;
        return 1;
    }
    return 0;
}

int func_8005AD9C(char *a) {
    S58 *b = (S58 *)D_800B7F24;
    S58 *e = b + *(short *)(a + 0x8C);
    S58 *t;
    int v = e->f[1];
    *(int *)(a + 0x20) = -1;
    e->f[1] = -1;
    e->f[2] = 0;
    t = b + v;
    t->f[4] -= 1;
    if (t->f[3] == *(short *)(a + 0x8C)) {
        t->f[3] = -1;
    }
    return 1;
}

void func_8005AE18(void) {
    S58 *b = (S58 *)D_800B7F24;
    int i = b->f[1];
    if (i >= 0) {
        S58 *e = b + i;
        if (e->f[3] == 0) {
            e->f[3] = -1;
        }
        e->f[4] -= 1;
        b->f[1] = -1;
    }
}

/* Combines the differences of two pairs of angles into one signed measure. */
int func_8005AE78(int *p, int *q)
{
    int dx;
    int dy;
    int t;
    int z;
    int result;

    dx = p[0] - q[0];
    dy = p[1] - q[1];

    if (dy >= 0x800)
        dy -= 0x1000;
    else if (dy < -0x800)
        dy += 0x1000;

    t = (dx + 0x1000) % 0x1000;
    if (t >= 0x801)
        t = 0x1000 - t;
    if (t >= 0x401)
        t = 0x800 - t;
    dx = dx * t / 1024;
    dx = dx * dx;

    t = (dy + 0x1000) % 0x1000;
    if (t >= 0x801)
        t = 0x1000 - t;

    if (abs(dy) < 0x400)
        dx = -dx;

    z = t * t + dx;
    z = abs(z);
    result = SquareRoot0(z);
    if (dy < 0)
        result = -result;
    return result;
}

/* Updates p's entry in the D_800B7F24 table: angular measure to its target
   in f[5], the target index in p + 0x20 when within range (else -1), and a
   grade in f[6]. Returns the target index. */
int func_8005AFA8(char *p, int a1, int a2)
{
    int *e;
    int *q;
    int dx, dy, t, z, s2, lim, r, st, v; /* FAKE(pad): unused local; purpose unknown */

    e = (int *)(D_800B7F24 + *(short *)(p + 0x8C) * 0x58);
    e[0] |= 1;
    e[2] += a1;
    q = D_800BC790[e[1]];

    if (a2 != 0) {
        lim = 0xE3;
        func_8004BBE8(p + 0x24, (char *)q + 0x24, e + 7);

        dx = *(int *)(p + 0x34) - q[13];
        dy = *(int *)(p + 0x38) - q[14];

        if (dy >= 0x800)
            dy -= 0x1000;
        else if (dy < -0x800)
            dy += 0x1000;

        t = (dx + 0x1000) % 0x1000;
        if (t >= 0x801)
            t = 0x1000 - t;
        if (t >= 0x401)
            t = 0x800 - t;
        dx = dx * t / 1024;
        dx = dx * dx;

        t = (dy + 0x1000) % 0x1000;
        if (t >= 0x801)
            t = 0x1000 - t;

        if (abs(dy) < 0x400)
            dx = -dx;

        z = t * t + dx;
        z = abs(z);
        s2 = SquareRoot0(z);
        if (dy < 0)
            s2 = -s2;

        if (*(short *)(p + 0x8C) == D_800B86DC && abs(e[8]) < 0x11C &&
            e[11] <= 0x88B7 && D_800BC8B8[0] != e[1]) {
            D_800BC8B8[0] = e[1];
            func_8003641C(0x1E);
        }
    } else {
        lim = 0x133;
        s2 = 0;
        func_8004BBE8(p + 0x24, (char *)q + 0x24, e + 7);
    }

    e[5] = s2;

    if (e[11] > 0 && (a2 ? e[11] <= 0x4000 : e[11] <= 0x5000) &&
        abs(e[7]) < 0x156 && abs(e[8]) < 0x156 &&
        (unsigned)(abs(s2) - 0x38F) >= 0xE3)
        r = e[1];
    else
        r = -1;

    *(int *)(p + 0x20) = r;
    if (r >= 0 && e[11] <= 0x1A00 && (unsigned)(abs(s2) - 0x2E4) >= 0x239) {
        e[6] = 0;
    } else {
        if (r >= 0 && (v = e[11], a2 ? v <= 0x3800 : v <= 0x4700) &&
            abs(e[7]) <= lim && abs(e[8]) <= lim &&
            (unsigned)(abs(s2) - 0x13F) >= 0x583)
            e[6] = 1;
        else if (abs(e[11]) <= 0x8000)
            e[6] = 2;
        else if (abs(e[11]) <= 0x10000)
            e[6] = 3;
        else
            e[6] = 4;
    }
    return e[1];
}

/* Stores the angular measure to the current target in base[5] and grades
   it, with base[11], into base[6]. */
int func_8005B3B4(void)
{
    int *base;
    int *obj0;
    int *obj;
    int dx, dy, t, z, ret, v, c; /* FAKE(pad): unused local; purpose unknown */

    base = (int *)D_800B7F24;
    obj0 = D_800BC790[0];
    base[0] |= 1;
    obj = D_800BC790[base[1]];

    func_8004BBE8((char *)obj0 + 0x24, (char *)obj + 0x24, (char *)base + 0x1C);

    dy = *(int *)((char *)obj + 0x34) - *(int *)((char *)obj0 + 0x34);
    dx = *(int *)((char *)obj + 0x38) - *(int *)((char *)obj0 + 0x38);

    if (dx >= 0x800)
        dx -= 0x1000;
    else if (dx < -0x800)
        dx += 0x1000;

    t = (dy + 0x1000) % 0x1000;
    if (t >= 0x801)
        t = 0x1000 - t;
    if (t >= 0x401)
        t = 0x800 - t;

    dy = dy * t / 1024;
    dy = dy * dy;

    t = (dx + 0x1000) % 0x1000;
    if (t >= 0x801)
        t = 0x1000 - t;

    if (abs(dx) < 0x400)
        dy = -dy;

    z = t * t + dy;
    z = abs(z);
    ret = SquareRoot0(z);
    if (dx < 0)
        ret = -ret;

    base[5] = ret;

    if ((unsigned)(base[11] - 1) < 0xE00 && abs(ret) < 0x155) {
        base[6] = 0;
    } else if ((unsigned)(base[11] - 1) < 0x3200 && abs(ret) < 0x155) {
        base[6] = 1;
    } else if (abs(base[11]) > 0xA0000) {
        base[6] = 4;
    } else {
        base[6] = 3;
    }
    return base[1];
}

/* Grades the magnitude of a into five bands, 0 to 4. */
int func_8005B5C4(int a) {
    a = abs(a);
    if (a <= 0x1000) return 0;
    if (a <= 0x3000) return 1;
    if (a <= 0x6000) return 2;
    if (a <= 0x10000) return 3;
    return 4;
}

int func_8005B614(char *a) {
    int id = *(short *)(a + 0x8C);
    S58 *b = (S58 *)D_800B7F24;
    S58 *e = b + id;
    e = b + e->f[3];
    if (e->f[1] != id) {
        return -1;
    }
    return e->f[2];
}

/* Steps p->unk10C towards a1 by a2, the step scaled by the band of
   p->unk54, and flags p when the value changed. */
int func_8005B670(Func8005B670Obj *p, int a1, int a2, int a3)
{
    int n;
    int diff;
    int d;

    n = p->unk10C;
    diff = n - a1;
    d = abs(diff);

    if (d < a2) {
        n = a1;
    } else if (diff > 0) {
        int v = p->unk54 >> 11;

        if (v >= 0xC9) {
            a2 <<= 3;
        } else if (v >= 0x97) {
            a2 <<= 2;
        } else if (v >= 0x51) {
            a2 <<= 1;
        }

        if (a2 <= 0) {
            a2 = 1;
        }
        n -= a2;
    } else {
        int v = p->unk54 >> 11;

        if (v >= 0xC9) {
            a2 >>= 6;
        } else if (v >= 0x97) {
            a2 >>= 4;
        } else if (v >= 0x65) {
            a2 >>= 3;
        } else if (v >= 0x51) {
            a2 >>= 2;
        } else if (v >= 0x47) {
            a2 >>= 1;
        }

        if (a2 <= 0) {
            a2 = 1;
        }
        n += a2;
    }

    p->unk10C = n;

    if (a3) {
        n = (n * (p->unk34 + 0x1000)) / 4096;
    }

    if (diff != 0 || p->unk10C != n) {
        p->unk54 = n;
        p->unkA0 |= 0x10000;
    }

    return diff;
}
