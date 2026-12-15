/* ai_update and the maneuver steering primitives (mnv_*); also the vector and angle helpers they use. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/obj.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* This file's .data, 0x800AB3F4-0x800AB414. */
Blk32 gte_identity = { { 0x1000, 0, 0x1000, 0, 0x1000 } };

/* Per-frame update of an active actor: deactivates kind 1 and 3 actors that
   are far from the player, refreshes the bearing to the player in its
   tgt_records record every 16 frames, then runs the aircraft update
   (ai_air_update, flag bit 0) or ai_surface_update. */
int ai_update(char *obj)
{
    int idx;
    int time;
    int f;
    int flags;
    int v;
    TgtRecord *rec;
    unsigned short tmp;

    if (((Actor *)obj)->c88 != 0) {
        if (((Actor *)obj)->c88 == 1
            && ((Actor *)obj)->plr_dist > 0xFFFF) {
            ((Actor *)obj)->flags &= ~0x200;
            RETURN_UNSET;
        }
        if (((Actor *)obj)->c88 == 3
            && ((Actor *)obj)->plr_dist > 0x88B8) {
            ((Actor *)obj)->flags &= ~0x200;
            RETURN_UNSET;
        }

        idx = ((Actor *)obj)->tgt;
        tmp = *(unsigned short *)&((Actor *)obj)->flags2;
        time = ((Actor *)obj)->plr_dist;
        ((Actor *)obj)->flags2 = tmp;
        rec = tgt_records + idx;

        if (time <= 0x8FFFF && (((Actor *)obj)->flags & 0x20000)) {
            v = sys_frame_count;
            f = rec->flags;
            flags = f | 4;
            rec->flags = flags;
            if (v % 16 == ((Actor *)obj)->tgt / 4) {
                vec_bearing(obj + 0x24,
                              (char *)obj_table[0] + 0x24,
                              &rec->to_plr);
                /* PERFRAME(every): the bearing to the player is worked out
                   on one step in 16 of the mode's count, each actor on its
                   own (its number / 4): how often it sees the player. */
                rec->flags |= 2;
            } else {
                rec->flags = flags & ~2;
            }
        } else {
            rec->flags &= ~6;
        }

        if (((Actor *)obj)->flags & 1)
            ai_air_update(obj);
        else
            ai_surface_update(obj);
    } else {
        if (((Actor *)obj)->mode != 1
            && ((Actor *)obj)->hp <= 0) {
            ((Actor *)obj)->c88 = 2;
        }
    }
    FELL_OFF(0);
}

/* Angles from point a to point b (12-bit fixed point coordinates >> 11):
   out[0] the elevation, out[1] the heading, out[2] 0. */
void vec_angles_to(void *va, int *b, int *out) {
    int *a = va;
    int dx;
    int dz;
    int dy;
    int d;
    int r;
    dx = (a[0] >> 11) - (b[0] >> 11);
    dx = -dx;
    dz = (a[2] >> 11) - (b[2] >> 11);
    dy = (a[1] >> 11) - (b[1] >> 11);
    d = SquareRoot0(dx * dx + dz * dz);
    if (d == 0)
        d = 1;
    out[0] = catan((dy << 12) / d);
    if (dz == 0)
        dz = 1;
    r = -catan((dx << 12) / dz);
    out[1] = r;
    if (dz >= 0) {
        if (dx >= 0)
            r += 0x800;
        else
            r -= 0x800;
        out[1] = r;
    }
    out[2] = 0;
}

/* As vec_bearing, with a's frame built from its x and y angles only. */
void vec_bearing_noroll(Motion *a, VECTOR *b, Bearing *o)
{
    int m[4];
    short rot[4];
    Blk32 mat;
    int mag;
    int dx, dy, dz;
    int ax, az;
    int scale;

    rot[2] = 0;
    rot[0] = -a->rot.pitch;
    rot[1] = -a->rot.yaw;
    RotMatrix((SVECTOR *)rot, (MATRIX *)&mat);
    SetRotMatrix((MATRIX *)&mat);
    SetTransMatrix((MATRIX *)&gte_identity);

    dx = (a->pos.vx >> 11) - (b->vx >> 11);
    dy = (a->pos.vy >> 11) - (b->vy >> 11);
    dz = (a->pos.vz >> 11) - (b->vz >> 11);

    ax = abs(dx) + abs(dy) + abs(dz);

    if (ax > 0xAFFF)
        scale = 0x100000;
    else
        scale = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (scale > 0x7FFF) {
        rot[0] = dx >> 8;
        rot[1] = dy >> 8;
        rot[2] = dz >> 8;
    } else {
        rot[0] = dx;
        rot[1] = dy;
        rot[2] = dz;
    }

    RotTrans((SVECTOR *)rot, (VECTOR *)m, (long *)&mag);

    dx = -m[0];
    dz = m[2];
    dy = m[1];

    mag = SquareRoot0(dx * dx + dz * dz);
    if (mag == 0) mag = 1;

    o->pitch = ratan2(dy, mag);

    if (dz == 0) dz = 1;

    az = -catan((dx << 12) / dz);
    o->yaw = az;
    if (dz >= 0) {
        if (dx >= 0) az = az + 0x800;
        else az = az - 0x800;
        o->yaw = az;
    }

    o->dist = scale;
    if (dz > 0) o->dist = -scale;

    if (dx == 0) dx = 1;

    dz = -ratan2(dy, dx);
    dz += 0x400;
    if (dz >= 0x800) dz -= 0x1000;
    if (dz < -0x800) dz += 0x1000;

    o->roll = dz;
}

/* Loads the 32-byte matrix template gte_identity into m, then applies the three rotations in angles (indices 1, 0, 2). */
inline void gte_matrix_yxz(short *angles, Blk32 *m) {
    *m = gte_identity;
    RotMatrixY(angles[1], (MATRIX *)m);
    RotMatrixX(angles[0], (MATRIX *)m);
    RotMatrixZ(angles[2], (MATRIX *)m);
}

/* Camera-style look-at: from the position a (and its three rotation angles) to b, writes elevation, heading,
   roll and distance to o, like vec_bearing_noroll with a third rotation axis. */
void vec_bearing(void *pa, void *pb, void *po)
{
    Motion *a = (Motion *)pa;
    VECTOR *b = (VECTOR *)pb;
    Bearing *o = (Bearing *)po;
    int m[4];
    short rot[4];
    Blk32 mat;
    int pad[8]; /* FAKE(pad): frame size */
    int mag;
    int dx, dy, dz;
    int ax, az;
    int scale;

    rot[2] = -a->rot.roll;
    rot[0] = -a->rot.pitch;
    rot[1] = -a->rot.yaw;
    gte_matrix_yxz(rot, &mat);
    SetRotMatrix((MATRIX *)&mat);
    SetTransMatrix((MATRIX *)&gte_identity);

    dx = (a->pos.vx >> 11) - (b->vx >> 11);
    dy = (a->pos.vy >> 11) - (b->vy >> 11);
    dz = (a->pos.vz >> 11) - (b->vz >> 11);

    ax = abs(dx) + abs(dy) + abs(dz);

    if (ax > 0xAFFF)
        scale = 0x100000;
    else
        scale = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (scale > 0x7FFF) {
        rot[0] = dx >> 8;
        rot[1] = dy >> 8;
        rot[2] = dz >> 8;
    } else {
        rot[0] = dx;
        rot[1] = dy;
        rot[2] = dz;
    }

    RotTrans((SVECTOR *)rot, (VECTOR *)m, (long *)&mag);

    dx = -m[0];
    dz = m[2];
    dy = m[1];

    mag = SquareRoot0(dx * dx + dz * dz);
    if (mag == 0) mag = 1;

    o->pitch = ratan2(dy, mag);

    if (dz == 0) dz = 1;

    az = -catan((dx << 12) / dz);
    o->yaw = az;
    if (dz >= 0) {
        if (dx >= 0) az = az + 0x800;
        else az = az - 0x800;
        o->yaw = az;
    }

    o->dist = scale;
    if (dz > 0) o->dist = -scale;

    if (dx == 0) dx = 1;

    dz = -ratan2(dy, dx);
    dz += 0x400;
    if (dz >= 0x800) dz -= 0x1000;
    if (dz < -0x800) dz += 0x1000;

    o->roll = dz;
}

/* Places d relative to a: position a + R(a's angles) * the local offset b,
   angles a's plus c (wrapped, pitch folded by obj_fold_pitch). */
void obj_place_relative(int *a, int *b, int *c, int *d) {
    int pad[26]; /* FAKE(pad): frame size */
    int v3[4];
    short sv[4];
    int mat[8];
    int out[2];

    sv[0] = a[4];
    sv[1] = a[5];
    sv[2] = a[6];
    RotMatrixYXZ((SVECTOR *)sv, (MATRIX *)mat);

    SetRotMatrix((MATRIX *)mat);
    mat[7] = 0;
    mat[6] = 0;
    mat[5] = 0;
    SetTransMatrix((MATRIX *)mat);

    sv[0] = b[0] >> 11;
    sv[1] = b[1] >> 11;
    sv[2] = b[2] >> 11;
    RotTrans((SVECTOR *)sv, (VECTOR *)v3, (long *)out);

    d[0] = a[0] + (v3[0] << 11);
    d[1] = a[1] + (v3[1] << 11);
    d[2] = a[2] + (v3[2] << 11);

    *(V4 *)&d[4] = *(V4 *)&a[4];

    d[6] = d[6] + c[2];
    if (d[6] < -0x800)
        d[6] = d[6] + 0x1000;
    else if (d[6] >= 0x800)
        d[6] = d[6] - 0x1000;

    d[5] = d[5] + c[1];
    if (d[5] < -0x800)
        d[5] = d[5] + 0x1000;
    else if (d[5] >= 0x800)
        d[5] = d[5] - 0x1000;

    d[4] = d[4] + c[0];
    obj_fold_pitch(&d[4]);
}

/* Folds a pitch beyond +-0x400 (over the vertical) back into range by
   turning yaw and roll half a circle. */
void obj_fold_pitch(int *a) {
    if (a[0] >= 0x400) {
        a[0] = 0x800 - a[0];
        a[1] += 0x800;
        if (a[1] < -0x800) a[1] += 0x1000;
        else if (a[1] >= 0x800) a[1] -= 0x1000;
        a[2] += 0x800;
        if (a[2] < -0x800) a[2] += 0x1000;
        else if (a[2] >= 0x800) a[2] -= 0x1000;
    }
    if (a[0] < -0x400) {
        a[0] = -0x800 - a[0];
        a[1] += 0x800;
        if (a[1] < -0x800) a[1] += 0x1000;
        else if (a[1] >= 0x800) a[1] -= 0x1000;
        a[2] += 0x800;
        if (a[2] < -0x800) a[2] += 0x1000;
        else if (a[2] >= 0x800) a[2] -= 0x1000;
    }
}

#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* Banked turn toward the bearing b (heading b[1]) and the height difference c.
   State 0 clears the rates at 0x44, 0x48 and 0x4C and enters 1; state 1 moves each rate by at most 2 toward a target derived from b and the limits, adds it to 0x34, 0x38 or 0x3C (angles wrapped) and flags 0x10000 at 0xA0 while turning. Returns the sign bit of b[4]. */
int mnv_bank_steer(Actor *p, int a, Bearing *b, int c, int d, int e, int f, int g, int h)
{
    int t, v, w0, w1, w2, w3, w4, w5, w6;

    switch (p->st[a]) {
    case 0:
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.yaw = 0;
        p->m.rot_rate.roll = 0;
        p->st[a] = 1;
        break;
    case 1:
        /* PERFRAME(step): each angle's rate moves 2 a step toward the rate
           wanted and the angle moves by its rate a step; a rate is dropped
           to 2 or 0 once what is left is under rate * rate / 4, the angle
           covered while it falls 2 a step. Rates are whole angle units a
           step and their changes 1, 2 or 4 a step: an acceleration per step
           squared, the finest state the maneuvers need at a shorter step.
           The same in every mnv_ function of this file. */
        t = b->yaw;
        if (ABS(t) >= 0x1C8) {
            if (t < 0)
                w0 = -g;
            else
                w0 = g;
        } else {
            w0 = g * t / 455;
            if (ABS(w0) < 0x22) {
                w0 = 0x22;
                if (t < 0)
                    w0 = -0x22;
            }
            if (ABS(b->yaw) < 0xB)
                w0 = 0;
        }
        w0 -= p->m.rot.roll;
        if (w0 < 0)
            h = -h;
        w0 = ABS(w0);
        if (h * h / 4 >= w0) {
            if (w0 < 3)
                h = 0;
            else if (h < 0)
                h = -2;
            else
                h = 2;
        }
        v = p->m.rot_rate.roll;
        w1 = v - h;
        if (ABS(w1) < 2)
            p->m.rot_rate.roll = h;
        else if (w1 >= 0)
            p->m.rot_rate.roll = v - 2;
        else
            p->m.rot_rate.roll = v + 2;
        v = p->m.rot.roll + p->m.rot_rate.roll;
        p->m.rot.roll = v;
        if (v < -0x800)
            p->m.rot.roll = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.roll = v - 0x1000;

        v = p->m.rot.roll;
        t = f * v / 1024;
        if (t == 0) {
            t = 1;
            if (v < 0)
                t = -1;
        }
        w2 = ABS(b->yaw);
        if (t * t / 4 >= w2)
            t = 0;
        v = p->m.rot_rate.yaw;
        w3 = v - t;
        if (ABS(w3) < 2)
            p->m.rot_rate.yaw = t;
        else if (w3 >= 0)
            p->m.rot_rate.yaw = v - 2;
        else
            p->m.rot_rate.yaw = v + 2;
        v = p->m.rot.yaw + p->m.rot_rate.yaw;
        p->m.rot.yaw = v;
        if (v < -0x800)
            p->m.rot.yaw = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.yaw = v - 0x1000;

        v = ABS(c >> 11);
        if (v < 12000)
            v = d * v / 12000;
        else
            v = d;
        if (c > 0)
            v = -v;
        w4 = p->m.rot.roll;
        if (ABS(w4) > 0x400)
            t = e * ABS(0x800 - w4) / 1024;
        else
            t = e * ABS(0x400 - w4) / 1024;
        if (t == 0)
            t = 1;
        v -= p->m.rot.pitch;
        if (v < 0)
            t = -t;
        w5 = ABS(v);
        if (w5 < t * t / 4) {
            if (w5 >= 3)
                t = (v < 0) ? -2 : 2;
            else
                t = 0;
        }
        v = p->m.rot_rate.pitch;
        w6 = v - t;
        if (ABS(w6) < 2)
            p->m.rot_rate.pitch = t;
        else if (w6 >= 0)
            p->m.rot_rate.pitch = v - 2;
        else
            p->m.rot_rate.pitch = v + 2;
        p->m.rot.pitch = p->m.rot.pitch + p->m.rot_rate.pitch;
        obj_fold_pitch(&p->m.rot.pitch);
        if (p->m.rot_rate.roll != 0 || p->m.rot_rate.yaw != 0)
            p->flags2 |= 0x10000;
        break;
    }
    return (unsigned int)b->dist >> 31;
}

/* Pitch change in state slot a (f34 is the pitch, f44 its rate, f134 the
   change asked for): steps f44 by 2 toward a speed scaled by c,
   adds it to f34 and to the distance f114, then eases f44 to +-2 and
   returns 1 once f114 reaches f134. */
int mnv_pitch_by(Actor *p, int a, int b, int c)
{
    int fc;
    int spd;
    int d;
    int t;
    int cond;
    int stv;

    fc = p->m.rot.roll;
    if (abs(fc) >= 0x401) {
        t = 0x800 - fc;
        if (t < 0)
            t = fc - 0x800;
    } else {
        t = 0x400 - fc;
        if (t < 0)
            t = fc - 0x400;
    }
    spd = c * t / 1024;
    if (spd == 0)
        spd = 1;
    if (p->goal.pitch < 0)
        spd = -spd;

    stv = p->st[a];
    switch (stv) {
    case 0:
        p->m.rot_rate.pitch = 0;
        p->turned_pitch = 0;
        p->st[a] = 1;
        break;
    case 1: {
        /* PERFRAME(step): the pitch's rate moves 2 a step toward the rate
           wanted (1 a step toward 2 at the end), the pitch by its rate a
           step, and turned_pitch adds the rates up to the angle asked for;
           the slowing starts rate * rate / 4 before it. */
        int d1 = p->m.rot_rate.pitch - spd;
        if (abs(d1) < 2) {
            p->m.rot_rate.pitch = spd;
        } else if (d1 >= 0) {
            p->m.rot_rate.pitch = p->m.rot_rate.pitch - 2;
        } else {
            p->m.rot_rate.pitch = p->m.rot_rate.pitch + 2;
        }

        p->m.rot.pitch = p->m.rot.pitch + p->m.rot_rate.pitch;
        obj_fold_pitch(&p->m.rot.pitch);
        p->flags2 |= 0x10000;
        p->turned_pitch = p->turned_pitch + p->m.rot_rate.pitch;

        if (p->goal.pitch > 0)
            cond = p->turned_pitch < p->goal.pitch - spd * spd / 4;
        else
            cond = p->goal.pitch + spd * spd / 4 < p->turned_pitch;

        if (!cond) {
            p->st[a] = 2;
        } else if (abs(p->m.rot.pitch) > b - spd * spd / 4) {
            p->turned_pitch = p->goal.pitch;
            p->st[a] = 2;
        }
        break;
    }
    case 2:
        if (spd < 0) {
            int k = -2;
            int e = p->m.rot_rate.pitch - k;

            if (abs(e) <= 0) {
                p->m.rot_rate.pitch = k;
            } else if (e < 0) {
                p->m.rot_rate.pitch = p->m.rot_rate.pitch + 1;
            } else {
                p->m.rot_rate.pitch = p->m.rot_rate.pitch - 1;
            }
            d = e;
        } else {
            int e = p->m.rot_rate.pitch - 2;

            if (abs(e) <= 0) {
                p->m.rot_rate.pitch = stv;
            } else if (e >= 0) {
                p->m.rot_rate.pitch = p->m.rot_rate.pitch - 1;
            } else {
                p->m.rot_rate.pitch = p->m.rot_rate.pitch + 1;
            }
            d = e;
        }

        if (p->goal.pitch > 0) {
            if (d == 0 && p->turned_pitch >= p->goal.pitch) {
                p->st[a] = 0;
                return 1;
            }
        } else {
            if (d == 0 && p->goal.pitch >= p->turned_pitch) {
                p->st[a] = 0;
                return 1;
            }
        }
        p->m.rot.pitch = p->m.rot.pitch + p->m.rot_rate.pitch;
        obj_fold_pitch(&p->m.rot.pitch);
        p->flags2 |= 0x10000;
        p->turned_pitch = p->turned_pitch + p->m.rot_rate.pitch;
        break;
    }
    return 0;
}

#define STEP(x, t) { int w_ = (x) - (t); if (abs(w_) < 1) (x) = (t); else if (w_ < 0) (x) = (x) + 1; else (x) = (x) - 1; }

/* Climb or dive by the height 0x148 (0x128 sums the vertical speed 0x5C),
   pitching (0x34) and then levelling with mnv_level_pitch.
   Slot i of p. State 0 clears 0x44 and 0x128 and enters 1, unless 0x148
   is 0 (returns 1). State 1 slows rate by steps as the distance from 0x128
   to 0x148 shrinks, sets the target 0x134 from sp, moves the rate at 0x44
   by one toward what reaches it, adds that to the angle at 0x34 (wrapped)
   and advances 0x128 by 0x5C; it enters 2 once the remaining distance is
   within reach. State 2 advances 0x128 and returns 1, back in state 0,
   when mnv_level_pitch(p, rate) does. */
int mnv_climb_by(Actor *p, int i, int sp, int rate)
{
    int d, ad, v, lim, ang, t3;

    switch (p->st[i]) {
    case 0:
        p->m.rot_rate.pitch = 0;
        p->climbed = 0;
        if (p->goal_dy == 0)
            return 1;
        p->st[i] = 1;
    case 1:
        d = p->goal_dy - p->climbed;
        if (d > 0)
            sp = -sp;
        ad = abs(d);
        if (ad < 0x9C4000) rate = rate * 75 / 100;
        if (ad < 0x7D0000) rate = rate * 75 / 100;
        if (ad < 0x5DC000) rate = rate * 75 / 100;
        if (ad < 0x3E8000) rate = rate * 75 / 100;
        if (ad < 0x1F4000) rate = rate * 75 / 100;
        if (ad < 0xFA000) rate = rate * 75 / 100;
        if (ad < 0x64000) rate = rate * 75 / 100;
        if (rate == 0)
            rate = 1;
        ang = p->m.rot.roll;
        t3 = p->m.rot.pitch;
        if (rate != 0)
            v = abs(p->m.vel.vy * t3 / rate);
        else
            v = abs(p->m.vel.vy * t3);
        if (v != 0)
            lim = (ABS(p->goal_dy - p->climbed) << 7) / v;
        else
            lim = ABS(p->goal_dy - p->climbed) << 7;
        if (lim < 0)
            lim = 0x7FFFFFFF;
        v = abs((p->m.rot.pitch << 7) / rate);
        if (v >= lim && v != 0)
            p->goal.pitch = sp * lim / v;
        else
            p->goal.pitch = sp;
        ang = abs(ang);
        if (ang > 0x400)
            ang = 0x800 - ang;
        ang = 0x400 - ang;
        rate = rate * ang / 1024;
        if (rate <= 0)
            rate = 1;
        sp = p->goal.pitch;
        if (t3 - sp > 0)
            rate = -rate;
        /* PERFRAME(step): the pitch's rate moves 1 a step (the STEP macro
           above), the pitch by its rate a step; rate * rate / 2 is the
           angle covered while the rate falls 1 a step. climbed adds the
           vertical velocity of each step, and the pitch aimed for is in the
           steps left to the height (lim, v). */
        if (rate * rate / 2 < ABS(t3 - sp)) {
            STEP(p->m.rot_rate.pitch, rate);
        } else if (rate < 0) {
            int t = -1;
            STEP(p->m.rot_rate.pitch, t);
        } else {
            int t = 1;
            STEP(p->m.rot_rate.pitch, t);
        }
        v = p->m.rot.pitch + p->m.rot_rate.pitch;
        p->m.rot.pitch = v;
        if (v < -0x800)
            p->m.rot.pitch = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.pitch = v - 0x1000;
        p->flags2 |= 0x10000;
        p->climbed = p->climbed + p->m.vel.vy;
        if (p->goal_dy >= 0 && t3 <= 0) {
            if (p->goal_dy - abs(p->m.vel.vy * p->m.rot.pitch / rate) < p->climbed) {
                p->m.rot_rate.pitch = 0;
                p->st[i] = 2;
            }
        } else if (p->goal_dy <= 0 && t3 >= 0) {
            if (p->climbed < p->goal_dy + abs(p->m.vel.vy * p->m.rot.pitch / rate)) {
                p->m.rot_rate.pitch = 0;
                p->st[i] = 2;
            }
        }
        break;
    case 2:
        p->climbed = p->climbed + p->m.vel.vy;
        if (mnv_level_pitch((Actor *)p, rate)) {
            p->st[i] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* One step of levelling both roll (mnv_level_roll at rate c) and pitch
   (mnv_level_pitch at rate b); returns 1 when both are level. */
int mnv_level_attitude(intptr_t a, int b, int c) { int x = mnv_level_roll((Actor *)a, c); return x & mnv_level_pitch((Actor *)a, b); }

/* Levels the roll. Moves the angle at +0x3C by the rate at +0x4C, which is stepped toward a1
   (or toward +-3 when the angle is near zero), and wraps the angle to
   +-0x800. Returns 1 and clears both when the angle is within 3 of zero. */
int mnv_level_roll(Actor *a0, int a1)
{
    int apos;
    int pos;
    int q;

    pos = a0->m.rot.roll;
    apos = abs(pos);

    if (apos < 4) {
        a0->m.rot_rate.roll = 0;
        a0->m.rot.roll = 0;
        return 1;
    }

    if (pos > 0)
        a1 = -a1;

    /* PERFRAME(step): the roll's rate moves toward the rate wanted and the
       roll by its rate a step; q, rate * rate / 6, is where the slowing
       starts. */
    q = a1 * a1;
    q = q / 6;

    if (q < apos) {
        int m;
        pos = a0->m.rot_rate.roll;
        apos = pos - a1;
        m = abs(apos);
        if (m < 5)
            a0->m.rot_rate.roll = a1;
        else if (apos < 0)
            a0->m.rot_rate.roll = pos + 5;
        else
            a0->m.rot_rate.roll = pos - 5;
    } else if (a1 < 0) {
        int m;
        a1 = a0->m.rot_rate.roll;
        pos = a1 + 3;
        apos = -3;
        m = abs(pos);
        if (m < 3) {
            a0->m.rot_rate.roll = apos;
        } else if (pos >= 0)
            a0->m.rot_rate.roll = a1 - 3;
        else
            a0->m.rot_rate.roll = pos;
    } else {
        int m;
        a1 = a0->m.rot_rate.roll;
        pos = a1 - 3;
        apos = 3;
        m = abs(pos);
        if (m < 3) {
            a0->m.rot_rate.roll = apos;
        } else if (pos < 0)
            a0->m.rot_rate.roll = a1 + 3;
        else
            a0->m.rot_rate.roll = pos;
    }

    pos = a0->m.rot.roll + a0->m.rot_rate.roll;
    a0->m.rot.roll = pos;
    if (pos < -0x800)
        a0->m.rot.roll = pos + 0x1000;
    else if (pos >= 0x800)
        a0->m.rot.roll = pos - 0x1000;

    return 0;
}

/* Levels the pitch. Moves the value at +0x34 by the rate at +0x44, which is stepped toward a1
   scaled by the angle at +0x3C (or toward +-2 when a1 is small), and wraps the
   value to +-0x800. Sets bit 0x10000 in +0xA0; returns 1 and clears both when
   the value is within 3 of zero. */
int mnv_level_pitch(Actor *a0, int a1)
{
    int apos;
    int pos;
    int ang;
    int q;

    pos = a0->m.rot.pitch;
    ang = a0->m.rot.roll;
    apos = abs(pos);

    if (apos < 4) {
        a0->m.rot_rate.pitch = 0;
        a0->m.rot.pitch = 0;
        a0->flags2 |= 0x10000;
        return 1;
    } else {
        ang = abs(ang);
        if (ang > 0x400)
            ang = 0x800 - ang;
        ang = 0x400 - ang;
        a1 = a1 * ang / 1024;
        if (a1 <= 0)
            a1 = 1;
        if (pos > 0)
            a1 = -a1;
        /* PERFRAME(step): the pitch's rate moves 4 a step toward the rate
           wanted until rate * rate / 4 from level, then 2 a step toward 2;
           the pitch moves by its rate a step. */
        q = a1 * a1 / 4;
        if (q < apos) {
            pos = a0->m.rot_rate.pitch;
            ang = pos - a1;
            if (abs(ang) < 4)
                a0->m.rot_rate.pitch = a1;
            else if (ang < 0)
                a0->m.rot_rate.pitch = pos + 4;
            else
                a0->m.rot_rate.pitch = pos - 4;
        } else if (a1 < 0) {
            pos = a0->m.rot_rate.pitch;
            a1 = pos + 2;
            ang = -2;
            if (abs(a1) < 2)
                a0->m.rot_rate.pitch = ang;
            else if (a1 >= 0)
                a0->m.rot_rate.pitch = pos - 2;
            else
                a0->m.rot_rate.pitch = a1;
        } else {
            pos = a0->m.rot_rate.pitch;
            a1 = pos - 2;
            ang = 2;
            if (abs(a1) < 2)
                a0->m.rot_rate.pitch = ang;
            else if (a1 < 0)
                a0->m.rot_rate.pitch = pos + 2;
            else
                a0->m.rot_rate.pitch = a1;
        }
        a1 = a0->m.rot.pitch + a0->m.rot_rate.pitch;
        a0->m.rot.pitch = a1;
        if (a1 < -0x800)
            a0->m.rot.pitch = a1 + 0x1000;
        else if (a1 >= 0x800)
            a0->m.rot.pitch = a1 - 0x1000;
    }
    a0->flags2 |= 0x10000;
    return 0;
}

/* Banked turn through the heading change 0x138 (yaw 0x38, roll 0x3C).
   Slot i of p. State 0 clears 0x48, 0x118, 0x4C and 0x11C and enters 1.
   State 1 moves the rate at 0x48 by up to 2 toward sp (scaled by 0x3C),
   adds it to the angle at 0x38 (wrapped) and to 0x118, and enters 2 near
   0x138; state 2 eases the rate to +-2 and returns 1, back in state 0, once
   0x118 reaches 0x138. Then the rate at 0x4C is moved toward a value from
   tgt and the distance left, and added to 0x3C (wrapped) and 0x11C. */
int mnv_turn_by(Actor *p, int i, int sp, int tgt, int acc)
{
    int b;
    int d;
    int x;
    int v;
    int dist;
    int h;
    int k;

    b = p->m.rot.roll;
    sp = sp * b / 1024;
    if (sp == 0) {
        sp = 1;
        if (b < 0)
            sp = -1;
    }

    switch (p->st[i]) {
    case 0:
        p->m.rot_rate.yaw = 0;
        p->turned_yaw = 0;
        p->m.rot_rate.roll = 0;
        p->turned_roll = 0;
        p->st[i] = 1;
        break;

    case 1:
        /* PERFRAME(step): the yaw's rate moves 2 a step toward the rate
           wanted, the yaw by its rate a step, and turned_yaw adds the rates
           up; the roll follows the same way below. */
        v = p->m.rot_rate.yaw;
        d = v - sp;
        x = d >= 0 ? d : -d;
        if (x < 2) {
            p->m.rot_rate.yaw = sp;
        } else if (d >= 0) {
            p->m.rot_rate.yaw = v - 2;
        } else {
            p->m.rot_rate.yaw = v + 2;
        }

        v = p->m.rot.yaw + p->m.rot_rate.yaw;
        p->m.rot.yaw = v;
        if (v < -0x800)
            p->m.rot.yaw = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.yaw = v - 0x1000;

        p->flags2 = p->flags2 | 0x10000;
        p->turned_yaw = p->turned_yaw + p->m.rot_rate.yaw;

        if (p->goal.yaw > 0) {
            if (p->turned_yaw >= p->goal.yaw - sp * sp / 4)
                p->st[i] = 2;
        } else {
            if (p->goal.yaw + sp * sp / 4 >= p->turned_yaw)
                p->st[i] = 2;
        }
        break;

    case 2:
        if (sp < 0) {
            h = -2;
            d = p->m.rot_rate.yaw - h;
            x = d >= 0 ? d : -d;
            if (x <= 0) {
                p->m.rot_rate.yaw = h;
            } else if (d < 0) {
                p->m.rot_rate.yaw = p->m.rot_rate.yaw + 1;
            } else {
                p->m.rot_rate.yaw = p->m.rot_rate.yaw - 1;
            }
            dist = d;
        } else {
            sp = p->m.rot_rate.yaw - 2;
            x = sp >= 0 ? sp : -sp;
            if (x <= 0) {
                p->m.rot_rate.yaw = 2;
            } else if (sp >= 0) {
                p->m.rot_rate.yaw = p->m.rot_rate.yaw - 1;
            } else {
                p->m.rot_rate.yaw = p->m.rot_rate.yaw + 1;
            }
            dist = sp;
        }

        if (p->goal.yaw > 0) {
            if (dist == 0 && p->turned_yaw >= p->goal.yaw) {
                p->st[i] = 0;
                return 1;
            }
        } else {
            if (dist == 0 && p->goal.yaw >= p->turned_yaw) {
                p->st[i] = 0;
                return 1;
            }
        }
        v = p->m.rot.yaw + p->m.rot_rate.yaw;
        p->m.rot.yaw = v;
        if (v < -0x800)
            p->m.rot.yaw = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.yaw = v - 0x1000;
        p->flags2 = p->flags2 | 0x10000;
        p->turned_yaw = p->turned_yaw + p->m.rot_rate.yaw;
        break;
    }

    if (((p->goal.yaw - p->turned_yaw) >= 0 ? (p->goal.yaw - p->turned_yaw) : -(p->goal.yaw - p->turned_yaw)) >= 0x2AB) {
        if (p->goal.yaw < 0)
            tgt = -tgt;
    } else {
        tgt = tgt * (p->goal.yaw - p->turned_yaw) / 682;
        if ((tgt >= 0 ? tgt : -tgt) < 0xAA) {
            tgt = 0xAA;
            if (p->goal.yaw < 0)
                tgt = -0xAA;
        }
    }
    v = tgt - p->m.rot.roll;
    p->goal.roll = tgt;
    if (v < 0)
        acc = -acc;
    v = (v >= 0 ? v : -v);
    if (acc * acc / 4 < v) {
        v = p->m.rot_rate.roll;
        d = v - acc;
        x = d >= 0 ? d : -d;
        if (x < 2) {
            p->m.rot_rate.roll = acc;
        } else if (d >= 0) {
            p->m.rot_rate.roll = v - 2;
        } else {
            p->m.rot_rate.roll = v + 2;
        }
        v = p->m.rot.roll + p->m.rot_rate.roll;
        p->m.rot.roll = v;
        if (v < -0x800)
            p->m.rot.roll = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.roll = v - 0x1000;
        p->turned_roll = p->turned_roll + p->m.rot_rate.roll;
    } else {
        if (acc < 0) {
            k = -2;
            d = p->m.rot_rate.roll;
            v = d - k;
            x = v >= 0 ? v : -v;
            if (x < 2) {
                p->m.rot_rate.roll = k;
            } else if (v < 0) {
                p->m.rot_rate.roll = d + 2;
            } else {
                p->m.rot_rate.roll = d - 2;
            }
        } else {
            k = 2;
            d = p->m.rot_rate.roll;
            v = d - k;
            x = v >= 0 ? v : -v;
            if (x < 2) {
                p->m.rot_rate.roll = k;
            } else if (v < 0) {
                p->m.rot_rate.roll = d + 2;
            } else {
                p->m.rot_rate.roll = d - 2;
            }
        }
        v = p->m.rot.roll + p->m.rot_rate.roll;
        p->m.rot.roll = v;
        if (v < -0x800)
            p->m.rot.roll = v + 0x1000;
        else if (v >= 0x800)
            p->m.rot.roll = v - 0x1000;
        p->turned_roll = p->turned_roll + p->m.rot_rate.roll;
    }
    return 0;
}

/* Yaw-only turn through the heading change 0x138: three-state ramp of p->yaw_rate toward dir for state slot idx, added to p->yaw (wrapped to +-0x800) and p->f118; returns 1 when state 2 finishes. */
int mnv_yaw_by(Actor *p, int idx, int dir)
{
    int cur, d, t, x, np, c;

    if (dir == 0)
        dir = 1;
    if (p->goal.yaw < 0)
        dir = -dir;

    switch (p->st[idx]) {
    case 0:
        p->m.rot_rate.yaw = 0;
        p->turned_yaw = 0;
        p->st[idx] = 1;
        break;

    case 1:
        /* PERFRAME(step): the yaw's rate moves 1 a step, the yaw by its
           rate a step, and turned_yaw adds the rates up. */
        cur = p->m.rot_rate.yaw;
        d = cur - dir;
        if (abs(d) <= 0) {
            p->m.rot_rate.yaw = dir;
        } else {
            t = cur - 1;
            if (d < 0)
                t = cur + 1;
            p->m.rot_rate.yaw = t;
        }

        np = p->m.rot.yaw + p->m.rot_rate.yaw;
        p->m.rot.yaw = np;
        if (np < -0x800)
            p->m.rot.yaw = np + 0x1000;
        else if (np >= 0x800)
            p->m.rot.yaw = np - 0x1000;

        p->flags2 |= 0x10000;
        {
            int s = p->turned_yaw + p->m.rot_rate.yaw;
            int e;
            p->turned_yaw = s;
            e = p->goal.yaw;
            if (e > 0 ? s < e - dir * dir / 4 : e + dir * dir / 4 < s)
                return 0;
        }
        p->st[idx] = 2;
        break;

    case 2:
        if (dir < 0) {
            dir = -1;
            c = p->m.rot_rate.yaw;
            x = c - dir;
            if (abs(x) <= 0) {
                p->m.rot_rate.yaw = dir;
            } else if (x < 0) {
                p->m.rot_rate.yaw = c + 1;
            } else {
                p->m.rot_rate.yaw = c - 1;
            }
        } else {
            dir = 1;
            c = p->m.rot_rate.yaw;
            x = c - dir;
            if (abs(x) <= 0) {
                p->m.rot_rate.yaw = dir;
            } else if (x < 0) {
                p->m.rot_rate.yaw = c + 1;
            } else {
                p->m.rot_rate.yaw = c - 1;
            }
        }

        t = x;
        x = p->goal.yaw;
        if (x > 0) {
            if (t == 0 && p->turned_yaw >= x) {
                p->st[idx] = 0;
                return 1;
            }
        } else {
            if (t == 0 && x >= p->turned_yaw) {
                p->st[idx] = 0;
                return 1;
            }
        }
        np = p->m.rot.yaw + p->m.rot_rate.yaw;
        p->m.rot.yaw = np;
        if (np < -0x800)
            p->m.rot.yaw = np + 0x1000;
        else if (np >= 0x800)
            p->m.rot.yaw = np - 0x1000;

        p->flags2 |= 0x10000;
        p->turned_yaw += p->m.rot_rate.yaw;
        break;
    }

    return 0;
}

/* The turn of mnv_bank_turn (roll to 0x13C, pitch by 0x134).
   Three-state step of the record at base (state short at 0xE4 + index * 2):
   state 0 wraps and clamps the target at 0x13C; 1 eases 0x4C towards speed
   while 0x11C moves to the target, eases 0x44 towards a rate scaled by the
   remaining distance while 0x114 moves to 0x134, sets 0x48 and 0xA4 from the
   angle at 0x3C, and counts 0x154 down before moving to state 2; state 2
   resets and returns 1. */
int mnv_bank_turn_step(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int d;
    int k;
    int w3C;
    int a, b;

    p = (char *)(index * 2 + (uintptr_t)base);
    switch (((Actor *)base)->st[index]) {
    case 0:
        t = ((Actor *)base)->goal.roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->bank_yaw_rate = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->goal.roll = t;
        if (t < -0x800)
            ((Actor *)base)->goal.roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->goal.roll = t - 0x1000;
        t = ((Actor *)base)->goal.roll;
        if (abs(t) > 0x400) {
            if (t < 0)
                ((Actor *)base)->goal.roll = -0x400;
            else
                ((Actor *)base)->goal.roll = 0x400;
        }
        ((Actor *)base)->st[index] = 1;
        break;

    case 1:
        {
        int t1 = ((Actor *)base)->turned_roll;
        if (t1 != 0) {
            if (abs(t1) >= abs(((Actor *)base)->goal.roll) - speed * speed / 4)
                speed = 0;
        }
        }
        if (((Actor *)base)->goal.roll < 0)
            speed = -speed;
        {
        /* PERFRAME(step): the roll's and the pitch's rates move 2 a step
           toward the rates wanted, slowing rate * rate / 4 before the
           angles asked for; turned_roll and turned_pitch add them up. The
           yaw's rate (a / 256) and bank_yaw_rate (b / 128) come from the
           roll as whole numbers. */
        int d4C = ((Actor *)base)->m.rot_rate.roll - speed;
        if (abs(d4C) < 2) {
            ((Actor *)base)->m.rot_rate.roll = speed;
        } else if (d4C < 0) {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll + 2;
        } else {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll - 2;
        }
        }
        ((Actor *)base)->turned_roll += ((Actor *)base)->m.rot_rate.roll;
        d = ((Actor *)base)->goal.roll - ((Actor *)base)->turned_roll;
        if (d < 0)
            d = ((Actor *)base)->turned_roll - ((Actor *)base)->goal.roll;
        if (d < 0x200)
            k = (0x200 - d) * 8;
        else
            k = 0;
        rate *= k;
        rate /= 0x1000;
        if (rate == 0)
            rate = 1;

        {
        int t2 = ((Actor *)base)->turned_pitch;
        if (t2 != 0) {
            if (abs(t2) >= abs(((Actor *)base)->goal.pitch) - rate * rate / 4)
                rate = 0;
        }
        }
        if (((Actor *)base)->goal.pitch < 0)
            rate = -rate;
        {
        int d44 = ((Actor *)base)->m.rot_rate.pitch - rate;
        if (abs(d44) < 2) {
            ((Actor *)base)->m.rot_rate.pitch = rate;
        } else if (d44 < 0) {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        } else {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        }
        }
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        w3C = ((Actor *)base)->m.rot.roll;
        a = abs(w3C);
        if (a > 0x400)
            a = 0x800 - a;
        b = a;
        a = b * (0x1000 - k);
        a /= 0x1000;
        b = b * (0x800 - abs(((Actor *)base)->m.rot.pitch));
        b /= 0x800;
        if (w3C < 0) {
            a = -a;
            b = -b;
        }
        ((Actor *)base)->m.rot_rate.yaw = a / 256;
        ((Actor *)base)->bank_yaw_rate = b / 128;
        ((Actor *)base)->flags2 |= 0x70000;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            break;
        if (((Actor *)base)->m.rot_rate.roll != 0)
            return 0;
        /* PERFRAME(timer): hold_count: the steps the bank is held once the
           turn is in. */
        if (((Actor *)base)->hold_count == 0)
            ((Actor *)base)->st[index] = 2;
        else
            ((Actor *)base)->hold_count = ((Actor *)base)->hold_count - 1;
        break;

    case 2:
        ((Actor *)base)->st[index] = 0;
        return 1;
    }
    return 0;
}

/* Rolls through dir full turns (dir << 12 of roll, counted in 0x11C) with
   the roll rate at 0x4C ramped toward power; returns 1 in state 2 (used by
   mnv_roll). */
int mnv_roll_step(Actor *base, int idx, int power, int dir)
{
    int t, spd, vel, ang, accel, diff, adiff, angle;

    switch (base->st[idx]) {
    case 0:
        base->m.rot_rate.roll = 0;
        base->turned_roll = 0;
        base->st[idx] = 1;
        break;

    case 1:
        spd = power * power;

        t = base->turned_roll;
        vel = (t >= 0) ? t : -t;

        t = dir << 12;
        ang = (t >= 0) ? t : -t;

        if (vel >= ang - spd / 4)
            power = 0;

        if (dir < 0)
            power = -power;

        /* PERFRAME(step): the roll's rate moves 2 a step toward power, the
           roll by its rate a step, turned_roll adds the rates up to the
           turns asked for, and the slowing starts power * power / 4 before
           them. */
        accel = base->m.rot_rate.roll;
        diff = accel - power;
        adiff = (diff >= 0) ? diff : -diff;

        if (adiff < 2)
            base->m.rot_rate.roll = power;
        else if (diff >= 0)
            base->m.rot_rate.roll = accel - 2;
        else
            base->m.rot_rate.roll = accel + 2;

        base->turned_roll = base->turned_roll + base->m.rot_rate.roll;
        angle = base->m.rot.roll + base->m.rot_rate.roll;
        base->m.rot.roll = angle;
        if (angle < -0x800)
            base->m.rot.roll = angle + 0x1000;
        else if (angle >= 0x800)
            base->m.rot.roll = angle - 0x1000;

        if (power == 0 && base->m.rot_rate.roll == 0)
            base->st[idx] = 2;
        break;

    case 2:
        base->st[idx] = 0;
        return 1;
    }

    return 0;
}
