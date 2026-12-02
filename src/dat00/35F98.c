#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Word at offset o of base, the state short of track index, and |a - b|. */
#define W(o) (*(int *)(base + (o)))
#define STATE (*(short *)(index * 2 + base + 0xE4))
#define ABSD(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

/* Steps the seven-state machine kept in the short at 0xE4 + index * 2:
   state 0 wraps and clamps the target at 0x13C; 1 eases the rate at 0x4C
   towards speed while 0x11C moves to the target; 2 and 4 ease 0x44 and move
   0x114 towards 0x134, setting 0x78; 3 counts 0x154 down and picks the
   target at 0x134; 5 steps 0x34..0x3C back to 0x68..0x70 by 8; 6 runs
   func_8004CFD0 and func_8004D13C until both report done (returns 1). */
int func_8004DF98(char *base, int index, int rate, int speed)
{
    switch (STATE) {
    case 0: {
        int t;
        W(0x44) = 0;
        W(0x4C) = 0;
        W(0x11C) = 0;
        t = W(0x13C) - W(0x3C);
        W(0x13C) = t;
        if (t < -0x800)
            W(0x13C) = t + 0x1000;
        else if (t >= 0x800)
            W(0x13C) = t - 0x1000;
        t = W(0x13C);
        if (abs(t) > 0x400)
            W(0x13C) = (t >= 0) ? 0x400 : -0x400;
        STATE = 1;
        break;
    }

    case 1: {
        int t, diff, d, k, a, b, ad;
        t = W(0x11C);
        if (t != 0) {
            int at = abs(t);
            int sq = abs(W(0x13C));
            if (at > sq - speed * speed / 4)
                speed = 0;
        }
        if (W(0x13C) < 0)
            speed = -speed;
        diff = W(0x4C) - speed;
        ad = abs(diff);
        if (ad < 2)
            W(0x4C) = speed;
        else if (diff < 0)
            W(0x4C) = W(0x4C) + 2;
        else
            W(0x4C) = W(0x4C) - 2;
        W(0x11C) += W(0x4C);
        ((Actor *)base)->fA0 |= 0x20000;
        a = W(0x13C);
        b = W(0x11C);
        d = a - b;
        if (d < 0)
            d = b - a;
        k = 0;
        if (d < 0x200)
            k = (0x200 - d) * 8;
        rate = rate * k;
        rate = rate / 4096;
        if (rate == 0)
            rate = 1;
        func_8004D13C((int)base, rate);
        if (W(0x4C) != 0)
            break;
        if (speed != 0)
            return 0;
        W(0x44) = 0;
        W(0x48) = 0;
        W(0x4C) = 0;
        W(0x78) = 0;
        W(0x7C) = 0;
        W(0x80) = 0;
        *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
        W(0x114) = 0;
        STATE = 2;
        break;
    }

    case 2: {
        int t, d, k, ad;
        t = W(0x114);
        rate = 0x1A;
        if (t != 0)
            rate = abs(t) < abs(W(0x134)) - 0xA9 ? 0x1A : 0;
        d = W(0x44) - rate;
        ad = abs(d);
        if (ad < 2)
            W(0x44) = rate;
        else if (d < 0)
            W(0x44) = W(0x44) + 2;
        else
            W(0x44) = W(0x44) - 2;
        W(0x114) += W(0x44);
        ((Actor *)base)->fA0 |= 0x80000;
        if (D_800B84E0 & 1)
            k = 0;
        else
            k = 0x400 - abs(W(0x34));
        if (k >= 0x400)
            k = 0x3FF;
        if (W(0x34) < -0x2E3)
            k = -k;
        W(0x78) = k >> 9;
        if (W(0x44) != 0)
            break;
        if (rate != 0)
            return 0;
        W(0x78) = 0;
        STATE = 3;
        break;
    }

    case 3: {
        int t;
        ((Actor *)base)->fA0 |= 0x80000;
        if (--W(0x154) > 0)
            break;
        t = W(0x34);
        if (abs(t) >= 0x58E && t > 0)
            W(0x134) = 0x1000 - t;
        else
            W(0x134) = -t;
        W(0x44) = 0;
        W(0x114) = 0;
        STATE = 4;
        break;
    }

    case 4: {
        int t, d, k, ad;
        t = W(0x114);
        rate = 0x1A;
        if (t != 0)
            rate = abs(t) < abs(W(0x134)) - 0xA9 ? 0x1A : 0;
        if (W(0x134) < 0)
            rate = -rate;
        d = W(0x44) - rate;
        ad = abs(d);
        if (ad < 2)
            W(0x44) = rate;
        else if (d < 0)
            W(0x44) = W(0x44) + 2;
        else
            W(0x44) = W(0x44) - 2;
        W(0x114) += W(0x44);
        ((Actor *)base)->fA0 |= 0x80000;
        if (D_800B84E0 & 3)
            k = 0;
        else
            k = -abs(W(0x34));
        if (k < -0x3FF)
            k = -0x3FF;
        if (W(0x34) < -0x2E3)
            k = -k;
        W(0x78) = k >> 9;
        if (W(0x44) != 0)
            break;
        if (rate != 0)
            return 0;
        STATE = 5;
        W(0x78) = 0;
        break;
    }

    case 5: {
        int n;
        ((Actor *)base)->fA0 |= 0x80000;
        n = 0;
        if (ABSD(W(0x34), W(0x68)) >= 9) {
            n++;
            W(0x34) = (W(0x34) < W(0x68)) ? W(0x34) + 8 : W(0x34) - 8;
        } else {
            W(0x34) = W(0x68);
        }
        if (ABSD(W(0x38), W(0x6C)) >= 9) {
            n++;
            W(0x38) = (W(0x38) < W(0x6C)) ? W(0x38) + 8 : W(0x38) - 8;
        } else {
            W(0x38) = W(0x6C);
        }
        if (ABSD(W(0x3C), W(0x70)) >= 9) {
            n++;
            W(0x3C) = (W(0x3C) < W(0x70)) ? W(0x3C) + 8 : W(0x3C) - 8;
        } else {
            W(0x3C) = W(0x70);
        }
        if (n == 0) {
            W(0x44) = 0;
            W(0x4C) = 0;
            STATE = 6;
        }
        break;
    }

    case 6:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            STATE = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Steps the six-state machine kept in the short at 0xE4 + index * 2: state 0
   wraps and clamps the target at 0x13C and sets up; 1 turns 0x38 and eases
   the rate at 0x4C towards speed while 0x11C moves to the target; 2 eases
   0x44 and moves 0x114 towards 0x134, counting 0x154 down; 3 brings 0x11C,
   0x114 and 0x68/0x6C back towards rest; 5 steps 0x34..0x3C back to
   0x68..0x70 by 4 and raises 0x108 to 0x1000; 6 runs func_8004CFD0 and
   func_8004D13C until both report done (returns 1). */
int func_8004E680(char *base, int index, int rate, int speed)
{
    int d;
    int step = speed * W(0x3C) / 1024;
    if (step == 0)
        step = (W(0x3C) < 0) ? -1 : 1;

    switch (STATE) {
    case 0: {
        int t;
        W(0x44) = 0;
        W(0x48) = 0;
        W(0x4C) = 0;
        W(0x118) = 0;
        W(0x11C) = 0;
        t = W(0x13C) - W(0x3C);
        W(0x13C) = t;
        if (t < -0x800)
            W(0x13C) = t + 0x1000;
        else if (t >= 0x800)
            W(0x13C) = t - 0x1000;
        t = W(0x13C);
        if (abs(t) > 0x400)
            W(0x13C) = (t >= 0) ? 0x400 : -0x400;
        STATE = 1;
        W(0x110) = 0x800;
        *(char *)(base + 0x8A) = 9;
        W(0x108) = 0x1000;
        W(0x158) = W(0x54);
        break;
    }

    case 1: {
        int t, diff, k, a, b, ad;
        t = W(0x38) + step;
        W(0x38) = t;
        if (t < -0x800)
            W(0x38) = t + 0x1000;
        else if (t >= 0x800)
            W(0x38) = t - 0x1000;
        if (W(0x11C) != 0) {
            int at = abs(W(0x11C));
            int sq = abs(W(0x13C));
            if (at >= sq - speed * speed / 4)
                speed = 0;
        }
        if (W(0x13C) < 0)
            speed = -speed;
        diff = W(0x4C) - speed;
        ad = abs(diff);
        if (ad < 2)
            W(0x4C) = speed;
        else if (diff < 0)
            W(0x4C) = W(0x4C) + 2;
        else
            W(0x4C) = W(0x4C) - 2;
        W(0x11C) += W(0x4C);
        ((Actor *)base)->fA0 |= 0x20000;
        a = W(0x13C);
        b = W(0x11C);
        d = a - b;
        if (d < 0)
            d = b - a;
        b = 0;
        if (d < 0x200)
            b = (0x200 - d) * 8;
        k = b;
        rate = rate * k;
        rate = rate / 4096;
        if (rate == 0)
            rate = 1;
        func_8004D13C((int)base, rate);
        if (W(0x4C) != 0)
            break;
        if (speed != 0)
            return 0;
        W(0x44) = 0;
        W(0x48) = 0;
        W(0x4C) = 0;
        W(0x78) = 0;
        W(0x7C) = 0;
        W(0x80) = 0;
        *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
        W(0x114) = 0;
        STATE = 2;
        break;
    }

    case 2: {
        int t, e, k, ad;
        t = W(0x6C) + (step >> 2);
        W(0x6C) = t;
        if (t < -0x800)
            W(0x6C) = t + 0x1000;
        else if (t >= 0x800)
            W(0x6C) = t - 0x1000;
        t = W(0x114);
        rate = 0x2A;
        if (t != 0)
            rate = abs(t) < abs(W(0x134)) - 0x1B9 ? 0x2A : 0;
        e = W(0x44) - rate;
        ad = abs(e);
        if (ad < 2)
            W(0x44) = rate;
        else if (e < 0)
            W(0x44) = W(0x44) + 2;
        else
            W(0x44) = W(0x44) - 2;
        W(0x114) += W(0x44);
        ((Actor *)base)->fA0 |= 0x80000;
        k = 0x400 - abs(W(0x34));
        if (k > 0x400)
            k = 0x400;
        if (W(0x34) < -0x2E3)
            k = -k;
        W(0x78) = k >> 9;
        if (W(0x44) == 0 && rate == 0) {
            if (W(0x154) <= 0) {
                W(0x110) = 0x200;
                W(0x78) = 0;
                W(0x70) = 0;
                W(0x44) = 0;
                W(0x48) = 0;
                W(0x4C) = 0;
                W(0x114) = 0;
                W(0x118) = 0;
                W(0x11C) = 0;
                STATE = 3;
            } else {
                W(0x154)--;
            }
        }
        d = W(0x38) - W(0x6C);
        k = abs(d) - 0x400;
        if (k < 0)
            k = 0;
        k = (0x400 - k) * 4;
        if (k < 0x200)
            k = 0x200;
        W(0x108) = k;
        break;
    }

    case 3: {
        int az, ax, ez, ex, t, y;
        int k;
        az = W(0x3C);
        ((Actor *)base)->fA0 |= 0x80000;
        if (abs(az) < speed * speed / 2)
            speed = 0;
        if (az > 0)
            speed = -speed;
        ax = W(0x34);
        if (abs(ax) < rate * rate / 2)
            rate = 0;
        if (ax > 0)
            rate = -rate;
        ez = W(0x11C) - speed;
        if (abs(ez) < 1)
            W(0x11C) = speed;
        else if (ez < 0)
            W(0x11C) = W(0x11C) + 1;
        else
            W(0x11C) = W(0x11C) - 1;
        ex = W(0x114) - rate;
        if (abs(ex) < 1)
            W(0x114) = rate;
        else if (ex < 0)
            W(0x114) = W(0x114) + 1;
        else
            W(0x114) = W(0x114) - 1;
        t = W(0x3C) + W(0x11C);
        W(0x3C) = t;
        if (t < -0x800)
            W(0x3C) = t + 0x1000;
        else if (t >= 0x800)
            W(0x3C) = t - 0x1000;
        W(0x34) += W(0x114);
        func_8004C064((int *)(base + 0x34));
        k = 0;
        if (abs(W(0x68)) > 0x2A)
            k = 0x2A;
        else
            W(0x68) = 0;
        if (W(0x68) > 0)
            k = -k;
        W(0x68) += k;
        y = W(0x38);
        d = y - W(0x6C);
        if (abs(d) < 0x2B) {
            k = 0;
            W(0x6C) = y;
        } else
            k = 0x2A;
        if (W(0x13C) < 0)
            k = -k;
        W(0x6C) += k;
        if (W(0x114) == 0 && W(0x11C) == 0 && d == 0 && k == 0)
            STATE = 5;
        k = (0x800 - abs(d)) * 2;
        if (k < 0x200)
            k = 0x200;
        W(0x108) = k;
        break;
    }

    case 5: {
        int n;
        ((Actor *)base)->fA0 |= 0x80000;
        n = 0;
        if (ABSD(W(0x34), W(0x68)) >= 5) {
            n++;
            W(0x34) = (W(0x34) < W(0x68)) ? W(0x34) + 4 : W(0x34) - 4;
        } else {
            W(0x34) = W(0x68);
        }
        if (ABSD(W(0x38), W(0x6C)) >= 5) {
            n++;
            W(0x38) = (W(0x38) < W(0x6C)) ? W(0x38) + 4 : W(0x38) - 4;
        } else {
            W(0x38) = W(0x6C);
        }
        if (ABSD(W(0x3C), W(0x70)) >= 5) {
            n++;
            W(0x3C) = (W(0x3C) < W(0x70)) ? W(0x3C) + 4 : W(0x3C) - 4;
        } else {
            W(0x3C) = W(0x70);
        }
        if (W(0x108) < 0x1000) {
            W(0x108) += 0x40;
            n++;
        } else {
            W(0x108) = 0x1000;
        }
        if (n == 0) {
            W(0x44) = 0;
            W(0x4C) = 0;
            STATE = 6;
        }
        break;
    }

    case 6:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            STATE = 0;
            W(0x110) = 0x800;
            return 1;
        }
        break;
    }
    return 0;
}

/* Steps the five-state machine kept in the short at 0xE4 + index * 2: state 0
   clears the rates and sets up; state 1 eases the rate at 0x4C towards speed
   while 0x11C accumulates towards the target at 0x13C; state 2 does the same
   for 0x44 and 0x114 and scales 0x108 by the distance moved from 0x68; state 3
   counts 0x108 down; state 4 runs func_8004CFD0 and func_8004D13C until both
   report done (returns 1). */
int func_8004EF50(char *base, int index, int rate, int speed)
{
    int k;
    int d;

    switch (*(short *)(index * 2 + base + 0xE4)) {
    case 0:
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x114) = 0;
        *(int *)(base + 0x118) = 0;
        *(int *)(base + 0x11C) = 0;
        *(short *)(index * 2 + base + 0xE4) = 1;
        *(int *)(base + 0x110) = 0x800;
        *(char *)(base + 0x8A) = 9;
        *(int *)(base + 0x108) = 0x1000;
        *(int *)(base + 0x158) = *(int *)(base + 0x54);
        *(int *)(base + 0x13C) = -*(int *)(base + 0x3C);
        break;

    case 1: {
        int t, at, sq, diff, ad, a, b;
        t = *(int *)(base + 0x11C);
        if (t != 0) {
            at = abs(t);
            sq = abs(*(int *)(base + 0x13C));
            if (at >= sq - speed * speed / 4)
                speed = 0;
        }

        if (*(int *)(base + 0x3C) < 0)
            speed = -speed;

        diff = *(int *)(base + 0x4C) - speed;
        ad = abs(diff);
        if (ad < 2) {
            *(int *)(base + 0x4C) = speed;
        } else if (diff < 0) {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) + 2;
        } else {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) - 2;
        }

        *(int *)(base + 0x11C) += *(int *)(base + 0x4C);
        *(int *)(base + 0xA0) |= 0x20000;
        a = *(int *)(base + 0x13C);
        b = *(int *)(base + 0x11C);
        d = a - b;
        if (d < 0)
            d = b - a;
        k = 0;
        if (d < 0x200)
            k = (0x200 - d) * 8;
        rate = rate * k;
        rate = rate / 4096;
        if (rate == 0)
            rate = 1;
        func_8004D13C((int)base, rate);
        if (*(int *)(base + 0x4C) != 0)
            break;
        if (speed != 0)
            return 0;
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x78) = 0;
        *(int *)(base + 0x7C) = 0;
        *(int *)(base + 0x80) = 0;
        *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
        *(short *)(index * 2 + base + 0xE4) = 2;
        break;
    }

    case 2: {
        int t, diff, ad, a;
        t = *(int *)(base + 0x114);
        rate = 0x37;
        if (t != 0) {
            rate = abs(t) < 0x50C ? 0x37 : 0;
        }
        diff = *(int *)(base + 0x44) - rate;
        ad = abs(diff);
        if (ad < 2) {
            *(int *)(base + 0x44) = rate;
        } else if (diff < 0) {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) + 2;
        } else {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) - 2;
        }

        a = *(int *)(base + 0x34);
        k = 0x400 - abs(a);
        *(int *)(base + 0x114) += *(int *)(base + 0x44);
        *(int *)(base + 0xA0) |= 0x80000;
        if (k > 0x400)
            k = 0x400;
        if (a < -0x2E3)
            k = -k;
        *(int *)(base + 0x78) = -k >> 9;

        d = *(int *)(base + 0x34) - *(int *)(base + 0x68);
        k = abs(d) - 0x400;
        if (k < 0)
            k = 0;
        k = (0x400 - k) * 4;
        if (k < 0x80)
            k = 0x80;
        *(int *)(base + 0x108) = k;
        if (*(int *)(base + 0x44) != 0)
            break;
        if (rate != 0)
            return 0;
        *(int *)(base + 0x110) = 0x200;
        *(int *)(base + 0x78) = 0;
        *(int *)(base + 0x70) = 0;
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x114) = 0;
        *(int *)(base + 0x118) = 0;
        *(int *)(base + 0x11C) = 0;
        *(short *)(index * 2 + base + 0xE4) = 3;
        func_8004C064((int *)(base + 0x34));
        return 0;
    }

    case 3:
        *(int *)(base + 0xA0) |= 0x80000;
        *(int *)(base + 0x108) -= 0x10;
        if (*(int *)(base + 0x108) < 0) {
            *(int *)(base + 0x108) = 0;
            *(int *)(base + 0x44) = 0;
            *(int *)(base + 0x4C) = 0;
            *(short *)(index * 2 + base + 0xE4) = 4;
            *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
            return 0;
        }
        break;

    case 4:
        d = *(int *)(base + 0x3C);
        k = (0x800 - abs(d)) * 2;
        *(int *)(base + 0x108) = k;
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            *(int *)(base + 0x108) = 0x1000;
            *(short *)(index * 2 + base + 0xE4) = 0;
            *(int *)(base + 0x110) = 0x800;
            return 1;
        }
        break;
    }

    return 0;
}

/* Four-state motion of the record at base (state short at 0xE4 + index * 2):
   state 0 wraps the target angle at 0x13C to +-0x800 and clamps it to
   +-0x400; 1 eases 0x4C towards speed while 0x11C moves to the target and
   calls func_8004D13C with a scaled rate; 2 eases 0x44 towards 0x134 while
   0x114 accumulates; 3 returns 1 once func_8004CFD0 and func_8004D13C both
   report done. */
int func_8004F3D8(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int diff;
    int ad; /* FAKE(pad): unused local; purpose unknown */
    int d;
    int k;

    p = (char *)(index * 2 + (u32)base);
    switch (*(short *)(p + 0xE4)) {
    case 0:
        t = *(int *)(base + 0x13C) - *(int *)(base + 0x3C);
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x11C) = 0;
        *(int *)(base + 0x13C) = t;
        if (t < -0x800)
            *(int *)(base + 0x13C) = t + 0x1000;
        else if (t >= 0x800)
            *(int *)(base + 0x13C) = t - 0x1000;
        t = *(int *)(base + 0x13C);
        if (abs(t) > 0x400) {
            if (t < 0)
                *(int *)(base + 0x13C) = -0x400;
            else
                *(int *)(base + 0x13C) = 0x400;
        }
        *(short *)(index * 2 + base + 0xE4) = 1;
        break;

    case 1:
        {
        int t1 = *(int *)(base + 0x11C);
        if (t1 != 0) {
            if (abs(t1) >= abs(*(int *)(base + 0x13C)) - speed * speed / 4)
                speed = 0;
        }
        }
        if (*(int *)(base + 0x13C) < 0)
            speed = -speed;

        {
        int d4C = *(int *)(base + 0x4C) - speed;
        if (abs(d4C) < 2) {
            *(int *)(base + 0x4C) = speed;
        } else if (d4C < 0) {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) + 2;
        } else {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) - 2;
        }
        }

        *(int *)(base + 0x11C) += *(int *)(base + 0x4C);
        *(int *)(base + 0xA0) |= 0x20000;
        d = *(int *)(base + 0x13C) - *(int *)(base + 0x11C);
        if (d < 0)
            d = *(int *)(base + 0x11C) - *(int *)(base + 0x13C);
        if (d < 0x200)
            k = (0x200 - d) * 8;
        else
            k = 0;
        rate *= k;
        rate /= 0x1000;
        if (rate == 0)
            rate = 1;
        func_8004D13C((int)base, rate);
        if (*(int *)(base + 0x4C) != 0)
            break;
        if (speed != 0)
            return 0;
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
        *(int *)(base + 0x114) = 0;
        *(short *)(index * 2 + base + 0xE4) = 2;
        break;

    case 2:
        func_8004C064((int *)(base + 0x34));
        t = *(int *)(base + 0x114);
        if (t != 0 && abs(t) >= 0x1000 - ((*(int *)(base + 0x134) * *(int *)(base + 0x134)) >> 2))
            rate = 0;
        else
            rate = *(int *)(base + 0x134);

        diff = *(int *)(base + 0x44) - rate;
        if (abs(diff) < 2) {
            *(int *)(base + 0x44) = rate;
        } else if (diff < 0) {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) + 2;
        } else {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) - 2;
        }
        *(int *)(base + 0x114) += *(int *)(base + 0x44);
        *(int *)(base + 0xA0) |= 0x30000;
        if (rate != 0)
            break;
        if (*(int *)(base + 0x44) != 0)
            return 0;
        *(int *)(base + 0x4C) = 0;
        *(short *)(index * 2 + base + 0xE4) = 3;
        break;

    case 3:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            *(short *)(p + 0xE4) = 0;
            return 1;
        }
        break;
    }
    return 0;
}

int func_8004F788(char *base, int index, int rate, int speed)
{
    char *p;
    int off;
    int state;
    int t;
    int sq;
    int at;
    int diff;
    int ad;
    int sum;
    int av;
    int limit;

    off = index * 2;
    p = (char *)(off + (u32)base);
    state = *(short *)(p + 0xE4);

    switch (state) {
    case 0:
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(short *)(p + 0xE4) = 1;
        break;

    case 1:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            *(int *)(base + 0x44) = 0;
            *(int *)(base + 0x48) = 0;
            *(int *)(base + 0x4C) = 0;
            *(int *)(base + 0x114) = 0;
            *(int *)(base + 0x11C) = 0;
            *(short *)(p + 0xE4) = 2;
        }
        break;

    case 2:
        *(int *)(base + 0xA0) |= 0x30000;
        func_8004C064((int *)(base + 0x34));

        t = *(int *)(base + 0x11C);
        if (t != 0) {
            at = abs(t);
            sq = speed * speed / 4;
            if (at >= 0x1000 - sq)
                speed = 0;
        }

        if (*(int *)(base + 0x13C) < 0)
            speed = -speed;

        diff = *(int *)(base + 0x4C) - speed;
        ad = abs(diff);
        if (ad < 2) {
            *(int *)(base + 0x4C) = speed;
        } else if (diff < 0) {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) + 2;
        } else {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) - 2;
        }

        sum = *(int *)(base + 0x11C);
        sum = sum + *(int *)(base + 0x4C);
        av = abs(sum);
        *(int *)(base + 0x11C) = sum;

        if (av < 0x800)
            limit = 0x800;
        else
            limit = 0x1000;

        if (limit - av >= 0)
            rate = (limit - av) * rate / 0x800;
        else
            rate = (av - limit) * rate / 0x800;

        if (speed == 0)
            rate = 0;
        *(int *)(base + 0x44) = rate;
        if (speed != 0)
            break;
        if (*(int *)(base + 0x4C) != 0)
            break;
        if (rate != 0)
            return 0;
        *(short *)(index * 2 + base + 0xE4) = 3;
        break;

    case 3:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            *(short *)(p + 0xE4) = 0;
            return 1;
        }
        break;
    }

    return 0;
}

/* Same steps as func_8004F3D8 with a +-0x800 target clamp, a minimum rate
   of 4, and state 2 easing 0x44 towards the rate argument (zeroed once 0x114
   nears 0x800 - rate * rate / 4). */
int func_8004FA10(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int diff;
    int ad; /* FAKE(pad): unused local; purpose unknown */
    int d;
    int k;

    p = (char *)(index * 2 + (u32)base);
    switch (*(short *)(p + 0xE4)) {
    case 0:
        t = *(int *)(base + 0x13C) - *(int *)(base + 0x3C);
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x11C) = 0;
        *(int *)(base + 0x13C) = t;
        if (t < -0x800)
            *(int *)(base + 0x13C) = t + 0x1000;
        else if (t >= 0x800)
            *(int *)(base + 0x13C) = t - 0x1000;
        t = *(int *)(base + 0x13C);
        if (abs(t) > 0x800) {
            if (t < 0)
                *(int *)(base + 0x13C) = -0x800;
            else
                *(int *)(base + 0x13C) = 0x800;
        }
        *(short *)(index * 2 + base + 0xE4) = 1;
        break;

    case 1:
        {
        int t1 = *(int *)(base + 0x11C);
        if (t1 != 0) {
            if (abs(t1) >= abs(*(int *)(base + 0x13C)) - speed * speed / 4)
                speed = 0;
        }
        }
        if (*(int *)(base + 0x13C) < 0)
            speed = -speed;

        {
        int d4C = *(int *)(base + 0x4C) - speed;
        if (abs(d4C) < 2) {
            *(int *)(base + 0x4C) = speed;
        } else if (d4C < 0) {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) + 2;
        } else {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) - 2;
        }
        }

        *(int *)(base + 0x11C) += *(int *)(base + 0x4C);
        *(int *)(base + 0xA0) |= 0x20000;
        d = *(int *)(base + 0x13C) - *(int *)(base + 0x11C);
        if (d < 0)
            d = *(int *)(base + 0x11C) - *(int *)(base + 0x13C);
        if (d < 0x200)
            k = (0x200 - d) * 8;
        else
            k = 0;
        rate *= k;
        rate /= 0x1000;
        if (rate < 4)
            rate = 4;
        func_8004D13C((int)base, rate);
        if (*(int *)(base + 0x4C) != 0)
            break;
        if (speed != 0)
            return 0;
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x114) = 0;
        *(V16 *)(base + 0x68) = *(V16 *)(base + 0x34);
        *(short *)(index * 2 + base + 0xE4) = 2;
        break;

    case 2:
        *(int *)(base + 0xA0) |= 0x30000;
        func_8004C064((int *)(base + 0x34));
        {
        int t2 = *(int *)(base + 0x114);
        if (t2 != 0 && abs(t2) >= 0x800 - rate * rate / 4)
            rate = 0;
        }

        diff = *(int *)(base + 0x44) - rate;
        if (abs(diff) < 2) {
            *(int *)(base + 0x44) = rate;
        } else if (diff < 0) {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) + 2;
        } else {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) - 2;
        }
        *(int *)(base + 0x114) += rate;
        if (rate != 0)
            break;
        if (*(int *)(base + 0x44) != 0)
            return 0;
        *(int *)(base + 0x4C) = 0;
        *(short *)(index * 2 + base + 0xE4) = 3;
        break;

    case 3:
        if (func_8004CFD0((int)base, speed) & func_8004D13C((int)base, rate)) {
            *(short *)(p + 0xE4) = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Four-state update of the record at base (state halfword index of +0xE4):
   state 2 steps +0x48 toward speed by one per call, adds it to the angle
   +0x118 and sets +0x34/+0x3C from rsin of it, and moves to state 3 once
   speed and +0x48 are 0; state 3 returns 1 when the two checks pass. */
int func_8004FDC4(int base, int index, int rate, int speed, int a4)
{
    switch (STATE) {
    case 0:
        W(0x44) = 0;
        W(0x48) = 0;
        W(0x4C) = 0;
        W(0x114) = 0;
        W(0x118) = 0;
        W(0x11C) = 0;
        STATE = 1;
        break;
    case 1:
        speed = func_8004CFD0(base, a4) & func_8004D13C(base, rate);
        if (speed) {
            STATE = 2;
            W(0x48) = 0;
        }
        break;
    case 2: {
        int a, t, d, v, x, z;
        W(0xA0) |= 0x10000;
        a = W(0x118);
        if (a != 0) {
            int sq = speed * speed / 2;
            if (abs(a) >= 0x800 - sq)
                speed = 0;
        }
        if (W(0x13C) < 0)
            speed = -speed;
        v = W(0x48);
        d = v - speed;
        if (abs(d) <= 0)
            W(0x48) = speed;
        else {
            t = v - 1;
            if (d < 0)
                t = v + 1;
            W(0x48) = t;
        }
        x = W(0x118) + W(0x48);
        W(0x118) = x;
        W(0x34) = rsin(abs(x) << 1) >> 4;
        z = W(0x38) + W(0x48);
        W(0x38) = z;
        if (z < -0x800)
            W(0x38) = z + 0x1000;
        else if (z >= 0x800)
            W(0x38) = z - 0x1000;
        W(0x3C) = rsin(W(0x118)) >> 2;
        if (speed == 0) {
            if (W(0x48) != 0)
                return 0;
            W(0x44) = 0;
            W(0x4C) = 0;
            STATE = 3;
        }
        break;
    }
    case 3:
        speed = func_8004CFD0(base, a4) & func_8004D13C(base, rate);
        if (speed) {
            STATE = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Steps the two-state machine in the short at 0xE4 + index * 2: state 0
   clears 0x114..0x11C and 0x48; state 1 eases 0x11C towards speed and 0x48
   towards rate (both cut to 0 near the limits at 0x148 and 0x138), adds 0x11C
   to 0x28 and 0x114 and 0x48 to 0x38 (kept in -0x800..0x7FF) and 0x118, and
   returns 1 and goes back to state 0 once both have stopped. */
int func_80050024(int base, int index, int rate, int speed)
{
    switch (STATE) {
    case 0:
        W(0x114) = 0;
        W(0x118) = 0;
        W(0x11C) = 0;
        W(0x48) = 0;
        STATE = 1;
        break;
    case 1: {
        int a, d, v, t, z;
        a = W(0x114);
        if (a != 0) {
            int s = speed >> 11;
            if (abs(a >> 11) >= abs(W(0x148) >> 11) - s * s / 2)
                speed = 0;
        }
        if (W(0x148) < 0)
            speed = -speed;
        v = W(0x11C);
        d = v - speed;
        if (abs(d) < 0x100)
            W(0x11C) = speed;
        else {
            t = v - 0x100;
            if (d < 0)
                t = v + 0x100;
            W(0x11C) = t;
        }
        W(0x28) += W(0x11C);
        do { } while (0); /* FAKE(block): keeps the loads below after the store */

        W(0x114) += W(0x11C);
        a = W(0x118);
        if (a != 0) {
            if (abs(a) >= abs(W(0x138)) - rate * rate / 2)
                rate = 0;
        }
        if (W(0x138) < 0)
            rate = -rate;
        v = W(0x48);
        d = v - rate;
        if (abs(d) <= 0)
            W(0x48) = rate;
        else {
            t = v - 1;
            if (d < 0)
                t = v + 1;
            W(0x48) = t;
        }
        z = W(0x38) + W(0x48);
        W(0x38) = z;
        if (z < -0x800)
            W(0x38) = z + 0x1000;
        else if (z >= 0x800)
            W(0x38) = z - 0x1000;
        W(0x118) += W(0x48);
        if (speed != 0)
            return 0;
        if (W(0x11C) != 0)
            return 0;
        if (rate != 0)
            return 0;
        if (W(0x48) != 0)
            return 0;
        STATE = 0;
        return 1;
    }
    }
    return 0;
}

int func_80050268(void *arg0, int arg1, int arg2, int arg3, int arg4)
{
    char *p = arg0;
    int i = arg1;
    int x, c, d, ad, v;

    switch (*(short *)(p + i * 2 + 0xE4)) {
    case 0:
        *(int *)(p + 0x114) = 0;
        *(int *)(p + 0x11C) = 0;
        *(int *)(p + 0x44) = 0;
        *(int *)(p + 0x48) = 0;
        *(int *)(p + 0x4C) = 0;
        *(int *)(p + 0x78) = 0;
        *(int *)(p + 0x7C) = 0;
        *(int *)(p + 0x80) = 0;
        *(int *)(p + 0x58) = 0;
        *(int *)(p + 0x5C) = 0;
        *(int *)(p + 0x60) = 0;
        *(Quad4 *)(p + 0x68) = *(Quad4 *)(p + 0x34);
        *(char *)(p + 0x8A) = 9;
        *(int *)(p + 0x158) = 0x18000;
        *(int *)(p + 0x54) = 0;
        *(int *)(p + 0x10C) = 0;
        *(int *)(p + 0x110) = arg4;
        *(short *)(p + i * 2 + 0xE4) = 1;
        break;

    case 1:
        if (*(int *)(p + 0x54) > 0xBFFF)
            *(short *)(p + i * 2 + 0xE4) = 2;
        break;

    case 2:
        *(int *)(p + 0xA0) |= 0x80000;
        x = arg2 * arg2 / 2;
        if (*(int *)(p + 0x114) >= 0x88 - x)
            arg2 = 0;
        c = *(int *)(p + 0x11C);
        d = c - arg2;
        ad = abs(d);
        if (ad <= 0) {
            *(int *)(p + 0x11C) = arg2;
        } else {
            if (d >= 0)
                v = c - 1;
            else
                v = c + 1;
            *(int *)(p + 0x11C) = v;
        }
        *(int *)(p + 0x114) = *(int *)(p + 0x114) + *(int *)(p + 0x11C);
        *(int *)(p + 0x34) = *(int *)(p + 0x34) + *(int *)(p + 0x11C);
        if (arg2 != 0)
            break;
        if (*(int *)(p + 0x11C) != 0)
            return 0;
        *(short *)(p + i * 2 + 0xE4) = 3;
        break;

    case 3:
        *(int *)(p + 0xA0) |= 0x80000;
        *(int *)(p + 0x68) = *(int *)(p + 0x68) + arg3;
        if (*(int *)(p + 0x68) < *(int *)(p + 0x34))
            return 0;
        *(int *)(p + 0x68) = *(int *)(p + 0x34);
        *(short *)(p + i * 2 + 0xE4) = 4;
        break;

    case 4:
        if (*(int *)(p + 0x28) < -0xBB8000) {
            *(char *)(p + 0x8A) = 1;
            *(short *)(p + i * 2 + 0xE4) = 0;
            return 1;
        }
        break;
    }

    return 0;
}
