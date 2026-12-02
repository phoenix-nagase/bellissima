#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Sets the actor's target speed (f10C) and its step (f110) by its mode
   (c8A): from its speed record in D_800B8138 (f4..fC limits, f24 step),
   the tracked entry in D_800B7F24 or another actor's speed, scaled by
   f108 and clamped to the record's limits; then moves f10C toward it and,
   when it changed, stores the result in f54 and sets 0x10000 in fA0. */
void func_8005B7C0(Actor *self)
{
    Spd5B7C0 *sp;
    Trk5B7C0 *t;
    int s1;
    int s0;
    int s5;
    int a; /* FAKE(pad): unused local; purpose unknown */
    int d;
    int v;
    int step;
    int k;

    sp = (Spd5B7C0 *)D_800B8138 + self->s94;
    s1 = sp->f24;
    s5 = 0;
    switch ((unsigned char)self->c8A) {
    case 0:
        s0 = self->f10C;
        s5 = 0;
        break;
    case 1:
        s0 = sp->f8;
        self->f110 = s1 >> 1;
        break;
    case 2:
        s0 = sp->f4;
        self->f110 = s1 >> 2;
        break;
    case 3:
        s0 = sp->fC;
        self->f110 = s1 >> 1;
        break;
    case 4:
        s0 = sp->f8;
        self->f110 = s1;
        break;
    case 5:
        t = (Trk5B7C0 *)D_800B7F24 + self->s8C;
        if (t->f4 >= 0) {
            s0 = ((Actor *)D_800BC790[t->f4])->f54;
            switch (func_8005B5C4(t->f2C)) {
            case 4:
                s0 = s0 * 300;
                s0 = s0 * ((0x800 - abs(t->f14)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                break;
            case 2:
            case 3:
                s0 = s0 * 140 / 100;
                s0 = s0 * ((0x800 - abs(t->f14)) * 70 / 2048 + 30);
                s0 = s0 / 100;
                break;
            case 1:
                s0 = s0 * 119 / 100;
                s0 = s0 * ((0x800 - abs(t->f14)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                s1 = s1 / 4;
                break;
            case 0:
                s0 = s0 * ((0x800 - abs(t->f14)) * 30 / 2048 + 70);
                s1 = s1 * 40 / 100;
                s0 = s0 / 100;
                break;
            default:
                s0 = sp->f8;
                break;
            }
            if (t->f4 == 0) {
                switch (func_8005B5C4(t->f2C)) {
                case 2:
                    self->f110 = s1 * 75 / 100;
                    break;
                case 1:
                    self->f110 = s1 * 40 / 100;
                    break;
                case 0:
                    if (t->f2C < 0x898) {
                        self->f110 = s1 >> 3;
                    } else {
                        self->f110 = s1;
                    }
                    break;
                default:
                    self->f110 = s1;
                    break;
                }
            }
            if (self->flags & 0x10000) {
                s0 = s0 * 109 / 100;
            }
        } else {
            s0 = sp->f8;
        }
        break;
    case 6:
        {
        int r = func_8005A2AC(self);
        s5 = 1;
        if (r >= 0) {
            s0 = ((Actor *)D_800BC790[r])->f54;
            if (r == 0) {
                switch (func_8005B5C4(((int *)self)[3])) {
                case 3:
                case 4:
                    s0 = sp->f8;
                    s1 = s1 / 2;
                    break;
                case 2:
                    s1 = s1 * 35 / 100;
                    break;
                case 1:
                    s1 = s1 * 7 / 100;
                    break;
                case 0:
                    s1 = s1 * 12 / 100;
                    break;
                default:
                    s0 = sp->f8;
                    break;
                }
            } else {
                s0 = sp->f8;
            }
        } else {
            s0 = sp->f8;
        }
        }
        self->f110 = s1;
        if (sp->f8 * 140 / 100 < s0) {
            s0 = sp->f8 * 140 / 100;
        }
        break;
    case 7:
        self->f110 = s1;
        t = (Trk5B7C0 *)D_800B7F24 + self->s8C;
        s0 = sp->f8;
        if (t->fC >= 0) {
            self->f110 = s1 >> 5;
            if (self->f110 < 0x20) {
                self->f110 = 0x20;
            }
            t = (Trk5B7C0 *)D_800B7F24 + t->fC;
            switch (t->f18) {
            case 2:
                s0 = s0 * 65 / 100;
                s0 = s0 * ((0x800 - abs(t->f14)) * 70 / 2048 + 30);
                s0 = s0 / 100;
                break;
            case 1:
                s0 = s0 * 90 / 100;
                s0 = s0 * ((0x800 - abs(t->f14)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                break;
            case 0:
                s0 = s0 * 105 / 100;
                s0 = s0 * ((0x800 - abs(t->f14)) * 30 / 2048 + 70);
                s0 = s0 / 100;
                break;
            case 3:
            case 4:
            default:
                s0 = sp->f8;
                break;
            }
        }
        break;
    case 8:
        t = (Trk5B7C0 *)D_800B7F24 + self->s8C;
        s0 = sp->f8;
        if (t->fC == 0) {
            switch (func_8005B5C4(((int *)self)[3])) {
            case 2:
                s1 = s1 * 48 / 100;
                break;
            case 1:
                s1 = s1 * 60 / 100;
                break;
            case 0:
                s1 = s1 * 70 / 100;
                break;
            }
        }
        self->f110 = s1;
        break;
    case 9:
        s0 = self->f158;
        s5 = 1;
        break;
    }
    s0 = s0 * (self->f108 >> 4);
    s0 = s0 >> 8;
    if ((unsigned char)self->c8A != 9) {
        if (s0 < sp->f4) {
            s0 = sp->f4;
        } else if (s0 > sp->fC) {
            s0 = sp->fC;
        }
    }
    v = self->f10C;
    step = self->f110;
    d = v - s0;
    if (abs(d) < step) {
        v = s0;
    } else if (d > 0) {
        k = self->f54 >> 11;
        if (k > 200) {
            step *= 8;
        } else if (k > 150) {
            step *= 4;
        } else if (k > 80) {
            step *= 2;
        }
        if (step <= 0) step = 1;
        v = v - step;
    } else {
        k = self->f54 >> 11;
        if (k > 200) {
            step >>= 6;
        } else if (k > 150) {
            step >>= 4;
        } else if (k > 100) {
            step >>= 3;
        } else if (k > 80) {
            step >>= 2;
        } else if (k > 70) {
            step >>= 1;
        }
        if (step <= 0) step = 1;
        v = v + step;
    }
    self->f10C = v;
    if (s5 != 0) {
        v = v * (self->f34 + 0x1000) / 4096;
    }
    if (d != 0 || self->f10C != v) {
        self->f54 = v;
        self->fA0 |= 0x10000;
    }
}
