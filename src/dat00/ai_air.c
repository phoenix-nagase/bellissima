#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/ai.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* Clears the state shorts below depth d, the step words at 0xE4 and the three
   words at 0x114. */
#define RESETA(d) { int j; for (j = (d) + 1; j < 6; j++) self->a[j] = 0; \
    for (j = 3; j >= 0; j--) self->st[j] = 0; \
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }

/* Sets level i of the actor's state stack to v and clears the deeper levels,
   the four step words and the three motion words. */
inline void ai_set_state(Actor *p, int i, int v) {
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

/* Moves the position at p by its x and z velocity, puts y on the ground when
   flag is set, and slows the speed at p[0x30 / 4] by 0x80. No caller: it is
   expanded in ai_surface_update. */
inline void obj_move_xz(int *p, int flag) {
    /* PERFRAME(step): a surface actor moves by its x and z velocity each
       step and loses 0x80 of speed a step. */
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

/* Stores in the record for object p the offset between its transformed point and the object position. */
void obj_map_offset(int *p) {
    int a[3];
    int b[26];
    MapObj *e;
    MapObjKind *t;
    int id = ((Actor *)p)->map_obj;
    if (id >= 0) {
        t = flt_map_obj_kinds + ((Actor *)p)->map_obj_kind;
        e = map_objs + id;
        a[0] = t->rot_x;
        a[1] = t->rot_y;
        a[2] = 0;
        obj_place_relative(&((Actor *)p)->m.pos.vx, &((Actor *)p)->map_ofs_x, a, b);
        e->ofs.w[0] = b[0] - ((Actor *)p)->m.pos.vx;
        e->ofs.w[1] = b[1] - ((Actor *)p)->m.pos.vy;
        e->ofs.w[2] = b[2] - ((Actor *)p)->m.pos.vz;
    }
}

/* The body of obj_map_offset with the position passed in. */
static inline void map_offset_at(int *p, int *pos) {
    int a[3];
    int b[26];
    MapObj *e;
    MapObjKind *t;
    int id = ((Actor *)p)->map_obj;
    if (id >= 0) {
        t = flt_map_obj_kinds + ((Actor *)p)->map_obj_kind;
        e = map_objs + id;
        a[0] = t->rot_x;
        a[1] = t->rot_y;
        a[2] = 0;
        obj_place_relative(pos, &((Actor *)p)->map_ofs_x, a, b);
        e->ofs.w[0] = b[0] - ((Actor *)p)->m.pos.vx;
        e->ofs.w[1] = b[1] - ((Actor *)p)->m.pos.vy;
        e->ofs.w[2] = b[2] - ((Actor *)p)->m.pos.vz;
    }
}

/* Sets the x and z velocity of object p from its heading (f38) and speed (f54 >> 5), then stores the offset to its transformed point as obj_map_offset does. */
inline void obj_velocity_from_heading(int *p) {
    int ang = ((Actor *)p)->m.rot.yaw;
    int s = ((Actor *)p)->m.speed >> 5;
    int x, z;
    int *pos = &((Actor *)p)->m.pos.vx;
    x = rsin(ang) * s >> 6;
    z = rcos(ang) * s >> 6;
    ((Actor *)p)->m.vel.vx = x;
    ((Actor *)p)->m.vel.vz = z;
    map_offset_at(p, pos);
}

/* Picks and runs a falling death: death_spin_dive, death_glide, death_spiral
   or death_blowup. When state a[a] of p is 0, picks
   1..4 from flt_phase_time (2 when f18 is 0) and clears the later states; then
   runs the handler of that state. Returns the handler's result, or 1 for a
   state without one. */
int death_pick_fall(Actor *p, int a)
{
    int i;

    if (p->a[a] == 0) {
        /* PERFRAME(chance): the way it falls is picked from the phase's
           step count, as a random number: at another rate the same moment
           has another count. */
        p->a[a] = (flt_phase_time & 3) + 1;

        for (i = a + 1; i < 6; i++)
            p->a[i] = 0;

        for (i = 3; i >= 0; i--)
            p->st[i] = 0;

        p->turned_pitch = 0;
        p->turned_yaw = 0;
        p->turned_roll = 0;

        if (p->hp == 0)
            p->a[a] = 2;
    }

    switch (p->a[a]) {
    case 1:
        return death_spin_dive(p);
    case 2:
        return death_glide(p);
    case 3:
        return death_spiral(p);
    case 4:
        return death_blowup(p, 0);
    default:
        return 1;
    }
}

/* Like death_pick_fall: when state a[a] of p is 0, picks death_blowup,
   death_roll or (flag 0x2000, or by model 0x26-0x2F) death_chain_blasts
   from flt_phase_time, then runs it. Returns the handler's result, or 1
   for a state without one. The first Japanese release tests hp 0 instead
   of the flag. */
int death_pick_blast(Actor *p, int a) {
    int i;

    if (p->a[a] == 0) {
        /* PERFRAME(chance): the way it blows up is picked from the phase's
           step count (here and at the & 1 below). */
        p->a[a] = flt_phase_time % 3 + 1;

        for (i = a + 1; i < 6; i++)
            p->a[i] = 0;

        for (i = 3; i >= 0; i--)
            p->st[i] = 0;

        p->turned_pitch = 0;
        p->turned_yaw = 0;
        p->turned_roll = 0;

#ifdef REGION_JPN
        if (p->hp == 0)
            p->a[a] = 3;
#else
        if (p->flags & 0x2000)
            p->a[a] = 3;
#endif

        p->a[a + 1] = -1;

        if (((Actor *)p)->model == 0x28)
            p->a[a + 1] = 0;
        if (((Actor *)p)->model == 0x26)
            p->a[a + 1] = 1;
        if (((Actor *)p)->model == 0x2E)
            p->a[a + 1] = 2;
        if (((Actor *)p)->model == 0x2C)
            p->a[a + 1] = 3;
        if (((Actor *)p)->model == 0x2F)
            p->a[a + 1] = 4;
        if (((Actor *)p)->model == 0x27)
            p->a[a + 1] = 5;

        if (p->a[a + 1] < 0)
            p->a[a] = (flt_phase_time & 1) + 1;
    }

    switch (p->a[a]) {
    case 1:
        return death_blowup(p, 1);
    case 2:
        return death_roll(p);
    case 3:
        return death_chain_blasts(p, p->a[a + 1]);
    default:
        return 1;
    }
}

/* Destruction sequence of an actor in mode 1 (the short at 0xA8): state 0
   does the one-time setup, then each of states 1 to 3 runs the death_ step
   (blast, fall, burn) its 8-byte entry in death_specs names and moves on once
   that step reports done. Returns 1 when all are done, 0 while waiting.
   Japan also holds the actor for 45 frames at the setup. */
int death_update(Actor *self)
{
    int r = 1;
    int i = 0;
    DeathSpec *e = (DeathSpec *)(death_specs + self->s9C * 8);
    TgtRecord *t;
    int a, b;

    switch (self->a[i]) {
    case 0:
        t = tgt_records + self->tgt;
        if (t->target >= 0)
            tgt_clear_target((char *)self);
        debrief_log_kill(self);
        /* The wingman's call 0x20: it killed an actor that was not the
           player's target. */
        if (flt_wingman_obj >= 0 && t->pursuer == flt_wingman_obj
            && tgt_records->target != self->tgt) {
            hud_msg_post_wingman(0x20);
        } else if ((self->flags & 0x22000) == 0x22000 && self->ai_kind != 5) {
            if (self->flags & 1) {
                if (self->s90 >= 5) {
                    b = 0x10;
                    a = 6;
                } else {
                    Three x = { 15, 16, 17 };
                    Three y = { 7, 6, 6 };
                    short k = self->tgt % 3;
                    b = x.v[k];
                    a = y.v[k];
                }
            } else {
                int c[4];
                c[0] = 0x10;
                c[1] = 0x11;
                c[2] = 6;
                c[3] = 6;
                b = c[self->tgt & 1];
                a = c[(self->tgt & 1) + 2];
            }
            hud_banner_post(a);
            hud_msg_post(b);
        }
        if (self->tgt == flt_wingman_obj)
            hud_msg_post_wingman(0x22);
        if (self->tgt == flt_ace_obj && (flt_phase & 1)) {
            game_state->events |= 1;
            if (flt_mission == 0x1F)
                evt_msg_accomplished[0] = 0;
        }
#ifdef REGION_JAPAN
        /* PERFRAME(timer): Japan holds the actor 45 steps (1.5 s), counted
           down at the end of this function. */
        self->hold_count = 45;
#endif
        if (self->evt >= 0)
            evt_run(self->evt);
        { int s = 1;
        self->flags &= ~0x890;
        self->a[i] = s; }
        RESETA(i);
    case 1:
        switch (e->blast) {
        case 1:
            r = death_blast_quick(self, e->blast_size);
            break;
        case 2:
            r = death_blast_scatter(self, e->blast_size);
            break;
        case 3:
            r = death_blast_column(self, e->blast_size);
            break;
        case 4:
            r = death_blast_spread(self, e->blast_size);
            break;
        }
        if (r == 0)
            break;
        if (e->lod != 0xFF && self->lod_slot != e->lod) {
            self->lod_slot = e->lod;
            self->flags2 |= 8;
        }
        { int s = 2;
        self->flags |= 0x100000;
        self->a[i] = s; }
        RESETA(i);
    case 2:
        switch (e->fall) {
        case 1:
            switch (self->ai_kind) {
            case 1:
                r = death_pick_fall(self, 1);
                break;
            case 2:
            case 3:
            case 4:
                r = death_pick_blast(self, 1);
                break;
            case 5:
                r = death_spin_drop(self);
                break;
            default:
                r = death_blowup(self, 0);
                break;
            }
            break;
        case 2:
            r = death_toss(self);
            break;
        }
        if (r == 0)
            break;
        self->c88 = 3;
        { int s = 3;
        self->flags |= 0x4000000;
        self->a[i] = s; }
        RESETA(i);
    case 3:
        if (e->burn_fx != 0)
            r = death_burn((char *)self, e->burn_frames, e->burn_scale, e->burn_fx);
        if (r == 0)
            break;
        { int s = 4;
        self->a[i] = s; }
        RESETA(i);
    case 4:
        if (r == 0)
            break;
        if (self->flags2 & 8)
            break;
        if (self->flags & 0x200000)
            /* PERFRAME(timer): the mode's step count at the end of the
               sequence: flt_update brings the actor back 0x64 steps later. */
            self->state_timer = sys_frame_count;
        else
            self->state_timer = 0x7FFFFFFF;
        self->flags &= ~0x300;
        return 1;
    }
    if (self->hold_count != 0 && sys_paused == 0) {
        if (--self->hold_count <= 0)
            self->flags |= 0x4000000;
    }
    return 0;
}

/* Inserts the actor into the sorted tables tgt_tail_cands and tgt_near_cands, keyed
   by its to_plr.dist in its tgt_records record, when it is within range. */
int tgt_rank_candidate(Actor *p, int a)
{
    TgtRecord *e;
    int f;
    int s0;
    char *b;
    int found;
    int i;

    e = tgt_records + ((Actor *)p)->tgt;
    f = e->flags;
    f &= 4;
    e->flags = f;
    if (f == 0)
        RETURN_UNSET;

    s0 = e->to_plr.dist;
    b = (char *)obj_table[0];
    found = 0;

    if (s0 <= 0) {
        if ((a & 2) && s0 > tgt_player_tailing_key) {
            int d = e->to_plr.pitch;
            if (d < 0)
                d = -d;
            if (d < 0x200) {
                d = e->to_plr.yaw;
                if (d < 0)
                    d = -d;
                if (d >= 0x601) {
                    d = tgt_angle_diff((int *)((char *)p + 0x34), (int *)(b + 0x34));
                    if (d < 0)
                        d = -d;
                    if (d < 0x271) {
                        tgt_player_tailing_next = ((Actor *)p)->tgt;
                        tgt_player_tailing_key = s0;
                        found = 1;
                    }
                }
            }
        }
    } else {
        if (a & 1) {
            int d = e->to_plr.pitch;
            if (d < 0)
                d = -d;
            if (d < 0x1B0) {
                d = e->to_plr.yaw;
                if (d < 0)
                    d = -d;
                if (d < 0x1B0) {
                    d = tgt_angle_diff((int *)((char *)p + 0x34), (int *)(b + 0x34));
                    if (d < 0)
                        d = -d;
                    if (d < 0x3C7) {
                        int k = 0;
                        if (found < tgt_attacker_max) {
                            for (; k < tgt_attacker_max; k++) {
                                if (s0 < tgt_tail_cand_keys[k]) {
                                    int j;
                                    for (j = tgt_attacker_max - 1; j > k; j--)
                                        tgt_tail_cands[j] = tgt_tail_cands[j - 1];
                                    tgt_tail_cands[k] = ((Actor *)p)->tgt;
                                    tgt_tail_cand_keys[k] = s0;
                                    found = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (found == 0 && (a & 1)) {
        int av;
        for (i = 0; i < tgt_attacker_max; i++) {
            av = abs(s0);
            if (av < tgt_near_cand_keys[i]) {
                int j;
                for (j = tgt_attacker_max - 1; j > i; j--)
                    tgt_near_cands[j] = tgt_near_cands[j - 1];
                tgt_near_cands[i] = ((Actor *)p)->tgt;
                tgt_near_cand_keys[i] = av;
                break;
            }
        }
    }
    FELL_OFF(0);
}

/* Picks the actor's next top-level state from tgt_find_nearest's target and
   tgt_attack_role: 3 or 2 (with fB4 from its ai_pilot_specs entry and
   tgt_set_target), or 7 with no target. Returns 0 if the actor is already in
   that state, otherwise enters it and returns 1. */
int ai_pick_attack_state(Actor *self)
{
    AiPilotSpec *tbl = ai_pilot_specs + self->weapon;
    int r;
    int st;

    if ((unsigned short)(self->a[0] - 2) < 2)
        tgt_clear_target((char *)self);

    if (self->flags & 0x10000) {
        r = tgt_find_nearest(self, 0xEA60, 1, 0x40000);
    } else {
        if (tgt_attacker_rank((char *)self) != 0)
            r = 0;
        else
            r = tgt_find_nearest(self, 0xEA60, 1, 0);
    }

    if (r < 0 || (self->flags & 0x40000))
        st = 2;
    else
        st = tgt_attack_role(self, r);

    if (!(self->flags & 0x10000) && self->flags2 < 0)
        st = 2;

    switch (st) {
    case 0: {
        int s;
        /* PERFRAME(timer): state_timer, the steps a state lasts: from the
           pilot's ai_pilot_specs entry (attack_time, support_time,
           evade_time, break_time, all in steps) or 0x5A (3 s) for
           loitering. The steps count it down. */
        self->state_timer = tbl->attack_time;
        tgt_set_target((char *)self, r);
        s = 3;
        if (self->a[0] == s)
            return 0;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    case 1: {
        int s;
        self->state_timer = tbl->support_time;
        tgt_set_target((char *)self, r);
        s = 2;
        if (self->a[0] == s)
            return 0;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    case 2: {
        int s = 7;
        self->state_timer = 0x5A;
        if (self->a[0] == s)
            return 0;
        self->c8A = 1;
        self->speed_scale_fx = 0x1000;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    }
    return 1;
}

/* Mode 2 step of class 1 actors (fighters: they attack with ai_fire_gun,
   ai_fire_missile and ai_attack_maneuvers).
   Steps an actor's top-level state (the short at 0xA8): tgt_threat_state's result
   selects state 5 or 6, states 2, 3, 4 and 6 with a negative 0xA0 enter 7, a
   count at 0xC8 past the type's limit enters 4, and each of states 1 to 7 hands
   over to ai_pick_attack_state when its step reports done. */
void ai_fighter_step(Actor *self)
{
    int i = 0;
    TgtRecord *t = tgt_records + self->tgt;
    AiPilotSpec *tbl = ai_pilot_specs + self->weapon;
    int f = t->target;
    int r;

    if (!(self->flags2 & 1)) {
        if (self->a[0] != 0 && self->flags2 >= 0) {
            switch (tgt_threat_state((char *)self)) {
            case 0: {
                int s = 5;
                if (self->a[0] == s)
                    break;
                if ((unsigned short)(self->a[0] - 2) < 2)
                    tgt_clear_target((char *)self);
                self->target = -1;
                self->a[0] = s;
                RESETA(0);
                break;
            }
            case 1:
                break;
            case 2: {
                int s = 6;
                if (self->a[0] == s)
                    break;
                if (self->a[0] == 4)
                    break;
                if (!(self->flags & 0x20000))
                    break;
                /* PERFRAME(timer): the steps the pursuer has been behind,
                   against the pilot's pursued_max. */
                if (tgt_pursuer_time((char *)self) > tbl->pursued_max) {
                    int v;
                    if ((unsigned short)(self->a[0] - 2) < 2)
                        tgt_clear_target((char *)self);
                    self->target = -1;
                    v = tbl->evade_time;
                    self->a[0] = s;
                    self->state_timer = v;
                    RESETA(0);
                }
                break;
            }
            }
        }
        if (((unsigned short)(self->a[i] - 2) < 2 || self->a[i] == 4 || self->a[i] == 6)
            && self->flags2 < 0) {
            if ((unsigned short)(self->a[i] - 2) < 2)
                tgt_clear_target((char *)self);
            self->target = -1;
            self->state_timer = 0x5A;
            self->c8A = 1;
            self->speed_scale_fx = 0x1000;
            self->a[0] = 7;
            RESETA(0);
        } else if (self->flags & 0x20000) {
            unsigned short st = self->a[i];
            if ((unsigned short)(st - 4) >= 2 && st != 0 && !(self->flags2 & 0x40000000)) {
                if (tgt_tailer(self) >= 0) {
                    /* PERFRAME(timer): tailed_time counts the steps with
                       someone on the tail, against the pilot's tailed_max. */
                    if (++self->tailed_time > tbl->tailed_max) {
                        if ((unsigned short)(self->a[i] - 2) < 2)
                            tgt_clear_target((char *)self);
                        self->target = -1;
                        self->state_timer = tbl->break_time;
                        self->a[i] = 4;
                        RESETA(i);
                    }
                } else {
                    self->tailed_time = 0;
                }
            }
        }
    }
    /* PERFRAME(timer): the state's time, down one a step. */
    if (self->state_timer != 0)
        self->state_timer--;
    switch (self->a[i]) {
    case 0:
        { int s = 1; self->a[i] = s; }
        RESETA(i);
        break;
    case 1:
        ai_pick_attack_state(self);
        break;
    case 3:
        r = ai_fire_gun((char *)self);
        /* PERFRAME(every): a missile is tried when the gun did not fire,
           and on every 16th step of the mode's count. */
        if (r == 0 || (sys_frame_count & 0xF) == 0)
            r = ai_fire_missile(self, 1);
        if (r != 0 && self->missiles_left != 0)
            self->missiles_left--;
        ai_attack_maneuvers((char *)self, i + 1, f);
        /* PERFRAME(every): the target is looked at again on every 10th step
           of the state's time (every 20th when supporting, below): how
           often the pilot decides. */
        if (self->state_timer % 10 == 0)
            tgt_update((char *)self, 10, 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0 || tgt_alive(f) == 0
            || (f == 0 && tgt_attacker_rank((char *)self) != 1))
            ai_pick_attack_state(self);
        break;
    case 2:
        ai_attack_maneuvers((char *)self, i + 1, f);
        ai_fire_gun((char *)self);
        if (self->state_timer % 20 == 0)
            tgt_update((char *)self, 20, 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0 || tgt_alive(f) == 0
            || tgt_target_unclaimed((char *)self) != 0
            || (f == 0 && tgt_attacker_rank((char *)self) == 1))
            ai_pick_attack_state(self);
        break;
    case 4:
        ai_evade_tail((char *)self, i + 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0
            || ((self->flags & 0x20000) && t->pursuer == 0
                && tgt_attacker_rank((char *)self) != 0 && t->to_plr.dist > 0)) {
            self->tailed_time = 0;
            ai_pick_attack_state(self);
        }
        break;
    case 6:
        ai_evade((char *)self, i + 1, 0);
        if (self->state_timer == 0 && !(self->flags2 & 1))
            ai_pick_attack_state(self);
        break;
    case 5:
        if (ai_evade((char *)self, i + 1, 1) != 0 && !(self->flags2 & 1))
            ai_pick_attack_state(self);
        break;
    case 7:
        ai_loiter_at((char *)self, (intptr_t)self->home_pos);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0
            || ((self->flags & 0x20000) && tgt_attacker_rank((char *)self) != 0))
            ai_pick_attack_state(self);
        break;
    }
}

/* Mode 2 step of class 2 actors, and of classes 3 and 4 after their mounted
   guns: evades (ai_evade) and loiters (ai_loiter_at), never attacks.
   Steps the actor's top-level state (the short at 0xA8): tgt_threat_state's result
   selects state 5 or 6, state 6 with a negative 0xA0 enters 7, the timer at
   0xB4 counts down, and each state resets itself and the deeper state shorts
   when its condition is met. */
void ai_evasive_step(Actor *self)
{
    AiPilotSpec *tbl;
    int i = 0;

    tbl = ai_pilot_specs + self->weapon;

    if (self->a[0] != 0) {
        switch (tgt_threat_state((char *)self)) {
        case 0: {
            int s = 5;
            if (self->a[0] != s) {
                self->target = -1;
                self->a[0] = s;
                RESETA(0);
            }
            break;
        }
        case 1:
            break;
        case 2: {
            int s = 6;
            if (self->a[0] == s) goto state6; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; break instead differs (the h[i] == 6 test is not threaded) */
            if (self->flags2 < 0) break;
            if (!(self->flags & 0x20000)) break;
            if (tgt_pursuer_time((char *)self) > tbl->pursued_max) {
                int t = tbl->evade_time;
                self->target = -1;
                self->a[0] = s;
                self->state_timer = t;
                RESETA(0);
            }
            break;
        }
        }
    }

    if (self->a[i] == 6) {
state6:
        if (self->flags2 < 0) {
            self->target = -1;
            self->state_timer = 0x5A;
            self->c8A = 1;
            self->speed_scale_fx = 0x1000;
            self->a[0] = 7;
            RESETA(0);
        }
    }

    /* PERFRAME(timer): the state's time, down one a step. */
    if (self->state_timer != 0)
        self->state_timer = self->state_timer - 1;

    switch (self->a[i]) {
    case 0:
        self->state_timer = 0x5A;
        self->c8A = 1;
        self->speed_scale_fx = 0x1000;
        self->a[i] = 7;
        RESETA(i);
        break;
    case 6:
        ai_evade((char *)self, i + 1, 0);
        if (self->state_timer != 0) break;
        if (self->flags2 & 1) break;
        self->a[i] = 0;
        RESETA(i);
        break;
    case 5:
        if (ai_evade((char *)self, i + 1, 1) == 0) break;
        if (self->flags2 & 1) break;
        self->a[i] = 0;
        RESETA(i);
        break;
    case 7:
        ai_loiter_at((char *)self, (intptr_t)self->home_pos);
        if (self->state_timer != 0) break;
        self->a[i] = 0;
        RESETA(i);
        break;
    }
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches ai_face_target untouched, in the same register. */
// name?: ai_face_target_call (no caller; a frame around ai_face_target)
void ai_face_target_wrap(int pad) {
    ai_face_target(pad);
}

/* Step of an actor in mode 3 (it has a script node at +0x98): reacts to
   tgt_threat_state, then follows its script with ai_script_step (state 4).
   State machine of an actor (states in self->a[]); the constant 4 is a
   block local at each a[i] = 4 store, and the last one sits in
   do { } while (0), which gives i the register order of the original. */
int ai_scripted_step(Actor *self)
{
    int i = 0;
    TgtRecord *t = tgt_records + self->tgt;
    int f = t->target;
    AiPilotSpec *tbl = ai_pilot_specs + self->weapon;

    if (self->flags2 & 1)
        goto dec; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (the dec gotos can go as in ai_fighter_step; goto state3 cannot: retail's case-2 branch lands past the a[i] test, and with i in a register jump cannot thread a break there, as in ai_evasive_step) */
    if (self->a[0] != 0) {
        switch (tgt_threat_state((char *)self)) {
        case 0: {
            int s = 2;
            if (self->a[0] == s)
                break;
            if (f >= 0) {
                tgt_clear_target((char *)self);
                f = -1;
            }
            self->target = -1;
            self->a[0] = s;
            self->flags2 |= 0x10;
            RESETA(0);
            break;
        }
        case 1:
            break;
        case 2: {
            int s = 3;
            if (self->a[0] == s)
                goto state3;
            if (self->a[0] == 1)
                break;
            if (self->flags2 < 0)
                break;
            if (!(self->flags & 0x20000))
                break;
            if (tgt_pursuer_time((char *)self) > tbl->pursued_max) {
                if (f >= 0) {
                    tgt_clear_target((char *)self);
                    f = -1;
                }
                self->target = -1;
                self->state_timer = tbl->evade_time;
                self->a[0] = s;
                self->flags2 |= 0x10;
                RESETA(0);
            }
            break;
        }
        }
    }
    if (self->a[i] == 3 || self->a[i] == 1) {
state3:
        if (self->flags2 < 0) {
            if (f >= 0)
                tgt_clear_target((char *)self);
            self->target = -1;
            self->c8A = 1;
            self->speed_scale_fx = 0x1000;
            self->state_timer = 0;
            self->script_time = 0;
            self->a[0] = 4;
            RESETA(0);
            goto dec;
        }
    }
    if (self->flags & 0x20000) {
        int c = self->ai_kind;
        if (c == 1) {
        unsigned short st = self->a[i];
        if ((unsigned short)(st - 1) >= 2 && st != 0 && !(self->flags2 & 0x40000000)) {
            if (tgt_tailer(self) >= 0) {
                /* PERFRAME(timer): tailed_time, as in ai_fighter_step. */
                if (++self->tailed_time > tbl->tailed_max) {
                if (f >= 0)
                    tgt_clear_target((char *)self);
                self->target = -1;
                self->state_timer = tbl->break_time;
                self->flags2 |= 0x10;
                self->a[i] = c;
                RESETA(i);
                }
            } else {
                self->tailed_time = 0;
            }
        }
        }
    }
dec:
    /* PERFRAME(timer): the state's time, down one a step. */
    if (self->state_timer != 0)
        self->state_timer--;
    switch (self->a[i]) {
    case 0:
        self->script_time = 0;
        { int s4 = 4; self->a[i] = s4; }
        RESETA(i);
        break;
    case 1: {
        int k = i + 1;
        ai_evade_tail((char *)self, k);
        if (self->flags2 & 1)
            return 0;
        if (self->state_timer != 0) {
            if (!(self->flags & 0x20000))
                return 0;
            if (t->pursuer != 0)
                return 0;
            if (tgt_attacker_rank((char *)self) == 0)
                return 0;
            if (t->to_plr.dist <= 0)
                return 0;
        }
        self->tailed_time = 0;
        { int four = 4; self->a[i] = four; }
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }
        break;
    }
    case 3: {
        int k = i + 1;
        int r = ai_evade((char *)self, k, 0);
        if (self->flags2 & 1)
            break;
        if (self->state_timer != 0 && r == 0)
            return 0;
        { int four = 4; self->a[i] = four; }
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }
        break;
    }
    case 2: {
        int k = i + 1;
        if (ai_evade((char *)self, k, 1) == 0)
            return 0;
        if (self->flags2 & 1)
            return 0;
        do { int four = 4; self->a[i] = four; } while (0); /* FAKE(block): the last constant 4 store sits in this do-while (0), which gives i the register order of the original (i has 13 refs and needs 14: set once to a constant, its life is doubled, as in ai_follow_obj; ai_set_state(self, i, 4) folds i to 0 in places) */
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }
        break;
    }
    case 4:
        /* PERFRAME(timer): script_time counts the steps in the script's
           node. */
        self->script_time++;
        return ai_script_step((Actor *)self, 1);
    }
    return 0;
}

/* Mode 3 update by class (+0x8B): class 1 ranks itself as a target candidate
   and classes 3 and 4 fire their mounted guns, then all run ai_scripted_step;
   returns its result. */
int ai_scripted_update(Actor *p) {
    /* FAKE(asm): r is kept in $a1, the register of a second parameter that
       the original most likely had and no caller passes; for a class with no
       step it is returned unset, as on the console (what hit_puffs left
       there; 0 on a host) */
    register int r UNSET_INIT(0) HARD_REG("$5");

    switch (((Actor *)p)->ai_kind) {
    case 1:
        if (p->flags & 0x20000) {
            TgtRecord *e = tgt_records + ((Actor *)p)->tgt;
            if (e->target == 0) {
                tgt_rank_candidate(p, 3);
            } else {
                tgt_rank_candidate(p, 2);
            }
        }
        r = ai_scripted_step(p);
        break;
    case 3:
    case 4:
        if (((Actor *)p)->ai_kind == 4) {
            V16 v = { 0, 0, -150, 0 };
            /* PERFRAME(every): the mounted gun aims 0x96 to one side for 3
               steps and to the other for 3, by the mode's step count and
               the actor's number. */
            v.w[0] += (sys_frame_count + ((Actor *)p)->tgt) % 6 < 3 ? 0x96 : -0x96;
            ai_fire_mounted_gun(p, &v);
        } else {
            V16 v = { 0, 0, -150, 0 };
            ai_fire_mounted_gun(p, &v);
        }
        r = ai_scripted_step(p);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
        r = ai_scripted_step(p);
        break;
    }
    return r;
}

/* Per-frame update of an aircraft actor (ai_update, flag bit 0): sets bits 30
   and 31 of 0xA0 when its position leaves two boxes, puts it in mode 1 (the
   byte at 0x89) with its states cleared when the word at 0x18 is not positive
   or y >> 11 exceeds 0x4E20, runs the step of its mode (1 death_update,
   2 the step of its class at 0x8B, 3 ai_scripted_update), then applies the
   position and heading updates that the bits of 0xA0 request. */
void ai_air_update(void *arg)
{
    Actor *self = arg;
    int x, y, z, w, s, k;

    /* PERFRAME(step): the aircraft moves by its velocity each step. The move
       comes before the mode step, so where it is next depends only on the
       velocity of the step before; what the mode step decides takes effect
       one step later. */
    obj_move(&self->m.pos.vx);
    x = self->m.pos.vx >> 11;
    z = self->m.pos.vz >> 11;
    y = self->m.pos.vy >> 11;
    w = self->ground_y >> 11;
    if ((unsigned)(x + 0x66666) > 0xCCCCC || (unsigned)(z + 0x66666) > 0xCCCCC
        || (unsigned)(y + 0x88B8) >= 0x7725 || w - 0xBB8 < y) {
        self->flags2 |= 0x40000000;
        if ((unsigned)(x + 0x70A3D) > 0xE147A || (unsigned)(z + 0x70A3D) > 0xE147A
            || (unsigned)(y + 0x9C40) > 0x8E30 || w < y)
            self->flags2 |= 0x80000000;
    }

    k = 1;
    if (self->mode != k) {
        if (self->hp <= 0 || y > 0x4E20) {
            self->mode = k;
            RESETA(-1);
        } else if ((self->flags & 0x2000) && self->ai_kind < 5) {
            /* FAKE(var): fx_spawn_debris copies a V16, four words; the console's
               frame has three and the fourth is whatever follows */
#ifdef PSX_BUILD
            int pos[3];
#else
            int pos[4];
#endif
            /* PERFRAME(pulse): flags 0x2000 (a round's hit) and 0x1000 (a
               missile's) last one step (flt_update sets them and clears
               them at the next step's start): one piece of debris or one
               set of puffs per hit, whatever the step. */
            pos[0] = self->m.pos.vx + ((rand() / 512 % 64 - 32) << 11);
            pos[1] = self->m.pos.vy + ((rand() / 512 % 64 - 32) << 11);
            pos[2] = self->m.pos.vz + ((rand() / 512 % 64 - 32) << 11);
            fx_spawn_debris(pos, 0, 0, 0x50000118);
        } else if (self->flags & 0x1000) {
            if (self->tgt == flt_wingman_obj)
                hud_msg_post_wingman(0x21);
            hit_puffs(self);
        }
    }

    switch (self->mode) {
    case 0:
        if (self->s98 < 0) {
            self->mode = 2;
            RESETA(-1);
        } else {
            self->mode = 3;
            RESETA(-1);
        }
        break;
    case 1:
        death_update(self);
        break;
    case 2:
        switch (self->ai_kind) {
        case 1:
            if (self->flags & 0x20000)
                tgt_rank_candidate(self, 3);
            ai_fighter_step(self);
            break;
        case 3:
        case 4:
            if (self->ai_kind == 4) {
                V16 v = { 0, 0, -150, 0 };
                /* PERFRAME(every): the mounted gun's side, as in
                   ai_scripted_update. */
                v.w[0] += (sys_frame_count + self->tgt) % 6 < 3 ? 0x96 : -0x96;
                ai_fire_mounted_gun(self, &v);
            } else {
                V16 v = { 0, 0, -150, 0 };
                ai_fire_mounted_gun(self, &v);
            }
        case 2:
            ai_evasive_step(self);
            break;
        case 5:
            ai_fire_ahead(self);
            ai_face_target((intptr_t)self);
            break;
        }
        break;
    case 3:
        s = 2;
        if (ai_scripted_update(self) != 0) {
            self->mode = s;
            RESETA(-1);
        }
        break;
    }

    ai_update_speed(self);
    if (self->flags2 & 0x80000) {
        Angles save;
        /* PERFRAME(step): the path and the attitude each turn by their
           rates, angle units a step (obj_turn), and the velocity is built
           again from the speed. */
        obj_turn(&self->m.path.pitch, &self->m.path_rate.pitch);
        save = self->m.rot;
        self->m.rot = self->m.path;
        obj_velocity_from_angles(&self->m.pos.vx);
        self->m.rot = save;
        obj_turn(&self->m.rot.pitch, &self->m.rot_rate.pitch);
        self->bank_yaw_rate = 0;
        self->flags2 = (self->flags2 | 2) & ~0x70000;
    } else {
        self->flags2 &= ~2;
    }

    if (self->flags2 & 0x40000) {
        /* PERFRAME(step): the heading turns by bank_yaw_rate a step while
           banking; afterwards, on odd steps of the mode's count only, the
           rate falls by 1 and is added: half a unit a step, in whole
           numbers. */
        self->m.rot.yaw += self->bank_yaw_rate;
        if (self->m.rot.yaw < -0x800)
            self->m.rot.yaw += 0x1000;
        else if (self->m.rot.yaw >= 0x800)
            self->m.rot.yaw -= 0x1000;
    } else if (sys_frame_count & 1) {
        int v = self->bank_yaw_rate;
        if (v != 0) {
            if (v < 0)
                v++;
            else
                v--;
            self->bank_yaw_rate = v;
            self->m.rot.yaw += v;
        }
    }
    if (self->flags2 & 0x20000)
        obj_turn(&self->m.rot.pitch, &self->m.rot_rate.pitch);
    if (self->flags2 & 0x10000)
        obj_velocity_from_angles(&self->m.pos.vx);
}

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
    } else if (((Actor *)p)->plr_dist < arg5 && obj_table[0]->hp > 0) {
        idx = 0;
    } else {
        idx = tgt_find_nearest(p, 0xEA60, 3, 0);
    }

    if (idx < 0)
        return -1;

    q = tgt_records + (int)((Actor *)p)->tgt;
    vec_bearing((int *)((char *)p + 0x24),
                  (int *)((char *)obj_table[idx] + 0x24),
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
               obj_table[0]->hp > 0) {
        s1 = 0;
    } else {
        s1 = tgt_find_nearest(a0, 0xEA60, 3, 0);
    }

    if (s1 < 0)
        return -1;

    rec = tgt_records + ((Actor *)a0)->tgt;
    vec_bearing(a0 + 0x24, (u8 *)obj_table[s1] + 0x24, &rec->to_tgt);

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
   limits of its ai_surface_specs entry (by s92) and fires its weapon type from that
   entry: types 0-1 the gun (ai_fire_gun_lead, in bursts from the timer at
   0xCC), 2-4 a missile (ai_fire_missile_at), 5 and up a lofted one, with
   the reload time in 0xD0. */
void ai_surface_fire(char *p)
{
    int pad[6]; /* FAKE(pad): frame size */
    TgtRecord *s1;
    AiSurfaceSpec *s3;
    int s2;
    int a1;
    int s4, s5, s6, s7, fp;
    int t, adx;

    if (flt_phase != 1)
        return;
    if (((Actor *)p)->weapon < 0)
        return;

    s3 = ai_surface_specs + ((Actor *)p)->weapon;

    s4 = s3->kind;
    fp = s3->yaw_max;
    s7 = s3->pitch_max;
    s6 = s3->pitch_min;
    s5 = s3->range;

    if (((Actor *)p)->flags & 0x10000) {
        s2 = tgt_find_nearest(p, 0xEA60, 1, 0x40000);
    } else if (((Actor *)p)->plr_dist < s5 && obj_table[0]->hp > 0) {
        s2 = 0;
    } else {
        s2 = tgt_find_nearest(p, 0xEA60, 3, 0);
    }

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = tgt_records + ((Actor *)p)->tgt;
        vec_bearing(p + 0x24, (char *)obj_table[s2] + 0x24, &s1->to_tgt);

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

            /* PERFRAME(timer): the gun's cycle of 0x2E steps (1.5 s): it
               fires on the counts that divide by period + 1 and are below
               burst. */
            v = ((Actor *)p)->gun_timer - 1;
            ((Actor *)p)->gun_timer = v;
            if (v < 0)
                ((Actor *)p)->gun_timer = 0x2D;

            if ((unsigned int)((Actor *)p)->gun_timer % ((unsigned int)s3->period + 1) == 0
                && (unsigned int)((Actor *)p)->gun_timer < (unsigned int)s3->burst)
                ai_fire_gun_lead(p, a1, s4);
        } else {
            ((Actor *)p)->target = a1;

            if (((Actor *)p)->missiles_out < 2) {
                /* PERFRAME(timer): the wait between missiles, period steps,
                   counted down while the target is in the limits; a new
                   target waits burst steps first (below). */
                if (((Actor *)p)->reload != 0) {
                    ((Actor *)p)->reload = ((Actor *)p)->reload - 1;
                } else {
                    if (s4 < 5)
                        ai_fire_missile_at(p, a1, s4 - 2);
                    else
                        ai_fire_missile_lofted(p, a1);

                    ((Actor *)p)->reload = s3->period;
                }
            }
        }
    } else {
        ((Actor *)p)->target = -1;
        ((Actor *)p)->reload = s3->burst;
    }
}

/* When flt_phase is 1, looks for a target with tgt_find_nearest (or takes entry 0 of
   obj_table) and keeps it only if its offset from the actor, as computed by
   vec_bearing, is within limits; then counts the actor's two timers
   (+0xCC, +0xD0/+0xD4) and sets or clears the target index at +0x20: the
   gun (ai_fire_gun_lead) inside 0x1A00, else a missile (ai_fire_missile_at)
   inside 0x3800 while 0xD4 still counts any. For actor kind 5. */
void ai_fire_ahead(Actor *p) {
    char *s0 = (char *)p;
    TgtRecord *s3;
    AiPilotSpec *s4;
    AiAcSpec *s6;
    TgtRecord *s1;
    int s2;
    int a1;
    int lim1;
    int lim2;
    int lim3;
    int t;
    AiPilotSpec *ub;
    int pad[6]; /* FAKE(pad): frame size */

    if (flt_phase != 1)
        return;

    lim1 = 0xE3;
    lim2 = 0xE3;

    s3 = tgt_records + ((Actor *)s0)->tgt;
    s6 = ai_ac_specs + ((Actor *)s0)->spec;
    s4 = ai_pilot_specs + ((Actor *)s0)->weapon;

    lim3 = 0x8000;

    if (((Actor *)s0)->flags & 0x10000)
        s2 = tgt_find_nearest(s0, 0xEA60, 3, 0x40000);
    else if (((Actor *)s0)->plr_dist < lim3
             && obj_table[0]->hp > 0)
        s2 = 0;
    else
        s2 = tgt_find_nearest(s0, 0xEA60, 3, 0);

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = tgt_records + ((Actor *)s0)->tgt;
        vec_bearing(s0 + 0x24, (char *)obj_table[s2] + 0x24, &s1->to_tgt);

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
            /* PERFRAME(timer): the gun's cycle of 0x2E steps: a round on
               each even count below 0xA, five rounds each 1.5 s. */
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
                        ((Actor *)s0)->reload = s4->reload;
                    } else {
                        /* PERFRAME(timer): the wait between missiles: the
                           pilot's reload steps, reload_idle after losing
                           the target. */
                        ((Actor *)s0)->reload = ((Actor *)s0)->reload - 1;
                    }
                }
            }
        }
    } else {
        ((Actor *)s0)->target = -1;
        ((Actor *)s0)->reload = s4->reload_idle;
        s3->target = -1;
    }

    if (((Actor *)s0)->missiles_out == 0) {
        ub = ai_pilot_specs + ((Actor *)s0)->weapon;
        ((Actor *)s0)->missiles_left = ub->missiles;
    }
}

/* Sub-state step of state 3: returns ai_script_step's result in sub-state 4. */
static inline int step(Actor *p) {
    switch (p->a[0]) {
    case 0:
        p->script_time = 0;
        ai_set_state(p, 0, 4);
        break;
    case 4:
        /* PERFRAME(timer): script_time counts the steps in the script's
           node. */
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
   follows the obj_table record it is attached to or moves by its own
   velocity. */
void ai_surface_update(void *arg) {
    Actor *p = (Actor *)arg;
    if (p->mode != 1 && p->hp <= 0) {
        set_state(p, 1);
    } else if (p->flags & 0x1000) {
        hit_puffs_blast((int *)p);
    }

    /* The state is decided first and the move comes after (the reverse of
       ai_air_update). */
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
        /* PERFRAME(timer): the state's time, down one a step. */
        if (p->state_timer != 0)
            p->state_timer = p->state_timer - 1;

        if (step(p)) {
            set_state(p, 2);
        }
        break;
    }

    /* An attached part's vel field holds its offset from the parent, which
       obj_place_relative applies. */
    if (p->parent != 0) {
        int *s = (int *)obj_table[p->parent];
        obj_place_relative((int *)((char *)s + 0x24), &p->m.vel.vx, &p->m.path.pitch, &p->m.pos.vx);
        if (((Actor *)s)->flags & 0x100) {
            if (((Actor *)s)->hp <= 0)
                p->hp = ((Actor *)s)->hp;
            if (!(((Actor *)s)->flags & 0x400))
                p->flags &= ~0x400;
        }
    } else {
        /* Measured on the USA disc: in mission 11 some ground units rise
           4096 a step and in mission 27 some speed up, by their script and
           not by velocity; the aircraft of mission 27 (flags & 1) also
           rise by their script with zero velocity. */
        if (p->m.speed != 0) {
            obj_move_xz(&p->m.pos.vx, p->flags2 & 4);
            p->flags2 = p->flags2 | 0x10000;
        }
        if (p->flags2 & 0x10000) {
            obj_velocity_from_heading((int *)p);
        }
    }
}
