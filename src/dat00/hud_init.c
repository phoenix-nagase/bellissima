/* HUD setup: hud_init, hud_frame and the demo replay's camera helpers. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/demo.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* hud_init's uninitialised data: commons, which the linker places. */
/* 0x400 bytes hud_init allocates after hud_data; no reader found. */
char *hud_unused_buf;

/* Replay camera: steps the view in demo_replay_view (0-3) on input bits
   0x800/0x400 and fills the position and angle block at cam_obj for it
   (0 circles the player, 1 a fixed offset from it, 2 and 3 ride on it).
   The player is obj_table[0] (the same actor as plr_actor); in sys_mode 5
   the view is the demo's recorded one (demo_replay_load_frame reads it from
   the first record's d), not stepped by the pad. */
void demo_replay_camera(void)
{
    short loc[4];
    PS *s1;
    int a1;

    s1 = plr_actor;
    if (sys_mode != 5) {
        if (pad_pressed & 0x800) {
            demo_replay_view++;
        } else if (pad_pressed & 0x400) {
            demo_replay_view--;
        }
    }
    a1 = demo_replay_view & 3;
    demo_replay_view = a1;

    if (a1 == 0) {
        cam_obj.m.vel = s1->m.pos;
        cam_circle_radius = 0x400;
        cam_circle_height = 0xC8 - (s1->m.pos.vy >> 11);
        if (demo_replay_frame == replay_start || demo_replay_view_prev != demo_replay_view ||
            (pad_pressed & 0xC00))
            cam_circle((intptr_t)&cam_obj, (intptr_t)(&obj_table[0]->m.pos.vx));
        else
            cam_circle((intptr_t)&cam_obj, 0);
    } else if (a1 == 1 || (a1 >= 2 && !(obj_table[0]->flags & 0x400))) {
        cam_obj.m.pos.vx = s1->m.pos.vx + 0x2EE000;
        cam_obj.m.pos.vy = s1->m.pos.vy - 0x2EE000;
        cam_obj.m.pos.vz = s1->m.pos.vz;
        if (demo_replay_frame == replay_start || (pad_pressed & 0xC00) ||
            demo_replay_view_prev != a1 || demo_replay_view_prev >= 2) {
            SCRATCH->vec.vz = 0;
            SCRATCH->vec.vy = 0;
            SCRATCH->vec.vx = 0;
            vec_local_angles((int *)&SCRATCH->vec, &cam_obj.m.pos.vx, &s1->m.pos.vx, loc);
            cam_obj.m.rot.roll = 0;
            cam_obj.m.rot.pitch = loc[0];
            cam_obj.m.rot.yaw = loc[1];
            mat_from_angles(&cam_obj.m.rot.pitch, cam_obj.imat.f, (short *)&cam_obj.mat);
        }
    } else {
        cam_obj.m.pos = s1->m.pos;
        SCRATCH->sv.vx = s1->m.rot.pitch;
        SCRATCH->sv.vy = s1->m.rot.yaw;
        SCRATCH->sv.vz = s1->m.rot.roll;
        RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
        SetRotMatrix(&SCRATCH->mat);
        SCRATCH->mat.t[2] = 0;
        SCRATCH->mat.t[1] = 0;
        SCRATCH->mat.t[0] = 0;
        SetTransMatrix(&SCRATCH->mat);
        if (demo_replay_view & 1) {
            cam_obj.m.rot.pitch = -s1->m.rot.pitch;
            cam_obj.m.rot.yaw = s1->m.rot.yaw + 0x800;
            cam_obj.m.rot.roll = -s1->m.rot.roll;
            SCRATCH->sv.vy = 0x30;
            SCRATCH->sv.vz = -0x17C;
        } else {
            cam_obj.m.rot = s1->m.rot;
            SCRATCH->sv.vy = 0x20;
            SCRATCH->sv.vz = 0xA0;
        }
        SCRATCH->sv.vx = 0x20;
        RotTrans(&SCRATCH->sv, (VECTOR *)&cam_obj.m.vel.vx, &SCRATCH->flag);
        cam_obj.m.pos.vx -= cam_obj.m.vel.vx << 11;
        cam_obj.m.pos.vy -= cam_obj.m.vel.vy << 11;
        cam_obj.m.pos.vz -= cam_obj.m.vel.vz << 11;
        mat_from_angles(&cam_obj.m.rot.pitch, cam_obj.imat.f, (short *)&cam_obj.mat);
    }
    demo_replay_view_prev = demo_replay_view;
}

/* Clears the scene before a recorded replay frame is restored (also used by
   mission 0x21's ending): advances the replay view unless 0x1000 is held,
   counts demo_loops, and clears the first word of the effect, bullet,
   missile, object and debris entries (some kept by their flags). */
void demo_replay_clear(void)
{
    int pad[2]; /* FAKE(pad): frame size */
    int i;
    int n;
    int k;
    FxSprite *p;
    Bullet *p2;
    Missile *p3;
    MapObj *p5;
    FxDebris *p6;

    demo_replay_frame = replay_start;
    if (sys_mode != 5) {
        if ((pad_held & 0x1000) == 0)
            demo_replay_view = (demo_replay_view + 1) & 3;
    }

    p = (FxSprite *)fx_sprites;
    demo_loops = demo_loops + 1;
    plr_muzzle_flash->flags = 0;
    for (i = 0; i < 0x20; i++) {
        if ((p->flags & 0xF) != 3)
            p->flags = 0;
        p++;
    }

    p2 = (Bullet *)wpn_bullets;
    p2 += 63;
    for (i = 0x3F; i >= 0; i--) {
        p2->flags = 0;
        p2--;
    }

    p3 = wpn_missiles;
    p3 += 15;
    for (i = 0xF; i >= 0; i--) {
        p3->flags = 0;
        p3--;
    }

    for (i = 1; i < 0x40; i++)
        obj_table[i]->flags = 0;

    if (map_obj_count > 0) {
        k = 0x4000100;
        n = map_obj_count;
        p5 = map_objs;
        i = 0;
        do {
            if ((p5->flags & k) != k)
                p5->flags = 0;
            i++;
            p5++;
        } while (i < n);
    }

    p6 = fx_debris;
    p6 += 63;
    for (i = 0x3F; i >= 0; i--) {
        p6->flags = 0;
        p6--;
    }
}

/* A section of the HUD block (HudBlock): its words are offsets in the file,
   which hud_init turns into addresses in place the first time. A host's
   addresses may not fit the file's words, so there the words stay offsets and
   each use adds the block's address. */
#ifdef PSX_BUILD
#define HUD_SECTION(p, m) ((p)->m)
#else
#define HUD_SECTION(p, m) ((intptr_t)(p) + (p)->m)
#endif

/* Flight HUD set-up: allocates hud_data, links the message strings and
   glyphs of the sys_parts[9] block, takes the record for the player's aircraft
   and runs hud_init_state and hud_init_packets. Japan's hud_data stops before
   the message glyph sprites (0x138 bytes), and its block has no glyphs. */
#ifdef REGION_JAPAN
void hud_init(int arg0)
{
    HudBlock *p;
    HudBlock *rec;
    HudInitArgs args;
    intptr_t base, g4;
    int idx;
    intptr_t g8, gC;
    int r0, r4, r8, rC;
    int x, t, y;

    hud_data = (HudData *)sys_heap_alloc(0x138);
    hud_unused_buf = sys_heap_alloc(0x400);

    p = (HudBlock *)sys_parts[9];

#ifdef PSX_BUILD
    if (p->relocated == 0) {
        p->relocated = 1;
        p->banner_strings = (intptr_t)p + p->banner_strings;
        p->msg_strings = (intptr_t)p + p->msg_strings;
        p->msg_table = (intptr_t)p + p->msg_table;
        p->unk10 = (intptr_t)p + p->unk10;
    }
#endif

    base = HUD_SECTION(p, unk10);
    g4 = HUD_SECTION(p, banner_strings);
    g8 = HUD_SECTION(p, msg_strings);
    gC = HUD_SECTION(p, msg_table);
    idx = obj_table[0]->model;

    rec = (HudBlock *)(base + idx * 20);

    rC = rec->msg_table;
    r0 = rec->relocated;
    args.gun_range = 0x1199;
    args.flags = r0;
    r4 = rec->banner_strings;
    hud_banner_strings = (char *)g4;
    hud_msg_strings = g8;
    hud_msg_table = gC;
    args.f2 = r4;
    r8 = rec->msg_strings;

    args.f4 = rC;
    x = rC / 2 + 7;
    t = (0x4D - x) / 2 + 0xE;
    args.circle_r = x;
    y = x + t;
    args.f5 = arg0;
    args.f7 = y;
    args.f8 = y;
    args.f3 = r8;

    hud_init_state(&args, rec->unk10);
    hud_init_packets();
}
#else
void hud_init(int arg0)
{
    HudBlock *p;
    HudBlock *rec;
    HudInitArgs args;
    int idx;
    intptr_t g8, gC;
    intptr_t g4;
    intptr_t g14;
    intptr_t base;
    int r0, r4, r8, rC;
    int x, t, y;

    hud_data = (HudData *)sys_heap_alloc(sizeof(HudData));
    hud_unused_buf = sys_heap_alloc(0x400);

    p = (HudBlock *)sys_parts[9];

#ifdef PSX_BUILD
    if (p->relocated == 0) {
        p->relocated = 1;
        p->banner_strings = (intptr_t)p + p->banner_strings;
        p->msg_strings = (intptr_t)p + p->msg_strings;
        p->msg_table = (intptr_t)p + p->msg_table;
        p->unk10 = (intptr_t)p + p->unk10;
        p->glyphs = (intptr_t)p + p->glyphs;
    }
#endif

    base = HUD_SECTION(p, unk10);
    g4 = HUD_SECTION(p, banner_strings);
    g8 = HUD_SECTION(p, msg_strings);
    gC = HUD_SECTION(p, msg_table);
    idx = obj_table[0]->model;
    g14 = HUD_SECTION(p, glyphs);

    rec = (HudBlock *)(base + idx * 20);

    rC = rec->msg_table;
    r0 = rec->relocated;
    args.gun_range = 0x1199;
    args.flags = r0;
    r4 = rec->banner_strings;
    hud_banner_strings = (char *)g4;
    hud_msg_strings = g8;
    hud_msg_table = gC;
    hud_msg_glyphs = (Glyph *)g14;
    args.f2 = r4;
    r8 = rec->msg_strings;

    args.f4 = rC;
    x = rC / 2 + 7;
    t = (0x4D - x) / 2 + 0xE;
    args.circle_r = x;
    y = x + t;
    args.f5 = arg0;
    args.f7 = y;
    args.f8 = y;
    args.f3 = r8;

    hud_init_state(&args, rec->unk10);
    hud_init_packets();
}
#endif

/* Per-frame HUD: builds the flag word at hud_data from the button state
   flt_phase and other globals, then runs the per-frame calls, two of them only when flags
   0x10 or 8 are set. */
void hud_frame(int *arg)
{
    int c;

    hud_ot = (P_TAG *)((DispSlot *)disp_cur_slot)->ot[disp_buf];

    hud_data->flags = 0;
    if (flt_phase & 0x19F)
        hud_data->flags = 1;

    c = flt_phase;
    if (c & 0x83) {
        hud_data->flags |= 0x6E;
        if ((((pad_held & 0x1000) && (c & 1)) && cam_target == 0)
            || hud_alert_counts[9] != 0)
            hud_data->flags |= 0x10;
    } else if (c & 0x100) {
        int t = hud_data->flags;
        hud_data->flags = t | 0x20;
        if ((unsigned)(plr_stage - 3) < 2)
            hud_data->flags = t | 0x6C;
    } else {
        if (((c & 0x10) && evt_msg_phase10[0] != 0 && !(hud_data->event_flags & 4))
            || ((flt_phase & 4) && evt_msg_accomplished[0] != 0))
            hud_data->flags |= 0x20;
    }

    if (plr_stage < 2 && (flt_phase & 0x100))
        hud_data->flags &= ~1;

    if ((flt_phase & 4) && flt_mission == 0x21 && plr_stage < 6)
        hud_data->flags = 0;

    if (hud_data->flags & 0x10)
        hud_data->flags &= ~8;

    if (cam_mode == 3 || (flt_options & 0x404) == 0x400)
        hud_data->flags = 0;

    hud_phase_events();
    hud_update_readouts(arg);

    if (hud_data->flags & 0x10)
        hud_draw_map();

    if (hud_data->flags & 8)
        hud_draw_radar(hud_data->radar_mode, hud_data->radar_tgt, hud_data->radar_lock, hud_data->radar_sel);

    hud_update();
}

/* Sets up the block at hud_data and the flag word hud_flags from the
   record a, the count b (times 30) and settings in flt_mission_info and
   game_state, clears hud_alert_counts[0..19] and allocates two buffers. */
void hud_init_state(HudInitArgs *a, int b)
{
    int *t4;
    HudData *g;
    HudData *h;
    MissionInfo *c;
    GameState *s;
    int f49;
    int f48;
    int t2;
    int i;
    int vv;
    int v18;
    int t;
    int v48;

    t4 = (int *)obj_table[0];
    g = hud_data;
    c = flt_mission_info;
    hud_center_x = 0xA0;
    hud_center_y = 0x78;
    g->event_flags = 3;
    s = game_state;
    hud_flags = 0;
    g->flags = -1;
    g->n = 0;
    g->alt_readout = 0;
    g->speed_readout = 0;
    g->f18 = 0;
    f49 = s->hud_dir != 0;
    f48 = s->units != 0;
    t = c->clock_min;
    g->clock_min = t;
    g->time_left_sec = c->time_limit_sec;
    g->clock_base_frames = c->clock_min * NTSC_PAL(1800, 1500);
    g->time_end_frames = c->time_limit_sec * NTSC_PAL(30, 25);
    t2 = c->f40;
    v48 = c->radar_clear;
    g->radar_mode = 0;
    g->radar_tgt = -1;
    g->radar_lock = -1;
    g->radar_sel = -1;
    g->radar_visible = 0;
    g->jam_timer = 0;
    g->jam_noise = 0;
    g->radar_clear = v48;
    if (flt_mission_flags & 0x1000) {
        int av = flt_ceiling;
        int m = flt_mission;
        g->alt_warn_low = 0xFFE70000;
        g->alt_warn_high = (av + 0x384) << 11;
        if (m == 6 || m == 0x10) {
            g->alt_warn_high = (av + 0x3E8) << 11;
            g->alt_warn_low = 0xFFEA2000;
        }
    } else {
        g->alt_warn_high = 0x80000000;
        g->alt_warn_low = 0xFFDA8000;
    }

    h = hud_data;
    h->gun_range = a->gun_range;
    h->fA8 = a->f2;
    h->fAC = a->f3;
    h->seeker_half = a->f4;
    h->f78 = a->f5;
    h->circle_r = a->circle_r;
    h->f48 = a->f8;
    h->f46 = -a->f8;
    h->f44 = -a->f7;
    h->range_bar_dx = a->f8 - 8;
    h->f4C = (a->f8 - 2) * 2;
    h->f4E = (a->f7 - 0x12) * 2;
    h->f52 = (a->f8 + 0x10) / 2;
    h->f54 = (a->f8 + 0x10) / 2;
    h->fuel_frames = b * 30;
    if (a->flags & 1)
        hud_flags |= 1;
    if (a->flags & 2)
        hud_flags |= 2;
    if (a->flags & 4)
        hud_flags |= 4;
    if (a->flags & 8)
        hud_flags |= 0x400;
    if (a->flags & 0x10)
        hud_flags |= 0x800;
    if (a->flags & 0x20)
        hud_flags |= 0x1000;
    if (a->flags & 0x40)
        hud_flags |= 0x2000;
    if (a->flags & 0x80)
        hud_flags |= 0x8000;
    if (a->flags & 0x100)
        hud_flags |= 0x4000;
    v18 = t4[6];
    h->fuel = 0x1000;
    h->hp = 0x1000;
    hud_clut = 0x7880;
    hud_color = 0x8000;
    h->ils_lateral = 0;
    h->ils_vertical = 0;
    hud_blend_mode = 1;
    h->hp_max = v18;
    if (f48)
        hud_flags |= 0x80000000;
    if (!f49)
        hud_flags |= 0x40000100;
    else if (a->flags & 1)
        hud_flags |= 0x100;
    if (flt_mission != 0x19)
        t2 = 0;
    if (t2 == 0)
        hud_flags |= 0x40000;
    else if (t2 == 1)
        hud_flags |= 0x20000;
    vv = hud_flags;
    hud_map_angle = 0;
    hud_alert_mask = 0;
    vv |= 0x10000;
    vv |= 0x200000;
    hud_flags = vv;
    for (i = 0x13; i >= 0; i--)
        hud_alert_counts[i] = 0;
    hud_data->text[0] = (SPRT *)sys_heap_alloc(0xFA0);
    hud_data->banner[0] = (POLY_GT4 *)sys_heap_alloc(0x1860);
    hud_data->text[1] = (SPRT *)((char *)hud_data->text[0] + 0x7D0);
    hud_data->banner[1] = (POLY_GT4 *)((char *)hud_data->banner[0] + 0xC30);
}

/* Initialises the packets of hud_data: 200 sprites, 120 semi-transparent
   POLY_GT4s alternating two texture pages and CLUTs, the two draw-mode
   entries and two tile/sprite pairs; then calls seven set-up functions.
   Japan's message box tile and sprite are elsewhere, the tile coloured. */
void hud_init_packets(void)
{
    int i;
    u8 *p;

    for (i = 0, p = (u8 *)hud_data->text[0]; i < 200; i++, p += 0x14) {
        SetSprt((SPRT *)p);
        ((SPRT *)p)->r0 = 0x80;
        ((SPRT *)p)->g0 = 0x80;
        ((SPRT *)p)->b0 = 0x80;
        *(u_long *)&((SPRT *)p)->w = 0x60004;
        ((SPRT *)p)->clut = 0x7903;
    }

    for (i = 0, p = (u8 *)hud_data->banner[0]; i < 0x78; i++, p += 0x34) {
        SetPolyGT4((POLY_GT4 *)p);
        SetSemiTrans((void *)p, 1);
        if (i & 1) {
            ((POLY_GT4 *)p)->tpage = 0x458;
            ((POLY_GT4 *)p)->clut = 0x790C;
        } else {
            ((POLY_GT4 *)p)->tpage = 0x438;
            ((POLY_GT4 *)p)->clut = 0x7905;
        }
    }

    setlen(&hud_data->text_tpage[0], 1);
    hud_data->text_tpage[0].code[0] = 0xE1000439;
    setlen(&hud_data->text_tpage[1], 1);
    hud_data->text_tpage[1].code[0] = 0xE1000439;

    for (i = 0; i < 2; i++) {
        TILE *tile;
        DR_TPAGE *ent;
        SPRT *spr;

        tile = &hud_data->msg_bg[i];
        ent = hud_data->msg_tpage[i];
        spr = &hud_data->msg_spr[i];

        SetTile(tile);
        SetSemiTrans((void *)tile, 1);
#ifdef REGION_JAPAN
        tile->r0 = 0x80;
        tile->g0 = 0x80;
        tile->b0 = 0x80;
#endif
        *(u32 *)&tile->x0 = USA_JPN(0x00DB004F, 0x000F0122);
        *(u32 *)&tile->w = USA_JPN(0x000C00A1, 0x00D10011);
        setlen(ent, 1);
        ent->code[0] = 0xE1000439;
        ent++;
        setlen(ent, 1);
        ent->code[0] = USA_JPN(0xE1000459, 0xE1000419);
        SetSprt(spr);
        spr->r0 = 0x80;
        spr->g0 = 0x80;
        spr->b0 = 0x80;
        *(u32 *)&spr->x0 = USA_JPN(0x00DD0050, 0x00100123);
        *(u32 *)&spr->u0 = 0x780700F0;
        *(u32 *)&spr->w = 0x00D00010;
    }

    hud_init_prims();
    hud_init_map();
    hud_init_gunsight();
    hud_init_radar();
    hud_init_markers();
    hud_init_gauges();
    hud_reset_state();
}
