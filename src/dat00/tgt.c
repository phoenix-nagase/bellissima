#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* tgt's .data, 0x800AB414-0x800AB42C. */
int ai_missile_kind_tbl[6] = { 0xFF000200, 0xE8000100, 0xD0000000, 0xE0020100, 0xD0010000, 0xC00100FF };

/* Returns 1 when object i of D_800BC790 is active (flag 0x100) and has hit
   points left (word 6, the player's health gauge for object 0). */
int tgt_alive(int i)
{
    int *p = D_800BC790[i];
    int r;

    if (!(((Actor *)p)->flags & 0x100))
        return 0;
    r = ((Actor *)p)->hp;
    if (r > 0)
        r = 1;
    else
        r = 0;
    return r;
}

/* Returns the index of the nearest entry of D_800BC790 (0..flt_placement_count) that
   has bits 0x140 set, f18 > 0, no 0xF0000 bit shared with p or bits, and a
   bit of kind, closer than dist by vec_distance; -1 if none. */
int tgt_find_nearest(void *p, int dist, int kind, int bits)
{
    int idx = -1;
    int best = dist;
    unsigned int i = 0;
    int type = kind;
    int mask = bits;
    int skip = ((Actor *)p)->flags & 0xF0000;
    int *q;
    int w;
    int t;
    int d;

    for (; i < flt_placement_count + 1; i++) {
        q = D_800BC790[i];
        w = ((Actor *)q)->flags;
        if ((w & 0x140) == 0x140 && ((Actor *)q)->hp > 0) {
            t = w & 0xF0000;
            if (!(t & (mask | skip)) && (type & w)) {
                d = vec_distance((int *)p + 9, q + 9);
                if (!(((Actor *)q)->flags & 0x20) || d <= D_800B8590) {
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
int tgt_nearest_enemy(int mask, int *out) {
    int best = -1;
    int minv = 0x7FFFFFFF;
    unsigned i;
    for (i = 2; i < flt_placement_count + 1; i++) {
        int *e = D_800BC790[i];
        int fl = ((Actor *)e)->flags;
        if ((fl & 0x20940) == 0x20940 && ((Actor *)e)->hp > 0 && (mask & fl)) {
            if ((fl & 0x20) && D_800B8590 < ((Actor *)e)->plr_dist) {
                continue;
            }
            if (((Actor *)e)->plr_dist < minv) {
                best = i;
                minv = ((Actor *)e)->plr_dist;
            }
        }
    }
    *out = minv;
    return best;
}

/* How a's pursuer (its TgtRecord's pursuer) stands: 3 when there is
   none, 2 when it targets another actor, else 0 while it has a missile in
   flight (its f14) and 1 when not. The state step turns 0 into evasion. */
int tgt_threat_state(char *a) {
    int id = ((Actor *)a)->tgt;
    TgtRecord *e = tgt_records + id;
    int v = e->pursuer;
    int *q;
    int r;
    if (v < 0) {
        r = 3;
    } else {
        q = D_800BC790[v];
        if (((Actor *)q)->target == id) {
            r = ((Actor *)q)->missiles_out <= 0;
        } else {
            r = 2;
        }
    }
    return r;
}

/* Picks a target for the actor list: first an entry of the 16-slot table at
   wpn_missiles that is in view of D_800BC790[0] (returns 0), else one of
   D_800BC790[2..] within range (returns 1), else the entry named by the first
   tgt_records record if close enough (returns 2); stores its key in *out
   (0x7FFFFFFF and return 3 when none). */
int tgt_player_threat(int *out)
{
    int work[12];
    int i;
    int t;
    int ret;
    int val;
    char *p;
    char *q;
    char *obj;
    TgtRecord *v;

    ret = 3;
    val = 0x7FFFFFFF;
    p = wpn_missiles;
    i = 0;
    for (; i < 16; i++, p += 0x60) {
        q = p + 0x44;
        if (!(*(int *)(q + 4) & 0x100))
            continue;
        if (*(int *)(q + 0x10) != 0)
            continue;
        vec_bearing_noroll((Motion *)p, (VECTOR *)((char *)D_800BC790[0] + 0x24), (Bearing *)work);
        if (abs(work[0]) >= 0xAB) continue;
        if (abs(work[1]) >= 0xAB) continue;
        vec_bearing_noroll((Motion *)((char *)D_800BC790[0] + 0x24), (VECTOR *)p, (Bearing *)work);
        if (abs(work[0]) >= 0xE4) continue;
        if ((unsigned)(abs(work[1]) - 0xE4) < 0x639) continue;
        *out = *(int *)(*(int *)q + 0xC);
        return 0;
    }
    for (i = 2; i < flt_placement_count + 1; i++) {
        obj = (char *)D_800BC790[i];
        if ((*(unsigned *)obj & 0x20300) != 0x20300)
            continue;
        if (((Actor *)obj)->hp <= 0)
            continue;
        if (((Actor *)obj)->target != 0)
            continue;
        v = tgt_records + i;
        if (abs(v->to_plr.pitch) >= 0xCD) continue;
        if ((unsigned)(abs(v->to_plr.yaw) - 0xCD) < 0x6AB) continue;
        vec_bearing_noroll((Motion *)((char *)D_800BC790[0] + 0x24), (VECTOR *)(obj + 0x24), (Bearing *)(work + 6));
        if (abs(work[6]) >= 0xCD) continue;
        if ((unsigned)(abs(work[7]) - 0x89) < 0x6AB) continue;
        *out = ((Actor *)obj)->plr_dist;
        return 1;
    }
    i = tgt_records->pursuer;
    if (i >= 0) {
        v = tgt_records + i;
        if (abs(v->to_plr.yaw) < 0x155) {
            t = v->to_plr.dist;
            if (t < 0x55F0) {
                val = t;
                ret = 2;
            }
        }
    }
    *out = val;
    return ret;
}

/* Position (1-based) of a in the list of actors attacking the player
   (tgt_player_attackers, tgt_attacker_max entries); 0 when a is not on it. */
int tgt_attacker_rank(char *a) {
    int i;
    int v = ((Actor *)a)->tgt;
    for (i = 0; i < tgt_attacker_max; i++) {
        if (v == tgt_player_attackers[i]) {
            return i + 1;
        }
    }
    return 0;
}

/* For actor slot a1 against the slot in field 0x8C of a0: slot 0 looks the
   latter up in tgt_player_attackers and returns 0 for the first entry, 1 for a later
   one, 2 when absent; another slot returns 0 when its record has no pursuers or
   its pursuer is the other's target, else 1 or 2 by comparing pursuers with
   the limit chosen by the flags of D_800BC790[a1]. Negative a1 gives 2. */
int tgt_attack_role(void *a0v, int a1)
{
    int a0 = (int)a0v;
    short f;
    int *q;
    TgtRecord *pt;
    TgtRecord *pe;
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

    f = ((Actor *)a0)->tgt;
    q = D_800BC790[a1];
    pt = tgt_records + f;
    pe = tgt_records + a1;
    t1 = pe->pursuers;

    if (a1 == 0) {
        i = 0;
        key = f;
        if (n < tgt_attacker_max) {
            n = tgt_attacker_max;
            p = tgt_player_attackers;
            for (; i < n; i++, p++) {
                if (key == *p) {
                    r = i + 1;
                    goto check; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; r = 0 before the search with break instead differs (pass 2: kept; the check block copied into the found arm is 8 bytes short) */
                }
            }
        }
        r = 0;
    check:
        n = tgt_attacker_max;
        if (r == 0)
            return 2;
        if (n < r)
            return 2;
        return r != 1;
    }

    if (t1 == 0)
        return 0;

    if (pe->pursuer != pt->target) {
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

/* Returns p's pursuer when it is behind p (its to_tgt.dist up to 30000,
   hdg_diff and the to_tgt angles small), else -1; 0 when p is record
   tgt_player_tailing and its plr_dist is below 30000. */
int tgt_tailer(Actor *p) {
    TgtRecord *e = tgt_records + p->tgt;
    TgtRecord *t;
    int i;
    if (tgt_player_tailing == p->tgt && p->plr_dist < 30000)
        return 0;
    i = e->pursuer;
    if (i >= 0) {
        t = tgt_records + i;
        if (t->to_tgt.dist > 30000)
            return -1;
        if (abs(t->hdg_diff) >= 0x2E4)
            return -1;
        if (abs(t->to_tgt.pitch) >= 0xFB)
            return -1;
        if (abs(t->to_tgt.yaw) < 0xFB)
            return i;
    }
    return -1;
}

// name?: tgt_stub (returns 1 and has no caller; purpose unknown)
int func_8005A394(void) { return 1; }

/* Builds a segment from s1's position to object idx's, the far end led by
   that object's velocity, and submits it. */
void ai_fire_gun_lead(char *s1, int idx, int flag)
{
    int a[4];
    int c[22];
    int b[4];
    int sid;
    char *t0;
    TgtRecord *base;
    int n;

    sid = ((Actor *)s1)->tgt;
    t0 = (char *)D_800BC790[idx];

    *(Quad *)a = *(Quad *)(s1 + 0x24);
    *(Quad *)b = *(Quad *)(t0 + 0x24);

    base = tgt_records + sid;

    n = abs(base->to_tgt.dist) >> 10;
    if (n >= 6)
        n = 5;

    b[0] += ((Actor *)t0)->m.vel.vx << n;
    b[1] += ((Actor *)t0)->m.vel.vy << n;
    b[2] += ((Actor *)t0)->m.vel.vz << n;

    vec_angles_to(a, b, c);

    if (flag != 0)
        c[1] = (c[1] & 0xFFE0) | 0x100;

    c[8] = 0;
    obj_velocity_from_angles(a);
    wpn_spawn_bullet(s1, (char *)a, (char *)a, 0);
}

/* Launches a missile of kind ai_missile_kind_tbl[j] from p at object i, aimed by
   vec_angles_to, with the launch sound. */
void ai_fire_missile_at(char *p, int i, int j) {
    V16 v;
    int m[22];
    v = *(V16 *)(p + 0x24);
    vec_angles_to(&v, (int *)((char *)D_800BC790[i] + 0x24), m);
    m[8] = 0xC000;
    obj_velocity_from_angles(&v);
    wpn_spawn_missile(p, &v, p + 0x24, (i & 0xFF) | ai_missile_kind_tbl[j]);
    snd_play_at(0x20, 0x30, p + 0x24);
}

/* As ai_fire_missile_at with the elevation raised by 0xAA (at most 0x355)
   and the fixed kind 0xFF000300. */
void ai_fire_missile_lofted(char *p, int i) {
    V16 v;
    int m[22];
    v = *(V16 *)(p + 0x24);
    vec_angles_to(&v, (int *)((char *)D_800BC790[i] + 0x24), m);
    m[0] += 0xAA;
    if (m[0] >= 0x356) m[0] = 0x355;
    m[8] = 0x1800;
    obj_velocity_from_angles(&v);
    wpn_spawn_missile(p, &v, p + 0x24, (i & 0xFF) | 0xFF000300);
    snd_play_at(0x20, 0x30, p + 0x24);
}

#define AP ((Actor *)arg)
/* Rotates v by the actor's angles into out. */
static inline void RotateOffset(Actor *a, V16 *v, int *out)
{
    short r[4];
    int m[8];
    int flag;

    r[0] = a->m.rot.pitch;
    r[1] = a->m.rot.yaw;
    r[2] = a->m.rot.roll;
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

    P.pos[0] = a->m.pos.vx + (P.vec90[0] << 11);
    P.pos[1] = a->m.pos.vy + (P.vec90[1] << 11);
    P.pos[2] = a->m.pos.vz + (P.vec90[2] << 11);
    vec_angles_to(P.pos, target, P.out38);

    P.loc58 = -a->m.speed * 2;
    obj_velocity_from_angles(P.pos);

    temp = D_800B84E0 + a->tgt;
    if (temp % 6 != 0)
        wpn_spawn_bullet((char *)a, (char *)P.pos, (char *)P.pos, 0x1A);
    else
        wpn_spawn_bullet((char *)a, (char *)P.pos, (char *)P.pos, 1);
}

/* Actor fire check: picks a target (slot 0 when flag 0x20000 is set and
   tgt_range_band allows it, else the record's linked slot), requires it to be
   within the aiming window, runs the countdown at +0xCC and on every third
   tick spawns a shot from the offset v towards the target. Returns 1 when
   the target was in the window. */
int ai_fire_mounted_gun(void *arg, V16 *v)
{
    int idx = -1;
    TgtRecord *base;
    int a;
    struct {
        short sp10[4];
        char pad0[0x10];
    } L;

    if (flt_phase != 1)
        return 0;

    base = tgt_records + ((Actor *)arg)->tgt;

    if (AP->flags & 0x20000) {
        if (tgt_range_band((((Actor *)arg)->plr_dist * 70) / 100) == 0)
            idx = 0;
    }

    if (idx < 0) {
        if (base->pursuer >= 0) {
            TgtRecord *other = tgt_records + base->pursuer;
            if (tgt_range_band(other->to_tgt.dist) == 0)
                idx = base->pursuer;
        }
        if (idx < 0)
            return 0;
    }

    vec_local_angles(&AP->m.rot.pitch, &AP->m.pos.vx, &((Actor *)D_800BC790[idx])->m.pos.vx, L.sp10);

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
        cc = ((Actor *)arg)->gun_timer;
        if (cc != 0)
            ((Actor *)arg)->gun_timer = cc - 1;
        else
            ((Actor *)arg)->gun_timer = t;

        if (((Actor *)arg)->gun_timer < 0x1A) {
            temp = D_800B84E0 + ((Actor *)arg)->tgt;
            if (temp % 3 != 0)
                return 1;

            FireAt(AP, v, &((Actor *)D_800BC790[idx])->m.pos.vx);
        }
        return 1;
    }
}

/* Aircraft gun: while p's target record has a target graded 0, runs
   the countdown at +0xCC and fires bullets (wpn_spawn_bullet) on alternate
   ticks below 6. Returns 1 while firing. */
int ai_fire_gun(char *p) {
    TgtRecord *e;
    int c, v;
    if (flt_phase != 1) return 0;
    e = tgt_records + ((Actor *)p)->tgt;
    if (e->target < 0) return 0;
    if (e->grade != 0) return 0;
    c = ((Actor *)p)->gun_timer;
    ((Actor *)p)->gun_timer = c ? c - 1 : 15;
    if (((Actor *)p)->gun_timer < 6) return 1;
    v = D_800B84E0 + ((Actor *)p)->tgt;
    if (v & 1) {
        char *q = p + 0x24;
        if (v & 3) wpn_spawn_bullet(p, q, q, 0); else wpn_spawn_bullet(p, q, q, 1);
    }
    return 1;
}

/* Aircraft missile: with a target graded below 2 and fewer than two missiles
   in flight (f14), counts down fD0 and then launches the kind from s's
   D_800B8138 record at the target (wpn_spawn_missile), raising the missile
   alert (message 2) when the target is the player. Returns 1 on a launch. */
int ai_fire_missile(Actor *s, int a1)
{
    TgtRecord *s1;
    char *q;

    if (flt_phase != 1)
        return 0;

    s1 = tgt_records + s->tgt;
    q = (char *)(D_800B8208 + 28 * s->weapon);

    if (s1->target < 0)
        return 0;

    if (s1->grade >= 2) {
        if (s->missiles_out == 0) {
            if (a1)
                s->reload = *(unsigned short *)(q + 0x12);
            else
                s->reload = 0;
            return 0;
        }
        if (a1)
            s->reload = *(unsigned short *)(q + 0x14);
        else
            s->reload = 0x2D;
        return 0;
    }

    if (s->missiles_out >= 2)
        return 0;

    if (s->reload != 0) {
        s->reload = s->reload - 1;
        return 0;
    }

    if (a1)
        s->reload = *(unsigned short *)(q + 0x14);
    else
        s->reload = 0x2D;

    if ((s1->target | s->missiles_out) == 0)
        hud_msg_post(2);

    if (s->tgt == D_800B86DC && s->missiles_out == 0)
        hud_msg_post_wingman(0x1F);

    {
        AiAcSpec *p2;
        int v;
        char *p;

        p2 = D_800B8138 + s->spec;
        v = p2->missile;
        p = (char *)s + 0x24;
        wpn_spawn_missile((char *)s, p, p,
                      (unsigned char)s1->target | ai_missile_kind_tbl[v]);
        snd_play_at(0x20, 0x30, p);
    }

    return 1;
}

/* Returns 1 when the target of p's record has no pursuer. */
int tgt_target_unclaimed(char *p) {
    TgtRecord *b = tgt_records;
    TgtRecord *e = b + ((Actor *)p)->tgt;
    b += e->target;
    return (unsigned int)b->pursuer >> 31;
}

/* Makes i a's target (lock time reset) and counts a in i's pursuers; a
   claims i (its pursuer) when nobody has, returning 1. */
int tgt_set_target(char *a, int i) {
    TgtRecord *b = tgt_records;
    TgtRecord *e = b + ((Actor *)a)->tgt;
    TgtRecord *t;
    int v;
    e->target = i;
    e->lock_time = 0;
    t = b + i;
    t->pursuers += 1;
    v = t->pursuer;
    if (v < 0 || v == ((Actor *)a)->tgt) {
        t->pursuer = ((Actor *)a)->tgt;
        return 1;
    }
    return 0;
}

/* Makes a the player's target and counts the player in a's pursuers; when
   a's pursuer is none or the player it is set to 0 and 1 is returned. */
int tgt_set_player_target(int a) {
    TgtRecord *b = tgt_records;
    TgtRecord *t;
    int v;
    b->target = a;
    t = b + a;
    t->pursuers += 1;
    v = t->pursuer;
    if (v < 0 || v == 0) {
        t->pursuer = 0;
        return 1;
    }
    return 0;
}

/* Drops a's target: clears Actor.target and the record's target, uncounts
   a from the target's pursuers and releases its claim. */
int tgt_clear_target(char *a) {
    TgtRecord *b = tgt_records;
    TgtRecord *e = b + ((Actor *)a)->tgt;
    TgtRecord *t;
    int v = e->target;
    ((Actor *)a)->target = -1;
    e->target = -1;
    e->lock_time = 0;
    t = b + v;
    t->pursuers -= 1;
    if (t->pursuer == ((Actor *)a)->tgt) {
        t->pursuer = -1;
    }
    return 1;
}

/* Drops the player's target (record 0), as tgt_clear_target. */
void tgt_clear_player_target(void) {
    TgtRecord *b = tgt_records;
    int i = b->target;
    if (i >= 0) {
        TgtRecord *e = b + i;
        if (e->pursuer == 0) {
            e->pursuer = -1;
        }
        e->pursuers -= 1;
        b->target = -1;
    }
}

/* Combines the differences of two pairs of angles into one signed measure. */
int tgt_angle_diff(int *p, int *q)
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

/* Updates p's entry in the tgt_records table: the bearing to its target, hdg_diff,
   the target index in Actor.target when within range (else -1), and the
   grade. Returns the target index. */
int tgt_update(char *p, int a1, int a2)
{
    TgtRecord *e;
    int *q;
    int dx, dy, t, z, s2, lim, r, v;

    e = tgt_records + ((Actor *)p)->tgt;
    e->flags |= 1;
    e->lock_time += a1;
    q = D_800BC790[e->target];

    if (a2 != 0) {
        lim = 0xE3;
        vec_bearing(p + 0x24, (char *)q + 0x24, &e->to_tgt);

        dx = ((Actor *)p)->m.rot.pitch - ((Actor *)q)->m.rot.pitch;
        dy = ((Actor *)p)->m.rot.yaw - ((Actor *)q)->m.rot.yaw;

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

        if (((Actor *)p)->tgt == D_800B86DC && abs(e->to_tgt.yaw) < 0x11C &&
            e->to_tgt.dist <= 0x88B7 && D_800BC8B8[0] != e->target) {
            D_800BC8B8[0] = e->target;
            hud_msg_post_wingman(0x1E);
        }
    } else {
        lim = 0x133;
        s2 = 0;
        vec_bearing(p + 0x24, (char *)q + 0x24, &e->to_tgt);
    }

    e->hdg_diff = s2;

    if (e->to_tgt.dist > 0 && (a2 ? e->to_tgt.dist <= 0x4000 : e->to_tgt.dist <= 0x5000) &&
        abs(e->to_tgt.pitch) < 0x156 && abs(e->to_tgt.yaw) < 0x156 &&
        (unsigned)(abs(s2) - 0x38F) >= 0xE3)
        r = e->target;
    else
        r = -1;

    ((Actor *)p)->target = r;
    if (r >= 0 && e->to_tgt.dist <= 0x1A00 && (unsigned)(abs(s2) - 0x2E4) >= 0x239) {
        e->grade = 0;
    } else {
        if (r >= 0 && (v = e->to_tgt.dist, a2 ? v <= 0x3800 : v <= 0x4700) &&
            abs(e->to_tgt.pitch) <= lim && abs(e->to_tgt.yaw) <= lim &&
            (unsigned)(abs(s2) - 0x13F) >= 0x583)
            e->grade = 1;
        else if (abs(e->to_tgt.dist) <= 0x8000)
            e->grade = 2;
        else if (abs(e->to_tgt.dist) <= 0x10000)
            e->grade = 3;
        else
            e->grade = 4;
    }
    return e->target;
}

/* The player's tgt_update: the bearing to the target and hdg_diff, graded
   by the distance into grade. */
int tgt_update_player(void)
{
    TgtRecord *base;
    int *obj0;
    int *obj;
    int dx, dy, t, z, ret;

    base = tgt_records;
    obj0 = D_800BC790[0];
    base->flags |= 1;
    obj = D_800BC790[base->target];

    vec_bearing((char *)obj0 + 0x24, (char *)obj + 0x24, &base->to_tgt);

    dy = ((Actor *)obj)->m.rot.pitch - ((Actor *)obj0)->m.rot.pitch;
    dx = ((Actor *)obj)->m.rot.yaw - ((Actor *)obj0)->m.rot.yaw;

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

    base->hdg_diff = ret;

    if ((unsigned)(base->to_tgt.dist - 1) < 0xE00 && abs(ret) < 0x155) {
        base->grade = 0;
    } else if ((unsigned)(base->to_tgt.dist - 1) < 0x3200 && abs(ret) < 0x155) {
        base->grade = 1;
    } else if (abs(base->to_tgt.dist) > 0xA0000) {
        base->grade = 4;
    } else {
        base->grade = 3;
    }
    return base->target;
}

/* Grades the magnitude of a into five bands, 0 to 4. */
int tgt_range_band(int a) {
    a = abs(a);
    if (a <= 0x1000) return 0;
    if (a <= 0x3000) return 1;
    if (a <= 0x6000) return 2;
    if (a <= 0x10000) return 3;
    return 4;
}

/* Lock time of a's pursuer when the pursuer
   targets a; -1 otherwise. */
int tgt_pursuer_time(char *a) {
    int id = ((Actor *)a)->tgt;
    TgtRecord *b = tgt_records;
    TgtRecord *e = b + id;
    e = b + e->pursuer;
    if (e->target != id) {
        return -1;
    }
    return e->lock_time;
}

/* Steps p->unk10C towards a1 by a2, the step scaled by the band of
   p->unk54, and flags p when the value changed. */
int ai_step_speed(Actor *p, int a1, int a2, int a3)
{
    int n;
    int diff;
    int d;

    n = p->base_speed;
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
