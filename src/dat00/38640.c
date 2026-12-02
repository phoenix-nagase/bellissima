#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* FAKE(block): func_800564F4's state store, its allocator weight that of a do-while macro */
#define SETST564(n) do { A->st[idx] = (n); } while (0)

#define I(o) (*(int *)(p + (o)))
#define ST(k) (((Actor *)p)->st[k])
#define SETSTI(n) do { ST(i) = (n); } while (0) /* FAKE(block): same do-while (0) form as SETST564 */

/* FAKE(block): state store for func_80054C6C.  Written as a do-while(0) macro: the
 * loop depth doubles slot's reference count, which gives slot the saved
 * register before e and b as in the original. */
#define SETST(n) do { p->st[slot] = (n); } while (0)
#define SETSPEED() \
    dy = p->vy; \
    t = *(int *)(entry + 0x28); \
    if ((unsigned int)t < (unsigned int)dy) { \
        k = 0x1F4000; \
        p->f148 = t - (dy + k); \
    } else { \
        t = *(int *)(entry + 0x2C); \
        if ((unsigned int)dy < (unsigned int)t) { \
            k = 0xFFE0C000; \
            p->f148 = t - (dy + k); \
        } else \
            p->f148 = 0; \
    } \
    p->f44 = 0; \
    p->f4C = 0; \
    p->st[slot] = 3;

#define A ((Actor *)p)

#define AP ((Actor *)arg)

/* Calls func_80031C9C once at a random offset around the actor's position,
 * with two parameters interpolated by the second argument between table
 * values chosen by the third; for kinds 2 and up it does so only on
 * alternate frames. */
void func_80050640(Actor *p, int a, int idx)
{
    Four t0 = D_800185FC[0];
    Four t1 = D_8001860C[0];
    Four t2 = D_8001861C[0];
    Four t3 = D_8001862C[0];
    Four t4 = D_8001863C[0];
    Four t5 = D_8001864C[0];
    Four t6 = D_8001865C[0];
    int pos[3];
    int s0, s1, s2, s3, s4;
    int t, x, flags;

    x = t5.v[idx];
    if (idx < 2) {
        {
            int v = t6.v[idx] | 0x11000000;
            flags = x | v;
        }
    } else {
        if (((*(short *)((char *)p + 0x8C) + D_800B84E0) & 1) != 0)
            return;
        {
            int v = t6.v[idx] | 0x01000000;
            flags = x | v;
        }
    }

    s4 = ((t0.v[idx] - t1.v[idx]) * a >> 12) + t1.v[idx];
    s3 = ((t2.v[idx] - t3.v[idx]) * a >> 12) + t3.v[idx];
    s1 = t4.v[idx];

    t = rand();
    s0 = 0x8000 / s1;
    s2 = s1 >> 1;
    pos[0] = p->vx + (((t / s0) % s1 - s2) << 11);

    t = rand();
    pos[1] = p->vy + (((t / s0) % s1 - s2) << 11);

    t = rand();
    pos[2] = p->vz + (((t / s0) % s1 - s2) << 11);

    func_80031C9C(pos, s4, s3, flags);
}

/* Calls func_80031C9C four times at random offsets around the actor's
 * position; the spread, kind and flags come from small tables indexed by the
 * third argument. */
void func_8005092C(Actor *p, int a, int b)
{
    int ta[2] = { 0xF, 0x17 };
    V4 tn = D_8001866C;
    V4 tf = D_8001867C;
    V4 tg = D_8001868C;
    int pos[3];
    int i;
    int n;
    int half;
    int flags;
    int tmp;
    int f;
    int base;
    int tsym;


    base = ((a - 0x800) * 1023) >> 11;

    i = 0;
    tsym = ta[b];
    tmp = tg.v[b] | 0x1000000;
    n = tn.v[b];
    flags = tf.v[b] | tmp;
    half = n >> 1;

    do {
        if (i & 1) {
            f = flags | 0x20000000;
        } else {
            f = flags;
        }

        pos[0] = p->vx + (((rand() / (0x8000 / n)) % n - half) * 2048);
        pos[1] = p->vy + (((rand() / (0x8000 / n)) % n - half) * 2048);
        pos[2] = p->vz + (((rand() / (0x8000 / n)) % n - half) * 2048);

        i++;
        func_80031C9C(pos, base, tsym, f);
    } while (i < 4);
}

void func_80050B44(int *p)
{
    int arr[3];
    int i;
    int col;
    int s0;

    for (i = 0; i < 6; i++)
    {
        col = 0x11000219;
        if (i & 1)
            col = 0x31000211;

        s0 = (3 - i) * 341;

        arr[0] = p[9] + ((rand() / 297 % 110 - 55) << 11);
        arr[1] = p[10] + ((rand() / 297 % 110 - 55) << 11);
        arr[2] = p[11] + ((rand() / 297 % 110 - 55) << 11);

        func_80031C9C(arr, s0, 11, col);
    }
}

void func_80050D08(int *arg0)
{
    int i;

    for (i = 0; i < 6; i++) {
        int flags;
        int y;
        int coords[3];

        flags = 0x1000823;
        if (i & 1) {
            flags = 0x1100051B;
        }

        y = (6 - i) * 50 + 0x258;

        coords[0] = arg0[9] + (((rand() / 234) % 140) - 70) * 2048;
        coords[1] = arg0[10] + (((rand() / 234) % 140) - 70) * 2048;
        coords[2] = arg0[11] + (((rand() / 234) % 140) - 70) * 2048;

        func_80031C9C(coords, y, 0x16, flags);
    }

    func_800327F4(arg0 + 9, 0xA0, 0xF0, 2);
}

/* Initialises an actor: clears its state shorts, sets several fields, a random
   0 or 1, and settings that depend on its x position. */
void func_80050EF4(Actor *p, int b, int unused, int d)
{
    int i;
    int a;
    int w;
    int c;
    int *q;

    for (i = 1; i < 4; i++)
        p->st[i] = 0;

    if ((p->fA0 & 2) == 0) {
        p->f68 = p->f34;
        p->f6C = p->f38;
        p->f70 = p->f3C;
        p->f74 = p->f40;
    }

    p->fEC = b;

    q = &p->vx;
    func_800327F4(q, 0x50, 0xF0, 0x20);
    func_80027280(0x26, 0x41, q);

    p->fF0 = (rand() / 0x4000) % 2;
    a = D_800B84E0 & 3;
    w = (D_800B8230 & 3) + 1;
    p->f134 = a;
    c = p->f4C;
    p->f13C = w;
    if (c < 0)
        p->f13C = -w;

    p->c8A = 9;
    p->f108 = 0x1000;
    p->f110 = d;
    p->f158 = 0xA000;

    if (p->f34 >= 0x1C8) {
        p->f54 = 0x14000;
        p->f10C = 0x14000;
        p->f44 = -0x78;
        p->f13C = 1;
        p->fF4 = 6;
    } else {
        p->f44 = 0;
        p->fF4 = 1;
    }

    p->f48 = 0;
    p->f4C = 0;
    p->f78 = 0;
    p->f7C = 0;
    p->f80 = 0;
    p->f124 = 0;
    p->f128 = 0;
    p->f12C = 0;
}

int func_80051084(Actor *p, int a)
{
    V16 pos;
    int s2, s3, base, half, v, r;

    p->fA0 |= 0x80000;

    switch (p->st[0]) {
    case 0:
        func_80050EF4(p, 0x14, 0xF000, 0x2B0);
        func_80032394(&p->vx, 0x78, 0x15, 0x100);
        p->st[0] = 1;
        break;
    case 1:
        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, a);
        p->f44 = 0;
        if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            if (a)
                s3 = 0xF0;
            else
                s3 = 0xB4;
            func_800327F4(&p->vx, s3, 0xC8, 0x20);
            func_80032394(&p->vx, 0x78, 9, 0);
            func_80027280(0x26, 0x4D, &p->vx);
            p->st[0] = 0;
            return 1;
        }
        if (D_800B84E0 & 8)
            func_80027280(0x25, 0x35, &p->vx);
        if (a) {
            s2 = 0x12C;
            s3 = 0x64;
        } else {
            s3 = 0x32;
            s2 = 0x64;
        }
        base = 0x8000;
        r = rand();
        v = (r / (base / s3)) % s3;
        pos = *(V16 *)&p->vx;
        s3 += v;
        r = rand();
        base = base / s2;
        v = (r / base) % s2;
        half = s2 >> 1;
        pos.w[0] += (v - half) << 11;
        r = rand();
        v = (r / base) % s2;
        pos.w[1] += (v - half) << 11;
        r = rand();
        v = (r / base) % s2;
        pos.w[2] += (v - half) << 11;
        if (p->fEC & 1)
            func_800327F4(pos.w, s3, 0xF8, 0x20);
        else
            func_800327F4(pos.w, s3, 0xF8, 2);
        break;
    }
    return 0;
}

/* Two-state update of p (state in p->st[0]): state 0 sets it up, state 1
   moves it each frame and returns 1 when it resets to state 0. */
int func_8005134C(Actor *p)
{
    int t;
    int off;

    p->fA0 |= 0x80000;
    switch (p->st[0]) {
    case 0:
        func_80050EF4(p, 0x4B, 0xF000, 0x2B0);
        func_80032394(&p->vx, 0x78, 0x15, 0x100);
        func_80032394(&p->vx, 0x78, 0x3, 0);
        t = rand();
        p->st[0] = 1;
        *(int *)((u8 *)p + 0x7C) = t / 10922 % 3 - 1;
        break;
    case 1:
        func_80050488((u8 *)p);
        *(int *)((u8 *)p + 0x44) = 0;
        if (*(int *)((u8 *)p + 0x68) >= -0x31B)
            *(int *)((u8 *)p + 0x68) -= p->f134;
        if (p->f34 >= -0x31B)
            p->f34 -= (p->f134 + p->fF4) * 2;
        p->f4C = *(int *)((u8 *)p + 0x12C) += *(int *)((u8 *)p + 0x13C) * 2;
        if (p->f4C > 200)
            p->f4C = 200;
        if (p->f4C < -200)
            p->f4C = -200;
        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, 0);
        if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            func_800327F4(&p->vx, 0xB4, 0xC8, 0x20);
            func_80032394(&p->vx, 0x78, 0x9, 0x100);
            func_80027280(0x26, 0x4D, &p->vx);
            p->st[0] = 0;
            return 1;
        }
        if ((p->fEC & 3) != 0)
            return 0;
        if (D_800B84E0 & 8)
            func_80027280(0x25, 0x35, &p->vx);
        if (p->fF0 == 0) {
            off = rand() / 1638 % 20 + 0x14;
            if (rand() / 5461 % 6 == 0)
                func_800327F4(&p->vx, off, 0xC6, 0x10);
            else
                func_800327F4(&p->vx, off, 0xC6, 1);
        } else {
            off = rand() / 2730 % 12 + 0xC;
            if (rand() / 6553 % 5 == 0)
                func_800327F4(&p->vx, off, 0xC6, 1);
            else
                func_80032394(&p->vx, off, 0xC, 0);
        }
        return 0;
    }
    return 0;
}

/* Two-state update of p like func_8005134C with other constants: state 0
   sets it up, state 1 moves it each frame and returns 1 when it resets. */
int func_80051760(Actor *p)
{
    int i;
    int t;

    p->fA0 |= 0x80000;
    i = 0;
    switch (p->st[i]) {
    case 0:
        func_80050EF4(p, 0x78, 0x2800, 0xE2);
        {
            int r = rand();
            p->st[i] = 1;
            *(int *)((u8 *)p + 0x7C) = r / 10922 % 3 - 1;
        }
        break;
    case 1:
        func_80050488((u8 *)p);
        *(int *)((u8 *)p + 0x44) = 0;
        if (p->f34 >= -0x5A)
            p->f34 -= (p->f134 + p->fF4) * 2;
        if (abs(p->f3C) < 0x182) {
            p->f4C = *(int *)((u8 *)p + 0x12C) += *(int *)((u8 *)p + 0x13C);
            if (p->f4C > 0x10)
                p->f4C = 0x10;
            if (p->f4C < -0x10)
                p->f4C = -0x10;
        } else {
            int v = p->f4C;
            if (v < 0)
                p->f4C = v + 1;
            else if (v > 0)
                p->f4C = v - 1;
        }
        if (*(int *)((u8 *)p + 0x68) >= -0x5A)
            *(int *)((u8 *)p + 0x68) -= 4;
        if (p->f4C > 0)
            *(int *)((u8 *)p + 0x7C) = 2;
        if (p->f4C < 0)
            *(int *)((u8 *)p + 0x7C) = -2;
        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, 0);
        if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            func_800327F4(&p->vx, 0xA0, 0xC8, 0x20);
            func_80032394(&p->vx, 0x64, 0x9, 0x100);
            func_80027280(0x26, 0x4D, &p->vx);
            p->st[i] = 0;
            return 1;
        }
        if ((p->fEC & 3) != 0)
            return 0;
        if (p->fEC > 0x50) {
            func_80032394(&p->vx, rand() / 4681 % 7 + 7, 0x18, 0);
        } else if (p->fEC > 0x28) {
            if (D_800B84E0 & 8)
                func_80027280(0x25, 0x35, &p->vx);
            t = rand() / 2340 % 14 + 0xE;
            if (p->fEC & 4)
                func_800327F4(&p->vx, t, 0xC6, 1);
            else
                func_80032394(&p->vx, t, 0x12, 0);
        } else {
            t = rand() / 1170 % 28 + 0x1C;
            if (p->fEC & 4)
                func_800327F4(&p->vx, t, 0xC6, 0x10);
            else
                func_80032394(&p->vx, t, 0xC, 0);
        }
        return 0;
    }
    return 0;
}

/* Falling-actor update: steers and drops it each frame; when its timer runs
   out or its height passes func_80026EA8 it spawns the impact effects and
   returns 1, otherwise it may emit a trail effect below it. */
int func_80051BB8(Actor *p)
{
    V16 v;
    int i = 0;
    int a;
    int *pv;
    int q;
    int deg;

    p->fA0 |= 0x80000;

    switch (p->st[0]) {
    default:
        return 0;

    case 0:
        func_80050EF4(p, 0x5A, 0x4000, 0x100);
        *(int *)((char *)p + 0x48) = 0x1C;
        *(int *)((char *)p + 0x7C) = (rand() / 0x2AAA) % 3 - 1;
        p->st[0] = 1;
        break;

    case 1:
        func_80050488((u8 *)p);

        *(int *)((char *)p + 0x44) = 0;
        if (p->f34 >= -0x2C)
            p->f34 = p->f34 - (p->f134 + p->fF4) * 2;

        if (abs(p->f3C) < 0x182) {
            *(int *)((char *)p + 0x12C) = *(int *)((char *)p + 0x12C) + *(int *)((char *)p + 0x13C);
            p->f4C = *(int *)((char *)p + 0x12C);
            if (p->f4C > 0x10)
                p->f4C = 0x10;
            if (p->f4C < -0x10)
                p->f4C = -0x10;
        } else {
            if (p->f4C < 0)
                p->f4C = p->f4C + 1;
            else if (p->f4C > 0)
                p->f4C = p->f4C - 1;
        }

        a = *(int *)((char *)p + 0x68);
        if (a >= -0x154)
            *(int *)((char *)p + 0x68) = a - 2;

        if (p->f4C > 0)
            *(int *)((char *)p + 0x7C) = 2;
        if (p->f4C < 0)
            *(int *)((char *)p + 0x7C) = -2;

        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, 0);

        p->fEC = p->fEC - 1;
        if (p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            func_800327F4(&p->vx, 0xA0, 0xC8, 0x20);
            func_80032394(&p->vx, 0x64, 0x9, 0x100);
            func_80027280(0x26, 0x4D, &p->vx);
            p->st[i] = 0;
            return 1;
        }

        if (p->fEC & 3)
            return 0;

        if (D_800B84E0 & 8)
            func_80027280(0x25, 0x35, &p->vx);

        q = rand() / 0x555;
        v = *(V16 *)&p->vx;
        v.w[1] -= 0x19000;
        deg = q % 24 + 0x18;
        do {} while (0); /* FAKE(block): kept from the matched draft; purpose unknown; without it the function grows by 2 words */
        pv = (int *)&v;
        if (p->fEC & 4)
            func_800327F4(pv, deg, 0xC6, 0x10);
        else
            func_800327F4(pv, deg, 0xC6, 1);
        break;
    }

    return 0;
}

int func_80051F30(Actor *p)
{
    int lv;
    int t;
    int e;
    int *pos;
    VecI v;

    lv = 0;
    switch (p->st[lv]) {
    case 0:
        for (t = lv + 1; t < 4; t++)
            p->st[t] = 0;
        p->c8A = 9;
        p->f110 = 0x80;
        p->f108 = 0x1000;
        p->f158 = 0xA000;
        p->f128 = 0;
        if (p->f4C != 0) {
            if (p->f4C < 0)
                p->fF4 = -1;
            else
                p->fF4 = 1;
        } else {
            if (p->f3C < 0)
                p->fF4 = -1;
            else
                p->fF4 = 1;
        }
        pos = &p->vx;
        p->fEC = 0x96;
        p->fF0 = 0;
        p->f134 = -0x155 - p->f34;
        func_800327F4(pos, 0x50, 0xF0, 0x20);
        func_80032394(pos, 0x78, 0x15, 0x100);
        func_80032394(pos, 0x78, 3, 0);
        func_80027280(0x26, 0x41, pos);
        p->st[lv] = 1;
        break;
    case 1:
        func_80050488((u8 *)p);
        e = p->fEC;
        t = (e < 0x4B) ? 7 : 0xF;
        if ((e & t) == 0 && e < 100) {
            func_80032394(&p->vx, (0x96 - e) >> 1, 4, 0);
        } else if (rand() / 3276 % 10 == 0) {
            if (p->fEC < 100)
                func_80032394(&p->vx, (0x96 - p->fEC) >> 1, 4, 0);
            func_80027280(0x26, 0x23, &p->vx);
        }
        if ((p->fF0 & 1) == 0) {
            if (func_8004C5E4(p, 1, 0x38E, 1))
                p->fF0 |= 1;
        }
        if ((p->fEC & 3) == 0) {
            p->f4C += p->fF4;
            if (p->f4C > 4)
                p->f4C = 4;
            if (p->f4C < -4)
                p->f4C = -4;
        }
        t = p->f3C + p->f4C;
        p->f3C = t;
        if (t < -0x800)
            p->f3C = t + 0x1000;
        else if (t >= 0x800)
            p->f3C = t - 0x1000;
        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, 1);
        if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            pos = &p->vx;
            func_800327F4(pos, 0xC8, 0x78, 0x20);
            func_80032394(pos, 0x78, 0x10, 0x100);
            func_80027280(0x25, 0x4D, pos);
            p->st[lv] = 0;
            return 1;
        }
        if (p->fEC & 1) {
            v = *(VecI *)&p->vx;
            v.vx += (rand() / 218 % 150 - 75) << 11;
            v.vy += (rand() / 218 % 150 - 75) << 11;
            v.vz += (rand() / 218 % 150 - 75) << 11;
            func_800327F4(&v.vx, rand() / 1365 % 24 + 0x18, 0xC6, 1);
        }
        break;
    }
    p->fA0 &= ~0x10000;
    return 0;
}

/* Actor state handler: state 0 sets up a 0xD2-frame countdown and effects;
   state 1 runs it, spawning effects from the per-variant point tables, and
   returns 1 when it ends. x selects the point table. */
int func_80052498(Actor *p, int x)
{
    int k = 0;
    V16x4 a0 = D_8001869C;
    V16x2 b0 = D_800186DC;
    V16x4 a1 = D_800186FC;
    V16x2 b1 = D_8001873C;
    V16x4 a2 = D_8001875C;
    V16x2 b2 = D_8001879C;
    Cnt6 cnt = D_800187BC;
    V16 *tab[6] = { a0.v, b0.v, a1.v, b1.v, a2.v, b2.v };
    int s;
    int m;
    int i;

    s = p->st[k];
    switch (s) {
    case 0:
        for (i = k + 1; i < 4; i++)
            p->st[i] = 0;
        p->c8A = 9;
        p->f110 = 0x80;
        p->f108 = 0x1000;
        p->f158 = 0xA000;
        p->f128 = 0;
        if (p->f4C != 0) {
            p->fF4 = p->f4C < 0 ? -1 : 1;
        } else {
            if (p->f3C < 0) p->fF4 = -1; else p->fF4 = 1;
        }
        p->fEC = 0xD2;
        p->f134 = -0xAA - p->f34;
        p->fF0 = (D_800B8230 & 0xF) << 4;
        func_800327F4(&p->vx, 0x50, 0xF0, 0x20);
        func_80032394(&p->vx, 0x78, 0x15, 0x100);
        func_80032394(&p->vx, 0x78, 3, 0);
        func_80027280(0x26, 0x41, &p->vx);
        p->st[k] = 1;
        break;
    case 1: {
        V16 dir;
        int pos[3];
        int pad[22]; /* FAKE(pad): frame size */
        int old, step;
        V16 *base;

        if (p->fEC < 7)
            func_8005092C(p, (p->fEC << 12) >> 3, 1);
        if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
            func_800327F4(&p->vx, 0xC8, 0x78, 0x20);
            func_80032394(&p->vx, 0x78, 0x10, 0x100);
            func_80027280(0x25, 0x4D, &p->vx);
            p->st[k] = 0;
            return 1;
        }
        func_80050488((u8 *)p);
        dir = *(V16 *)D_800187D4;
        i = 0xB8 - p->fEC;
        base = tab[x];
        step = 0x69 / cnt.n[x];
        if (i >= 0) {
            i = i / step;
            if (i >= 8)
                i = 7;
            old = p->fF0;
            p->fF0 = old | (s << i);
            if (old != p->fF0) {
                func_8004BEB4(&p->vx, base[i & (cnt.n[x] - 1)].w, dir.w, pos);
                func_800327F4(pos, 0x19, 0xFF, 0x20);
                for (i = 0; i < 3; i++) {
                    pos[0] += (rand() / 682 % 48 - 0x18) << 11;
                    pos[1] += (rand() / 682 % 48 - 0x18) << 11;
                    pos[2] += (rand() / 682 % 48 - 0x18) << 11;
                    func_80031C9C(pos, 0, 0, 0x50000140);
                }
            }
        }
        i = (D_800B84E0 & 1) * 2;
        old = (cnt.n[x] - 2) + i;
        for (; i < old; i++) {
            m = 1 << i;
            if (p->fF0 & m) {
                func_8004BEB4(&p->vx, base[i].w, dir.w, pos);
                if (p->fF0 & (0x10 << i))
                    func_80032394(pos, 0xF, 0x40, 0);
                else
                    func_800327F4(pos, 0x14, 0x200, 1);
            }
        }
        i = 7;
        if (p->fEC < 0x69)
            i = 3;
        if (!(p->fEC & i) && p->fEC < 0xA0) {
            func_80027280(0x26, 0x23, &p->vx);
            if (rand() / 6553 % 5 != 0)
                func_80032394(&p->vx, ((0xD2 - p->fEC) >> 2) + 0xA, 0x18, 0);
            else
                func_800327F4(&p->vx, (0xD2 - p->fEC) >> 2, 0x200, 0x20);
        }
        if (!(p->fF0 & 0x100) && func_8004C5E4(p, 1, 0x155, 1) != 0)
            p->fF0 |= 0x100;
        if (!(p->fEC & 3)) {
            p->f4C += p->fF4;
            if (p->f4C > 2)
                p->f4C = 2;
            if (p->f4C < -2)
                p->f4C = -2;
        }
        p->f3C += p->f4C;
        if (p->f3C < -0x800)
            p->f3C += 0x1000;
        else if (p->f3C >= 0x800)
            /* FAKE(dead): the k term is always 0 and is folded away after life analysis; it
               only keeps k live to the end of this case (its register). */
            p->f3C -= 0x1000 + ((k << 1) & 1);
        break;
    }
    }
    p->fA0 &= ~0x10000;
    return 0;
}

/* Two-state actor step (st[0]): starts a falling effect, then moves it each
   frame and spawns sparks every 8th; returns 1 when it ends. */
int func_80052D58(Actor *p)
{
    V16 v;
    int i = 0;
    int j;

    switch (p->st[0]) {
    case 0: {
        int *pv;
        j = 1;
        do {
            p->st[j] = 0;
            j++;
        } while (j < 4);
        pv = &p->vx;
        p->f128 = 0;
        p->fEC = 0x96;
        p->fF0 = 0;
        func_800327F4(pv, 0x50, 0xF0, 0x20);
        func_80032394(pv, 0x78, 0x15, 0x100);
        func_80027280(0x26, 0x41, pv);
        p->f48 = 8;
        p->f148 = 0x5000;
        p->f138 = ((D_800B84E0 & 7) + 1) << 4;
        p->st[i] = 1;
        break;
    }
    case 1:
    p->f38 += p->f48;
    if (p->f38 < -0x800)
        p->f38 += 0x1000;
    else if (p->f38 >= 0x800)
        p->f38 -= 0x1000;
    if (p->f48 < p->f138)
        p->f48 += 8;
    p->vy += p->f148;
    if (--p->fEC < 0 || func_80026EA8(&p->vx) < p->vy) {
        int *pv = &p->vx;
        func_800327F4(pv, 0x5A, 0x78, 0x20);
        func_80032394(pv, 0x78, 0x10, 0x100);
        func_80027280(0x25, 0x4D, pv);
        p->st[i] = 0;
        return 1;
    }
    if (p->fEC & 7)
        return 0;
    v = *(V16 *)&p->vx;
    v.w[0] += ((rand() / 409) % 80 - 40) << 11;
    v.w[2] += ((rand() / 409) % 80 - 40) << 11;
    func_800327F4(v.w, ((rand() / 2730) % 12) + 12, 0xC6, 1);
    break;
    }
    return 0;
}

int func_80053080(Actor *a0)
{
    char *self;
    int idx;
    int v;
    int t;
    int at;
    int w;
    int newEC;
    int k;

    self = (char *)a0;
    idx = 0;

    switch (*(short *)(self + 0xE4)) {
    case 0:
        for (at = 1; at < 4; at++)
            *(short *)(self + at * 2 + 0xE4) = 0;

        {
            char *sub = self + 0x24;

            *(int *)(self + 0x128) = 0;
            *(int *)(self + 0x48) = 0;
            *(int *)(self + 0xEC) = 0x1E;
            *(int *)(self + 0xF0) = 0;

            func_800327F4((int *)sub, 0x28, 0xF0, 0x20);
            func_80032394((int *)sub, 0x3C, 0x15, 0x100);
            func_80027280(0x26, 0x41, sub);

            *(int *)(self + 0x148) = *(int *)(self + 0x28);
            *(Q16_53080 *)(self + 0x134) = *(Q16_53080 *)(self + 0x34);

            *(short *)(self + idx * 2 + 0xE4) = 1;
        }
        break;

    case 1:
        v = *(int *)(self + 0x38) + *(int *)(self + 0x48);
        *(int *)(self + 0x38) = v;
        if (v < -0x800)
            *(int *)(self + 0x38) = v + 0x1000;
        else if (v >= 0x800)
            *(int *)(self + 0x38) = v - 0x1000;

        v = *(int *)(self + 0x48);
        if (v < *(int *)(self + 0x138))
            *(int *)(self + 0x48) = v + 8;

        k = -0x38400;
        t = *(int *)(self + 0xEC) - 0xF;
        at = abs(t);
        w = (0xF - at) << 5;

        *(int *)(self + 0x34) = *(int *)(self + 0x134) + w;

        newEC = *(int *)(self + 0xEC) - 1;
        *(int *)(self + 0xEC) = newEC;

        *(int *)(self + 0x3C) = *(int *)(self + 0x13C) + w;
        *(int *)(self + 0x28) = *(int *)(self + 0x148) + ((at * at) << 10) + k;

        if (newEC < 0) {
            char *sub = self + 0x24;

            func_800327F4((int *)sub, 0x2D, 0x78, 0x20);
            func_80032394((int *)sub, 0x3C, 0x10, 0x100);
            func_80027280(0x25, 0x4D, sub);

            *(int *)(self + 0x28) = *(int *)(self + 0x148);
            *(Q16_53080 *)(self + 0x34) = *(Q16_53080 *)(self + 0x134);

            *(short *)(self + idx * 2 + 0xE4) = 0;
            return 1;
        }

        if ((newEC & 3) != 0)
            return 0;

        func_800327F4((int *)(self + 0x24),
                      rand() / 2730 % 12 + 12, 0xC6, 1);
        break;
    }

    return 0;
}

int func_80053330(char *p, int arg1, int arg2, int arg3)
{
    int shift;
    int mode;
    int k;
    int vel[4];

    shift = arg2;
    k = 0;
    mode = *(short *)(p + 0xE4);

    switch (mode) {
    case 0:
        {
            int i;
            for (i = 1; i < 4; i++)
                *(short *)(p + 0xE4 + i * 2) = 0;
        }
        *(int *)(p + 0xEC) = arg1;
        *(short *)(p + 0xE4 + k * 2) = 1;
        break;
    case 1:
        {
            int c;
            int range;
            int r;

            c = *(int *)(p + 0xEC) - 1;
            *(int *)(p + 0xEC) = c;
            if (c < 0) {
                *(short *)(p + 0xE4) = 0;
                return 1;
            }

            shift = 3 - shift;

            if (arg3 & 1) {
                if (c % (0x30 >> shift) == 0) {
                    func_80032394((int *)(p + 0x24), 0xF0 >> shift,
                                  mode << shift, 0x300);
                }
            }

            if (arg3 & 2) {
                if (*(int *)(p + 0xEC) % (0x30 >> shift) == 0) {
                    func_80032394((int *)(p + 0x24), 0xF0 >> shift,
                                  1 << shift, 0x301);
                }
            }

            if (arg3 & 4) {
                if (*(int *)(p + 0xEC) % ((4 >> shift) + 9) != 0)
                    return 0;

                range = (0x190 >> shift) + 0xC8;

                *(V4_53330 *)vel = *(V4_53330 *)(p + 0x24);

                r = rand();
                vel[0] += ((r / (0x8000 / range)) % range - (range >> 1)) << 11;

                r = rand();
                vel[2] += ((r / (0x8000 / range)) % range - (range >> 1)) << 11;

                range = 0x64 >> shift;

                r = rand();
                func_800327F4(vel, (r / (0x8000 / range)) % range + 0x32,
                              (8 << shift) + 0x80, 0x20);
            }
        }
        break;
    default:
        return 0;
    }

    return 0;
}

/* Two-state step: state 0 clears the sub-states and starts a 30-frame
 * count in fEC; state 1 counts it down, calling func_800327F4 at a random
 * offset from the actor's position, and returns 1 when it runs out. */
int func_800535A0(Actor *p, int a)
{
    int rem1;
    int rem2;
    int n;
    int k = 0;
    int i;
    int span;
    int scale;
    int vec[4];

    switch (p->st[0]) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->fEC = 0x1E;
        func_800327F4(&p->vx, (a + 1) * 40, 0xF0, 0x20);
        func_80032394(&p->vx, (a + 1) * 50, 5, 0x300);
        func_80027280(0x26, 0x41, &p->vx);
        p->st[k] = 1;
        break;

    case 1:
        func_80050640(p, (p->fEC << 12) / 30, a);
        p->fEC = p->fEC - 1;
        if (p->fEC < 0) {
            func_80027280(0x26, 0x35, &p->vx);
            p->st[0] = 0;
            return 1;
        }

        n = (0x1E - p->fEC) / (4 - a) + 1;
        span = n << 7;
        rem1 = (rand() / (0x8000 / span)) % span;
        rem2 = (rand() / (0x8000 / span)) % span;

        *(Vec4_535A0 *)vec = *(Vec4_535A0 *)&p->vx;

        span = n << 6;
        rem1 -= span;
        rem2 -= span;

        if (D_800B84E0 & 1) {
            scale = 0x20;
        } else if (a < 3 || p->fEC < 15) {
            scale = 1;
        } else {
            scale = 0x10;
        }

        vec[0] += rem1 << 11;
        vec[2] += rem2 << 11;

        n = (p->fEC + 3) / (4 - a) + 1;
        func_800327F4(vec,
                       (rand() / (0x8000 / (n << 2))) % (n << 2) + (n << 3),
                       0xC6, scale);
        return 0;
    }

    return 0;
}

/* Two-state actor step (st[0]): starts the effect at the actor position,
   then counts fEC down and spawns one at a random offset per frame; returns
   1 when the count runs out. */
int func_80053868(Actor *p, int idx)
{
    V16 v;
    int i = 0;
    int j;
    int half;
    int flag;
    int period, k, x1, t;
    int *pv;

    switch (p->st[0]) {
    case 0:
        j = 1;
        do {
            p->st[j] = 0;
            j++;
        } while (j < 4);

        pv = &p->vx;
        p->fEC = 0x11;
        func_800327F4(pv, 45 * (idx + 1), 0xF0, 0x20);
        func_80032394(pv, 55 * (idx + 1), 5, 0x300);
        func_80027280(0x26, 0x41, pv);
        p->st[i] = 1;
        break;

    case 1:
        func_80050640(p, (p->fEC << 12) / 17, idx);
        if (--p->fEC < 0) {
            func_80027280(0x26, 0x35, &p->vx);
            p->st[0] = 0;
            return 1;
        }

        period = 120 * idx + 60;
        t = rand();
        k = 0x8000 / period;
        x1 = (t / k) % period;
        half = period >> 1;
        x1 -= half;
        t = rand();
        v = *(V16 *)&p->vx;
        v.w[0] += x1 << 11;
        v.w[2] += ((t / k) % period - half) << 11;

        if ((D_800B84E0 & 1) || idx >= 3)
            flag = 16;
        else
            flag = 1;

        period = 10 * idx + 15;
        t = (p->fEC - 17) * period;
        period = 120 / (4 - idx);
        v.w[1] += t << 11;
        t = rand();
        func_800327F4(v.w, (t / (0x8000 / period)) % period + period, 0xC6, flag);
        break;
    }
    return 0;
}

/* Two-state actor step (st[0]): starts a scattering effect, then counts fEC
   down and spawns a spark at a random offset when bit 0 of the frame counter
   is set; returns 1 when the count runs out. */
int func_80053B18(Actor *p, int idx)
{
    V16 v;
    int i = 0;
    int j;
    int *pv;
    int n;
    int d, base, half;
    int x, z, y, fp, t;

    switch (p->st[0]) {
    case 0:
        j = 1;
        do {
            p->st[j] = 0;
            j++;
        } while (j < 4);
        pv = &p->vx;
        n = idx + 1;
        p->fEC = 10;
        func_800327F4(pv, 55 * n, 0xF0, 0x20);
        func_80032394(pv, 45 * n, 5, 0x100);
        if (D_800B84E0 >= 0x15)
            func_80027280(0x26, 0x41, pv);
        p->st[i] = 1;
        break;

    case 1:
        func_80050640(p, (p->fEC << 12) / 10, idx);
        if (--p->fEC < 0) {
            int *q = &p->vx;
            func_800327F4(q, 60 * (idx + 1), 0x96, 0x20);
            if (D_800B84E0 >= 0x15)
                func_80027280(0x26, 0x35, q);
            p->st[0] = 0;
            return 1;
        }
        if (D_800B84E0 & 1) {
            d = 100 * idx + 0x78;
            t = rand();
            base = 0x8000 / d;
            x = (t / base) % d;
            half = d >> 1;
            x -= half;
            z = (rand() / base) % d - half;
            y = (rand() / base) % d;
            fp = 0x20;
            v = *(V16 *)&p->vx;
            v.w[0] += x << 11;
            v.w[2] += z << 11;
            d = y - half;
            v.w[1] += d << 11;
            if (D_800B84E0 & 2)
                fp = 2;
            d = 120 / (4 - idx);
            func_800327F4(v.w, (rand() / (0x8000 / d)) % d + d, 0xE6, fp);
        }
        break;
    }
    return 0;
}

/* State 0 clears the other state shorts, sets a countdown of 7 and sets up
   the effects at the position for a; state 1 calls func_80050640 with the
   countdown scaled to 0..0x1000 and returns 1 once it has run out. */
int func_80053E40(Actor *p, int a)
{
    int n = 0;
    int i;
    int *v;
    int k;

    switch (p->st[n]) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        v = &p->vx;
        k = (a + 1) * 25;
        p->fEC = 7;
        func_800327F4(v, k, 0xF0, 0x20);
        func_80032394(v, k, 5, 0x100);
        func_80027280(0x26, 0x41, v);
        p->st[n] = 1;
        break;
    case 1:
        func_80050640(p, (p->fEC << 12) / 7, a);
        if (--p->fEC < 0) {
            p->st[0] = 0;
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 0;
}

int func_80053F7C(T47C60 *p) {
    int r, i, j;
    char *e = D_800B8138 + *(short *)((char *)p + 0x94) * 52;
    r = 0;
    j = 0;
    switch (p->b[0]) {
    case 0:
        for (i = 1; i < 4; i++) p->b[i] = 0;
        *(int *)((char *)p + 0x44) = 0;
        *(int *)((char *)p + 0x4C) = 0;
        p->b[j] = 1;
        break;
    case 1:
        if (func_8004CF84((int)p, *(int *)(e + 0x18), 3)) p->b[0] = 2;
        break;
    case 2:
        p->b[0] = 0;
        r = 1;
        break;
    }
    return r;
}

/* Six-state approach of an actor toward the point v (offset, turn and
   close-in steps, then a countdown); returns 1 once flag 4 of fF0 is set. */
int func_8005406C(char *p, int v)
{
    char *rec;
    unsigned int t0;
    int i;
    int j;
    V16 out;
    int pad[2]; /* FAKE(pad): frame size */
    int z;

    rec = D_800B8138 + *(short *)(p + 0x94) * 0x34;
    t0 = ((unsigned int *)v)[1];
    i = 0;
    if (*(int *)(rec + 0x28) < t0)
        t0 = *(int *)(rec + 0x28);
    if (t0 < *(int *)(rec + 0x2C))
        t0 = *(int *)(rec + 0x2C);

    switch (*(short *)(p + 0xE4)) {
    case 0:
        for (j = i + 1; j < 4; j++)
            *(short *)(p + j * 2 + 0xE4) = 0;
        *(int *)(p + 0xF0) = 0;
        *(short *)(p + i * 2 + 0xE4) = 1;
        break;
    case 1:
        *(int *)(p + 0xF0) = 0;
        *(int *)(p + 0xEC) = 0x78;
        if (abs(*(int *)(p + 0x28) - t0) <= 0x63FFF) {
            if (func_800265A4((int *)(p + 0x24), (int *)v) < 0x2710) {
                *(int *)(p + 0x44) = 0;
                *(int *)(p + 0x4C) = 0;
                *(short *)(p + i * 2 + 0xE4) = 4;
                break;
            }
        }
        *(short *)(p + i * 2 + 0xE4) = 2;
        break;
    case 2:
        A->f144 = ((int *)v)[0] - A->vx;
        A->f148 = ((int *)v)[1] - A->vy;
        z = A->vz;
        *(int *)(p + 0x14C) = ((int *)v)[2] - z;
        A->f148 = t0 - A->vy;
        ((void (*)(void *, void *, void *, int))func_8004B8E0)(p + 0x24, (void *)v, &out, z);
        *(V16 *)(p + 0x134) = out;
        if (abs(*(int *)(p + 0x138)) < 0x2D)
            *(int *)(p + 0xF0) |= 2;
        if (abs(*(int *)(p + 0x148)) <= 0x63FFF)
            *(int *)(p + 0xF0) |= 1;
        *(short *)(p + i * 2 + 0xE4) = 3;
        break;
    case 3:
        if (!(*(int *)(p + 0xF0) & 2)) {
            if (func_8004D300((Actor *)p, 1, *(int *)(rec + 0x1C), *(int *)(rec + 0x14), *(int *)(rec + 0x20))) {
                *(int *)(p + 0x44) = 0;
                *(int *)(p + 0x4C) = 0;
                *(int *)(p + 0xF0) |= 2;
            }
        }
        if (!(*(int *)(p + 0xF0) & 1)) {
            if (func_8004C940(p, 2, *(int *)(rec + 0x10), *(int *)(rec + 0x18))) {
                *(int *)(p + 0xF0) |= 1;
            }
        }
        if ((*(int *)(p + 0xF0) & 3) == 3) {
            *(int *)(p + 0x44) = 0;
            *(int *)(p + 0x4C) = 0;
            *(short *)(p + i * 2 + 0xE4) = 4;
        }
        break;
    case 4:
        if (func_8004CF84((int)p, *(int *)(rec + 0x18), 8))
            *(short *)(p + i * 2 + 0xE4) = 5;
        break;
    case 5:
        if (*(int *)(p + 0xEC) <= 0) {
            *(short *)(p + i * 2 + 0xE4) = 1;
            *(int *)(p + 0xF0) |= 4;
        } else
            *(int *)(p + 0xEC) = *(int *)(p + 0xEC) - 1;
        break;
    }
    if (A->fF0 & 4)
        return 1;
    return 0;
}

/* Three-step state sequence on the state short at 0xE4: picks a target position
 * from the record and the entry in D_800BC790, runs func_80050024, then counts
 * down the timer at 0xEC and returns 1 when it expires. */
int func_800543B8(int pad)
{
    Actor *p = (Actor *)pad;
    char *s3;
    char *q;
    int *s1;
    int s4;
    int i;
    int val;
    int tmp;
    int buf[6];
    int state;

    s3 = D_800B8138 + p->s94 * 52;
    q = D_800B7F24 + p->s8C * 88;
    state = p->st[0];
    s4 = 0;

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->fF0 = 0;
        p->fEC = 0x78;
        i = *(int *)(q + 4);
        if (i < 0)
            i = 0;
        s1 = D_800BC790[i];
        func_8004B8E0((S8004B8E0 *)&p->vx, (S8004B8E0 *)((char *)s1 + 0x24), (T8004B8E0 *)buf);
        p->f138 = buf[1];
        val = func_80026EA8(&p->vx);
        tmp = s1[10];
        if (tmp < val)
            val = tmp;
        tmp = *(int *)(s3 + 0x28);
        if ((unsigned)tmp < (unsigned)val)
            val = tmp;
        tmp = *(int *)(s3 + 0x2C);
        if ((unsigned)val < (unsigned)tmp)
            val = tmp;
        p->c8A = 9;
        p->f110 = 0x200;
        p->f158 = 0;
        p->f148 = val - p->vy;
        p->st[s4] = 1;
        break;
    case 1:
        if (func_80050024((int)p, 1, 0xE, 0x4000))
            p->st[0] = 2;
        break;
    case 2:
        if (p->fEC > 0) {
            p->fEC = p->fEC - 1;
        } else {
            p->st[0] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Six-state actor step (st[0]) toward the D_800BC790[k] record: sets the
   f144..f14C offsets clamped to the limits of the actor record, then waits
   on func_8004C940, func_8004B8E0, func_8004D300 and the fEC count.
   Returns the new state. */
short func_800545A4(char *p, int k)
{
    struct W { int a; int b; int c; int d; } w;
    int r[4];
    int pad[2]; /* FAKE(pad): unused; part of the frame */
    int i;
    int state;
    int idx;
    char *s1;
    char *tbl;
    int t;

    idx = A->s94;
    state = A->st[0];
    i = 0;
    tbl = (char *)D_800BC790[k];
    s1 = D_800B8138 + idx * 52;

    switch (state) {
    case 0:
        for (t = i + 1; t < 4; t++)
            A->st[t] = 0;
        A->st[i] = 1;
        break;

    case 1:
        w = *(struct W *)(tbl + 0x24);
        if ((unsigned int)w.b > *(unsigned int *)(s1 + 0x28))
            w.b = *(unsigned int *)(s1 + 0x28);
        if ((unsigned int)w.b < *(unsigned int *)(s1 + 0x2C))
            w.b = *(unsigned int *)(s1 + 0x2C);

        A->f144 = w.a - A->vx;
        A->f148 = w.b - A->vy;
        *(int *)(p + 0x14C) = w.c - A->vz;
        A->fEC = 2;

        if (abs(A->f148) > 0x64000) {
            A->f4C = 0;
            A->st[i] = 2;
        } else {
            A->st[i] = 3;
        }
        break;

    case 2:
        if (func_8004C940(p, 1, *(int *)(s1 + 0x10), *(int *)(s1 + 0x18)))
            A->st[i] = 3;

        func_8004CFD0((int)p, *(int *)(s1 + 0x20));
        break;

    case 3:
        func_8004B8E0((S8004B8E0 *)(p + 0x24), (S8004B8E0 *)(tbl + 0x24), (T8004B8E0 *)r);

        *(struct W *)&A->f134 = *(struct W *)r;

        if (abs(A->f138) < 0x2E)
            A->st[i] = 5;
        else
            A->st[i] = 4;
        break;

    case 4:
        if (func_8004D300((Actor *)p, 1, *(int *)(s1 + 0x1C), *(int *)(s1 + 0x14),
                          *(int *)(s1 + 0x20)))
            A->st[i] = 5;
        break;

    case 5:
        if (A->fEC <= 0)
            A->st[i] = 1;
        else
            A->fEC--;
        break;
    }

    return A->st[i];
}

/* Two-state step: state 0 clears the other states and enters 1; state 1 clamps the target height between two limits of record 0x94 and starts the move at func_8004C160. */
int func_80054840(Actor *p) {
    int i = 0;
    int k;
    unsigned lim;
    S58 *e;
    int *f;
    switch (p->st[0]) {
    case 0:
        for (k = 1; k < 4; k++) p->st[k] = 0;
        p->st[i] = 1;
        return 0;
    case 1:
        e = (S58 *)D_800B7F24 + *(short *)((char *)p + 0x8C);
        lim = *(unsigned *)((char *)D_800BC790[e->f[1]] + 0x28);
        f = (int *)(D_800B8138 + *(short *)((char *)p + 0x94) * 0x34);
        if ((unsigned)f[10] < lim) lim = f[10];
        if (lim < (unsigned)f[11]) lim = f[11];
        return func_8004C160(p, 1, &e->f[7], lim - p->vy, f[4], f[6], f[7], f[5], f[8]);
    }
    return 0;
}

int func_80054988(char *p) {
    S54988 *self = (S54988 *)p;
    S54988b *s1;
    int a1;
    int st;
    unsigned int v;
    unsigned int k;
    unsigned int d;

    s1 = (S54988b *)(D_800B8138 + self->f94 * 52);
    st = self->fe4;
    a1 = 0;

    switch (st) {
    case 0:
        v = self->f28;
        if (v < s1->f28) {
            if (s1->f2c < v) {
                return 1;
            }
        }
        if (s1->f28 < v) {
            /* FAKE(var): the constant in a local of its own keeps v + k as an addition */
            k = 0x1F4000;
            self->f148 = s1->f28 - (v + k);
        } else {
            d = v + 0xFFE0C000;
            self->f148 = s1->f2c - d;
        }
        self->f44 = 0;
        self->f4c = 0;
        (&self->fe4)[a1] = 1;
        break;
    case 1: {
        int s2 = s1->f18;
        a1 = s1->f20;
        if (s2 == 0) {
            s2 = 1;
        }
        if (a1 == 0) {
            a1 = 1;
        }
        if (func_8004CFD0((int)self, a1) != 0) {
            self->f4c = 0;
            self->fe4 = 2;
        }
        func_8004D13C((int)self, s2);
        break;
    }
    case 2:
        if (func_8004C940((int)self, 1, s1->f10, s1->f18) != 0) {
            self->fe4 = 0;
        }
        a1 = s1->f20;
        func_8004CFD0((int)self, a1);
        break;
    }
    return 0;
}

int func_80054B1C(char *p, int v)
{
    char *r;
    short state;
    int ret = 0;
    int idx;
    int i;

    r = D_800B8138 + ((struct S54_ *)p)->f94 * 52;
    state = ((struct S54_ *)p)->state[0];
    idx = 0;

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            ((struct S54_ *)p)->state[i] = 0;
        ((struct S54_ *)p)->fEC = v;
        ((struct S54_ *)p)->f44 = 0;
        ((struct S54_ *)p)->f4C = 0;
        ((struct S54_ *)p)->state[idx] = 1;
        break;
    case 1:
        if (func_8004CFD0((int)p, *(int *)(r + 0x20)) != 0)
            ((struct S54_ *)p)->state[0] = 2;
        if (((struct S54_ *)p)->f28 > *(unsigned *)(r + 0x28)
            || ((struct S54_ *)p)->f28 < *(unsigned *)(r + 0x2C))
            func_8004D13C((int)p, *(int *)(r + 0x18));
        break;
    case 2:
        if (((struct S54_ *)p)->fEC <= 0) {
            ((struct S54_ *)p)->state[0] = 0;
            ret = 1;
        } else {
            ((struct S54_ *)p)->fEC = ((struct S54_ *)p)->fEC - 1;
        }
        break;
    }

    return ret;
}

/* Five-state step: clamps a/b/e and picks the entry speed from the
 * D_800B8138 record, then advances p->st[0] through 1..4; returns 1 in
 * state 4. */
int func_80054C6C(Actor *p, int a, int b, int c, int d, int e)
{
    int result = 0;
    int slot = 0;
    int dy = p->vy;
    char *entry = D_800B8138 + 52 * *(short *)((char *)p + 0x94);
    int a2, a3, t, k;
    int diff = dy - func_80026EA8(&p->vx);

    switch (p->st[0]) {
    case 0:
        for (a2 = slot + 1; a2 < 4; a2++)
            p->st[a2] = 0;
        SETST(1);
        dy = p->vy;
        if (*(unsigned int *)(entry + 0x28) < (unsigned int)dy ||
            (int)0xFF92A000 < diff) {
            b = 0xAA;
            if (a >= 0xE4)
                a = 0xE3;
            if (a < -0xE3)
                a = -0xE3;
            e = 0x69;
            SETST(2);
        } else if (dy < *(unsigned int *)(entry + 0x2C)) {
            b = -0xAA;
            if (a >= 0xE4)
                a = 0xE3;
            if (a < -0xE3)
                a = -0xE3;
            e = 0x50;
            SETST(2);
        }
        p->f13C = a;
        p->f134 = b;
        p->f154 = e;
        break;
    case 1:
        if ((int)0xFF92A000 < diff) {
            SETST(0);
            break;
        }
        a2 = (unsigned int)(*(int *)(entry + 0x18) * d) >> 12;
        a3 = (unsigned int)(*(int *)(entry + 0x20) * c) >> 12;
        if (a2 == 0)
            a2 = 1;
        if (a3 == 0)
            a3 = 1;
        if (!func_8004DA70((char *)p, 1, a2, a3))
            break;
        SETSPEED()
        break;
    case 2:
        if (!func_8004DA70((char *)p, 1, 0xC, 0x1B))
            break;
        SETSPEED()
        break;
    case 3:
        a2 = *(int *)(entry + 0x10);
        a3 = *(int *)(entry + 0x18);
        if (a2 == 0)
            a2 = 1;
        if (a3 == 0)
            a3 = 1;
        if (func_8004C940(p, 1, a2, a3))
            SETST(4);
        a3 = (unsigned int)(*(int *)(entry + 0x20) * c) >> 12;
        if (a3 == 0)
            a3 = 1;
        func_8004CFD0((int)p, a3);
        break;
    case 4:
        SETST(0);
        result = 1;
        break;
    }
    return result;
}

int func_80054FA4(u8 *s0, int a1, int a2)
{
    u8 *s1;
    int z;
    int i;
    int t;
    int flag;

    flag = 0;
    s1 = (u8 *)D_800B8138 + *(short *)(s0 + 0x94) * 52;
    z = 0;
    switch (*(short *)(s0 + 0xE4)) {
    case 0:
        i = 1;
        do {
            *(short *)(s0 + 0xE4 + i * 2) = 0;
            i++;
        } while (i < 4);
        *(int *)(s0 + 0xEC) = 0x1E;
        *(int *)(s0 + 0x44) = 0;
        *(short *)(s0 + z * 2 + 0xE4) = 1;
        break;
    case 1:
        func_8004D13C((int)s0, *(int *)(s1 + 0x18));
        i = (int)(((u32)(*(int *)(s1 + 0x20) * a2)) >> 12);
        if (i == 0)
            i = 1;
        if (func_8004DE20((int)s0, 1, i, a1)) {
            *(int *)(s0 + 0x4C) = 0;
            *(short *)(s0 + 0xE4) = 2;
        }
        break;
    case 2:
        t = *(int *)(s0 + 0xEC);
        if (t != 0)
            *(int *)(s0 + 0xEC) = t - 1;
        func_8004CFD0((int)s0, *(int *)(s1 + 0x20));
        if (*(int *)(s0 + 0xEC) == 0) {
            *(short *)(s0 + 0xE4) = 0;
            flag = 1;
        }
        break;
    }
    return flag;
}

/* Four-state step for an actor: 0 resets, 1 waits on func_8004CFD0 and
   picks state 2 or 3, 2 retries func_8004C940, 3 counts fEC down and
   returns 1 at the end. In case 1, t is read before it is set; the
   retail code reads the same uninitialised register. */
int func_80055118(Actor *p, int a1)
{
    char *rec;
    int t;
    int i;
    int idx;
    int ret;
    int state;

    ret = 0;
    rec = D_800B8138 + p->s94 * 52;
    state = p->st[0];
    idx = 0;
    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->fEC = 0x2D;
        p->f44 = 0;
        p->f4C = 0;
        p->st[idx] = 1;
        break;
    case 1:
        if (func_8004CFD0((int)p, *(int *)(rec + 0x20)) != 0) {
            unsigned a, b;
            int x, ns;
            a = *(unsigned *)(rec + 0x28);
            b = *(unsigned *)((char *)D_800BC790[0] + 0x28);
            if (a < b)
                b = a;
            a = *(unsigned *)(rec + 0x2C);
            if (b < a)
                b = a;
            x = p->vy;
            b = b - x;
            x = t >> 11;
            if (x < 0)
                x = -x;
            if (x < 0x12D) {
                ns = 3;
            } else {
                ns = 2;
                p->f148 = b;
            }
            p->st[0] = ns;
        }
        t = p->vy;
        if (*(unsigned *)(rec + 0x28) < (unsigned)t || (unsigned)t < *(unsigned *)(rec + 0x2C))
            func_8004D13C((int)p, *(int *)(rec + 0x18));
        break;
    case 2: {
        unsigned n;
        int k;
        n = ((unsigned)(*(int *)(rec + 0x18) * a1)) >> 12;
        k = *(int *)(rec + 0x10);
        if (n == 0)
            n = 1;
        if (func_8004C940((int)p, 1, k, n) != 0)
            p->st[0] = 3;
        break;
    }
    case 3:
        if (p->fEC <= 0) {
            p->st[0] = 0;
            ret = 1;
        } else {
            p->fEC = p->fEC - 1;
        }
        break;
    }
    return ret;
}

/* Five-state update of p (state in p->st[0]) using the 13-word entry
   p->s94 of D_800B8138: state 1 sets +0x134/+0x154 by flag and timer,
   state 2 sets +0x158 from the distance |dx|+|dy| capped at 0x800, state 3
   resets to 0 and returns 1; clears +0x18 when vy leaves its range. */
int func_80055324(Actor *p, int flag, int timer)
{
    int i = 0;
    int ret = 0;
    char *s2;
    int j;

    s2 = D_800B8138 + p->s94 * 52;

    switch (p->st[0]) {
    case 0:
        p->fA0 |= 1;
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->f44 = 0;
        p->f4C = 0;
        p->st[i] = 1;
        break;
    case 1:
        if (func_8004CF84((int)p, *(int *)(s2 + 0x18), *(int *)(s2 + 0x20))) {
            if (timer == 0)
                timer = 0xF;
            p->f13C = 0;
            if (flag) {
                p->f134 = 0x3C7;
                p->f154 = timer;
            } else {
                p->f134 = 0xEAA;
                p->f154 = 0;
            }
            p->c8A = 9;
            p->f110 = 0x800;
            p->f108 = 0x1000;
            p->f158 = *(int *)(s2 + 8);
            p->st[i] = 2;
        }
        break;
    case 2: {
        int c, r;
        if (func_8004DF98((char *)p, 1, *(int *)(s2 + 0x18), *(int *)(s2 + 0x20))) {
            p->st[i] = 3;
        } else if ((unsigned int)p->vy + 0x5DC0000 > 0x5FB4000) {
            p->st[i] = 4;
            p->f44 = 0;
            p->f4C = 0;
        }
        c = abs(p->f34 - p->f68) + abs(p->f38 - p->f6C);
        if (c > 0x800)
            c = 0x800;
        c = 0x800 - c;
        j = *(int *)(s2 + 4) - 0x9000;
        r = (c * j) >> 11;
        p->f158 = r;
        if (r < 0x3000)
            p->f158 = 0x3000;
        break;
    }
    case 3:
        ret = 1;
        p->fA0 &= ~1;
        p->st[i] = 0;
        break;
    case 4:
        if (func_8004CF84((int)p, 0xE, 0x18)) {
            p->st[i] = 3;
        }
        break;
    }

    if ((unsigned int)p->vy + 0x61A8000 > 0x61A8000)
        p->f18 = 0;
    return ret;
}

/* Five-state update of p (state in p->st[0]) using the 13-word entry
   p->s94 of D_800B8138: state 1 sets the +0x134/+0x13C/+0x154 values by a1,
   state 3 resets to 0 and returns 1; clears +0x18 when vy leaves its range. */
int func_800555D0(Actor *p, int a1)
{
    int *s1;
    int i;
    int ret;
    int t;
    int j;
    int idx;
    int st;

    ret = 0;
    idx = p->s94;
    i = 0;
    st = p->st[i];
    s1 = &((int *)D_800B8138)[idx * 13];

    switch (st) {
    case 0:
        p->fA0 |= 1;
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->f44 = 0;
        p->f4C = 0;
        p->st[i] = 1;
        break;
    case 1:
        func_8004CFD0((int)p, s1[8]);
        if (func_8004D13C((int)p, s1[6]) != 0) {
            switch (a1) {
            case 0:
                p->f134 = 0x4E3;
                p->f13C = -0x38E;
                p->f154 = 0xA;
                break;
            case 1:
                p->f134 = 0x671;
                p->f13C = -0x3C7;
                p->f154 = 0x14;
                break;
            case 2:
                p->f134 = 0x800;
                p->f13C = -0x400;
                p->f154 = 0x1E;
                break;
            case 3:
                p->f134 = 0x4E3;
                p->f13C = 0x38E;
                p->f154 = 0xA;
                break;
            case 4:
                p->f134 = 0x671;
                p->f13C = 0x3C7;
                p->f154 = 0x14;
                break;
            case 5:
            default:
                p->f134 = 0x800;
                p->f13C = 0x400;
                p->f154 = 0x1E;
                break;
            }
            t = p->f3C;
            if (t < 0)
                t = -t;
            if (t < 0x200)
                p->st[i] = 2;
        }
        break;
    case 2:
        if (func_8004E680((char *)p, 1, s1[6], s1[8]) != 0) {
            p->st[i] = 3;
        } else if ((unsigned int)(p->vy + 0x05DC0000) > 0x05FB4000u) {
            p->st[i] = 4;
            p->f44 = 0;
            p->f4C = 0;
        }
        break;
    case 3:
        ret = 1;
        p->fA0 &= ~1;
        p->st[i] = 0;
        break;
    case 4:
        if (func_8004CF84((int)p, 0xE, 0x18) != 0)
            p->st[i] = 3;
        break;
    }

    if ((unsigned int)(p->vy + 0x061A8000) > 0x061A8000u)
        p->f18 = 0;
    return ret;
}

int func_80055864(Ent55864 *e) {
    int ret = 0;
    int i = 0;
    Rec800B *rec;

    rec = (Rec800B *)(D_800B8138 + e->f94 * 52);

    switch (e->fE4[0]) {
    case 0:
        e->fA0 |= 1;
        {
            int j;
            for (j = i + 1; j < 4; j++)
                e->fE4[j] = 0;
        }
        e->f44 = 0;
        e->f4C = 0;
        e->fE4[i] = 1;
        break;
    case 1:
        if (func_8004CF84((int)e, rec->f18, rec->f20))
            e->fE4[i] = 2;
        break;
    case 2:
        if (func_8004EF50((char *)e, 1, rec->f18, 0x3C)) {
            e->fE4[i] = 3;
        } else if (0x5FB4000u < (unsigned)e->f28 + 0x5DC0000u) {
            e->fE4[i] = 4;
            e->f44 = 0;
            e->f4C = 0;
        }
        break;
    case 3:
        ret = 1;
        e->fA0 &= ~1;
        e->fE4[i] = 0;
        break;
    case 4:
        if (func_8004CF84((int)e, 0xE, 0x18))
            e->fE4[i] = 3;
        break;
    }

    if (0x61A8000u < (unsigned)e->f28 + 0x61A8000u)
        e->f18 = 0;

    return ret;
}

/* Five-state actor step (st[0]): reset, wait for func_8004CF84 and either
   set the f148 offset from the record limits and the tables (state 2) or
   go on, wait for func_8004C940, set f13C/f134 and wait for func_8004F3D8,
   then report 1 and reset. */
int func_80055A14(Actor *p, int a, int b)
{
    int tbl[12];
    SubObj *s1;
    int i = 0;
    int ret = 0;
    int j;
    int y;
    int t;
    int u;
    int st;
    int c;

    *(Vec16 *)&tbl[0] = *(Vec16 *)D_800187E4;
    *(Vec16 *)&tbl[4] = *(Vec16 *)D_800187F4;
    *(Vec16 *)&tbl[8] = *(Vec16 *)D_80018804;
    s1 = (SubObj *)(D_800B8138 + p->s94 * 52);
    st = p->st[i];

    switch (st) {
    case 0:
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->f44 = 0;
        p->f4C = 0;
        p->st[i] = 1;
    case 1:
        if (func_8004CF84((int)p, s1->a18, s1->a20) == 0)
            break;
        y = p->vy;
        t = func_80026EA8(&p->vx);
        t = (y - t) + tbl[8 + b];
        if (-0x6D6000 < t) {
            u = -0x6D6000 - t;
            p->f148 = u;
            p->st[i] = 2;
            break;
        }
        t = s1->a28 - tbl[8 + b];
        if ((unsigned)t < (unsigned)y) {
            u = t - y;
            p->f148 = u;
            p->st[i] = 2;
            break;
        }
        c = s1->a2C;
        if ((unsigned)y < (unsigned)(c + tbl[4 + b])) {
            p->f148 = c + tbl[8] - y;
            p->st[i] = 2;
            break;
        }
        p->f13C = a;
        p->f134 = tbl[b];
        p->fA0 |= 1;
        p->st[i] = 3;
        break;
    case 2:
        if (func_8004C940(p, 1, s1->a10, s1->a18)) {
            p->f13C = a;
            p->f134 = tbl[b];
            p->fA0 |= 1;
            p->st[i] = 3;
        }
        break;
    case 3:
        if (func_8004F3D8((char *)p, 1, s1->a18, s1->a20))
            p->st[i] = 4;
        break;
    case 4:
        ret = 1;
        p->fA0 &= ~1;
        p->st[i] = 0;
        break;
    }
    return ret;
}

/* Four-step sequence on the state short at 0xE4: sets a distance target at
 * 0x148 from the record's limits, runs func_8004C940 and then func_8004F788
 * with table values, and returns 1 when the last step is reached. */
int func_80055CF8(char *p, int a1, int a2)
{
    int ret = 0;
    int idx = 0;
    Three a = D_80018814;
    Three b = D_80018820;
    char *s1;
    int state;
    int i;

    s1 = D_800B8138 + *(short *)(p + 0x94) * 52;
    state = *(short *)(p + 0xE4);

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            *(short *)(p + 0xE4 + i * 2) = 0;

        *(int *)(p + 0x4C) = 0;
        *(int *)(p + 0x13C) = a1;

        {
            unsigned int t = *(unsigned int *)(s1 + 0x2C);

            unsigned int diff;
            if (*(unsigned int *)(p + 0x28) < t + 0x5DC000) {
                diff = *(unsigned int *)(p + 0x28) - 0x5DC000;
                *(int *)(p + 0x148) = t - diff;
                *(short *)(p + 0xE4 + idx * 2) = 1;
            } else {
                unsigned int k = -0x1F4000;
                t = *(unsigned int *)(s1 + 0x28);
                if (t + k < *(unsigned int *)(p + 0x28)) {
                    diff = *(unsigned int *)(p + 0x28) + 0x1F4000;
                    *(int *)(p + 0x148) = t - diff;
                    *(short *)(p + 0xE4 + idx * 2) = 1;
                } else {
                    *(short *)(p + 0xE4 + idx * 2) = 2;
                }
            }
        }
        break;

    case 1:
        func_8004CFD0((int)p, *(int *)(s1 + 0x20));
        if (func_8004C940(p, 1, *(int *)(s1 + 0x10), *(int *)(s1 + 0x18)))
            *(short *)(p + 0xE4) = 2;
        break;

    case 2:
        if (func_8004F788(p, 1, b.v[a2], a.v[a2]))
            *(short *)(p + 0xE4) = 3;
        break;

    case 3:
        *(short *)(p + 0xE4) = 0;
        ret = 1;
        break;
    }

    return ret;
}

/* Five-state actor step (st[0]): reset, wait for func_8004CF84 and set the
   f148 offset from the record limits, wait for func_8004C940, wait for
   func_8004FA10, then report 1 and reset. */
int func_80055EE0(Actor *p, int arg1, int arg2)
{
    int tbl1[4];
    int tbl2[4];
    SubObj *s2;
    int ret = 0;
    int idx = 0;
    int s3v;
    int t;
    int w;
    int d;
    int res;
    int i;
    int st;

    *(Tri *)tbl1 = *(Tri *)D_8001882C;
    *(Tri *)tbl2 = *(Tri *)D_80018838;
    s2 = (SubObj *)(D_800B8138 + p->s94 * 52);
    st = p->st[idx];
    switch (st) {
    case 0:
        for (i = idx + 1; i < 4; i++)
            p->st[i] = 0;
        p->f44 = 0;
        p->f4C = 0;
        p->st[idx] = 1;
        break;
    case 1:
        if (func_8004CF84((int)p, s2->a18, s2->a20) == 0)
            break;
        s3v = p->vy;
        p->f13C = arg1;
        p->st[idx] = 3;
        p->fA0 |= 1;
        do { /* FAKE(block): kept from the matched draft; purpose unknown */
        if (abs(arg1) < 0x400) {
            t = s3v - tbl2[arg2];
            w = s2->a2C;
            if ((unsigned)t >= (unsigned)w)
                return ret;
            w = t - w;
            t = s2->a28;
            if (t < (unsigned)(s3v - w))
                res = t - s3v;
            else
                res = -w;
        } else {
            arg1 = (int)&p->vx;
            func_80026EA8((int *)arg1);
            if ((unsigned)func_80026EA8((int *)arg1) < (unsigned)s2->a28)
                t = func_80026EA8((int *)arg1);
            else
                t = s2->a28;
            d = s3v + tbl2[arg2];
            if (t >= d)
                return ret;
            res = t - d;
        }
        p->f148 = res;
        } while (0);
        p->fA0 &= ~1;
        p->st[idx] = 2;
        break;
    case 2:
        if (func_8004C940(p, 1, s2->a10, s2->a18) == 0)
            break;
        p->fA0 |= 1;
        p->st[idx] = 3;
        break;
    case 3:
        i = s2->a20;
        if (i < 0x17)
            i = 0x17;
        if (func_8004FA10((char *)p, 1, tbl1[arg2], i) == 0)
            break;
        p->st[idx] = 4;
        break;
    case 4:
        ret = 1;
        p->fA0 &= ~1;
        p->st[idx] = 0;
        break;
    }
    return ret;
}

/* Four-step sequence on the state short at 0xE4: sets a distance target at
 * 0x148 from the record's limits, runs func_8004C940 and then func_8004FDC4
 * with table values, and returns 1 when the last step is reached. */
int func_800561BC(Actor *p, int a1, int a2)
{
    int ret = 0;
    int idx = 0;
    Three tab = D_80018844;
    char *s1;
    int state;
    int i;

    s1 = D_800B8138 + p->s94 * 52;
    state = p->st[0];

    switch (state) {
    case 0:
        p->fA0 |= 1;
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->f4C = 0;
        p->f13C = a1;
        {
            unsigned int t = *(unsigned int *)(s1 + 0x2C);
            unsigned int k = 0x802000;
            if ((unsigned)p->vy < t + k) {
                p->f148 = t - (p->vy - k);
                p->st[idx] = 1;
            } else {
                p->st[idx] = 2;
            }
        }
        break;
    case 1:
        func_8004CFD0((int)p, *(int *)(s1 + 0x20));
        if (func_8004C940((int)p, 1, *(int *)(s1 + 0x10), *(int *)(s1 + 0x18)))
            p->st[0] = 2;
        break;
    case 2:
        if (func_8004FDC4((int)p, 1, *(int *)(s1 + 0x18), tab.v[a2], *(int *)(s1 + 0x20)))
            p->st[0] = 3;
        break;
    case 3:
        ret = 1;
        p->fA0 &= ~1;
        p->st[0] = 0;
        break;
    }
    return ret;
}

int func_80056384(InStruct *arg0, Tail *arg1, int arg2, int arg3) {
    Big local;
    int result;
    int status;

    local.head = arg0->head;
    local.tail = *arg1;

    if (arg0->head.w[0] & 0x10000) {
        result = func_80059B70((void *)&local, arg2, arg3, 0x40000);
    } else if (func_8005A0F8((void *)arg0) != 0) {
        result = 0;
    } else {
        result = func_80059B70((void *)&local, arg2, arg3, 0x40000);
        func_8005A148((void *)arg0, result);
    }

    if (result < 0 || (arg0->head.w[0] & 0x40000)) {
        status = 2;
    } else {
        status = func_8005A148((void *)arg0, result);
    }

    if (!(arg0->head.w[0] & 0x10000) && arg0->fieldA0 < 0) {
        status = 2;
    }

    if (status == 2) {
        return -1;
    }
    return result;
}

/* Four-state actor step: tracks the target along its path; returns 1 when
 * the last state completes. */
int func_800564F4(char *p, int v)
{
    char *s1;
    char *s2;
    int s6, s5, s7;
    int idx;
    int i;
    unsigned int t;
    int c8C;

    idx = 0;
    c8C = A->s8C;
    s1 = D_800B8138 + A->s94 * 52;
    s2 = D_800B7F24 + c8C * 88;
    s6 = *(int *)(s1 + 0x1C);
    s5 = *(int *)(s1 + 0x20);
    s7 = *(int *)(s1 + 0x14);
    if (s6 < 4) s6 = 4;
    if (s5 < 8) s5 = 8;
    if (s7 < 0x200) s7 = 0x200;

    i = (D_800B84E0 + c8C) & 0xF;
    if (i == 0 || A->st[0] == 0)
        func_8004B8E0((S8004B8E0 *)(p + 0x24), (S8004B8E0 *)v, (T8004B8E0 *)(s2 + 0x1C));

    switch (A->st[idx]) {
    case 0:
        for (i = idx + 1; i < 4; i++)
            A->st[i] = 0;
        A->f44 = 0;
        A->f4C = 0;
        A->c8A = 1;
        t = *(unsigned int *)(v + 4);
        if (*(unsigned int *)(s1 + 0x28) < t) t = *(unsigned int *)(s1 + 0x28);
        if (t < *(unsigned int *)(s1 + 0x2C)) t = *(unsigned int *)(s1 + 0x2C);
        t -= A->vy;
        A->f138 = *(int *)(s2 + 0x20);
        A->f148 = t;
        A->st[idx] = 1;
        break;
    case 1:
        if (func_8004CF84((int)p, *(int *)(s1 + 0x18), *(int *)(s1 + 0x20)) == 0)
            return 0;
        if (*(int *)(s2 + 0x2C) < 0x1770 || abs(*(int *)(s2 + 0x20)) >= 0x239)
            SETST564(2);
        else
            SETST564(3);
        break;
    case 2:
        if (abs(*(int *)(s2 + 0x20)) < 0x11D)
            A->c8A = 1;
        else
            A->c8A = 2;
        if (A->f148 != 0 && func_8004C940(p, 2, *(int *)(s1 + 0x10), *(int *)(s1 + 0x18)) != 0)
            A->f148 = 0;
        if (A->f138 != 0) {
            if (func_8004D300((Actor *)p, 1, s6, s7, s5) != 0)
                A->f138 = 0;
            return 0;
        }
        A->c8A = 1;
        A->st[idx + 1] = 0;
        A->st[idx] = 3;
        break;
    case 3:
        t = *(unsigned int *)(v + 4);
        if (*(unsigned int *)(s1 + 0x28) < t) t = *(unsigned int *)(s1 + 0x28);
        if (t < *(unsigned int *)(s1 + 0x2C)) t = *(unsigned int *)(s1 + 0x2C);
        func_8004C160(A, 1, s2 + 0x1C, t - A->vy,
                      *(int *)(s1 + 0x10), *(int *)(s1 + 0x18), s6, s7, s5);
        if (*(int *)(s2 + 0x2C) < 0x1770) {
            A->f44 = 0;
            A->f4C = 0;
            A->st[idx] = 4;
        }
        break;
    case 4:
        if (func_8004CF84((int)p, *(int *)(s1 + 0x18), *(int *)(s1 + 0x20)) != 0) {
            SETST564(0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Six-state approach sequence toward the point v, with limits taken from
   the actor's D_800B8138 record (minimums 4, 8 and 0x200); returns 1 when
   the last state finishes, else 0. The state stores written through
   SETSTI weigh the state index as retail's register order needs. */
int func_8005689C(char *p, int v)
{
    int pad[6]; /* FAKE(pad): frame size */
    int a[4];
    int b[4];
    int *s;
    int *e;
    int *t;
    int lo, hi, sp, i, j, r, d;
    unsigned int y;

    t = (int *)v;
    i = 0;
    s = (int *)(D_800B8138 + *(short *)(p + 0x94) * 52);
    e = (int *)(D_800B7F24 + *(short *)(p + 0x8C) * 0x58);
    lo = s[7];
    hi = s[8];
    sp = s[5];
    if (lo < 4)
        lo = 4;
    if (hi < 8)
        hi = 8;
    if (sp < 0x200)
        sp = 0x200;
    j = (D_800B84E0 + *(short *)(p + 0x8C)) & 0xF;
    if (j == 0 || ST(i) == 0) {
        func_8004B8E0((S8004B8E0 *)(p + 0x24), (S8004B8E0 *)t, (T8004B8E0 *)(e + 12));
        a[0] = I(0x24);
        a[1] = 0;
        a[2] = I(0x2C);
        b[0] = t[0];
        b[1] = 0;
        b[2] = t[2];
        r = func_800265A4(a, b);
        if (e[16] < 0)
            r = -r;
        e[16] = r;
    }
    switch (ST(i)) {
    case 0:
        for (j = i + 1; j < 4; j++)
            ST(j) = 0;
        I(0x44) = 0;
        I(0x4C) = 0;
        p[0x8A] = 1;
        y = t[1];
        if ((unsigned)s[10] < y)
            y = s[10];
        if (y < (unsigned)s[11])
            y = s[11];
        y -= I(0x28);
        I(0x138) = e[13];
        I(0x148) = y;
        ST(i) = 1;
        break;
    case 1:
        if (func_8004CF84((int)p, s[6], s[8]))
            SETSTI(2);
        break;
    case 2:
        j = e[13];
        d = e[16];
        if (abs(j) < 0xEE && (unsigned)(d - 1) < 0x176F)
            j = -1;
        else {
            int m = abs(j) * 201600 / 4096;
            m += 0x1770;
            j = abs(d) < m;
        }
        if (j < 0) {
            I(0x44) = 0;
            I(0x4C) = 0;
            ST(i) = 5;
            break;
        }
        if (j != 0)
            return 0;
        SETSTI(3);
        break;
    case 3:
        if (abs(e[13]) < 0x11D)
            p[0x8A] = 1;
        else
            p[0x8A] = 2;
        if (I(0x148) != 0 && func_8004C940(p, 2, s[4], s[6]))
            I(0x148) = 0;
        if (I(0x138) != 0) {
            if (func_8004D300((Actor *)p, 1, lo, sp, hi))
                I(0x138) = 0;
            return 0;
        }
        p[0x8A] = 1;
        ST(i + 1) = 0;
        ST(i) = 4;
        break;
    case 4:
        y = t[1];
        if ((unsigned)s[10] < y)
            y = s[10];
        if (y < (unsigned)s[11])
            y = s[11];
        func_8004C160((Actor *)p, 1, e + 12, y - I(0x28), s[4], s[6], lo, sp, hi);
        if (e[16] < 0x1770) {
            I(0x44) = 0;
            I(0x4C) = 0;
            ST(i) = 5;
        }
        break;
    case 5:
        if (func_8004CF84((int)p, s[6], s[8])) {
            SETSTI(0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Three-state timer: state 0 arms it with v frames, state 1 counts down and
   every fourth frame spawns two effects at a random point near the actor,
   state 2 resets and returns 1. */
int func_80056CF4(char *arg, int v)
{
    int pos[4];
    int i;
    int j;

    i = 0;
    switch (AP->st[i]) {
    case 0:
        for (j = 1; j < 4; j++) {
            AP->st[j] = 0;
        }
        AP->c8A = 2;
        AP->fEC = v;
        AP->st[i] = 1;
        break;
    case 1:
        if (AP->fEC != 0) {
        if (((AP->s8C + D_800B84E0) & 3) == 0) {
            pos[0] = AP->vx - (AP->f58 << 4);
            pos[2] = AP->vz - (AP->f60 << 4);
            pos[0] += ((rand() / 10) % 6000 / 2 - 1500) << 11;
            pos[2] += ((rand() / 10) % 6000 / 2 - 1500) << 11;
            pos[1] = func_80026EA8(pos);
            pos[1] -= ((rand() / 109) % 300) << 11;
            if (((AP->s8C + D_800B84E0) & 0xF) == 0) {
                func_800327F4(pos, (rand() / 273) % 120 + 100, (rand() / 273) % 120 + 0x44, 0x20);
            } else {
                func_800327F4(pos, (rand() / 273) % 120 + 100, (rand() / 273) % 120 + 0x44, 2);
            }
            func_80032394(pos, 0xFA, 0x10, 0x100);
        }
        AP->fEC--;
        } else {
            AP->st[0] = 2;
        }
        break;
    case 2:
        AP->st[0] = 0;
        return 1;
    }
    return 0;
}

int func_800570E8(void *arg, int idx, int mode)
{
    char *a;
    char *s5;
    int s2;
    int v;
    int flag;
    int t;

    a = D_800B7F24 + AP->s8C * 0x58;
    s5 = (char *)D_800B8208 + AP->s92 * 0x1C;
    v = AP->a[idx];
    s2 = *(int *)(a + 4);

    switch (v) {
    case 0:
        flag = 2;
        if (s2 >= 0)
            func_8005AD9C((char *)arg);
        if (func_80059B2C(mode) == 0)
            return 1;
        if (mode == 0) {
            t = func_8005A0F8((char *)arg);
            if (t)
                flag = (t != 1);
        } else {
            flag = func_8005A148(arg, mode);
        }
        func_8005ACD4((char *)arg, mode);
        if (flag == 0) {
            AP->fB4 = *(unsigned short *)(s5 + 0x16);
            func_80047C60(arg, idx, 1);
        } else {
            AP->fB4 = *(unsigned short *)(s5 + 0x18);
            func_80047C60(arg, idx, 2);
        }
        break;
    case 1:
        flag = func_8005A9E0((char *)arg);
        if (flag == 0 || (D_800B84E0 & 0xF) == 0)
            flag = func_8005AAC0(arg, 1);
        if (flag != 0) {
            if (AP->fD4 != 0)
                AP->fD4 -= 1;
        }
        func_8005D940((char *)arg, idx + 1, s2);
        if (AP->fB4 % 10 == 0)
            func_8005AFA8((char *)arg, 10, 1);
        if (AP->fB4 != 0) {
            if (func_80059B2C(s2) != 0) {
                if (s2 != 0)
                    return 0;
                if (func_8005A0F8((char *)arg) == 1)
                    return 0;
            }
        }
        func_80047C60(arg, idx, 0);
        break;
    case 2:
        func_8005D940((char *)arg, idx + 1, s2);
        func_8005A9E0((char *)arg);
        if (AP->fB4 % 20 == 0)
            func_8005AFA8((char *)arg, 20, 1);
        if (AP->fB4 != 0) {
            if (func_80059B2C(s2) != 0) {
                if (func_8005AC88((char *)arg) == 0) {
                    if (s2 != 0)
                        return 0;
                    if (func_8005A0F8((char *)arg) != 1)
                        return 0;
                }
            }
        }
        func_80047C60(arg, idx, 0);
        break;
    case 3:
        return 1;
    default:
        break;
    }
    return 0;
}

/* In state 0 of p->a[n], tries func_8005689C with the position of entry j
   of D_800BC790 moved in y by -10000 or, without flag, by an offset from
   f2C of p's D_800B7F24 record, and on success calls func_80047C60(p, n, 1).
   Returns 1 in state 1, otherwise 0. */
int func_800573E8(Actor *p, int n, int j, int flag)
{
    Vec16 v;
    S58 *e;
    int d;
    unsigned int y;

    e = (S58 *)D_800B7F24 + p->s8C;
    v = *(Vec16 *)&((Actor *)D_800BC790[j])->vx;
    switch (p->a[n]) {
    case 0:
        d = -10000;
        if (flag == 0) {
            y = e->f[11];
            if (y > 0x67E8)
                d = 0x67E8;
            else {
                d = -3000;
                d = (int)(y << 12) / 13600 * d;
                d >>= 12;
                d -= 3000;
            }
        }
        v.vy += d;
        if (func_8005689C((char *)p, (int)&v)) {
            func_80047C60((T47C60 *)p, n, 1);
            return 0;
        }
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

int func_8005751C(T47C60 *p, int a1, int a2)
{
    char *q2;

    if ((*(short *)((char *)p + 0x8C) + D_800B84E0) % 12 == 0) {
        func_8005AFA8((char *)p, 0xC, 0);
    }

    switch (p->a[a1]) {
    case 0: {
        int tmp[4];
        int *bs;
        int next;
        int idx;
        int n;
        int v;
        int a2v;
        int flag;
        char *q;

        next = a1 + 1;
        bs = D_800BC790[a2];
        idx = *(short *)((char *)p + 0x8C);
        *(Tmp4 *)tmp = *(Tmp4 *)((char *)bs + 0x24);

        q = D_800B7F24 + idx * 88;
        n = p->a[next];
        switch (n) {
        case 0:
            v = *(int *)(q + 0x2C);
            if ((unsigned)v >= 0x67E9) {
                a2v = 0x67E8;
            } else {
                a2v = -3000;
                a2v *= (v << 12) / 13600;
                a2v >>= 12;
                a2v -= 3000;
            }
            tmp[1] += a2v;
            if (func_8005689C((char *)p, (int)tmp) != 0) {
                func_80047C60(p, next, 1);
            }
            flag = 0;
            break;
        case 1:
            flag = 1;
            break;
        default:
            flag = 0;
            break;
        }
        if (flag) {
            func_80047C60(p, a1, 1);
        }
        break;
    }
    case 1:
        func_80054B1C((char *)p, 0x5A);
        q2 = D_800B7F24 + *(short *)((char *)p + 0x8C) * 88;
        if (*(int *)(q2 + 0x2C) < 0) {
            func_80047C60(p, a1, 0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Runs step n of a state sequence for p, chosen by p->a[n]; returns 0, 1
   or -1. */
int func_8005773C(T47C60 *p, int n, int arg)
{
    int idx;
    int *base;
    int nv;
    int v;
    int t;

    idx = *(short *)((char *)p + 0x8C);
    base = (int *)(D_800B7F24 + idx * 88);
    nv = p->a[n];
    v = base[1];

    switch (nv) {
    case 0:
        if (v >= 0)
            func_8005AD9C((char *)p);
        if (func_80059B2C(arg) == 0)
            return 1;
        t = func_8005A148(p, arg);
        func_8005ACD4((char *)p, arg);
        func_8005AFA8((char *)p, 10, 0);
        if (t == 0) {
            func_80047C60(p, n, 1);
            return 0;
        } else {
            func_80047C60(p, n, 2);
            return 0;
        }
    case 1:
        if (func_8005AAC0((S8005AAC0 *)p, 0)) {
            int x = *(int *)((char *)p + 0xD4);
            if (x != 0)
                *(int *)((char *)p + 0xD4) = x - 1;
        }
        if (func_80059B2C(v) == 0)
            func_80047C60(p, n, 0);
        if (func_8005751C(p, n + 1, arg) != 0) {
            func_80047C60(p, n, 3);
            return 0;
        }
        break;
    case 2:
        if (func_8005751C(p, n + 1, arg) == 0) {
            if (func_80059B2C(v) != 0) {
                if (func_8005AC88((char *)p) == 0)
                    break;
            }
        }
        func_80047C60(p, n, 0);
        return 0;
    case 3:
        if (func_80054988((char *)p) == 0)
            break;
        if (func_80059B2C(v) != 0)
            return -1;
        return 1;
    }
    return 0;
}

/* Per-slot step for the entry at i: phase 0 and 1 advance when their callee allows, phase 2 reports done. */
int func_8005795C(char *p, int i, int v) {
    switch (*(short *)(p + 0xA8 + i * 2)) {
    case 0:
        if (func_8005689C(p, v)) {
            func_80047C60((T47C60 *)p, i, 1);
        }
        return 0;
    case 1:
        if (func_80056CF4(p, 0x12C)) {
            func_80047C60((T47C60 *)p, i, 2);
        }
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

/* Three-state update of actor p against entry a of D_800BC790: state 0
   resets the later states, 1 and 2 steer through func_8004C160. k is read
   before it is set, as in the binary. */
int func_80057A24(Actor *p, int a)
{
    int n = a;
    int i = 0;
    int *t = D_800BC790[n];
    int *r = (int *)(D_800B8138 + *(short *)((char *)p + 0x94) * 52);
    S58 *e = (S58 *)D_800B7F24 + p->s8C;
    int k;
    unsigned lim;
    int dd, v;
    int dx, dy[2];
    int pos[4];
    T8004B8E0 out;

    if (p->st[0] == 0 || (p->st[0] == 1 && ((D_800B84E0 + p->s8C) & 3) == 0)) {
        func_8004B8E0((S8004B8E0 *)(t + 9), (S8004B8E0 *)&p->vx, (T8004B8E0 *)&e->f[7]);
        if (e->f[11] < 0xBB8 && abs(e->f[7]) < 0x7D && abs(e->f[8]) < 0x7D) {
            e->f[7] = 0;
            e->f[8] = 0;
        } else {
            e->f[7] = -e->f[7];
            e->f[8] = -e->f[8];
        }
        e->f[9] = 0;
        dx = t[13] - p->f34;
        dy[0] = t[14] - p->f38;
        if (dy[0] < -0x800)
            dy[0] += 0x1000;
        else if (dy[0] >= 0x800)
            dy[0] -= 0x1000;
        {
            int x = e->f[7] + dx;
            int y = e->f[8] + dy[0];
            e->f[7] = x;
            e->f[8] = y;
        }
        if (e->f[8] < -0x800)
            e->f[8] += 0x1000;
        else if (e->f[8] >= 0x800)
            e->f[8] -= 0x1000;
        if (e->f[7] < -0x400)
            e->f[7] = -0x400;
        else if (e->f[7] >= 0x400)
            e->f[7] = 0x3FF;
        if (abs(e->f[8]) < 0x16)
            e->f[8] = 0;
        if (n == 0) {
            int c = *(int *)((char *)p + 0xC);
            if (k > 0x8000)
                k = 0x400;
            else
                k = c * 942 / 0x8000 + 0x52;
            p->f110 = (unsigned)(r[9] * k) >> 12;
        }
    }

    switch (p->st[i]) {
    case 0: {
        do { v = i + 1; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
        for (; v < 4; v++)
            p->st[v] = 0;
        p->c8A = 9;
        p->f110 = (unsigned)r[9] >> 1;
        p->st[i] = 1;
        break;
    }
    case 1:
        lim = t[10];
        if ((unsigned)r[10] < lim)
            lim = r[10];
        if (lim < (unsigned)r[11])
            lim = r[11];
        p->f108 = 0x1000;
        p->f158 = t[0x54 / 4];
        dd = lim - p->vy;
        v = e->f[11];
        if (v < 0x44C) {
            v = (0x640 - v) / 40;
            p->f108 = ((v + 100) << 12) / 100;
        } else if (v > 0x640) {
            if (v > 0x1F40)
                v = 0x1F40;
            v = 0x32 - (0x2580 - v) / 160;
            p->f108 = ((100 - v) << 12) / 100;
        }
        {
        unsigned s = p->f158 * p->f108 >> 12;
        if (s < (unsigned)r[1]) {
            p->f108 = 0x1000;
            p->f158 = r[1];
        } else if ((unsigned)r[3] < s) {
            p->f108 = 0x1000;
            p->f158 = r[3];
        }
        }
        func_8004C160(p, 1, &e->f[7], dd, r[4], r[6], r[7], r[5], r[8]);
        if (e->f[11] >= 0)
            return 0;
        func_8004B8E0((S8004B8E0 *)&p->vx, (S8004B8E0 *)(t + 9), (T8004B8E0 *)&e->f[7]);
        p->f110 = (unsigned)r[9] >> 2;
        p->st[i] = 2;
        break;
    case 2:
        lim = t[10] - 0x4B000;
        if ((unsigned)r[10] < lim)
            lim = r[10];
        if (lim < (unsigned)r[11])
            lim = r[11];
        p->f158 = t[0x54 / 4];
        dd = lim - p->vy;
        v = abs(e->f[11]);
        if (v > 0x8000)
            v = 0x8000;
        p->f108 = (v << 12) / 0x8000 + 0x10CD;
        {
        unsigned s = p->f158 * p->f108 >> 12;
        if (s < (unsigned)r[1]) {
            p->f108 = 0x1000;
            p->f158 = r[1];
        } else if ((unsigned)r[3] < s) {
            p->f108 = 0x1000;
            p->f158 = r[3];
        }
        }
        func_8004C160(p, 1, &e->f[7], dd, r[4], r[6], r[7], r[5], r[8]);
        if ((D_800B84E0 + p->s8C) & 3)
            return 0;
        {
            int ang = t[14];
            pos[0] = t[9] + ((rsin(ang) * 4500 >> 12) << 11);
            pos[1] = t[10];
            pos[2] = t[11] + ((rcos(ang) * 4500 >> 12) << 11);
        }
        func_8004B8E0((S8004B8E0 *)&p->vx, (S8004B8E0 *)pos, (T8004B8E0 *)&e->f[7]);
        if (e->f[11] >= 0)
            return 0;
        func_8004B8E0((S8004B8E0 *)(t + 9), (S8004B8E0 *)&p->vx, &out);
        if (out.d > 0)
            do { p->st[i] = 0; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
        break;
    default:
        return 0;
    }
    return 0;
}

/* Runs one step of the actor's state a[i] against a target: state 0 looks
 * for a target record in range and moves to state 1, state 1 calls
 * func_800570E8 and returns to state 0 when it is done or the target is too
 * far, state 2 returns -1. */
int func_8005810C(T5810C *s0, int s4, int s2)
{
    int s1;
    int s3;

    if (s2 != 0) {
        S58 *r = (S58 *)D_800B7F24;
        r += s2;
        s1 = r->f[3];
    } else
        s1 = D_801F7FA8[0];

    if (s1 < 0) {
        char *b = D_800B7F24;
        int o = s0->f_8C * 0x58;
        int v = *(int *)(b + o + 0xC);
        if (v >= 0 && (o = v * 0x58, *(int *)(b + o + 0x2C) < 0x6D60))
            s1 = v;
    }

    if (s0->a[s4] != 2 && ((D_800B84E0 + s0->f_8C) & 0x1F) == 0 &&
        func_80059B2C(s2) == 0)
        func_80047C60((T47C60 *)s0, s4, 2);

    switch (s0->a[s4]) {
    case 0:
        func_80057A24((Actor *)s0, s2);
        if (s1 < 0)
            return 0;
        if (((D_800B84E0 + s0->f_8C) & 0x1F) != 0)
            return 0;
        {
            int *p = D_800BC790[s1];
            int *q = (int *)(D_800B7F24 + s1 * 0x58);
            if ((*p & 1) == 0)
                return 0;
            if (q[11] <= 0)
                return 0;
        }
        if (func_800265A4((int *)((char *)D_800BC790[s2] + 0x24),
                          (int *)((char *)D_800BC790[s1] + 0x24)) > 0x9C3F)
            return 0;
        s0->f_C4 = s1;
        func_80047C60((T47C60 *)s0, s4, 1);
        break;
    case 1:
        s3 = func_800570E8(s0, s4 + 1, s0->f_C4);
        if (s1 >= 0)
            if (((D_800B84E0 + s0->f_8C) & 0x1F) == 0)
                if (func_800265A4((int *)((char *)D_800BC790[s2] + 0x24),
                                  (int *)((char *)D_800BC790[s0->f_C4] + 0x24)) > 0xEA60)
                    s3 = 1;
        if (s3 != 0) {
            int *q = (int *)(D_800B7F24 + s0->f_8C * 0x58);
            if (q[1] >= 0)
                func_8005AD9C((char *)s0);
            func_80047C60((T47C60 *)s0, s4, 0);
        }
        break;
    case 2:
        return -1;
    }
    return 0;
}

int func_80058420(T47C60 *p, int i, int *src)
{
    char work[0x178];
    int ret;
    int status;
    int val;
    int found;
    int idx;
    int *q;

    switch (p->a[i])
    {
    case 0:
        *(unsigned char *)((char *)p + 0x8A) = 1;
        *(int *)((char *)p + 0x108) = 0x1000;
        *(int *)((char *)p + 0xB4) = 0x5A;
        func_80047C60(p, i, 1);
        break;

    case 1:
        func_8005406C((char *)p, (int)src);

        if (*(int *)((char *)p + 0xB4) != 0)
            return 0;

        *(int *)((char *)p + 0xB4) = 0x5A;

        *(Copy24 *)work = *(Copy24 *)p;
        *(Copy16 *)(work + 0x24) = *(Copy16 *)src;

        if (*(int *)p & 0x10000)
        {
            ret = func_80059B70(work, 0xEA60, 1, 0x40000);
        }
        else if (func_8005A0F8((char *)p) != 0)
        {
            ret = 0;
        }
        else
        {
            ret = func_80059B70(work, 0xEA60, 1, 0x40000);
            func_8005A148(p, ret);
        }

        if (ret < 0 || (*(int *)p & 0x40000))
            status = 2;
        else
            status = func_8005A148(p, ret);

        if (!(*(int *)p & 0x10000) && *(int *)((char *)p + 0xA0) < 0)
            status = 2;

        if (status == 2)
            val = -1;
        else
            val = ret;

        if (val >= 0)
        {
            *(int *)((char *)p + 0xC4) = val;
            func_80047C60(p, i, 2);
        }
        break;

    case 2:
        found = func_800570E8(p, i + 1, *(int *)((char *)p + 0xC4));

        if (((D_800B84E0 + *(short *)((char *)p + 0x8C)) & 0x1F) == 0)
        {
            if (func_800265A4(src,
                    (int *)((char *)D_800BC790[*(int *)((char *)p + 0xC4)] + 0x24)) > 0x186A0)
                found = 1;
        }

        if (found == 0)
            return 0;

        idx = *(short *)((char *)p + 0x8C);
        q = (int *)(D_800B7F24 + idx * 0x58);
        if (q[1] >= 0)
            func_8005AD9C((char *)p);

        func_80047C60(p, i, 0);
        break;
    }

    return 0;
}

int func_800586F0(char *p, int i, int v) {
    switch (*(short *)(p + 0xA8 + i * 2)) {
    case 0:
        p[0x8A] = 1;
        *(int *)(p + 0x108) = 0x1000;
        func_80047C60((T47C60 *)p, i, 1);
        break;
    case 1:
        func_8005406C(p, v);
        break;
    }
    return 0;
}

/* Per-slot step for the entry at i: phase 0 starts it, phase 1 advances once func_800564F4 allows, phase 2 reports done. */
int func_80058758(char *p, int i, int v) {
    switch (*(short *)(p + 0xA8 + i * 2)) {
    case 0:
        *(int *)(p + 0x108) = 0x1000;
        func_80047C60((T47C60 *)p, i, 1);
        return 0;
    case 1:
        if (func_800564F4(p, v)) {
            func_80047C60((T47C60 *)p, i, 2);
        }
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

int func_80058814(char *p, int i, int arg) {
    switch (*(short *)(p + i * 2 + 0xA8)) {
    case 0:
        *(int *)(p + 0x108) = 0x1000;
        func_80047C60((T47C60 *)p, i, 1);
        return 0;
    case 1:
        if (func_8005689C(p, arg)) {
            func_80047C60((T47C60 *)p, i, 2);
            return 0;
        }
        return 0;
    case 2:
        if (func_80054B1C(p, 0x1E)) {
            func_80047C60((T47C60 *)p, i, 3);
        }
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

int func_80058900(Actor *p, int *q, int arg2, int arg3) {
    int v[3];
    short out[4];
    int i = 0;
    int k;

    switch (p->st[0]) {
    case 0:
        for (k = i + 1; k < 4; k++) p->st[k] = 0;
        p->st[i] = 1;
        break;
    case 1:
        v[0] = q[0];
        v[1] = p->vy;
        v[2] = q[2];
        *(int *)((char *)p + 0x13C) = func_80027040(&p->f34, &p->vx, v, out);
        if ((*(int *)((char *)p + 0x138) = out[1]) != 0) {
            p->st[i] = 2;
        } else {
            p->st[i] = 3;
        }
        break;
    case 2:
        if (func_8004D7E0(p, 1, arg3) != 0) {
            p->st[i] = 3;
        }
        break;
    case 3:
        if (((*(short *)((char *)p + 0x8C) + D_800B84E0) & 0xF) == 0) {
            if (*(int *)((char *)p + 0x13C) < 1000) {
                p->st[i] = 4;
            } else {
                p->st[i] = 1;
            }
        }
        break;
    case 4:
        p->st[i] = 0;
        return 1;
    }
    *(int *)((char *)p + 0x54) = arg2;
    return 0;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   four arguments reach func_80058900 untouched, in the same registers, and
   func_8005E700 uses the result it passes back. */
int func_80058A8C(Actor *p, int *q, int arg2, int arg3) {
    return func_80058900(p, q, arg2, arg3);
}

/* Steps the three-state machine kept in the shorts at 0xE4: state 0 clears the other three and enters 1; state 1 advances and wraps the angle at 0x38, then either raises the height at 0x28 or counts up to enter 2; state 2 resets and clears flag 0x100 (returns 1). */
int func_80058AAC(int pad) {
    Actor *p = (Actor *)pad;
    int i = 0;
    int k, x, y;
    switch (p->st[0]) {
    case 0:
        for (k = 1; k < 4; k++) p->st[k] = 0;
        p->st[i] = 1;
        return 0;
    case 1:
        x = p->f38;
        y = x + 2;
        p->f38 = y;
        if (y < -0x800) {
            p->f38 = y + 0x1000;
        } else if (y >= 0x800) {
            p->f38 = y - 0x1000;
        }
        if (func_80026EA8(&p->vx) - 0xF000 < p->vy) {
            p->f34 += 0xB;
            if (p->f34 >= 0x400) {
                p->st[i] = 2;
            }
            return 0;
        }
        p->vy = p->vy + 0x1000;
        return 0;
    case 2:
        p->st[0] = 0;
        p->flags &= ~0x100;
        return 1;
    }
    return 0;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_80058AAC untouched, in the same register. */
void func_80058BEC(int pad) {
    func_80058AAC(pad);
}

int func_80058C0C(void *arg0, int arg1)
{
    int a[4];
    int b[4];
    int c[4];

    *(S3 *)a = *(S3 *)D_80018850;
    *(S3 *)b = *(S3 *)D_8001885C;
    *(S3 *)c = *(S3 *)D_80018868;

    *(int *)((char *)arg0 + 0xA0) |= 1;

    if (func_80050268(arg0, 1, a[arg1], b[arg1], c[arg1]) != 0) {
        *(int *)((char *)arg0 + 0xA0) &= ~1;
        return 1;
    }
    return 0;
}

/* Sets bit 0 of the word at 0xA0, tries func_80050268 with entry i of three
   constant triples, and clears the bit again when it succeeds. */
static inline int try_set(void *arg0, int i)
{
    int a[4];
    int b[4];
    int c[4];

    *(Triple *)a = *(Triple *)D_80018850;
    *(Triple *)b = *(Triple *)D_8001885C;
    *(Triple *)c = *(Triple *)D_80018868;
    *(int *)((char *)arg0 + 0xA0) |= 1;
    if (func_80050268(arg0, 1, a[i], b[i], c[i]) != 0) {
        *(int *)((char *)arg0 + 0xA0) &= ~1;
        return 1;
    }
    return 0;
}

/* Entry arg1 of the triples, or entry 0 or 1 by the byte at 0x8B when arg1
   is 0. */
int func_80058CE4(void *arg0, int arg1)
{
    if (arg1 == 0) {
        if (*(unsigned char *)((char *)arg0 + 0x8B) == 1) {
            return try_set(arg0, 0);
        }
        return try_set(arg0, 1);
    }
    return try_set(arg0, arg1);
}

/* Steps the state machine whose state is the halfword at +0xE4 of the object at pad: state 0 sets up the object and enters state 1, state 1 waits for func_80050024 and enters state 2, state 2 clears the flag in +0xA0 and returns 1; every other path returns 0. */
int func_80058F00(int pad)
{
    char *s = (char *)pad;
    int j = 0;
    short buf[2];
    int i;

    switch (*(short *)(s + 0xE4)) {
    case 0:
        *(int *)(s + 0xA0) |= 1;
        for (i = 1; i < 4; i++)
            *(short *)(s + 0xE4 + i * 2) = 0;
        *(s + 0x8A) = 9;
        *(int *)(s + 0x110) = 0x800;
        *(int *)(s + 0x58) = 0;
        *(int *)(s + 0x5C) = 0;
        *(int *)(s + 0x60) = 0;
        *(int *)(s + 0x54) = 0;
        *(int *)(s + 0x10C) = 0;
        *(int *)(s + 0x158) = 0;
        if (*(int *)s & 0x10000) {
            i = func_80059B70(s, 0x8000, 1, 0x40000);
        } else {
            if (func_8005A0F8(s)) {
                i = 0;
            } else {
                i = func_80059B70(s, 0x8000, 1, 0);
            }
        }
        if (i < 0)
            i = 0;
        func_80027040((int *)(s + 0x34), (int *)(s + 0x24), (int *)((char *)D_800BC790[i] + 0x24), buf);
        *(int *)(s + 0x138) = buf[1];
        *(int *)(s + 0x148) = 0xFFA24000;
        *(short *)(s + 0xE4 + (j << 1)) = 1;
        break;
    case 1:
        if (func_80050024(pad, 1, 0xE, 0x2000) == 0)
            break;
        *(short *)(s + 0xE4) = 2;
        break;
    case 2:
        *(short *)(s + 0xE4) = 0;
        *(int *)(s + 0xA0) &= -2;
        return 1;
    }
    return 0;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_80058F00 untouched, in the same register. */
void func_8005909C(int pad) {
    func_80058F00(pad);
}

/* Four-state actor step (st[0]): state 1 draws two lines every other frame,
   picks a target from func_80059B70 and enters 2; state 3 returns 1 once f54
   passes 0xEFFF. */
int func_800590BC(int arg)
{
    int i = 0;
    int r;
    int *pv;
    short res[4];
    Four m0, m1, m2;
    int d[26];

    switch (AP->st[0]) {
    case 0:
        AP->fA0 |= 1;
        for (r = 1; r < 4; r++)
            AP->st[r] = 0;
        AP->c8A = 9;
        AP->f110 = 0x800;
        AP->f148 = 0xFFA24000;
        AP->f58 = 0;
        AP->f5C = 0;
        AP->f60 = 0;
        AP->f54 = 0;
        AP->f10C = 0;
        AP->f158 = 0;
        AP->f138 = 0;
        AP->st[i] = 1;
        break;
    case 1:
        if (((AP->s8C + D_800B84E0) & 1) == 0) {
            m0 = D_80018874[0];
            m1 = D_80018884[0];
            m2 = D_800187D4[0];
            pv = &AP->vx;
            func_8004BEB4(pv, m0.v, m2.v, d);
            func_80032394(d, 0x10, 0x30, 1);
            func_8004BEB4(pv, m1.v, m2.v, d);
            func_80032394(d, 0x10, 0x30, 1);
        }
        if (func_80050024(arg, 1, 0xE, 0x4000) == 0)
            return 0;
        if (AP->flags & 0x10000)
            r = func_80059B70((void *)arg, 0x8000, 1, 0x40000);
        else
            r = func_8005A0F8((char *)arg) ? 0 : func_80059B70((void *)arg, 0x8000, 1, 0);
        if (r < 0)
            r = 0;
        func_80027040(&AP->f34, &AP->vx, D_800BC790[r] + 9, res);
        AP->f138 = res[1];
        AP->st[i] = 2;
        break;
    case 2:
        if (func_8004D7E0(AP, 1, 9)) {
            AP->c8A = 1;
            AP->f110 = 0x140;
            AP->f158 = 0;
            AP->st[i] = 3;
        }
        break;
    case 3:
        if (AP->f54 > 0xEFFF) {
            AP->f110 = 0x800;
            AP->c8B = 1;
            AP->st[0] = 0;
            AP->fA0 &= ~1;
            return 1;
        }
        break;
    }
    return 0;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_800590BC untouched, in the same register. */
void func_800593DC(int pad) {
    func_800590BC(pad);
}

/* Runs one step of the three-state sequence at slot i of the state shorts at 0xA8: state 0 sets up and enters 1, state 1 waits on func_80054C6C then enters 2, state 2 waits on func_80054B1C(p, 0x3C) and clears flag 1 (returns 1 then). */
int func_800593FC(Actor *p, int i, int a, int b, int c, int d, int e) {
    switch (p->a[i]) {
    case 0:
        p->f108 = 0x1000;
        p->c8A = 1;
        p->fA0 |= 1;
        func_80047C60((T47C60 *)p, i, 1);
        return 0;
    case 1:
        if (func_80054C6C(p, a, b, c, d, e)) {
            func_80047C60((T47C60 *)p, i, 2);
            return 0;
        }
        return 0;
    case 2:
        if (func_80054B1C((char *)p, 0x3C)) {
            p->fA0 &= ~1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Actor state handler: state 0 initialises the actor and moves to state 1;
   state 1 on every other frame fills a buffer with func_8004BEB4 and
   passes it to func_80032394, and moves to state 2 once
   func_8004D13C(a, 12) is nonzero; state 2 resets and returns 1. */
int func_8005950C(int *p)
{
    int unused[2]; /* FAKE(pad): frame size */
    Actor *a;
    V16 va, vb;
    char buf[0x68];
    int k;
    int i;
    int t;

    a = (Actor *)p;
    k = 0;
    switch (a->st[0]) {
    case 0:
        ((Work71A8 *)D_800B71A8)->w[0x58 / 4] |= 2;
        a->fA0 |= 1;
        for (i = 1; i < 4; i++)
            a->st[i] = 0;
        a->c8A = 9;
        a->f44 = 0;
        a->f58 = 0;
        a->f5C = 0;
        a->f60 = 0;
        a->f54 = 0;
        a->f10C = 0;
        a->f110 = 0x400;
        a->f158 = 0x14000;
        t = D_800BC790[0][0x38 / 4];
        a->f3C = 0;
        a->f34 = 0x3FF;
        a->f38 = t;
        *(V16 *)&a->f68 = *(V16 *)&a->f34;
        func_8006059C(&a->vx);
        a->f134 = 0;
        a->f138 = 0;
        a->f13C = 0;
        a->st[k] = 1;
        break;
    case 1:
        if (!((a->s8C + D_800B84E0) & 1)) {
            int *b;
            va = *(V16 *)D_80018894;
            vb = *(V16 *)D_800187D4;
            b = (int *)buf;
            func_8004BEB4(&a->vx, (int *)&va, (int *)&vb, b);
            func_80032394(b, 0x40, 0x18, 0x201);
        }
        if (func_8004D13C((int)a, 0xC) != 0)
            a->st[0] = 2;
        break;
    case 2:
        a->f110 = 0x800;
        a->c8A = 1;
        a->st[0] = 0;
        a->fA0 &= ~1;
        return 1;
    }
    return 0;
}

int func_8005973C(int *p) {
    int *s;
    s = p;
    if (func_8005950C(p)) {
        *s = *s & 0xFFEFFFFF;
        return 1;
    }
    return 0;
}

/* Steps the state halfword at +0xE4 of the actor: state 0 sets it up and
   enters state 1, state 1 waits for func_8004CFD0 and enters state 2, state 2
   counts down +0xEC, then calls func_80032B00, resets the state and returns 1.
   Other paths return 0. */
int func_80059788(Actor *act, int arg1)
{
    char *s0 = (char *)act;
    char *p;
    char *q;
    Local_59788 local;
    int ret = 0;
    int i;
    int j;
    int ang, norm, y, c;

    p = D_800B7F24 + *(short *)(s0 + 0x8C) * 88;
    q = D_800B8138 + *(short *)(s0 + 0x94) * 52;
    i = 0;

    switch (*(short *)(s0 + 0xE4)) {
    case 0:
    {
        for (j = 1; j < 4; j++)
            *(short *)(s0 + 0xE4 + j * 2) = 0;
        *(int *)(s0 + 0x44) = 0;
        *(int *)(s0 + 0x4C) = 0;
        *(int *)(s0 + 0x20) = *(int *)(p + 0xC);
        *(int *)(s0 + 0xEC) = arg1;
        *(short *)(s0 + 0xE4 + i * 2) = 1;
        break;
    }
    case 1:
        if (func_8004CFD0((int)s0, *(int *)(q + 0x20))) {
            *(int *)(s0 + 0x44) = 0;
            *(short *)(s0 + 0xE4) = 2;
        }
        if (*(unsigned int *)(s0 + 0x28) > *(unsigned int *)(q + 0x28) ||
            *(unsigned int *)(s0 + 0x28) < *(unsigned int *)(q + 0x2C))
            func_8004D13C((int)s0, *(int *)(q + 0x18));
        break;
    case 2:
        if (*(unsigned int *)(s0 + 0x28) > *(unsigned int *)(q + 0x28) ||
            *(unsigned int *)(s0 + 0x28) < *(unsigned int *)(q + 0x2C))
            func_8004D13C((int)s0, *(int *)(q + 0x18));
        c = *(int *)(s0 + 0xEC);
        if (c <= 0) {
            ang = *(int *)(s0 + 0x38);
            norm = ang + 0x800;
            local.v1.y = norm;
            if (norm < -0x800)
                local.v1.y = ang + 0x1800;
            else if (norm >= 0x800)
                local.v1.y = ang - 0x800;
            y = *(int *)(s0 + 0x34);
            local.v1.z = 0;
            local.v1.x = -y;
            local.v2 = local.v1;
            local.f = 0x800;
            func_8006059C(&local);
            func_80032B00(s0, &local, s0 + 0x24,
                          0x5000000 | *(unsigned char *)(s0 + 0x20));
            *(int *)(s0 + 0x20) = -1;
            ret = 1;
            *(short *)(s0 + 0xE4 + i * 2) = 0;
        } else {
            *(int *)(s0 + 0xEC) = c - 1;
        }
        break;
    default:
        break;
    }
    return ret;
}

int func_800599DC(Obj599 *obj, int arg1)
{
    Tmp599 tmp;
    int ret = 0;
    int idx = 0;
    int i;
    char *rec;

    tmp = *(Tmp599 *)D_800188A4;
    rec = D_800B8138 + 52 * obj->f94;

    switch (obj->state[0]) {
    case 0:
        for (i = 1; i < 4; i++)
            obj->state[i] = 0;
        obj->f44 = 0;
        obj->f4C = 0;
        obj->state[idx] = 1;
        break;
    case 1:
        if (func_8004CF84((int)obj, *(int *)(rec + 0x18), *(int *)(rec + 0x20))) {
            obj->fEC = arg1;
            obj->state[0] = 2;
        }
        break;
    case 2:
        if (obj->fEC < 1) {
            obj->state[0] = 0;
            ret = 1;
        } else {
            obj->fEC = obj->fEC - 1;
        }
        break;
    }
    func_8005A6B0((Actor *)obj, (V16 *)&tmp);
    return ret;
}
