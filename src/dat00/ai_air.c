#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Clears the state shorts below depth d, the step words at 0xE4 and the three
   words at 0x114. */
#define RESETA(d) { int j; for (j = (d) + 1; j < 6; j++) self->a[j] = 0; \
    for (j = 3; j >= 0; j--) self->st[j] = 0; \
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }

/* Destruction sequence of an actor in mode 1 (the short at 0xA8): state 0
   does the one-time setup, then each of states 1 to 3 runs the death_ step
   (blast, fall, burn) its 8-byte entry in D_800B817C names and moves on once
   that step reports done. Returns 1 when all are done, 0 while waiting. */
#ifdef REGION_JAPAN
/* The two tables the C below writes as initialised locals. */
INCLUDE_RODATA("asm/jpn1/dat00/nonmatchings/ai_air", death_kill_msg_ids);
INCLUDE_RODATA("asm/jpn1/dat00/nonmatchings/ai_air", death_kill_banner_ids);
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/ai_air", death_update);
#else
int death_update(Actor *self)
{
    int r = 1;
    int i = 0;
    unsigned char *e = (unsigned char *)D_800B817C + self->s9C * 8;
    TgtRecord *t;
    int a, b;

    switch (self->a[i]) {
    case 0:
        t = tgt_records + self->tgt;
        if (t->target >= 0)
            tgt_clear_target((char *)self);
        debrief_log_kill(self);
        if (D_800B86DC >= 0 && t->pursuer == D_800B86DC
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
        if (self->tgt == D_800B86DC)
            hud_msg_post_wingman(0x22);
        if (self->tgt == D_800B86FC && (flt_phase & 1)) {
            game_state->events |= 1;
            if (D_800B8690 == 0x1F)
                D_800BC8BC[0] = 0;
        }
        if (self->evt >= 0)
            evt_run(self->evt);
        { int s = 1;
        self->flags &= ~0x890;
        self->a[i] = s; }
        RESETA(i);
    case 1:
        switch (e[0]) {
        case 1:
            r = death_blast_quick(self, e[1]);
            break;
        case 2:
            r = death_blast_scatter(self, e[1]);
            break;
        case 3:
            r = death_blast_column(self, e[1]);
            break;
        case 4:
            r = death_blast_spread(self, e[1]);
            break;
        }
        if (r == 0)
            break;
        if (e[3] != 0xFF && self->f4 != e[3]) {
            self->f4 = e[3];
            self->flags2 |= 8;
        }
        { int s = 2;
        self->flags |= 0x100000;
        self->a[i] = s; }
        RESETA(i);
    case 2:
        switch (e[2]) {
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
        if (e[4] != 0)
            r = death_burn((char *)self, *(unsigned short *)(e + 6), e[5], e[4]);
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
            self->state_timer = D_800B84E0;
        else
            self->state_timer = 0x7FFFFFFF;
        self->flags &= ~0x300;
        return 1;
    }
    if (self->hold_count != 0 && D_800B84D4 == 0) {
        if (--self->hold_count <= 0)
            self->flags |= 0x4000000;
    }
    return 0;
}
#endif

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
        return;

    s0 = e->to_plr.dist;
    b = (char *)D_800BC790[0];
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
}

/* Picks the actor's next top-level state from tgt_find_nearest's target and
   tgt_attack_role: 3 or 2 (with fB4 from its D_800B8208 entry and
   tgt_set_target), or 7 with no target. Returns 0 if the actor is already in
   that state, otherwise enters it and returns 1. */
int ai_pick_attack_state(Actor *self)
{
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->weapon * 28);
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
        self->state_timer = tbl[11];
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
        self->state_timer = tbl[12];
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
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->weapon * 28);
    int f = t->target;
    int r;

    if (self->flags2 & 1)
        goto dec; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: thirteen gotos into a shared next/dec chain and a closing check) */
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
            if (tgt_pursuer_time((char *)self) > tbl[0]) {
                int v;
                if ((unsigned short)(self->a[0] - 2) < 2)
                    tgt_clear_target((char *)self);
                self->target = -1;
                v = tbl[1];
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
        goto dec;
    }
    if (self->flags & 0x20000) {
        unsigned short st = self->a[i];
        if ((unsigned short)(st - 4) >= 2 && st != 0 && !(self->flags2 & 0x40000000)) {
            if (tgt_tailer(self) >= 0) {
                if (++self->tailed_time > tbl[3]) {
                    if ((unsigned short)(self->a[i] - 2) < 2)
                        tgt_clear_target((char *)self);
                    self->target = -1;
                    self->state_timer = tbl[4];
                    self->a[i] = 4;
                    RESETA(i);
                }
            } else {
                self->tailed_time = 0;
            }
        }
    }
dec:
    if (self->state_timer != 0)
        self->state_timer--;
    switch (self->a[i]) {
    case 0:
        { int s = 1; self->a[i] = s; }
        RESETA(i);
        break;
    case 1:
        goto next;
    case 3:
        r = ai_fire_gun((char *)self);
        if (r == 0 || (D_800B84E0 & 0xF) == 0)
            r = ai_fire_missile(self, 1);
        if (r != 0 && self->missiles_left != 0)
            self->missiles_left--;
        ai_attack_maneuvers((char *)self, i + 1, f);
        if (self->state_timer % 10 == 0)
            tgt_update((char *)self, 10, 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0)
            goto next;
        if (tgt_alive(f) == 0)
            goto next;
        if (f != 0)
            break;
        if (tgt_attacker_rank((char *)self) == 1)
            break;
        goto next;
    case 2:
        ai_attack_maneuvers((char *)self, i + 1, f);
        ai_fire_gun((char *)self);
        if (self->state_timer % 20 == 0)
            tgt_update((char *)self, 20, 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer == 0)
            goto next;
        if (tgt_alive(f) == 0)
            goto next;
        if (tgt_target_unclaimed((char *)self) != 0)
            goto next;
        if (f != 0)
            break;
        if (tgt_attacker_rank((char *)self) == 1)
            goto next;
        break;
    case 4:
        ai_evade_tail((char *)self, i + 1);
        if (self->flags2 & 1)
            break;
        if (self->state_timer != 0) {
            if (!(self->flags & 0x20000))
                break;
            if (t->pursuer != 0)
                break;
            if (tgt_attacker_rank((char *)self) == 0)
                break;
            if (t->to_plr.dist <= 0)
                break;
        }
        self->tailed_time = 0;
        goto next;
    case 6:
        ai_evade((char *)self, i + 1, 0);
        if (self->state_timer != 0)
            break;
    chk:
        if (self->flags2 & 1)
            break;
        goto next;
    case 5:
        if (ai_evade((char *)self, i + 1, 1) == 0)
            break;
        goto chk;
    case 7:
        ai_loiter_at((char *)self, (int)self->home_pos);
        if (self->flags2 & 1)
            break;
        if (self->state_timer != 0) {
            if (!(self->flags & 0x20000))
                break;
            if (tgt_attacker_rank((char *)self) == 0)
                break;
        }
    next:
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
    u16 *tbl;
    int i = 0;

    tbl = (u16 *)(D_800B8208 + self->weapon * 28);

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
            if (tgt_pursuer_time((char *)self) > tbl[0]) {
                int t = tbl[1];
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
        ai_loiter_at((char *)self, (int)self->home_pos);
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
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->weapon * 28);

    if (self->flags2 & 1)
        goto dec; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: jumps from the entry and from a switch case into later if bodies) */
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
            if (tgt_pursuer_time((char *)self) > tbl[0]) {
                if (f >= 0) {
                    tgt_clear_target((char *)self);
                    f = -1;
                }
                self->target = -1;
                self->state_timer = tbl[1];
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
                if (++self->tailed_time > tbl[3]) {
                if (f >= 0)
                    tgt_clear_target((char *)self);
                self->target = -1;
                self->state_timer = tbl[4];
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
        do { int four = 4; self->a[i] = four; } while (0); /* FAKE(block): the last constant 4 store sits in this do-while (0), which gives i the register order of the original */
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->turned_pitch = 0; self->turned_yaw = 0; self->turned_roll = 0; }
        break;
    }
    case 4:
        self->script_time++;
        return ai_script_step((Actor *)self, 1);
    }
    return 0;
}

/* Mode 3 update by class (+0x8B): class 1 ranks itself as a target candidate
   and classes 3 and 4 fire their mounted guns, then all run ai_scripted_step;
   returns its result. */
int ai_scripted_update(Actor *p, int r) {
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
            v.w[0] += (D_800B84E0 + ((Actor *)p)->tgt) % 6 < 3 ? 0x96 : -0x96;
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
            int pos[3];
            pos[0] = self->m.pos.vx + ((rand() / 512 % 64 - 32) << 11);
            pos[1] = self->m.pos.vy + ((rand() / 512 % 64 - 32) << 11);
            pos[2] = self->m.pos.vz + ((rand() / 512 % 64 - 32) << 11);
            fx_spawn_debris(pos, 0, 0, 0x50000118);
        } else if (self->flags & 0x1000) {
            if (self->tgt == D_800B86DC)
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
                v.w[0] += (D_800B84E0 + self->tgt) % 6 < 3 ? 0x96 : -0x96;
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
            ai_face_target((int)self);
            break;
        }
        break;
    case 3:
        s = 2;
        /* PROTO: called with the actor alone; its second parameter is unset. */
        if (((int (*)(Actor *))ai_scripted_update)(self) != 0) {
            self->mode = s;
            RESETA(-1);
        }
        break;
    }

    ai_update_speed(self);
    if (self->flags2 & 0x80000) {
        Angles save;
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
        self->m.rot.yaw += self->bank_yaw_rate;
        if (self->m.rot.yaw < -0x800)
            self->m.rot.yaw += 0x1000;
        else if (self->m.rot.yaw >= 0x800)
            self->m.rot.yaw -= 0x1000;
    } else if (D_800B84E0 & 1) {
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
