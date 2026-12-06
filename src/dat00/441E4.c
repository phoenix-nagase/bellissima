#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* 441E4's .sbss, 0x800B7A00-0x800B7A18: its statics, in this order. */
static char *debrief_log_end;
static char *debrief_log_killers;
static int debrief_log_room;
static int debrief_log_kills;
static int evt_fail_mask;
static int evt_goal_mask;

/* Mission start: resets the debrief log (the record stream at game_state +
   0x64, which the debrief reads as debrief_log) with a first word for actor
   0's position, and the attacker candidate tables. */
void debrief_log_init(void)
{
    int i;
    Actor *a;
    DebriefLogEntry *r;
    int x, z;

    debrief_log_room = 0x1FF;
    debrief_log_kills = 0;
    evt_fail_mask = 0;
    evt_goal_mask = 0;
    debrief_log_room--;
    a = obj_table[0];
    debrief_log_killers = (char *)game_state->killers;
    debrief_log_end = (char *)game_state->log;
    x = a->m.pos.vx >> 11;
    z = -a->m.pos.vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;
    r = (DebriefLogEntry *)debrief_log_end;
    r->t = 0;
    r->x = x;
    ((DebriefLogEntry *)debrief_log_end)->z = z;
    tgt_player_tailing_next = -1;
    tgt_player_tailing_key = 0x80000000;
    r = (DebriefLogEntry *)debrief_log_end;
    r->kill = 0;
    r->h = 0;
    r->last = 1;
    for (i = 0; i < 4; i++) {
        tgt_tail_cands[i] = -1;
        tgt_near_cands[i] = -1;
        tgt_tail_cand_keys[i] = 0x7FFFFFFF;
        tgt_near_cand_keys[i] = 0x7FFFFFFF;
        tgt_player_attackers[i] = -1;
    }
    tgt_player_tailing = -1;
}

/* Per frame: picks the nearest live aircraft within 0x2000 for the flyby
   sound (tgt_flyby_obj), logs the player's track every 120 frames, and
   rebuilds the list of the player's attackers from this frame's candidates
   (tail candidates first, then near ones; empty when the player is down). */
void tgt_frame(void)
{
    int best;
    int bestval;
    int i;
    int count;
    int v;

    best = 0;
    bestval = 0x2000;
    for (i = 2; i < flt_placement_count + 1; i++) {
        int *obj = (int *)obj_table[i];
        if ((((Actor *)obj)->flags & 0x101) == 0x101 && ((Actor *)obj)->hp > 0 && ((Actor *)obj)->plr_dist < bestval) {
            best = i;
            bestval = ((Actor *)obj)->plr_dist;
        }
    }
    tgt_flyby_obj = best;

    if ((flt_phase & 0x18) && !(plr_land_flags & 0x1000000) && !D_800B8550)
        game_state->ok = 0;

    if (debrief_log_room && sys_frame_count == sys_frame_count / 120 * 120
        && flt_phase == 1 && sys_paused == 0)
        debrief_log_track();

    count = 0;
    i = 0;
    for (; count < tgt_attacker_max; count++) {
        v = tgt_tail_cands[count];
        if (i >= tgt_attacker_max)
            break;
        if (v < 0)
            break;
        tgt_player_attackers[i] = v;
        i++;
    }

    count = 0;
    for (; count < tgt_attacker_max; count++) {
        v = tgt_near_cands[count];
        if (i >= tgt_attacker_max)
            break;
        if (v < 0)
            break;
        tgt_player_attackers[i] = v;
        i++;
    }

    if (plr_actor->hp <= 0)
        i = 0;
    for (; i < tgt_attacker_max; i++)
        tgt_player_attackers[i] = -1;

    {
        int old = tgt_player_tailing_next;
        tgt_player_tailing_next = -1;
        tgt_player_tailing_key = 0x80000000;
        tgt_player_tailing = old;
    }

    for (i = 0; i < 4; i++) {
        tgt_tail_cands[i] = -1;
        tgt_near_cands[i] = -1;
        tgt_tail_cand_keys[i] = 0x7FFFFFFF;
        tgt_near_cand_keys[i] = 0x7FFFFFFF;
    }
}

/* While debrief_log_room counts down, appends a two-word entry to the stream at
   debrief_log_end with the position of the first actor scaled to 0..255 and
   flt_phase_time / 30. */
void debrief_log_track(void)
{
    Actor *p;
    int x;
    int z;
    int q;
    DebriefLogEntry *r;
    DebriefLogEntry *n;

    if (debrief_log_room == 0)
        return;

    debrief_log_room--;
    p = obj_table[0];

    x = p->m.pos.vx >> 11;
    z = -p->m.pos.vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;

    if (x >= 0x100)
        x = 0xFF;
    if (z >= 0x100)
        z = 0xFF;
    if (x < 0)
        x = 0;
    if (z < 0)
        z = 0;

    q = flt_phase_time / 30;

    r = (DebriefLogEntry *)debrief_log_end;
    debrief_log_end = (char *)(r + 1);
    r->last = 0;
    r[1].t = q % 32;
    r[1].x = x;
    ((DebriefLogEntry *)debrief_log_end)->z = z;
    n = (DebriefLogEntry *)debrief_log_end;
    n->last = 1;
    n->kill = 0;
    n->h = 0;
}

/* Logs p's destruction (called from its death state): a byte to debrief_log_killers from its tgt_records record,
   and two words to the stream at debrief_log_end with its position scaled to
   0..255, flt_phase_time / 30 and s8E. */
void debrief_log_kill(Actor *p)
{
    int rec;
    TgtRecord *base;
    TgtRecord *t;
    int x;
    int z;
    int q;
    DebriefLogEntry *r;
    DebriefLogEntry *n;

    if (debrief_log_kills >= 0x40)
        return;
    if (debrief_log_room == 0)
        return;

    debrief_log_room--;
    rec = p->tgt;
    base = tgt_records;
    t = base + rec;
    x = t->pursuer;
    if (base->target == rec)
        x = 0;

    if (x < 0) {
        x = (p->flags & 0x60000) ? 0 : 0x7F;
    } else if (x > 0 && (obj_table[x]->flags & 0x10000)) {
        x = 0x80;
    } else if (x != 0) {
        x = x - 1;
    }

    debrief_log_killers[debrief_log_kills++] = x;

    x = p->m.pos.vx >> 11;
    z = -p->m.pos.vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;

    if (x >= 0x100)
        x = 0xFF;
    if (z >= 0x100)
        z = 0xFF;
    if (x < 0)
        x = 0;
    if (z < 0)
        z = 0;

    q = flt_phase_time / 30;

    r = (DebriefLogEntry *)debrief_log_end;
    debrief_log_end = (char *)(r + 1);
    r->last = 0;
    r[1].t = q % 32;
    r[1].x = x;
    ((DebriefLogEntry *)debrief_log_end)->z = z;
    n = (DebriefLogEntry *)debrief_log_end;
    n->kill = 1;
    n->h = p->s8E;
    n->last = 1;
}

/* Runs maneuver op n[1] of p's current mnv_nodes entry (+0xD8) with the
   entry's words as arguments; returns the op's result (1 when done). */
int mnv_run_op(Actor *p) {
    int idx;
    char *rec;

    idx = p->mnv_node;
    rec = (char *)mnv_nodes + idx * 28;

    switch (*(unsigned char *)(rec + 1)) {
    case 0:
        return mnv_level(p, *(int *)(rec + 8));
    case 1:
        return mnv_bank_turn(p,
                             *(int *)(rec + 8),
                             *(int *)(rec + 0xC),
                             *(int *)(rec + 0x10),
                             *(int *)(rec + 0x14),
                             *(int *)(rec + 0x18));
    case 2:
        return mnv_roll((u8 *)p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 3:
        return mnv_match_player_alt(p, *(int *)(rec + 8));
    case 4:
        return mnv_loop(p, 1, *(int *)(rec + 8));
    case 5:
        return mnv_loop(p, 0, *(int *)(rec + 8));
    case 6:
        return mnv_op6(p, *(int *)(rec + 8));
    case 7:
        return mnv_op7(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 8:
        return mnv_op8((char *)p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 9:
        return mnv_op9(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 10:
        return mnv_op10(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 11:
        return mnv_op11((Actor *)p);
    case 12:
        return mnv_fire_missile(p, *(int *)(rec + 8));
    case 13:
        return mnv_level_fire((Actor *)p, *(int *)(rec + 8));
    }

    return 0;
}

/* Returns res[i] for the first of the n thresholds that the low byte of
   sys_frame_count does not exceed, or res[n] when none. */
// No caller; the same pick as kind-2 mnv_nodes entries, on its own struct.
int mnv_pick_by_frame(MnvFramePick *p) {
    int i;
    int t = *(unsigned char *)&sys_frame_count;
    for (i = 0; i < p->n; i++) {
        if (p->thr[i] >= t)
            break;
    }
    return p->res[i];
}

/* Child i of a sequence node, or -1 past its count. No caller. */
int mnv_seq_child(S2C *p, int i) { int r; if (i < p->n) r = p->d[i]; else r = -1; return r; }

/* Resolves mnv_nodes entry a down to a maneuver (kind 0): kind 1 takes its
   child b, kind 2 picks a child by the low byte of the frame counter
   against its thresholds. -1 when a sequence has no child b. */
inline int mnv_seq_leaf(int a, int b) {
    unsigned char *n;
    int i, x, thr;

    n = (unsigned char *)mnv_nodes + a * 28;
    switch (n[0]) {
    case 0:
        return a;
    case 1:
        if (!(b < n[1])) x = -1; else x = (n + b)[2];
        if (x < 0) return -1;
        return mnv_seq_leaf(x, b);
    case 2:
        thr = *(unsigned char *)&sys_frame_count;
        for (i = 0; i < n[1]; i++) {
            if (!((n + i)[0xF] < thr)) break;
        }
        return mnv_seq_leaf((n + i)[2], b);
    }
}

/* Child b + 1 of sequence node a, or -1 when a is not a sequence or has no more. */
int mnv_seq_next(int a, int b) { S2D *p = (S2D *)((char *)mnv_nodes + a * 28); if (p->a != 1) return -1; b++; if (b < p->n) return p->d[b]; return -1; }

/* Evasion sequence chosen by the distance to the player (word 3): bytes
   0xC, 0xB or 0xA of p's ai_pilot_specs record, resolved by mnv_seq_pick. */
int mnv_seq_by_range(char *p) {
    int s = ((Actor *)p)->weapon;
    int k = ((Actor *)p)->plr_dist;
    unsigned char *e = (unsigned char *)ai_pilot_specs + s * 28;
    int i, thr;
    unsigned char *n;
    if (k < 0x1000) k = 0;
    else if (k < 0x3000) k = 1;
    else k = 2;
    switch (k) {
    case 0: k = e[0xC]; break;
    case 1: k = e[0xB]; break;
    default: k = e[0xA]; break;
    }
    n = (unsigned char *)mnv_nodes + k * 28;
    if (n[0] != 2) return k;
    thr = *(unsigned char *)&sys_frame_count;
    for (i = 0; i < n[1]; i++) {
        if (!((n + i)[0xF] < thr)) break;
    }
    return (n + i)[2];
}

/* Sequence for shaking off an AI pursuer: byte 0xD of a's ai_pilot_specs
   record, resolved through a kind-2 entry. */
inline int mnv_seq_evade_tail(char *a) {
    int id = ((Actor *)a)->weapon;
    unsigned char *s = (unsigned char *)ai_pilot_specs + id * 28;
    int i = s[0xD];
    unsigned char *e = (unsigned char *)mnv_nodes + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&sys_frame_count;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Sequence for evading a missile: byte 0xE of a's ai_pilot_specs record when
   the player is a's pursuer, else 0xF, resolved through a kind-2 entry. */
inline int mnv_seq_evade_missile(char *a) {
    TgtRecord *b = tgt_records + ((Actor *)a)->tgt;
    unsigned char *s = (unsigned char *)ai_pilot_specs + ((Actor *)a)->weapon * 28;
    int i;
    unsigned char *e;
    int thr;
    int k;
    if (b->pursuer == 0) {
        i = s[0xE];
    } else {
        i = s[0xF];
    }
    e = (unsigned char *)mnv_nodes + i * 28;
    if (e[0] == 2) {
        thr = *(unsigned char *)&sys_frame_count;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Sequence for evading a pursuer that has held its lock too long: byte 4
   of a's ai_pilot_specs record, resolved through a kind-2 entry. */
inline int mnv_seq_evade_pursuer(char *a) {
    int id = ((Actor *)a)->weapon;
    unsigned char *s = (unsigned char *)ai_pilot_specs + id * 28;
    int i = s[4];
    unsigned char *e = (unsigned char *)mnv_nodes + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&sys_frame_count;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Resolves a kind-2 (random choice) mnv_nodes entry i by the frame counter; other kinds return i. */
inline int mnv_seq_pick(int i) {
    unsigned char *e = (unsigned char *)mnv_nodes + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&sys_frame_count;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-4),
   moving it on with ai_set_state; returns 1 when state 4 finds no next
   entry in the mnv_nodes table, else 0. The two helpers it uses are
   declared inline above: retail has them expanded here. */
int ai_evade_tail(char *p, int i)
{
    unsigned char *n;
    int a, b, x, s2;
    unsigned short *e;
    AiAcSpec *q;
    unsigned int u, v;

    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->mnv_seq_pos = 0;
        {TgtRecord *b = tgt_records + ((Actor *)p)->tgt;
        if (b->pursuer == 0) {
            ((Actor *)p)->mnv_seq = mnv_seq_by_range(p);
        } else {
            ((Actor *)p)->mnv_seq = mnv_seq_evade_tail(p);
        }}
        ai_set_state((Actor *)p, i, 1);
        break;
    case 1:
        ((Actor *)p)->c8A = 6;
        s2 = mnv_seq_leaf(((Actor *)p)->mnv_seq, ((Actor *)p)->mnv_seq_pos);
        e = (unsigned short *)((char *)mnv_nodes + s2 * 28);
        ((Actor *)p)->mnv_node = s2;
        ((Actor *)p)->speed_scale_fx = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        ((Actor *)p)->mnv_delay = e[2] + s2;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        ai_set_state((Actor *)p, i, 2);
        break;
    case 2:
        q = ai_ac_specs + ((Actor *)p)->spec;
        u = q->pitch_rate * 2 / 3;
        v = q->roll_rate * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        mnv_level_attitude((int)p, u, v);
        if (((Actor *)p)->mnv_delay == 0) {
            ai_set_state((Actor *)p, i, 3);
        } else {
            ((Actor *)p)->mnv_delay -= 1;
        }
        break;
    case 3:
        if (mnv_run_op((Actor *)p))
            ai_set_state((Actor *)p, i, 4);
        break;
    case 4:
        if (!mnv_keep_alt_band(p))
            return 0;
        {
            int aa = ((Actor *)p)->mnv_seq;
            int bb = ((Actor *)p)->mnv_seq_pos;
            S2C *q2 = (S2C *)((char *)mnv_nodes + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
        }
        if (x < 0) {
            ai_set_state((Actor *)p, i, 0);
            return 1;
        }
        ((Actor *)p)->mnv_seq_pos += 1;
        ai_set_state((Actor *)p, i, 1);
        break;
    }
    return 0;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-5),
   moving it on with ai_set_state; k chooses the entry source in state 0
   and the value stored at p + 0x8A in state 3. Returns 1 when state 5 finds
   no next entry in the mnv_nodes table, else 0. mnv_seq_evade_missile,
   mnv_seq_evade_pursuer and mnv_seq_leaf are declared inline above: retail has
   them expanded here. */
int ai_evade(char *p, int i, int k)
{
    int x, s2;
    unsigned short *e;
    AiAcSpec *q;
    unsigned int u, v;

    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->mnv_seq_pos = 0;
        {TgtRecord *b = tgt_records + ((Actor *)p)->tgt; /* FAKE(var): unused: the inlined helper reuses its loads */
        if (k) {
            ((Actor *)p)->mnv_seq = mnv_seq_evade_missile(p);
        } else {
            ((Actor *)p)->mnv_seq = mnv_seq_evade_pursuer(p);
        }}
        if (abs(((Actor *)p)->m.rot.roll) >= 0x31D || abs(((Actor *)p)->m.rot.pitch) >= 0xE4) {
            ((Actor *)p)->m.rot_rate.pitch = 0;
            ((Actor *)p)->m.rot_rate.roll = 0;
            ai_set_state((Actor *)p, i, 1);
        } else {
            ai_set_state((Actor *)p, i, 2);
        }
        break;
    case 1:
        q = ai_ac_specs + ((Actor *)p)->spec;
        if (mnv_level_attitude((int)p, q->pitch_rate, q->roll_rate))
            ai_set_state((Actor *)p, i, 2);
        break;
    case 2:
        ((Actor *)p)->c8A = 0;
        s2 = mnv_seq_leaf(((Actor *)p)->mnv_seq, ((Actor *)p)->mnv_seq_pos);
        e = (unsigned short *)((char *)mnv_nodes + s2 * 28);
        ((Actor *)p)->mnv_node = s2;
        ((Actor *)p)->speed_scale_fx = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        ((Actor *)p)->mnv_delay = e[2] + s2;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        ai_set_state((Actor *)p, i, 3);
        break;
    case 3:
        q = ai_ac_specs + ((Actor *)p)->spec;
        u = q->pitch_rate * 2 / 3;
        v = q->roll_rate * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        mnv_level_attitude((int)p, u, v);
        if (((Actor *)p)->mnv_delay == 0) {
            ((Actor *)p)->c8A = k ? 8 : 7;
            ai_set_state((Actor *)p, i, 4);
        } else {
            ((Actor *)p)->mnv_delay -= 1;
        }
        break;
    case 4:
        if (mnv_run_op((Actor *)p))
            ai_set_state((Actor *)p, i, 5);
        break;
    case 5:
        if (!mnv_keep_alt_band(p))
            return 0;
        {
            int aa = ((Actor *)p)->mnv_seq;
            int bb = ((Actor *)p)->mnv_seq_pos;
            S2C *q2 = (S2C *)((char *)mnv_nodes + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
        }
        if (x < 0) {
            ai_set_state((Actor *)p, i, 0);
            return 1;
        }
        ((Actor *)p)->mnv_seq_pos += 1;
        ai_set_state((Actor *)p, i, 2);
        break;
    }
    return 0;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-7),
   moving it on with ai_set_state; returns 1 when state 7 finds no next
   entry in the mnv_nodes table. mnv_seq_pick and mnv_seq_leaf are
   declared inline above: retail has them expanded here. */
int ai_attack_maneuvers(char *p, int i, int k)
{
    unsigned char *s = (unsigned char *)ai_pilot_specs + ((Actor *)p)->weapon * 28;
    int x, s2;
    unsigned short *e;
    AiAcSpec *q;
    unsigned int u, v;

    switch (((Actor *)p)->a[i]) {
    case 0:
        ((Actor *)p)->c8A = 5;
        ((Actor *)p)->speed_scale_fx = 0x1000;
        ((Actor *)p)->missiles_left = s[0x11];
        if (rand() / 128 % 255 + 1 > s[0x1A]) {
            ai_set_state((Actor *)p, i, 2);
        } else {
            ai_set_state((Actor *)p, i, 1);
        }
        break;
    case 2:
        ai_bank_to_target((Actor *)p);
        if (((Actor *)p)->missiles_left <= 0) {
            ai_set_state((Actor *)p, i, 3);
        }
        break;
    case 1:
        ai_fly_to_obj(p, k);
        if (((Actor *)p)->missiles_left <= 0) {
            ai_set_state((Actor *)p, i, 3);
        }
        break;
    case 3:
        ((Actor *)p)->mnv_seq_pos = 0;
        ((Actor *)p)->mnv_seq = mnv_seq_pick(s[5]);
        ai_set_state((Actor *)p, i, 4);
        break;
    case 4:
        ((Actor *)p)->c8A = 5;
        s2 = mnv_seq_leaf(((Actor *)p)->mnv_seq, ((Actor *)p)->mnv_seq_pos);
        e = (unsigned short *)((char *)mnv_nodes + s2 * 28);
        ((Actor *)p)->mnv_node = s2;
        ((Actor *)p)->speed_scale_fx = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        ((Actor *)p)->mnv_delay = e[2] + s2;
        ((Actor *)p)->m.rot_rate.pitch = 0;
        ((Actor *)p)->m.rot_rate.roll = 0;
        ai_set_state((Actor *)p, i, 5);
        break;
    case 5:
        q = ai_ac_specs + ((Actor *)p)->spec;
        u = q->pitch_rate * 2 / 3;
        v = q->roll_rate * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        mnv_level_attitude((int)p, u, v);
        if (((Actor *)p)->mnv_delay == 0) {
            ai_set_state((Actor *)p, i, 6);
        } else {
            ((Actor *)p)->mnv_delay -= 1;
        }
        break;
    case 6:
        if (mnv_run_op((Actor *)p))
            ai_set_state((Actor *)p, i, 7);
        break;
    case 7:
        if (mnv_keep_alt_band(p)) {
            int aa = ((Actor *)p)->mnv_seq;
            int bb = ((Actor *)p)->mnv_seq_pos;
            S2C *q2 = (S2C *)((char *)mnv_nodes + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
            if (x >= 0) {
                ((Actor *)p)->mnv_seq_pos += 1;
                ai_set_state((Actor *)p, i, 4);
            } else {
                ai_set_state((Actor *)p, i, 0);
                return 1;
            }
        }
        break;
    }
}

/* Event kind 0: activates object i (flags 0x300, byte 0x88 = 2) if it is alive. */
inline void evt_obj_activate(int i) { int *p = (int *)obj_table[i]; if (((Actor *)p)->hp > 0) { *(char*)((char*)p + 0x88) = 2; ((Actor *)p)->flags |= 0x300; } }

// name?: evt_obj_idle (event kind 1; clears byte 0x88, whose meaning is unknown)
inline void func_8005DE3C(int i) { *((char *)obj_table[i] + 0x88) = 0; }

/* Event kind 2: takes n hit points from object i if it is alive. */
inline void evt_obj_damage(int i, int n) {
    int *p = (int *)obj_table[i];
    if (((Actor *)p)->hp > 0) {
        ((Actor *)p)->hp -= n;
    }
}

/* Event kinds 4 (side 0) and 3 (side 1): adds the object bits m to
   evt_fail_mask or evt_goal_mask; when the bits set reach the mission's
   limit (flt_mission_info words 0x47, 0x46) the mission ends failed (0x10) or
   accomplished (4, as when no target objects remain). */
inline void evt_count_objs(int side, unsigned m) {
    int n;
    int i;
    if (side == 0) {
        n = 0;
        m = evt_fail_mask = evt_fail_mask | m;
        for (i = 0; i < 32; i++) {
            if (m & (1 << i)) n++;
        }
        if (n >= flt_mission_info[0x47]) {
            flt_ending = 1;
            flt_phase = 0x10;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
            game_state->ok = 0;
        }
    } else {
        n = 0;
        m = evt_goal_mask = evt_goal_mask | m;
        for (i = 0; i < 32; i++) {
            if (m & (1 << i)) n++;
        }
        if (n >= flt_mission_info[0x46]) {
            flt_phase = 4;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
        }
    }
}

/* Event kinds 5 and 6: ends the mission accomplished (a = 1, state 4) or
   failed (a = 0, state 0x10, with an extra case for flt_mission 0x20). */
inline void evt_end_mission(int a) {
    GameState *p;
    if (a) {
        flt_phase = 4;
    } else {
        p = game_state;
        flt_ending = 1;
        flt_phase = 0x10;
        p->ok = 0;
        if (flt_mission == 0x20 && (p->events & 2)) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            p->end_hp = hud_data->hp;
            p->end_time = sys_frame_count;
        }
    }
    plr_stage_time = 0; plr_stage = 0; flt_phase_time = 0;
}

/* Event kind 8: removes object i from the mission targets (flag 0x800). */
inline void evt_obj_clear_target(int i) {
    int *p = (int *)obj_table[i];
    ((Actor *)p)->flags &= ~0x800;
    if (((Actor *)p)->s90 == 4) {
        ((Actor *)p)->s90 = 0;
    }
}

/* Copies entry j of the rectangle table (flags, extents, offsets) into record i. */
void evt_set_map_obj(int i, int j) {
    MapObjKind *p = (MapObjKind *)(flt_map_obj_kinds + j * 12);
    int *q = (int *)(map_objs + i * 72);
    int f;
    if (p->f0 == 0) {
        f = 0x100;
        q[0] = q[0] & ~0x500;
    } else {
        f = p->f0;
        q[0] = q[0] | 0x400;
    }
    q[5] = f;
    q[8] = (p->size_x >> 1) + 0x14;
    q[9] = (p->size_z >> 1) + 0x14;
    q[11] = q[10] - ((p->height + 0x14) << 11);
    {
        int x = p->h30, y = p->h32;
        ((short *)q)[0x34 / 2] = 0;
        ((short *)q)[0x30 / 2] = x;
        ((short *)q)[0x32 / 2] = y;
    }
}

/* Event kind 10: plays the mission's queued message (evt_radio_msg_id) while its
   count lasts, then the follow-up cue. */
inline void evt_radio_msg(void) {
    int r;
    if (evt_radio_msg_count[0] != 0) {
        hud_msg_post(evt_radio_msg_id[0]);
        evt_radio_msg_count[0] = evt_radio_msg_count[0] - 1;
        if (evt_radio_msg_count[0] != 0) {
            r = evt_radio_cue[0];
        } else {
            r = evt_radio_cue_last[0];
        }
        if (r != 0) {
            hud_banner_post(r);
        }
    }
}

/* Event kind 11: has the CD queue start stream 1 (cdq_stream_ctl mode 1). */
inline void evt_switch_music(void) { cdq_stream_ctl(1,1,1); }

/* Runs event a: a group entry runs each listed sub-event; otherwise performs the action given by its kind. */
void evt_run(int a)
{
    unsigned char *e;
    int i;

    e = (unsigned char *)evt_table + a * 12;
    if (flt_phase & ~0x83)
        return;
    if (e[0] == 0) {
    switch (e[1]) {
    case 0:
        evt_obj_activate(((int *)e)[1]);
        break;
    case 1:
        func_8005DE3C(((int *)e)[1]);
        break;
    case 2:
        evt_obj_damage(((int *)e)[1], ((int *)e)[2]);
        break;
    case 3:
        evt_count_objs(1, ((int *)e)[1]);
        break;
    case 4:
        evt_count_objs(0, ((int *)e)[1]);
        break;
    case 5:
        evt_end_mission(1);
        break;
    case 6:
        evt_end_mission(0);
        break;
    case 7:
        hud_msg_post(USA_JPN(USA_FRA_GER(0x3C, 0x3B, 0x3A), 0x3B));
        hud_data->radar_clear = 1;
        break;
    case 8:
        evt_obj_clear_target(((int *)e)[1]);
        break;
    case 9:
        {
    MapObjKind *p;
    int *q;
    int f;
    p = (MapObjKind *)(flt_map_obj_kinds + ((int *)e)[2] * 12);
    f = p->f0;
    q = (int *)(map_objs + ((int *)e)[1] * 72);
    if (f == 0) {
        f = 0x100;
        q[0] = q[0] & ~0x500;
    } else {
        f = p->f0;
        q[0] = q[0] | 0x400;
    }
    q[5] = f;
    q[8] = (p->size_x >> 1) + 0x14;
    q[9] = (p->size_z >> 1) + 0x14;
    q[11] = q[10] - ((p->height + 0x14) << 11);
    {
        int x = p->h30, y = p->h32;
        ((short *)q)[0x34 / 2] = 0;
        ((short *)q)[0x30 / 2] = x;
        ((short *)q)[0x32 / 2] = y;
    }
        }
        break;
    case 10:
        evt_radio_msg();
        break;
    case 11:
        evt_switch_music();
        break;
    }
    } else {
        unsigned char *q = e;
        for (i = 0; i < q[1]; i++)
            evt_run((q + i)[2]);
    }
}

// name?: ai_script_child (no caller; identical to mnv_seq_child, owner table unknown)
int func_8005E608(S2C *p, int i) { int r; if (i < p->n) r = p->d[i]; else r = -1; return r; }

/* Follows the chain of links from node a while the entries are of kind 1; returns the node of kind 0 reached, or -1. */
inline int ai_script_leaf(int a, int b) {
    S2D *p = (S2D *)((char *)ai_script_nodes + a * 24);
    int v;
    switch (p->a) {
    case 0: return a;
    case 1:
        if (b >= p->n) v = -1; else v = p->d[b];
        if (v >= 0) return ai_script_leaf(v, b);
        return -1;
    }
}

/* Next step (b + 1) of script node a, or -1 when a is not a list or has no more. */
inline int ai_script_next(int a, int b) {
    S2D *p = (S2D *)((char *)ai_script_nodes + a * 24);
    int v;

    if (p->a != 1)
        return -1;
    b++;
    if (b >= p->n)
        v = -1;
    else
        v = p->d[b];
    return v;
}

/* First script node of the actor (+0x98). */
inline short ai_script_head(Actor *p) { return p->s98; }

typedef struct {
    u8 f0;
    u8 state;
    u8 pad[2];
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;
} D00Entry;

typedef struct {
    char pad0[4];
    int f4;
    char pad1[0x50];
} D00Entry88;

extern int ai_turn_and_level(Actor *p, int a, int b, int c, int d, int e, int f);
extern int ai_guard_point(Actor *p, int a, int *b);
extern int ai_escort(Actor *p, int a, int b);
extern int ai_goto_point(Actor *p, int a, int *b);
extern int ai_goto_point_level(Actor *p, int a, int *b);
extern int ai_attack_obj(Actor *p, int a, int b);
extern int ai_bomb_point(Actor *p, int a, int *b);
extern int ai_takeoff(Actor *p, int a);
extern int ai_lift_off(Actor *p);
extern int ai_vtol_takeoff(Actor *p);
extern int func_80058BEC(Actor *p);
extern int ai_loiter(Actor *p, int a, int *b);
extern int ai_vertical_launch(Actor *p);

/* Runs behaviour op e->state of the actor's current ai_script_nodes entry
   (+0xB8) with the entry's words as arguments; returns 0 while it runs and
   nonzero when it ends (-1 for some ops when their time runs out). */
int ai_run_op(Actor *pp, int arg1)
{
    Actor *p = (Actor *)pp;
    D00Entry *e;
    int f;
    int s2;

    e = (D00Entry *)(ai_script_nodes + p->script * 24);

    switch (e->state) {
    case 0:
        f = p->flags2 | 1;
        p->flags2 = f;
        s2 = 0;
        if (e->v0 < ((Actor *)p)->script_time) {
            s2 = 1;
            p->flags2 = f & ~1;
        }
        break;
    case 1:
        s2 = ai_turn_and_level(p, arg1, e->v0, e->v1, e->v2, e->v3, e->v4);
        break;
    case 2:
        ai_guard_point(p, arg1, &e->v0);
        s2 = ((Actor *)p)->script_time > e->v3;
        if (s2 != 0) {
            TgtRecord *q = tgt_records + p->tgt;

            if (q->target >= 0)
                tgt_clear_target((char *)p);
        }
        break;
    case 3:
        s2 = ai_escort(p, arg1, e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v1)
            s2 = 1;
        if (s2 != 0) {
            TgtRecord *q = tgt_records + p->tgt;

            if (q->target >= 0)
                tgt_clear_target((char *)p);
        }
        break;
    case 4:
        s2 = ai_goto_point(p, arg1, &e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v3)
            s2 = -1;
        break;
    case 5:
        s2 = ai_goto_point_level(p, arg1, &e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v3)
            s2 = -1;
        break;
    case 6:
        s2 = ai_engage(p, arg1, e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v1)
            s2 = -1;
        if (s2 != 0) {
            TgtRecord *q = tgt_records + p->tgt;

            if (q->target >= 0)
                tgt_clear_target((char *)p);
        }
        break;
    case 7:
        s2 = ai_attack_obj(p, arg1, e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v1)
            s2 = -1;
        if (s2 != 0) {
            TgtRecord *q = tgt_records + p->tgt;

            if (q->target >= 0)
                tgt_clear_target((char *)p);
        }
        break;
    case 8:
        s2 = ai_bomb_point(p, arg1, &e->v0);
        if (s2 == 0 && ((Actor *)p)->script_time > e->v3)
            s2 = -1;
        break;
    case 9:
        s2 = ai_takeoff(p, 0);
        break;
    case 10:
        s2 = ai_takeoff(p, 2);
        break;
    case 11:
        s2 = ai_lift_off(p);
        break;
    case 12:
        s2 = ai_vtol_takeoff(p);
        break;
    case 13:
        p->flags2 |= 4;
        s2 = ai_head_to(p, &e->v0, e->v3, e->v4);
        break;
    case 14:
        s2 = func_80058BEC(p);
        break;
    case 15:
        ai_loiter(p, arg1, &e->v0);
        s2 = ((Actor *)p)->script_time > e->v3;
        break;
    case 16:
        f = p->flags2 | 1;
        p->flags2 = f;
        s2 = 0;
        if (e->v0 < ((Actor *)p)->script_time) {
            s2 = 1;
            p->flags2 = f & ~1;
        } else {
            p->c8A = 9;
            p->m.vel.vx = 0;
            p->m.vel.vy = 0;
            p->m.vel.vz = 0;
            p->m.speed = 0;
            p->base_speed = 0;
            p->accel = 0x800;
            p->set_speed = 0;
        }
        break;
    case 17:
        p->flags2 &= ~4;
        s2 = ai_head_to(p, &e->v0, e->v3, e->v4);
        break;
    case 18:
        s2 = ai_vertical_launch(p);
        break;
    }
    return s2;
}

/* Steps the state of slot i of p (states 0-3): follows the event chain from
   the node at p + 0x98, runs the event entry when ai_run_op reports 1,
   and returns 1 when the node at p + 0x98 is negative or the chain has no
   next entry, else 0. */
int ai_script_step(Actor *p, int i)
{
    int v, t;

    switch (p->a[i]) {
    case 0:
        if (ai_script_head(p) < 0)
            return 1;
        v = *(int *)((char *)p + 0xA0);
        if (v & 0x10)
            *(int *)((char *)p + 0xA0) = v & ~0x10;
        else
            *(int *)((char *)p + 0xBC) = 0;
        ai_set_state(p, i, 1);
        return 0;
    case 1:
        t = ai_script_leaf(ai_script_head(p), *(int *)((char *)p + 0xBC));
        *(int *)((char *)p + 0xB8) = t;
        ai_set_state(p, i, 2);
        return 0;
    case 2:
        {
        int r = ai_run_op(p, i + 1);
        if (r == 0)
            return 0;
        if (r == 1) {
            S2D *q = (S2D *)((char *)ai_script_nodes + *(int *)((char *)p + 0xB8) * 24);
            t = *(short *)&q->d[0];
            if (t != 0xFF)
                evt_run(t);
        }
        }
        ai_set_state(p, i, 3);
        return 0;
    case 3:
        *(int *)((char *)p + 0xC0) = 0;
        if (ai_script_next(ai_script_head(p), *(int *)((char *)p + 0xBC)) < 0) {
            ai_set_state(p, i, 0);
            return 1;
        }
        *(int *)((char *)p + 0xBC) = *(int *)((char *)p + 0xBC) + 1;
        ai_set_state(p, i, 1);
        return 0;
    }
    return 0;
}
