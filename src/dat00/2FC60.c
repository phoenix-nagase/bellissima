#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Sets level i of the actor's state stack to v and clears the deeper levels,
   the four step words and the three motion words. */
void ai_set_state(Actor *p, int i, int v) {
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
   flag is set, and slows the speed at p[0x30 / 4] by 0x80. No caller: the
   users have inline copies. */
void obj_move_xz(int *p, int flag) {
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
    char *e;
    char *t;
    int id = ((Actor *)p)->map_obj;
    if (id >= 0) {
        t = flt_map_obj_kinds + ((Actor *)p)->map_obj_kind * 12;
        e = map_objs + id * 72;
        a[0] = *(short *)(t + 8);
        a[1] = *(short *)(t + 0xA);
        a[2] = 0;
        obj_place_relative(&((Actor *)p)->m.pos.vx, &((Actor *)p)->map_ofs_x, a, b);
        *(int *)(e + 0x38) = b[0] - p[0x24 / 4];
        *(int *)(e + 0x3C) = b[1] - p[0x28 / 4];
        *(int *)(e + 0x40) = b[2] - p[0x2C / 4];
    }
}

static inline void tail(int *p, int *pos) {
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

/* Sets the x and z velocity of object p from its heading (f38) and speed (f54 >> 5), then stores the offset to its transformed point as obj_map_offset does. */
void obj_velocity_from_heading(int *p) {
    int ang = ((Actor *)p)->m.rot.yaw;
    int s = ((Actor *)p)->m.speed >> 5;
    int x, z;
    int *pos = &((Actor *)p)->m.pos.vx;
    x = rsin(ang) * s >> 6;
    z = rcos(ang) * s >> 6;
    ((Actor *)p)->m.vel.vx = x;
    ((Actor *)p)->m.vel.vz = z;
    tail(p, pos);
}

/* Picks and runs a falling death: death_spin_dive, death_glide, death_spiral
   or death_blowup. When state a[a] of p is 0, picks
   1..4 from flt_phase_time (2 when f18 is 0) and clears the later states; then
   runs the handler of that state. Returns 1 for a state without one. */
int death_pick_fall(Actor *p, int a)
{
    int i;

    if (p->a[a] == 0) {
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
        death_spin_dive(p);
        break;
    case 2:
        death_glide(p);
        break;
    case 3:
        death_spiral(p);
        break;
    case 4:
        death_blowup(p, 0);
        break;
    default:
        return 1;
    }
}

/* Like death_pick_fall: when state a[a] of p is 0, picks death_blowup,
   death_roll or (flag 0x2000, or by model 0x26-0x2F) death_chain_blasts
   from flt_phase_time, then runs it. Returns 1 for a state without one.
   The first Japanese release tests hp 0 instead of the flag. */
int death_pick_blast(Actor *p, int a) {
    int i;

    if (p->a[a] == 0) {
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
        death_blowup(p, 1);
        break;
    case 2:
        death_roll(p);
        break;
    case 3:
        death_chain_blasts(p, p->a[a + 1]);
        break;
    default:
        return 1;
    }
}
