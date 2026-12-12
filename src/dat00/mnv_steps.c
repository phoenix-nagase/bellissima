#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* |a - b|. */
#define ABSD(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

/* Steps the seven-state machine kept in the short at 0xE4 + index * 2:
   state 0 wraps and clamps the target at 0x13C; 1 eases the rate at 0x4C
   towards speed while 0x11C moves to the target; 2 and 4 ease 0x44 and move
   0x114 towards 0x134, setting 0x78; 3 counts 0x154 down and picks the
   target at 0x134; 5 steps 0x34..0x3C back to 0x68..0x70 by 8; 6 runs
   mnv_level_roll and mnv_level_pitch until both report done (returns 1).
   Every rate eases by 2 a step and some path rates alternate on even and odd
   steps (or one step in 4) of sys_frame_count, so the turn an aircraft makes
   in a step changes from step to step (up to about 22 angle units, measured
   in the Alphaville port). */
int mnv_loop_step(char *base, int index, int rate, int speed)
{
    switch (((Actor *)base)->st[index]) {
    case 0: {
        int t;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_roll = 0;
        t = ((Actor *)base)->goal.roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->goal.roll = t;
        if (t < -0x800)
            ((Actor *)base)->goal.roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->goal.roll = t - 0x1000;
        t = ((Actor *)base)->goal.roll;
        if (abs(t) > 0x400)
            ((Actor *)base)->goal.roll = (t >= 0) ? 0x400 : -0x400;
        ((Actor *)base)->st[index] = 1;
        break;
    }

    case 1: {
        int t, diff, d, k, a, b, ad;
        t = ((Actor *)base)->turned_roll;
        if (t != 0) {
            int at = abs(t);
            int sq = abs(((Actor *)base)->goal.roll);
            if (at > sq - speed * speed / 4)
                speed = 0;
        }
        if (((Actor *)base)->goal.roll < 0)
            speed = -speed;
        /* PERFRAME(step): as the mnv_ functions of ai_steer.c: a rate moves 2
           angle units a step toward the rate wanted, its angle by the rate
           a step, a turned_ word adds the rates up, and the slowing starts
           rate * rate / 4 before the angle asked for. The same in each step
           function of this file. */
        diff = ((Actor *)base)->m.rot_rate.roll - speed;
        ad = abs(diff);
        if (ad < 2)
            ((Actor *)base)->m.rot_rate.roll = speed;
        else if (diff < 0)
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll + 2;
        else
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll - 2;
        ((Actor *)base)->turned_roll += ((Actor *)base)->m.rot_rate.roll;
        ((Actor *)base)->flags2 |= 0x20000;
        a = ((Actor *)base)->goal.roll;
        b = ((Actor *)base)->turned_roll;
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
        mnv_level_pitch((Actor *)base, rate);
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (speed != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->m.path_rate.pitch = 0;
        ((Actor *)base)->m.path_rate.yaw = 0;
        ((Actor *)base)->m.path_rate.roll = 0;
        ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->st[index] = 2;
        break;
    }

    case 2: {
        int t, d, k, ad;
        t = ((Actor *)base)->turned_pitch;
        rate = 0x1A;
        if (t != 0)
            rate = abs(t) < abs(((Actor *)base)->goal.pitch) - 0xA9 ? 0x1A : 0;
        d = ((Actor *)base)->m.rot_rate.pitch - rate;
        ad = abs(d);
        if (ad < 2)
            ((Actor *)base)->m.rot_rate.pitch = rate;
        else if (d < 0)
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        else
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        ((Actor *)base)->flags2 |= 0x80000;
        /* PERFRAME(every): the path's pitch rate is set on even steps of
           the mode's count and zero on odd ones: half its rate, in whole
           numbers. */
        if (sys_frame_count & 1)
            k = 0;
        else
            k = 0x400 - abs(((Actor *)base)->m.rot.pitch);
        if (k >= 0x400)
            k = 0x3FF;
        if (((Actor *)base)->m.rot.pitch < -0x2E3)
            k = -k;
        ((Actor *)base)->m.path_rate.pitch = k >> 9;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            break;
        if (rate != 0)
            return 0;
        ((Actor *)base)->m.path_rate.pitch = 0;
        ((Actor *)base)->st[index] = 3;
        break;
    }

    case 3: {
        int t;
        ((Actor *)base)->flags2 |= 0x80000;
        /* PERFRAME(timer): hold_count: the steps the attitude is held. */
        if (--((Actor *)base)->hold_count > 0)
            break;
        t = ((Actor *)base)->m.rot.pitch;
        if (abs(t) >= 0x58E && t > 0)
            ((Actor *)base)->goal.pitch = 0x1000 - t;
        else
            ((Actor *)base)->goal.pitch = -t;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->st[index] = 4;
        break;
    }

    case 4: {
        int t, d, k, ad;
        t = ((Actor *)base)->turned_pitch;
        rate = 0x1A;
        if (t != 0)
            rate = abs(t) < abs(((Actor *)base)->goal.pitch) - 0xA9 ? 0x1A : 0;
        if (((Actor *)base)->goal.pitch < 0)
            rate = -rate;
        d = ((Actor *)base)->m.rot_rate.pitch - rate;
        ad = abs(d);
        if (ad < 2)
            ((Actor *)base)->m.rot_rate.pitch = rate;
        else if (d < 0)
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        else
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        ((Actor *)base)->flags2 |= 0x80000;
        /* PERFRAME(every): the path's pitch rate is set on one step in 4 of
           the mode's count. */
        if (sys_frame_count & 3)
            k = 0;
        else
            k = -abs(((Actor *)base)->m.rot.pitch);
        if (k < -0x3FF)
            k = -0x3FF;
        if (((Actor *)base)->m.rot.pitch < -0x2E3)
            k = -k;
        ((Actor *)base)->m.path_rate.pitch = k >> 9;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            break;
        if (rate != 0)
            return 0;
        ((Actor *)base)->st[index] = 5;
        ((Actor *)base)->m.path_rate.pitch = 0;
        break;
    }

    case 5: {
        int n;
        ((Actor *)base)->flags2 |= 0x80000;
        n = 0;
        if (ABSD(((Actor *)base)->m.rot.pitch, ((Actor *)base)->m.path.pitch) >= 9) {
            n++;
            ((Actor *)base)->m.rot.pitch = (((Actor *)base)->m.rot.pitch < ((Actor *)base)->m.path.pitch) ? ((Actor *)base)->m.rot.pitch + 8 : ((Actor *)base)->m.rot.pitch - 8;
        } else {
            ((Actor *)base)->m.rot.pitch = ((Actor *)base)->m.path.pitch;
        }
        if (ABSD(((Actor *)base)->m.rot.yaw, ((Actor *)base)->m.path.yaw) >= 9) {
            n++;
            ((Actor *)base)->m.rot.yaw = (((Actor *)base)->m.rot.yaw < ((Actor *)base)->m.path.yaw) ? ((Actor *)base)->m.rot.yaw + 8 : ((Actor *)base)->m.rot.yaw - 8;
        } else {
            ((Actor *)base)->m.rot.yaw = ((Actor *)base)->m.path.yaw;
        }
        if (ABSD(((Actor *)base)->m.rot.roll, ((Actor *)base)->m.path.roll) >= 9) {
            n++;
            ((Actor *)base)->m.rot.roll = (((Actor *)base)->m.rot.roll < ((Actor *)base)->m.path.roll) ? ((Actor *)base)->m.rot.roll + 8 : ((Actor *)base)->m.rot.roll - 8;
        } else {
            ((Actor *)base)->m.rot.roll = ((Actor *)base)->m.path.roll;
        }
        if (n == 0) {
            ((Actor *)base)->m.rot_rate.pitch = 0;
            ((Actor *)base)->m.rot_rate.roll = 0;
            ((Actor *)base)->st[index] = 6;
        }
        break;
    }

    case 6:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)base)->st[index] = 0;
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
   0x68..0x70 by 4 and raises 0x108 to 0x1000; 6 runs mnv_level_roll and
   mnv_level_pitch until both report done (returns 1). */
int mnv_op6_step(char *base, int index, int rate, int speed)
{
    int d;
    int step = speed * ((Actor *)base)->m.rot.roll / 1024;
    if (step == 0)
        step = (((Actor *)base)->m.rot.roll < 0) ? -1 : 1;

    switch (((Actor *)base)->st[index]) {
    case 0: {
        int t;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_yaw = 0;
        ((Actor *)base)->turned_roll = 0;
        t = ((Actor *)base)->goal.roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->goal.roll = t;
        if (t < -0x800)
            ((Actor *)base)->goal.roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->goal.roll = t - 0x1000;
        t = ((Actor *)base)->goal.roll;
        if (abs(t) > 0x400)
            ((Actor *)base)->goal.roll = (t >= 0) ? 0x400 : -0x400;
        ((Actor *)base)->st[index] = 1;
        ((Actor *)base)->accel = 0x800;
        ((Actor *)base)->c8A = 9;
        ((Actor *)base)->speed_scale_fx = 0x1000;
        ((Actor *)base)->set_speed = ((Actor *)base)->m.speed;
        break;
    }

    case 1: {
        int t, diff, k, a, b, ad;
        t = ((Actor *)base)->m.rot.yaw + step;
        ((Actor *)base)->m.rot.yaw = t;
        if (t < -0x800)
            ((Actor *)base)->m.rot.yaw = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->m.rot.yaw = t - 0x1000;
        if (((Actor *)base)->turned_roll != 0) {
            int at = abs(((Actor *)base)->turned_roll);
            int sq = abs(((Actor *)base)->goal.roll);
            if (at >= sq - speed * speed / 4)
                speed = 0;
        }
        if (((Actor *)base)->goal.roll < 0)
            speed = -speed;
        diff = ((Actor *)base)->m.rot_rate.roll - speed;
        ad = abs(diff);
        if (ad < 2)
            ((Actor *)base)->m.rot_rate.roll = speed;
        else if (diff < 0)
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll + 2;
        else
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll - 2;
        ((Actor *)base)->turned_roll += ((Actor *)base)->m.rot_rate.roll;
        ((Actor *)base)->flags2 |= 0x20000;
        a = ((Actor *)base)->goal.roll;
        b = ((Actor *)base)->turned_roll;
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
        mnv_level_pitch((Actor *)base, rate);
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (speed != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->m.path_rate.pitch = 0;
        ((Actor *)base)->m.path_rate.yaw = 0;
        ((Actor *)base)->m.path_rate.roll = 0;
        ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->st[index] = 2;
        break;
    }

    case 2: {
        int t, e, k, ad;
        /* PERFRAME(step): the path's heading turns a quarter of step a
           step. */
        t = ((Actor *)base)->m.path.yaw + (step >> 2);
        ((Actor *)base)->m.path.yaw = t;
        if (t < -0x800)
            ((Actor *)base)->m.path.yaw = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->m.path.yaw = t - 0x1000;
        t = ((Actor *)base)->turned_pitch;
        rate = 0x2A;
        if (t != 0)
            rate = abs(t) < abs(((Actor *)base)->goal.pitch) - 0x1B9 ? 0x2A : 0;
        e = ((Actor *)base)->m.rot_rate.pitch - rate;
        ad = abs(e);
        if (ad < 2)
            ((Actor *)base)->m.rot_rate.pitch = rate;
        else if (e < 0)
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        else
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        ((Actor *)base)->flags2 |= 0x80000;
        k = 0x400 - abs(((Actor *)base)->m.rot.pitch);
        if (k > 0x400)
            k = 0x400;
        if (((Actor *)base)->m.rot.pitch < -0x2E3)
            k = -k;
        ((Actor *)base)->m.path_rate.pitch = k >> 9;
        if (((Actor *)base)->m.rot_rate.pitch == 0 && rate == 0) {
            if (((Actor *)base)->hold_count <= 0) {
                ((Actor *)base)->accel = 0x200;
                ((Actor *)base)->m.path_rate.pitch = 0;
                ((Actor *)base)->m.path.roll = 0;
                ((Actor *)base)->m.rot_rate.pitch = 0;
                ((Actor *)base)->m.rot_rate.yaw = 0;
                ((Actor *)base)->m.rot_rate.roll = 0;
                ((Actor *)base)->turned_pitch = 0;
                ((Actor *)base)->turned_yaw = 0;
                ((Actor *)base)->turned_roll = 0;
                ((Actor *)base)->st[index] = 3;
            } else {
                /* PERFRAME(timer): hold_count, down one a step. */
                ((Actor *)base)->hold_count--;
            }
        }
        d = ((Actor *)base)->m.rot.yaw - ((Actor *)base)->m.path.yaw;
        k = abs(d) - 0x400;
        if (k < 0)
            k = 0;
        k = (0x400 - k) * 4;
        if (k < 0x200)
            k = 0x200;
        ((Actor *)base)->speed_scale_fx = k;
        break;
    }

    case 3: {
        int az, ax, ez, ex, t, y;
        int k;
        az = ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->flags2 |= 0x80000;
        if (abs(az) < speed * speed / 2)
            speed = 0;
        if (az > 0)
            speed = -speed;
        ax = ((Actor *)base)->m.rot.pitch;
        if (abs(ax) < rate * rate / 2)
            rate = 0;
        if (ax > 0)
            rate = -rate;
        ez = ((Actor *)base)->turned_roll - speed;
        if (abs(ez) < 1)
            ((Actor *)base)->turned_roll = speed;
        else if (ez < 0)
            ((Actor *)base)->turned_roll = ((Actor *)base)->turned_roll + 1;
        else
            ((Actor *)base)->turned_roll = ((Actor *)base)->turned_roll - 1;
        ex = ((Actor *)base)->turned_pitch - rate;
        if (abs(ex) < 1)
            ((Actor *)base)->turned_pitch = rate;
        else if (ex < 0)
            ((Actor *)base)->turned_pitch = ((Actor *)base)->turned_pitch + 1;
        else
            ((Actor *)base)->turned_pitch = ((Actor *)base)->turned_pitch - 1;
        t = ((Actor *)base)->m.rot.roll + ((Actor *)base)->turned_roll;
        ((Actor *)base)->m.rot.roll = t;
        if (t < -0x800)
            ((Actor *)base)->m.rot.roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->m.rot.roll = t - 0x1000;
        ((Actor *)base)->m.rot.pitch += ((Actor *)base)->turned_pitch;
        obj_fold_pitch((int *)(base + 0x34));
        k = 0;
        /* PERFRAME(step): the path's pitch and heading come back 0x2A angle
           units a step. */
        if (abs(((Actor *)base)->m.path.pitch) > 0x2A)
            k = 0x2A;
        else
            ((Actor *)base)->m.path.pitch = 0;
        if (((Actor *)base)->m.path.pitch > 0)
            k = -k;
        ((Actor *)base)->m.path.pitch += k;
        y = ((Actor *)base)->m.rot.yaw;
        d = y - ((Actor *)base)->m.path.yaw;
        if (abs(d) < 0x2B) {
            k = 0;
            ((Actor *)base)->m.path.yaw = y;
        } else
            k = 0x2A;
        if (((Actor *)base)->goal.roll < 0)
            k = -k;
        ((Actor *)base)->m.path.yaw += k;
        if (((Actor *)base)->turned_pitch == 0 && ((Actor *)base)->turned_roll == 0 && d == 0 && k == 0)
            ((Actor *)base)->st[index] = 5;
        k = (0x800 - abs(d)) * 2;
        if (k < 0x200)
            k = 0x200;
        ((Actor *)base)->speed_scale_fx = k;
        break;
    }

    case 5: {
        int n;
        ((Actor *)base)->flags2 |= 0x80000;
        n = 0;
        /* PERFRAME(step): the attitude comes back to the path's 4 angle
           units a step on each axis, and the speed's scale 0x40 a step to
           0x1000. */
        if (ABSD(((Actor *)base)->m.rot.pitch, ((Actor *)base)->m.path.pitch) >= 5) {
            n++;
            ((Actor *)base)->m.rot.pitch = (((Actor *)base)->m.rot.pitch < ((Actor *)base)->m.path.pitch) ? ((Actor *)base)->m.rot.pitch + 4 : ((Actor *)base)->m.rot.pitch - 4;
        } else {
            ((Actor *)base)->m.rot.pitch = ((Actor *)base)->m.path.pitch;
        }
        if (ABSD(((Actor *)base)->m.rot.yaw, ((Actor *)base)->m.path.yaw) >= 5) {
            n++;
            ((Actor *)base)->m.rot.yaw = (((Actor *)base)->m.rot.yaw < ((Actor *)base)->m.path.yaw) ? ((Actor *)base)->m.rot.yaw + 4 : ((Actor *)base)->m.rot.yaw - 4;
        } else {
            ((Actor *)base)->m.rot.yaw = ((Actor *)base)->m.path.yaw;
        }
        if (ABSD(((Actor *)base)->m.rot.roll, ((Actor *)base)->m.path.roll) >= 5) {
            n++;
            ((Actor *)base)->m.rot.roll = (((Actor *)base)->m.rot.roll < ((Actor *)base)->m.path.roll) ? ((Actor *)base)->m.rot.roll + 4 : ((Actor *)base)->m.rot.roll - 4;
        } else {
            ((Actor *)base)->m.rot.roll = ((Actor *)base)->m.path.roll;
        }
        if (((Actor *)base)->speed_scale_fx < 0x1000) {
            ((Actor *)base)->speed_scale_fx += 0x40;
            n++;
        } else {
            ((Actor *)base)->speed_scale_fx = 0x1000;
        }
        if (n == 0) {
            ((Actor *)base)->m.rot_rate.pitch = 0;
            ((Actor *)base)->m.rot_rate.roll = 0;
            ((Actor *)base)->st[index] = 6;
        }
        break;
    }

    case 6:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)base)->st[index] = 0;
            ((Actor *)base)->accel = 0x800;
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
   counts 0x108 down; state 4 runs mnv_level_roll and mnv_level_pitch until both
   report done (returns 1). */
int mnv_op11_step(char *base, int index, int rate, int speed)
{
    int k;
    int d;

    switch (((Actor *)base)->st[index]) {
    case 0:
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->turned_yaw = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->st[index] = 1;
        ((Actor *)base)->accel = 0x800;
        ((Actor *)base)->c8A = 9;
        ((Actor *)base)->speed_scale_fx = 0x1000;
        ((Actor *)base)->set_speed = ((Actor *)base)->m.speed;
        ((Actor *)base)->goal.roll = -((Actor *)base)->m.rot.roll;
        break;

    case 1: {
        int t, at, sq, diff, ad, a, b;
        t = ((Actor *)base)->turned_roll;
        if (t != 0) {
            at = abs(t);
            sq = abs(((Actor *)base)->goal.roll);
            if (at >= sq - speed * speed / 4)
                speed = 0;
        }

        if (((Actor *)base)->m.rot.roll < 0)
            speed = -speed;

        diff = ((Actor *)base)->m.rot_rate.roll - speed;
        ad = abs(diff);
        if (ad < 2) {
            ((Actor *)base)->m.rot_rate.roll = speed;
        } else if (diff < 0) {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll + 2;
        } else {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll - 2;
        }

        ((Actor *)base)->turned_roll += ((Actor *)base)->m.rot_rate.roll;
        ((Actor *)base)->flags2 |= 0x20000;
        a = ((Actor *)base)->goal.roll;
        b = ((Actor *)base)->turned_roll;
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
        mnv_level_pitch((Actor *)base, rate);
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (speed != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->m.path_rate.pitch = 0;
        ((Actor *)base)->m.path_rate.yaw = 0;
        ((Actor *)base)->m.path_rate.roll = 0;
        ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
        ((Actor *)base)->st[index] = 2;
        break;
    }

    case 2: {
        int t, diff, ad, a;
        t = ((Actor *)base)->turned_pitch;
        rate = 0x37;
        if (t != 0) {
            rate = abs(t) < 0x50C ? 0x37 : 0;
        }
        diff = ((Actor *)base)->m.rot_rate.pitch - rate;
        ad = abs(diff);
        if (ad < 2) {
            ((Actor *)base)->m.rot_rate.pitch = rate;
        } else if (diff < 0) {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        } else {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        }

        a = ((Actor *)base)->m.rot.pitch;
        k = 0x400 - abs(a);
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        ((Actor *)base)->flags2 |= 0x80000;
        if (k > 0x400)
            k = 0x400;
        if (a < -0x2E3)
            k = -k;
        ((Actor *)base)->m.path_rate.pitch = -k >> 9;

        d = ((Actor *)base)->m.rot.pitch - ((Actor *)base)->m.path.pitch;
        k = abs(d) - 0x400;
        if (k < 0)
            k = 0;
        k = (0x400 - k) * 4;
        if (k < 0x80)
            k = 0x80;
        ((Actor *)base)->speed_scale_fx = k;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            break;
        if (rate != 0)
            return 0;
        ((Actor *)base)->accel = 0x200;
        ((Actor *)base)->m.path_rate.pitch = 0;
        ((Actor *)base)->m.path.roll = 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->turned_yaw = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->st[index] = 3;
        obj_fold_pitch((int *)(base + 0x34));
        return 0;
    }

    case 3:
        ((Actor *)base)->flags2 |= 0x80000;
        /* PERFRAME(step): the speed's scale falls 0x10 a step to zero. */
        ((Actor *)base)->speed_scale_fx -= 0x10;
        if (((Actor *)base)->speed_scale_fx < 0) {
            ((Actor *)base)->speed_scale_fx = 0;
            ((Actor *)base)->m.rot_rate.pitch = 0;
            ((Actor *)base)->m.rot_rate.roll = 0;
            ((Actor *)base)->st[index] = 4;
            ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
            return 0;
        }
        break;

    case 4:
        d = ((Actor *)base)->m.rot.roll;
        k = (0x800 - abs(d)) * 2;
        ((Actor *)base)->speed_scale_fx = k;
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)base)->speed_scale_fx = 0x1000;
            ((Actor *)base)->st[index] = 0;
            ((Actor *)base)->accel = 0x800;
            return 1;
        }
        break;
    }

    return 0;
}

/* Four-state motion of the record at base (state short at 0xE4 + index * 2):
   state 0 wraps the target angle at 0x13C to +-0x800 and clamps it to
   +-0x400; 1 eases 0x4C towards speed while 0x11C moves to the target and
   calls mnv_level_pitch with a scaled rate; 2 eases 0x44 towards 0x134 while
   0x114 accumulates; 3 returns 1 once mnv_level_roll and mnv_level_pitch both
   report done. */
int mnv_op7_step(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int diff;
    int d;
    int k;

    p = (char *)(index * 2 + (uintptr_t)base); /* ((Actor *)p)->st[0] is base's st[index] */
    switch (((Actor *)p)->st[0]) {
    case 0:
        t = ((Actor *)base)->goal.roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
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
        ((Actor *)base)->flags2 |= 0x20000;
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
        mnv_level_pitch((Actor *)base, rate);
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (speed != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->st[index] = 2;
        break;

    case 2:
        obj_fold_pitch((int *)(base + 0x34));
        t = ((Actor *)base)->turned_pitch;
        if (t != 0 && abs(t) >= 0x1000 - ((((Actor *)base)->goal.pitch * ((Actor *)base)->goal.pitch) >> 2))
            rate = 0;
        else
            rate = ((Actor *)base)->goal.pitch;

        diff = ((Actor *)base)->m.rot_rate.pitch - rate;
        if (abs(diff) < 2) {
            ((Actor *)base)->m.rot_rate.pitch = rate;
        } else if (diff < 0) {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        } else {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        }
        ((Actor *)base)->turned_pitch += ((Actor *)base)->m.rot_rate.pitch;
        ((Actor *)base)->flags2 |= 0x30000;
        if (rate != 0)
            break;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->st[index] = 3;
        break;

    case 3:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)p)->st[0] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* Motion steps of maneuver op 8 (mnv_op8), its only caller; state short at
   0xE4 + index * 2, returns 1 when done. */
int mnv_op8_step(char *base, int index, int rate, int speed)
{
    char *p;
    intptr_t off;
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
    p = (char *)(off + (uintptr_t)base);
    state = ((Actor *)p)->st[0];

    switch (state) {
    case 0:
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)p)->st[0] = 1;
        break;

    case 1:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)base)->m.rot_rate.pitch = 0;
            ((Actor *)base)->m.rot_rate.yaw = 0;
            ((Actor *)base)->m.rot_rate.roll = 0;
            ((Actor *)base)->turned_pitch = 0;
            ((Actor *)base)->turned_roll = 0;
            ((Actor *)p)->st[0] = 2;
        }
        break;

    case 2:
        ((Actor *)base)->flags2 |= 0x30000;
        obj_fold_pitch((int *)(base + 0x34));

        t = ((Actor *)base)->turned_roll;
        if (t != 0) {
            at = abs(t);
            sq = speed * speed / 4;
            if (at >= 0x1000 - sq)
                speed = 0;
        }

        if (((Actor *)base)->goal.roll < 0)
            speed = -speed;

        diff = ((Actor *)base)->m.rot_rate.roll - speed;
        ad = abs(diff);
        if (ad < 2) {
            ((Actor *)base)->m.rot_rate.roll = speed;
        } else if (diff < 0) {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll + 2;
        } else {
            ((Actor *)base)->m.rot_rate.roll = ((Actor *)base)->m.rot_rate.roll - 2;
        }

        sum = ((Actor *)base)->turned_roll;
        sum = sum + ((Actor *)base)->m.rot_rate.roll;
        av = abs(sum);
        ((Actor *)base)->turned_roll = sum;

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
        ((Actor *)base)->m.rot_rate.pitch = rate;
        if (speed != 0)
            break;
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (rate != 0)
            return 0;
        ((Actor *)base)->st[index] = 3;
        break;

    case 3:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)p)->st[0] = 0;
            return 1;
        }
        break;
    }

    return 0;
}

/* Same steps as mnv_op7_step with a +-0x800 target clamp, a minimum rate
   of 4, and state 2 easing 0x44 towards the rate argument (zeroed once 0x114
   nears 0x800 - rate * rate / 4). */
int mnv_op9_step(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int diff;
    int d;
    int k;

    p = (char *)(index * 2 + (uintptr_t)base); /* ((Actor *)p)->st[0] is base's st[index] */
    switch (((Actor *)p)->st[0]) {
    case 0:
        t = ((Actor *)base)->goal.roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->goal.roll = t;
        if (t < -0x800)
            ((Actor *)base)->goal.roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->goal.roll = t - 0x1000;
        t = ((Actor *)base)->goal.roll;
        if (abs(t) > 0x800) {
            if (t < 0)
                ((Actor *)base)->goal.roll = -0x800;
            else
                ((Actor *)base)->goal.roll = 0x800;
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
        ((Actor *)base)->flags2 |= 0x20000;
        d = ((Actor *)base)->goal.roll - ((Actor *)base)->turned_roll;
        if (d < 0)
            d = ((Actor *)base)->turned_roll - ((Actor *)base)->goal.roll;
        if (d < 0x200)
            k = (0x200 - d) * 8;
        else
            k = 0;
        rate *= k;
        rate /= 0x1000;
        if (rate < 4)
            rate = 4;
        mnv_level_pitch((Actor *)base, rate);
        if (((Actor *)base)->m.rot_rate.roll != 0)
            break;
        if (speed != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->m.path = ((Actor *)base)->m.rot;
        ((Actor *)base)->st[index] = 2;
        break;

    case 2:
        ((Actor *)base)->flags2 |= 0x30000;
        obj_fold_pitch((int *)(base + 0x34));
        {
        int t2 = ((Actor *)base)->turned_pitch;
        if (t2 != 0 && abs(t2) >= 0x800 - rate * rate / 4)
            rate = 0;
        }

        diff = ((Actor *)base)->m.rot_rate.pitch - rate;
        if (abs(diff) < 2) {
            ((Actor *)base)->m.rot_rate.pitch = rate;
        } else if (diff < 0) {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch + 2;
        } else {
            ((Actor *)base)->m.rot_rate.pitch = ((Actor *)base)->m.rot_rate.pitch - 2;
        }
        ((Actor *)base)->turned_pitch += rate;
        if (rate != 0)
            break;
        if (((Actor *)base)->m.rot_rate.pitch != 0)
            return 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->st[index] = 3;
        break;

    case 3:
        if (mnv_level_roll((Actor *)base, speed) & mnv_level_pitch((Actor *)base, rate)) {
            ((Actor *)p)->st[0] = 0;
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
int mnv_op10_step(intptr_t base, int index, int rate, int speed, int a4)
{
    switch (((Actor *)base)->st[index]) {
    case 0:
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->turned_yaw = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->st[index] = 1;
        break;
    case 1:
        speed = mnv_level_roll((Actor *)base, a4) & mnv_level_pitch((Actor *)base, rate);
        if (speed) {
            ((Actor *)base)->st[index] = 2;
            ((Actor *)base)->m.rot_rate.yaw = 0;
        }
        break;
    case 2: {
        int a, t, d, v, x, z;
        ((Actor *)base)->flags2 |= 0x10000;
        a = ((Actor *)base)->turned_yaw;
        if (a != 0) {
            int sq = speed * speed / 2;
            if (abs(a) >= 0x800 - sq)
                speed = 0;
        }
        if (((Actor *)base)->goal.roll < 0)
            speed = -speed;
        /* PERFRAME(step): the yaw's rate moves 1 a step toward the rate
           wanted. */
        v = ((Actor *)base)->m.rot_rate.yaw;
        d = v - speed;
        if (abs(d) <= 0)
            ((Actor *)base)->m.rot_rate.yaw = speed;
        else {
            t = v - 1;
            if (d < 0)
                t = v + 1;
            ((Actor *)base)->m.rot_rate.yaw = t;
        }
        x = ((Actor *)base)->turned_yaw + ((Actor *)base)->m.rot_rate.yaw;
        ((Actor *)base)->turned_yaw = x;
        ((Actor *)base)->m.rot.pitch = rsin(abs(x) << 1) >> 4;
        z = ((Actor *)base)->m.rot.yaw + ((Actor *)base)->m.rot_rate.yaw;
        ((Actor *)base)->m.rot.yaw = z;
        if (z < -0x800)
            ((Actor *)base)->m.rot.yaw = z + 0x1000;
        else if (z >= 0x800)
            ((Actor *)base)->m.rot.yaw = z - 0x1000;
        ((Actor *)base)->m.rot.roll = rsin(((Actor *)base)->turned_yaw) >> 2;
        if (speed == 0) {
            if (((Actor *)base)->m.rot_rate.yaw != 0)
                return 0;
            ((Actor *)base)->m.rot_rate.pitch = 0;
            ((Actor *)base)->m.rot_rate.roll = 0;
            ((Actor *)base)->st[index] = 3;
        }
        break;
    }
    case 3:
        speed = mnv_level_roll((Actor *)base, a4) & mnv_level_pitch((Actor *)base, rate);
        if (speed) {
            ((Actor *)base)->st[index] = 0;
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
int mnv_rise_turn(Actor *base, int index, int rate, int speed)
{
    switch (base->st[index]) {
    case 0:
        base->turned_pitch = 0;
        base->turned_yaw = 0;
        base->turned_roll = 0;
        base->m.rot_rate.yaw = 0;
        base->st[index] = 1;
        break;
    case 1: {
        int a, d, v, t, z;
        a = base->turned_pitch;
        if (a != 0) {
            int s = speed >> 11;
            if (abs(a >> 11) >= abs(base->goal_dy >> 11) - s * s / 2)
                speed = 0;
        }
        if (base->goal_dy < 0)
            speed = -speed;
        /* PERFRAME(step): the vertical speed (kept in turned_roll) moves
           0x100 a step toward the speed wanted and is added to the height
           each step; the slowing starts s * s / 2 before the height asked
           for. The yaw's rate below moves 1 a step. */
        v = base->turned_roll;
        d = v - speed;
        if (abs(d) < 0x100)
            base->turned_roll = speed;
        else {
            t = v - 0x100;
            if (d < 0)
                t = v + 0x100;
            base->turned_roll = t;
        }
        base->m.pos.vy += base->turned_roll;
        do { } while (0); /* FAKE(block): keeps the loads below after the store */

        base->turned_pitch += base->turned_roll;
        a = base->turned_yaw;
        if (a != 0) {
            if (abs(a) >= abs(base->goal.yaw) - rate * rate / 2)
                rate = 0;
        }
        if (base->goal.yaw < 0)
            rate = -rate;
        v = base->m.rot_rate.yaw;
        d = v - rate;
        if (abs(d) <= 0)
            base->m.rot_rate.yaw = rate;
        else {
            t = v - 1;
            if (d < 0)
                t = v + 1;
            base->m.rot_rate.yaw = t;
        }
        z = base->m.rot.yaw + base->m.rot_rate.yaw;
        base->m.rot.yaw = z;
        if (z < -0x800)
            base->m.rot.yaw = z + 0x1000;
        else if (z >= 0x800)
            base->m.rot.yaw = z - 0x1000;
        base->turned_yaw += base->m.rot_rate.yaw;
        if (speed != 0)
            return 0;
        if (base->turned_roll != 0)
            return 0;
        if (rate != 0)
            return 0;
        if (base->m.rot_rate.yaw != 0)
            return 0;
        base->st[index] = 0;
        return 1;
    }
    }
    return 0;
}

/* Takeoff motion run by ai_takeoff and ai_takeoff_preset (state short at
   0xE4 + index * 2): resets the motion words, waits for the speed at +0x54 to
   pass 0xBFFF, then eases the nose up (+0x34) and climbs; returns 1 when done. */
int mnv_takeoff(void *arg0, int arg1, int arg2, int arg3, int arg4)
{
    char *p = arg0;
    int i = arg1;
    int x, c, d, ad, v;

    switch (((Actor *)p)->st[i]) {
    case 0:
        ((Actor *)p)->turned_pitch = 0;
        ((Actor *)p)->turned_roll = 0;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.yaw = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        ((Actor *)p)->m.path_rate.pitch = 0;
        ((Actor *)p)->m.path_rate.yaw = 0;
        ((Actor *)p)->m.path_rate.roll = 0;
        ((Actor *)p)->m.vel.vx = 0;
        ((Actor *)p)->m.vel.vy = 0;
        ((Actor *)p)->m.vel.vz = 0;
        ((Actor *)p)->m.path = ((Actor *)p)->m.rot;
        ((Actor *)p)->c8A = 9;
        ((Actor *)p)->set_speed = 0x18000;
        ((Actor *)p)->m.speed = 0;
        ((Actor *)p)->base_speed = 0;
        ((Actor *)p)->accel = arg4;
        ((Actor *)p)->st[i] = 1;
        break;

    case 1:
        if (((Actor *)p)->m.speed > 0xBFFF)
            ((Actor *)p)->st[i] = 2;
        break;

    case 2:
        ((Actor *)p)->flags2 |= 0x80000;
        x = arg2 * arg2 / 2;
        if (((Actor *)p)->turned_pitch >= 0x88 - x)
            arg2 = 0;
        /* PERFRAME(step): the pitch's rate (kept in turned_roll) moves 1 a
           step and the pitch by it a step, to 0x88 in all; then the path's
           pitch follows arg3 a step. */
        c = ((Actor *)p)->turned_roll;
        d = c - arg2;
        ad = abs(d);
        if (ad <= 0) {
            ((Actor *)p)->turned_roll = arg2;
        } else {
            if (d >= 0)
                v = c - 1;
            else
                v = c + 1;
            ((Actor *)p)->turned_roll = v;
        }
        ((Actor *)p)->turned_pitch = ((Actor *)p)->turned_pitch + ((Actor *)p)->turned_roll;
        ((Actor *)p)->m.rot.pitch = ((Actor *)p)->m.rot.pitch + ((Actor *)p)->turned_roll;
        if (arg2 != 0)
            break;
        if (((Actor *)p)->turned_roll != 0)
            return 0;
        ((Actor *)p)->st[i] = 3;
        break;

    case 3:
        ((Actor *)p)->flags2 |= 0x80000;
        ((Actor *)p)->m.path.pitch = ((Actor *)p)->m.path.pitch + arg3;
        if (((Actor *)p)->m.path.pitch < ((Actor *)p)->m.rot.pitch)
            return 0;
        ((Actor *)p)->m.path.pitch = ((Actor *)p)->m.rot.pitch;
        ((Actor *)p)->st[i] = 4;
        break;

    case 4:
        if (((Actor *)p)->m.pos.vy < -0xBB8000) {
            ((Actor *)p)->c8A = 1;
            ((Actor *)p)->st[i] = 0;
            return 1;
        }
        break;
    }

    return 0;
}
