#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/demo.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
/* ALIAS: cam_obj's m.vel.vx under its own symbol, for the accesses that only
   match that way (cam.h has the fields other units name too) */
PART_NAME(int, cam_obj_vel_x, &cam_obj.m.vel.vx);


/* Moves the sky_rain_count rain records (three streaks each, set up when
   the stage has thunder) with the view: each point is kept in a 0x4000 cube
   around the word at 0x58 of actor obj_table[cam_target] (view modes 1
   and 2 in flight phases 1-3) or a fixed point, and a streak whose point
   jumped across the cube is flagged not to be drawn. */
void sky_rain_update(void)
{
    int pos[3];
    int i;
    int j;
    int *pp;
    RainDrop *rec;
    SVECTOR *src;
    SVECTOR *dst;
    int *flag;
    int cv;
    int cv3;

    if (sky_rain_count == 0)
        return;

    pp = pos;
    if ((flt_phase & 3) == 0) {
        pos[2] = 0;
        pos[0] = 0;
        pos[1] = 0xFFFE0000;
    } else if (cam_mode == 1 || cam_mode == 2) {
        pp = &obj_table[cam_target]->m.vel.vx;
    } else {
        pos[2] = 0;
        pos[0] = 0;
        pos[1] = 0xFFFE0000;
    }

    for (i = 0; i < sky_rain_count; i++) {
        rec = &sky_rain[i];
        for (j = 0; j < 3; j++) {
            src = &rec->v[j * 2];
            dst = &rec->v[j * 2 + 1];
            flag = &rec->vis[j];

            /* PERFRAME(step): a streak is drawn from the point's last place
               to this one, so its length is how far the view moved in one
               step, and the 0xFA1 below is a jump in one step. */
            dst->vx = src->vx;
            dst->vy = src->vy;
            dst->vz = src->vz;

            cv = (pp[0] >> 9) - 0x2000;
            src->vx = ((src->vx - cv) & 0x3FFF) - 0x2000;
            cv = (pp[1] >> 9) - 0x2000;
            src->vy = ((src->vy - cv) & 0x3FFF) - 0x2000;
            cv3 = (pp[2] >> 9) - 0x2000;
            src->vz = ((src->vz - cv3) & 0x3FFF) - 0x2000;

            if (abs(src->vx - dst->vx) >= 0xFA1 ||
                abs(src->vy - dst->vy) >= 0xFA1 ||
                abs(src->vz - dst->vz) >= 0xFA1)
                *flag = 0;
            else
                *flag = 1;
        }
    }
}

#define S16(a) (*(short *)(a))
#define S32(a) (*(int *)(a))

/* Per-frame game update: steps bullets and missiles, runs the player
   state for the current game mode, moves two stage-specific models and
   records visible objects. The rounds are stepped before the missiles and
   both before the actors move later in the step, so a missile homes on
   where its target was at the end of the previous step. */
int flt_update(void)
{
    int i;
    int cnt;
    int k;
    int r;
    int *o;
    Bullet *m;
    int *q;
    short sp[2];
    int pad[7]; /* FAKE(pad): frame size */

    cnt = 0;
    for (i = 0; i < 0x40; i++) {
        o = (int *)obj_table[i];
        if (o[0] & 0x3000)
            o[0] &= ~0x3000;
        /* PERFRAME(timer): an actor of this kind comes back 0x64 steps
           (3.3 s) after its death sequence ended (death_update keeps the
           mode's step count of that in state_timer, the word at 0xB4). */
        if (flt_phase == 1 && (o[0] & 0x200100) == 0x200000 && sys_frame_count - o[0xB4 / 4] > 0x64) {
            if ((rand() / 0x4000) & 1)
                SCRATCH->vec.vx = 0xF9A01000;
            else
                SCRATCH->vec.vx = 0xFAE1B000;
            SCRATCH->vec.vy = 0xFFBBE000;
            SCRATCH->vec.vz = 0x6665000;
            obj_respawn((Actor *)o, (char *)&SCRATCH->vec, -0x800);
        }
    }

    sky_rain_update();
    {
        MuzzleFlash *c = plr_muzzle_flash;
        if (c->flags & 0x100) {
            /* PERFRAME(step): the muzzle flash's time, t_step a step, until
               t_end. */
            c->t += c->t_step;
            if (c->t_end != 0 && c->t >= c->t_end)
                c->flags = 0;
        }
    }
    fx_sprite_update();
    fx_debris_update();

    for (i = 0; i < 0x40; i++) {
        if (!(((Bullet *)wpn_bullets)[i].flags & 0x100))
            continue;
        m = &((Bullet *)wpn_bullets)[i];
        if (replay_recording != 0) {
            int n = replay_fx_count;
            if (n < 0x30) {
                Rec24 *q = replay_fx_events + n;
                q->w0 = 0x504;
                q->x = m->x;
                q->y = m->y;
                q->z = m->z;
                q->a = m->tail_x;
                q->b = m->tail_y;
                q->c = m->tail_z;
                replay_fx_count = n + 1;
            }
        }
        /* PERFRAME(timer): a round lives life steps and can hit for its
           first hit_steps; it moves by its velocity each step (linear), and
           the swept test covers one step's path. A round at age == life is
           not removed in the step that brings it there: it stands still
           that one step (the test above fails) and the next step clears it
           (m->flags = 0 below). */
        if (m->age < m->life) {
            m->x += m->vel_x;
            m->y += m->vel_y;
            m->z += m->vel_z;
            m->age++;
            if (m->age < m->hit_steps && (k = col_find_obj_swept((int *)m, (int *)&SCRATCH->vec)) >= 0) {
                int dead;
                int *t = (int *)obj_table[k];
                t[0] |= 0x2000;
                dead = t[6] < 1;
                if (m->flags & 0x40)
                    obj_table[k]->hp -= 10;
                else
                    obj_table[k]->hp -= 7;
                if (!dead && !(m->flags & 0x3F)) {
                    cam_start_kill_view(k);
                    if (obj_table[k]->flags & 0x800)
                        plr_view_target = k;
                }
                if ((flt_options & 8) && k == 0)
                    pad_vib_start(2, 4);
                snd_play_at(0x21, 0x40, &m->x);
                if (k == 0) {
                    int t;
                    SCRATCH_VAL(vec.vx) = obj_table[k]->m.pos.vx + ((rand() / 512 % 64 - 0x20) << 11);
                    t = obj_table[k]->m.pos.vy + ((rand() / 512 % 64 - 0x20) << 11);
                    SCRATCH->vec.vy = t;
                    t = obj_table[k]->m.pos.vz + ((rand() / 512 % 64 - 0x20) << 11);
                    SCRATCH->vec.vz = t;
                    fx_spawn_debris((int *)&SCRATCH->vec, 0, 0, 0x10000118);
                }
            } else {
                int *v = &m->x;
                k = col_test_world(m->flags, v, 0);
                if (k == 0)
                    continue;
                snd_play_at(0x21, 0x40, v);
                if (k == 1)
                    fx_spawn_explosion(v, 0x1E, 0x80, 4);
                else if (k == 2)
                    fx_spawn_explosion(v, 0x14, 0x80, 5);
                else
                    fx_spawn_explosion(v, 0x14, 0x80, 0x30);
            }
        }
        m->flags = 0;
    }

    for (i = 0; i < 0x10; i++) {
        Missile *b;
        int s;
        int kk;
        if (!(wpn_missiles[i].flags & 0x100))
            continue;
        b = &wpn_missiles[i];
        /* A missile at its life does the same as a round: it stands still
           one step, and the next step clears it. */
        if (b->age < b->life) {
            s = -1;
            if (replay_recording != 0) {
                int n = replay_fx_count;
                if (n < 0x30) {
                    Rec24 *rec = replay_fx_events + n;
                    rec->w0 = 0x503;
                    rec->x = b->pos.vx;
                    rec->y = b->pos.vy;
                    rec->z = b->pos.vz;
                    rec->a = b->rot.pitch;
                    rec->b = b->rot.yaw;
                    rec->c = b->rot.roll;
                    replay_fx_count = n + 1;
                }
            }
            /* PERFRAME(emit): one puff of smoke per missile per step: the
               trail's spacing is the missile's speed. Kind 1 has none of
               0x100/0x200/0x400, so a puff neither drifts, grows nor turns:
               it only fades over 6 steps with one picture. */
            fx_spawn_smoke((int *)b, 0x1E, 0x2B, 1);
            kk = b->target;
            /* PERFRAME(timer): the missile homes from its guide_from to its
               guide_until step of age. */
            if (kk >= 0 && obj_table[kk]->hp > 0 && b->age >= b->guide_from && b->age < b->guide_until) {
                int v;
                r = vec_local_angles(&b->rot.pitch, (int *)b, &obj_table[kk]->m.pos.vx, sp);
                v = sp[0];
                b->rot_rate.pitch = v;
                /* PERFRAME(step): the missile turns at most 7 angle units a
                   step on each axis (18 degrees a second). */
                if (v > 7)
                    b->rot_rate.pitch = 7;
                else if (v < -7)
                    b->rot_rate.pitch = -7;
                v = sp[1];
                b->rot_rate.yaw = v;
                if (v > 7)
                    b->rot_rate.yaw = 7;
                else if (v < -7)
                    b->rot_rate.yaw = -7;
                b->rot_rate.roll = 0;
                obj_turn(&b->rot.pitch, &b->rot_rate.pitch);
                /* PERFRAME(step): it is taken to hit when the target is
                   nearer than it flies in one step (speed >> 11) and dead
                   ahead. The test runs before the missile's own move
                   (obj_move below) and the explosion is put at the
                   target's place as the step began: missiles are stepped
                   before the actors move. */
                if (r < (b->speed >> 11) && abs(b->rot_rate.pitch) < 0x24 && abs(b->rot_rate.yaw) < 0x24)
                    s = b->target;
                obj_velocity_from_angles(b);
                obj_move((int *)b);
            } else {
                obj_velocity_from_angles(b);
                /* PERFRAME(step): unguided, it moves by its velocity each
                   step. */
                b->pos.vx += b->vel.vx;
                b->pos.vy += b->vel.vy;
                b->pos.vz += b->vel.vz;
            }
            /* PERFRAME(step): it gains 0xB2A of speed a step, up to
               max_speed; its age counts steps (timer), up to life. */
            b->speed += 0xB2A;
            if (b->max_speed < b->speed)
                b->speed = b->max_speed;
            b->age++;
            if (s < 0)
                s = col_find_obj(b);
            if (s >= 0) {
                if (flt_phase & 1) {
                    Actor **e = &obj_table[s];
                    int hp;
                    Actor *t = *e;
                    t->flags |= 0x1000;
                    hp = t->hp;
                    (*e)->hp -= b->damage & 0x7F;
                    if (hp > 0 && !(b->flags & 0x3F)) {
                        cam_start_kill_view(s);
                        if ((*e)->flags & 0x800)
                            plr_view_target = s;
                    }
                }
                if ((flt_options & 8) && s == 0)
                    pad_vib_start(1, 4);
                snd_play_at(0x26, 0x40, b);
                fx_spawn_explosion(&obj_table[s]->m.pos.vx, 0x32, 0x80, 0x10);
            } else {
                s = col_test_world(b->flags, (int *)b, 1);
                if (s == 0)
                    continue;
                snd_play_at(0x26, 0x40, b);
                if (s == 1)
                    fx_spawn_explosion((int *)b, 0x46, 0x80, 4);
                else
                    fx_spawn_explosion((int *)b, 0x32, 0x80, 0x10);
            }
        }
        b->owner->missiles_out--;
        b->flags = 0;
    }

    /* In phase 2 (the mission's first seconds) the player's step is
       plr_update_ground alone: no attitude or matrices. */
    if (flt_phase == 2) {
        plr_update_ground((Actor *)plr_actor, &plr_actor->m);
    } else if (flt_phase & 0x100) {
        plr_land(plr_actor);
        RETURN_UNSET;
    } else if (flt_phase & 0x14) {
        if (flt_mission == 0x1F && flt_phase == 4 && !(game_state->events & 1)) {
            flt_ending = 1;
            flt_start_locked = 1;
        }
        /* PERFRAME(timer): the first 0x3C steps (2 s) of the phase. */
        if ((flt_phase & 4) && !(flt_mission_flags & 0x400) && flt_phase_time < 0x3C) {
            plr_update_attitude(plr_actor);
            plr_update_matrices(plr_actor);
            plr_update_ground((Actor *)plr_actor, &plr_actor->m);
        }
        plr_orbit_view(plr_actor);
    } else if (!(flt_phase & 8)) {
        PS *p = plr_actor;
        q = &p->m.pos.vx;
        if (sys_paused == 0 && (pad_pressed & 0x20000)) {
            if (cam_mode == 1)
                cam_mode = 2;
            else
                cam_mode = 1;
            cam_target = 0;
        }
        plr_update_attitude(p);
        plr_update_matrices(p);
        if (pad_held & 0x400) {
            if ((pad_pressed & 0x400) || (flt_phase == 1 && flt_phase_time == 0))
                snd_play(0x1D, 0x60, 0x60);
            /* PERFRAME(emit): the gun's rate of fire: 0x50 a step (0x6E for
               the aircraft that alternate barrels, once they have), a round
               at each 0x100, so 9.4 (12.9) rounds a second. Already a
               fraction kept between steps; scales linearly. */
            if (p->plr_flags & 0x10)
                p->gun_accum += 0x6E;
            else
                p->gun_accum += 0x50;
            /* PERFRAME(step): the gun's ammunition goes down by 0x180 for
               each step the trigger is held, whatever the rounds fired. */
            p->gun_ammo -= 0x180;
            if (p->gun_ammo < 0) {
                p->gun_ammo = 0;
                p->gun_accum = 0;
            }
            if (cam_mode == 1) {
                MuzzleFlash *c = plr_muzzle_flash;
                if (!(c->flags & 0x100)) {
                    c->flags = 0x100;
                    c->t = 0;
                }
            }
        } else {
            snd_stop(0x1D);
            p->gun_accum = 0xFF;
        }
        if (p->gun_accum >= 0x100 || ((pad_pressed & 0x800) && p->missiles_out < 4)) {
            SCRATCH->sv.vx = S32((char *)q + 0x10);
            SCRATCH->sv.vy = S32((char *)q + 0x14);
            SCRATCH->sv.vz = S32((char *)q + 0x18);
            RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
            SetRotMatrix(&SCRATCH->mat);
            SCRATCH->mat.t[2] = 0;
            SCRATCH->mat.t[1] = 0;
            SCRATCH->mat.t[0] = 0;
            SetTransMatrix(&SCRATCH->mat);
        }
        if (p->gun_accum >= 0x100) {
            if (cam_mode == 1) {
                SCRATCH->sv.vx = -0x3C;
                SCRATCH->sv.vy = 0x3C;
            } else {
                SCRATCH->sv.vx = -0xA;
                SCRATCH->sv.vy = 0xA;
            }
            SCRATCH->sv.vz = (p->m.speed >> 11) + 0x180;
            switch (p->ac_flags & 0x30000000) {
            case 0x10000000:
                SCRATCH_VAL(sv.vx) = -SCRATCH_VAL(sv.vx);
                break;
            case 0x20000000:
                if (p->plr_flags & 8)
                    SCRATCH_VAL(sv.vx) = -SCRATCH_VAL(sv.vx);
                p->plr_flags = (p->plr_flags | 0x10) ^ 8;
                break;
            case 0x30000000:
                SCRATCH->sv.vx = 0;
                break;
            }
            RotTrans(&SCRATCH->sv, &SCRATCH->vec, &SCRATCH->flag);
            {
                int *o = (int *)&SCRATCH->vec;
                o[0] = q[0] + (o[0] << 11);
                o[1] = q[1] + (o[1] << 11);
                o[2] = q[2] + (o[2] << 11);
            }
            wpn_spawn_bullet((char *)p, (char *)q, (char *)&SCRATCH->vec, 0);
            p->gun_accum &= 0xFF;
        }
        plr_update_ground((Actor *)p, (Motion *)q);
        if (p->missile_rails >= 5)
            p->missile_rails = 2;
        if (pad_pressed & 0x800) {
            if (cam_mode != 3 && p->missiles > 0 && p->missiles_out < p->missile_rails) {
                snd_play(0x1F, 0x60, 0x60);
                switch ((p->missiles + 3) & (p->missile_rails - 1)) {
                case 0:
                    SCRATCH->sv.vx = 0x1E;
                    break;
                case 1:
                    SCRATCH->sv.vx = -0x1E;
                    break;
                case 2:
                    SCRATCH->sv.vx = 0x3C;
                    break;
                case 3:
                    SCRATCH->sv.vx = -0x3C;
                    break;
                }
                SCRATCH->sv.vy = 0x14;
                SCRATCH->sv.vz = 0;
                RotTrans(&SCRATCH->sv, &SCRATCH->vec, &SCRATCH->flag);
                {
                    int *o = (int *)&SCRATCH->vec;
                    o[0] = q[0] + (o[0] << 11);
                    o[1] = q[1] + (o[1] << 11);
                    o[2] = q[2] + (o[2] << 11);
                }
                wpn_spawn_missile((char *)p, q, &SCRATCH->vec, (p->ac_flags & 0xF0F00) | *(u8 *)&p->target);
                p->missiles--;
            }
        }
    }

    if (cam_mode == 3) {
        /* PERFRAME(timer): the kill view ends 0x5A steps (3 s) after its
           target stopped being alive and drawn, counted in cam_kill_time. */
        if ((obj_table[cam_target]->flags & 0x4000100) != 0x100)
            cam_kill_time++;
        if ((pad_pressed & 0x1F00) || cam_kill_time > 0x5A) {
            cam_target = 0;
            cam_mode = cam_mode_saved;
        }
    }
    if (plr_actor->hp <= 0 && flt_phase != 8) {
        flt_phase = 8;
        plr_stage_time = 0;
        plr_stage = 0;
        flt_phase_time = 0;
    }
    if (flt_phase & 8) {
        if (flt_mission == 0x20 && (game_state->events & 2)) {
            flt_ending = 1;
            flt_start_locked = 1;
        }
        plr_crash(plr_actor);
    }
    if (flt_mission == 0x21) {
        short **t = map_models;
        if (t[0x374 / 4] != t[0x414 / 4] && (obj_table[2]->flags & 0x100) && (map_objs[1].flags & 0x400))
            t[0x374 / 4] = t[0x414 / 4];
        if (flt_mission == 0x21 && (obj_table[2]->flags & 0x100)) {
            short *a = map_models[map_objs->model];
            short *c;
            /* FAKE(asm): a hard-register v keeps its load below the count shift; as a pseudo the load is scheduled first and the flt_ending constant lands above c */
            register int v HARD_REG("$2");
            /* PERFRAME(step): mission 0x21's model rises one unit a step
               until -0x40. */
            if (flt_stage_model_y_ofs < -0x40)
                flt_stage_model_y_ofs++;
            else
                flt_stage_model_y_ofs = -0x40;
            c = a + 8;
            flt_ending = 1;
            c += ((MapModel *)a)->nvert * 4;
            v = flt_stage_model_y_ofs;
            a[0x19] = a[0x1D] = a[0x21] = a[0x25] = v;
            c[0x11] = c[0x15] = c[0x19] = c[0x1D] = v * 4;
            /* FAKE(var): stands in for retail's reload after the vertex stores */
            map_objs->y_min = map_objs->y_max + (*(volatile int *)&flt_stage_model_y_ofs << 12);
        }
    }
    if (flt_mission == 0x19) {
        if (flt_phase & 4) {
            MapObj *d = map_objs;
            d[0].flags &= ~0x100;
            d[1].flags &= ~0x100;
        /* PERFRAME(timer): mission 0x19: a stretch of the mission's time,
           in steps since its start; the PAL releases have their own counts,
           so these are times (180 s to 270 s), and the height below moves
           16 a step at its start and end. */
        } else if ((u32)(sys_frame_count - NTSC_PAL(0x1518, 0x1194)) < NTSC_PAL(0xA8D, 0x8CB)) {
            short *a;
            SVECTOR *c;
            int v;
            flt_ending = 1;
            a = map_models[map_objs->model];
            if (sys_frame_count < NTSC_PAL(0x1549, 0x11C5))
                flt_stage_model_y_ofs = (NTSC_PAL(0x1548, 0x11C4) - sys_frame_count) * 16 + 0x80;
            else if (sys_frame_count >= NTSC_PAL(0x1F74, 0x1A2E))
                flt_stage_model_y_ofs = (sys_frame_count - NTSC_PAL(0x1F74, 0x1A2E)) * 16 + 0x80;
            else
                flt_stage_model_y_ofs = 0x80;
            c = (SVECTOR *)(a + 8);
            /* FAKE(var): v set in two steps is not raised onto its stores, so the pointer bump stays below it */
            v = flt_stage_model_y_ofs >> 1;
            v = -v;
            c[4].vy = c[5].vy = c[6].vy = c[7].vy = v;
            c += ((MapModel *)a)->nvert;
            c[4].vy = c[5].vy = c[6].vy = c[7].vy = v * 4;
            for (i = 0; i < map_obj_count; i++) {
                MapObj *e = map_objs + i;
                if ((e->flags & 0x2000100) == 0x2000100)
                    e->y_min = e->y_max - (flt_stage_model_y_ofs << 11);
            }
        }
    }
    if (flt_phase == 0x40)
        RETURN_UNSET;

    tgt_frame();
    for (i = 1; i < 0x40; i++) {
        int f;
        o = (int *)obj_table[i];
        f = o[0];
        if (f & 0x100) {
            q = o + 9;
            if (f & 0x200) {
                o[7] = map_tile_height(q);
                o[3] = vec_distance(&plr_actor->m.pos.vx, q);
                ai_update((char *)o);
            }
            if (replay_recording != 0) {
                int n = replay_fx_count;
                if (n < 0x30 && (f & 0x400) && o[3] <= 0x8000) {
                    Rec24 *rec = replay_fx_events + n;
                    rec->w0 = o[0] & ~0xF;
                    rec->x = o[9];
                    rec->y = o[10];
                    rec->z = o[11];
                    rec->a = o[13];
                    rec->b = o[14];
                    rec->c = o[15];
                    rec->d = o[1];
                    replay_fx_count = n + 1;
                }
            }
            if (f & 0x800)
                cnt++;
        }
    }
    if (tgt_flyby_obj != 0)
        snd_pan_1c_at(0x60, &obj_table[tgt_flyby_obj]->m.pos.vx);
    else
        snd_set_volume(0x1C, 1, 1);

    for (i = 0; i < map_obj_count; i++) {
        MapObj *t = map_objs + i;
        int f = t->flags;
        if (f & 0x100) {
            if (f & 0xFF) {
                int *a;
                int d;
                int k = f & 0x3F;
                a = (int *)obj_table[k];
                t->x = a[9] + t->ofs.w[0];
                t->y = a[10] + t->ofs.w[1];
                t->z = a[11] + t->ofs.w[2];
                t->cell_x = ((t->x >> 11) + 0x80000) >> 12;
                d = t->y_min - t->y_max;
                t->y_max = t->y;
                t->y_min = t->y + d;
                t->cell_z = (0x81000 - (t->z >> 11)) >> 12;
                t->rot_y = obj_table[k]->m.rot.yaw;
            }
            if (replay_recording != 0) {
                if (!(t->flags & 0x4000000)) {
                    int n = replay_fx_count;
                    if (n < 0x30 && abs(t->x - plr_actor->m.pos.vx) <= 0x7FFFFFF && abs(t->z - plr_actor->m.pos.vz) <= 0x7FFFFFF) {
                        Rec24 *rec = replay_fx_events + n;
                        rec->w0 = (t->flags & ~0xF) | 8;
                        rec->x = t->x;
                        rec->y = t->y;
                        rec->z = t->z;
                        rec->a = t->rot_x;
                        rec->b = t->rot_y;
                        rec->c = t->rot_z;
                        rec->d = t->model;
                        replay_fx_count = n + 1;
                    }
                }
            }
        }
    }
    if (flt_mission == 0x21 && flt_phase == 1 && obj_table[2]->hp <= 0) {
        flt_phase = 4;
        plr_stage_time = 0;
        plr_stage = 0;
        flt_phase_time = 0;
    }
    if (cnt == 0 && flt_phase == 1) {
        flt_phase = 4;
        plr_stage_time = 0;
        plr_stage = 0;
        flt_phase_time = 0;
    }
    FELL_OFF(0);
}

/* Rebuilds the player's matrices: from the angles at 0x34 and 0x68 when
   word 0x60 of game_state is 1 or bit 0 of 0x110 is set, otherwise by
   turning the 0x68 matrix locally with mat_rotate_local; then the velocity
   from the matrix and the speed at 0x54.
   Note: expert_ctrl is 1 by default (bit 0 of pad_mode_flags is set), so
   the angle branch is the usual one (whole angles, the novice behaviour)
   and the mat_rotate_local branch is the 0 case; the name looks reversed
   (unverified; compare the key config's CONTROL TYPE).
   Like plr_update_attitude, a pure function of the player's record, the pad
   globals, hud_target_screen_dist, flt_phase and game_state (apart from
   snd_set_note, which is in the attitude only): run again on a restored
   record it gives identical results. */
void plr_update_matrices(PS *p)
{
    Motion *q = &p->m;

    if (game_state->expert_ctrl == 1 || (p->plr_flags & 1)) {
        mat_from_angles((int *)(&p->m.rot), (int *)(&p->imat), (short *)(&p->mat));
        mat_from_angles((int *)(&p->m.path), (int *)(&p->path_imat), (short *)(&p->path_mat));
        obj_velocity_from_matrix((void *)((&p->path_mat)), &p->m.vel.vx, p->m.speed);
    } else {
        mat_rotate_local((int *)&p->m.path_rate, (int *)(&p->path_imat), (short *)(&p->path_mat), (intptr_t)(&p->m.path));
        obj_velocity_from_matrix((void *)((&p->path_mat)), &p->m.vel.vx, p->m.speed);
        p->imat = p->path_imat;
        p->mat = p->path_mat;
        q->rot = q->path;
    }
}

/* Adds half a turn to a 12-bit angle. */
#define WRAP12(x) \
    { \
        int u = (x) + 0x800; \
        (x) = u; \
        if (u >= 0x1000) \
            (x) = u & 0xFFF; \
    }
/* lim = plr_pitch_speed_tab interpolated at x (4-bit index, 8-bit fraction). */
#define INTERP8(x) \
    { \
        int t = (x); \
        idx = t >> 8 & 0xF; \
        n = t & 0xFF; \
        if (n != 0) { \
            lim = plr_pitch_speed_tab[idx + 1] - plr_pitch_speed_tab[idx]; \
            lim = lim * n / 256; \
            lim += plr_pitch_speed_tab[idx]; \
        } else \
            lim = plr_pitch_speed_tab[idx]; \
    }

/* Per-frame attitude update of the player record: decays or integrates the
   three angular rates (0x11C, 0x120, 0x124), applies them to the angles at
   0x68..0x70 with wrap-around, updates the speed word 0x118 from the pitch
   table plr_pitch_speed_tab and sets or clears bit 0 of 0x110 when the speed falls
   under a limit taken from the height table plr_alt_min_speed_tab.
   A pure function of the player's record, the pad globals,
   hud_target_screen_dist, flt_phase and game_state, apart from snd_set_note:
   run again on a restored record it gives identical results. */
void plr_update_attitude(PS *p)
{
    Motion *q;
    int k;
    int lim;
    int extra;
    int n;
    int idx;

    extra = 0;
    k = p->model;
    q = &p->m;
    if (p->plr_flags & 1) {
        {
            int t = p->m.path.pitch;

            /* PERFRAME(step): stalled: the nose drops 0x20 angle units a
               step while above level; below level by (pitch + 0x400) >> 5 a
               step, between 1 and 0x20 (ease: a 32nd of what is left to
               straight down). */
            if (t >= -0x3C9) {
                if (t >= 0)
                    p->m.path.pitch = t - 0x20;
                else {
                    lim = (t + 0x400) >> 5;
                    if (lim > 0x20)
                        lim = 0x20;
                    else if (lim <= 0)
                        lim = 1;
                    q->path.pitch -= lim;
                }
            }
        }
        q->rot.pitch = q->path.pitch;
        {
            int t = p->ctl_roll;

            if (t > 0) {
                /* PERFRAME(step): stalled: each control rate returns to
                   zero by its aircraft's roll_ret, pitch_ret, yaw_step a
                   step. */
                p->ctl_roll = t - plr_ac_specs[k].roll_ret;
                if (p->ctl_roll < 0)
                    p->ctl_roll = 0;
            } else if (t < 0) {
                p->ctl_roll = t + plr_ac_specs[k].roll_ret;
                if (p->ctl_roll > 0)
                    p->ctl_roll = 0;
            }
        }
        {
            int t = p->ctl_pitch;

            if (t > 0) {
                p->ctl_pitch = t - plr_ac_specs[k].pitch_ret;
                if (p->ctl_pitch < 0)
                    p->ctl_pitch = 0;
            } else if (t < 0) {
                p->ctl_pitch = t + plr_ac_specs[k].pitch_ret;
                if (p->ctl_pitch > 0)
                    p->ctl_pitch = 0;
            }
        }
        {
            int t = p->ctl_yaw;

            if (t > 0) {
                p->ctl_yaw = t - plr_ac_specs[k].yaw_step;
                if (p->ctl_yaw < 0)
                    p->ctl_yaw = 0;
            } else if (t < 0) {
                p->ctl_yaw = t + plr_ac_specs[k].yaw_step;
                if (p->ctl_yaw > 0)
                    p->ctl_yaw = 0;
            }
        }
        p->yaw_hold = 0;
    } else if (((GameState *)FIXED_RAM(0x80010000))->expert_ctrl == 1)
        /* expert_ctrl == 1 selects plr_steer_2axis (and, below, the
           angle-kept attitude). */
        plr_steer_2axis(p);
    else
        extra = plr_steer_3axis(p);
    if (p->flags & 0x1000) {
        int v;

        idx = ((q->rot.roll + 0x880) >> 8) + 1 & 0xF;
        v = game_state->level;
        n = (unsigned)p->ac_flags >> 20 & 0xF;
        if (v != 0)
            n -= v;
        if (n < 0)
            n = 0;
        switch (n) {
        case 0:
            n = 0xF;
            break;
        case 1:
            n = 0xD;
            break;
        case 2:
            n = 0xA;
            break;
        case 3:
            n = 8;
            break;
        default:
            n = 4;
            break;
        }
        /* PERFRAME(pulse): a hit's kick: actor flag 0x1000 is set by a
           missile's hit (in flt_update's missile loop, before the player's
           step of the same game step) and cleared at the next step's start
           (flt_update), so this adds to the control rates once per hit. Must stay once,
           whatever the step. */
        p->ctl_yaw += plr_roll_ctl_yaw_tab[idx] * n;
        p->ctl_pitch += plr_roll_ctl_pitch_tab[idx] * n;
    }
    if (((GameState *)FIXED_RAM(0x80010000))->expert_ctrl == 1) {
        /* PERFRAME(step): with expert_ctrl 1: each angle of the path turns by
           its control rate >> 8 a step. The rate's low 8 bits are dropped
           at each step, so a shorter step must add them up, not shift. */
        if (abs(q->path.roll) > 0x400) {
            q->path.pitch -= p->ctl_pitch >> 8;
            q->path.roll -= p->ctl_roll >> 8;
            q->path.yaw -= p->ctl_yaw >> 8;
        } else {
            q->path.pitch += p->ctl_pitch >> 8;
            q->path.roll += p->ctl_roll >> 8;
            q->path.yaw += p->ctl_yaw >> 8;
        }
        {
            int t = q->path.pitch;

            if (t > 0x400) {
                q->path.pitch = 0x800 - t;
                WRAP12(q->path.yaw);
                WRAP12(q->path.roll);
            } else if (t < -0x400) {
                q->path.pitch = -0x800 - t;
                WRAP12(q->path.yaw);
                WRAP12(q->path.roll);
            }
        }
        {
            int t = q->path.yaw;

            if (t > 0x800)
                q->path.yaw = t - 0x1000;
            else if (t < -0x800)
                q->path.yaw = t + 0x1000;
        }
        {
            int t = q->path.roll;

            if (t > 0x800)
                q->path.roll = t - 0x1000;
            else if (t < -0x800)
                q->path.roll = t + 0x1000;
        }
        p->pitch_defl = p->ctl_pitch >> 6;
        p->roll_defl = p->ctl_yaw >> 4;
        p->yaw_defl = p->ctl_yaw >> 7;
        q->rot.pitch = q->path.pitch;
        q->rot.yaw = q->path.yaw;
        q->rot.roll = q->path.roll + p->roll_defl;
    } else {
        int t;

        p->pitch_defl = p->ctl_pitch / 64;
        p->roll_defl = p->ctl_roll / 64;
        p->yaw_defl = p->ctl_yaw / 32;
        /* PERFRAME(step): the path's turn of this step (mat_rotate_local
           turns the matrix by it in plr_update_matrices): the control rates
           >> 8 (whole angle steps: one step is about 0.6 px of motion on
           screen at the chase distance), plus what the roll adds to yaw and pitch from the tables.
           Angle units a step. */
        q->path_rate.pitch = p->ctl_pitch >> 8;
        q->path_rate.roll = (p->ctl_roll + extra) >> 8;
        t = p->ctl_yaw / 256;
        q->path_rate.yaw = t;
        idx = (q->path.roll + 0x800) >> 8 & 0xF;
        q->path_rate.yaw = t + plr_roll_path_yaw_tab[idx];
        q->path_rate.pitch += plr_roll_path_pitch_tab[idx];
    }
    {
        int t = p->throttle;

        snd_set_note(0x18, ((t >> 24) + 0x1E) << 8 | (t >> 17 & 0x7F));
    }
    if (flt_phase == 1) {
        int t;

        plr_throttle(p);
        if (abs(q->rot.roll) < 0x400) {
            INTERP8(q->rot.pitch + 0x400);
        } else {
            INTERP8(-q->rot.pitch + 0xC00);
        }
        /* PERFRAME(step): the speed word gains lim << 5 a step from the
           pitch (plr_pitch_speed_tab: diving speeds up, climbing slows). */
        p->throttle += lim << 5;
        q->speed = p->throttle >> 9;
        if (q->pos.vy < (int)0xF8AD0000)
            lim = 0x08190000;
        else {
            int v = abs(q->pos.vy);

            idx = v >> 22;
            n = v >> 11 & 0x7FF;
            if (idx == 0)
                lim = 0x9600;
            else if (idx >= 0x1C)
                lim = 0x08190000;
            else if (n != 0) {
                lim = plr_alt_min_speed_tab[idx + 1] - plr_alt_min_speed_tab[idx];
                lim = lim * n >> 11;
                lim += plr_alt_min_speed_tab[idx];
            }
            else
                lim = plr_alt_min_speed_tab[idx];
            lim = (lim >> 8) * (0x200 - plr_ac_specs[k].spd_loss);
            if (lim < 0x9600)
                lim = 0x9600;
            if (p->plr_flags & 1)
                lim += 0x9600;
        }
        if ((flt_mission_flags & 0x400) && q->speed < 0x18000) {
            q->speed = 0x18000;
            p->throttle = 0x03000000;
        }
        if (q->speed < lim && !(flt_phase & 0x100))
            p->plr_flags |= 1;
        else
            p->plr_flags &= ~1;
    }
}

/* Moves the control values at 0x120 and 0x124 toward the current input
   (the bits of pad_held, or the analog values pad_axes[1] and pad_axes[2]
   when pad_axis_mask selects them) at rates from the plr_ac_specs entry o[2],
   then decays the word at 0x70 and keeps bit 1 of the flags at 0x110. The
   pitch's limit and rate are lower while the target is within 0x100 of the
   sight on the screen (hud_target_screen_dist, which the HUD works out as it
   draws in the frame after a step, so it feeds the next step's steering one
   frame late): an aim assist. */
void plr_steer_2axis(PS *o)
{
    int idx = o->model;
    Motion *q = &o->m;
    int k;
    int a, b;

    if (o->m.pos.vy > (int)0xFFE0C000)
        k = o->roll_ret[2];
    else if (o->m.pos.vy < (int)0xFC568000)
        k = o->roll_ret[0];
    else
        k = o->roll_ret[1];

    if (hud_target_screen_dist < 0x100) {
        a = plr_ac_specs[idx].pitch_max * (hud_target_screen_dist + 0x300) >> 10;
        b = plr_ac_specs[idx].pitch_acc * (hud_target_screen_dist + 0x300) >> 10;
    } else {
        a = plr_ac_specs[idx].pitch_max;
        b = plr_ac_specs[idx].pitch_acc;
    }

    if ((pad_held & 2) || ((pad_axis_mask & 2) && pad_axes[1] < 0)) {
        if (pad_axis_mask & 2) {
            /* PERFRAME(step): the pitch control rate moves toward the
               stick's value by pitch_acc >> 3 a step, and back by pitch_ret
               a step: the same for every step of a control rate below, by
               the aircraft's plr_ac_specs entry. */
            plr_approach(&o->ctl_pitch, a * pad_axes[1] >> 12, plr_ac_specs[idx].pitch_acc >> 3, plr_ac_specs[idx].pitch_ret);
        } else {
            { int t = o->ctl_pitch;
            o->ctl_pitch = t - ((t <= 0) ? (b >> 3) : plr_ac_specs[idx].pitch_ret);
            if (o->ctl_pitch < -a)
                o->ctl_pitch = -a; }
        }
    } else if ((pad_held & 1) || ((pad_axis_mask & 2) && pad_axes[1] > 0)) {
        int w = o->throttle;
        a = 0;
        if (w > 0x3000000 && w < 0x6000000) {
            a = 0x600 - abs((w >> 14) - 0x1200);
            if (a < 0)
                a = 0;
        }
        if (pad_axis_mask & 2) {
            plr_approach(&o->ctl_pitch, (b + a) * pad_axes[1] >> 12, plr_ac_specs[idx].pitch_acc >> 3, plr_ac_specs[idx].pitch_ret);
        } else {
            { int t = o->ctl_pitch;
            o->ctl_pitch = t + ((t > 0) ? (b >> 3) : plr_ac_specs[idx].pitch_ret);
            if (b + a < o->ctl_pitch)
                o->ctl_pitch = b + a; }
        }
    } else {
        int t = o->ctl_pitch;
        if (t > 0) {
            o->ctl_pitch = t - plr_ac_specs[idx].pitch_ret;
            if (o->ctl_pitch < 0)
                o->ctl_pitch = 0;
        } else if (t < 0) {
            o->ctl_pitch = t + plr_ac_specs[idx].pitch_ret;
            if (o->ctl_pitch > 0)
                o->ctl_pitch = 0;
        }
    }

    if (!(o->plr_flags & 2)) {
        int e;
        if (hud_target_screen_dist < 0x100)
            e = plr_ac_specs[idx].roll_max * (hud_target_screen_dist + 0x300) >> 10;
        else
            e = plr_ac_specs[idx].roll_max;
        if ((pad_held & 4) || ((pad_axis_mask & 4) && pad_axes[2] < 0)) {
            if (pad_axis_mask & 4) {
                plr_approach(&o->ctl_yaw, e * pad_axes[2] >> 14, plr_ac_specs[idx].roll_max >> 7, k >> 3);
            } else {
                { int t = o->ctl_yaw;
                o->ctl_yaw = t - ((t <= 0) ? (e >> 7) : (k >> 3));
                if (o->ctl_yaw < -(e >> 2))
                    o->ctl_yaw = -(e >> 2); }
            }
        } else if ((pad_held & 8) || ((pad_axis_mask & 4) && pad_axes[2] > 0)) {
            if (pad_axis_mask & 4) {
                plr_approach(&o->ctl_yaw, e * pad_axes[2] >> 14, plr_ac_specs[idx].roll_max >> 7, k >> 3);
            } else {
                { int t = o->ctl_yaw;
                o->ctl_yaw = t + ((t > 0) ? (e >> 7) : (k >> 3));
                if (e >> 2 < o->ctl_yaw)
                    o->ctl_yaw = e >> 2; }
            }
        } else {
            int t = o->ctl_yaw;
            if (t > 0) {
                o->ctl_yaw = t - (k >> 3);
                if (o->ctl_yaw < 0)
                    o->ctl_yaw = 0;
            } else if (t < 0) {
                o->ctl_yaw = t + (k >> 3);
                if (o->ctl_yaw > 0)
                    o->ctl_yaw = 0;
            }
        }
        if (abs(q->path.pitch) < 0x200) {
            int in;
            if (pad_axis_mask & 2)
                in = pad_axes[1];
            else
                in = pad_held & 3;
            if (in == 0)
                o->plr_flags |= 2;
        }
    }
    if ((o->plr_flags & 2) || (!(pad_axis_mask & 2) && !(pad_held & 3)) || ((pad_axis_mask & 2) && pad_axes[1] == 0)) {
        int v = q->path.roll;
        if (v > 0) {
            /* PERFRAME(step): levelling off: the roll returns to zero by
               0x21 angle units a step (87 degrees a second). */
            if (abs(v) < 0x21)
                q->path.roll = 0;
            else
                q->path.roll = v - 0x21;
        } else if (v < 0) {
            if (abs(v) < 0x21)
                q->path.roll = 0;
            else
                q->path.roll = v + 0x21;
        }
    }
    if (q->path.roll == 0)
        o->plr_flags &= ~2;
}

/* Steps *a toward lim by up while it is positive, by down otherwise (the
   other way round when moving down), without passing lim. */
void plr_approach(int *a, int lim, int up, int down) {
    int v = *a;
    /* PERFRAME(step): one step of a control rate, up or down an amount per
       step. */
    if (v < lim) {
        if (v > 0) {
            *a = v + up;
        } else {
            *a = v + down;
        }
        if (lim < *a) {
            *a = lim;
        }
    } else if (lim < v) {
        if (v > 0) {
            *a = v - down;
        } else {
            *a = v - up;
        }
        if (*a < lim) {
            *a = lim;
        }
    }
}

/* The step of plr_approach on *P, written out in place. */
#define APPROACH(P, LIM, UP, DOWN) { int _l = (LIM); int _u = (UP); int *_p = (P); int _d = (DOWN); int _v = *_p; \
    if (_v < _l) { if (_v > 0) *_p = _v + _u; else *_p = _v + _d; if (_l < *_p) *_p = _l; } \
    else if (_l < _v) { if (_v <= 0) *_p = _v - _u; else *_p = _v - _d; if (*_p < _l) *_p = _l; } }

/* Moves the values at 0x120, 0x11C and 0x124 toward the current input (the
   bits of pad_held, or the analog values pad_axes[1], pad_axes[2] and
   pad_axes[3] when pad_axis_mask selects them) at rates from the plr_ac_specs
   entry o[2]. Each frame 0x124 is at its limit (within 0x1C2 of it for
   analog input) advances the count at 0x128; once that reaches 0x10 with
   o[15] in range it returns -0x100 or 0x100, otherwise 0. */
int plr_steer_3axis(PS *o)
{
    int idx = o->model;
    int k;
    int r = 0;

    if (o->m.pos.vy > (int)0xFFE0C000)
        k = o->roll_ret[2];
    else if (o->m.pos.vy < (int)0xFC568000)
        k = o->roll_ret[0];
    else
        k = o->roll_ret[1];

    if ((pad_held & 2) || ((pad_axis_mask & 2) && pad_axes[1] < 0)) {
        if (pad_axis_mask & 2) {
            /* PERFRAME(step): the control rates move toward the stick's
               values by the aircraft's amounts per step, as in
               plr_steer_2axis. */
            APPROACH(&o->ctl_pitch, plr_ac_specs[idx].pitch_max * pad_axes[1] >> 12, plr_ac_specs[idx].pitch_acc >> 3, plr_ac_specs[idx].pitch_ret)
        } else {
            { int t = o->ctl_pitch;
            o->ctl_pitch = t - ((t <= 0) ? (plr_ac_specs[idx].pitch_acc >> 3) : plr_ac_specs[idx].pitch_ret);
            if (o->ctl_pitch < -plr_ac_specs[idx].pitch_max)
                o->ctl_pitch = -plr_ac_specs[idx].pitch_max; }
        }
    } else if ((pad_held & 1) || ((pad_axis_mask & 2) && pad_axes[1] > 0)) {
        int w = o->throttle;
        int a = 0;
        if (w > 0x3000000 && w < 0x6000000) {
            a = 0x600 - abs((w >> 14) - 0x1200);
            if (a < 0)
                a = 0;
        }
        if (pad_axis_mask & 2) {
            APPROACH(&o->ctl_pitch, (plr_ac_specs[idx].pitch_acc + a) * pad_axes[1] >> 12, plr_ac_specs[idx].pitch_acc >> 3, plr_ac_specs[idx].pitch_ret)
        } else {
            { int t = o->ctl_pitch;
            o->ctl_pitch = t + ((t > 0) ? (plr_ac_specs[idx].pitch_acc >> 3) : plr_ac_specs[idx].pitch_ret);
            if (plr_ac_specs[idx].pitch_acc + a < o->ctl_pitch)
                o->ctl_pitch = plr_ac_specs[idx].pitch_acc + a; }
        }
    } else {
        int t = o->ctl_pitch;
        if (t > 0) {
            o->ctl_pitch = t - plr_ac_specs[idx].pitch_ret;
            if (o->ctl_pitch < 0)
                o->ctl_pitch = 0;
        } else if (t < 0) {
            o->ctl_pitch = t + plr_ac_specs[idx].pitch_ret;
            if (o->ctl_pitch > 0)
                o->ctl_pitch = 0;
        }
    }

    if ((pad_held & 4) || ((pad_axis_mask & 4) && pad_axes[2] < 0)) {
        if (pad_axis_mask & 4) {
            APPROACH(&o->ctl_roll, plr_ac_specs[idx].roll_max * pad_axes[2] >> 12, plr_ac_specs[idx].roll_max >> 3, k)
        } else {
            { int t = o->ctl_roll;
            o->ctl_roll = t - ((t <= 0) ? (plr_ac_specs[idx].roll_max >> 3) : k);
            if (o->ctl_roll < -plr_ac_specs[idx].roll_max)
                o->ctl_roll = -plr_ac_specs[idx].roll_max; }
        }
    } else if ((pad_held & 8) || ((pad_axis_mask & 4) && pad_axes[2] > 0)) {
        if (pad_axis_mask & 4) {
            APPROACH(&o->ctl_roll, plr_ac_specs[idx].roll_max * pad_axes[2] >> 12, plr_ac_specs[idx].roll_max >> 3, k)
        } else {
            { int t = o->ctl_roll;
            o->ctl_roll = t + ((t > 0) ? (plr_ac_specs[idx].roll_max >> 3) : k);
            if (o->ctl_roll > plr_ac_specs[idx].roll_max)
                o->ctl_roll = plr_ac_specs[idx].roll_max; }
        }
    } else {
        int t = o->ctl_roll;
        if (t > 0) {
            o->ctl_roll = t - k;
            if (o->ctl_roll < 0)
                o->ctl_roll = 0;
        } else if (t < 0) {
            o->ctl_roll = t + k;
            if (o->ctl_roll > 0)
                o->ctl_roll = 0;
        }
    }

    if ((pad_held & 0x80) || ((pad_axis_mask & 8) && pad_axes[3] < 0)) {
        if (pad_axis_mask & 8) {
            int lim = plr_ac_specs[idx].yaw_max * pad_axes[3] >> 12;
            if (o->ctl_yaw < lim) {
                o->ctl_yaw += plr_ac_specs[idx].yaw_step;
                if (lim < o->ctl_yaw)
                    o->ctl_yaw = lim;
            }
            if (lim < o->ctl_yaw) {
                o->ctl_yaw -= plr_ac_specs[idx].yaw_step;
                if (o->ctl_yaw < lim)
                    o->ctl_yaw = lim;
            }
            if (o->ctl_yaw <= 0x1C2 - plr_ac_specs[idx].yaw_max) {
                /* PERFRAME(timer): yaw_hold counts the steps the yaw
                   control is held at its limit; from 0x10 steps (0.53 s)
                   the aircraft rolls with it (the other three counts below
                   are the same). */
                o->yaw_hold = (o->yaw_hold + 1) | 0x10000000;
                if (o->yaw_hold > 0x1000000F && o->m.rot.roll >= -0x2A)
                    r = -0x100;
            }
        } else {
            o->ctl_yaw -= plr_ac_specs[idx].yaw_step;
            if (o->ctl_yaw < -plr_ac_specs[idx].yaw_max) {
                o->ctl_yaw = -plr_ac_specs[idx].yaw_max;
                o->yaw_hold = (o->yaw_hold + 1) | 0x10000000;
                if (o->yaw_hold > 0x1000000F && o->m.rot.roll >= -0x2A)
                    r = -0x100;
            }
        }
    } else if ((pad_held & 0x40) || ((pad_axis_mask & 8) && pad_axes[3] > 0)) {
        if (pad_axis_mask & 8) {
            int lim = plr_ac_specs[idx].yaw_max * pad_axes[3] >> 12;
            if (lim < o->ctl_yaw) {
                o->ctl_yaw -= plr_ac_specs[idx].yaw_step;
                if (o->ctl_yaw < lim)
                    o->ctl_yaw = lim;
            }
            if (o->ctl_yaw < lim) {
                o->ctl_yaw += plr_ac_specs[idx].yaw_step;
                if (lim < o->ctl_yaw)
                    o->ctl_yaw = lim;
            }
            if (o->ctl_yaw >= plr_ac_specs[idx].yaw_max - 0x1C2) {
                o->yaw_hold = (o->yaw_hold + 1) & 0x0FFFFFFF;
                if (o->yaw_hold >= 0x10 && o->m.rot.roll < 0x2B)
                    r = 0x100;
            }
        } else {
            o->ctl_yaw += plr_ac_specs[idx].yaw_step;
            if (plr_ac_specs[idx].yaw_max < o->ctl_yaw) {
                o->ctl_yaw = plr_ac_specs[idx].yaw_max;
                o->yaw_hold = (o->yaw_hold + 1) & 0x0FFFFFFF;
                if (o->yaw_hold >= 0x10 && o->m.rot.roll < 0x2B)
                    r = 0x100;
            }
        }
    } else {
        int t = o->ctl_yaw;
        if (t > 0) {
            o->ctl_yaw = t - plr_ac_specs[idx].yaw_step;
            if (o->ctl_yaw < 0)
                o->ctl_yaw = 0;
        } else if (t < 0) {
            o->ctl_yaw = t + plr_ac_specs[idx].yaw_step;
            if (o->ctl_yaw > 0)
                o->ctl_yaw = 0;
        }
        o->yaw_hold = 0;
    }
    return r;
}
#undef APPROACH

/* Raises the speed word at 0x118 by a step interpolated from plr_accel_tab
   at its top bits, scaled by the accel of the aircraft's plr_ac_specs
   entry and clamped, up to 0x12000000. */
void plr_speed_up(PS *a0) {
    int v;
    int idx;
    int frac;
    int result;

    v = a0->throttle;
    idx = v >> 22;
    frac = (v >> 12) & 0x3FF;

    if (idx <= 0) {
        result = plr_accel_tab[0];
    } else if (idx >= 0x22) {
        result = plr_accel_tab[0x22];
    } else if (frac != 0) {
        int b = plr_accel_tab[idx + 1];
        int a = plr_accel_tab[idx];
        result = b - a;
        result = result * frac / 1024;
        result += a;
    } else {
        result = plr_accel_tab[idx];
    }

    result = (result * plr_ac_specs[a0->model].accel) >> 8;

    if (result <= 0x191AF)
        result = 0x191B0;
    else if (result > 0x1B2B50)
        result = 0x1B2B50;

    /* PERFRAME(step): the speed word's gain for this step, 0x191B0 to
       0x1B2B50: an acceleration. */
    v = a0->throttle + result;
    a0->throttle = v;
    if (v > 0x12000000)
        a0->throttle = 0x12000000;
}

/* Interpolates a table step from plr_brake_tab for the position word at 0x118 and adds it, clamping at zero. */
inline void plr_speed_down(PS *o) {
    int a = o->throttle >> 22;
    int f = (o->throttle >> 12) & 0x3FF;
    int d;
    if (a <= 0 || (o->plr_flags & 1)) {
        d = -0xA280;
    } else if (a >= 0x22) {
        d = -0x190180;
    } else if (f != 0) {
        d = (plr_brake_tab[a + 1] - plr_brake_tab[a]) * f / 1024;
        d += plr_brake_tab[a];
    } else {
        d = plr_brake_tab[a];
    }
    /* PERFRAME(step): the speed word's loss for this step while braking. */
    o->throttle += d;
    if (o->throttle < 0) {
        o->throttle = 0;
    }
}

/* Adds to the word at 0x118 a step looked up (with interpolation) in the table plr_drift_tab, indexed by its top bits. */
inline void plr_speed_drift(PS *o) {
    int a = o->throttle >> 22;
    int f = (o->throttle >> 12) & 0x3FF;
    int d;
    if (a <= 0) {
        d = 0x93740;
    } else if (a >= 0x22) {
        d = -0xEBED0;
    } else if (f != 0) {
        d = (plr_drift_tab[a + 1] - plr_drift_tab[a]) * f / 1024;
        d += plr_drift_tab[a];
    } else {
        d = plr_drift_tab[a];
    }
    /* PERFRAME(step): the speed word's drift for this step with no throttle
       input, toward the speed where plr_drift_tab is zero. */
    o->throttle += d;
}

/* Steps the speed word at 0x118 toward a target from the analog input
   (pad_axes) or the pad_held buttons, then calls one of three
   follow-up updates by the resulting mode. plr_speed_down and plr_speed_drift
   expand inline here. */
void plr_throttle(PS *o) {
    int mode = 0;
    int a2;
    int s0;
    int x;
    if (pad_axis_mask & 1) {
        int g = pad_axes[0];
        a2 = (g < 0 ? -g * (o->throttle_max - 0x30) + 0x30000 : (0x1000 - g) * 3 * 16) >> 1;
        if (pad_axes[0] == 0) {
            if (o->throttle != a2 << 9) {
                plr_speed_drift(o);
            }
        } else {
            s0 = a2 << 9;
            x = o->throttle;
            if (x < s0) {
                plr_speed_up(o);
                if (s0 < o->throttle) {
                    o->throttle = s0;
                }
                if (pad_axes[0] < 0) {
                    mode = 1;
                }
            } else if (!(o->plr_flags & 1) && s0 < x) {
                plr_speed_down(o);
                if (o->throttle < a2 << 9) {
                    o->throttle = a2 << 9;
                }
                if (pad_axes[0] > 0) {
                    mode = 2;
                }
            }
        }
    } else if (!(o->plr_flags & 1) && (pad_held & 0x20)) {
        plr_speed_down(o);
        mode = 2;
    } else if (pad_held & 0x10) {
        plr_speed_up(o);
        x = o->throttle_max << 20;
        mode = 1;
        if (x < o->throttle) {
            o->throttle = x;
        }
    } else {
        plr_speed_drift(o);
    }
    if (mode == 0) {
        plr_thrust_idle(o);
    } else if (mode == 1) {
        plr_thrust_accel(o);
    } else {
        plr_thrust_brake(o);
    }
}

/* Throttle levels while accelerating: 0x13C down, 0x240 and 0x140 up. */
void plr_thrust_accel(PS *p) {
    int *a = &p->brake;
    int *b = &p->burner;
    int *c = &p->f140;
    /* PERFRAME(step): the three levels move 0x10 or 0x40 a step between 0
       and 0x200 (drawn: the nozzles and the airbrake), here and in the two
       functions below. */
    *a -= 0x10;
    if (*a < 0) {
        *a = 0;
    }
    *b += 0x40;
    if (*b > 0x200) {
        *b = 0x200;
    }
    *c += 0x10;
    if (*c > 0x200) {
        *c = 0x200;
    }
}

/* Throttle levels while braking: 0x13C up, 0x240 down, 0x140 down to a
   floor taken from the speed. */
void plr_thrust_brake(PS *p) {
    int *a = &p->brake;
    int *b = &p->burner;
    int *c = &p->f140;
    int lim;
    int v;
    *a += 0x40;
    if (*a > 0x200) {
        *a = 0x200;
    }
    *b -= 0x10;
    if (*b < 0) {
        *b = 0;
    }
    lim = (p->throttle >> 18) - 0xC0;
    *c -= 0x10;
    v = *c;
    if (lim < 0) {
        lim = 0;
    }
    if (v < lim) {
        *c = lim;
    }
}

/* Throttle levels with neither input: 0x13C and 0x240 down, 0x140 down to
   a floor taken from the speed. */
void plr_thrust_idle(PS *p) {
    int *a = &p->brake;
    int *b = &p->burner;
    int *c = &p->f140;
    int lim;
    int v;
    *a -= 0x10;
    if (*a < 0) {
        *a = 0;
    }
    *b -= 0x10;
    if (*b < 0) {
        *b = 0;
    }
    lim = (p->throttle >> 18) - 0xC0;
    *c -= 0x10;
    v = *c;
    if (lim < 0) {
        lim = 0;
    }
    if (v < lim) {
        *c = lim;
    }
}

/* Per-frame update for an actor: ground height, altitude-dependent
   values for snd_set_volume, ground contact, and in mode 0x19 a colour
   matrix fade by z position. */
void plr_update_ground(Actor *arg0, Motion *arg1)
{
    int r;
    int d1;
    int x1;
    int st;
    int v;
    int b2;
    int m;
    int n;
    int t;
    int d2;
    int k;

    /* PERFRAME(step): the actor moves by its velocity (obj_move): velocity
       is distance per step everywhere. */
    obj_move(&arg1->pos.vx);

    r = map_ground_height(&arg0->m.pos.vx);
    d1 = arg0->m.pos.vy - r;
    arg0->ground_y = r;

    if (d1 < (int)0xFFC18000) {
        snd_set_volume(0x1A, 0x24, 0x24);
    } else {
        x1 = ((d1 + 0x400000) >> 16) + 0x24;
        if (x1 >= 0x61)
            x1 = 0x60;
        snd_set_volume(0x1A, x1, x1);
    }

    st = flt_phase;
    if ((st & 0x14) == 0) {
        if (flt_mission_flags & 0x400) {
            if (arg1->pos.vy < (flt_ceiling << 11)) {
                arg0->hp = -1;
                snd_play(0x24, 0x60, 0x60);
                pad_vib_start(1, 4);
            } else if (flt_mission == 0x10 && st == 1 &&
                       arg1->pos.vz < (int)0xE0430000) {
                flt_phase = flt_mission;
                plr_stage_time = 0;
                plr_stage = 0;
                flt_phase_time = 0;
            }
        }

        if (col_test_world(arg0->flags, &arg0->m.pos.vx, 0)) {
            arg0->hp = -1;
            v = arg0->accel;
            b2 = flt_phase;
            arg0->accel = v | 4;
            if (b2 != 0x100) {
                m = arg0->m.pos.vy;
                n = arg0->ground_y;
                if (n < m)
                    arg0->m.pos.vy = n + 0x20000;
            }
        }
    }

    /* Mission 0x19 only: while the player's y is above 0xFFDDA000 (as a
       signed number), the colour matrix's second and third columns for red
       and green (the light from straight above and below, see mdl_draw_lit)
       are 0x800 - |(z >> 11) + 0xD7D4| / 2, if that is above 0, else 0: a
       tint of the aircraft towards yellow that peaks at z = -0x6BEA000 and
       is gone 0x800000 either side. */
    if (flt_mission == 0x19) {
        k = 0xD7D4;
        t = (arg0->m.pos.vz >> 11) + k;
        if (t < 0)
            t = -t;
        t >>= 1;
        k = 0x800;
        d2 = k - t;

        if (d2 > 0 && arg0->m.pos.vy > (int)0xFFDDA000) {
            gte_color_matrix.m[1][1] = gte_color_matrix.m[1][2] = gte_color_matrix.m[0][1] = gte_color_matrix.m[0][2] = d2;
        } else {
            gte_color_matrix.m[1][1] = gte_color_matrix.m[1][2] = gte_color_matrix.m[0][1] = gte_color_matrix.m[0][2] = 0;
        }

        SetColorMatrix(&gte_color_matrix);
    }

    if (arg1->pos.vy < (int)0xF4674000)
        arg1->pos.vy = (int)0xF4674000;
}

// No caller; moves record s or sets its rates from pad_raw and copies its speed to plr_actor.
void plr_debug_fly(Motion *s, int *m, short *o)
{
    int temp;

    s->path_rate.roll = 0;
    s->path_rate.yaw = 0;
    s->path_rate.pitch = 0;

    if (pad_raw & 0x80) {
        if (pad_raw & 0x1000) {
            /* PERFRAME(step): the one place the game scales by the time a
               frame took (sys_frame_ticks, in vertical blanks; no caller). */
            temp = s->speed * sys_frame_ticks;
            s->pos.vz += temp;
        }
        if (pad_raw & 0x4000) {
            temp = s->speed * sys_frame_ticks;
            s->pos.vz -= temp;
        }
        if (pad_raw & 0x8000) {
            temp = s->speed * sys_frame_ticks;
            s->pos.vx -= temp;
        }
        if (pad_raw & 0x2000) {
            temp = s->speed * sys_frame_ticks;
            s->pos.vx += temp;
        }

        if (pad_raw & 0x8)
            s->pos.vy -= s->speed;
        else if (pad_raw & 0x4)
            s->pos.vy += s->speed;

        if (pad_raw & 0x1) {
            s->rot.pitch = -0x400;
            s->rot.yaw = 0;
            s->rot.roll = 0;
            mat_from_angles((int *)&s->rot.pitch, m, o);
        } else if (pad_raw & 0x2) {
            s->rot.pitch = 0;
            s->rot.yaw = 0;
            s->rot.roll = 0;
            mat_from_angles((int *)&s->rot.pitch, m, o);
        }
    } else {
        if (pad_raw & 0x1000)
            s->path_rate.pitch = -(sys_frame_ticks * 6);
        if (pad_raw & 0x4000)
            s->path_rate.pitch = sys_frame_ticks * 6;
        if (pad_raw & 0x8000)
            s->path_rate.roll = -(sys_frame_ticks * 6);
        if (pad_raw & 0x2000)
            s->path_rate.roll = sys_frame_ticks * 6;

        if (pad_raw & 0x8) {
            s->speed += 0x800;
            if (s->speed > 0x90000)
                s->speed = 0x90000;
        } else if (pad_raw & 0x4) {
            s->speed -= 0x800;
            if (s->speed < 0)
                s->speed = 0;
        }

        if (pad_raw & 0x1)
            s->path_rate.yaw = -(sys_frame_ticks * 6);
        else if (pad_raw & 0x2)
            s->path_rate.yaw = sys_frame_ticks * 6;
    }

    if (cam_mode)
        plr_actor->throttle = s->speed << 9;
}

// name?: plr_debug_walk (no caller; moves p with obj_move or obj_move_back by pad_raw and keeps p[1] no greater than the ground height)
void plr_debug_move(int *p) {
    int flags = pad_raw;
    int r;
    int a0v;
    int a1v;
    unsigned char b;

    if (flags & 0x10) {
        obj_move(p);
    } else if (flags & 0x40) {
        obj_move_back(p);
    }

    r = map_ground_height(p);

    a0v = ((p[0] >> 11) + 0x80000) >> 12;
    a1v = (0x81000 - (p[2] >> 11)) >> 12;

    if (a0v < 0) {
        a0v = a0v & 7;
    } else if (a0v >= 0x100) {
        a0v = (a0v & 7) + 0xF8;
    }

    if (a1v < 0) {
        a1v = a1v & 7;
    } else if (a1v >= 0x100) {
        a1v = (a1v & 7) + 0xF8;
    }

    b = map_cells[(a1v << 8) + a0v];
    plr_debug_ground_y = r;
    plr_debug_cell = b;

    if (cam_mode && !cam_target) {
        plr_actor->ground_y = r;
    }

    if (r < p[1]) {
        p[1] = r;
        plr_debug_ground_hits = plr_debug_ground_hits + 1;
    }

    if (p[1] < (int)0xF4674000) {
        p[1] = (int)0xF4674000;
    }
}

/* Runs the state machine in plr_stage for the object at p. State 0 picks
   the next state (6, 5, 3 or 1) from the ground test and the height at 0x28
   and sets up the view words at cam_obj; states 1, 3 and 5 then update
   the view each frame, and state 5 also emits particles through
   fx_spawn_debris and fx_spawn_explosion. */
int plr_crash(PS *p)
{
    int *q;
    int r;
    int n;
    int *e;
    int i;
    int x;
    int y;
    short ang[2];
    int v[4]; /* fx_spawn_explosion copies a VECTOR */

    if (plr_stage == 0) {
        snd_stop_all();
        plr_stage_time = 0;
        cam_mode = 0;
        cam_target = 0;
        r = col_test_world(p->flags, &p->m.pos.vx, 0);
        if (r != 0 || p->m.pos.vy < (int)0xFC568000) {
            p->flags &= ~0x400;
            snd_play(0x24, 0x60, 0x60);
            pad_vib_start(1, 4);
            cam_obj.m.vel.vx = p->m.pos.vx;
            q = cam_obj_w;
            cam_obj.m.vel.vy = p->m.pos.vy;
            cam_obj.m.vel.vz = p->m.pos.vz;
            if (p->m.pos.vy < (int)0xFC568000) {
                plr_stage = 6;
                p->plr_flags |= 0x1000000;
                fx_spawn_explosion(&plr_actor->m.pos.vx, 0xC8, 0x50, 0x10);
            } else if (r == 1 || ((plr_land_flags & 0x10000000) && p->m.pos.vy > (int)0xFFFE0000)) {
                plr_stage = 5;
                p->plr_flags |= 0x4000000;
                fx_spawn_explosion(&p->m.pos.vx, 0x32, 0x40, 3);
            } else {
                plr_stage = 3;
                p->plr_flags |= 0x1000000;
                fx_spawn_smoke(&plr_actor->m.pos.vx, 0xC8, 3, 0x700);
            }
            if (flt_mission_flags & 0x400) {
                /* PERFRAME(timer): the crash view looks from where the
                   player was 4 to 0x3C recorded steps ago. */
                n = 0x40 - (p->m.speed >> 12);
                if (n <= 0)
                    n = 1;
                if (n > 0x3C)
                    n = 0x3C;
                n = demo_replay_frame - n;
                if (n < 0)
                    n += replay_frames;
                e = (int *)(replay_fx_buf + n * 0x480);
                q[0] = e[1];
                q[1] = e[2];
                q[2] = e[3];
            } else if (plr_stage == 6) {
                cam_circle_radius = 0x2000;
                cam_circle_height = 0x3E8 - (p->m.pos.vy >> 11);
            } else if (!(plr_land_flags & 0x2000000)) {
                cam_circle_height = 0x1770;
                cam_circle_radius = 0x1000;
            }
            q[6] = 0;
            q[5] = 0;
            q[4] = 0;
            vec_local_angles(q + 4, q, &obj_table[0]->m.pos.vx, ang);
            q[4] = ang[0];
            q[5] = ang[1];
            q[6] = 0;
            mat_from_angles(q + 4, cam_obj.imat.f, (short *)&cam_obj.mat);
            if (flt_mission_flags & 0x400) {
                q[0xC] = 0x1800;
                obj_velocity_from_matrix((void *)&cam_obj.mat, q + 0xD, q[0xC]);
            } else
                cam_circle((intptr_t)&cam_obj, (intptr_t)(&obj_table[0]->m.pos.vx));
        } else {
            q = &p->m.pos.vx;
            plr_stage = 1;
            p->plr_flags |= 0x8000000;
            if (flt_mission_flags & 0x400) {
                p->m.rot.pitch = -0x400;
                p->m.rot.yaw = 0;
                p->m.rot.roll = 0;
                mat_from_angles(&p->m.rot.pitch, p->imat.f, (short *)&p->mat);
                p->m.path = p->m.rot;
                p->path_imat = p->imat;
                p->path_mat = p->mat;
                q[0xC] = 0xC800;
                obj_velocity_from_matrix((void *)&p->path_mat, q + 0xD, q[0xC]);
                q = &cam_obj.m.pos.vx;
                q[0] = p->m.pos.vx + 0x1F4000;
                cam_obj.m.pos.vy = p->m.pos.vy - 0x1F4000;
                cam_obj.m.pos.vz = p->m.pos.vz + 0x1F4000;
                cam_obj.m.rot.roll = 0;
                cam_obj.m.rot.yaw = 0;
                cam_obj_rot[0] = 0;
                vec_local_angles(q + 4, q, &p->m.pos.vx, ang);
                q[4] = ang[0];
                cam_obj.m.rot.roll = 0;
                cam_obj.m.rot.yaw = ang[1];
                mat_from_angles(q + 4, q + 0x19, (short *)(q + 0x2B));
                cam_obj.path_imat = cam_obj.imat;
                cam_obj.path_mat = cam_obj.mat;
            } else {
                if (p->m.rot.pitch > 0x100) {
                    p->m.rot.pitch = 0x100;
                    mat_from_angles(&p->m.rot.pitch, p->imat.f, (short *)&p->mat);
                }
                if (p->m.path.pitch > 0x100) {
                    p->m.path.pitch = 0x100;
                    mat_from_angles(&p->m.path.pitch, p->path_imat.f, (short *)&p->path_mat);
                    obj_velocity_from_matrix((void *)&p->path_mat, q + 0xD, q[0xC]);
                }
                cam_obj.m = *(Motion *)q;
                q = &cam_obj.m.pos.vx;
                q[0] += 0x800000;
                cam_obj.m.pos.vy = (p->ground_y + cam_obj.m.pos.vy) / 2;
                if (cam_obj.m.pos.vy > (int)0xFF448000)
                    cam_obj.m.pos.vy = (int)0xFF448000;
            }
        }
    }

    switch (plr_stage) {
    case 1:
        flt_check_end(0);
        if (col_test_world(p->flags, &p->m.pos.vx, 0) != 0) {
            plr_stage = 0;
            plr_stage_time = 0;
            RETURN_UNSET;
        }
        obj_move(&p->m.pos.vx);
        /* PERFRAME(every): smoke on every other step. */
        if (sys_frame_count & 1)
            fx_spawn_smoke(&plr_actor->m.pos.vx, 0x50, 0x20, 0x200);
        if (flt_mission_flags & 0x400) {
            /* PERFRAME(step): the falling aircraft rolls 0x10 angle units a
               step. */
            p->m.rot.roll += 0x10;
            mat_from_angles(&p->m.rot.pitch, p->imat.f, (short *)&p->mat);
            cam_obj.m.pos.vx = p->m.pos.vx + 0x1F4000;
            cam_obj.m.pos.vy = p->m.pos.vy - 0x1F4000;
            cam_obj.m.pos.vz = p->m.pos.vz + 0x1F4000;
            RETURN_UNSET;
        }
        q = &cam_obj.m.pos.vx;
        /* PERFRAME(step): gravity on the falling aircraft: 0xD11 of
           downward velocity a step (velocity is per step, so this is per
           step squared). */
        p->m.vel.vy += 0xD11;
        cam_obj.m.rot.roll = 0;
        cam_obj.m.rot.yaw = 0;
        cam_obj_rot[0] = 0;
        vec_local_angles(q + 4, q, &obj_table[0]->m.pos.vx, ang);
        {
            int a = ang[0];
            int b = ang[1];
            cam_obj.m.rot.roll = 0;
            q[4] = a;
            cam_obj.m.rot.yaw = b;
        }
        mat_from_angles(q + 4, q + 0x19, (short *)(q + 0x2B));
        break;
    case 3:
        flt_check_end(1);
        /* PERFRAME(every): an explosion every 9th step of the phase and
           smoke every 8th. */
        if (flt_phase_time % 9 == 0)
            fx_spawn_explosion(&plr_actor->m.pos.vx, 0x64, 0x80, 1);
        if (!(flt_phase_time & 7))
            fx_spawn_smoke(&plr_actor->m.pos.vx, 0xC8, 3, 0x700);
        if (flt_mission_flags & 0x400) {
            mat_from_angles(cam_obj_rot, cam_obj_rot + 0x15, (short *)(cam_obj_rot + 0x27));
            obj_move_back(cam_obj_rot - 4);
        } else
            cam_circle((intptr_t)&cam_obj, 0);
        break;
    case 5:
        flt_check_end(1);
        if (flt_mission_flags & 0x400)
            obj_move_back(&cam_obj.m.pos.vx);
        else
            cam_circle((intptr_t)&cam_obj, 0);
        /* PERFRAME(emit): eight pieces of debris a step for steps 2 to 5 of
           the stage, drawn with the BIOS's rand. */
        if (plr_stage_time >= 2 && plr_stage_time < 6) {
            for (i = 8; i > 0; i--) {
                x = rand() / 128 % 256 + 0x300;
                y = rand() / 2048 % 16 + 8;
                fx_spawn_debris(&p->m.pos.vx, x, y, ((rand() / 10922 % 3 + 2) << 8) | 0x3000078);
            }
        }
        /* PERFRAME(timer): from step 0xC of the stage, an explosion every
           3rd step and another every 9th (every), placed with rand. */
        if (plr_stage_time >= 0xC) {
            v[1] = p->m.pos.vy;
            if (flt_phase_time % 3 == 0) {
                v[0] = p->m.pos.vx + ((rand() / 256 % 64 * 2 - 0x40) << 11);
                v[2] = p->m.pos.vz + ((rand() / 256 % 64 * 2 - 0x40) << 11);
                fx_spawn_explosion(v, 0x14, 0x50, 3);
            }
            if (flt_phase_time % 9 == 0) {
                v[0] = p->m.pos.vx + ((rand() / 512 % 64 - 0x20) << 11);
                v[2] = p->m.pos.vz + ((rand() / 512 % 64 - 0x20) << 11);
                fx_spawn_explosion(v, 0x28, 0x40, 3);
            }
        }
        break;
    case 6:
        flt_check_end(1);
        break;
    }
    FELL_OFF(0);
}

/* Per-frame update of an object with an orbiting view: eases f54 towards
   0x18000 and the values at 0x34 and 0x68 towards rest, then, unless a target
   view is set up from obj_table[plr_view_target], places the camera words at
   cam_obj on a circle around the object driven by flt_phase_time. */
void plr_orbit_view(PS *p)
{
    Motion *q;
    int v;
    int s;
    int a;
    short r[2];

    if (flt_phase_time < 2)
        snd_stop_all();
    flt_check_end(1);
    a = p->m.speed;
    q = &p->m;
    /* PERFRAME(step): the speed moves toward 0x18000 by 0x800 a step. */
    if (a < 0x18000) {
        if (abs(0x18000 - a) < 0x800)
            p->m.speed = 0x18000;
        else
            p->m.speed = a + 0x800;
    } else if (a > 0x18000) {
        if (abs(0x18000 - a) < 0x800)
            p->m.speed = 0x18000;
        else
            p->m.speed = a - 0x800;
    }
    if (flt_mission_flags & 0x4000) {
        q->rot.pitch = 0;
        if (abs(q->rot.yaw) < 0x400)
            q->rot.yaw = 0;
        else
            q->rot.yaw = 0x800;
        {
            int t, d;

            t = q->rot.roll;
            /* PERFRAME(step): the roll returns to level by 0x21 angle units
               a step (here and three times below). */
            if (t != 0) {
                d = 0x21;
                if (abs(t) < 0x21)
                    q->rot.roll = 0;
                else {
                    if (t > 0)
                        d = -0x21;
                    q->rot.roll = t + d;
                }
            }
        }
        mat_from_angles(&q->rot.pitch, (int *)&p->imat, (short *)&p->mat);
        q->path = q->rot;
        p->path_imat = p->imat;
        p->path_mat = p->mat;
    } else {
        if (!(flt_mission_flags & 0x400) && col_test_world(p->flags, &p->m.pos.vx, 0) != 0) {
            p->hp = 0xFFFF0000;
            flt_phase = 8;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
            p->plr_flags &= 0xF0FFFFFF;
            return;
        }
        /* PERFRAME(timer): 0x3C steps (2 s) into the phase. */
        if ((flt_phase & 0x10) || flt_phase_time > 0x3C) {
            {
                int t, d;

                t = q->rot.roll;
                if (t != 0) {
                    d = 0x21;
                    if (abs(t) < 0x21)
                        q->rot.roll = 0;
                    else {
                        if (t > 0)
                            d = -0x21;
                        q->rot.roll = t + d;
                    }
                } else if (q->pos.vy < -0x1388000) {
                    if (q->rot.pitch != 0) {
                        /* PERFRAME(ease): the pitch moves toward level (or
                           0x40 below -0x1388000) by a 64th of what is left
                           a step, at least 8 and at most 16 angle units (so
                           linear except at the very end); the same for the
                           path's pitch below. */
                        s = abs(q->rot.pitch) * 16 >> 10;
                        if (s < 8)
                            s = 8;
                        else if (s > 16)
                            s = 16;
                        v = q->rot.pitch;
                        if (abs(v) < s)
                            q->rot.pitch = 0;
                        else {
                            if (v > 0)
                                s = ~s + 1;
                            q->rot.pitch = v + s;
                        }
                    }
                } else if (q->rot.pitch != 0x40) {
                    s = abs(0x40 - q->rot.pitch) * 16 >> 10;
                    if (s < 8)
                        s = 8;
                    else if (s > 16)
                        s = 16;
                    v = q->rot.pitch;
                    if (abs(0x40 - v) < s)
                        q->rot.pitch = 0x40;
                    else {
                        if (v > 0x40)
                            s = ~s + 1;
                        q->rot.pitch = v + s;
                    }
                }
            }
            mat_from_angles(&q->rot.pitch, (int *)&p->imat, (short *)&p->mat);
            {
                int t, d;

                t = q->path.roll;
                if (t != 0) {
                    d = 0x21;
                    if (abs(t) < 0x21)
                        q->path.roll = 0;
                    else {
                        if (t > 0)
                            d = -0x21;
                        q->path.roll = t + d;
                    }
                } else if (q->pos.vy < -0x1388000) {
                    if (q->path.pitch != 0) {
                        s = abs(q->path.pitch) * 16 >> 10;
                        if (s < 8)
                            s = 8;
                        else if (s > 16)
                            s = 16;
                        v = q->path.pitch;
                        if (abs(v) < s)
                            q->path.pitch = 0;
                        else {
                            if (v > 0)
                                s = ~s + 1;
                            q->path.pitch = v + s;
                        }
                    }
                } else if (q->path.pitch != 0x40) {
                    s = abs(0x40 - q->path.pitch) * 16 >> 10;
                    if (s < 8)
                        s = 8;
                    else if (s > 16)
                        s = 16;
                    v = q->path.pitch;
                    if (abs(0x40 - v) < s)
                        q->path.pitch = 0x40;
                    else {
                        if (v > 0x40)
                            s = ~s + 1;
                        q->path.pitch = v + s;
                    }
                }
            }
            mat_from_angles(&q->path.pitch, (int *)&p->path_imat, (short *)&p->path_mat);
        }
    }
    if (!(flt_mission_flags & 0x400)) {
        /* PERFRAME(timer): the aircraft stands still for the first 0x3C
           steps (2 s) of phase 4. */
        if (!(flt_phase & 4) || flt_phase_time >= 0x3C) {
            obj_velocity_from_matrix((void *)&p->path_mat, &q->vel.vx, q->speed);
            obj_move(&p->m.pos.vx);
        }
    } else if (flt_phase == 0x10) {
        obj_velocity_from_matrix((void *)&p->path_mat, &q->vel.vx, q->speed);
        obj_move(&p->m.pos.vx);
    }
    cam_mode = 0;
    if ((flt_mission_flags & 0x400) && (flt_phase & 4)) {
        int *e;

        p->flags &= ~0x400;
        e = (int *)obj_table[plr_view_target];
        cam_circle_height = 0xBB8;
        cam_obj_vel_x[0] = e[9];
        cam_circle_radius = 0x800;
        cam_obj.m.vel.vy = e[10];
        cam_obj.m.vel.vz = e[11];
        q = (Motion *)(e + 9);
        if (flt_phase_time < 2)
            cam_circle((intptr_t)(cam_obj_vel_x - 13), (intptr_t)q);
        else
            cam_circle((intptr_t)(cam_obj_vel_x - 13), 0);
        return;
    }
    {
        int ang;
        int w;
        int c;
        int *e;

        cam_target = 0;
        q = (Motion *)&cam_obj.m.pos.vx;
        /* PERFRAME(step): the view circles the aircraft 8 angle units a
           step, from the phase's step count: once round in 512 steps (17
           s). */
        ang = flt_phase_time;
        ang <<= 3;
        ang &= 0xFFF;
        c = rcos(ang) << 8;
        s = rsin(ang);
        q->pos.vx = p->m.pos.vx + c;
        cam_obj.m.pos.vy = p->m.pos.vy - 0x64000;
        cam_obj.m.pos.vz = p->m.pos.vz + (s << 8);
        w = ang;
        if (w < 0x400)
            w += 0x1000;
        cam_obj.m.rot.yaw = 0xC00 - w;
        cam_obj.m.path.roll = 0;
        cam_obj.m.path.yaw = 0;
        cam_obj_path_pitch[0] = 0;
        /* PERFRAME(timer): the view looks at the last target for the first
           4 s of the phase (0x78 steps; 0x64 in the PAL releases, at 25 a
           second). */
        if ((flt_phase & 4) && flt_phase_time < NTSC_PAL(0x78, 0x64) && plr_view_target != 0
            && ((e = (int *)obj_table[plr_view_target])[0] & 0x100)) {
            vec_local_angles(&q->path.pitch, &q->pos.vx, e + 9, r);
            cam_obj.m.rot.yaw = r[1];
        } else
            vec_local_angles(&q->path.pitch, &q->pos.vx, &obj_table[0]->m.pos.vx, r);
        q->rot.pitch = r[0];
        q->rot.roll = 0;
        mat_from_angles(&q->rot.pitch, cam_obj.imat.f, (short *)&cam_obj.mat);
    }
}
