/* The AI's orders (ai_goto_point, ai_escort, ai_attack_obj, ...) and the maneuvers; also the death and hit effects (death_*, hit_puffs). */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/ai.h"
#include "dat00/flt.h"
#include "dat00/obj.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* FAKE(block): ai_track_point's state store, its allocator weight that of a do-while macro */
#define SETST564(n) do { A->st[idx] = (n); } while (0)

#define ST(k) (((Actor *)p)->st[k])
#define SETSTI(n) do { ST(i) = (n); } while (0) /* FAKE(block): same do-while (0) form as SETST564 */

/* FAKE(block): state store for mnv_bank_turn.  Written as a do-while(0) macro: the
 * loop depth doubles slot's reference count, which gives slot the saved
 * register before e and b as in the original. */
#define SETST(n) do { p->st[slot] = (n); } while (0)
#define SETSPEED() \
    dy = p->m.pos.vy; \
    t = entry->alt_max; \
    if ((unsigned int)t < (unsigned int)dy) { \
        k = 0x1F4000; \
        p->goal_dy = t - (dy + k); \
    } else { \
        t = entry->alt_min; \
        if ((unsigned int)dy < (unsigned int)t) { \
            k = 0xFFE0C000; \
            p->goal_dy = t - (dy + k); \
        } else \
            p->goal_dy = 0; \
    } \
    p->m.rot_rate.pitch = 0; \
    p->m.rot_rate.roll = 0; \
    p->st[slot] = 3;

#define A ((Actor *)p)

#define AP ((Actor *)arg)

/* Fireball of the first stage of a death, once per frame: calls
 * fx_spawn_debris once at a random offset around the actor's position,
 * with two parameters interpolated by the second argument between table
 * values chosen by the third; for kinds 2 and up it does so only on
 * alternate frames. */
void death_blast_puff(Actor *p, int a, int idx)
{
    Four t0 = { { 0x384, 0x384, 0x320, 0x2BC } };
    Four t1 = { { 0x2BC, 0x258, 0x190, 0xC8 } };
    Four t2 = { { 0x14, 0x16, 0x22, 0x28 } };
    Four t3 = { { 0x18, 0x1A, 0x1D, 0x23 } };
    Four t4 = { { 0x4C, 0x78, 0xF0, 0x140 } };
    Four t5 = { { 0x400, 0x500, 0x800, 0x900 } };
    Four t6 = { { 0x39, 0x3E, 0x4B, 0x5A } };
    int pos[4]; /* fx_spawn_debris copies a V16 */
    int s0, s1, s2, s3, s4;
    int t, x, flags;

    x = t5.v[idx];
    if (idx < 2) {
        {
            int v = t6.v[idx] | 0x11000000;
            flags = x | v;
        }
    } else {
        /* PERFRAME(every): a puff on every other step, by the mode's step
           count and the actor's number. */
        if (((p->tgt + sys_frame_count) & 1) != 0)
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
    pos[0] = p->m.pos.vx + (((t / s0) % s1 - s2) << 11);

    t = rand();
    pos[1] = p->m.pos.vy + (((t / s0) % s1 - s2) << 11);

    t = rand();
    pos[2] = p->m.pos.vz + (((t / s0) % s1 - s2) << 11);

    fx_spawn_debris(pos, s4, s3, flags);
}

/* Last burst of the falling deaths, in the final 7 frames of their count:
 * calls fx_spawn_debris four times at random offsets around the actor's
 * position; the spread, kind and flags come from small tables indexed by the
 * third argument. */
void death_final_puffs(Actor *p, int a, int b)
{
    int ta[2] = { 0xF, 0x17 };
    V4 tn = { { 0x96, 0xDC, 0, 0 } };
    V4 tf = { { 0x200, 0x300, 0, 0 } };
    V4 tg = { { 0x37, 0x46, 0, 0 } };
    int pos[4]; /* fx_spawn_debris copies a V16 */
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

        pos[0] = p->m.pos.vx + (((rand() / (0x8000 / n)) % n - half) * 2048);
        pos[1] = p->m.pos.vy + (((rand() / (0x8000 / n)) % n - half) * 2048);
        pos[2] = p->m.pos.vz + (((rand() / (0x8000 / n)) % n - half) * 2048);

        i++;
        fx_spawn_debris(pos, base, tsym, f);
    } while (i < 4);
}

/* Six particles at random offsets around an object hit this frame (flag
   0x1000 of its flags, set where shots land), from the per-frame update in
   ai_air.c. */
void hit_puffs(Actor *p)
{
    int arr[4]; /* fx_spawn_debris copies a V16 */
    int i;
    int col;
    int s0;

    for (i = 0; i < 6; i++)
    {
        col = 0x11000219;
        if (i & 1)
            col = 0x31000211;

        s0 = (3 - i) * 341;

        arr[0] = p->m.pos.vx + ((rand() / 297 % 110 - 55) << 11);
        arr[1] = p->m.pos.vy + ((rand() / 297 % 110 - 55) << 11);
        arr[2] = p->m.pos.vz + ((rand() / 297 % 110 - 55) << 11);

        fx_spawn_debris(arr, s0, 11, col);
    }
}

/* Like hit_puffs with a wider spread and larger particles, plus an
   explosion at the object; for the objects updated by ai_surface_update. */
void hit_puffs_blast(int *arg0)
{
    int i;

    for (i = 0; i < 6; i++) {
        int flags;
        int y;
        int coords[4]; /* fx_spawn_debris copies a V16 */

        flags = 0x1000823;
        if (i & 1) {
            flags = 0x1100051B;
        }

        y = (6 - i) * 50 + 0x258;

        coords[0] = ((Actor *)arg0)->m.pos.vx + (((rand() / 234) % 140) - 70) * 2048;
        coords[1] = ((Actor *)arg0)->m.pos.vy + (((rand() / 234) % 140) - 70) * 2048;
        coords[2] = ((Actor *)arg0)->m.pos.vz + (((rand() / 234) % 140) - 70) * 2048;

        fx_spawn_debris(coords, y, 0x16, flags);
    }

    fx_spawn_explosion(arg0 + 9, 0xA0, 0xF0, 2);
}

/* Sets up a falling death: clears the sub-states, keeps the attitude at
   0x68 (unless fA0 bit 2), b frames on the fEC count, an explosion and its
   sound, a random 0 or 1 in fF0 and the roll and pitch rates; a pitch of
   0x1C8 or more starts it nose-high. Used by death_blowup, death_spin_dive,
   death_glide and death_spiral. */
void death_fall_init(Actor *p, int b, int unused, int d)
{
    int i;
    int a;
    int w;
    int c;
    int *q;

    for (i = 1; i < 4; i++)
        p->st[i] = 0;

    if ((p->flags2 & 2) == 0) {
        p->m.path.pitch = p->m.rot.pitch;
        p->m.path.yaw = p->m.rot.yaw;
        p->m.path.roll = p->m.rot.roll;
        p->m.path.pad = p->m.rot.pad;
    }

    /* PERFRAME(timer): step_timer: the steps the fall lasts. Each death_
       function counts it down one a step and bursts in its last 7
       (death_final_puffs). */
    p->step_timer = b;

    q = &p->m.pos.vx;
    fx_spawn_explosion(q, 0x50, 0xF0, 0x20);
    snd_play_at(0x26, 0x41, q);

    /* PERFRAME(chance): the fall's amounts are picked from rand and from
       the mode's and the phase's step counts as random numbers. */
    p->step_flags = (rand() / 0x4000) % 2;
    a = sys_frame_count & 3;
    w = (flt_phase_time & 3) + 1;
    p->goal.pitch = a;
    c = p->m.rot_rate.roll;
    p->goal.roll = w;
    if (c < 0)
        p->goal.roll = -w;

    p->c8A = 9;
    p->speed_scale_fx = 0x1000;
    p->accel = d;
    p->set_speed = 0xA000;

    if (p->m.rot.pitch >= 0x1C8) {
        p->m.speed = 0x14000;
        p->base_speed = 0x14000;
        p->m.rot_rate.pitch = -0x78;
        p->goal.roll = 1;
        p->fF4 = 6;
    } else {
        p->m.rot_rate.pitch = 0;
        p->fF4 = 1;
    }

    p->m.rot_rate.yaw = 0;
    p->m.rot_rate.roll = 0;
    p->m.path_rate.pitch = 0;
    p->m.path_rate.yaw = 0;
    p->m.path_rate.roll = 0;
    p->f124 = 0;
    p->climbed = 0;
    p->spin_rate = 0;
}

/* Death sequence (one of the variants death_pick_fall and death_pick_blast pick):
   a 20-frame fall ringed by explosions and smoke, bigger when a is set;
   ends with the impact explosion when the count runs out or the actor
   reaches map_ground_height, returning 1. */
int death_blowup(Actor *p, int a)
{
    V16 pos;
    int s2, s3, base, half, v, r;

    p->flags2 |= 0x80000;

    switch (p->st[0]) {
    case 0:
        death_fall_init(p, 0x14, 0xF000, 0x2B0);
        fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x15, 0x100);
        p->st[0] = 1;
        break;
    case 1:
        /* PERFRAME(timer): the fall's count, down one a step. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, a);
        p->m.rot_rate.pitch = 0;
        if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            if (a)
                s3 = 0xF0;
            else
                s3 = 0xB4;
            fx_spawn_explosion(&p->m.pos.vx, s3, 0xC8, 0x20);
            fx_spawn_smoke(&p->m.pos.vx, 0x78, 9, 0);
            snd_play_at(0x26, 0x4D, &p->m.pos.vx);
            p->st[0] = 0;
            return 1;
        }
        /* PERFRAME(every): the smoke changes kind every 8 steps of the
           mode's count, and alternates on the count's odd steps. */
        if (sys_frame_count & 8)
            snd_play_at(0x25, 0x35, &p->m.pos.vx);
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
        pos = *(V16 *)&p->m.pos;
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
        if (p->step_timer & 1)
            fx_spawn_explosion(pos.w, s3, 0xF8, 0x20);
        else
            fx_spawn_explosion(pos.w, s3, 0xF8, 2);
        break;
    }
    return 0;
}

/* Death sequence (variant 1 of death_pick_fall): 75 frames diving steeply
   (path and nose down to -0x31B) with a roll rate up to 200, trailing fire
   or smoke; impact explosion and 1 at the end or at the ground. */
int death_spin_dive(Actor *p)
{
    int t;
    int off;

    p->flags2 |= 0x80000;
    switch (p->st[0]) {
    case 0:
        death_fall_init(p, 0x4B, 0xF000, 0x2B0);
        fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x15, 0x100);
        fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x3, 0);
        t = rand();
        p->st[0] = 1;
        p->m.path_rate.yaw = t / 10922 % 3 - 1;
        break;
    case 1:
        obj_shed_debris((u8 *)p);
        p->m.rot_rate.pitch = 0;
        /* PERFRAME(step): the nose drops goal.pitch a step (the attitude
           twice that and fF4) and the spin gains goal.roll * 2 a step, up
           to 200 a step. */
        if (p->m.path.pitch >= -0x31B)
            p->m.path.pitch -= p->goal.pitch;
        if (p->m.rot.pitch >= -0x31B)
            p->m.rot.pitch -= (p->goal.pitch + p->fF4) * 2;
        p->m.rot_rate.roll = p->spin_rate += p->goal.roll * 2;
        if (p->m.rot_rate.roll > 200)
            p->m.rot_rate.roll = 200;
        if (p->m.rot_rate.roll < -200)
            p->m.rot_rate.roll = -200;
        /* PERFRAME(timer): the fall's count, down one a step. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, 0);
        if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            fx_spawn_explosion(&p->m.pos.vx, 0xB4, 0xC8, 0x20);
            fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x9, 0x100);
            snd_play_at(0x26, 0x4D, &p->m.pos.vx);
            p->st[0] = 0;
            return 1;
        }
        /* PERFRAME(every): smoke or fire on every 4th step of the count,
           its kind changing every 8 steps of the mode's. */
        if ((p->step_timer & 3) != 0)
            return 0;
        if (sys_frame_count & 8)
            snd_play_at(0x25, 0x35, &p->m.pos.vx);
        if (p->step_flags == 0) {
            off = rand() / 1638 % 20 + 0x14;
            if (rand() / 5461 % 6 == 0)
                fx_spawn_explosion(&p->m.pos.vx, off, 0xC6, 0x10);
            else
                fx_spawn_explosion(&p->m.pos.vx, off, 0xC6, 1);
        } else {
            off = rand() / 2730 % 12 + 0xC;
            if (rand() / 6553 % 5 == 0)
                fx_spawn_explosion(&p->m.pos.vx, off, 0xC6, 1);
            else
                fx_spawn_smoke(&p->m.pos.vx, off, 0xC, 0);
        }
        return 0;
    }
    return 0;
}

/* Death sequence (variant 2 of death_pick_fall): 120 frames on a shallow
   descent (path and nose down to -0x5A) with a slow roll, trailing smoke
   and then fire as the count runs down; impact explosion and 1 at the end
   or at the ground. */
int death_glide(Actor *p)
{
    int i;
    int t;

    p->flags2 |= 0x80000;
    i = 0;
    switch (p->st[i]) {
    case 0:
        death_fall_init(p, 0x78, 0x2800, 0xE2);
        {
            int r = rand();
            p->st[i] = 1;
            p->m.path_rate.yaw = r / 10922 % 3 - 1;
        }
        break;
    case 1:
        obj_shed_debris((u8 *)p);
        p->m.rot_rate.pitch = 0;
        /* PERFRAME(step): the nose drops (goal.pitch + fF4) * 2 a step, the
           roll's rate gains goal.roll a step up to 0x10 and loses 1 a step
           once banked, and the path's pitch drops 4 a step. */
        if (p->m.rot.pitch >= -0x5A)
            p->m.rot.pitch -= (p->goal.pitch + p->fF4) * 2;
        if (abs(p->m.rot.roll) < 0x182) {
            p->m.rot_rate.roll = p->spin_rate += p->goal.roll;
            if (p->m.rot_rate.roll > 0x10)
                p->m.rot_rate.roll = 0x10;
            if (p->m.rot_rate.roll < -0x10)
                p->m.rot_rate.roll = -0x10;
        } else {
            int v = p->m.rot_rate.roll;
            if (v < 0)
                p->m.rot_rate.roll = v + 1;
            else if (v > 0)
                p->m.rot_rate.roll = v - 1;
        }
        if (p->m.path.pitch >= -0x5A)
            p->m.path.pitch -= 4;
        if (p->m.rot_rate.roll > 0)
            p->m.path_rate.yaw = 2;
        if (p->m.rot_rate.roll < 0)
            p->m.path_rate.yaw = -2;
        /* PERFRAME(timer): the fall's count, down one a step. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, 0);
        if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            fx_spawn_explosion(&p->m.pos.vx, 0xA0, 0xC8, 0x20);
            fx_spawn_smoke(&p->m.pos.vx, 0x64, 0x9, 0x100);
            snd_play_at(0x26, 0x4D, &p->m.pos.vx);
            p->st[i] = 0;
            return 1;
        }
        /* PERFRAME(every): smoke on every 4th step of the count: its kind
           by the count's thresholds 0x50 and 0x28 and every 8 steps of the
           mode's. */
        if ((p->step_timer & 3) != 0)
            return 0;
        if (p->step_timer > 0x50) {
            fx_spawn_smoke(&p->m.pos.vx, rand() / 4681 % 7 + 7, 0x18, 0);
        } else if (p->step_timer > 0x28) {
            if (sys_frame_count & 8)
                snd_play_at(0x25, 0x35, &p->m.pos.vx);
            t = rand() / 2340 % 14 + 0xE;
            if (p->step_timer & 4)
                fx_spawn_explosion(&p->m.pos.vx, t, 0xC6, 1);
            else
                fx_spawn_smoke(&p->m.pos.vx, t, 0x12, 0);
        } else {
            t = rand() / 1170 % 28 + 0x1C;
            if (p->step_timer & 4)
                fx_spawn_explosion(&p->m.pos.vx, t, 0xC6, 0x10);
            else
                fx_spawn_smoke(&p->m.pos.vx, t, 0xC, 0);
        }
        return 0;
    }
    return 0;
}

/* Death sequence (variant 3 of death_pick_fall): 90 frames descending along a
   path down to -0x154 while turning (yaw rate 0x1C) with a slow roll, fire
   at a point 0x19000 off in y; impact explosion and 1 at the end or at the
   ground. */
int death_spiral(Actor *p)
{
    V16 v;
    int i = 0;
    int a;
    int *pv;
    int q;
    int deg;

    p->flags2 |= 0x80000;

    switch (p->st[0]) {
    default:
        return 0;

    case 0:
        death_fall_init(p, 0x5A, 0x4000, 0x100);
        p->m.rot_rate.yaw = 0x1C;
        p->m.path_rate.yaw = (rand() / 0x2AAA) % 3 - 1;
        p->st[0] = 1;
        break;

    case 1:
        obj_shed_debris((u8 *)p);

        p->m.rot_rate.pitch = 0;
        if (p->m.rot.pitch >= -0x2C)
            p->m.rot.pitch = p->m.rot.pitch - (p->goal.pitch + p->fF4) * 2;

        if (abs(p->m.rot.roll) < 0x182) {
            p->spin_rate = p->spin_rate + p->goal.roll;
            p->m.rot_rate.roll = p->spin_rate;
            if (p->m.rot_rate.roll > 0x10)
                p->m.rot_rate.roll = 0x10;
            if (p->m.rot_rate.roll < -0x10)
                p->m.rot_rate.roll = -0x10;
        } else {
            if (p->m.rot_rate.roll < 0)
                p->m.rot_rate.roll = p->m.rot_rate.roll + 1;
            else if (p->m.rot_rate.roll > 0)
                p->m.rot_rate.roll = p->m.rot_rate.roll - 1;
        }

        /* PERFRAME(step): the path's pitch drops 2 a step. */
        a = p->m.path.pitch;
        if (a >= -0x154)
            p->m.path.pitch = a - 2;

        if (p->m.rot_rate.roll > 0)
            p->m.path_rate.yaw = 2;
        if (p->m.rot_rate.roll < 0)
            p->m.path_rate.yaw = -2;

        /* PERFRAME(timer): the fall's count, down one a step. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, 0);

        p->step_timer = p->step_timer - 1;
        if (p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            fx_spawn_explosion(&p->m.pos.vx, 0xA0, 0xC8, 0x20);
            fx_spawn_smoke(&p->m.pos.vx, 0x64, 0x9, 0x100);
            snd_play_at(0x26, 0x4D, &p->m.pos.vx);
            p->st[i] = 0;
            return 1;
        }

        /* PERFRAME(every): smoke on every 4th step of the count. */
        if (p->step_timer & 3)
            return 0;

        if (sys_frame_count & 8)
            snd_play_at(0x25, 0x35, &p->m.pos.vx);

        q = rand() / 0x555;
        v = *(V16 *)&p->m.pos;
        v.w[1] -= 0x19000;
        deg = q % 24 + 0x18;
        do {} while (0); /* FAKE(block): kept from the matched draft; purpose unknown; without it the function grows by 2 words */
        pv = (int *)&v;
        if (p->step_timer & 4)
            fx_spawn_explosion(pv, deg, 0xC6, 0x10);
        else
            fx_spawn_explosion(pv, deg, 0xC6, 1);
        break;
    }

    return 0;
}

/* Death sequence (variant 2 of death_pick_blast): 150 frames rolling over in
   the direction it was banking while the nose drops, with smoke growing as
   the count runs down; impact explosion and 1 at the end or at the ground. */
int death_roll(Actor *p)
{
    int lv;
    int t;
    int e;
    int *pos;
    VECTOR v;

    lv = 0;
    switch (p->st[lv]) {
    case 0:
        for (t = lv + 1; t < 4; t++)
            p->st[t] = 0;
        p->c8A = 9;
        p->accel = 0x80;
        p->speed_scale_fx = 0x1000;
        p->set_speed = 0xA000;
        p->climbed = 0;
        if (p->m.rot_rate.roll != 0) {
            if (p->m.rot_rate.roll < 0)
                p->fF4 = -1;
            else
                p->fF4 = 1;
        } else {
            if (p->m.rot.roll < 0)
                p->fF4 = -1;
            else
                p->fF4 = 1;
        }
        pos = &p->m.pos.vx;
        /* PERFRAME(timer): the roll lasts 0x96 steps (5 s). */
        p->step_timer = 0x96;
        p->step_flags = 0;
        p->goal.pitch = -0x155 - p->m.rot.pitch;
        fx_spawn_explosion(pos, 0x50, 0xF0, 0x20);
        fx_spawn_smoke(pos, 0x78, 0x15, 0x100);
        fx_spawn_smoke(pos, 0x78, 3, 0);
        snd_play_at(0x26, 0x41, pos);
        p->st[lv] = 1;
        break;
    case 1:
        obj_shed_debris((u8 *)p);
        e = p->step_timer;
        t = (e < 0x4B) ? 7 : 0xF;
        /* PERFRAME(chance): smoke on every 8th or 16th step of the count;
           on the others one chance in 10 a step of smoke and a blast's
           sound, from rand: the one true chance per step of the flight (p
           per step 0.1; 1 - 0.9^(30 dt) for a step of dt). */
        if ((e & t) == 0 && e < 100) {
            fx_spawn_smoke(&p->m.pos.vx, (0x96 - e) >> 1, 4, 0);
        } else if (rand() / 3276 % 10 == 0) {
            if (p->step_timer < 100)
                fx_spawn_smoke(&p->m.pos.vx, (0x96 - p->step_timer) >> 1, 4, 0);
            snd_play_at(0x26, 0x23, &p->m.pos.vx);
        }
        if ((p->step_flags & 1) == 0) {
            if (mnv_pitch_by(p, 1, 0x38E, 1))
                p->step_flags |= 1;
        }
        /* PERFRAME(every): on every 4th step of the count the roll's rate
           gains fF4, up to 4 a step. */
        if ((p->step_timer & 3) == 0) {
            p->m.rot_rate.roll += p->fF4;
            if (p->m.rot_rate.roll > 4)
                p->m.rot_rate.roll = 4;
            if (p->m.rot_rate.roll < -4)
                p->m.rot_rate.roll = -4;
        }
        t = p->m.rot.roll + p->m.rot_rate.roll;
        p->m.rot.roll = t;
        if (t < -0x800)
            p->m.rot.roll = t + 0x1000;
        else if (t >= 0x800)
            p->m.rot.roll = t - 0x1000;
        /* PERFRAME(timer): the fall's count, down one a step. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, 1);
        if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            pos = &p->m.pos.vx;
            fx_spawn_explosion(pos, 0xC8, 0x78, 0x20);
            fx_spawn_smoke(pos, 0x78, 0x10, 0x100);
            snd_play_at(0x25, 0x4D, pos);
            p->st[lv] = 0;
            return 1;
        }
        /* PERFRAME(every): an explosion on every other step of the count,
           placed with rand. */
        if (p->step_timer & 1) {
            v = p->m.pos;
            v.vx += (rand() / 218 % 150 - 75) << 11;
            v.vy += (rand() / 218 % 150 - 75) << 11;
            v.vz += (rand() / 218 % 150 - 75) << 11;
            fx_spawn_explosion(&v.vx, rand() / 1365 % 24 + 0x18, 0xC6, 1);
        }
        break;
    }
    p->flags2 &= ~0x10000;
    return 0;
}

/* Death sequence (variant 3 of death_pick_blast, for six model kinds): 210
   frames rolling over with the nose dropping while explosions go off in
   turn at the points of the model's table x, each then smoking or burning;
   impact explosion and 1 at the end or at the ground. */
int death_chain_blasts(Actor *p, int x)
{
    int k = 0;
    V16x4 a0 = { {
        { { 0x32000, 0xA000, 0x19000, 0 } },
        { { -0x32000, 0xA000, 0x19000, 0 } },
        { { 0x5A000, 0xA000, -0xA000, 0 } },
        { { -0x5A000, 0xA000, -0xA000, 0 } },
    } };
    V16x2 b0 = { {
        { { 0x10000, 0x5000, -0x2A800, 0 } },
        { { -0x10000, 0x5000, -0x2A800, 0 } },
    } };
    V16x4 a1 = { {
        { { 0x25800, -0x6000, 0x11800, 0 } },
        { { -0x25800, -0x6000, 0x11800, 0 } },
        { { 0x44000, -0x3000, 0, 0 } },
        { { -0x44000, -0x3000, 0, 0 } },
    } };
    V16x2 b1 = { {
        { { 0x25000, 0x1D000, 0xA000, 0 } },
        { { -0x25000, 0x1D000, 0xA000, 0 } },
    } };
    V16x4 a2 = { {
        { { 0x35000, -0x3800, 0xD000, 0 } },
        { { -0x35000, -0x3800, 0xD000, 0 } },
        { { 0x56800, 0, -0x6800, 0 } },
        { { -0x56800, 0, -0x6800, 0 } },
    } };
    V16x2 b2 = { {
        { { 0x14000, 0, -0x19000, 0 } },
        { { -0x14000, 0, -0x19000, 0 } },
    } };
    Cnt6 cnt = { { 4, 2, 4, 2, 4, 2 } };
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
        p->accel = 0x80;
        p->speed_scale_fx = 0x1000;
        p->set_speed = 0xA000;
        p->climbed = 0;
        if (p->m.rot_rate.roll != 0) {
            p->fF4 = p->m.rot_rate.roll < 0 ? -1 : 1;
        } else {
            if (p->m.rot.roll < 0) p->fF4 = -1; else p->fF4 = 1;
        }
        /* PERFRAME(timer): the chain of blasts lasts 0xD2 steps (7 s). */
        p->step_timer = 0xD2;
        p->goal.pitch = -0xAA - p->m.rot.pitch;
        /* PERFRAME(chance): its pattern is picked from the phase's step
           count. */
        p->step_flags = (flt_phase_time & 0xF) << 4;
        fx_spawn_explosion(&p->m.pos.vx, 0x50, 0xF0, 0x20);
        fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x15, 0x100);
        fx_spawn_smoke(&p->m.pos.vx, 0x78, 3, 0);
        snd_play_at(0x26, 0x41, &p->m.pos.vx);
        p->st[k] = 1;
        break;
    case 1: {
        int old, step;
        V16 *base;

        /* PERFRAME(timer): the count, down one a step; the blasts below go
           by 0xB8 - count. */
        if (p->step_timer < 7)
            death_final_puffs(p, (p->step_timer << 12) >> 3, 1);
        if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
            fx_spawn_explosion(&p->m.pos.vx, 0xC8, 0x78, 0x20);
            fx_spawn_smoke(&p->m.pos.vx, 0x78, 0x10, 0x100);
            snd_play_at(0x25, 0x4D, &p->m.pos.vx);
            p->st[k] = 0;
            return 1;
        }
        obj_shed_debris((u8 *)p);
        {
        V16 dir = { { 0, 0, 0, 0 } };
        int pos[8]; /* obj_place_relative writes eight words */
        int pad[17]; /* FAKE(pad): frame size */

        i = 0xB8 - p->step_timer;
        base = tab[x];
        step = 0x69 / cnt.n[x];
        if (i >= 0) {
            i = i / step;
            if (i >= 8)
                i = 7;
            old = p->step_flags;
            p->step_flags = old | (s << i);
            if (old != p->step_flags) {
                obj_place_relative(&p->m.pos.vx, base[i & (cnt.n[x] - 1)].w, dir.w, pos);
                fx_spawn_explosion(pos, 0x19, 0xFF, 0x20);
                for (i = 0; i < 3; i++) {
                    pos[0] += (rand() / 682 % 48 - 0x18) << 11;
                    pos[1] += (rand() / 682 % 48 - 0x18) << 11;
                    pos[2] += (rand() / 682 % 48 - 0x18) << 11;
                    fx_spawn_debris(pos, 0, 0, 0x50000140);
                }
            }
        }
        /* PERFRAME(every): smoke or an explosion on steps picked by the
           count and the mode's step count, one in five an explosion by
           rand; from every 4th step the roll's rate gains fF4. */
        i = (sys_frame_count & 1) * 2;
        old = (cnt.n[x] - 2) + i;
        for (; i < old; i++) {
            m = 1 << i;
            if (p->step_flags & m) {
                obj_place_relative(&p->m.pos.vx, base[i].w, dir.w, pos);
                if (p->step_flags & (0x10 << i))
                    fx_spawn_smoke(pos, 0xF, 0x40, 0);
                else
                    fx_spawn_explosion(pos, 0x14, 0x200, 1);
            }
        }
        i = 7;
        if (p->step_timer < 0x69)
            i = 3;
        if (!(p->step_timer & i) && p->step_timer < 0xA0) {
            snd_play_at(0x26, 0x23, &p->m.pos.vx);
            if (rand() / 6553 % 5 != 0)
                fx_spawn_smoke(&p->m.pos.vx, ((0xD2 - p->step_timer) >> 2) + 0xA, 0x18, 0);
            else
                fx_spawn_explosion(&p->m.pos.vx, (0xD2 - p->step_timer) >> 2, 0x200, 0x20);
        }
        if (!(p->step_flags & 0x100) && mnv_pitch_by(p, 1, 0x155, 1) != 0)
            p->step_flags |= 0x100;
        if (!(p->step_timer & 3)) {
            p->m.rot_rate.roll += p->fF4;
            if (p->m.rot_rate.roll > 2)
                p->m.rot_rate.roll = 2;
            if (p->m.rot_rate.roll < -2)
                p->m.rot_rate.roll = -2;
        }
        p->m.rot.roll += p->m.rot_rate.roll;
        if (p->m.rot.roll < -0x800)
            p->m.rot.roll += 0x1000;
        else if (p->m.rot.roll >= 0x800)
            /* FAKE(dead): the k term is always 0 and is folded away after life analysis; it
               only keeps k live to the end of this case (its register). */
            p->m.rot.roll -= 0x1000 + ((k << 1) & 1);
        }
        break;
    }
    }
    p->flags2 &= ~0x10000;
    return 0;
}

/* Death sequence of class 5 actors (c8B): drops straight down at a rate of
   0x5000 while spinning faster in yaw, with fire every 8th frame; impact
   explosion and 1 at the end (150 frames) or at the ground. */
int death_spin_drop(Actor *p)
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
        pv = &p->m.pos.vx;
        p->climbed = 0;
        /* PERFRAME(timer): the drop lasts 0x96 steps (5 s). */
        p->step_timer = 0x96;
        p->step_flags = 0;
        fx_spawn_explosion(pv, 0x50, 0xF0, 0x20);
        fx_spawn_smoke(pv, 0x78, 0x15, 0x100);
        snd_play_at(0x26, 0x41, pv);
        p->m.rot_rate.yaw = 8;
        p->goal_dy = 0x5000;
        /* PERFRAME(chance): the spin's top rate is picked from the mode's
           step count. */
        p->goal.yaw = ((sys_frame_count & 7) + 1) << 4;
        p->st[i] = 1;
        break;
    }
    case 1:
    /* PERFRAME(step): the heading turns by its rate a step, the rate gains
       8 a step up to goal.yaw, and the actor falls goal_dy (0x5000) a step. */
    p->m.rot.yaw += p->m.rot_rate.yaw;
    if (p->m.rot.yaw < -0x800)
        p->m.rot.yaw += 0x1000;
    else if (p->m.rot.yaw >= 0x800)
        p->m.rot.yaw -= 0x1000;
    if (p->m.rot_rate.yaw < p->goal.yaw)
        p->m.rot_rate.yaw += 8;
    p->m.pos.vy += p->goal_dy;
    if (--p->step_timer < 0 || map_ground_height(&p->m.pos.vx) < p->m.pos.vy) {
        int *pv = &p->m.pos.vx;
        fx_spawn_explosion(pv, 0x5A, 0x78, 0x20);
        fx_spawn_smoke(pv, 0x78, 0x10, 0x100);
        snd_play_at(0x25, 0x4D, pv);
        p->st[i] = 0;
        return 1;
    }
    /* PERFRAME(every): an explosion on every 8th step of the count. */
    if (p->step_timer & 7)
        return 0;
    v = *(V16 *)&p->m.pos;
    v.w[0] += ((rand() / 409) % 80 - 40) << 11;
    v.w[2] += ((rand() / 409) % 80 - 40) << 11;
    fx_spawn_explosion(v.w, ((rand() / 2730) % 12) + 12, 0xC6, 1);
    break;
    }
    return 0;
}

/* Second stage of a death when its death_specs entry asks for it (byte 2 =
   2): over 30 frames the actor is thrown up and falls back along a
   parabola, spinning and tilting, with fire every fourth frame; returns 1
   when it lands back at its starting height. */
int death_toss(Actor *a0)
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

    switch (((Actor *)self)->st[0]) {
    case 0:
        for (at = 1; at < 4; at++)
            ((Actor *)self)->st[at] = 0;

        {
            char *sub = self + 0x24;

            ((Actor *)self)->climbed = 0;
            ((Actor *)self)->m.rot_rate.yaw = 0;
            /* PERFRAME(timer): the toss lasts 0x1E steps (1 s). */
            ((Actor *)self)->step_timer = 0x1E;
            ((Actor *)self)->step_flags = 0;

            fx_spawn_explosion((int *)sub, 0x28, 0xF0, 0x20);
            fx_spawn_smoke((int *)sub, 0x3C, 0x15, 0x100);
            snd_play_at(0x26, 0x41, sub);

            ((Actor *)self)->goal_dy = ((Actor *)self)->m.pos.vy;
            ((Actor *)self)->goal = ((Actor *)self)->m.rot;

            ((Actor *)self)->st[idx] = 1;
        }
        break;

    case 1:
        v = ((Actor *)self)->m.rot.yaw + ((Actor *)self)->m.rot_rate.yaw;
        ((Actor *)self)->m.rot.yaw = v;
        if (v < -0x800)
            ((Actor *)self)->m.rot.yaw = v + 0x1000;
        else if (v >= 0x800)
            ((Actor *)self)->m.rot.yaw = v - 0x1000;

        /* PERFRAME(step): the spin gains 8 a step; the height and the tilt
           are worked out from the count itself (a parabola in the steps
           from the middle, 0xF), not added up. */
        v = ((Actor *)self)->m.rot_rate.yaw;
        if (v < ((Actor *)self)->goal.yaw)
            ((Actor *)self)->m.rot_rate.yaw = v + 8;

        k = -0x38400;
        t = ((Actor *)self)->step_timer - 0xF;
        at = abs(t);
        w = (0xF - at) << 5;

        ((Actor *)self)->m.rot.pitch = ((Actor *)self)->goal.pitch + w;

        newEC = ((Actor *)self)->step_timer - 1;
        ((Actor *)self)->step_timer = newEC;

        ((Actor *)self)->m.rot.roll = ((Actor *)self)->goal.roll + w;
        ((Actor *)self)->m.pos.vy = ((Actor *)self)->goal_dy + ((at * at) << 10) + k;

        if (newEC < 0) {
            char *sub = self + 0x24;

            fx_spawn_explosion((int *)sub, 0x2D, 0x78, 0x20);
            fx_spawn_smoke((int *)sub, 0x3C, 0x10, 0x100);
            snd_play_at(0x25, 0x4D, sub);

            ((Actor *)self)->m.pos.vy = ((Actor *)self)->goal_dy;
            ((Actor *)self)->m.rot = ((Actor *)self)->goal;

            ((Actor *)self)->st[idx] = 0;
            return 1;
        }

        /* PERFRAME(every): an explosion on every 4th step of the count. */
        if ((newEC & 3) != 0)
            return 0;

        fx_spawn_explosion((int *)(self + 0x24),
                      rand() / 2730 % 12 + 12, 0xC6, 1);
        break;
    }

    return 0;
}

/* Last stage of a death (byte 4 of the death_specs entry): burns for arg1
   frames, giving off smoke (bits 0 and 1 of arg3) and fire at random points
   nearby (bit 2), scaled by arg2; returns 1 when the count runs out. */
int death_burn(char *p, int arg1, int arg2, int arg3)
{
    int shift;
    int mode;
    int k;
    int vel[4];

    shift = arg2;
    k = 0;
    mode = ((Actor *)p)->st[0];

    switch (mode) {
    case 0:
        {
            int i;
            for (i = 1; i < 4; i++)
                ((Actor *)p)->st[i] = 0;
        }
        /* PERFRAME(timer): the fire burns arg1 steps. */
        ((Actor *)p)->step_timer = arg1;
        ((Actor *)p)->st[k] = 1;
        break;
    case 1:
        {
            int c;
            int range;
            int r;

            c = ((Actor *)p)->step_timer - 1;
            ((Actor *)p)->step_timer = c;
            if (c < 0) {
                ((Actor *)p)->st[0] = 0;
                return 1;
            }

            shift = 3 - shift;

            if (arg3 & 1) {
                if (c % (0x30 >> shift) == 0) {
                    fx_spawn_smoke((int *)(p + 0x24), 0xF0 >> shift,
                                  mode << shift, 0x300);
                }
            }

            if (arg3 & 2) {
                /* PERFRAME(every): smoke on every 0x30th step of the count
                   (halved by shift), fire on every 9th to 13th. */
                if (((Actor *)p)->step_timer % (0x30 >> shift) == 0) {
                    fx_spawn_smoke((int *)(p + 0x24), 0xF0 >> shift,
                                  1 << shift, 0x301);
                }
            }

            if (arg3 & 4) {
                if (((Actor *)p)->step_timer % ((4 >> shift) + 9) != 0)
                    return 0;

                range = (0x190 >> shift) + 0xC8;

                *(VECTOR *)vel = ((Actor *)p)->m.pos;

                r = rand();
                vel[0] += ((r / (0x8000 / range)) % range - (range >> 1)) << 11;

                r = rand();
                vel[2] += ((r / (0x8000 / range)) % range - (range >> 1)) << 11;

                range = 0x64 >> shift;

                r = rand();
                fx_spawn_explosion(vel, (r / (0x8000 / range)) % range + 0x32,
                              (8 << shift) + 0x80, 0x20);
            }
        }
        break;
    default:
        return 0;
    }

    return 0;
}

/* First stage of a death (type 4 of the death_specs entry): an explosion of
   size a, then 30 frames of blasts spreading wider around the actor;
   returns 1 when the count runs out. */
int death_blast_spread(Actor *p, int a)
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
        /* PERFRAME(timer): the blast lasts 0x1E steps (1 s), a puff sized
           by the count on each. */
        p->step_timer = 0x1E;
        fx_spawn_explosion(&p->m.pos.vx, (a + 1) * 40, 0xF0, 0x20);
        fx_spawn_smoke(&p->m.pos.vx, (a + 1) * 50, 5, 0x300);
        snd_play_at(0x26, 0x41, &p->m.pos.vx);
        p->st[k] = 1;
        break;

    case 1:
        death_blast_puff(p, (p->step_timer << 12) / 30, a);
        p->step_timer = p->step_timer - 1;
        if (p->step_timer < 0) {
            snd_play_at(0x26, 0x35, &p->m.pos.vx);
            p->st[0] = 0;
            return 1;
        }

        n = (0x1E - p->step_timer) / (4 - a) + 1;
        span = n << 7;
        rem1 = (rand() / (0x8000 / span)) % span;
        rem2 = (rand() / (0x8000 / span)) % span;

        *(VECTOR *)vec = *(VECTOR *)&p->m.pos;

        span = n << 6;
        rem1 -= span;
        rem2 -= span;

        /* PERFRAME(every): the explosions alternate by the mode's step
           count. */
        if (sys_frame_count & 1) {
            scale = 0x20;
        } else if (a < 3 || p->step_timer < 15) {
            scale = 1;
        } else {
            scale = 0x10;
        }

        vec[0] += rem1 << 11;
        vec[2] += rem2 << 11;

        n = (p->step_timer + 3) / (4 - a) + 1;
        fx_spawn_explosion(vec,
                       (rand() / (0x8000 / (n << 2))) % (n << 2) + (n << 3),
                       0xC6, scale);
        return 0;
    }

    return 0;
}

/* First stage of a death (type 3 of the death_specs entry): an explosion of
   size idx, then 17 frames of blasts climbing above the actor; returns 1
   when the count runs out. */
int death_blast_column(Actor *p, int idx)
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

        pv = &p->m.pos.vx;
        /* PERFRAME(timer): the blast lasts 0x11 steps. */
        p->step_timer = 0x11;
        fx_spawn_explosion(pv, 45 * (idx + 1), 0xF0, 0x20);
        fx_spawn_smoke(pv, 55 * (idx + 1), 5, 0x300);
        snd_play_at(0x26, 0x41, pv);
        p->st[i] = 1;
        break;

    case 1:
        death_blast_puff(p, (p->step_timer << 12) / 17, idx);
        if (--p->step_timer < 0) {
            snd_play_at(0x26, 0x35, &p->m.pos.vx);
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
        v = *(V16 *)&p->m.pos;
        v.w[0] += x1 << 11;
        v.w[2] += ((t / k) % period - half) << 11;

        /* PERFRAME(every): alternate steps of the mode's count. */
        if ((sys_frame_count & 1) || idx >= 3)
            flag = 16;
        else
            flag = 1;

        period = 10 * idx + 15;
        t = (p->step_timer - 17) * period;
        period = 120 / (4 - idx);
        v.w[1] += t << 11;
        t = rand();
        fx_spawn_explosion(v.w, (t / (0x8000 / period)) % period + period, 0xC6, flag);
        break;
    }
    return 0;
}

/* First stage of a death (type 2 of the death_specs entry): an explosion of
   size idx, then 10 frames of blasts scattered around the actor on every
   other frame and a last explosion; returns 1 when the count runs out. */
int death_blast_scatter(Actor *p, int idx)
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
        pv = &p->m.pos.vx;
        n = idx + 1;
        /* PERFRAME(timer): the blast lasts 10 steps. */
        p->step_timer = 10;
        fx_spawn_explosion(pv, 55 * n, 0xF0, 0x20);
        fx_spawn_smoke(pv, 45 * n, 5, 0x100);
        /* PERFRAME(timer): no sound in the first 0x15 steps of the mode. */
        if (sys_frame_count >= 0x15)
            snd_play_at(0x26, 0x41, pv);
        p->st[i] = 1;
        break;

    case 1:
        death_blast_puff(p, (p->step_timer << 12) / 10, idx);
        if (--p->step_timer < 0) {
            int *q = &p->m.pos.vx;
            fx_spawn_explosion(q, 60 * (idx + 1), 0x96, 0x20);
            if (sys_frame_count >= 0x15)
                snd_play_at(0x26, 0x35, q);
            p->st[0] = 0;
            return 1;
        }
        /* PERFRAME(every): an explosion on odd steps of the mode's count,
           its kind by the count's next bit. */
        if (sys_frame_count & 1) {
            d = 100 * idx + 0x78;
            t = rand();
            base = 0x8000 / d;
            x = (t / base) % d;
            half = d >> 1;
            x -= half;
            z = (rand() / base) % d - half;
            y = (rand() / base) % d;
            fp = 0x20;
            v = *(V16 *)&p->m.pos;
            v.w[0] += x << 11;
            v.w[2] += z << 11;
            d = y - half;
            v.w[1] += d << 11;
            if (sys_frame_count & 2)
                fp = 2;
            d = 120 / (4 - idx);
            fx_spawn_explosion(v.w, (rand() / (0x8000 / d)) % d + d, 0xE6, fp);
        }
        break;
    }
    return 0;
}

/* First stage of a death (type 1 of the death_specs entry): an explosion of
   size a and 7 frames of death_blast_puff; returns 1 when the count runs
   out. */
int death_blast_quick(Actor *p, int a)
{
    int n = 0;
    int i;
    int *v;
    int k;

    switch (p->st[n]) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        v = &p->m.pos.vx;
        k = (a + 1) * 25;
        /* PERFRAME(timer): the blast lasts 7 steps. */
        p->step_timer = 7;
        fx_spawn_explosion(v, k, 0xF0, 0x20);
        fx_spawn_smoke(v, k, 5, 0x100);
        snd_play_at(0x26, 0x41, v);
        p->st[n] = 1;
        break;
    case 1:
        death_blast_puff(p, (p->step_timer << 12) / 7, a);
        if (--p->step_timer < 0) {
            p->st[0] = 0;
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 0;
}

/* Levels pitch and roll at the rates of the actor's ai_ac_specs record, then
   returns 1. No caller. */
int mnv_level_out(Actor *p) {
    int r, i, j;
    AiAcSpec *e = ai_ac_specs + ((Actor *)p)->spec;
    r = 0;
    j = 0;
    switch (p->st[0]) {
    case 0:
        for (i = 1; i < 4; i++) p->st[i] = 0;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        p->st[j] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)p, e->pitch_rate, 3)) p->st[0] = 2;
        break;
    case 2:
        p->st[0] = 0;
        r = 1;
        break;
    }
    return r;
}

/* Keeps the actor near the point v: when it is more than 10000 away or off
   its height it turns toward the point and climbs or dives (states 2 and
   3); when there, it levels and flies on for 120 frames (4 and 5) and sets
   bit 2 of fF0, returning 1 from then on. Also the idle step of ai_air.c,
   toward the point at +0xF8. */
int ai_loiter_at(char *p, intptr_t v)
{
    AiAcSpec *rec;
    unsigned int t0;
    int i;
    int j;
    struct { V16 v; int dist; } out; /* vec_bearing_noroll writes a Bearing */
    int pad[1]; /* FAKE(pad): frame size */
    int z;

    rec = ai_ac_specs + ((Actor *)p)->spec;
    t0 = (unsigned int)((VECTOR *)v)->vy;
    i = 0;
    if ((int)rec->alt_max < t0)
        t0 = rec->alt_max;
    if (t0 < (int)rec->alt_min)
        t0 = rec->alt_min;

    switch (((Actor *)p)->st[0]) {
    case 0:
        for (j = i + 1; j < 4; j++)
            ((Actor *)p)->st[j] = 0;
        ((Actor *)p)->step_flags = 0;
        ((Actor *)p)->st[i] = 1;
        break;
    case 1:
        ((Actor *)p)->step_flags = 0;
        /* PERFRAME(timer): the loiter's leg lasts 0x78 steps (4 s), counted
           down below. */
        ((Actor *)p)->step_timer = 0x78;
        if (abs(((Actor *)p)->m.pos.vy - t0) <= 0x63FFF) {
            if (vec_distance((int *)(p + 0x24), (int *)v) < 0x2710) {
                ((Actor *)p)->m.rot_rate.pitch = 0;
                ((Actor *)p)->m.rot_rate.roll = 0;
                ((Actor *)p)->st[i] = 4;
                break;
            }
        }
        ((Actor *)p)->st[i] = 2;
        break;
    case 2:
        A->goal_dx = ((VECTOR *)v)->vx - A->m.pos.vx;
        A->goal_dy = ((VECTOR *)v)->vy - A->m.pos.vy;
        z = A->m.pos.vz;
        ((Actor *)p)->goal_dz = ((VECTOR *)v)->vz - z;
        A->goal_dy = t0 - A->m.pos.vy;
        ((void (*)(void *, void *, void *, int))vec_bearing_noroll)(p + 0x24, (void *)v, &out, z);
        *(V16 *)&((Actor *)p)->goal = out.v;
        if (abs(((Actor *)p)->goal.yaw) < 0x2D)
            ((Actor *)p)->step_flags |= 2;
        if (abs(((Actor *)p)->goal_dy) <= 0x63FFF)
            ((Actor *)p)->step_flags |= 1;
        ((Actor *)p)->st[i] = 3;
        break;
    case 3:
        if (!(((Actor *)p)->step_flags & 2)) {
            if (mnv_turn_by((Actor *)p, 1, rec->yaw_rate, rec->bank_max, rec->roll_rate)) {
                ((Actor *)p)->m.rot_rate.pitch = 0;
                ((Actor *)p)->m.rot_rate.roll = 0;
                ((Actor *)p)->step_flags |= 2;
            }
        }
        if (!(((Actor *)p)->step_flags & 1)) {
            if (mnv_climb_by((Actor *)p, 2, rec->climb_max, rec->pitch_rate)) {
                ((Actor *)p)->step_flags |= 1;
            }
        }
        if ((((Actor *)p)->step_flags & 3) == 3) {
            ((Actor *)p)->m.rot_rate.pitch = 0;
            ((Actor *)p)->m.rot_rate.roll = 0;
            ((Actor *)p)->st[i] = 4;
        }
        break;
    case 4:
        if (mnv_level_attitude((intptr_t)p, rec->pitch_rate, 8))
            ((Actor *)p)->st[i] = 5;
        break;
    case 5:
        if (((Actor *)p)->step_timer <= 0) {
            ((Actor *)p)->st[i] = 1;
            ((Actor *)p)->step_flags |= 4;
        } else
            ((Actor *)p)->step_timer = ((Actor *)p)->step_timer - 1;
        break;
    }
    if (A->step_flags & 4)
        return 1;
    return 0;
}

/* Active step of class 5 actors (c8B, from ai_air.c): turns to face the
   object named in its tgt_records record and moves to that object's height
   (no lower than the ground, inside the height band) with mnv_rise_turn,
   then waits 120 frames and returns 1. */
int ai_face_target(intptr_t pad)
{
    Actor *p = (Actor *)pad;
    AiAcSpec *s3;
    TgtRecord *q;
    int *s1;
    int s4;
    int i;
    int val;
    int tmp;
    int buf[6];
    int state;

    s3 = ai_ac_specs + p->spec;
    q = tgt_records + p->tgt;
    state = p->st[0];
    s4 = 0;

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->step_flags = 0;
        /* PERFRAME(timer): step_timer: 0x78 steps (4 s), counted down
           below. */
        p->step_timer = 0x78;
        i = q->target;
        if (i < 0)
            i = 0;
        s1 = (int *)obj_table[i];
        vec_bearing_noroll((Motion *)&p->m.pos.vx, (VECTOR *)((char *)s1 + 0x24), (Bearing *)buf);
        p->goal.yaw = buf[1];
        val = map_ground_height(&p->m.pos.vx);
        tmp = ((Actor *)s1)->m.pos.vy;
        if (tmp < val)
            val = tmp;
        tmp = s3->alt_max;
        if ((unsigned)tmp < (unsigned)val)
            val = tmp;
        tmp = s3->alt_min;
        if ((unsigned)val < (unsigned)tmp)
            val = tmp;
        p->c8A = 9;
        p->accel = 0x200;
        p->set_speed = 0;
        p->goal_dy = val - p->m.pos.vy;
        p->st[s4] = 1;
        break;
    case 1:
        if (mnv_rise_turn((Actor *)p, 1, 0xE, 0x4000))
            p->st[0] = 2;
        break;
    case 2:
        if (p->step_timer > 0) {
            p->step_timer = p->step_timer - 1;
        } else {
            p->st[0] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Flies toward the object obj_table[k] (from ai_attack_maneuvers): takes its
   position (height kept in the band of the actor's ai_ac_specs record),
   climbs or dives first when the height differs by more than 0x64000, turns
   toward it with mnv_turn_by and repeats every two frames. Returns the new
   state. */
short ai_fly_to_obj(char *p, int k)
{
    struct W { int a; int b; int c; int d; } w;
    int r[5]; /* vec_bearing_noroll writes a Bearing */
    int pad[1]; /* FAKE(pad): unused; part of the frame */
    int i;
    int state;
    int idx;
    AiAcSpec *s1;
    char *tbl;
    int t;

    idx = A->spec;
    state = A->st[0];
    i = 0;
    tbl = (char *)obj_table[k];
    s1 = ai_ac_specs + idx;

    switch (state) {
    case 0:
        for (t = i + 1; t < 4; t++)
            A->st[t] = 0;
        A->st[i] = 1;
        break;

    case 1:
        w = *(struct W *)&((Actor *)tbl)->m.pos;
        if ((unsigned int)w.b > s1->alt_max)
            w.b = s1->alt_max;
        if ((unsigned int)w.b < s1->alt_min)
            w.b = s1->alt_min;

        A->goal_dx = w.a - A->m.pos.vx;
        A->goal_dy = w.b - A->m.pos.vy;
        ((Actor *)p)->goal_dz = w.c - A->m.pos.vz;
        /* PERFRAME(timer): step_timer: 2 steps, counted down below. */
        A->step_timer = 2;

        if (abs(A->goal_dy) > 0x64000) {
            A->m.rot_rate.roll = 0;
            A->st[i] = 2;
        } else {
            A->st[i] = 3;
        }
        break;

    case 2:
        if (mnv_climb_by((Actor *)p, 1, s1->climb_max, s1->pitch_rate))
            A->st[i] = 3;

        mnv_level_roll((Actor *)p, s1->roll_rate);
        break;

    case 3:
        vec_bearing_noroll((Motion *)(p + 0x24), (VECTOR *)(tbl + 0x24), (Bearing *)r);

        *(struct W *)&A->goal.pitch = *(struct W *)r;

        if (abs(A->goal.yaw) < 0x2E)
            A->st[i] = 5;
        else
            A->st[i] = 4;
        break;

    case 4:
        if (mnv_turn_by((Actor *)p, 1, s1->yaw_rate, s1->bank_max,
                          s1->roll_rate))
            A->st[i] = 5;
        break;

    case 5:
        if (A->step_timer <= 0)
            A->st[i] = 1;
        else
            A->step_timer--;
        break;
    }

    return A->st[i];
}

/* Steers toward the object named in its tgt_records record with the banked
   turn mnv_bank_steer, using the angles to it kept in that record (f[7]) and
   its height clamped to the actor's band (from ai_attack_maneuvers). */
int ai_bank_to_target(Actor *p) {
    int i = 0;
    int k;
    unsigned lim;
    TgtRecord *e;
    AiAcSpec *f;
    switch (p->st[0]) {
    case 0:
        for (k = 1; k < 4; k++) p->st[k] = 0;
        p->st[i] = 1;
        return 0;
    case 1:
        e = tgt_records + p->tgt;
        lim = *(unsigned *)((char *)obj_table[e->target] + 0x28);
        f = ai_ac_specs + p->spec;
        if (f->alt_max < lim) lim = f->alt_max;
        if (lim < f->alt_min) lim = f->alt_min;
        return mnv_bank_steer(p, 1, &e->to_tgt, lim - p->m.pos.vy, f->climb_max, f->pitch_rate, f->yaw_rate, f->bank_max, f->roll_rate);
    }
    return 0;
}

/* Returns 1 when the actor's height lies inside the band of its ai_ac_specs
   record (+0x28 and +0x2C); otherwise sets the climb or dive back into it
   (state 0), levels the wings and pitch (1) and climbs or dives (2). Run by
   the maneuver sequences of ai_script.c after each maneuver. */
int mnv_keep_alt_band(char *p) {
    Actor *self = (Actor *)p;
    AiAcSpec *s1;
    int a1;
    int st;
    unsigned int v;
    unsigned int k;
    unsigned int d;

    s1 = ai_ac_specs + self->spec;
    st = self->st[0];
    a1 = 0;

    switch (st) {
    case 0:
        v = self->m.pos.vy;
        if (v < s1->alt_max) {
            if (s1->alt_min < v) {
                return 1;
            }
        }
        if (s1->alt_max < v) {
            /* FAKE(var): the constant in a local of its own keeps v + k as an addition */
            k = 0x1F4000;
            self->goal_dy = s1->alt_max - (v + k);
        } else {
            d = v + 0xFFE0C000;
            self->goal_dy = s1->alt_min - d;
        }
        self->m.rot_rate.pitch = 0;
        self->m.rot_rate.roll = 0;
        self->st[a1] = 1;
        break;
    case 1: {
        int s2 = s1->pitch_rate;
        a1 = s1->roll_rate;
        if (s2 == 0) {
            s2 = 1;
        }
        if (a1 == 0) {
            a1 = 1;
        }
        if (mnv_level_roll((Actor *)self, a1) != 0) {
            self->m.rot_rate.roll = 0;
            self->st[0] = 2;
        }
        mnv_level_pitch((Actor *)self, s2);
        break;
    }
    case 2:
        if (mnv_climb_by((Actor *)self, 1, s1->climb_max, s1->pitch_rate) != 0) {
            self->st[0] = 0;
        }
        a1 = s1->roll_rate;
        mnv_level_roll((Actor *)self, a1);
        break;
    }
    return 0;
}

/* Maneuver op 0 of mnv_run_op (the mnv_nodes table): levels the wings,
   and the pitch when outside the height band, then flies on for v frames;
   returns 1 at the end. */
int mnv_level(Actor *p, int v)
{
    AiAcSpec *r;
    short state;
    int ret = 0;
    int idx;
    int i;

    r = ai_ac_specs + p->spec;
    state = p->st[0];
    idx = 0;

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        /* PERFRAME(timer): step_timer: the steps to fly level, counted down
           below. */
        p->step_timer = v;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[idx] = 1;
        break;
    case 1:
        if (mnv_level_roll((Actor *)p, r->roll_rate) != 0)
            p->st[0] = 2;
        if (p->m.pos.vy > r->alt_max
            || p->m.pos.vy < r->alt_min)
            mnv_level_pitch((Actor *)p, r->pitch_rate);
        break;
    case 2:
        if (p->step_timer <= 0) {
            p->st[0] = 0;
            ret = 1;
        } else {
            p->step_timer = p->step_timer - 1;
        }
        break;
    }

    return ret;
}

/* Maneuver op 1: a banked turn through mnv_bank_turn_step, rolling to a (clamped
   to +-0xE3) with pitch b for e frames at rates scaled by c and d; below or
   above the height band of the ai_ac_specs record it uses a fixed climb or
   dive instead. Then returns to the band and levels the wings; returns 1 in
   state 4. */
int mnv_bank_turn(Actor *p, int a, int b, int c, int d, int e)
{
    int result = 0;
    int slot = 0;
    int dy = p->m.pos.vy;
    AiAcSpec *entry = ai_ac_specs + p->spec;
    int a2, a3, t, k;
    int diff = dy - map_ground_height(&p->m.pos.vx);

    switch (p->st[0]) {
    case 0:
        for (a2 = slot + 1; a2 < 4; a2++)
            p->st[a2] = 0;
        SETST(1);
        dy = p->m.pos.vy;
        if (entry->alt_max < (unsigned int)dy ||
            (int)0xFF92A000 < diff) {
            b = 0xAA;
            if (a >= 0xE4)
                a = 0xE3;
            if (a < -0xE3)
                a = -0xE3;
            e = 0x69;
            SETST(2);
        } else if (dy < entry->alt_min) {
            b = -0xAA;
            if (a >= 0xE4)
                a = 0xE3;
            if (a < -0xE3)
                a = -0xE3;
            e = 0x50;
            SETST(2);
        }
        p->goal.roll = a;
        p->goal.pitch = b;
        /* PERFRAME(timer): hold_count: the steps the turn's bank is held
           (mnv_bank_turn_step counts it). */
        p->hold_count = e;
        break;
    case 1:
        if ((int)0xFF92A000 < diff) {
            SETST(0);
            break;
        }
        a2 = (unsigned int)(entry->pitch_rate * d) >> 12;
        a3 = (unsigned int)(entry->roll_rate * c) >> 12;
        if (a2 == 0)
            a2 = 1;
        if (a3 == 0)
            a3 = 1;
        if (!mnv_bank_turn_step((char *)p, 1, a2, a3))
            break;
        SETSPEED()
        break;
    case 2:
        if (!mnv_bank_turn_step((char *)p, 1, 0xC, 0x1B))
            break;
        SETSPEED()
        break;
    case 3:
        a2 = entry->climb_max;
        a3 = entry->pitch_rate;
        if (a2 == 0)
            a2 = 1;
        if (a3 == 0)
            a3 = 1;
        if (mnv_climb_by(p, 1, a2, a3))
            SETST(4);
        a3 = (unsigned int)(entry->roll_rate * c) >> 12;
        if (a3 == 0)
            a3 = 1;
        mnv_level_roll((Actor *)p, a3);
        break;
    case 4:
        SETST(0);
        result = 1;
        break;
    }
    return result;
}

/* Maneuver op 2: rolls through a1 full turns (sign gives the direction)
   with mnv_roll_step at a rate scaled by a2 while levelling the pitch, then
   levels the wings for 30 frames; returns 1. */
int mnv_roll(u8 *s0, int a1, int a2)
{
    AiAcSpec *s1;
    int z;
    int i;
    int t;
    int flag;

    flag = 0;
    s1 = ai_ac_specs + ((Actor *)s0)->spec;
    z = 0;
    switch (((Actor *)s0)->st[0]) {
    case 0:
        i = 1;
        do {
            ((Actor *)s0)->st[i] = 0;
            i++;
        } while (i < 4);
        /* PERFRAME(timer): step_timer: 0x1E steps (1 s), counted down
           below. */
        ((Actor *)s0)->step_timer = 0x1E;
        ((Actor *)s0)->m.rot_rate.pitch = 0;
        ((Actor *)s0)->st[z] = 1;
        break;
    case 1:
        mnv_level_pitch((Actor *)s0, s1->pitch_rate);
        i = (int)(((u32)(s1->roll_rate * a2)) >> 12);
        if (i == 0)
            i = 1;
        if (mnv_roll_step((Actor *)s0, 1, i, a1)) {
            ((Actor *)s0)->m.rot_rate.roll = 0;
            ((Actor *)s0)->st[0] = 2;
        }
        break;
    case 2:
        t = ((Actor *)s0)->step_timer;
        if (t != 0)
            ((Actor *)s0)->step_timer = t - 1;
        mnv_level_roll((Actor *)s0, s1->roll_rate);
        if (((Actor *)s0)->step_timer == 0) {
            ((Actor *)s0)->st[0] = 0;
            flag = 1;
        }
        break;
    }
    return flag;
}

/* Maneuver op 3: levels the wings, then climbs or dives to the player's
   height (obj_table[0], kept inside the actor's height band) at a rate
   scaled by a1 and flies on for 45 frames; returns 1 at the end. In case 1,
   t is read before it is set, as in the binary, where it is the caller's s2:
   from ai_fighter_step a pointer into RAM, negative as an int, so that the
   actor climbs or dives (state 2); from ai_engage the target's index, so
   that it does not (state 3). A host starts it at the first. */
int mnv_match_player_alt(Actor *p, int a1)
{
    AiAcSpec *rec;
    int t UNSET_INIT(-0x7FFFFFFF - 1);
    int i;
    int idx;
    int ret;
    int state;

    ret = 0;
    rec = ai_ac_specs + p->spec;
    state = p->st[0];
    idx = 0;
    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        /* PERFRAME(timer): step_timer: 0x2D steps (1.5 s), counted down
           below. */
        p->step_timer = 0x2D;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[idx] = 1;
        break;
    case 1:
        if (mnv_level_roll((Actor *)p, rec->roll_rate) != 0) {
            unsigned a, b;
            int x, ns;
            a = rec->alt_max;
            b = *(unsigned *)((char *)obj_table[0] + 0x28);
            if (a < b)
                b = a;
            a = rec->alt_min;
            if (b < a)
                b = a;
            x = p->m.pos.vy;
            b = b - x;
            x = t >> 11;
            if (x < 0)
                x = -x;
            if (x < 0x12D) {
                ns = 3;
            } else {
                ns = 2;
                p->goal_dy = b;
            }
            p->st[0] = ns;
        }
        t = p->m.pos.vy;
        if (rec->alt_max < (unsigned)t || (unsigned)t < rec->alt_min)
            mnv_level_pitch((Actor *)p, rec->pitch_rate);
        break;
    case 2: {
        unsigned n;
        int k;
        n = ((unsigned)(rec->pitch_rate * a1)) >> 12;
        k = rec->climb_max;
        if (n == 0)
            n = 1;
        if (mnv_climb_by((Actor *)p, 1, k, n) != 0)
            p->st[0] = 3;
        break;
    }
    case 3:
        if (p->step_timer <= 0) {
            p->st[0] = 0;
            ret = 1;
        } else {
            p->step_timer = p->step_timer - 1;
        }
        break;
    }
    return ret;
}

/* Maneuver ops 4 (flag 1) and 5 (flag 0), run by mnv_loop_step: levels,
   then pitches through 0x3C7 and holds for timer frames (op 4) or through
   0xEAA, a loop (op 5), with the speed at +0x158 cut while the attitude is
   away from the one saved at +0x68; levels out near the ground. A height
   outside the range zeroes the HP word at +0x18. Returns 1 when done. */
int mnv_loop(Actor *p, int flag, int timer)
{
    int i = 0;
    int ret = 0;
    AiAcSpec *s2;
    int j;

    s2 = ai_ac_specs + p->spec;

    switch (p->st[0]) {
    case 0:
        p->flags2 |= 1;
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[i] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)p, s2->pitch_rate, s2->roll_rate)) {
            /* PERFRAME(timer): the loop's hold in steps, 0xF when none is
               given. */
            if (timer == 0)
                timer = 0xF;
            p->goal.roll = 0;
            if (flag) {
                p->goal.pitch = 0x3C7;
                p->hold_count = timer;
            } else {
                p->goal.pitch = 0xEAA;
                p->hold_count = 0;
            }
            p->c8A = 9;
            p->accel = 0x800;
            p->speed_scale_fx = 0x1000;
            p->set_speed = s2->spd_cruise;
            p->st[i] = 2;
        }
        break;
    case 2: {
        int c, r;
        if (mnv_loop_step((char *)p, 1, s2->pitch_rate, s2->roll_rate)) {
            p->st[i] = 3;
        } else if ((unsigned int)p->m.pos.vy + 0x5DC0000 > 0x5FB4000) {
            p->st[i] = 4;
            p->m.rot_rate.pitch = 0;
            p->m.rot_rate.roll = 0;
        }
        c = abs(p->m.rot.pitch - p->m.path.pitch) + abs(p->m.rot.yaw - p->m.path.yaw);
        if (c > 0x800)
            c = 0x800;
        c = 0x800 - c;
        j = (int)s2->spd_min - 0x9000;
        r = (c * j) >> 11;
        p->set_speed = r;
        if (r < 0x3000)
            p->set_speed = 0x3000;
        break;
    }
    case 3:
        ret = 1;
        p->flags2 &= ~1;
        p->st[i] = 0;
        break;
    case 4:
        if (mnv_level_attitude((intptr_t)p, 0xE, 0x18)) {
            p->st[i] = 3;
        }
        break;
    }

    if ((unsigned int)p->m.pos.vy + 0x61A8000 > 0x61A8000)
        p->hp = 0;
    return ret;
}

// name?: mnv_hard_turn (rolls near 90 degrees and pitches through 0x4E3-0x800; a turn only if pitch acts in the body frame)
/* Maneuver op 6 of mnv_run_op (the mnv_nodes table), run by
   mnv_op6_step; a1 0-2 roll one way, 3-5 the other.
   Five-state update of p (state in p->st[0]) using the 13-word entry
   p->s94 of ai_ac_specs: state 1 sets the +0x134/+0x13C/+0x154 values by a1,
   state 3 resets to 0 and returns 1; clears +0x18 when vy leaves its range. */
int mnv_op6(Actor *p, int a1)
{
    AiAcSpec *s1;
    int i;
    int ret;
    int t;
    int j;
    int idx;
    int st;

    ret = 0;
    idx = p->spec;
    i = 0;
    st = p->st[i];
    s1 = &ai_ac_specs[idx];

    switch (st) {
    case 0:
        p->flags2 |= 1;
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[i] = 1;
        break;
    case 1:
        mnv_level_roll((Actor *)p, s1->roll_rate);
        if (mnv_level_pitch((Actor *)p, s1->pitch_rate) != 0) {
            switch (a1) {
            case 0:
                p->goal.pitch = 0x4E3;
                p->goal.roll = -0x38E;
                /* PERFRAME(timer): the holds of this maneuver, 0xA, 0x14 or
                   0x1E steps. */
                p->hold_count = 0xA;
                break;
            case 1:
                p->goal.pitch = 0x671;
                p->goal.roll = -0x3C7;
                p->hold_count = 0x14;
                break;
            case 2:
                p->goal.pitch = 0x800;
                p->goal.roll = -0x400;
                p->hold_count = 0x1E;
                break;
            case 3:
                p->goal.pitch = 0x4E3;
                p->goal.roll = 0x38E;
                p->hold_count = 0xA;
                break;
            case 4:
                p->goal.pitch = 0x671;
                p->goal.roll = 0x3C7;
                p->hold_count = 0x14;
                break;
            case 5:
            default:
                p->goal.pitch = 0x800;
                p->goal.roll = 0x400;
                p->hold_count = 0x1E;
                break;
            }
            t = p->m.rot.roll;
            if (t < 0)
                t = -t;
            if (t < 0x200)
                p->st[i] = 2;
        }
        break;
    case 2:
        if (mnv_op6_step((char *)p, 1, s1->pitch_rate, s1->roll_rate) != 0) {
            p->st[i] = 3;
        } else if ((unsigned int)(p->m.pos.vy + 0x05DC0000) > 0x05FB4000u) {
            p->st[i] = 4;
            p->m.rot_rate.pitch = 0;
            p->m.rot_rate.roll = 0;
        }
        break;
    case 3:
        ret = 1;
        p->flags2 &= ~1;
        p->st[i] = 0;
        break;
    case 4:
        if (mnv_level_attitude((intptr_t)p, 0xE, 0x18) != 0)
            p->st[i] = 3;
        break;
    }

    if ((unsigned int)(p->m.pos.vy + 0x061A8000) > 0x061A8000u)
        p->hp = 0;
    return ret;
}

/* Maneuver op 11 of mnv_run_op (the mnv_nodes table): levels, then runs
   mnv_op11_step at the record's pitch rate; levels out near the ground, and
   a height outside the range zeroes the HP word at +0x18. Returns 1 when
   done. */
int mnv_op11(Actor *e) {
    int ret = 0;
    int i = 0;
    AiAcSpec *rec;

    rec = ai_ac_specs + e->spec;

    switch (e->st[0]) {
    case 0:
        e->flags2 |= 1;
        {
            int j;
            for (j = i + 1; j < 4; j++)
                e->st[j] = 0;
        }
        e->m.rot_rate.pitch = 0;
        e->m.rot_rate.roll = 0;
        e->st[i] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)e, rec->pitch_rate, rec->roll_rate))
            e->st[i] = 2;
        break;
    case 2:
        if (mnv_op11_step((char *)e, 1, rec->pitch_rate, 0x3C)) {
            e->st[i] = 3;
        } else if (0x5FB4000u < (unsigned)e->m.pos.vy + 0x5DC0000u) {
            e->st[i] = 4;
            e->m.rot_rate.pitch = 0;
            e->m.rot_rate.roll = 0;
        }
        break;
    case 3:
        ret = 1;
        e->flags2 &= ~1;
        e->st[i] = 0;
        break;
    case 4:
        if (mnv_level_attitude((intptr_t)e, 0xE, 0x18))
            e->st[i] = 3;
        break;
    }

    if (0x61A8000u < (unsigned)e->m.pos.vy + 0x61A8000u)
        e->hp = 0;

    return ret;
}

/* Maneuver op 7 of mnv_run_op (the mnv_nodes table).
   Five-state actor step (st[0]): reset, wait for mnv_level_attitude and either
   set the f148 offset from the record limits and the tables (state 2) or
   go on, wait for mnv_climb_by, set f13C/f134 and wait for mnv_op7_step,
   then report 1 and reset. */
int mnv_op7(Actor *p, int a, int b)
{
    AiAcSpec *s1;
    int i = 0;
    int ret = 0;
    int pitch[4] = { 10, 12, 16, 42 };
    int alt_min[4] = { 0x1964000, 0x157C000, 0x1194000, 0x5DC000 };
    int alt_ofs[4] = { 0x1F4000, 0x190000, 0x12C000, 0 };
    int j;
    int y;
    int t;
    int u;
    int st;
    int c;

    s1 = ai_ac_specs + p->spec;
    st = p->st[i];

    switch (st) {
    case 0:
        for (j = i + 1; j < 4; j++)
            p->st[j] = 0;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[i] = 1;
    case 1:
        if (mnv_level_attitude((intptr_t)p, s1->pitch_rate, s1->roll_rate) == 0)
            break;
        y = p->m.pos.vy;
        t = map_ground_height(&p->m.pos.vx);
        t = (y - t) + alt_ofs[b];
        if (-0x6D6000 < t) {
            u = -0x6D6000 - t;
            p->goal_dy = u;
            p->st[i] = 2;
            break;
        }
        t = s1->alt_max - alt_ofs[b];
        if ((unsigned)t < (unsigned)y) {
            u = t - y;
            p->goal_dy = u;
            p->st[i] = 2;
            break;
        }
        c = s1->alt_min;
        if ((unsigned)y < (unsigned)(c + alt_min[b])) {
            p->goal_dy = c + alt_ofs[0] - y;
            p->st[i] = 2;
            break;
        }
        p->goal.roll = a;
        p->goal.pitch = pitch[b];
        p->flags2 |= 1;
        p->st[i] = 3;
        break;
    case 2:
        if (mnv_climb_by(p, 1, s1->climb_max, s1->pitch_rate)) {
            p->goal.roll = a;
            p->goal.pitch = pitch[b];
            p->flags2 |= 1;
            p->st[i] = 3;
        }
        break;
    case 3:
        if (mnv_op7_step((char *)p, 1, s1->pitch_rate, s1->roll_rate))
            p->st[i] = 4;
        break;
    case 4:
        ret = 1;
        p->flags2 &= ~1;
        p->st[i] = 0;
        break;
    }
    return ret;
}

/* Maneuver op 8 of mnv_run_op (the mnv_nodes table).
 * Four-step sequence on the state short at 0xE4: sets a distance target at
 * 0x148 from the record's limits, runs mnv_climb_by and then mnv_op8_step
 * with table values, and returns 1 when the last step is reached. */
int mnv_op8(char *p, int a1, int a2)
{
    int ret = 0;
    int idx = 0;
    Three a = { { 0x30, 0x24, 0x18 } };
    Three b = { { 4, 5, 6 } };
    AiAcSpec *s1;
    int state;
    int i;

    s1 = ai_ac_specs + ((Actor *)p)->spec;
    state = ((Actor *)p)->st[0];

    switch (state) {
    case 0:
        for (i = 1; i < 4; i++)
            ((Actor *)p)->st[i] = 0;

        ((Actor *)p)->m.rot_rate.roll = 0;
        ((Actor *)p)->goal.roll = a1;

        {
            unsigned int t = s1->alt_min;

            unsigned int diff;
            if ((unsigned int)((Actor *)p)->m.pos.vy < t + 0x5DC000) {
                diff = (unsigned int)((Actor *)p)->m.pos.vy - 0x5DC000;
                ((Actor *)p)->goal_dy = t - diff;
                ((Actor *)p)->st[idx] = 1;
            } else {
                unsigned int k = -0x1F4000;
                t = s1->alt_max;
                if (t + k < (unsigned int)((Actor *)p)->m.pos.vy) {
                    diff = (unsigned int)((Actor *)p)->m.pos.vy + 0x1F4000;
                    ((Actor *)p)->goal_dy = t - diff;
                    ((Actor *)p)->st[idx] = 1;
                } else {
                    ((Actor *)p)->st[idx] = 2;
                }
            }
        }
        break;

    case 1:
        mnv_level_roll((Actor *)p, s1->roll_rate);
        if (mnv_climb_by((Actor *)p, 1, s1->climb_max, s1->pitch_rate))
            ((Actor *)p)->st[0] = 2;
        break;

    case 2:
        if (mnv_op8_step(p, 1, b.v[a2], a.v[a2]))
            ((Actor *)p)->st[0] = 3;
        break;

    case 3:
        ((Actor *)p)->st[0] = 0;
        ret = 1;
        break;
    }

    return ret;
}

/* Maneuver op 9 of mnv_run_op (the mnv_nodes table).
   Five-state actor step (st[0]): reset, wait for mnv_level_attitude and set the
   f148 offset from the record limits, wait for mnv_climb_by, wait for
   mnv_op9_step, then report 1 and reset. */
int mnv_op9(Actor *p, intptr_t arg1, int arg2)
{
    AiAcSpec *s2;
    int ret = 0;
    int idx = 0;
    int tbl1[3] = { 12, 0x18, 0x24 };
    int tbl2[3] = { 0x1676000, 0xDAC000, 0xCB2000 };
    int s3v;
    int t;
    int w;
    int d;
    int res;
    int i;
    int st;

    s2 = ai_ac_specs + p->spec;
    st = p->st[idx];
    switch (st) {
    case 0:
        for (i = idx + 1; i < 4; i++)
            p->st[i] = 0;
        p->m.rot_rate.pitch = 0;
        p->m.rot_rate.roll = 0;
        p->st[idx] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)p, s2->pitch_rate, s2->roll_rate) == 0)
            break;
        s3v = p->m.pos.vy;
        p->goal.roll = arg1;
        p->st[idx] = 3;
        p->flags2 |= 1;
        do { /* FAKE(block): kept from the matched draft; purpose unknown */
        if (abs(arg1) < 0x400) {
            t = s3v - tbl2[arg2];
            w = s2->alt_min;
            if ((unsigned)t >= (unsigned)w)
                return ret;
            w = t - w;
            t = s2->alt_max;
            if (t < (unsigned)(s3v - w))
                res = t - s3v;
            else
                res = -w;
        } else {
            arg1 = (intptr_t)&p->m.pos.vx;
            map_ground_height((int *)arg1);
            if ((unsigned)map_ground_height((int *)arg1) < (unsigned)s2->alt_max)
                t = map_ground_height((int *)arg1);
            else
                t = s2->alt_max;
            d = s3v + tbl2[arg2];
            if (t >= d)
                return ret;
            res = t - d;
        }
        p->goal_dy = res;
        } while (0);
        p->flags2 &= ~1;
        p->st[idx] = 2;
        break;
    case 2:
        if (mnv_climb_by(p, 1, s2->climb_max, s2->pitch_rate) == 0)
            break;
        p->flags2 |= 1;
        p->st[idx] = 3;
        break;
    case 3:
        i = s2->roll_rate;
        if (i < 0x17)
            i = 0x17;
        if (mnv_op9_step((char *)p, 1, tbl1[arg2], i) == 0)
            break;
        p->st[idx] = 4;
        break;
    case 4:
        ret = 1;
        p->flags2 &= ~1;
        p->st[idx] = 0;
        break;
    }
    return ret;
}

/* Maneuver op 10 of mnv_run_op (the mnv_nodes table).
 * Four-step sequence on the state short at 0xE4: sets a distance target at
 * 0x148 from the record's limits, runs mnv_climb_by and then mnv_op10_step
 * with table values, and returns 1 when the last step is reached. */
int mnv_op10(Actor *p, int a1, int a2)
{
    int ret = 0;
    int idx = 0;
    Three tab = { { 6, 10, 16 } };
    AiAcSpec *s1;
    int state;
    int i;

    s1 = ai_ac_specs + p->spec;
    state = p->st[0];

    switch (state) {
    case 0:
        p->flags2 |= 1;
        for (i = 1; i < 4; i++)
            p->st[i] = 0;
        p->m.rot_rate.roll = 0;
        p->goal.roll = a1;
        {
            unsigned int t = s1->alt_min;
            unsigned int k = 0x802000;
            if ((unsigned)p->m.pos.vy < t + k) {
                p->goal_dy = t - (p->m.pos.vy - k);
                p->st[idx] = 1;
            } else {
                p->st[idx] = 2;
            }
        }
        break;
    case 1:
        mnv_level_roll((Actor *)p, s1->roll_rate);
        if (mnv_climb_by((Actor *)p, 1, s1->climb_max, s1->pitch_rate))
            p->st[0] = 2;
        break;
    case 2:
        if (mnv_op10_step((intptr_t)p, 1, s1->pitch_rate, tab.v[a2], s1->roll_rate))
            p->st[0] = 3;
        break;
    case 3:
        ret = 1;
        p->flags2 &= ~1;
        p->st[0] = 0;
        break;
    }
    return ret;
}

/* Picks a target near the point arg1 for the actor arg0: tgt_find_nearest within
   arg2 of the point, checked by tgt_attack_role; returns its index, or -1 when
   there is none or it is not to be attacked. No caller: ai_guard_point has
   the same code inline. */
int ai_pick_target_near(InStruct *arg0, Tail *arg1, int arg2, int arg3) {
    Big local;
    int result;
    int status;

    local.head = arg0->head;
    local.tail = *arg1;

    if (arg0->head.w[0] & 0x10000) {
        result = tgt_find_nearest((void *)&local, arg2, arg3, 0x40000);
    } else if (tgt_attacker_rank((void *)arg0) != 0) {
        result = 0;
    } else {
        result = tgt_find_nearest((void *)&local, arg2, arg3, 0x40000);
        tgt_attack_role((void *)arg0, result);
    }

    if (result < 0 || (arg0->head.w[0] & 0x40000)) {
        status = 2;
    } else {
        status = tgt_attack_role((void *)arg0, result);
    }

    if (!(arg0->head.w[0] & 0x10000) && arg0->fieldA0 < 0) {
        status = 2;
    }

    if (status == 2) {
        return -1;
    }
    return result;
}

/* Flies to the point v (used by ai_goto_point): levels, turns toward it and
   climbs or dives to its height (kept in the band), then follows it with the
   banked turn mnv_bank_steer until within 0x1770, levels and returns 1. The
   angles and distance to the point are refreshed every 16 frames in the
   actor's tgt_records record. */
int ai_track_point(char *p, intptr_t v)
{
    AiAcSpec *s1;
    TgtRecord *s2;
    int s6, s5, s7;
    int idx;
    int i;
    unsigned int t;
    int c8C;

    idx = 0;
    c8C = A->tgt;
    s1 = ai_ac_specs + A->spec;
    s2 = tgt_records + c8C;
    s6 = s1->yaw_rate;
    s5 = s1->roll_rate;
    s7 = s1->bank_max;
    if (s6 < 4) s6 = 4;
    if (s5 < 8) s5 = 8;
    if (s7 < 0x200) s7 = 0x200;

    /* PERFRAME(every): the bearing to the point is worked out on one step
       in 16 of the mode's count, each actor on its own. */
    i = (sys_frame_count + c8C) & 0xF;
    if (i == 0 || A->st[0] == 0)
        vec_bearing_noroll((Motion *)(p + 0x24), (VECTOR *)v, &s2->to_tgt);

    switch (A->st[idx]) {
    case 0:
        for (i = idx + 1; i < 4; i++)
            A->st[i] = 0;
        A->m.rot_rate.pitch = 0;
        A->m.rot_rate.roll = 0;
        A->c8A = 1;
        t = (unsigned int)((VECTOR *)v)->vy;
        if (s1->alt_max < t) t = s1->alt_max;
        if (t < s1->alt_min) t = s1->alt_min;
        t -= A->m.pos.vy;
        A->goal.yaw = s2->to_tgt.yaw;
        A->goal_dy = t;
        A->st[idx] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)p, s1->pitch_rate, s1->roll_rate) == 0)
            return 0;
        if (s2->to_tgt.dist < 0x1770 || abs(s2->to_tgt.yaw) >= 0x239)
            SETST564(2);
        else
            SETST564(3);
        break;
    case 2:
        if (abs(s2->to_tgt.yaw) < 0x11D)
            A->c8A = 1;
        else
            A->c8A = 2;
        if (A->goal_dy != 0 && mnv_climb_by((Actor *)p, 2, s1->climb_max, s1->pitch_rate) != 0)
            A->goal_dy = 0;
        if (A->goal.yaw != 0) {
            if (mnv_turn_by((Actor *)p, 1, s6, s7, s5) != 0)
                A->goal.yaw = 0;
            return 0;
        }
        A->c8A = 1;
        A->st[idx + 1] = 0;
        A->st[idx] = 3;
        break;
    case 3:
        t = (unsigned int)((VECTOR *)v)->vy;
        if (s1->alt_max < t) t = s1->alt_max;
        if (t < s1->alt_min) t = s1->alt_min;
        mnv_bank_steer(A, 1, &s2->to_tgt, t - A->m.pos.vy,
                      s1->climb_max, s1->pitch_rate, s6, s7, s5);
        if (s2->to_tgt.dist < 0x1770) {
            A->m.rot_rate.pitch = 0;
            A->m.rot_rate.roll = 0;
            A->st[idx] = 4;
        }
        break;
    case 4:
        if (mnv_level_attitude((intptr_t)p, s1->pitch_rate, s1->roll_rate) != 0) {
            SETST564(0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Like ai_track_point with the horizontal distance to the point v kept in
   the tgt_records record: levels, then skips straight to the end when the
   point lies inside the turn it would need, else turns, climbs or dives and
   follows it until within 0x1770; levels and returns 1. Minimum rates of 4,
   8 and 0x200 come from the actor's ai_ac_specs record. The state stores
   written through SETSTI weigh the state index as retail's register order
   needs. */
int ai_approach_point(char *p, intptr_t v)
{
    int pad[6]; /* FAKE(pad): frame size */
    int a[4];
    int b[4];
    AiAcSpec *s;
    TgtRecord *e;
    int *t;
    int lo, hi, sp, i, j, r, d;
    unsigned int y;

    t = (int *)v;
    i = 0;
    s = ai_ac_specs + ((Actor *)p)->spec;
    e = tgt_records + ((Actor *)p)->tgt;
    lo = s->yaw_rate;
    hi = s->roll_rate;
    sp = s->bank_max;
    if (lo < 4)
        lo = 4;
    if (hi < 8)
        hi = 8;
    if (sp < 0x200)
        sp = 0x200;
    /* PERFRAME(every): the bearing to the point is worked out on one step
       in 16 of the mode's count, each actor on its own. */
    j = (sys_frame_count + ((Actor *)p)->tgt) & 0xF;
    if (j == 0 || ST(i) == 0) {
        vec_bearing_noroll((Motion *)(p + 0x24), (VECTOR *)t, &e->to_point);
        a[0] = ((Actor *)p)->m.pos.vx;
        a[1] = 0;
        a[2] = ((Actor *)p)->m.pos.vz;
        b[0] = t[0];
        b[1] = 0;
        b[2] = t[2];
        r = vec_distance(a, b);
        if (e->to_point.dist < 0)
            r = -r;
        e->to_point.dist = r;
    }
    switch (ST(i)) {
    case 0:
        for (j = i + 1; j < 4; j++)
            ST(j) = 0;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        ((Actor *)p)->c8A = 1;
        y = t[1];
        if (s->alt_max < y)
            y = s->alt_max;
        if (y < s->alt_min)
            y = s->alt_min;
        y -= ((Actor *)p)->m.pos.vy;
        ((Actor *)p)->goal.yaw = e->to_point.yaw;
        ((Actor *)p)->goal_dy = y;
        ST(i) = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)p, s->pitch_rate, s->roll_rate))
            SETSTI(2);
        break;
    case 2:
        j = e->to_point.yaw;
        d = e->to_point.dist;
        if (abs(j) < 0xEE && (unsigned)(d - 1) < 0x176F)
            j = -1;
        else {
            int m = abs(j) * 201600 / 4096;
            m += 0x1770;
            j = abs(d) < m;
        }
        if (j < 0) {
            ((Actor *)p)->m.rot_rate.pitch = 0;
            ((Actor *)p)->m.rot_rate.roll = 0;
            ST(i) = 5;
            break;
        }
        if (j != 0)
            return 0;
        SETSTI(3);
        break;
    case 3:
        if (abs(e->to_point.yaw) < 0x11D)
            ((Actor *)p)->c8A = 1;
        else
            ((Actor *)p)->c8A = 2;
        if (((Actor *)p)->goal_dy != 0 && mnv_climb_by((Actor *)p, 2, s->climb_max, s->pitch_rate))
            ((Actor *)p)->goal_dy = 0;
        if (((Actor *)p)->goal.yaw != 0) {
            if (mnv_turn_by((Actor *)p, 1, lo, sp, hi))
                ((Actor *)p)->goal.yaw = 0;
            return 0;
        }
        ((Actor *)p)->c8A = 1;
        ST(i + 1) = 0;
        ST(i) = 4;
        break;
    case 4:
        y = t[1];
        if (s->alt_max < y)
            y = s->alt_max;
        if (y < s->alt_min)
            y = s->alt_min;
        mnv_bank_steer((Actor *)p, 1, &e->to_point, y - ((Actor *)p)->m.pos.vy, s->climb_max, s->pitch_rate, lo, sp, hi);
        if (e->to_point.dist < 0x1770) {
            ((Actor *)p)->m.rot_rate.pitch = 0;
            ((Actor *)p)->m.rot_rate.roll = 0;
            ST(i) = 5;
        }
        break;
    case 5:
        if (mnv_level_attitude((intptr_t)p, s->pitch_rate, s->roll_rate)) {
            SETSTI(0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Bombing run for v frames: every fourth frame an explosion and smoke at
   or just above the ground at a random point behind the actor (its position less 16
   frames of velocity); returns 1 once the count is out. */
int ai_carpet_bomb(char *arg, int v)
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
        /* PERFRAME(timer): the bombing run lasts v steps. */
        AP->step_timer = v;
        AP->st[i] = 1;
        break;
    case 1:
        if (AP->step_timer != 0) {
        /* PERFRAME(every): a bomb's explosion on every 4th step (a larger
           one every 16th), placed and sized with rand, each actor on its
           own steps. */
        if (((AP->tgt + sys_frame_count) & 3) == 0) {
            pos[0] = AP->m.pos.vx - (AP->m.vel.vx << 4);
            pos[2] = AP->m.pos.vz - (AP->m.vel.vz << 4);
            pos[0] += ((rand() / 10) % 6000 / 2 - 1500) << 11;
            pos[2] += ((rand() / 10) % 6000 / 2 - 1500) << 11;
            pos[1] = map_ground_height(pos);
            pos[1] -= ((rand() / 109) % 300) << 11;
            if (((AP->tgt + sys_frame_count) & 0xF) == 0) {
                fx_spawn_explosion(pos, (rand() / 273) % 120 + 100, (rand() / 273) % 120 + 0x44, 0x20);
            } else {
                fx_spawn_explosion(pos, (rand() / 273) % 120 + 100, (rand() / 273) % 120 + 0x44, 2);
            }
            fx_spawn_smoke(pos, 0xFA, 0x10, 0x100);
        }
        AP->step_timer--;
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

/* Behaviour op 6 of ai_run_op (the ai_script_nodes table): fights the object
   mode: returns 1 at once when it is dead; otherwise runs the attack
   maneuvers of ai_attack_maneuvers for the time its ai_pilot_specs entry gives (+0x16
   or +0x18 by tgt_attack_role), updating the aim every 10 or 20 frames, and
   starts over when the time is out or the target in its TgtRecord
   dies. */
int ai_engage(void *arg, int idx, int mode)
{
    TgtRecord *a;
    AiPilotSpec *s5;
    int s2;
    int v;
    int flag;
    int t;

    a = tgt_records + AP->tgt;
    s5 = ai_pilot_specs + AP->weapon;
    v = AP->a[idx];
    s2 = a->target;

    switch (v) {
    case 0:
        flag = 2;
        if (s2 >= 0)
            tgt_clear_target((char *)arg);
        if (tgt_alive(mode) == 0)
            return 1;
        if (mode == 0) {
            t = tgt_attacker_rank((char *)arg);
            if (t)
                flag = (t != 1);
        } else {
            flag = tgt_attack_role(arg, mode);
        }
        tgt_set_target((char *)arg, mode);
        if (flag == 0) {
            /* PERFRAME(timer): the state's time from the pilot's
               attack_time or support_time, in steps. */
            AP->state_timer = s5->attack_time;
            ai_set_state(arg, idx, 1);
        } else {
            AP->state_timer = s5->support_time;
            ai_set_state(arg, idx, 2);
        }
        break;
    case 1:
        flag = ai_fire_gun((char *)arg);
        /* PERFRAME(every): a missile is tried when the gun did not fire,
           and on every 16th step of the mode's count. */
        if (flag == 0 || (sys_frame_count & 0xF) == 0)
            flag = ai_fire_missile(arg, 1);
        if (flag != 0) {
            if (AP->missiles_left != 0)
                AP->missiles_left -= 1;
        }
        ai_attack_maneuvers((char *)arg, idx + 1, s2);
        /* PERFRAME(every): the target is looked at again on every 10th step
           of the state's time (every 20th when supporting, below). */
        if (AP->state_timer % 10 == 0)
            tgt_update((char *)arg, 10, 1);
        if (AP->state_timer != 0) {
            if (tgt_alive(s2) != 0) {
                if (s2 != 0)
                    return 0;
                if (tgt_attacker_rank((char *)arg) == 1)
                    return 0;
            }
        }
        ai_set_state(arg, idx, 0);
        break;
    case 2:
        ai_attack_maneuvers((char *)arg, idx + 1, s2);
        ai_fire_gun((char *)arg);
        if (AP->state_timer % 20 == 0)
            tgt_update((char *)arg, 20, 1);
        if (AP->state_timer != 0) {
            if (tgt_alive(s2) != 0) {
                if (tgt_target_unclaimed((char *)arg) == 0) {
                    if (s2 != 0)
                        return 0;
                    if (tgt_attacker_rank((char *)arg) != 1)
                        return 0;
                }
            }
        }
        ai_set_state(arg, idx, 0);
        break;
    case 3:
        return 1;
    default:
        break;
    }
    return 0;
}

/* Approaches the object obj_table[j] with ai_approach_point, aiming 10000
   above it or, without flag, at a height offset that grows with the distance
   in p's tgt_records record; returns 1 in state 1. No caller. */
int ai_approach_obj(Actor *p, int n, int j, int flag)
{
    VECTOR v;
    TgtRecord *e;
    int d;
    unsigned int y;

    e = tgt_records + p->tgt;
    v = *(VECTOR *)&obj_table[j]->m.pos;
    switch (p->a[n]) {
    case 0:
        d = -10000;
        if (flag == 0) {
            y = e->to_tgt.dist;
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
        if (ai_approach_point((char *)p, (intptr_t)&v)) {
            ai_set_state((Actor *)p, n, 1);
            return 0;
        }
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

/* One attack pass on the object obj_table[a2]: approaches it with
   ai_approach_point at a height offset that grows with the distance, then
   flies level for 90 frames once past it; returns 1. Updates the aim every
   12 frames. */
int ai_attack_pass(Actor *p, int a1, int a2)
{
    TgtRecord *q2;

    /* PERFRAME(every): the pass is aimed again on every 12th step, each
       actor on its own. */
    if ((((Actor *)p)->tgt + sys_frame_count) % 12 == 0) {
        tgt_update((char *)p, 0xC, 0);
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
        TgtRecord *q;

        next = a1 + 1;
        bs = (int *)obj_table[a2];
        idx = ((Actor *)p)->tgt;
        *(VECTOR *)tmp = *(VECTOR *)((char *)bs + 0x24);

        q = tgt_records + idx;
        n = p->a[next];
        switch (n) {
        case 0:
            v = q->to_tgt.dist;
            if ((unsigned)v >= 0x67E9) {
                a2v = 0x67E8;
            } else {
                a2v = -3000;
                a2v *= (v << 12) / 13600;
                a2v >>= 12;
                a2v -= 3000;
            }
            tmp[1] += a2v;
            if (ai_approach_point((char *)p, (intptr_t)tmp) != 0) {
                ai_set_state(p, next, 1);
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
            ai_set_state(p, a1, 1);
        }
        break;
    }
    case 1:
        mnv_level(p, 0x5A);
        q2 = tgt_records + ((Actor *)p)->tgt;
        if (q2->to_tgt.dist < 0) {
            ai_set_state(p, a1, 0);
            return 1;
        }
        break;
    }
    return 0;
}

/* Behaviour op 7 of ai_run_op: returns 1 at once when the object arg
   is dead; otherwise attacks it with repeated ai_attack_pass runs, then
   returns to the height band and returns 1, or -1 when the object in word
   1 of its tgt_records record still lives. */
int ai_attack_obj(Actor *p, int n, int arg)
{
    int idx;
    TgtRecord *base;
    int nv;
    int v;
    int t;

    idx = ((Actor *)p)->tgt;
    base = tgt_records + idx;
    nv = p->a[n];
    v = base->target;

    switch (nv) {
    case 0:
        if (v >= 0)
            tgt_clear_target((char *)p);
        if (tgt_alive(arg) == 0)
            return 1;
        t = tgt_attack_role(p, arg);
        tgt_set_target((char *)p, arg);
        tgt_update((char *)p, 10, 0);
        if (t == 0) {
            ai_set_state(p, n, 1);
            return 0;
        } else {
            ai_set_state(p, n, 2);
            return 0;
        }
    case 1:
        if (ai_fire_missile((Actor *)p, 0)) {
            int x = ((Actor *)p)->missiles_left;
            if (x != 0)
                ((Actor *)p)->missiles_left = x - 1;
        }
        if (tgt_alive(v) == 0)
            ai_set_state(p, n, 0);
        if (ai_attack_pass(p, n + 1, arg) != 0) {
            ai_set_state(p, n, 3);
            return 0;
        }
        break;
    case 2:
        if (ai_attack_pass(p, n + 1, arg) == 0) {
            if (tgt_alive(v) != 0) {
                if (tgt_target_unclaimed((char *)p) == 0)
                    break;
            }
        }
        ai_set_state(p, n, 0);
        return 0;
    case 3:
        if (mnv_keep_alt_band((char *)p) == 0)
            break;
        if (tgt_alive(v) != 0)
            return -1;
        return 1;
    }
    return 0;
}

/* Behaviour op 8: approaches the point v with ai_approach_point, then makes
   a 300-frame ai_carpet_bomb run; returns 1 after. */
int ai_bomb_point(char *p, int i, intptr_t v) {
    switch (((Actor *)p)->a[i]) {
    case 0:
        if (ai_approach_point(p, v)) {
            ai_set_state((Actor *)p, i, 1);
        }
        return 0;
    case 1:
        if (ai_carpet_bomb(p, 0x12C)) {
            ai_set_state((Actor *)p, i, 2);
        }
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

/* Follows the object obj_table[a]: steers on it with mnv_bank_steer at its
   height and speed (+0x54), speeding up or slowing with the distance, and
   once past it aims 4500 ahead of it along its heading. k is read before it
   is set, as in the binary, where it is the caller's s3: a byte, an index or
   a pointer (negative as an int), each under 0x8000 as 0 is, a host's. */
int ai_follow_obj(Actor *p, int a)
{
    int n = a;
    int i = 0;
    int *t = (int *)obj_table[n];
    AiAcSpec *r = ai_ac_specs + p->spec;
    TgtRecord *e = tgt_records + p->tgt;
    int k UNSET_INIT(0);
    unsigned lim;
    int dd, v;
    int dx, dy[2];
    int pos[4];
    Bearing out;

    /* PERFRAME(every): the place to hold is worked out on every 4th step,
       each actor on its own. */
    if (p->st[0] == 0 || (p->st[0] == 1 && ((sys_frame_count + p->tgt) & 3) == 0)) {
        vec_bearing_noroll((Motion *)(t + 9), (VECTOR *)&p->m.pos.vx, &e->to_tgt);
        if (e->to_tgt.dist < 0xBB8 && abs(e->to_tgt.pitch) < 0x7D && abs(e->to_tgt.yaw) < 0x7D) {
            e->to_tgt.pitch = 0;
            e->to_tgt.yaw = 0;
        } else {
            e->to_tgt.pitch = -e->to_tgt.pitch;
            e->to_tgt.yaw = -e->to_tgt.yaw;
        }
        e->to_tgt.roll = 0;
        dx = ((Actor *)t)->m.rot.pitch - p->m.rot.pitch;
        dy[0] = ((Actor *)t)->m.rot.yaw - p->m.rot.yaw;
        if (dy[0] < -0x800)
            dy[0] += 0x1000;
        else if (dy[0] >= 0x800)
            dy[0] -= 0x1000;
        {
            int x = e->to_tgt.pitch + dx;
            int y = e->to_tgt.yaw + dy[0];
            e->to_tgt.pitch = x;
            e->to_tgt.yaw = y;
        }
        if (e->to_tgt.yaw < -0x800)
            e->to_tgt.yaw += 0x1000;
        else if (e->to_tgt.yaw >= 0x800)
            e->to_tgt.yaw -= 0x1000;
        if (e->to_tgt.pitch < -0x400)
            e->to_tgt.pitch = -0x400;
        else if (e->to_tgt.pitch >= 0x400)
            e->to_tgt.pitch = 0x3FF;
        if (abs(e->to_tgt.yaw) < 0x16)
            e->to_tgt.yaw = 0;
        if (n == 0) {
            int c = p->plr_dist;
            if (k > 0x8000)
                k = 0x400;
            else
                k = c * 942 / 0x8000 + 0x52;
            p->accel = (unsigned)(r->accel * k) >> 12;
        }
    }

    switch (p->st[i]) {
    case 0: {
        do { v = i + 1; } while (0); /* FAKE(block): doubles the weight of i, set once to 0 so its life counts double; without both blocks i and n swap s5/s6 */
        for (; v < 4; v++)
            p->st[v] = 0;
        p->c8A = 9;
        p->accel = (unsigned)r->accel >> 1;
        p->st[i] = 1;
        break;
    }
    case 1:
        lim = ((Actor *)t)->m.pos.vy;
        if (r->alt_max < lim)
            lim = r->alt_max;
        if (lim < r->alt_min)
            lim = r->alt_min;
        p->speed_scale_fx = 0x1000;
        p->set_speed = t[0x54 / 4];
        dd = lim - p->m.pos.vy;
        v = e->to_tgt.dist;
        if (v < 0x44C) {
            v = (0x640 - v) / 40;
            p->speed_scale_fx = ((v + 100) << 12) / 100;
        } else if (v > 0x640) {
            if (v > 0x1F40)
                v = 0x1F40;
            v = 0x32 - (0x2580 - v) / 160;
            p->speed_scale_fx = ((100 - v) << 12) / 100;
        }
        {
        unsigned s = p->set_speed * p->speed_scale_fx >> 12;
        if (s < r->spd_min) {
            p->speed_scale_fx = 0x1000;
            p->set_speed = r->spd_min;
        } else if (r->spd_max < s) {
            p->speed_scale_fx = 0x1000;
            p->set_speed = r->spd_max;
        }
        }
        mnv_bank_steer(p, 1, &e->to_tgt, dd, r->climb_max, r->pitch_rate, r->yaw_rate, r->bank_max, r->roll_rate);
        if (e->to_tgt.dist >= 0)
            return 0;
        vec_bearing_noroll((Motion *)&p->m.pos.vx, (VECTOR *)(t + 9), &e->to_tgt);
        p->accel = (unsigned)r->accel >> 2;
        p->st[i] = 2;
        break;
    case 2:
        lim = ((Actor *)t)->m.pos.vy - 0x4B000;
        if (r->alt_max < lim)
            lim = r->alt_max;
        if (lim < r->alt_min)
            lim = r->alt_min;
        p->set_speed = t[0x54 / 4];
        dd = lim - p->m.pos.vy;
        v = abs(e->to_tgt.dist);
        if (v > 0x8000)
            v = 0x8000;
        p->speed_scale_fx = (v << 12) / 0x8000 + 0x10CD;
        {
        unsigned s = p->set_speed * p->speed_scale_fx >> 12;
        if (s < r->spd_min) {
            p->speed_scale_fx = 0x1000;
            p->set_speed = r->spd_min;
        } else if (r->spd_max < s) {
            p->speed_scale_fx = 0x1000;
            p->set_speed = r->spd_max;
        }
        }
        mnv_bank_steer(p, 1, &e->to_tgt, dd, r->climb_max, r->pitch_rate, r->yaw_rate, r->bank_max, r->roll_rate);
        /* PERFRAME(every): skipped on three steps in four. */
        if ((sys_frame_count + p->tgt) & 3)
            return 0;
        {
            int ang = ((Actor *)t)->m.rot.yaw;
            pos[0] = ((Actor *)t)->m.pos.vx + ((rsin(ang) * 4500 >> 12) << 11);
            pos[1] = ((Actor *)t)->m.pos.vy;
            pos[2] = ((Actor *)t)->m.pos.vz + ((rcos(ang) * 4500 >> 12) << 11);
        }
        vec_bearing_noroll((Motion *)&p->m.pos.vx, (VECTOR *)pos, &e->to_tgt);
        if (e->to_tgt.dist >= 0)
            return 0;
        vec_bearing_noroll((Motion *)(t + 9), (VECTOR *)&p->m.pos.vx, &out);
        if (out.dist > 0)
            do { p->st[i] = 0; } while (0); /* FAKE(block): as above, weight for i */
        break;
    default:
        return 0;
    }
    return 0;
}

/* Behaviour op 3: escorts the object s2 with ai_follow_obj; every 32
   frames, when the pursuer in s2's tgt_records record
   (tgt_player_attackers[0] for s2 0) lives and is within 0x9C3F of s2, attacks it with
   ai_engage until that is done or it is more than 0xEA60 away. State 2 (s2
   is gone) returns -1. */
int ai_escort(Actor *s0, int s4, int s2)
{
    int s1;
    int s3;

    if (s2 != 0) {
        TgtRecord *r = tgt_records;
        r += s2;
        s1 = r->pursuer;
    } else
        s1 = tgt_player_attackers[0];

    if (s1 < 0) {
        TgtRecord *b = tgt_records;
        TgtRecord *e = b + s0->tgt;
        int v = e->pursuer;
        if (v >= 0) {
            e = b + v;
            if (e->to_tgt.dist < 0x6D60)
                s1 = v;
        }
    }

    /* PERFRAME(every): the escort looks for threats on one step in 32 of
       the mode's count (here and twice below), each actor on its own. */
    if (s0->a[s4] != 2 && ((sys_frame_count + s0->tgt) & 0x1F) == 0 &&
        tgt_alive(s2) == 0)
        ai_set_state((Actor *)s0, s4, 2);

    switch (s0->a[s4]) {
    case 0:
        ai_follow_obj((Actor *)s0, s2);
        if (s1 < 0)
            return 0;
        if (((sys_frame_count + s0->tgt) & 0x1F) != 0)
            return 0;
        {
            int *p = (int *)obj_table[s1];
            TgtRecord *q = tgt_records + s1;
            if ((*p & 1) == 0)
                return 0;
            if (q->to_tgt.dist <= 0)
                return 0;
        }
        if (vec_distance((int *)((char *)obj_table[s2] + 0x24),
                          (int *)((char *)obj_table[s1] + 0x24)) > 0x9C3F)
            return 0;
        s0->engage_target = s1;
        ai_set_state((Actor *)s0, s4, 1);
        break;
    case 1:
        s3 = ai_engage(s0, s4 + 1, s0->engage_target);
        if (s1 >= 0)
            if (((sys_frame_count + s0->tgt) & 0x1F) == 0)
                if (vec_distance((int *)((char *)obj_table[s2] + 0x24),
                                  (int *)((char *)obj_table[s0->engage_target] + 0x24)) > 0xEA60)
                    s3 = 1;
        if (s3 != 0) {
            TgtRecord *q = tgt_records + s0->tgt;
            if (q->target >= 0)
                tgt_clear_target((char *)s0);
            ai_set_state((Actor *)s0, s4, 0);
        }
        break;
    case 2:
        return -1;
    }
    return 0;
}

/* Behaviour op 2: loiters at the point src with ai_loiter_at and every 90
   frames looks for a target within 0xEA60 of it, then attacks that with
   ai_engage until it is done or more than 0x186A0 from the point. */
int ai_guard_point(Actor *p, int i, int *src)
{
    char work[0x178];
    int ret;
    int status;
    int val;
    int found;
    int idx;
    TgtRecord *q;

    switch (p->a[i])
    {
    case 0:
        *(unsigned char *)((char *)p + 0x8A) = 1;
        ((Actor *)p)->speed_scale_fx = 0x1000;
        /* PERFRAME(timer): 0x5A steps (3 s) per state. */
        ((Actor *)p)->state_timer = 0x5A;
        ai_set_state(p, i, 1);
        break;

    case 1:
        ai_loiter_at((char *)p, (intptr_t)src);

        if (((Actor *)p)->state_timer != 0)
            return 0;

        ((Actor *)p)->state_timer = 0x5A;

        *(Copy24 *)work = *(Copy24 *)p;
        ((Actor *)work)->m.pos = *(VECTOR *)src;

        if (((Actor *)p)->flags & 0x10000)
        {
            ret = tgt_find_nearest(work, 0xEA60, 1, 0x40000);
        }
        else if (tgt_attacker_rank((char *)p) != 0)
        {
            ret = 0;
        }
        else
        {
            ret = tgt_find_nearest(work, 0xEA60, 1, 0x40000);
            tgt_attack_role(p, ret);
        }

        if (ret < 0 || (((Actor *)p)->flags & 0x40000))
            status = 2;
        else
            status = tgt_attack_role(p, ret);

        if (!(((Actor *)p)->flags & 0x10000) && ((Actor *)p)->flags2 < 0)
            status = 2;

        if (status == 2)
            val = -1;
        else
            val = ret;

        if (val >= 0)
        {
            ((Actor *)p)->engage_target = val;
            ai_set_state(p, i, 2);
        }
        break;

    case 2:
        found = ai_engage(p, i + 1, ((Actor *)p)->engage_target);

        /* PERFRAME(every): one step in 32, each actor on its own. */
        if (((sys_frame_count + ((Actor *)p)->tgt) & 0x1F) == 0)
        {
            if (vec_distance(src,
                    (int *)((char *)obj_table[((Actor *)p)->engage_target] + 0x24)) > 0x186A0)
                found = 1;
        }

        if (found == 0)
            return 0;

        idx = ((Actor *)p)->tgt;
        q = tgt_records + idx;
        if (q->target >= 0)
            tgt_clear_target((char *)p);

        ai_set_state(p, i, 0);
        break;
    }

    return 0;
}

/* Behaviour op 15: loiters at the point v with ai_loiter_at; the caller ends
   it by time. */
int ai_loiter(char *p, int i, intptr_t v) {
    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->c8A = 1;
        ((Actor *)p)->speed_scale_fx = 0x1000;
        ai_set_state((Actor *)p, i, 1);
        break;
    case 1:
        ai_loiter_at(p, v);
        break;
    }
    return 0;
}

/* Behaviour op 4: flies to the point v with ai_track_point; returns 1 once
   there. */
int ai_goto_point(char *p, int i, intptr_t v) {
    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->speed_scale_fx = 0x1000;
        ai_set_state((Actor *)p, i, 1);
        return 0;
    case 1:
        if (ai_track_point(p, v)) {
            ai_set_state((Actor *)p, i, 2);
        }
        return 0;
    case 2:
        return 1;
    }
    return 0;
}

/* Behaviour op 5: flies to the point arg with ai_approach_point, then flies
   level for 30 frames; returns 1 from then on. */
int ai_goto_point_level(char *p, int i, intptr_t arg) {
    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->speed_scale_fx = 0x1000;
        ai_set_state((Actor *)p, i, 1);
        return 0;
    case 1:
        if (ai_approach_point(p, arg)) {
            ai_set_state((Actor *)p, i, 2);
            return 0;
        }
        return 0;
    case 2:
        if (mnv_level((Actor *)p, 0x1E)) {
            ai_set_state((Actor *)p, i, 3);
        }
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

/* Turns in yaw only (mnv_yaw_by at rate arg3) toward the point q at the
   actor's own height, holding the speed at +0x54 at arg2, re-aiming every 16
   frames until within 1000; then returns 1. */
int ai_head_to_step(Actor *p, int *q, int arg2, int arg3) {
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
        v[1] = p->m.pos.vy;
        v[2] = q[2];
        p->goal.roll = vec_local_angles(&p->m.rot.pitch, &p->m.pos.vx, v, out);
        if ((p->goal.yaw = out[1]) != 0) {
            p->st[i] = 2;
        } else {
            p->st[i] = 3;
        }
        break;
    case 2:
        if (mnv_yaw_by(p, 1, arg3) != 0) {
            p->st[i] = 3;
        }
        break;
    case 3:
        /* PERFRAME(every): the heading to the point is worked out on one
           step in 16, each actor on its own. */
        if (((p->tgt + sys_frame_count) & 0xF) == 0) {
            if (p->goal.roll < 1000) {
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
    p->m.speed = arg2;
    return 0;
}

/* Behaviour ops 13 and 17 (which set or clear bit 2 of +0xA0): runs
   ai_head_to_step. A wrapper that adds nothing but a frame. The compiler of
   this era does not turn the tail call into a jump, so it saves $ra, calls,
   and restores. Its four arguments reach ai_head_to_step untouched, in the
   same registers, and ai_run_op uses the result it passes back. */
int ai_head_to(Actor *p, int *q, int arg2, int arg3) {
    return ai_head_to_step(p, q, arg2, arg3);
}

/* Named for the motion: descends while turning, noses up near the ground and drops out of the object table; what it shows on screen is not pinned. */
/* Steps the three-state machine kept in the shorts at 0xE4: state 0 clears the other three and enters 1; state 1 advances and wraps the angle at 0x38, then either raises the height at 0x28 or counts up to enter 2; state 2 resets and clears flag 0x100 (returns 1). */
int ai_sink_step(intptr_t pad) {
    Actor *p = (Actor *)pad;
    int i = 0;
    int k, x, y;
    switch (p->st[0]) {
    case 0:
        for (k = 1; k < 4; k++) p->st[k] = 0;
        p->st[i] = 1;
        return 0;
    case 1:
        /* PERFRAME(step): the sinking actor turns 2 angle units a step,
           sinks 0x1000 a step, and near the ground tips 0xB a step. */
        x = p->m.rot.yaw;
        y = x + 2;
        p->m.rot.yaw = y;
        if (y < -0x800) {
            p->m.rot.yaw = y + 0x1000;
        } else if (y >= 0x800) {
            p->m.rot.yaw = y - 0x1000;
        }
        if (map_ground_height(&p->m.pos.vx) - 0xF000 < p->m.pos.vy) {
            p->m.rot.pitch += 0xB;
            if (p->m.rot.pitch >= 0x400) {
                p->st[i] = 2;
            }
            return 0;
        }
        p->m.pos.vy = p->m.pos.vy + 0x1000;
        return 0;
    case 2:
        p->st[0] = 0;
        p->flags &= ~0x100;
        return 1;
    }
    return 0;
}

/* Behaviour op 14 of ai_run_op. */
/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches ai_sink_step untouched, in the same register. */
int ai_sink(Actor *p) {
    return ai_sink_step((intptr_t)p);
}

/* Takeoff with preset arg1 of the three tables (rotation rate, climb rate,
   acceleration) passed to mnv_takeoff: from a standstill it speeds up,
   rotates nose up and climbs to 0xBB8000; returns 1 when airborne. No
   caller: ai_takeoff has the same code through try_set. */
int ai_takeoff_preset(void *arg0, int arg1)
{
    int a[3] = { 3, 2, 5 };
    int b[3] = { 2, 1, 4 };
    int c[3] = { 0x146, 0xCE, 0x400 };


    ((Actor *)arg0)->flags2 |= 1;

    if (mnv_takeoff(arg0, 1, a[arg1], b[arg1], c[arg1]) != 0) {
        ((Actor *)arg0)->flags2 &= ~1;
        return 1;
    }
    return 0;
}

/* Sets bit 0 of the word at 0xA0, tries mnv_takeoff with entry i of three
   constant triples, and clears the bit again when it succeeds. */
static inline int try_set(void *arg0, int i)
{
    int a[3] = { 3, 2, 5 };
    int b[3] = { 2, 1, 4 };
    int c[3] = { 0x146, 0xCE, 0x400 };

    ((Actor *)arg0)->flags2 |= 1;
    if (mnv_takeoff(arg0, 1, a[i], b[i], c[i]) != 0) {
        ((Actor *)arg0)->flags2 &= ~1;
        return 1;
    }
    return 0;
}

/* Behaviour ops 9 (arg1 0) and 10 (arg1 2): takeoff as ai_takeoff_preset
   with preset arg1, or for 0 preset 0 for class 1 actors (c8B) and 1 for the
   others. */
int ai_takeoff(void *arg0, int arg1)
{
    if (arg1 == 0) {
        if (((Actor *)arg0)->ai_kind == 1) {
            return try_set(arg0, 0);
        }
        return try_set(arg0, 1);
    }
    return try_set(arg0, arg1);
}

/* Vertical lift-off: stops the actor, turns it toward the target found by
   tgt_find_nearest (or the player) and raises it by 0x5DC000 with
   mnv_rise_turn, keeping bit 0 of +0xA0 set while it runs; returns 1 when
   done. */
int ai_lift_off_step(intptr_t pad)
{
    char *s = (char *)pad;
    int j = 0;
    short buf[2];
    int i;

    switch (((Actor *)s)->st[0]) {
    case 0:
        ((Actor *)s)->flags2 |= 1;
        for (i = 1; i < 4; i++)
            ((Actor *)s)->st[i] = 0;
        ((Actor *)s)->c8A = 9;
        /* PERFRAME(step): speeds gained per step (ai_step_speed): 0x800
           here, 0x140 while a VTOL turns, 0x400 for a vertical launch. */
        ((Actor *)s)->accel = 0x800;
        ((Actor *)s)->m.vel.vx = 0;
        ((Actor *)s)->m.vel.vy = 0;
        ((Actor *)s)->m.vel.vz = 0;
        ((Actor *)s)->m.speed = 0;
        ((Actor *)s)->base_speed = 0;
        ((Actor *)s)->set_speed = 0;
        if (((Actor *)s)->flags & 0x10000) {
            i = tgt_find_nearest(s, 0x8000, 1, 0x40000);
        } else {
            if (tgt_attacker_rank(s)) {
                i = 0;
            } else {
                i = tgt_find_nearest(s, 0x8000, 1, 0);
            }
        }
        if (i < 0)
            i = 0;
        vec_local_angles((int *)(s + 0x34), (int *)(s + 0x24), (int *)((char *)obj_table[i] + 0x24), buf);
        ((Actor *)s)->goal.yaw = buf[1];
        ((Actor *)s)->goal_dy = 0xFFA24000;
        ((Actor *)s)->st[j] = 1;
        break;
    case 1:
        if (mnv_rise_turn((Actor *)pad, 1, 0xE, 0x2000) == 0)
            break;
        ((Actor *)s)->st[0] = 2;
        break;
    case 2:
        ((Actor *)s)->st[0] = 0;
        ((Actor *)s)->flags2 &= -2;
        return 1;
    }
    return 0;
}

/* Behaviour op 11: runs ai_lift_off_step. A wrapper that adds nothing but a
   frame. The compiler of this era does not turn the tail call into a jump,
   so it saves $ra, calls, and restores. Its argument reaches
   ai_lift_off_step untouched, in the same register. */
int ai_lift_off(Actor *p) {
    return ai_lift_off_step((intptr_t)p);
}

/* Vertical takeoff: from a standstill rises by 0x5DC000 with exhaust at two
   points every other frame, turns toward the target found by tgt_find_nearest
   (or the player), then accelerates and once the speed at +0x54 passes
   0xEFFF becomes a class 1 actor (c8B = 1); returns 1 then. */
int ai_vtol_takeoff_step(intptr_t arg)
{
    int i = 0;
    int r;
    int *pv;
    short res[4];

    switch (AP->st[0]) {
    case 0:
        AP->flags2 |= 1;
        for (r = 1; r < 4; r++)
            AP->st[r] = 0;
        AP->c8A = 9;
        AP->accel = 0x800;
        AP->goal_dy = 0xFFA24000;
        AP->m.vel.vx = 0;
        AP->m.vel.vy = 0;
        AP->m.vel.vz = 0;
        AP->m.speed = 0;
        AP->base_speed = 0;
        AP->set_speed = 0;
        AP->goal.yaw = 0;
        AP->st[i] = 1;
        break;
    case 1:
        /* PERFRAME(every): two puffs under the VTOL on every other step. */
        if (((AP->tgt + sys_frame_count) & 1) == 0) {
            V16 m0 = { { -0xF000, 0x14000, 0, 0 } };
            V16 m1 = { { 0xF000, 0x14000, 0, 0 } };
            V16 m2 = { { 0, 0, 0, 0 } };
            int d[26];

            pv = &AP->m.pos.vx;
            obj_place_relative(pv, m0.w, m2.w, d);
            fx_spawn_smoke(d, 0x10, 0x30, 1);
            obj_place_relative(pv, m1.w, m2.w, d);
            fx_spawn_smoke(d, 0x10, 0x30, 1);
        }
        if (mnv_rise_turn((Actor *)arg, 1, 0xE, 0x4000) == 0)
            return 0;
        if (AP->flags & 0x10000)
            r = tgt_find_nearest((void *)arg, 0x8000, 1, 0x40000);
        else
            r = tgt_attacker_rank((char *)arg) ? 0 : tgt_find_nearest((void *)arg, 0x8000, 1, 0);
        if (r < 0)
            r = 0;
        vec_local_angles(&AP->m.rot.pitch, &AP->m.pos.vx, &obj_table[r]->m.pos.vx, res);
        AP->goal.yaw = res[1];
        AP->st[i] = 2;
        break;
    case 2:
        if (mnv_yaw_by(AP, 1, 9)) {
            AP->c8A = 1;
            AP->accel = 0x140;
            AP->set_speed = 0;
            AP->st[i] = 3;
        }
        break;
    case 3:
        if (AP->m.speed > 0xEFFF) {
            AP->accel = 0x800;
            AP->ai_kind = 1;
            AP->st[0] = 0;
            AP->flags2 &= ~1;
            return 1;
        }
        break;
    }
    return 0;
}

/* Behaviour op 12: runs ai_vtol_takeoff_step. A wrapper that adds nothing
   but a frame. The compiler of this era does not turn the tail call into a
   jump, so it saves $ra, calls, and restores. Its argument reaches
   ai_vtol_takeoff_step untouched, in the same register. */
int ai_vtol_takeoff(Actor *p) {
    return ai_vtol_takeoff_step((intptr_t)p);
}

/* Behaviour op 1: one mnv_bank_turn with the arguments a to e, then 60
   frames of mnv_level; keeps bit 0 of +0xA0 set until it returns 1. */
int ai_turn_and_level(Actor *p, int i, int a, int b, int c, int d, int e) {
    switch (p->a[i]) {
    case 0:
        p->speed_scale_fx = 0x1000;
        p->c8A = 1;
        p->flags2 |= 1;
        ai_set_state((Actor *)p, i, 1);
        return 0;
    case 1:
        if (mnv_bank_turn(p, a, b, c, d, e)) {
            ai_set_state((Actor *)p, i, 2);
            return 0;
        }
        return 0;
    case 2:
        if (mnv_level(p, 0x3C)) {
            p->flags2 &= ~1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Vertical launch: sets bit 1 of word 0x58 of game_state, points the actor
   straight up (pitch 0x3FF) on the player's heading at speed 0x14000, then
   pitches it down to level with exhaust every other frame; returns 1 when
   level. */
int ai_vertical_launch_step(int *p)
{
    int unused[2]; /* FAKE(pad): frame size */
    Actor *a;
    int k;
    int i;
    int t;

    a = (Actor *)p;
    k = 0;
    switch (a->st[0]) {
    case 0:
        game_state->events |= 2;
        a->flags2 |= 1;
        for (i = 1; i < 4; i++)
            a->st[i] = 0;
        a->c8A = 9;
        a->m.rot_rate.pitch = 0;
        a->m.vel.vx = 0;
        a->m.vel.vy = 0;
        a->m.vel.vz = 0;
        a->m.speed = 0;
        a->base_speed = 0;
        a->accel = 0x400;
        a->set_speed = 0x14000;
        t = obj_table[0]->m.rot.yaw;
        a->m.rot.roll = 0;
        a->m.rot.pitch = 0x3FF;
        a->m.rot.yaw = t;
        a->m.path = a->m.rot;
        obj_velocity_from_angles(&a->m.pos.vx);
        a->goal.pitch = 0;
        a->goal.yaw = 0;
        a->goal.roll = 0;
        a->st[k] = 1;
        break;
    case 1:
        /* PERFRAME(every): a puff behind the launch on every other step. */
        if (!((a->tgt + sys_frame_count) & 1)) {
            V16 va = { { 0, 0, -0xC8000, 0 } };
            V16 vb = { { 0, 0, 0, 0 } };
            char buf[0x68];
            int *b;
            b = (int *)buf;
            obj_place_relative(&a->m.pos.vx, (int *)&va, (int *)&vb, b);
            fx_spawn_smoke(b, 0x40, 0x18, 0x201);
        }
        if (mnv_level_pitch((Actor *)a, 0xC) != 0)
            a->st[0] = 2;
        break;
    case 2:
        a->accel = 0x800;
        a->c8A = 1;
        a->st[0] = 0;
        a->flags2 &= ~1;
        return 1;
    }
    return 0;
}

/* Behaviour op 18: ai_vertical_launch_step, clearing flag 0x100000 when it
   is done. */
int ai_vertical_launch(int *p) {
    int *s;
    s = p;
    if (ai_vertical_launch_step(p)) {
        *s = *s & 0xFFEFFFFF;
        return 1;
    }
    return 0;
}

/* Maneuver op 12: levels the wings, takes the target index from its
   tgt_records record into +0x20, flies on for arg1 frames and then launches a
   missile at it with wpn_spawn_missile (the wpn_missiles table, as the player's
   missiles in plr_flight.c); returns 1. */
int mnv_fire_missile(Actor *act, int arg1)
{
    char *s0 = (char *)act;
    TgtRecord *p;
    AiAcSpec *q;
    Motion local;
    int ret = 0;
    int i;
    int j;
    int ang, norm, y, c;

    p = tgt_records + ((Actor *)s0)->tgt;
    q = ai_ac_specs + ((Actor *)s0)->spec;
    i = 0;

    switch (((Actor *)s0)->st[0]) {
    case 0:
    {
        for (j = 1; j < 4; j++)
            ((Actor *)s0)->st[j] = 0;
        ((Actor *)s0)->m.rot_rate.pitch = 0;
        ((Actor *)s0)->m.rot_rate.roll = 0;
        ((Actor *)s0)->target = p->pursuer;
        /* PERFRAME(timer): step_timer: arg1 steps, counted down below. */
        ((Actor *)s0)->step_timer = arg1;
        ((Actor *)s0)->st[i] = 1;
        break;
    }
    case 1:
        if (mnv_level_roll((Actor *)s0, q->roll_rate)) {
            ((Actor *)s0)->m.rot_rate.pitch = 0;
            ((Actor *)s0)->st[0] = 2;
        }
        if ((unsigned int)((Actor *)s0)->m.pos.vy > q->alt_max ||
            (unsigned int)((Actor *)s0)->m.pos.vy < q->alt_min)
            mnv_level_pitch((Actor *)s0, q->pitch_rate);
        break;
    case 2:
        if ((unsigned int)((Actor *)s0)->m.pos.vy > q->alt_max ||
            (unsigned int)((Actor *)s0)->m.pos.vy < q->alt_min)
            mnv_level_pitch((Actor *)s0, q->pitch_rate);
        c = ((Actor *)s0)->step_timer;
        if (c <= 0) {
            ang = ((Actor *)s0)->m.rot.yaw;
            norm = ang + 0x800;
            local.rot.yaw = norm;
            if (norm < -0x800)
                local.rot.yaw = ang + 0x1800;
            else if (norm >= 0x800)
                local.rot.yaw = ang - 0x800;
            y = ((Actor *)s0)->m.rot.pitch;
            local.rot.roll = 0;
            local.rot.pitch = -y;
            local.path = local.rot;
            local.speed = 0x800;
            obj_velocity_from_angles(&local);
            wpn_spawn_missile(s0, &local, s0 + 0x24,
                          0x5000000 | *(unsigned char *)&((Actor *)s0)->target);
            ((Actor *)s0)->target = -1;
            ret = 1;
            ((Actor *)s0)->st[i] = 0;
        } else {
            ((Actor *)s0)->step_timer = c - 1;
        }
        break;
    default:
        break;
    }
    return ret;
}

/* Maneuver op 13: levels pitch and roll, then flies on for arg1 frames;
   every frame it runs the gun check ai_fire_mounted_gun from a constant
   offset. Returns 1 at the end. */
int mnv_level_fire(Actor *obj, int arg1)
{
    int ret = 0;
    int idx = 0;
    Tmp599 tmp = { 0, 0, -100, 0 };
    int i;
    AiAcSpec *rec;

    rec = ai_ac_specs + obj->spec;

    switch (obj->st[0]) {
    case 0:
        for (i = 1; i < 4; i++)
            obj->st[i] = 0;
        obj->m.rot_rate.pitch = 0;
        obj->m.rot_rate.roll = 0;
        obj->st[idx] = 1;
        break;
    case 1:
        if (mnv_level_attitude((intptr_t)obj, rec->pitch_rate, rec->roll_rate)) {
            /* PERFRAME(timer): the steps flown level before firing. */
            obj->step_timer = arg1;
            obj->st[0] = 2;
        }
        break;
    case 2:
        if (obj->step_timer < 1) {
            obj->st[0] = 0;
            ret = 1;
        } else {
            obj->step_timer = obj->step_timer - 1;
        }
        break;
    }
    ai_fire_mounted_gun((Actor *)obj, (V16 *)&tmp);
    return ret;
}
