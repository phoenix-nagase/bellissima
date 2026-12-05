#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"


/* 3296C's .data, 0x800AB3F4-0x800AB414. */
Blk32 gte_identity = { { 0x1000, 0, 0x1000, 0, 0x1000 } };

/* The target test of ai_surface_fire as a function of its own (no caller):
   the nearest target (kind 1 when p has bit 0x10000, else kind 3, or the
   player within range arg5), kept only if vec_bearing puts it within the
   distance arg5 and the elevation a3..a2 and heading a1 limits. Returns its
   index or -1. */
int ai_surface_find_target(int *p, int a1, int a2, int a3, int arg5)
{
    int idx;
    TgtRecord *q;
    int d;
    int e;
    int pad[6]; /* FAKE(pad): frame size */

    if ((((Actor *)p)->flags & 0x10000) != 0) {
        idx = tgt_find_nearest(p, 0xEA60, 1, 0x40000);
    } else if (((Actor *)p)->plr_dist < arg5 && ((Actor *)(D_800BC790[0]))->hp > 0) {
        idx = 0;
    } else {
        idx = tgt_find_nearest(p, 0xEA60, 3, 0);
    }

    if (idx < 0)
        return -1;

    q = tgt_records + (int)((Actor *)p)->tgt;
    vec_bearing((int *)((char *)p + 0x24),
                  (int *)((char *)D_800BC790[idx] + 0x24),
                  &q->to_tgt);

    e = abs(q->to_tgt.dist);
    if (arg5 < e)
        return -1;

    d = abs(q->to_tgt.pitch);
    if (d < a3)
        return -1;
    if (a2 < d)
        return -1;

    d = abs(q->to_tgt.yaw);
    if (a1 < d)
        return -1;

    return idx;
}

/* The target test of ai_fire_ahead with the limits passed in (no caller):
   as ai_surface_find_target, searching kind 3 in both cases. */
int ai_find_target_ahead(u8 *a0, int a1, int a2, int a3, int a4)
{
    int pad[6]; /* FAKE(pad): frame size */
    int s1;
    TgtRecord *rec;
    int dy;

    if (((Actor *)a0)->flags & 0x10000) {
        s1 = tgt_find_nearest(a0, 0xEA60, 3, 0x40000);
    } else if (a4 > ((Actor *)a0)->plr_dist &&
               ((Actor *)(D_800BC790[0]))->hp > 0) {
        s1 = 0;
    } else {
        s1 = tgt_find_nearest(a0, 0xEA60, 3, 0);
    }

    if (s1 < 0)
        return -1;

    rec = tgt_records + ((Actor *)a0)->tgt;
    vec_bearing(a0 + 0x24, (u8 *)D_800BC790[s1] + 0x24, &rec->to_tgt);

    if (abs(rec->to_tgt.dist) > a4)
        return -1;

    dy = abs(rec->to_tgt.pitch);
    if (a3 > dy)
        return -1;
    if (dy > a2)
        return -1;

    if (abs(rec->to_tgt.yaw) > a1)
        return -1;

    return s1;
}

/* Weapons of a surface object (the ones ai_update runs through
   ai_surface_update) while the mission is flying: finds a target inside the
   limits of its D_800B8214 entry (by s92) and fires its weapon type from that
   entry: types 0-1 the gun (ai_fire_gun_lead, in bursts from the timer at
   0xCC), 2-4 a missile (ai_fire_missile_at), 5 and up a lofted one, with
   the reload time in 0xD0. */
void ai_surface_fire(char *p)
{
    int pad[6]; /* FAKE(pad): frame size */
    TgtRecord *s1;
    char *s3;
    int s2;
    int a1;
    int s4, s5, s6, s7, fp;
    int t, adx;

    if (flt_phase != 1)
        return;
    if (((Actor *)p)->weapon < 0)
        return;

    s3 = D_800B8214 + ((Actor *)p)->weapon * 36;

    s4 = *(int *)(s3 + 0x0);
    fp = *(int *)(s3 + 0xC);
    s7 = *(int *)(s3 + 0x14);
    s6 = *(int *)(s3 + 0x10);
    s5 = *(int *)(s3 + 0x18);

    if (((Actor *)p)->flags & 0x10000) {
        s2 = tgt_find_nearest(p, 0xEA60, 1, 0x40000);
    } else if (((Actor *)p)->plr_dist < s5 && ((Actor *)(D_800BC790[0]))->hp > 0) {
        s2 = 0;
    } else {
        s2 = tgt_find_nearest(p, 0xEA60, 3, 0);
    }

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = tgt_records + ((Actor *)p)->tgt;
        vec_bearing(p + 0x24, (char *)D_800BC790[s2] + 0x24, &s1->to_tgt);

        t = s1->to_tgt.dist;
        if (t < 0)
            t = -t;

        a1 = -1;
        if (s5 >= t) {
            adx = abs(s1->to_tgt.pitch);

            if (adx >= s6 && s7 >= adx) {
                t = s1->to_tgt.yaw;
                if (t < 0)
                    t = -t;

                if (fp < t)
                    a1 = -1;
                else
                    a1 = s2;
            }
        }
    }

    if (a1 >= 0) {
        if (s4 < 2) {
            int v;

            v = ((Actor *)p)->gun_timer - 1;
            ((Actor *)p)->gun_timer = v;
            if (v < 0)
                ((Actor *)p)->gun_timer = 0x2D;

            if (*(unsigned int *)(p + 0xCC) % (*(unsigned int *)(s3 + 0x20) + 1) == 0
                && *(unsigned int *)(p + 0xCC) < *(unsigned int *)(s3 + 0x1C))
                ai_fire_gun_lead(p, a1, s4);
        } else {
            ((Actor *)p)->target = a1;

            if (((Actor *)p)->missiles_out < 2) {
                if (((Actor *)p)->reload != 0) {
                    ((Actor *)p)->reload = ((Actor *)p)->reload - 1;
                } else {
                    if (s4 < 5)
                        ai_fire_missile_at(p, a1, s4 - 2);
                    else
                        ai_fire_missile_lofted(p, a1);

                    ((Actor *)p)->reload = *(int *)(s3 + 0x20);
                }
            }
        }
    } else {
        ((Actor *)p)->target = -1;
        ((Actor *)p)->reload = *(int *)(s3 + 0x1C);
    }
}

/* When flt_phase is 1, looks for a target with tgt_find_nearest (or takes entry 0 of
   D_800BC790) and keeps it only if its offset from the actor, as computed by
   vec_bearing, is within limits; then counts the actor's two timers
   (+0xCC, +0xD0/+0xD4) and sets or clears the target index at +0x20: the
   gun (ai_fire_gun_lead) inside 0x1A00, else a missile (ai_fire_missile_at)
   inside 0x3800 while 0xD4 still counts any. For actor kind 5. */
void ai_fire_ahead(Actor *p) {
    char *s0 = (char *)p;
    TgtRecord *s3;
    char *s4;
    AiAcSpec *s6;
    TgtRecord *s1;
    int s2;
    int a1;
    int lim1;
    int lim2;
    int lim3;
    int t;
    unsigned char *ub;
    int pad[6]; /* FAKE(pad): frame size */

    if (flt_phase != 1)
        return;

    lim1 = 0xE3;
    lim2 = 0xE3;

    s3 = tgt_records + ((Actor *)s0)->tgt;
    s6 = D_800B8138 + ((Actor *)s0)->spec;
    s4 = (char *)D_800B8208 + ((Actor *)s0)->weapon * 28;

    lim3 = 0x8000;

    if (((Actor *)s0)->flags & 0x10000)
        s2 = tgt_find_nearest(s0, 0xEA60, 3, 0x40000);
    else if (((Actor *)s0)->plr_dist < lim3
             && ((Actor *)(D_800BC790[0]))->hp > 0)
        s2 = 0;
    else
        s2 = tgt_find_nearest(s0, 0xEA60, 3, 0);

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = tgt_records + ((Actor *)s0)->tgt;
        vec_bearing(s0 + 0x24, (char *)D_800BC790[s2] + 0x24, &s1->to_tgt);

        a1 = -1;
        t = abs(s1->to_tgt.dist);
        if (t <= lim3) {
            t = abs(s1->to_tgt.pitch);
            if (t >= 0 && t <= lim2) {
                t = abs(s1->to_tgt.yaw);
                if (t > lim1)
                    a1 = -1;
                else
                    a1 = s2;
            }
        }
    }
    if (a1 >= 0) {
        if (s3->to_tgt.dist < 0x1A00) {
            if (--((Actor *)s0)->gun_timer < 0)
                ((Actor *)s0)->gun_timer = 0x2D;
            if ((((Actor *)s0)->gun_timer & 1) == 0 && ((Actor *)s0)->gun_timer < 0xA)
                ai_fire_gun_lead(s0, a1, 0);
        } else {
            ((Actor *)s0)->target = a1;
            if (((Actor *)s0)->missiles_left != 0) {
                if (s3->to_tgt.dist < 0x3800) {
                    if (((Actor *)s0)->reload == 0) {
                        ai_fire_missile_at(s0, a1, s6->missile);
                        ((Actor *)s0)->missiles_left = ((Actor *)s0)->missiles_left - 1;
                        ((Actor *)s0)->reload = *(unsigned short *)(s4 + 0x14);
                    } else {
                        ((Actor *)s0)->reload = ((Actor *)s0)->reload - 1;
                    }
                }
            }
        }
    } else {
        ((Actor *)s0)->target = -1;
        ((Actor *)s0)->reload = *(unsigned short *)(s4 + 0x12);
        s3->target = -1;
    }

    if (((Actor *)s0)->missiles_out == 0) {
        ub = (unsigned char *)D_800B8208 + ((Actor *)s0)->weapon * 28;
        ((Actor *)s0)->missiles_left = ub[0x11];
    }
}

/* Copy of obj_move_xz: moves the position at p by its x and z velocity,
   snaps y to the ground when flag is set, and slows the speed at p[0x30 / 4]. */
static inline void move_xz(int *p, int flag) {
    p[0] += p[0x34 / 4];
    p[2] += p[0x3C / 4];
    if (flag != 0) {
        p[1] = map_ground_height(p) + 0x16800;
    }
    if (p[0x30 / 4] > 0x80) {
        p[0x30 / 4] -= 0x80;
    } else {
        p[0x30 / 4] = 0;
    }
}

/* As obj_map_offset, with the position passed in. */
static inline void rec_offset(int *p, int *pos) {
    int a[3];
    int b[26];
    char *e;
    char *t;
    int id = ((Actor *)p)->map_obj;
    if (id >= 0) {
        t = flt_map_obj_kinds + ((Actor *)p)->map_obj_kind * 12;
        e = map_objs + id * 72;
        a[0] = *(short *)(t + 8);
        a[1] = *(short *)(t + 0xA);
        a[2] = 0;
        obj_place_relative(pos, &((Actor *)p)->map_ofs_x, a, b);
        *(int *)(e + 0x38) = b[0] - p[0x24 / 4];
        *(int *)(e + 0x3C) = b[1] - p[0x28 / 4];
        *(int *)(e + 0x40) = b[2] - p[0x2C / 4];
    }
}

/* Copy of obj_velocity_from_heading: velocity from heading and speed, then rec_offset(). */
static inline void set_vel(int *p) {
    int ang = ((Actor *)p)->m.rot.yaw;
    int s = ((Actor *)p)->m.speed >> 5;
    int x, z;
    int *pos = &((Actor *)p)->m.pos.vx;
    x = rsin(ang) * s >> 6;
    z = rcos(ang) * s >> 6;
    ((Actor *)p)->m.vel.vx = x;
    ((Actor *)p)->m.vel.vz = z;
    rec_offset(p, pos);
}

/* Copy of ai_set_state. */
static inline void set_sub(Actor *p, int i, int v) {
    p->a[i] = v;
    for (i++; i < 6; i++) {
        p->a[i] = 0;
    }
    for (i = 3; i >= 0; i--) {
        p->st[i] = 0;
    }
    p->turned_pitch = 0;
    p->turned_yaw = 0;
    p->turned_roll = 0;
}

/* Sub-state step of state 3: returns ai_script_step's result in sub-state 4. */
static inline int step(Actor *p) {
    switch (p->a[0]) {
    case 0:
        p->script_time = 0;
        set_sub(p, 0, 4);
        break;
    case 4:
        p->script_time++;
        return ai_script_step(p, 1);
    }
    return 0;
}

/* Enters state s and clears the sub-states. */
static inline void set_state(Actor *p, int s) {
    int i;

    p->mode = s;
    for (i = 5; i >= 0; i--)
        p->a[i] = 0;
    for (i = 3; i >= 0; i--)
        p->st[i] = 0;
    p->turned_pitch = 0;
    p->turned_yaw = 0;
    p->turned_roll = 0;
}

/* Per-frame update of an object: state machine on byte 0x89, then either
   follows the D_800BC790 record it is attached to or moves by its own
   velocity. */
void ai_surface_update(void *arg) {
    Actor *p = (Actor *)arg;
    if (p->mode != 1 && p->hp <= 0) {
        set_state(p, 1);
    } else if (p->flags & 0x1000) {
        hit_puffs_blast((int *)p);
    }

    switch (p->mode) {
    case 0:
        set_state(p, 3);
        break;
    case 1:
        death_update(p);
        break;
    case 2:
        ai_surface_fire((char *)p);
        break;
    case 3:
        ai_surface_fire((char *)p);
        if (p->state_timer != 0)
            p->state_timer = p->state_timer - 1;

        if (step(p)) {
            set_state(p, 2);
        }
        break;
    }

    if (p->parent != 0) {
        int *s = D_800BC790[p->parent];
        obj_place_relative((int *)((char *)s + 0x24), &p->m.vel.vx, &p->m.path.pitch, &p->m.pos.vx);
        if (((Actor *)s)->flags & 0x100) {
            if (((Actor *)s)->hp <= 0)
                p->hp = ((Actor *)s)->hp;
            if (!(((Actor *)s)->flags & 0x400))
                p->flags &= ~0x400;
        }
    } else {
        if (p->m.speed != 0) {
            move_xz(&p->m.pos.vx, p->flags2 & 4);
            p->flags2 = p->flags2 | 0x10000;
        }
        if (p->flags2 & 0x10000) {
            set_vel((int *)p);
        }
    }
}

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
            return;
        }
        if (((Actor *)obj)->c88 == 3
            && ((Actor *)obj)->plr_dist > 0x88B8) {
            ((Actor *)obj)->flags &= ~0x200;
            return;
        }

        idx = ((Actor *)obj)->tgt;
        tmp = *(unsigned short *)(obj + 0xA0);
        time = ((Actor *)obj)->plr_dist;
        ((Actor *)obj)->flags2 = tmp;
        rec = tgt_records + idx;

        if (time <= 0x8FFFF && (((Actor *)obj)->flags & 0x20000)) {
            v = *(volatile int *)&D_800B84E0; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
            f = rec->flags;
            flags = f | 4;
            rec->flags = flags;
            if (v % 16 == ((Actor *)obj)->tgt / 4) {
                vec_bearing(obj + 0x24,
                              (char *)D_800BC790[0] + 0x24,
                              &rec->to_plr);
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
}

/* Angles from point a to point b (12-bit fixed point coordinates >> 11):
   out[0] the elevation, out[1] the heading, out[2] 0. */
void vec_angles_to(void *va, int *b, int *out) {
    int *a = va;
    int x0 = a[0] >> 11;
    int dx;
    int dz;
    int dy;
    int d;
    int r;
    dx = (b[0] >> 11) - x0;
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
        /* FAKE(block): a do-while (0) block, as a macro expands: dx gets the register order */
        do {
            if (dx >= 0)
                r += 0x800;
            else
                r -= 0x800;
        } while (0);
        out[1] = r;
    }
    out[2] = 0;
}

/* As vec_bearing, with a's frame built from its x and y angles only. */
void vec_bearing_noroll(Motion *a, VECTOR *b, Bearing *o)
{
    int m[4];
    short rot[3];
    Blk32 mat;
    int mag;
    int dx, dy, dz;
    int ax, az;
    int scale;

    rot[2] = 0;
    rot[0] = -a->rot.pitch;
    rot[1] = -a->rot.yaw;
    RotMatrix(rot, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&gte_identity);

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

    RotTrans(rot, m, &mag);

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
    RotMatrixY(angles[1], m);
    RotMatrixX(angles[0], m);
    RotMatrixZ(angles[2], m);
}

/* Camera-style look-at: from the position a (and its three rotation angles) to b, writes elevation, heading,
   roll and distance to o, like vec_bearing_noroll with a third rotation axis. */
void vec_bearing(void *pa, void *pb, void *po)
{
    Motion *a = (Motion *)pa;
    VECTOR *b = (VECTOR *)pb;
    Bearing *o = (Bearing *)po;
    int m[4];
    short rot[3];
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
    SetRotMatrix(&mat);
    SetTransMatrix(&gte_identity);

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

    RotTrans(rot, m, &mag);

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
    RotMatrixYXZ(sv, mat);

    SetRotMatrix(mat);
    mat[7] = 0;
    mat[6] = 0;
    mat[5] = 0;
    SetTransMatrix(mat);

    sv[0] = b[0] >> 11;
    sv[1] = b[1] >> 11;
    sv[2] = b[2] >> 11;
    RotTrans(sv, v3, out);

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
    if (p->goal_pitch < 0)
        spd = -spd;

    stv = p->st[a];
    switch (stv) {
    case 0:
        p->m.rot_rate.pitch = 0;
        p->turned_pitch = 0;
        p->st[a] = 1;
        break;
    case 1: {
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

        if (p->goal_pitch > 0)
            cond = p->turned_pitch < p->goal_pitch - spd * spd / 4;
        else
            cond = p->goal_pitch + spd * spd / 4 < p->turned_pitch;

        if (!cond) {
            p->st[a] = 2;
        } else if (abs(p->m.rot.pitch) > b - spd * spd / 4) {
            p->turned_pitch = p->goal_pitch;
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

        if (p->goal_pitch > 0) {
            if (d == 0 && p->turned_pitch >= p->goal_pitch) {
                p->st[a] = 0;
                return 1;
            }
        } else {
            if (d == 0 && p->goal_pitch >= p->turned_pitch) {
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
            p->goal_pitch = sp * lim / v;
        else
            p->goal_pitch = sp;
        ang = abs(ang);
        if (ang > 0x400)
            ang = 0x800 - ang;
        ang = 0x400 - ang;
        rate = rate * ang / 1024;
        if (rate <= 0)
            rate = 1;
        sp = p->goal_pitch;
        if (t3 - sp > 0)
            rate = -rate;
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
        if (mnv_level_pitch((int)p, rate)) {
            p->st[i] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* One step of levelling both roll (mnv_level_roll at rate c) and pitch
   (mnv_level_pitch at rate b); returns 1 when both are level. */
int mnv_level_attitude(int a, int b, int c) { int x = mnv_level_roll(a, c); return x & mnv_level_pitch(a, b); }

/* Levels the roll. Moves the angle at +0x3C by the rate at +0x4C, which is stepped toward a1
   (or toward +-3 when the angle is near zero), and wraps the angle to
   +-0x800. Returns 1 and clears both when the angle is within 3 of zero. */
int mnv_level_roll(int a0, int a1)
{
    int apos;
    int pos;
    int q;

    pos = ((Actor *)a0)->m.rot.roll;
    apos = abs(pos);

    if (apos < 4) {
        ((Actor *)a0)->m.rot_rate.roll = 0;
        ((Actor *)a0)->m.rot.roll = 0;
        return 1;
    }

    if (pos > 0)
        a1 = -a1;

    q = a1 * a1;
    q = q / 6;

    if (q < apos) {
        int m;
        pos = ((Actor *)a0)->m.rot_rate.roll;
        apos = pos - a1;
        m = abs(apos);
        if (m < 5)
            ((Actor *)a0)->m.rot_rate.roll = a1;
        else if (apos < 0)
            ((Actor *)a0)->m.rot_rate.roll = pos + 5;
        else
            ((Actor *)a0)->m.rot_rate.roll = pos - 5;
    } else if (a1 < 0) {
        int m;
        a1 = ((Actor *)a0)->m.rot_rate.roll;
        pos = a1 + 3;
        apos = -3;
        m = abs(pos);
        if (m < 3) {
            ((Actor *)a0)->m.rot_rate.roll = apos;
        } else if (pos >= 0)
            ((Actor *)a0)->m.rot_rate.roll = a1 - 3;
        else
            ((Actor *)a0)->m.rot_rate.roll = pos;
    } else {
        int m;
        a1 = ((Actor *)a0)->m.rot_rate.roll;
        pos = a1 - 3;
        apos = 3;
        m = abs(pos);
        if (m < 3) {
            ((Actor *)a0)->m.rot_rate.roll = apos;
        } else if (pos < 0)
            ((Actor *)a0)->m.rot_rate.roll = a1 + 3;
        else
            ((Actor *)a0)->m.rot_rate.roll = pos;
    }

    pos = ((Actor *)a0)->m.rot.roll + ((Actor *)a0)->m.rot_rate.roll;
    ((Actor *)a0)->m.rot.roll = pos;
    if (pos < -0x800)
        ((Actor *)a0)->m.rot.roll = pos + 0x1000;
    else if (pos >= 0x800)
        ((Actor *)a0)->m.rot.roll = pos - 0x1000;

    return 0;
}

/* Levels the pitch. Moves the value at +0x34 by the rate at +0x44, which is stepped toward a1
   scaled by the angle at +0x3C (or toward +-2 when a1 is small), and wraps the
   value to +-0x800. Sets bit 0x10000 in +0xA0; returns 1 and clears both when
   the value is within 3 of zero. */
int mnv_level_pitch(int a0, int a1)
{
    int apos;
    int pos;
    int ang;
    int q;

    pos = ((Actor *)a0)->m.rot.pitch;
    ang = ((Actor *)a0)->m.rot.roll;
    apos = abs(pos);

    if (apos < 4) {
        ((Actor *)a0)->m.rot_rate.pitch = 0;
        ((Actor *)a0)->m.rot.pitch = 0;
        ((Actor *)a0)->flags2 |= 0x10000;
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
        q = a1 * a1 / 4;
        if (q < apos) {
            pos = ((Actor *)a0)->m.rot_rate.pitch;
            ang = pos - a1;
            if (abs(ang) < 4)
                ((Actor *)a0)->m.rot_rate.pitch = a1;
            else if (ang < 0)
                ((Actor *)a0)->m.rot_rate.pitch = pos + 4;
            else
                ((Actor *)a0)->m.rot_rate.pitch = pos - 4;
        } else if (a1 < 0) {
            pos = ((Actor *)a0)->m.rot_rate.pitch;
            a1 = pos + 2;
            ang = -2;
            if (abs(a1) < 2)
                ((Actor *)a0)->m.rot_rate.pitch = ang;
            else if (a1 >= 0)
                ((Actor *)a0)->m.rot_rate.pitch = pos - 2;
            else
                ((Actor *)a0)->m.rot_rate.pitch = a1;
        } else {
            pos = ((Actor *)a0)->m.rot_rate.pitch;
            a1 = pos - 2;
            ang = 2;
            if (abs(a1) < 2)
                ((Actor *)a0)->m.rot_rate.pitch = ang;
            else if (a1 < 0)
                ((Actor *)a0)->m.rot_rate.pitch = pos + 2;
            else
                ((Actor *)a0)->m.rot_rate.pitch = a1;
        }
        a1 = ((Actor *)a0)->m.rot.pitch + ((Actor *)a0)->m.rot_rate.pitch;
        ((Actor *)a0)->m.rot.pitch = a1;
        if (a1 < -0x800)
            ((Actor *)a0)->m.rot.pitch = a1 + 0x1000;
        else if (a1 >= 0x800)
            ((Actor *)a0)->m.rot.pitch = a1 - 0x1000;
    }
    ((Actor *)a0)->flags2 |= 0x10000;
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

        if (p->goal_yaw > 0) {
            if (p->turned_yaw >= p->goal_yaw - sp * sp / 4)
                p->st[i] = 2;
        } else {
            if (p->goal_yaw + sp * sp / 4 >= p->turned_yaw)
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

        if (p->goal_yaw > 0) {
            if (dist == 0 && p->turned_yaw >= p->goal_yaw) {
                p->st[i] = 0;
                return 1;
            }
        } else {
            if (dist == 0 && p->goal_yaw >= p->turned_yaw) {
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

    if (((p->goal_yaw - p->turned_yaw) >= 0 ? (p->goal_yaw - p->turned_yaw) : -(p->goal_yaw - p->turned_yaw)) >= 0x2AB) {
        if (p->goal_yaw < 0)
            tgt = -tgt;
    } else {
        tgt = tgt * (p->goal_yaw - p->turned_yaw) / 682;
        if ((tgt >= 0 ? tgt : -tgt) < 0xAA) {
            tgt = 0xAA;
            if (p->goal_yaw < 0)
                tgt = -0xAA;
        }
    }
    v = tgt - p->m.rot.roll;
    p->goal_roll = tgt;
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
    if (p->goal_yaw < 0)
        dir = -dir;

    switch (p->st[idx]) {
    case 0:
        p->m.rot_rate.yaw = 0;
        p->turned_yaw = 0;
        p->st[idx] = 1;
        break;

    case 1:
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
            e = p->goal_yaw;
            if (e > 0 ? s < e - dir * dir / 4 : e + dir * dir / 4 < s)
                return 0;
        }
        p->st[idx] = 2;
        break;

    case 2:
        if (dir < 0) {
            c = p->m.rot_rate.yaw;
            x = c + 1;
            if (abs(x) <= 0) {
                dir = -1;
                goto set; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; the store written in this arm is not cross-jumped into the other arm's; the update gotos became returns) */
            } else if (x < 0) {
                p->m.rot_rate.yaw = x;
            } else {
                p->m.rot_rate.yaw = c - 1;
            }
        } else {
            c = p->m.rot_rate.yaw;
            x = c - 1;
            if (abs(x) <= 0) {
                dir = 1;
            set:
                p->m.rot_rate.yaw = dir;
            } else if (x < 0) {
                p->m.rot_rate.yaw = c + 1;
            } else {
                p->m.rot_rate.yaw = x;
            }
        }

        t = x;
        x = p->goal_yaw;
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

    p = (char *)(index * 2 + (u32)base);
    switch (*(short *)(p + 0xE4)) {
    case 0:
        t = ((Actor *)base)->goal_roll - ((Actor *)base)->m.rot.roll;
        ((Actor *)base)->m.rot_rate.pitch = 0;
        ((Actor *)base)->m.rot_rate.yaw = 0;
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->bank_yaw_rate = 0;
        ((Actor *)base)->turned_pitch = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->goal_roll = t;
        if (t < -0x800)
            ((Actor *)base)->goal_roll = t + 0x1000;
        else if (t >= 0x800)
            ((Actor *)base)->goal_roll = t - 0x1000;
        t = ((Actor *)base)->goal_roll;
        if (abs(t) > 0x400) {
            if (t < 0)
                ((Actor *)base)->goal_roll = -0x400;
            else
                ((Actor *)base)->goal_roll = 0x400;
        }
        ((Actor *)base)->st[index] = 1;
        break;

    case 1:
        {
        int t1 = ((Actor *)base)->turned_roll;
        if (t1 != 0) {
            if (abs(t1) >= abs(((Actor *)base)->goal_roll) - speed * speed / 4)
                speed = 0;
        }
        }
        if (((Actor *)base)->goal_roll < 0)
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
        d = ((Actor *)base)->goal_roll - ((Actor *)base)->turned_roll;
        if (d < 0)
            d = ((Actor *)base)->turned_roll - ((Actor *)base)->goal_roll;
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
            if (abs(t2) >= abs(((Actor *)base)->goal_pitch) - rate * rate / 4)
                rate = 0;
        }
        }
        if (((Actor *)base)->goal_pitch < 0)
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
        if (((Actor *)base)->hold_count == 0)
            ((Actor *)base)->st[index] = 2;
        else
            ((Actor *)base)->hold_count = ((Actor *)base)->hold_count - 1;
        break;

    case 2:
        *(short *)(p + 0xE4) = 0;
        return 1;
    }
    return 0;
}

/* Rolls through dir full turns (dir << 12 of roll, counted in 0x11C) with
   the roll rate at 0x4C ramped toward power; returns 1 in state 2 (used by
   mnv_roll). */
int mnv_roll_step(int base, int idx, int power, int dir)
{
    int t, spd, vel, ang, accel, diff, adiff, angle;

    switch (((Actor *)base)->st[idx]) {
    case 0:
        ((Actor *)base)->m.rot_rate.roll = 0;
        ((Actor *)base)->turned_roll = 0;
        ((Actor *)base)->st[idx] = 1;
        break;

    case 1:
        spd = power * power;

        t = ((Actor *)base)->turned_roll;
        vel = (t >= 0) ? t : -t;

        t = dir << 12;
        ang = (t >= 0) ? t : -t;

        if (vel >= ang - spd / 4)
            power = 0;

        if (dir < 0)
            power = -power;

        accel = ((Actor *)base)->m.rot_rate.roll;
        diff = accel - power;
        adiff = (diff >= 0) ? diff : -diff;

        if (adiff < 2)
            ((Actor *)base)->m.rot_rate.roll = power;
        else if (diff >= 0)
            ((Actor *)base)->m.rot_rate.roll = accel - 2;
        else
            ((Actor *)base)->m.rot_rate.roll = accel + 2;

        ((Actor *)base)->turned_roll = ((Actor *)base)->turned_roll + ((Actor *)base)->m.rot_rate.roll;
        angle = ((Actor *)base)->m.rot.roll + ((Actor *)base)->m.rot_rate.roll;
        ((Actor *)base)->m.rot.roll = angle;
        if (angle < -0x800)
            ((Actor *)base)->m.rot.roll = angle + 0x1000;
        else if (angle >= 0x800)
            ((Actor *)base)->m.rot.roll = angle - 0x1000;

        if (power == 0 && ((Actor *)base)->m.rot_rate.roll == 0)
            ((Actor *)base)->st[idx] = 2;
        break;

    case 2:
        ((Actor *)base)->st[idx] = 0;
        return 1;
    }

    return 0;
}
