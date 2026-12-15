/* Named by its biggest part, the effect spawners; also the kill camera, missile and bullet spawning, and plr_land. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/demo.h"
#include "dat00/flt.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* fx_spawn's .data, 0x800AAA50-0x800AAFB4. */
char plr_muzzle_flash_tbl[144] = {
    0, 0x40, 0x84, 0x79, 0x4F, 0x40, 0x37, 0,
    0, 0x7F, 0, 0, 0x4F, 0x7F, 0, 0,
    0x50, 0x40, 0x84, 0x79, 0x9F, 0x40, 0x37, 0,
    0x50, 0x7F, 0, 0, 0x9F, 0x7F, 0, 0,
    0xA0, 0x40, 0x84, 0x79, 0xEF, 0x40, 0x37, 0,
    0xA0, 0x7F, 0, 0, 0xEF, 0x7F, 0, 0,
    0x4F, 0x40, 0x84, 0x79, 0, 0x40, 0x37, 0,
    0x4F, 0x7F, 0, 0, 0, 0x7F, 0, 0,
    0x9F, 0x40, 0x84, 0x79, 0x50, 0x40, 0x37, 0,
    0x9F, 0x7F, 0, 0, 0x50, 0x7F, 0, 0,
    0xEF, 0x40, 0x84, 0x79, 0xA0, 0x40, 0x37, 0,
    0xEF, 0x7F, 0, 0, 0xA0, 0x7F, 0, 0,
    0, 0xA0, 0x84, 0x79, 0x2F, 0xA0, 0x37, 0,
    0, 0xDF, 0, 0, 0x2F, 0xDF, 0, 0,
    0x30, 0xA0, 0x84, 0x79, 0x5F, 0xA0, 0x37, 0,
    0x30, 0xDF, 0, 0, 0x5F, 0xDF, 0, 0,
    0x60, 0xA0, 0x84, 0x79, 0x8F, 0xA0, 0x37, 0,
    0x60, 0xDF, 0, 0, 0x8F, 0xDF,
};
int fx_smoke_frames_1[16] = {
    0x7986A0C0, 0x0037A0FF, 0xDFC0, 0xDFFF, 0x7986A000, 0x0037A03F, 0xDF00, 0xDF3F,
    0x7986A040, 0x0037A07F, 0xDF40, 0xDF7F, 0x7986A080, 0x0037A0BF, 0xDF80, 0xDFBF,
};
int fx_smoke_frames[16] = {
    0x7985A0C0, 0x0057A0FF, 0xDFC0, 0xDFFF, 0x7985A000, 0x0057A03F, 0xDF00, 0xDF3F,
    0x7985A040, 0x0057A07F, 0xDF40, 0xDF7F, 0x7985A080, 0x0057A0BF, 0xDF80, 0xDFBF,
};
char fx_expl_frames_2[192] = {
    0, 0, 0x80, 0x79, 0x3F, 0, 0x36, 0,
    0, 0x3F, 0, 0, 0x3F, 0x3F, 0, 0,
    0x40, 0, 0x80, 0x79, 0x7F, 0, 0x36, 0,
    0x40, 0x3F, 0, 0, 0x7F, 0x3F, 0, 0,
    0x80, 0, 0x80, 0x79, 0xBF, 0, 0x36, 0,
    0x80, 0x3F, 0, 0, 0xBF, 0x3F, 0, 0,
    0xC0, 0, 0x80, 0x79, -1, 0, 0x36, 0,
    0xC0, 0x3F, 0, 0, -1, 0x3F, 0, 0,
    0, 0x40, 0x80, 0x79, 0x3F, 0x40, 0x36, 0,
    0, 0x7F, 0, 0, 0x3F, 0x7F, 0, 0,
    0x40, 0x40, 0x80, 0x79, 0x7F, 0x40, 0x36, 0,
    0x40, 0x7F, 0, 0, 0x7F, 0x7F, 0, 0,
    0x80, 0x40, 0x80, 0x79, 0xBF, 0x40, 0x36, 0,
    0x80, 0x7F, 0, 0, 0xBF, 0x7F, 0, 0,
    0xC0, 0x40, 0x80, 0x79, -1, 0x40, 0x36, 0,
    0xC0, 0x7F, 0, 0, -1, 0x7F, 0, 0,
    0, 0x80, 0x80, 0x79, 0x3F, 0x80, 0x36, 0,
    0, 0xBF, 0, 0, 0x3F, 0xBF, 0, 0,
    0x40, 0x80, 0x80, 0x79, 0x7F, 0x80, 0x36, 0,
    0x40, 0xBF, 0, 0, 0x7F, 0xBF, 0, 0,
    0x80, 0x80, 0x80, 0x79, 0xBF, 0x80, 0x36, 0,
    0x80, 0xBF, 0, 0, 0xBF, 0xBF, 0, 0,
    0xC0, 0x80, 0x80, 0x79, -1, 0x80, 0x36, 0,
    0xC0, 0xBF, 0, 0, -1, 0xBF,
};
char fx_expl_frames_32[192] = {
    0, 0, 0x88, 0x79, 0x3F, 0, 0x36, 0,
    0, 0x3F, 0, 0, 0x3F, 0x3F, 0, 0,
    0x40, 0, 0x88, 0x79, 0x7F, 0, 0x36, 0,
    0x40, 0x3F, 0, 0, 0x7F, 0x3F, 0, 0,
    0x80, 0, 0x88, 0x79, 0xBF, 0, 0x36, 0,
    0x80, 0x3F, 0, 0, 0xBF, 0x3F, 0, 0,
    0xC0, 0, 0x88, 0x79, -1, 0, 0x36, 0,
    0xC0, 0x3F, 0, 0, -1, 0x3F, 0, 0,
    0, 0x40, 0x88, 0x79, 0x3F, 0x40, 0x36, 0,
    0, 0x7F, 0, 0, 0x3F, 0x7F, 0, 0,
    0x40, 0x40, 0x88, 0x79, 0x7F, 0x40, 0x36, 0,
    0x40, 0x7F, 0, 0, 0x7F, 0x7F, 0, 0,
    0x80, 0x40, 0x88, 0x79, 0xBF, 0x40, 0x36, 0,
    0x80, 0x7F, 0, 0, 0xBF, 0x7F, 0, 0,
    0xC0, 0x40, 0x88, 0x79, -1, 0x40, 0x36, 0,
    0xC0, 0x7F, 0, 0, -1, 0x7F, 0, 0,
    0, 0x80, 0x88, 0x79, 0x3F, 0x80, 0x36, 0,
    0, 0xBF, 0, 0, 0x3F, 0xBF, 0, 0,
    0x40, 0x80, 0x88, 0x79, 0x7F, 0x80, 0x36, 0,
    0x40, 0xBF, 0, 0, 0x7F, 0xBF, 0, 0,
    0x80, 0x80, 0x88, 0x79, 0xBF, 0x80, 0x36, 0,
    0x80, 0xBF, 0, 0, 0xBF, 0xBF, 0, 0,
    0xC0, 0x80, 0x88, 0x79, -1, 0x80, 0x36, 0,
    0xC0, 0xBF, 0, 0, -1, 0xBF,
};
char fx_expl_frames_1[128] = {
    0, 0, 0x80, 0x79, 0x3F, 0, 0x36, 0,
    0, 0x3F, 0, 0, 0x3F, 0x3F, 0, 0,
    0x40, 0, 0x80, 0x79, 0x7F, 0, 0x36, 0,
    0x40, 0x3F, 0, 0, 0x7F, 0x3F, 0, 0,
    0xC0, 0, 0x80, 0x79, -1, 0, 0x36, 0,
    0xC0, 0x3F, 0, 0, -1, 0x3F, 0, 0,
    0x40, 0x40, 0x80, 0x79, 0x7F, 0x40, 0x36, 0,
    0x40, 0x7F, 0, 0, 0x7F, 0x7F, 0, 0,
    0xC0, 0x40, 0x80, 0x79, -1, 0x40, 0x36, 0,
    0xC0, 0x7F, 0, 0, -1, 0x7F, 0, 0,
    0, 0x80, 0x80, 0x79, 0x3F, 0x80, 0x36, 0,
    0, 0xBF, 0, 0, 0x3F, 0xBF, 0, 0,
    0x80, 0x80, 0x80, 0x79, 0xBF, 0x80, 0x36, 0,
    0x80, 0xBF, 0, 0, 0xBF, 0xBF, 0, 0,
    0xC0, 0x80, 0x80, 0x79, -1, 0x80, 0x36, 0,
    0xC0, 0xBF, 0, 0, -1, 0xBF,
};
char fx_expl_frames_16[128] = {
    0, 0, 0x88, 0x79, 0x3F, 0, 0x36, 0,
    0, 0x3F, 0, 0, 0x3F, 0x3F, 0, 0,
    0x40, 0, 0x88, 0x79, 0x7F, 0, 0x36, 0,
    0x40, 0x3F, 0, 0, 0x7F, 0x3F, 0, 0,
    0xC0, 0, 0x88, 0x79, -1, 0, 0x36, 0,
    0xC0, 0x3F, 0, 0, -1, 0x3F, 0, 0,
    0x40, 0x40, 0x88, 0x79, 0x7F, 0x40, 0x36, 0,
    0x40, 0x7F, 0, 0, 0x7F, 0x7F, 0, 0,
    0xC0, 0x40, 0x88, 0x79, -1, 0x40, 0x36, 0,
    0xC0, 0x7F, 0, 0, -1, 0x7F, 0, 0,
    0, 0x80, 0x88, 0x79, 0x3F, 0x80, 0x36, 0,
    0, 0xBF, 0, 0, 0x3F, 0xBF, 0, 0,
    0x80, 0x80, 0x88, 0x79, 0xBF, 0x80, 0x36, 0,
    0x80, 0xBF, 0, 0, 0xBF, 0xBF, 0, 0,
    0xC0, 0x80, 0x88, 0x79, -1, 0x80, 0x36, 0,
    0xC0, 0xBF, 0, 0, -1, 0xBF,
};
char fx_expl_frames_default[64] = {
    0, 0xC0, 0x88, 0x79, 0x1F, 0xC0, 0x36, 0,
    0, 0xDF, 0, 0, 0x1F, 0xDF, 0, 0,
    0x20, 0xC0, 0x88, 0x79, 0x3F, 0xC0, 0x36, 0,
    0x20, 0xDF, 0, 0, 0x3F, 0xDF, 0, 0,
    0x40, 0xC0, 0x88, 0x79, 0x5F, 0xC0, 0x36, 0,
    0x40, 0xDF, 0, 0, 0x5F, 0xDF, 0, 0,
    0x60, 0xC0, 0x88, 0x79, 0x7F, 0xC0, 0x36, 0,
    0x60, 0xDF, 0, 0, 0x7F, 0xDF,
};
char fx_expl_frames_4[96] = {
    0, 0, 0x82, 0x79, 0x3F, 0, 0x37, 0,
    0, 0x1F, 0, 0, 0x3F, 0x1F, 0, 0,
    0x40, 0, 0x82, 0x79, 0x7F, 0, 0x37, 0,
    0x40, 0x1F, 0, 0, 0x7F, 0x1F, 0, 0,
    0x80, 0, 0x82, 0x79, 0xBF, 0, 0x37, 0,
    0x80, 0x1F, 0, 0, 0xBF, 0x1F, 0, 0,
    0xC0, 0, 0x82, 0x79, -1, 0, 0x37, 0,
    0xC0, 0x1F, 0, 0, -1, 0x1F, 0, 0,
    0x80, 0x80, 0x82, 0x79, 0xBF, 0x80, 0x37, 0,
    0x80, 0x9F, 0, 0, 0xBF, 0x9F, 0, 0,
    0xC0, 0x80, 0x82, 0x79, -1, 0x80, 0x37, 0,
    0xC0, 0x9F, 0, 0, -1, 0x9F,
};
char fx_expl_frames_5[96] = {
    0, 0, 0x83, 0x79, 0x3F, 0, 0x37, 0,
    0, 0x1F, 0, 0, 0x3F, 0x1F, 0, 0,
    0x40, 0, 0x83, 0x79, 0x7F, 0, 0x37, 0,
    0x40, 0x1F, 0, 0, 0x7F, 0x1F, 0, 0,
    0x80, 0, 0x83, 0x79, 0xBF, 0, 0x37, 0,
    0x80, 0x1F, 0, 0, 0xBF, 0x1F, 0, 0,
    0xC0, 0, 0x83, 0x79, -1, 0, 0x37, 0,
    0xC0, 0x1F, 0, 0, -1, 0x1F, 0, 0,
    0x80, 0x80, 0x83, 0x79, 0xBF, 0x80, 0x37, 0,
    0x80, 0x9F, 0, 0, 0xBF, 0x9F, 0, 0,
    0xC0, 0x80, 0x83, 0x79, -1, 0x80, 0x37, 0,
    0xC0, 0x9F, 0, 0, -1, 0x9F,
};
char fx_expl_frames_3[128] = {
    0, 0x20, 0x82, 0x79, 0x1F, 0x20, 0x37, 0,
    0, 0x3F, 0, 0, 0x1F, 0x3F, 0, 0,
    0x20, 0x20, 0x82, 0x79, 0x3F, 0x20, 0x37, 0,
    0x20, 0x3F, 0, 0, 0x3F, 0x3F, 0, 0,
    0x40, 0x20, 0x82, 0x79, 0x5F, 0x20, 0x37, 0,
    0x40, 0x3F, 0, 0, 0x5F, 0x3F, 0, 0,
    0x60, 0x20, 0x82, 0x79, 0x7F, 0x20, 0x37, 0,
    0x60, 0x3F, 0, 0, 0x7F, 0x3F, 0, 0,
    0x80, 0x20, 0x82, 0x79, 0x9F, 0x20, 0x37, 0,
    0x80, 0x3F, 0, 0, 0x9F, 0x3F, 0, 0,
    0xA0, 0x20, 0x82, 0x79, 0xBF, 0x20, 0x37, 0,
    0xA0, 0x3F, 0, 0, 0xBF, 0x3F, 0, 0,
    0xC0, 0x20, 0x82, 0x79, 0xDF, 0x20, 0x37, 0,
    0xC0, 0x3F, 0, 0, 0xDF, 0x3F, 0, 0,
    0xE0, 0x20, 0x82, 0x79, -1, 0x20, 0x37, 0,
    0xE0, 0x3F, 0, 0, -1, 0x3F,
};
int plr_land_mission_ids[5] = { 0xF, 0x18, 0x1A, 0x1E };
LandRect plr_land_runways[4] = {
    { 0x00282000, 0xCB112000, 0x00497000, 0xCB72C000 },
    { 0xFFBFF000, 0x277EF000, 0xFFD2B000, 0x2A7FB000 },
    { 0x00282000, 0xCB112000, 0x00497000, 0xCB72C000 },
    { 0x0F806000, 0x01FFD800, 0x0F9F3800, 0x04FF6000 },
};

/* fx_spawn's .sbss, 0x800B7938-0x800B793C. */
static int plr_m21_cam_height;

/* fx_spawn's .bss, 0x800B8780-0x800B8790: the texture corners of the player's
   ground shadow (fx_spawn_shadow). */
static UvQuad fx_shadow_quad[1];

/* Used by this file alone; defined in another (a common in commons.c). */
extern LandRect land_zone; /* land_rect widened by 0x2710000 on each side (plr_land) */

/* fx_spawn's uninitialised data: commons, which the linker places. */
int plr_land_off_runway_frames;
int plr_land_speed;
/* ? */ /* plr_land counts it up while the roll-out slows; nothing reads it. */
int plr_land_roll_frames;
int plr_land_ground_y;

/* Mission 0x21's accomplished sequence (flt_frame runs it while flt_phase
   is 4 and flt_mission is 0x21), by plr_stage; most stages fall through to the next when done. Sets the start values of the object in
   plr_actor and of the block at cam_obj, spawns effects at random
   scratchpad points while plr_stage_time counts, then copies the position at
   s2 + 0x24 into the block and drives it with cam_circle until
   plr_stage_time reaches 0x3A3 (0x308 in Europe) or the pad state is 0x802F. */
void plr_m21_accomplished(PS *s2)
{
    typedef struct { int a[9]; } Blk9;
    typedef struct { int a[8]; } Blk8;
    short h[2];
    short h2[2];
    int i;
    int *p;
    int *q;

    switch (plr_stage) {
    case 0:
        snd_stop_all();
        for (i = 1; i < 64; i++) {
            if (obj_table[i]->flags & 0x100) {
                obj_table[i]->flags &= ~0x100;
            }
        }
        {
            MapObj *q = map_objs;
            q[1].model = 0x103;
            cam_mode = 0;
            cam_target = 0;
            q[2].model = 0x104;
            plr_stage++;
            q[1].flags |= 0x4000000;
            q[2].flags |= 0x4000000;
        }
    case 1:
        demo_replay_clear();
        demo_replay_frame = replay_start + 0x5A;
        if (demo_replay_frame >= replay_frames) {
            demo_replay_frame -= replay_frames;
        }
        cam_obj.m.pos.vx = 0xFA39E000;
        cam_obj.m.pos.vy = 0xFFFE0000;
        cam_obj.m.pos.vz = 0x61A8000;
        plr_stage++;
    case 2:
        demo_replay_load_frame();
        /* PERFRAME(timer): the replay shows one recorded step per step: its
           records are the flight's steps (flt_frame writes one each), not
           times. */
        demo_replay_frame++;
        /* PERFRAME(timer): the view follows the aircraft for 0x78 steps (4
           s) and the stage ends a step later. */
        if (plr_stage_time < 0x78) {
            SCRATCH->vec.vz = 0;
            SCRATCH->vec.vy = 0;
            SCRATCH->vec.vx = 0;
            vec_local_angles((int *)&SCRATCH->vec, &cam_obj.m.pos.vx, &s2->m.pos.vx, h);
            cam_obj.m.rot.roll = 0;
            cam_obj.m.rot.pitch = h[0];
            cam_obj.m.rot.yaw = h[1];
            mat_from_angles(&cam_obj.m.rot.pitch, cam_obj.imat.f, (short *)&cam_obj.mat);
        }
        if (plr_stage_time >= 0x79) {
            demo_replay_clear();
            plr_stage_time = 0;
            plr_stage++;
            return;
        }
        return;
    case 3:
        plr_actor->m.pos.vx = 0xFA3F7800;
        plr_actor->m.pos.vy = 0xFFE0C000;
        plr_actor->m.pos.vz = 0x7B44000;
        plr_actor->m.rot.pitch = 0x328;
        plr_actor->m.rot.yaw = 0x7F8;
        plr_actor->m.rot.roll = -0x800;
        mat_from_angles((int *)&plr_actor->m.rot, (int *)&plr_actor->imat, (short *)&plr_actor->mat);
        plr_actor->path_imat = plr_actor->imat;
        plr_actor->path_mat = plr_actor->mat;
        plr_actor->m.path = plr_actor->m.rot;
        plr_actor->m.speed = 0x3C000;
        obj_velocity_from_matrix((void *)&plr_actor->path_mat, &plr_actor->m.vel.vx, plr_actor->m.speed);
        cam_obj.m.pos.vx = 0xFA444000;
        cam_obj.m.pos.vy = 0xFEC78000;
        cam_obj.m.pos.vz = 0x7524000;
        cam_obj.m.rot.pitch = -0x32A;
        cam_obj.m.rot.yaw = 0;
        cam_obj.m.rot.roll = 0x100;
        mat_from_angles(&cam_obj.m.rot.pitch, cam_obj.imat.f, (short *)&cam_obj.mat);
        cam_obj.path_imat = cam_obj.imat;
        cam_obj.path_mat = cam_obj.mat;
        cam_obj.m.speed = 0x25800;
        obj_velocity_from_matrix((void *)&cam_obj.path_mat, &cam_obj.m.vel.vx, 0x25800);
        plr_stage_time = 0;
        plr_stage++;
    case 4:
        /* PERFRAME(step): the aircraft rolls 0x10 angle units a step and
           moves by its velocity; the view moves back by its own. */
        plr_actor->m.rot.roll += 0x10;
        mat_from_angles(&plr_actor->m.rot.pitch, plr_actor->imat.f, (short *)&plr_actor->mat);
        obj_move(&plr_actor->m.pos.vx);
        obj_move_back(&cam_obj.m.pos.vx);
        /* PERFRAME(every): an explosion every 3rd step of the phase, placed
           with rand. */
        if (flt_phase_time % 3 == 0) {
            {
                int t, u;
                SCRATCH_VAL(vec.vx) = -(((rand() / 16) % 2048 + 0xB3FC) << 11);
                t = -(((rand() / 64) % 512 + 0x3E8) << 11);
                SCRATCH->vec.vy = t;
                u = ((rand() / 16) % 2048 + 0xF0D8) << 11;
                SCRATCH->vec.vz = u;
            }
            fx_spawn_explosion((int *)&SCRATCH->vec, 0x12C, 0x80, 0x20);
        }
        /* PERFRAME(timer): a sound on the stage's step 0x78 exactly: with a
           finer step, when the time passes it. */
        if (plr_stage_time == 0x78) {
            snd_play(0x25, 0x40, 0x40);
        }
        /* PERFRAME(every): a larger explosion every 9th step, with one of
           three sounds by the step count modulo 27. */
        if (flt_phase_time % 9 == 0) {
            {
                int t, u;
                SCRATCH_VAL(vec.vx) = -(((rand() / 16) % 2048 + 0xB3FC) << 11);
                t = -(((rand() / 64) % 512 + 0x3E8) << 11);
                SCRATCH->vec.vy = t;
                u = ((rand() / 16) % 2048 + 0xF0D8) << 11;
                SCRATCH->vec.vz = u;
            }
            fx_spawn_explosion((int *)&SCRATCH->vec, 0x190, 0x60, 2);
            if (flt_phase_time % 27 == 0) {
                snd_play(0x26, 0x40, 0x40);
            } else if ((flt_phase_time + 9) % 27 == 0) {
                snd_play(0x2C, 0x40, 0x40);
            } else {
                snd_play(0x2D, 0x40, 0x40);
            }
        }
        fx_sprite_update();
        /* PERFRAME(timer): the stage lasts 0x8D steps (4.7 s). */
        if (plr_stage_time >= 0x8D) {
            plr_stage_time = 0;
            plr_stage++;
            return;
        }
        return;
    case 5:
        plr_actor->m.pos.vy = 0xFBEC4000;
        plr_actor->m.pos.vx = 0;
        plr_actor->m.pos.vz = 0;
        plr_actor->m.rot.pitch = 0;
        plr_actor->m.rot.yaw = -0x136;
        plr_actor->m.rot.roll = 0;
        mat_from_angles((int *)&plr_actor->m.rot, (int *)&plr_actor->imat, (short *)&plr_actor->mat);
        plr_actor->path_imat = plr_actor->imat;
        plr_actor->path_mat = plr_actor->mat;
        plr_actor->m.path = plr_actor->m.rot;
        plr_actor->m.speed = 0x18000;
        obj_velocity_from_matrix((void *)&plr_actor->path_mat, &plr_actor->m.vel.vx, plr_actor->m.speed);
        p = &cam_obj.m.vel.vx;
        q = p - 9;
        p[0] = s2->m.pos.vx;
        cam_obj.m.vel.vy = s2->m.pos.vy;
        cam_mode = 0;
        cam_target = 0;
        plr_m21_cam_height = 0x3E8;
        cam_obj.m.vel.vz = s2->m.pos.vz;
        cam_circle_radius = 0x2000;
        cam_circle_height = 0x3E8 - (s2->m.pos.vy >> 11);
        cam_obj.m.rot.roll = 0;
        cam_obj.m.rot.yaw = 0;
        *q = 0;
        vec_local_angles(q, p - 13, &s2->m.pos.vx, h2);
        cam_obj.m.rot.roll = 0;
        *q = h2[0];
        cam_obj.m.rot.yaw = h2[1];
        mat_from_angles(q, p + 12, (short *)(p + 30));
        plr_stage_time = 0;
        plr_stage++;
    case 6:
        /* PERFRAME(timer): for 0x70 steps (3.7 s) the circle shrinks 0x40
           and the view drops 0x10 a step (step); then the height comes back
           8 a step and the radius 0x20 a step. */
        if (plr_stage_time < 0x70) {
            cam_circle_radius -= 0x40;
            plr_m21_cam_height -= 0x10;
            cam_circle_height = plr_m21_cam_height - (s2->m.pos.vy >> 11);
            cam_circle((intptr_t)&cam_obj, (intptr_t)(&s2->m.pos.vx));
            return;
        }
        if (plr_m21_cam_height >= 0xC8) {
            if (cam_circle_radius >= 0x400) {
                goto stop; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; the stop block written in this arm is laid out in place, not after the case's return; the two goto next became copies) */
            }
        } else {
            plr_m21_cam_height += 8;
            cam_circle_height = plr_m21_cam_height - (s2->m.pos.vy >> 11);
        }
        if (cam_circle_radius < 0x400) {
            cam_circle_radius += 0x20;
        }
        cam_circle((intptr_t)&cam_obj, (intptr_t)(&s2->m.pos.vx));
        return;
    stop:
        cam_circle((intptr_t)&cam_obj, 0);
        plr_stage_time = 0;
        plr_stage++;
        return;
    case 7:
        cam_circle((intptr_t)&cam_obj, 0);
        /* PERFRAME(timer): the last view holds 0x3A3 steps (31 s; 0x308 in
           the PAL releases, the same time at 25 a second). */
        if (plr_stage_time >= NTSC_PAL(0x3A3, 0x308) || pad_raw == 0x802F) {
            sys_mode_done = 1;
            sys_next_mode = 3;
        }
        return;
    }
}

/* Steps the 64 debris pieces of fx_debris: moves them, adds gravity, lets
   type 3 pieces burst (fx_spawn_explosion kind 3) where they hit the world
   and others die at ground level, spins them, and counts their life down.
   The pieces are spinning triangles (obj_draw_all). It moves by the
   velocity first and adds gravity (0x744) after, so the places have a
   constant second difference (the parabola whose mid-step velocity is the
   record's). Pieces with flag 0x40000000 (spawn flags with 0x0F000000
   clear, e.g. the hit sparks 0x10000118) get no velocity and only spin. */
void fx_debris_update(void) {
    int i;
    int off;
    int *p;
    u32 flags;
    FxDebris *node;

    for (i = 0, off = 0; i < 0x40; i++, off += 0xA8) {
        p = (int *)(off + (intptr_t)fx_debris);
        flags = *p;
        if (flags & 0x100) {
            node = (FxDebris *)p;
            if (!(flags & 0x40000000)) {
                /* PERFRAME(step): a piece moves by its velocity each step;
                   gravity adds 0x744 to the downward velocity each step. */
                node->x += node->vx;
                node->y += node->vy;
                node->z += node->vz;
                if (!(node->flags & 0x20000000)) {
                    node->vy += 0x744;
                }
                if ((node->flags & 0x0F000000) == 0x03000000
                    && col_test_world(0, &node->x, 1) == 1) {
                    fx_spawn_explosion(&node->x, 0xA, 0x80, 3);
                    node->flags = 0;
                } else if (node->y >= 0) {
                    node->flags = 0;
                }
            }
            if (!(node->flags & 0x10000000)) {
                /* PERFRAME(step): the piece spins 0x20 to 0x80 angle units
                   a step by its slot, and odd slots 0x40 on the second
                   axis. */
                node->angle1 += 0x20 + ((i & 3) << 5);
                if (node->angle1 >= 0x1000) {
                    node->angle1 &= 0xFFF;
                }
                if (i & 1) {
                    node->angle2 += 0x40;
                }
                if (node->angle2 >= 0x1000) {
                    node->angle2 &= 0xFFF;
                }
            }
            /* PERFRAME(timer): life counts down by rate (1) a step. */
            node->life -= node->rate;
            if (node->life <= 0) {
                node->flags = 0;
            }
        }
    }
}

/* Spawns a debris piece in the first free 0xA8-byte slot of fx_debris at pos
   (logging the call to replay_fx_events while replay_recording is set), with a random
   angle, a velocity from angles a1/a2 and a size from bits 8-15 of flags;
   returns the slot, or 0 when the table is full. */
FxDebris *fx_spawn_debris(int *pos, int a1, int a2, unsigned int flags)
{
    int i;
    int r;
    int d;
    int m;
    int val;
    int cc;
    FxDebris *p;
    Rec24 *rec;
    SVECTOR *g;
    FxDebris *q;

    i = 0;
    for (i = 0; i < fx_debris_count; i++) {
        if ((fx_debris[i].flags & 0x100) == 0)
            break;
    }
    if (i == 0x40)
        return 0;

    if (replay_recording != 0) {
        if (replay_fx_count < 0x30) {
            rec = (Rec24 *)((char *)replay_fx_events + replay_fx_count * 0x18);
            rec->w0 = 5;
            rec->x = pos[0];
            rec->y = pos[1];
            rec->z = pos[2];
            *(short *)((char *)rec + 0x10) = a1;
            *(short *)((char *)rec + 0x12) = a2;
            *(int *)((char *)rec + 0x14) = flags;
            replay_fx_count = replay_fx_count + 1;
        }
    }

    p = &fx_debris[i];

    p->flags = (flags & 0xFFF00000) | 0x500;
    p->life = flags & 0xFF;
    p->rate = 1;
    *(V16 *)&p->x = *(V16 *)pos;

    r = rand();
    d = r / 8;
    m = d % 4096;
    val = m - 0x800;
    p->f64 = val;
    p->angle2 = val;
    p->angle1 = val;

    if ((flags & 0x0F000000) == 0) {
        p->flags = p->flags | 0x40000000;
    }

    if (!(p->flags & 0x40000000)) {
        g = &SCRATCH->sv;
        g->vx = a1;
        g->vy = p->angle2;
        g->vz = 0;

        RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
        SetRotMatrix(&SCRATCH->mat);
        SCRATCH->mat.t[2] = 0;
        SCRATCH->mat.t[1] = 0;
        SCRATCH->mat.t[0] = 0;
        SetTransMatrix(&SCRATCH->mat);

        g->vy = 0;
        g->vx = 0;
        g->vz = a2;
        RotTrans(&SCRATCH->sv, &SCRATCH->vec, &SCRATCH->flag);

        *(int *)((char *)p + 0x20) = SCRATCH->vec.vx << 11;
        *(int *)((char *)p + 0x24) = SCRATCH->vec.vy << 11;
        *(int *)((char *)p + 0x28) = SCRATCH->vec.vz << 11;
    } else {
        p->vz = 0;
        p->vy = 0;
        p->vx = 0;
    }

    if ((flags & 0x0F000000) == 0x03000000) {
        *(u_long *)&p->tri[1].r0 = 0x20DDDDDD;
        *(u_long *)&p->tri[0].r0 = 0x20DDDDDD;
        *(u_long *)&p->dot[1].r0 = 0x68DDDDDD;
        *(u_long *)&p->dot[0].r0 = 0x68DDDDDD;
    } else {
        cc = 0x111111;
        if (flt_mission_flags & 0x800)
            cc = 0x444444;
        *(u_long *)&p->tri[1].r0 = cc | 0x20000000;
        *(u_long *)&p->tri[0].r0 = cc | 0x20000000;
        *(u_long *)&p->dot[1].r0 = cc | 0x68000000;
        *(u_long *)&p->dot[0].r0 = cc | 0x68000000;
    }

    q = p;
    i = ((int)flags >> 8) & 0xFF;
    q->v[0][0].vz = q->v[0][1].vx = i * 2;
    q->v[0][2].vx = -i;
    q->v[0][1].vz = q->v[0][2].vz = -i;
    q->v[1][2].vy = 0;
    q->v[1][1].vy = 0;
    q->v[1][0].vy = 0;
    q->v[1][0].vx = 0;
    q->v[0][2].vy = 0;
    q->v[0][1].vy = 0;
    q->v[0][0].vy = 0;
    q->v[0][0].vx = 0;
    /* FAKE(expr): the four corners are read unsigned; as plain shorts the loads sign-extend */
    q->v[1][0].vz = (u16)q->v[0][0].vz * 4;
    q->v[1][1].vx = (u16)q->v[0][1].vx * 4;
    q->v[1][2].vx = (u16)q->v[0][2].vx * 4;
    q->v[1][1].vz = q->v[1][2].vz = (u16)q->v[0][1].vz * 4;
    return p;
}

/* Steps the 32 0xCC-byte sprite effects at fx_sprites (smoke, explosions,
   the shadow; drawn by obj_draw_sprites): advances the timer, clears
   expired records, decays f24, and for type 1 grows and refills the corner
   offsets in s88 from f34. A sprite ends (age >= lifetime) before that
   step's fade, drift or growth. Only kind 1 (smoke) reads the mode;
   fx_spawn_explosion never sets it, so the field is stale there but
   unread. */
void fx_sprite_update(void)
{
    int i;
    intptr_t off;
    int neg;
    FxSprite *q;
    FxSprite *p;

    for (i = 0, off = 0; i < 0x20; i++, off += sizeof(FxSprite)) {
        q = (FxSprite *)(off + (uintptr_t)fx_sprites);
        if ((q->flags & 0x100) == 0)
            continue;
        p = q;

        /* PERFRAME(step): a sprite's age, age_step a step; 0x100 of age is
           one picture of its animation, and it ends at lifetime. The fade
           goes down fade_step a step. */
        p->age += p->age_step;
        if (p->lifetime != 0 && p->age >= p->lifetime) {
            p->flags = 0;
            continue;
        }

        if (p->fade_step != 0) {
            p->fade -= p->fade_step;
            if (p->fade < 0)
                p->fade = 0;
        }

        if ((p->flags & 0xF) != 1)
            continue;

        neg = -0x8000;
        if (p->mode & 0x100) {
            /* PERFRAME(step): smoke drifts 0x2000 sideways and 0x8000 up a
               step, grows by grow a step, and turns with its age (age << 4
               angle units). */
            p->x += 0x2000;
            p->y += neg;
            p->z += 0x2000;
        }

        if (p->mode & 0x200) {
            p->radius += p->grow;
        }

        if (p->mode & 0x400) {
            int s, t, co; short a, na, b, nb, e, ne, g, ng;

            s = rcos(p->age << 4) * p->radius;
            t = rsin(p->age << 4);

            a = s >> 20;
            na = -a;
            b = s >> 18;
            co = t * p->radius;
            p->v[1].vy = na;
            p->v[0].vx = na;
            p->v[2].vy = a;
            p->v[3].vx = a;
            nb = -b;
            p->v[5].vy = nb;
            p->v[4].vx = nb;
            p->v[6].vy = b;
            p->v[7].vx = b;

            e = co >> 20;
            ne = -e;
            g = co >> 18;
            ng = -g;
            p->v[2].vx = ne;
            p->v[0].vy = ne;
            p->v[1].vx = e;
            p->v[3].vy = e;
            p->v[6].vx = ng;
            p->v[4].vy = ng;
            p->v[5].vx = g;
            p->v[7].vy = g;
        } else if (p->mode & 0x200) {
            short a, b, c, d;

            a = -(p->radius >> 8);
            b = (unsigned)p->radius >> 8;
            c = (unsigned)p->radius >> 6;
            d = -(p->radius >> 6);

            p->v[1].vy = a;
            p->v[0].vy = a;
            p->v[2].vx = a;
            p->v[0].vx = a;
            p->v[3].vy = b;
            p->v[2].vy = b;
            p->v[3].vx = b;
            p->v[1].vx = b;
            p->v[7].vy = c;
            p->v[6].vy = c;
            p->v[7].vx = c;
            p->v[5].vx = c;
            p->v[5].vy = d;
            p->v[4].vy = d;
            p->v[6].vx = d;
            p->v[4].vx = d;
        }
    }
}

/* Sets up the cockpit-view gun flash at plr_muzzle_flash (started while the
   gun fires in cam_mode 1): a screen quad at the bottom left (n 0), right
   (n 1) or centre (n 2), by the aircraft's gun mount. Initialises the record
   p for variant n: fixed words, the entry n of the
   48-byte table plr_muzzle_flash_tbl, and two 0x28-byte packet entries whose four
   coordinate words depend on n (0, 1, or 2 and above). */
void plr_muzzle_flash_init(char *p, int n)
{
    int i;

    ((MuzzleFlash *)p)->n = 2;
    ((MuzzleFlash *)p)->t_end = 0x200;
    ((MuzzleFlash *)p)->t_step = 0x100;
    ((MuzzleFlash *)p)->flags = 0;
    ((MuzzleFlash *)p)->t = 0;
    ((MuzzleFlash *)p)->uv = (int *)(plr_muzzle_flash_tbl + n * 48);
    for (i = 0; i < 2; i++) {
        /* FAKE(expr): the record stepped by a packet's size, so prim[0] is packet i; a pointer to the packet costs an add */
        MuzzleFlash *q = (MuzzleFlash *)(p + i * 0x28);

        setTagLen(&q->prim[0], 9);
        *(u_long *)&q->prim[0].r0 = 0x2E808080;
        if (n >= 2) {
            *(u_long *)&q->prim[0].x0 = 0xB20088;
            *(u_long *)&q->prim[0].x1 = 0xB200B7;
            *(u_long *)&q->prim[0].x2 = 0xF10088;
            *(u_long *)&q->prim[0].x3 = 0xF100B7;
        } else if (n != 0) {
            *(u_long *)&q->prim[0].x0 = 0xB200E1;
            *(u_long *)&q->prim[0].x1 = 0xB20130;
            *(u_long *)&q->prim[0].x2 = 0xF100E1;
            *(u_long *)&q->prim[0].x3 = 0xF10130;
        } else {
            *(u_long *)&q->prim[0].x0 = 0xB2000F;
            *(u_long *)&q->prim[0].x1 = 0xB2005E;
            *(u_long *)&q->prim[0].x2 = 0xF1000F;
            *(u_long *)&q->prim[0].x3 = 0xF1005E;
        }
    }
}

/* Starts a smoke puff (fading, and rising, growing or turning by bits
   0x100, 0x200 and 0x400 of c; tyre smoke in plr_land) in the first free
   one of the 32 0xCC-byte slots at
   fx_sprites (flag 0x100 clear) at position v, size a, duration b and flags c,
   logging it to replay_fx_events when replay_recording is set; returns the slot or 0. */
void *fx_spawn_smoke(int *v, int a, int b, int c)
{
    int i;
    FxSprite *p;
    FxSprite *t0;
    Rec24 *q;
    int n;
    int d;

    i = 0;
    p = (FxSprite *)fx_sprites;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    if (replay_recording != 0) {
        n = replay_fx_count;
        if (n < 0x30) {
            q = replay_fx_events + n;
            q->w0 = 1;
            q->x = v[0];
            q->y = v[1];
            q->z = v[2];
            q->a = a;
            q->b = b;
            *(int *)&q->c = c;
            replay_fx_count = n + 1;
        }
    }

    if (b <= 0)
        b = 1;

    t0 = (FxSprite *)fx_sprites + i;
    t0->flags = 0x10000501;
    *(VECTOR *)&t0->x = *(VECTOR *)v;

    d = a * 0x40 / 100;

    t0->frame_count = 1;
    t0->age = 0;
    t0->lifetime = 0x100;
    t0->age_step = b;

    t0->v[0].vz = t0->v[1].vz = t0->v[2].vz = t0->v[3].vz = 0;

    t0->v[0].vx = t0->v[2].vx = -d;
    t0->v[1].vx = t0->v[3].vx = d;
    t0->v[0].vy = t0->v[1].vy = -d;
    t0->v[2].vy = t0->v[3].vy = d;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = 0;
    }

    if ((c & 0xF) == 1)
        t0->frames = fx_smoke_frames_1;
    else
        t0->frames = fx_smoke_frames;

    t0->code_rgb = 0x2E000000;
    t0->fade = 0x8000;
    t0->mode = c;
    /* PERFRAME(step): the fade and the growth per step are the whole
       divided by the steps the sprite lives (lifetime / age_step + 1):
       whole-number divisions, to be made again for another step. */
    t0->fade_step = 0x8000 / (t0->lifetime / t0->age_step + 1);

    if (c & 0x600) {
        t0->radius = d << 8;
        if (c & 0x200)
            t0->grow = (d << 9) / (t0->lifetime / t0->age_step + 1);
    }

    return t0;
}

/* Starts the player's ground shadow (plr_shadow, which flt_draw keeps under
   the aircraft at its ground height) in the first free one of the 32
   0xCC-byte slots at fx_sprites at position v with size a: a flat textured quad whose 45x45
   texture rectangle (written to fx_shadow_quad) starts at the two shorts at
   0x2A4 of the plr_actor block; returns the slot or 0. b is only clamped,
   as in fx_spawn_smoke, and not used. */
int *fx_spawn_shadow(int *v, int a, int b)
{
    int i;
    FxSprite *p;
    FxSprite *t0;
    FxSprite *base;
    int d;

    base = (FxSprite *)fx_sprites;
    i = 0;
    p = base;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    /* The clamp fx_spawn_smoke and fx_spawn_explosion have at this point; b
       is not used after it, but keeping it live to here is what puts v and a
       in t1/t2. */
    if (b <= 0)
        b = 1;

    t0 = base + i;
    t0->flags = 0x503;
    *(VECTOR *)&t0->x = *(VECTOR *)v;
    t0->frame_count = 1;
    t0->age = 0;
    t0->lifetime = 0;
    t0->age_step = 0;

    fx_shadow_quad[0].clut = 0x7A84;
    fx_shadow_quad[0].tpage = 0x1B;
    fx_shadow_quad[0].u0 = plr_actor->shadow_u;
    fx_shadow_quad[0].v0 = plr_actor->shadow_v;
    fx_shadow_quad[0].u1 = plr_actor->shadow_u + 0x2D;
    fx_shadow_quad[0].v1 = plr_actor->shadow_v;
    fx_shadow_quad[0].u2 = plr_actor->shadow_u;
    fx_shadow_quad[0].v2 = plr_actor->shadow_v + 0x2D;
    fx_shadow_quad[0].u3 = plr_actor->shadow_u + 0x2D;
    fx_shadow_quad[0].v3 = plr_actor->shadow_v + 0x2D;
    t0->frames = (int *)fx_shadow_quad;

    d = a * 0x40 / 100;

    t0->v[2].vy = t0->v[3].vy = 0;
    t0->v[0].vx = t0->v[2].vx = -d;
    t0->v[1].vx = t0->v[3].vx = d;
    t0->v[0].vy = t0->v[1].vy = 0;
    t0->v[0].vz = t0->v[1].vz = d;
    t0->v[2].vz = t0->v[3].vz = -d;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = t0->v[i].vz * 4;
    }

    t0->code_rgb = 0x2E808080;
    t0->fade_step = 0;
    return (int *)t0;
}

/* Starts an animated explosion sprite (callers pair it with the blast
   sounds) in the first free one of the 32 0xCC-byte slots at
   fx_sprites at position v, size a, duration b and kind c (which picks the
   animation table and frame count), logging it to replay_fx_events when replay_recording
   is set; returns the slot or 0. */
void *fx_spawn_explosion(int *v, int a, int b, int c)
{
    int i;
    FxSprite *p;
    FxSprite *t0;
    Rec24 *q;
    int n;
    int d;
    int e;

    i = 0;
    p = (FxSprite *)fx_sprites;
    for (; i < 0x20; i++, p++) {
        if (!(p->flags & 0x100))
            break;
    }
    if (i == 0x20)
        return 0;

    if (replay_recording != 0) {
        n = replay_fx_count;
        if (n < 0x30) {
            q = replay_fx_events + n;
            q->w0 = 2;
            q->x = v[0];
            q->y = v[1];
            q->z = v[2];
            q->a = a;
            q->b = b;
            *(int *)&q->c = c;
            replay_fx_count = n + 1;
        }
    }

    if (b <= 0)
        b = 1;

    t0 = (FxSprite *)fx_sprites + i;
    t0->flags = 0x10000502;
    *(VECTOR *)&t0->x = *(VECTOR *)v;
    t0->age = 0;

    switch (c) {
    case 1:
        t0->frames = (int *)fx_expl_frames_1;
        t0->frame_count = 8;
        break;
    case 2:
        t0->frames = (int *)fx_expl_frames_2;
        t0->frame_count = 0xC;
        break;
    case 3:
        t0->frames = (int *)fx_expl_frames_3;
        t0->frame_count = 8;
        break;
    case 4:
        t0->frames = (int *)fx_expl_frames_4;
        t0->frame_count = 6;
        break;
    case 5:
        t0->frames = (int *)fx_expl_frames_5;
        t0->frame_count = 6;
        break;
    case 16:
        t0->frames = (int *)fx_expl_frames_16;
        t0->frame_count = 8;
        break;
    case 32:
        t0->frames = (int *)fx_expl_frames_32;
        t0->frame_count = 0xC;
        break;
    case 48:
    default:
        t0->frames = (int *)fx_expl_frames_default;
        t0->frame_count = 4;
        break;
    }

    /* PERFRAME(step): b is the age a step: an explosion of n pictures lasts
       n * 0x100 / b steps. */
    t0->age_step = b;
    t0->lifetime = t0->frame_count << 8;

    if ((unsigned)(c - 4) < 2) {
        e = a * 0x40 / 100;
        d = e * 2;
        t0->v[3].vx = t0->v[2].vx = e;
        t0->v[1].vx = t0->v[0].vx = -e;
        t0->v[1].vy = t0->v[3].vy = -d;
        t0->v[0].vy = t0->v[2].vy = d;
    } else {
        d = a * 0x40 / 100;
        t0->v[0].vx = t0->v[2].vx = -d;
        t0->v[1].vx = t0->v[3].vx = d;
        t0->v[0].vy = t0->v[1].vy = -d;
        t0->v[2].vy = t0->v[3].vy = d;
    }

    t0->v[0].vz = t0->v[1].vz = t0->v[2].vz = t0->v[3].vz = 0;

    for (i = 0; i < 4; i++) {
        t0->v[i + 4].vx = t0->v[i].vx * 4;
        t0->v[i + 4].vy = t0->v[i].vy * 4;
        t0->v[i + 4].vz = t0->v[i].vz * 4;
    }

    t0->code_rgb = (c & 0xF) ? 0x2E808080 : 0x2C808080;
    t0->fade_step = 0;

    return t0;
}

/* Fires a missile from `a` (the player in flt_update, enemies in
   ai_fire_missile_at and mnv_fire_missile): takes a free entry (flag 0x100 of +0x48 clear) of the
   16-entry table at wpn_missiles, links it to `a` (whose count at +0x14 goes up) and fills it from
   b, c and the bit fields of d; returns 0 when the table is full. The other
   paths return nothing. */
int wpn_spawn_missile(char *a, void *b, void *c, int d)
{
    Missile *p;
    unsigned *bp;
    struct { short v[3]; int m[8]; } S;
    int idx;
    Missile *base;
    int sd;

    bp = (unsigned *)((char *)b + 0x10);

    base = wpn_missiles;
    for (idx = 0; idx < 0x10; idx++) {
        if (!(base[idx].flags & 0x100))
            break;
    }

    if (idx == 0x10)
        return 0;

    p = &base[idx];
    p->owner = (Actor *)a;
    ((Actor *)a)->missiles_out = ((Actor *)a)->missiles_out + 1;

    sd = (signed char)d;
    p->target = sd;
    if (sd < 0) {
        S.v[0] = bp[0];
        S.v[1] = bp[1];
        S.v[2] = bp[2];
        RotMatrixYXZ((SVECTOR *)S.v, (MATRIX *)S.m);
        SetRotMatrix((MATRIX *)S.m);
        S.m[7] = 0;
        S.m[6] = 0;
        S.m[5] = 0;
        SetTransMatrix((MATRIX *)S.m);
        S.v[1] = 0;
        S.v[0] = 0;
        S.v[2] = 0x1000;
        RotTrans((SVECTOR *)S.v, &p->vel, (long *)&idx);
        p->vel.vx = p->vel.vx * 4;
        p->vel.vy = p->vel.vy * 4;
        p->vel.vz = p->vel.vz * 4;
        p->vel.vx = p->vel.vx + ((Motion *)b)->vel.vx;
        p->vel.vy = p->vel.vy + ((Motion *)b)->vel.vy;
        p->vel.vz = p->vel.vz + ((Motion *)b)->vel.vz;
    }

    switch (((unsigned)d >> 8) & 0xF) {
    case 1: p->damage = 0x64; break;
    case 2: p->damage = 0x6E; break;
    case 3: p->damage = 0x3C; break;
    default: p->damage = 0x50; break;
    }

    switch (((unsigned)d >> 16) & 0xF) {
    case 1:
        /* PERFRAME(timer): when the missile homes, in steps of its age:
           from step 0x1E (1 s) or 5, until 0x3C (2 s) or 0xFF (never
           reached: it lives 0x5A steps, 3 s, set below). */
        p->guide_from = 0x1E;
        p->guide_until = 0x3C;
        break;
    case 2:
        p->guide_from = 0x1E;
        p->guide_until = 0xFF;
        break;
    default:
        p->guide_from = 0x5;
        p->guide_until = 0xFF;
        break;
    }

    p->flags = (((Actor *)a)->flags & 0xF0000) | 0x500 | (((Actor *)a)->slot & 0x3F);

    p->pos = *(VECTOR *)c;

    p->rot.pitch = ((Motion *)b)->rot.pitch;
    p->rot.yaw = ((Motion *)b)->rot.yaw;
    p->rot.roll = 0;
    p->age = 0;
    p->life = 0x5A;

    /* PERFRAME(step): launched 0x2000 faster than its aircraft, it may
       reach the aircraft's speed plus 0x11C << 11 (flt_update adds 0xB2A a
       step). */
    p->speed = ((Actor *)a)->m.speed + 0x2000;
    idx = (unsigned)d >> 24;
    if (idx < 4)
        idx = 0x11C;
    p->max_speed = ((Actor *)a)->m.speed + (idx << 11);
    FELL_OFF(0);
}

/* Fires a bullet from `a` into the first free one of the 64 0x60-byte
   entries of wpn_bullets (drawn as lines by obj_draw_lines): heading from
   the angles at b + 0x10, start at c, life 0x16 frames, damage d (7 when
   not positive). */
int wpn_spawn_bullet(char *a, char *b, char *c, int d)
{
    short vec[4];
    MATRIX m;
    int i;
    Bullet *p;
    int *bp;
    u32 tmp;
    u32 x;
    u32 k;
    int y;

    bp = (int *)(b + 0x10);

    for (i = 0; i < 0x40; i++) {
        if (!(((Bullet *)wpn_bullets)[i].flags & 0x100))
            break;
    }
    if (i == 0x40)
        return 0;

    vec[0] = bp[0];
    vec[1] = bp[1];
    vec[2] = bp[2];

    p = &((Bullet *)wpn_bullets)[i];

    RotMatrixYXZ((SVECTOR *)vec, (MATRIX *)&m);
    SetRotMatrix(&m);
    m.t[2] = 0;
    m.t[1] = 0;
    m.t[0] = 0;
    SetTransMatrix(&m);

    vec[1] = 0;
    vec[0] = 0;
    vec[2] = 0x1000;
    RotTrans((SVECTOR *)vec, (VECTOR *)&p->vel_x, (long *)&i);

    k = 0x500;
    p->tail_x = p->vel_x >> 5;
    p->tail_y = p->vel_y >> 5;
    p->tail_z = p->vel_z >> 5;
    /* PERFRAME(step): a round flies 0x100000 a step ahead, plus its
       aircraft's velocity; it lives 0x16 steps (0.73 s) and can hit for the
       first d of them (timer). */
    p->vel_x = p->vel_x << 8;
    p->vel_y = p->vel_y << 8;
    p->vel_z = p->vel_z << 8;
    p->vel_x += ((SB *)b)->pos_x;
    p->vel_y += ((SB *)b)->pos_y;
    p->vel_z += ((SB *)b)->pos_z;

    x = ((SA *)a)->flags;
    y = ((SA *)a)->f10;
    tmp = (x & 0xF0000) | ((y & 0x3F) | k);
    p->flags = tmp;
    if (((SA *)a)->flags & 0x10000000)
        p->flags = tmp | 0x40;

    *(SC *)&p->x = *(SC *)c;

    p->age = 0;
    p->life = 0x16;
    if (d <= 0)
        d = 7;
    p->hit_steps = d;
    FELL_OFF(0);
}

/* Starts the kill camera (cam_mode 3, watching object n; the previous mode
   is kept in cam_mode_saved) when the player's shot has just destroyed n and
   flt_options bit 0 (aircraft, type below 0x34) or bit 1 (others) is on. */
void cam_start_kill_view(int n) {
    int r = 0;
    int fl;
    int *p;
    if (n != 0) {
        fl = flt_options;
        if ((fl & 3) && cam_mode != 3 && !(pad_held & 0x800) && !(pad_raw & 0x400000)) {
            p = (int *)obj_table[n];
            if (p[6] <= 0) {
                if (p[2] < 0x34) {
                    r = fl & 1;
                } else if (fl & 2) {
                    r = 1;
                }
                if (r) {
                    int old = cam_mode;
                    cam_mode = 3;
                    cam_target = n;
                    cam_kill_time = 0;
                    cam_mode_saved = old;
                }
            }
        }
    }
}

/* Circles the camera block cam_obj around the point cam_obj.m.vel at
   cam_circle_radius and height cam_circle_height, stepping cam_circle_angle;
   when a1 is set it turns the camera towards that position. */
void cam_circle(intptr_t a0, intptr_t a1)
{
    int a;
    int b;
    int c;
    short h[2]; /* vec_local_angles writes two angles */
    char *p;

    a = (rcos((cam_circle_angle << 3) & 0xFF8) * cam_circle_radius >> 12) << 11;

    b = rsin((cam_circle_angle << 3) & 0xFF8) * cam_circle_radius;

    p = (char *)&cam_obj.m.pos.vx;

    cam_obj.m.path.roll = 0;
    cam_obj.m.path.yaw = 0;
    cam_obj_path_pitch[0] = 0;

    c = (cam_circle_angle << 3) & 0xFFF;

    *(int *)p = cam_obj.m.vel.vx + a;
    cam_obj.m.pos.vy = -(cam_circle_height << 11);
    cam_obj.m.pos.vz = cam_obj.m.vel.vz + ((b >> 12) << 11);

    if (c < 0x400)
        c += 0x1000;
    cam_obj.m.rot.yaw = 0xC00 - c;

    if (a1 != 0) {
        vec_local_angles((int *)(p + 0x44), (int *)p, (int *)a1, h);
        cam_obj.m.rot.pitch = h[0];
    }

    cam_obj.m.rot.roll = 0;
    mat_from_angles((int *)(p + 0x10), (int *)(p + 0x64), (short *)(p + 0xAC));

    /* PERFRAME(step): the circle advances one count (8 angle units) per
       call: once per step, except where plr_land's stage 6 calls it twice
       in a step. */
    cam_circle_angle++;
}

/* Advances the view mode cam_mode (period 6); in mode 2 it scans for the
   next object with bit 0x100 set. Not called. */
void cam_mode_next(void) {
    int i;
    if (cam_mode != 2) {
        cam_mode = (cam_mode + 1) % 6;
        if (cam_mode == 2) {
            cam_target = 0;
        }
    } else {
        for (i = cam_target + 1; i < 0x40; i++) {
            if (obj_table[i]->flags & 0x100) {
                cam_target = i;
                break;
            }
        }
        if (i >= 0x40) {
            cam_mode = 1;
            cam_target = 0;
        }
    }
}

/* Sets the camera block cam_obj from the watched object obj_table[cam_target]
   (flt_draw, when cam_mode is not 0): in mode 2 offset behind it, in mode 3
   (kill camera) behind the player, turned towards the target. The view is
   rigid: placed again from the object's pose each time, with nothing kept
   or eased from one step to the next.
   Rebuilt from rounded angles: with the matrix controls the angles come
   from the attitude matrix via mat_to_angles (ratan2), so the camera
   differs from the attitude by up to an angle step per angle (about 0.6 px
   at H 384). The kill camera's aim is whole angles throughout: the angles
   vec_local_angles returns (catan, ints of 4096 to a turn, with the roll
   word of the frame it is given set to 0) go to cam_obj's pitch and yaw
   as they are and mat_from_angles builds the matrix from them, with no
   fractional part anywhere.
   The camera and the aircraft use different offsets: the camera sits at
   part_ofs[0] >> 1 turned by RotMatrixYXZ of the whole angles and rounded
   to half a unit, while the aircraft is drawn at the unhalved part_ofs
   constant, not from its world place, so the world shifts against it by
   that rounding (and by a quarter unit when part_ofs is odd). */
void cam_follow(void)
{
    int *p;
    int *srcp;
    int *sp2;
    int *base;
    int *end4;
    short v[2];
    int *pp;

    {
        Actor *q = obj_table[cam_target];
        cam_obj.m = q->m;
    }

    p = &cam_obj.m.speed;
    srcp = p + 13;
    p[0] = obj_table[0]->m.speed;
    mat_from_angles(p - 8, srcp, (short *)(p + 31));

    cam_obj.path_imat = *(S36 *)srcp;

    base = (int *)&cam_obj.path_mat;
    cam_obj.path_mat = cam_obj.mat;
    end4 = base - 8;

    if (cam_mode == 2) {
        {
            SVECTOR *s = &SCRATCH->sv;
            int *q = (int *)obj_table[cam_target];
            s->vx = q[13];
            s->vy = q[14];
            s->vz = q[15];
        }
        RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
        SetRotMatrix(&SCRATCH->mat);
        SCRATCH->mat.t[2] = 0;
        SCRATCH->mat.t[1] = 0;
        SCRATCH->mat.t[0] = 0;
        SetTransMatrix(&SCRATCH->mat);

        sp2 = base - 51;
        if (cam_target == 0) {
            SVECTOR *sv = &SCRATCH->sv;
            PS *m = plr_actor;
            sv->vy = m->part_ofs[0][1] >> 1;
            sv->vz = m->part_ofs[0][2] >> 1;
        } else {
            SVECTOR *sv = &SCRATCH->sv;
            sv->vy = 0x20;
            sv->vz = 0x12C;
        }
        {
            SCRATCH->sv.vx = 0;
        }
        RotTrans(&SCRATCH->sv, (VECTOR *)(sp2 + 13), &SCRATCH->flag);

        sp2[0] -= sp2[13] << 11;
        sp2[1] -= sp2[14] << 11;
        sp2[2] -= sp2[15] << 11;
    } else if (cam_mode == 3) {
        PS *m = plr_actor;
        sp2 = base - 34;
        cam_obj.m.path.roll = 0;
        cam_obj.m.path.yaw = 0;
        cam_obj_path_pitch[0] = 0;

        vec_local_angles(sp2, &m->m.pos.vx, &obj_table[cam_target]->m.pos.vx, v);

        {
            SVECTOR *sv = &SCRATCH->sv;
            sv->vz = 0;
            sv->vx = v[0];
            sv->vy = v[1];
        }

        RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
        SetRotMatrix(&SCRATCH->mat);
        SCRATCH->mat.t[2] = 0;
        SCRATCH->mat.t[1] = 0;
        SCRATCH->mat.t[0] = 0;
        SetTransMatrix(&SCRATCH->mat);

        {
            SVECTOR *sv = &SCRATCH->sv;
            sv->vy = 0;
            sv->vx = 0;
            sv->vz = 0x180;
        }
        RotTrans(&SCRATCH->sv, &SCRATCH->vec, &SCRATCH->flag);

        pp = base - 51;
        pp[0] = m->m.pos.vx - (SCRATCH->vec.vx << 11);
        cam_obj.m.pos.vy = m->m.pos.vy - ((SCRATCH->vec.vy + 0x32) << 11);
        cam_obj.m.pos.vz = m->m.pos.vz - (SCRATCH->vec.vz << 11);

        vec_local_angles(sp2, base - 51, &obj_table[cam_target]->m.pos.vx, v);

        cam_obj.m.rot.roll = 0;
        cam_obj_rot[0] = v[0];
        cam_obj.m.rot.yaw = v[1];

        mat_from_angles(base - 0xBC / 4, base - 0x68 / 4, (short *)end4);
    }
}

#define W(p, o) (*(int *)((char *)(p) + (o)))

/* Landing (flt_phase 0x100), by plr_stage 0..8 for the player object s2,
   with cam_circle around it: stage 2 sets up the approach to the runway
   rectangle land_rect; stage 4 steers it, a touchdown inside the
   rectangle starts the roll-out (stages 5, 6, tyre smoke and braking) and
   anything else crashes (flt_phase 8); stage 7 ends the flight. Each step
   it calls plr_update_attitude (stage 4 only), then at the end
   plr_update_matrices and plr_update_ground, the same three functions as
   flt_update's normal step but with other code between them. Stage 2 picks the rectangle of plr_land_runways whose id in plr_land_mission_ids equals flt_mission. */
int plr_land(PS *s2)
{
    short h[2];
    int sp[3];
    int *q;
    int s3;
    int s4;
    int r;
    int v;

    switch (plr_stage) {
    case 0:
        q = &s2->m.pos.vx;
        plr_land_flags = 0x1000000;
        cam_circle_height = 0xBB8;
        plr_land_off_runway_frames = 0;
        plr_land_roll_frames = 0;
        cam_circle_radius = 0x800;
        q[12] = 0x18000;
        s2->m.pos.vx = 0x5DC000;
        s2->m.pos.vy = 0xFBEC4000;
        s2->m.pos.vz = 0xFF448000;
        /* PERFRAME(chance): the mode's step count stands in for a random
           number here and at the heading below: at another rate the same
           moment has another count. */
        if (sys_frame_count & 0x10) {
            s2->m.pos.vy = 0xFBF8C000;
        }
        W(s2, 0x3C) = 0; /* FAKE(expr): m.rot.roll and m.rot.pitch as raw words; as fields the two stores are scheduled differently */
        W(s2, 0x34) = 0;
        if (!(sys_frame_count & 0x11)) {
            s2->m.rot.yaw = -0x131;
        } else {
            s2->m.rot.yaw = -0x136;
        }
        mat_from_angles(q + 4, s2->imat.f, (short *)&s2->mat);
        s2->path_imat = s2->imat;
        s2->path_mat = s2->mat;
        ((Motion *)q)->path = ((Motion *)q)->rot;
        q[23] = 0;
        q[22] = 0;
        q[21] = 0;
        q[10] = 0;
        q[9] = 0;
        q[8] = 0;
        s2->ctl_yaw = 0;
        s2->ctl_pitch = 0;
        s2->ctl_roll = 0;
        cam_mode = 0;
        cam_target = 0;
        q = &cam_obj.m.pos.vx;
        q[0] = 0;
        cam_obj.m.pos.vy = 0xFBF28000;
        cam_obj.m.pos.vz = 0;
        cam_obj_rot[0] = 0;
        cam_obj.m.rot.yaw = 0;
        cam_obj.m.rot.roll = 0;
        mat_from_angles(q + 4, q + 25, (short *)(q + 43));
        cam_obj.path_imat = cam_obj.imat;
        plr_stage = 1;
    case 1:
        /* PERFRAME(timer): the view follows the aircraft for 0x78 steps (4
           s); the stage lasts 0x97 (5 s). */
        if (plr_stage_time < 0x78) {
            int *c;
            cam_obj.m.path.roll = 0;
            cam_obj.m.path.yaw = 0;
            cam_obj.m.path.pitch = 0;
            c = cam_obj_w;
            vec_local_angles(c + 17, c, &s2->m.pos.vx, h);
            cam_obj.m.rot.roll = 0;
            cam_obj.m.rot.yaw = h[1];
            cam_obj.m.rot.pitch = h[0];
            mat_from_angles(c + 4, c + 25, (short *)(c + 43));
        }
        if (plr_stage_time >= 0x97) {
            plr_stage = 2;
            plr_stage_time = 0;
        }
        break;
    case 2:
        {
            snd_play(0x18, 0x30, 0x30);
            snd_play(0x19, 0x30, 0x30);
            snd_play(0x1A, 0x30, 0x30);
            {
                int i;
                LandRect *t = plr_land_runways;
                land_rect = *t;
                /* FAKE(var): v shared by the constants, the table guard and the rand() results keeps the guard load below the stores and in v0 */
                v = 1;
                cam_mode = v;
                v = 0xE000;
                plr_land_speed = v;
                cam_target = 0;
                q = &s2->m.pos.vx;
                for (i = 0; (v = plr_land_mission_ids[i]) != 0; i++, t++) {
                    if (flt_mission == plr_land_mission_ids[i]) {
                        land_rect = *t;
                        if (flt_mission_flags & 0x200) {
                            plr_land_flags |= 0x10000000;
                        }
                        break;
                    }
                }
            }
            land_zone.x0 = land_rect.x0 + 0xFD8F0000;
            land_zone.z0 = land_rect.z0 + 0xFD8F0000;
            land_zone.x1 = land_rect.x1 + 0x2710000;
            land_zone.z1 = land_rect.z1 + 0x2710000;
            if (plr_land_flags & 0x10000000) {
                plr_land_ground_y = 0xFFF80000;
            } else {
                plr_land_ground_y = 0xFFFE0000;
            }
            q[12] = 0xE000;
            q[1] = 0xFF98E000;
            q[6] = 0;
            q[4] = 0;
            {
            int c = game_state->level;
            if (c == 0) {
                q[0] = (land_rect.x0 + land_rect.x1) / 2;
                q[2] = land_rect.z1 + 0x4000000;
                W(q, 0x14) = 0x800;
            } else if ((flt_mission_flags & 0x200) && c >= 2) {
                v = rand() / 0x4000;
                if (v & 1) {
                    q[0] = land_rect.x0 + 0x1380000;
                    W(q, 0x14) = -0xCF;
                } else {
                    q[0] = land_rect.x0 + 0xFEC80000;
                    W(q, 0x14) = 0xCF;
                }
                q[2] = land_rect.z1 + 0xFC000000;
            } else {
                v = rand() / 0x4000;
                if (v & 1) {
                    q[0] = land_rect.x0 + 0x1380000;
                    W(q, 0x14) = -0x76C;
                } else {
                    q[0] = land_rect.x0 + 0xFEC80000;
                    W(q, 0x14) = 0x76C;
                }
                q[2] = land_rect.z1 + 0x4000000;
            }
            }
            mat_from_angles(q + 4, s2->imat.f, (short *)&s2->mat);
            s2->path_imat = s2->imat;
            s2->path_mat = s2->mat;
            ((Motion *)q)->path = ((Motion *)q)->rot;
            q[23] = 0;
            q[22] = 0;
            q[21] = 0;
            q[10] = 0;
            q[9] = 0;
            q[8] = 0;
            s2->ctl_yaw = 0;
            s2->ctl_pitch = 0;
            s2->ctl_roll = 0;
            plr_stage++;
        }
    case 3:
        /* PERFRAME(timer): the wait before the approach: 0x1C3 steps (15 s;
           0x178 in the PAL releases). */
        if (plr_stage_time >= NTSC_PAL(0x1C3, 0x178)) {
            plr_stage_time = 0;
            plr_stage++;
        }
        break;
    case 4:
        plr_update_attitude(s2);
        if ((pad_held & 0x10) || ((pad_axis_mask & 1) && pad_axes[0] < 0)) {
            /* PERFRAME(step): the approach speed moves 0x40 a step with the
               throttle, or 0x20 a step back to 0xE000. */
            plr_land_speed += 0x40;
        } else if ((pad_held & 0x20) || ((pad_axis_mask & 1) && pad_axes[0] > 0)) {
            plr_land_speed -= 0x40;
        } else if (plr_land_speed < 0xE000) {
            plr_land_speed += 0x20;
        } else if (plr_land_speed > 0xE000) {
            plr_land_speed -= 0x20;
        }
        if (plr_land_speed < 0xD000) {
            plr_land_speed = 0xD000;
        } else if (plr_land_speed > 0xF000) {
            plr_land_speed = 0xF000;
        }
        s2->m.speed = plr_land_speed;
        /* PERFRAME(timer): the approach fails after 0x960 steps (80 s;
           0x7D0 in the PAL releases). */
        if (plr_stage_time > NTSC_PAL(0x960, 0x7D0) || s2->m.pos.vy < (int)0xFEC78000) {
            flt_phase = 0x10;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
        }
        break;
    case 5:
        s2->m.rot.roll = 0;
        s2->m.rot.pitch = 0;
        s2->ctl_yaw = 0;
        s2->ctl_pitch = 0;
        s2->ctl_roll = 0;
        s2->m.path_rate.roll = 0;
        s2->m.path_rate.yaw = 0;
        s2->m.path_rate.pitch = 0;
        s2->m.rot_rate.roll = 0;
        s2->m.rot_rate.yaw = 0;
        s2->m.rot_rate.pitch = 0;
        s2->m.pos.vy = plr_land_ground_y;
        mat_from_angles(&s2->m.rot.pitch, s2->imat.f, (short *)&s2->mat);
        s2->path_imat = s2->imat;
        s2->path_mat = s2->mat;
        s2->m.path = s2->m.rot;
        s2->flags |= 0x1000000;
        snd_stop(0x18);
        snd_stop(0x19);
        snd_stop(0x1A);
        pad_vib_start(2, 4);
        cam_mode = 0;
        cam_target = 0;
        plr_stage_time = 0;
        plr_stage++;
    case 6:
        {
            s3 = 0;
            s4 = 0;
            /* PERFRAME(timer): the tyres' sound on steps 0 and 2 of the
               roll-out exactly. */
            if (plr_stage_time == 0 || plr_stage_time == 2) {
                snd_play(0x27, 0x40, 0x40);
            }
            q = &s2->m.pos.vx;
            if (s2->m.pos.vx > land_rect.x0 && s2->m.pos.vx < land_rect.x1 && s2->m.pos.vz > land_rect.z0 && s2->m.pos.vz < land_rect.z1) {
                s3 = 1;
            }
            if (s3 != 0) {
                if ((pad_held & 0x20) || ((pad_axis_mask & 1) && pad_axes[0] > 0)) {
                    s4 = 0x180;
                    if ((pad_pressed & 0x20) && s2->m.speed > 0x5000) {
                        snd_play(0x27, 0x40, 0x40);
                    }
                }
                /* PERFRAME(step): the arrested landing: 0xC00 more braking
                   a step for the first 8 steps. */
                if ((plr_land_flags & 0x20000000) && plr_stage_time < 8) {
                    s4 += 0xC00;
                }
                /* PERFRAME(step): steering on the runway: 4 angle units a
                   step. */
                if ((pad_held & 4) || ((pad_axis_mask & 4) && pad_axes[2] < 0)) {
                    s3 = 2;
                    q[5] -= 4;
                } else if ((pad_held & 8) || ((pad_axis_mask & 4) && pad_axes[2] > 0)) {
                    s3 = 2;
                    q[5] += 4;
                }
                if (s3 == 2) {
                    mat_from_angles(&s2->m.rot.pitch, s2->imat.f, (short *)&s2->mat);
                    s2->path_imat = s2->imat;
                    s2->path_mat = s2->mat;
                    s2->m.path = s2->m.rot;
                }
                {
                    /* PERFRAME(step): the roll-out loses 0x80 of speed a
                       step, 0x180 more with the brake; off the runway
                       (below) 0x200 a step, with a shake every 8th step of
                       the mode (every). The two counts are of steps. */
                    int t = q[12] - 0x80;
                    q[12] = t - s4;
                }
                plr_land_roll_frames++;
            } else {
                if (!(flt_mission_flags & 0x200) && !(sys_frame_count & 7) && s2->m.speed > 0x2800) {
                    pad_vib_start(2, 4);
                }
                q[12] -= 0x200;
                plr_land_off_runway_frames++;
            }
            if (q[12] < 0) {
                do { /* FAKE(block): loop depth adds a ref to q so it outranks s2 in global-alloc (q[12] is m.speed; one of the s2->m.speed reads written through q gives the allocation, but that load then uses q, which retail does not) */
                    q[12] = 0;
                } while (0);
            }
            /* PERFRAME(every): tyre smoke on every other step for the first
               0xF, then every 4th off the runway, or 2 steps in 4 while
               braking. */
            if (plr_stage_time < 0xF && !(plr_stage_time & 1)) {
                fx_spawn_smoke(q, 0x28, 0x17, 0x201);
            } else if (s3 == 0 && !(plr_stage_time & 3) && s2->m.speed > 0x2800) {
                fx_spawn_smoke(q, 0x28, 0x17, 0x201);
            } else if (s4 != 0 && !(plr_stage_time & 2) && s2->m.speed > 0x2800) {
                fx_spawn_smoke(q, 0x28, 0x17, 0x201);
            }
            cam_obj.m.vel.vx = s2->m.pos.vx;
            cam_obj.m.vel.vy = s2->m.pos.vy;
            cam_obj.m.vel.vz = s2->m.pos.vz;
            q = cam_obj_w;
            if (plr_stage_time == 0) {
                cam_circle((intptr_t)q, (intptr_t)(&obj_table[0]->m.pos.vx));
            } else {
                cam_circle((intptr_t)q, 0);
            }
            r = map_ground_height(&s2->m.pos.vx);
            if (flt_mission_flags & 0x200) {
                if (s2->m.pos.vx > 0x301800 && s2->m.pos.vx < 0x32A800 && s2->m.pos.vz > (int)0xCB535800 && s2->m.pos.vz < (int)0xCB5A6800) {
                    flt_phase = 8;
                    plr_stage_time = 0;
                    plr_stage = 0;
                    flt_phase_time = 0;
                    RETURN_UNSET;
                }
            } else {
                sp[0] = s2->m.pos.vx;
                sp[1] = 0;
                sp[2] = s2->m.pos.vz;
                if (col_test_world(0, sp, 0) == 1) {
                    s2->m.pos.vy = 0;
                    flt_phase = 8;
                    plr_stage_time = 0;
                    plr_stage = 0;
                    flt_phase_time = 0;
                    RETURN_UNSET;
                }
            }
            if (r < plr_land_ground_y || col_test_world(0, &s2->m.pos.vx, 1) != 0) {
                if (s2->m.speed < 0x2800) {
                    s2->m.speed = 0;
                } else {
                    flt_phase = 8;
                    plr_stage_time = 0;
                    plr_stage = 0;
                    flt_phase_time = 0;
                }
            } else if (plr_land_ground_y < r) {
                cam_circle((intptr_t)&cam_obj, (intptr_t)(&obj_table[0]->m.pos.vx));
                plr_stage = 8;
                plr_stage_time = 0;
            }
            if (s2->m.speed == 0) {
                plr_stage_time = 0;
                plr_stage++;
                if (s3 != 0) {
                    plr_land_flags |= 0x8000000;
                }
            }
            break;
        }
    case 7:
        cam_circle((intptr_t)&cam_obj, 0);
        /* PERFRAME(timer): the flight ends 0x1C3 steps (15 s; 0x178 in the
           PAL releases) after the aircraft stops. */
        if ((pad_pressed & 0x2000000) || plr_stage_time >= NTSC_PAL(0x1C3, 0x178)) {
            sys_mode_done = 1;
            sys_next_mode = 3;
        }
        break;
    case 8:
        if (s2->m.rot.pitch >= -0x383) {
            /* PERFRAME(step): off the end of the deck: the nose drops 0x20
               angle units a step and the aircraft falls by the view's pitch
               a step. */
            s2->m.rot.pitch -= 0x20;
            mat_from_angles(&s2->m.rot.pitch, s2->imat.f, (short *)&s2->mat);
            s2->path_imat = s2->imat;
            s2->path_mat = s2->mat;
            s2->m.path = s2->m.rot;
        }
        cam_obj.m.vel.vx = s2->m.pos.vx;
        cam_obj.m.vel.vy = s2->m.pos.vy;
        cam_mode = 0;
        cam_target = 0;
        cam_obj.m.vel.vz = s2->m.pos.vz;
        cam_circle((intptr_t)cam_obj_w, 0);
        s2->m.pos.vy += abs(cam_obj.m.rot.pitch);
        /* PERFRAME(step): the fall ends the step y passes -0x20000 and the
           phase goes to 8 (a crash). */
        if (s2->m.pos.vy > (int)0xFFFE0000) {
            flt_phase = 8;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
        }
        break;
    }
    plr_update_matrices(s2);
    {
        int n;
        int *p;
        int ta;
        int tb;
        int h;

        plr_update_ground((Actor *)s2, &s2->m);
        if (plr_stage >= 5) {
            RETURN_UNSET;
        }
        if (!(s2->plr_flags & 4)) {
            RETURN_UNSET;
        }
        n = 0;
        p = &s2->m.pos.vx;
        if (s2->m.pos.vx > land_rect.x0 && s2->m.pos.vx < land_rect.x1 && s2->m.pos.vz > land_rect.z0 && s2->m.pos.vz < land_rect.z1) {
            ta = 0x80;
            n = 1;
            tb = 0x100;
        } else {
            ta = 0x21;
            tb = 0x21;
        }
        h = map_ground_height(&s2->m.pos.vx);
        if (h == plr_land_ground_y && abs(p[1] - h) < 0x5000 && abs(s2->m.rot.pitch) < ta && abs(s2->m.rot.roll) < tb
            && col_test_world(0, &s2->m.pos.vx, 0) != 1) {
            plr_stage = 5;
            plr_land_flags |= 0x2000000;
            if (n != 0) {
                plr_land_flags |= 0x4000000;
            }
            if ((plr_land_flags & 0x10000000) && abs(s2->m.rot.yaw) > 0x700 && abs(p[2] - land_rect.z1) < 0x1F4000) {
                plr_land_flags |= 0x20000000;
            }
            RETURN_UNSET;
        }
    }
    flt_phase = 8;
    plr_stage_time = 0;
    plr_stage = 0;
    flt_phase_time = 0;
    FELL_OFF(0);
}
