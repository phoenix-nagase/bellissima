#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Sets the actor's target speed (f10C) and its step (f110) by its mode
   (c8A): from its speed record in D_800B8138 (its speeds and accel),
   the tracked entry in tgt_records or another actor's speed, scaled by
   f108 and clamped to the record's limits; then moves f10C toward it and,
   when it changed, stores the result in f54 and sets 0x10000 in fA0. */
void ai_update_speed(Actor *self)
{
    AiAcSpec *sp;
    TgtRecord *t;
    int s1;
    int s0;
    int s5;
    int d;
    int v;
    int step;
    int k;

    sp = D_800B8138 + self->spec;
    s1 = sp->accel;
    s5 = 0;
    switch ((unsigned char)self->c8A) {
    case 0:
        s0 = self->base_speed;
        s5 = 0;
        break;
    case 1:
        s0 = sp->spd_cruise;
        self->accel = s1 >> 1;
        break;
    case 2:
        s0 = sp->spd_min;
        self->accel = s1 >> 2;
        break;
    case 3:
        s0 = sp->spd_max;
        self->accel = s1 >> 1;
        break;
    case 4:
        s0 = sp->spd_cruise;
        self->accel = s1;
        break;
    case 5:
        t = tgt_records + self->tgt;
        if (t->target >= 0) {
            s0 = ((Actor *)D_800BC790[t->target])->m.speed;
            switch (tgt_range_band(t->to_tgt.dist)) {
            case 4:
                s0 = s0 * 300;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                break;
            case 2:
            case 3:
                s0 = s0 * 140 / 100;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 70 / 2048 + 30);
                s0 = s0 / 100;
                break;
            case 1:
                s0 = s0 * 119 / 100;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                s1 = s1 / 4;
                break;
            case 0:
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 30 / 2048 + 70);
                s1 = s1 * 40 / 100;
                s0 = s0 / 100;
                break;
            default:
                s0 = sp->spd_cruise;
                break;
            }
            if (t->target == 0) {
                switch (tgt_range_band(t->to_tgt.dist)) {
                case 2:
                    self->accel = s1 * 75 / 100;
                    break;
                case 1:
                    self->accel = s1 * 40 / 100;
                    break;
                case 0:
                    if (t->to_tgt.dist < 0x898) {
                        self->accel = s1 >> 3;
                    } else {
                        self->accel = s1;
                    }
                    break;
                default:
                    self->accel = s1;
                    break;
                }
            }
            if (self->flags & 0x10000) {
                s0 = s0 * 109 / 100;
            }
        } else {
            s0 = sp->spd_cruise;
        }
        break;
    case 6:
        {
        int r = tgt_tailer(self);
        s5 = 1;
        if (r >= 0) {
            s0 = ((Actor *)D_800BC790[r])->m.speed;
            if (r == 0) {
                switch (tgt_range_band(((int *)self)[3])) {
                case 3:
                case 4:
                    s0 = sp->spd_cruise;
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
                    s0 = sp->spd_cruise;
                    break;
                }
            } else {
                s0 = sp->spd_cruise;
            }
        } else {
            s0 = sp->spd_cruise;
        }
        }
        self->accel = s1;
        if (sp->spd_cruise * 140 / 100 < s0) {
            s0 = sp->spd_cruise * 140 / 100;
        }
        break;
    case 7:
        self->accel = s1;
        t = tgt_records + self->tgt;
        s0 = sp->spd_cruise;
        if (t->pursuer >= 0) {
            self->accel = s1 >> 5;
            if (self->accel < 0x20) {
                self->accel = 0x20;
            }
            t = tgt_records + t->pursuer;
            switch (t->grade) {
            case 2:
                s0 = s0 * 65 / 100;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 70 / 2048 + 30);
                s0 = s0 / 100;
                break;
            case 1:
                s0 = s0 * 90 / 100;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 50 / 2048 + 50);
                s0 = s0 / 100;
                break;
            case 0:
                s0 = s0 * 105 / 100;
                s0 = s0 * ((0x800 - abs(t->hdg_diff)) * 30 / 2048 + 70);
                s0 = s0 / 100;
                break;
            case 3:
            case 4:
            default:
                s0 = sp->spd_cruise;
                break;
            }
        }
        break;
    case 8:
        t = tgt_records + self->tgt;
        s0 = sp->spd_cruise;
        if (t->pursuer == 0) {
            switch (tgt_range_band(((int *)self)[3])) {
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
        self->accel = s1;
        break;
    case 9:
        s0 = self->set_speed;
        s5 = 1;
        break;
    }
    s0 = s0 * (self->speed_scale_fx >> 4);
    s0 = s0 >> 8;
    if ((unsigned char)self->c8A != 9) {
        if (s0 < sp->spd_min) {
            s0 = sp->spd_min;
        } else if (s0 > sp->spd_max) {
            s0 = sp->spd_max;
        }
    }
    v = self->base_speed;
    step = self->accel;
    d = v - s0;
    if (abs(d) < step) {
        v = s0;
    } else if (d > 0) {
        k = self->m.speed >> 11;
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
        k = self->m.speed >> 11;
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
    self->base_speed = v;
    if (s5 != 0) {
        v = v * (self->m.rot.pitch + 0x1000) / 4096;
    }
    if (d != 0 || self->base_speed != v) {
        self->m.speed = v;
        self->flags2 |= 0x10000;
    }
}
