#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/ai.h"
#include "dat00/obj.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* Steps p->unk10C towards a1 by a2, the step scaled by the band of
   p->unk54, and flags p when the value changed. */
inline int ai_step_speed(Actor *p, int a1, int a2, int a3)
{
    int n;
    int diff;
    int d;

    n = p->base_speed;
    /* PERFRAME(step): the actor's speed moves toward its target by a2 a
       step: the aircraft's accel (ai_ac_specs) or a share of it, shifted up
       to 3 left when slowing and up to 6 right when gaining by the band of
       its speed, and never less than 1. A shifted whole number: at a
       shorter step the small ones round to 1 or 0. */
    diff = n - a1;
    d = abs(diff);

    if (d < a2) {
        n = a1;
    } else if (diff > 0) {
        int v = p->m.speed >> 11;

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
        int v = p->m.speed >> 11;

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

    p->base_speed = n;

    if (a3) {
        n = (n * (p->m.rot.pitch + 0x1000)) / 4096;
    }

    if (diff != 0 || p->base_speed != n) {
        p->m.speed = n;
        p->flags2 |= 0x10000;
    }

    return diff;
}

/* Sets the actor's target speed (f10C) and its step (f110) by its mode
   (c8A): from its speed record in ai_ac_specs (its speeds and accel),
   the tracked entry in tgt_records or another actor's speed, scaled by
   f108 and clamped to the record's limits; then moves f10C toward it with
   ai_step_speed, which is expanded here. */
void ai_update_speed(Actor *self)
{
    AiAcSpec *sp;
    TgtRecord *t;
    int s1;
    int s0 UNSET_INIT(0);
    int s5;

    sp = ai_ac_specs + self->spec;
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
            s0 = obj_table[t->target]->m.speed;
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
            s0 = obj_table[r]->m.speed;
            if (r == 0) {
                switch (tgt_range_band(self->plr_dist)) {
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
            switch (tgt_range_band(self->plr_dist)) {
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
    ai_step_speed(self, s0, self->accel, s5);
}
