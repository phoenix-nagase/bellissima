/* Briefing screens (brief_*); also the mission select (msel_*), supply (sup_*), aircraft select (acsel_*), hangar, model rendering (mmdl_*) and camera helpers. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/inline_c.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/debrief.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/pad.h"
#include "dat00/prim.h"
#include "dat00/save.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern TILE *brief_blip_tiles[];
extern unsigned char *menu_wipe_strips[];
extern unsigned char *menu_wipe_bars[];
extern POLY_G3 *menu_arrows[];
extern POLY_FT4 *msel_marker_quads[];
extern char *brief_sprite_modes[];
extern int acsel_gauge_w[7];
extern short brief_intro_path[];
extern Rgb4 brief_terrain_colors[];
extern char *msel_grid_rows[];
#ifdef REGION_JAPAN
/* Japan only, under Rev 1's names. */
extern POLY_FT4 *caption_glyph_sprts[]; /* the caption's 80 glyph sprites per display buffer (count caption_glyph_count) */
extern int caption_glyph_codes[]; /* the caption glyph cache: the character code in each of 256 VRAM cells */
#endif
SVECTOR brief_path_dir;

/* ALIAS: fields of cam_view under their own symbols; some of brief_main's
   accesses only match through these (cam_view_at, which menu_select
   uses too, is in menu.h) */
PART_NAME(int, cam_view_eye, &cam_view.eye.vx);
PART_NAME(int, cam_view_eye_y, &cam_view.eye.vy);
PART_NAME(int, cam_view_eye_z, &cam_view.eye.vz);
PART_NAME(int, cam_view_at_y, &cam_view.at.vy);
PART_NAME(int, cam_view_at_z, &cam_view.at.vz);
extern VECTOR brief_trail_last; /* the camera point at which brief_trail_draw last moved the trail: map x, height, map z */

extern CamSet acsel_saved_cams;

/* Only this file reaches these. */
extern POLY_FT4 *msel_grid_quads[];
extern POLY_F4 *acsel_gauge_prims[];
extern SPRT *brief_sprites[];
extern void *hgr_floor_quads[];
extern POLY_F3 *brief_marker_polys[2];
extern POLY_F4 *brief_trail_polys[2];


#define OTP (((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]))
#define SH(p, o) (*(short *)((char *)(p) + (o)))
#define SX(p, o) ((short)*(u16 *)((char *)(p) + (o)) >> 7)
#define STEP_UP()                                                         \
    if (++brief_point_index == ((N12F8 *)brief_data)->n) {                  \
        if (pad_pressed & 0x4000000) {                                     \
            brief_info_exit();                                              \
            return;                                                       \
        }                                                                 \
        brief_point_index = 0;                                                   \
    }                                                                     \
    q = (unsigned char *)brief_data + brief_point_index * 64;
#define STEP_DOWN()                                                       \
    if (--brief_point_index < 0) {                                               \
        brief_point_index = ((N12F8 *)brief_data)->n - 1;                   \
    }                                                                     \
    q = (unsigned char *)brief_data + brief_point_index * 64;
#define MB win_recs

/* brief_main's data, defined further down where its strings and constants fall
   among the functions' literals. */
extern const char msel_gauge_levels[];
extern int brief_text_durations[];
extern char str_take_off[];
extern char str_information[];
extern char str_information_title[];
extern char *sup_choice_labels[];
extern char *sup_wingman_names[];
extern char *sup_order_texts[];
extern int acsel_path_start[];
extern int acsel_path_len[];
extern V16 acsel_path_eye[];
extern int acsel_path_proj[];
extern V16 acsel_path_target[];
extern Rgb3 acsel_gauge_colors[];
extern char *brief_ace_ac_names[];
extern char *brief_ace_values[];
extern char menu_ac_order_0[];
extern char menu_ac_order_1[];
extern char *menu_obj_name_tbl[];
extern char *menu_target_name_tbl[];
extern char acsel_stat_tbl[];
extern char menu_obj_value_tbl[];
extern short debrief_points_tbl[];
extern char *msel_choice_name_tbl[];
extern char *msel_mission_caption_tbl[];
extern char *msel_mission_name_tbl[];
extern short debrief_mission_points_tbl[];
extern char menu_mission_reward_tbl[];
extern char *rank_name_tbl[];
extern char *bonus_ac_name_tbl[];
extern char menu_mission_target_tbl[];

/* brief_main's .sbss, 0x800B7BE0-0x800B7BF8: its statics, in this order. */
static int msel_ofs_x;
static int msel_ofs_y;
static int acsel_takeoff_end;
static int acsel_skip;
static u8 brief_coord_buf[8]; /* a coordinate as text: axis letter, space, digits */

/* brief_main's .bss, 0x800B98D0-0x800B9930: 12-byte records, by id. */
static char save_write_times[0x60];

/* brief_main's uninitialised data: commons, which the linker places. */
int sup_with;
SVECTOR *brief_trails[2];
int acsel_saved_proj_from;
int acsel_saved_proj_to;
/* Three POLY_FT4 per buffer that sup_choice_frame animates over the wingman icons. */
POLY_FT4 *sup_marker_quads[2];
int sup_anim;
Vec2s *msel_points;
int msel_grid_reveal;
int brief_open_tick;
char *menu_bg_mode;
POLY_F3 *brief_terrain_tris[2];
int brief_mode;
int brief_path_tick;
TILE *menu_bg_tiles;
int brief_labels_on;
// name?: (cleared once; nothing reads it)
int D_800B7E28;
int brief_view_tick;
int acsel_cursor;
int sup_state;
char *brief_path;
LINE_F4 *brief_terrain_lines[2];
int brief_page_timer;
int brief_pages;
POLY_FT4 *sup_flicker_quads;
int brief_caption_timer;
int brief_view_setup;
int brief_caption_count;
int brief_map_cx;
int brief_text_state;
int brief_map_ox;
int brief_map_cz;
int brief_map_oz;
int brief_page;
int brief_caption_index;
int acsel_chosen_index; /* the cursor when the aircraft is confirmed; nothing reads it */
char *brief_terrain_cells;
int msel_view;
int acsel_count;
char *menu_bg_end;
int brief_frames;
int msel_route_len;
int brief_path_skip; /* ? */ /* when 1 the briefing camera path moves to its next key every frame; nothing writes it */
int sup_order_cursor;
POLY_FT4 *sup_icon_quads[2];
POLY_FT4 *msel_gauge_prims;
char **mmdl_aircraft_flat;
char **mmdl_aircraft;
char **brief_models;
POLY_FT4 *brief_open_quads;
unsigned short brief_path_prev_x;
unsigned short brief_path_prev_y;
unsigned short brief_path_prev_z;
int brief_trail_on;
int mmdl_flat_at_back;
int acsel_load_index;
POLY_FT4 *brief_map_quads;
char *brief_map_scratch;
int acsel_slide_dir;
char *menu_wipe_mode;
int brief_trail_reset_req;
int acsel_frames;
int sup_order_count;
int brief_point_index;
int brief_heading;
int sup_wingman;
/* ? */ /* Two POLY_FT4 per buffer of the wingman screen, the second a 20x8 quad placed by sup_wingman; what they show is not pinned. */
POLY_FT4 *sup_label_quads[2];
int acsel_path_index;
unsigned char brief_menu_count;
int acsel_slide_timer;
// name?: (set to 2 once; nothing reads it)
int D_800B8618;
char *acsel_stats;
char *msel_place_names;
int sup_setup;
int brief_bg;
int brief_path_key;
unsigned char brief_choice;
int sup_last_entity;
void *hgr_floor_rings[2];

/* Saves the game to card slot id. Records id in save_sys_rec, clears bits 0x3400 of a flag word, copies two
   blocks of game_state into the slots for id, and returns save_write_card(). */
int save_write_slot(int id)
{
    int ret;
    int x;
    char *p;

    keycfg_save_record();
    save_sys_rec->last_slot = id;
    save_sys_rec->menu_slot = id;
    save_sys_rec->flags = game_state->flags & ~0x3400;
    save_sys_merge(&game_state->file.sys);
    save_slot_set_sum(&game_state->slot);
    save_sys_set_sum(&game_state->sys);

    game_state->file.slot[id] = game_state->slot;
    game_state->file.slot_bak = game_state->slot;
    game_state->file.sys = game_state->sys;
    game_state->file.sys_bak = game_state->sys;

    ret = save_write_card();
    x = game_state->slot.play_time;
    if (x == 0) {
        win_recs[id].text = (char *)"NONE";
    } else {
        p = (char *)save_write_times + id * 12;
        fmt_play_time(x, p);
        win_recs[id].text = (char *)p;
    }
    return ret;
}

/* Rewrites the save file: reads it back from the card (save_read_card; on
   status 7 restores a slot from the backup record), merges the 0x360-byte
   record of the card into the current one, refreshes both copies and writes
   the file with save_write_card. Returns the card status. */
int save_merge_write(int a0)
{
    SaveSlot buf;
    int r;
    r = save_read_card();
    if (r != 0) {
        if (r != 7)
            return r;
        buf = game_state->file.slot_bak;
        save_slot_init_all();
        if (a0 == 0) {
            game_state->file.slot[0] = buf;
        } else if (a0 == 1) {
            game_state->file.slot[0].play_time = a0;
        }
        save_slot_set_sum(game_state->file.slot);
        game_state->file.slot_bak = game_state->file.slot[0];
        save_sys_rec->last_slot = 0;
        save_sys_rec->menu_slot = 0;
    }
    save_sys_rec->flags = game_state->flags & ~0x3400;
    if (save_sys_check_sum(&game_state->file.sys) == 1) {
        save_sys_merge(&game_state->file.sys);
    } else if (save_sys_check_sum(&game_state->file.sys_bak) == 1) {
        save_sys_merge(&game_state->file.sys_bak);
    }
    save_sys_set_sum(&game_state->sys);
    game_state->file.sys = game_state->sys;
    game_state->file.sys_bak = game_state->sys;
    return save_write_card();
}

/* Takes save slot id from the save file read from the card.
 * Loads the 0x360-byte block from the first of two slots that validates,
 * then the 0x21C-byte entry `id` (or the backup entry when it is the one
 * recorded at +0xAB4). Returns 0, 8 or 0xA, or the error of the opening call. */
int save_load_slot(int id) {
    int r = save_check_card();
    if (r) return r;

    if (save_sys_check_sum(&game_state->file.sys) == 1) {
        save_sys_merge(&game_state->file.sys);
        game_state->sys = game_state->file.sys;
    } else if (save_sys_check_sum(&game_state->file.sys_bak) == 1) {
        save_sys_merge(&game_state->file.sys_bak);
        game_state->sys = game_state->file.sys_bak;
    } else {
        return 0xA;
    }

    if (save_slot_check_sum(&game_state->file.slot[id]) == 1) {
        game_state->slot = game_state->file.slot[id];
    } else if (id == game_state->sys.last_slot) {
        if (save_slot_check_sum(&game_state->file.slot_bak) == 1) {
            game_state->slot = game_state->file.slot_bak;
            game_state->file.sys = game_state->file.sys_bak;
        } else {
            return 8;
        }
    } else {
        return 0xA;
    }
    return r;
}

/* Back to the mission select map from one of its pages: flags the page for
   setup (msel_tab_new), resets the page entries and the map camera vectors, and
   starts the camera towards the selected mission's point. */
void msel_reenter(void) {
    msel_tab_new = 1;
    menu_title = 0;
    msel_tabs_init();
    menu_lines_init();
    cam_view.eye.vx = 0x320;
    cam_view.eye.vy = -0x320;
    cam_view.eye.vz = -0x640;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    msel_cam_to_point(msel_choice_missions_v[msel_choice]);
    menu_snd_queue |= 4;
    msel_panel_init(1);
}

/* Mission select map setup: camera intro mode 1, grid reveal at 0, then the
   ground grid and its line records. */
void msel_map_init(void) { msel_cam_mode = 1; brief_mode = 0; msel_grid_reveal = 0; msel_grid_init(); msel_lines_init(); }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the 33 mission captions (msel_mission_captions). */
void msel_load_mission_captions(void)
{
    int i;

    for (i = 0; i < 0x21; i++)
        caption_glyphs_load(msel_mission_captions[i]);
}
#endif

/* ALIAS: the common msel_choice_missions, reached through $gp as a scalar in two
   functions of this unit and indexed elsewhere in it. */

/* Mission select: the boxes of the two offered missions.
 * Initialises the two window records 4 and 5 (box geometry, flags), then points
 * two fields of win_recs at msel_choice_names entries chosen by msel_choice_missions/E9. */
void msel_choice_boxes_init(void)
{
    int i;
    Win *p, *q, *r;

    for (i = 4; i < 6; i++) {
        win_recs[i].state = 3;
        p = EN(i);
        p->from_x = 0x14;
        p->x = 0x14;
        p->from_y = 0x28;
        p->y = 0x28;
        p->w = 0x3C;
        p->from_w = 0x3C;
        p->h = 0x28;
        p->from_h = 0x28;
        p->to_w = 0x118;
        p->text_dx = 8;
        q = EN(i);
        p->to_x = 0x14;
        p->to_h = 0x28;
        p->step = 0;
        p->clut = 7;
        q->text_dy = 0xC;
        win_recs[i].font_on = 0;
        r = EN(i);
        r->bright = 0xA;
        r->text_mode = 0;
        r->text_pos = 0;
        win_recs[i].mode = 0;
    }
    win_recs[4].to_y = 0x64;
    win_recs[5].to_y = 0xA0;
    win_recs[4].text = msel_choice_names[msel_choice_missions[0]];
    win_recs[5].text = msel_choice_names[msel_choice_missions[1]];
}

/* Mission select map, per frame: draws the grid (msel_grid_draw), runs the
   line records and the camera. Camera update: advances the msel_cam_mode mode (2 raises
   msel_grid_reveal to 0x100 by 4 and moves to 3; 3, or a button in pad_raw_pressed in
   any non-zero mode, resets both camera records to the current points with
   the target at the selected point and returns to mode 0), runs
   msel_draw_gauge in mode 0, and calls menu_draw_bg with 8 in modes 1 and 2. */
void msel_map_frame(void)
{
    V16 pos;
    int idx;
    int sel;
    Vec2s *v;

    msel_grid_draw();
    if (msel_lines_step() == 1)
        msel_cam_mode = 2;

    if ((unsigned)(msel_grid_reveal - 1) < 0xFF) {
        idx = ((msel_grid_reveal >> 4) + 0x11) * 36;
        ((MenuLine *)(idx + (intptr_t)menu_line_recs))[1].g = 10;
        ((MenuLine *)(idx + (intptr_t)menu_line_recs))[1].layer = 1;
        ((MenuLine *)(idx + (intptr_t)menu_line_recs))->layer = 0;
    }

    if (msel_cam_mode == 2) {
        if (msel_grid_reveal < 0x100)
            msel_grid_reveal += 4;
        if (msel_grid_reveal == 0x100)
            msel_cam_mode = 3;
    }

    v = (Vec2s *)(msel_choice_missions_v[msel_choice] * 4 + (intptr_t)msel_points);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;

    if (msel_cam_mode == 3) {
        sel = win_recs[msel_choice_count + 3].state;
        if (sel == 1) {
            menu_cam.c[1].from = *(V16 *)&cam_view.at;
            menu_cam.c[1].to = pos;
            menu_cam.c[1].count = sel;
            menu_cam.c[0].from = *(V16 *)&cam_view.eye;
            menu_cam.c[0].to = pos;
            menu_cam.c[0].count = sel;
            menu_cam.c[0].to.w[1] -= 0x640;
            menu_cam.c[0].to.w[2] -= 0x708;
            msel_lines_reset();
            msel_cam_mode = 0;
        }
    }

    if (msel_cam_mode == 0)
        msel_draw_gauge();

#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if ((pad_pressed & 0x0E000000) && msel_cam_mode != 0) {
#else
    if ((pad_raw_pressed & 0x8F0) && msel_cam_mode != 0) {
#endif
        menu_cam.c[1].from = *(V16 *)&cam_view.at;
        menu_cam.c[1].to = pos;
        menu_cam.c[1].count = 1;
        menu_cam.c[0].from = *(V16 *)&cam_view.eye;
        menu_cam.c[0].to = pos;
        menu_cam.c[0].count = 1;
        msel_grid_reveal = 0x100;
        menu_cam.c[0].to.w[1] -= 0x640;
        menu_cam.c[0].to.w[2] -= 0x708;
        msel_lines_reset();
        msel_cam_mode = 0;
    }

    if ((unsigned)(msel_cam_mode - 1) < 2)
        menu_draw_bg(8);
    else
        menu_draw_bg(0);
}

/* Draws the gauge beside the map for the selected mission: calls
   menu_draw_arrow at a height taken from a 33-byte table indexed by
   menu_mission, then links this frame's msel_gauge_prims packet into the ordering
   table. */
void msel_draw_gauge(void)
{
    unsigned char buf[0x28];

    memcpy(buf, msel_gauge_levels, 0x21);

    menu_draw_arrow(1, 0x20, 0x190 - buf[menu_mission] * 9);

    addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]), msel_gauge_prims + disp_buf);
}

/* The height of msel_draw_gauge's arrow per mission. */
const char msel_gauge_levels[33] = {
    0x04, 0x0F, 0x05, 0x06, 0x05, 0x0E, 0x08, 0x0D, 0x05, 0x08, 0x07, 0x08, 0x04, 0x00, 0x04, 0x05,
    0x0D, 0x00, 0x0C, 0x00, 0x09, 0x05, 0x0E, 0x09, 0x05, 0x04, 0x0B, 0x08, 0x06, 0x05, 0x05, 0x04,
    0x07,
};

/* Mission select input: left/right moves between the offered missions
   (msel_choice into msel_choice_missions) and starts the camera towards the new one,
   bit 0x20000 cycles the three camera views (msel_view); the selected
   mission goes to menu_mission. */
void msel_choice_input(void)
{
    int idx;
    int newv;

    idx = msel_choice;
    if (idx != 0 && (pad_pressed & 0x200000)) {
        newv = idx - 1;
        msel_choice = newv;
        msel_panel_init(1);
        menu_snd_queue |= 1;
    } else {
        idx = msel_choice;
        if (msel_choice_count - 1 > idx && (pad_pressed & 0x400000)) {
            newv = idx + 1;
            msel_choice = newv;
            msel_panel_init(1);
            menu_snd_queue |= 1;
        } else if (pad_pressed & 0x20000) {
            newv = msel_view + 1;
            msel_view = newv;
            if (newv >= 3)
                msel_view = 0;
        } else {
            SaveSlot *p;
            unsigned char val;

            p = save_slot_rec;
            val = msel_choice_missions_v[msel_choice];
            menu_mission = val;
#ifndef REGION_JPN /* the first Japanese release sets the route only after a move */
            if (p->stage == 0xD) {
                if (val == 0x16) {
                    game_state->alt_route = 1;
                    p->alt_route = 1;
                } else {
                    game_state->alt_route = 0;
                    p->alt_route = 0;
                }
            }
#endif
            return;
        }
    }

    {
        SaveSlot *p;
        unsigned char val;

        p = save_slot_rec;
        val = msel_choice_missions_v[msel_choice];
        menu_mission = val;
        if (p->stage == 0xD) {
            if (val == 0x16) {
                game_state->alt_route = 1;
                p->alt_route = 1;
            } else {
                game_state->alt_route = 0;
                p->alt_route = 0;
            }
        }
        msel_cam_to_point(menu_mission);
    }
}

/* Starts both camera moves: record 1 from the vector at cam_view_at towards
   the point msel_points[arg] at count 1, record 0 from cam_view_eye (its target
   too when idle) with the target x of record 1, the offsets at menu_cam.c[0].to.w[1] and
   menu_cam.c[0].to.w[2] chosen by msel_view. */
void msel_cam_to_point(int arg)
{
    V16 pos;
    Vec2s *v;

    v = (Vec2s *)(arg * 4 + (intptr_t)msel_points);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;
    menu_cam.c[1].from = *(V16 *)&cam_view.at;
    menu_cam.c[1].to = pos;
    menu_cam.c[1].count = 1;
    menu_cam.c[0].from = *(V16 *)&cam_view.eye;
    if (menu_cam.c[0].count == 0)
        /* ALIAS: cam_view_eye, named from cam_view_at so its address is not shared */
        menu_cam.c[0].to = ((V16 *)&cam_view.at)[-1];
    menu_cam.c[0].to.w[0] = menu_cam.c[1].to.w[0];
    if (msel_view == 0) {
        menu_cam.c[0].to.w[1] = -0x640;
        menu_cam.c[0].to.w[2] = menu_cam.c[1].to.w[2] - 0x708;
    } else if (msel_view == 1) {
        menu_cam.c[0].to.w[1] = -0x352;
        menu_cam.c[0].to.w[2] = menu_cam.c[1].to.w[2] - 0x3E8;
    } else if (msel_view == 2) {
        menu_cam.c[0].to.w[1] = -0xC80;
        menu_cam.c[0].to.w[2] = menu_cam.c[1].to.w[2] - 0x190;
    }
    menu_cam.c[0].count = 1;
}

#ifdef REGION_JAPAN
/* Japan: prints caption s at the foot of the screen (caption_draw_str) over
   two translucent light-green boxes, 0x130 x 0x30 and 0x12C x 0x28. */
void caption_print(char *s)
{
    TILE *t;

    FONT_CUR->color = 0;
    caption_draw_str(s, 0x10, 0x1A0);
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 8;
    t->y0 = 0x198;
    t->w = 0x130;
    t->h = 0x30;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0;
    t->code |= 2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0xA;
    t->y0 = 0x19C;
    t->w = 0x12C;
    t->h = 0x28;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0;
    t->code |= 2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
}
#endif

#ifdef REGION_EUR
/* Europe: prints a string in font 1 at (0x10, 0x1B8) and draws two black
   tiles behind it, an inner 0x12E x 0x2C and an outer 0x130 x 0x30. */
void caption_print_font1(char *s)
{
    int font = menu_font;
    int clut = menu_font_clut;
    TILE *t;

    menu_font = 1;
    menu_font_clut = 0;
    menu_print(s, 0x10, 0x1B8);
    menu_font = font;
    menu_font_clut = clut;

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 9;
    t->y0 = 0x1AA;
    t->w = 0x12E;
    t->h = 0x2C;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0;
    t->r0 = 0; t->g0 = 0; t->b0 = 0;
    t->code &= ~2;
    addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 2, t);
    menu_tile_count++;

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 8;
    t->y0 = 0x1A8;
    t->code &= ~2;
    t->w = 0x130;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0;
    t->h = 0x30;
    addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 2, t);
    menu_tile_count++;
}
#endif
#ifdef REGION_FRA_GER
/* France and Germany: prints caption s at the foot of the screen
   (caption_queue_text) over a black box on a slightly larger light-green one. */
void caption_print_boxed(char *s)
{
    TILE *t;

    caption_queue_text(s, 0x28, 0x1A0);
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x21;
    t->y0 = 0x19A;
    t->w = 0xFE;
    t->h = 0x42;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0; /* then black */
    t->r0 = 0; t->g0 = 0; t->b0 = 0;
    t->code &= ~2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x20;
    t->y0 = 0x198;
    t->w = 0x100;
    t->h = 0x46;
    t->code &= ~2;
    t->r0 = 0xA0; t->g0 = 0xC0; t->b0 = 0xA0;
    addPrim(OTP + 2, t);
    menu_tile_count++;
}
#endif

/* Allocates and fills the mission select map's primitives: the two gauge
   quads at msel_gauge_prims, the 256 grid quads per buffer at msel_grid_quads and the
   22 marker quads per buffer at msel_marker_quads. */
void msel_init_prims(void)
{
    POLY_FT4 *p;
    int i, j;

    msel_gauge_prims = (void *)sys_heap_alloc(0x50);
    for (i = 0; i < 2; i++) {
        p = msel_gauge_prims + i;
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C606060;
        p->clut = 0x7951;
        p->tpage = 0x1C;
        p->x0 = 0x10;
        p->y0 = 0x104;
        p->x1 = 0x18;
        p->y1 = 0x104;
        p->x2 = 0x10;
        p->y2 = 0x198;
        p->x3 = 0x18;
        p->y3 = 0x198;
        p->u0 = 0x0;
        p->v0 = 0xC8;
        p->u1 = 0x0;
        p->v1 = 0xC0;
        p->u2 = 0x4A;
        p->v2 = 0xC8;
        p->u3 = 0x4A;
        p->v3 = 0xC0;
    }

    for (i = 0; i < 2; i++) {
        msel_grid_quads[i] = (void *)sys_heap_alloc(0x2800);
        for (j = 0; j < 0x100; j++) {
            int t, v, w;

            p = msel_grid_quads[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C606060;
            p->clut = 0x7810;
            p->tpage = 0x85;

            t = j & 0xF;
            v = j & -0x10;
            w = (t << 4) + 0xF;

            p->u0 = t << 4;
            p->v0 = v;
            p->u1 = w;
            p->v1 = v;
            p->u2 = t << 4;
            p->v2 = v + 0xF;
            p->u3 = w;
            p->v3 = v + 0xF;
        }
    }

    for (i = 0; i < 2; i++) {
        msel_marker_quads[i] = (void *)sys_heap_alloc(0x370);
        for (j = 0; j < 0x16; j++) {
            p = msel_marker_quads[i] + j;
            setTagLen(p, 9);
            p->clut = 0x7950;
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x8;
            SetSemiTrans(p, 0);
            p->u0 = 0x10;
            p->v0 = 0x0;
            p->u1 = 0x1F;
            p->v1 = 0x0;
            p->u2 = 0x10;
            p->v2 = 0xF;
            p->u3 = 0x1F;
            p->v3 = 0xF;
        }
    }
}

/* ALIAS: cam_view_at is cleared through its own symbol and copied
   through a cached address. */
PART_ASM_NAME(int, bd208, "cam_view_at", &cam_view.at.vx);

/* Sets up the ground grid: allocates the 17 rows of 17 vertices at
   msel_grid_rows (x from -0x800 in steps of 0x100, z = (8 - row) << 8), clears
   the vectors at cam_view_eye and cam_view_at, and starts both camera moves
   towards the point msel_points[msel_choice_missions], the first one at count 1. */
void msel_grid_init(void)
{
    VECTOR v;
    Vec2s *q;
    int i, j, a, y;
    char *w;
    int *p;

    msel_points = (Vec2s *)msel_map_data;
    msel_place_names = (char *)msel_map_data + 0x88;

    for (i = 0; i < 17; i++) {
        msel_grid_rows[i] = sys_heap_alloc(0x88);
    }

    i = 0;
    do {
        j = 0;
        a = (8 - i) << 8;
        y = -0x800;
        do {
            w = msel_grid_rows[i] + j * 8;
            j++;
            ((SVECTOR *)w)->vx = y;
            y += 0x100;
            ((SVECTOR *)w)->vy = 0;
            ((SVECTOR *)w)->vz = a;
        } while (j < 17);
        i++;
    } while (i < 17);

    p = &cam_view.eye.vx;
    p[0] = 0;
    cam_view.eye.vy = -0x1F40;
    cam_view.eye.vz = 0;
    bd208[0] = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    cam_view.roll = 0;

    q = (Vec2s *)(msel_choice_missions[0] * 4 + (intptr_t)msel_points);
    msel_view = 0;
    v.vx = q->x;
    v.vy = 0;
    v.vz = q->z;

    menu_cam.c[1].from = *(V16 *)&cam_view.at;
    menu_cam.c[1].to = *(V16 *)&v;
    menu_cam.c[1].count = 1;
    menu_cam.c[0].from = *(V16 *)p;
    menu_cam.c[0].to = *(V16 *)&v;
    menu_cam.c[0].count = 1;
    menu_cam.c[0].to.w[1] -= 0x640;
    menu_cam.c[0].to.w[2] -= 0x708;
}

/* Draws the 16x16 ground grid: while msel_grid_reveal is 0x100 it steps the two
   camera moves (menu_cam.c[1].from towards menu_cam.c[1].to, menu_cam.c[0].from towards menu_cam.c[0].to,
   over 20 frames) into cam_view, eases the geometry offset, projects the
   17x17 vertices at msel_grid_rows and links each on-screen quad of msel_grid_quads
   into the ordering table by its mean depth. Below 0x100 each quad's width
   is scaled by (2 * msel_grid_reveal - index) / 16, clamped to 0..1. The
   quads are POLY_FT4 of texture page 133 (tpage 0x85); the line grid over
   the page is the 34 LINE_F2 records of msel_lines_init, and the briefing's
   flat quads are brief_trail_draw's. */
void msel_grid_draw(void)
{
    int unused[8]; /* FAKE(pad): frame size */
    Pair2 sxy[17][17];
    int z[17][17];
    VECTOR tmp;
    int p, flag;
    int i, j;
    u32 *ot;

    if (msel_grid_reveal == 0x100) {
        {
        int *c = &menu_cam.c[1].count;
        if (menu_cam.c[1].count > 0) {
            if (menu_cam.c[1].count >= 20) {
                *(V16 *)&cam_view.at = menu_cam.c[1].to;
                *c = 0;
                menu_cam.dist = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.at = tmp;
                *c = *c + 1;
            }
        }
        }
        {
        int *c = &menu_cam.c[0].count;
        if (menu_cam.c[0].count > 0) {
            if (menu_cam.c[0].count >= 20) {
                *(V16 *)&cam_view.eye = menu_cam.c[0].to;
                *c = 0;
                menu_cam.dist = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.eye = tmp;
                *c = *c + 1;
            }
        }
        }
    }
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);
    SetGeomScreen(0xC0);
    if (msel_state == 6) {
        if (msel_ofs_x > 0x78)
            msel_ofs_x -= 2;
        if (msel_ofs_y < 0x140)
            msel_ofs_y += 2;
    } else if (msel_grid_reveal == 0x100) {
        if (msel_ofs_x < 0xB4)
            msel_ofs_x += 2;
        if (msel_ofs_x > 0xB4)
            msel_ofs_x -= 2;
        if (msel_ofs_y > 0x10E)
            msel_ofs_y -= 2;
    } else {
        msel_ofs_x = 0xA0;
        msel_ofs_y = 0x140;
    }
    SetGeomOffset(msel_ofs_x, msel_ofs_y);
    for (j = 0; j < 17; j++)
        for (i = 0; i < 17; i++)
            z[j][i] = RotTransPers((SVECTOR *)(msel_grid_rows[j] + i * 8), (int *)&sxy[j][i], (long *)&p, (long *)&flag);

    ot = ((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 3;
    for (j = 0; j < 256; j++) {
        int d;
        POLY_FT4 *q;
        int x = j & 15;
        int y = j >> 4;
        if (msel_grid_reveal == 0)
            break;
        q = msel_grid_quads[disp_buf] + j;
        if (!(((u16)sxy[y][x].x < 0x141 && sxy[y][x].y < 0x1E1)
              || ((u16)sxy[y][x + 1].x < 0x141 && sxy[y][x + 1].y < 0x1E1)
              || ((u16)sxy[y + 1][x].x < 0x141 && sxy[y + 1][x].y < 0x1E1)
              || ((u16)sxy[y + 1][x + 1].x < 0x141 && sxy[y + 1][x + 1].y < 0x1E1)))
            continue;
        if (msel_grid_reveal < 0x100) {
            int dx, dy;
            int t = msel_grid_reveal * 2 - j;
            if (t > 16)
                t = 16;
            if (t < 0)
                t = 0;
            dx = sxy[y + 1][x + 1].x - sxy[y][x].x;
            dx = dx * t >> 4;
            dy = sxy[y + 1][x + 1].y - sxy[y][x].y;
            if (msel_grid_reveal - 0x60 < j / 2)
                dy = dy / 2;
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x].x + dx;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y][x].y + dy;
            q->x3 = sxy[y + 1][x].x + dx;
            q->y3 = sxy[y][x + 1].y + dy;
        } else {
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x + 1].x;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y + 1][x].y;
            q->x3 = sxy[y + 1][x + 1].x;
            q->y3 = sxy[y + 1][x + 1].y;
        }
        d = (z[y][x] + z[y][x + 1] + z[y + 1][x] + z[y + 1][x + 1]) >> 2;
        if ((u32)(d - 2) < 0x7FC)
            addPrim(ot + d, q);
    }
    if (msel_grid_reveal == 0x100) {
        msel_draw_route();
        if (msel_state != 6)
            msel_draw_place_names();
    }
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Screen position of map point idx (msel_points[idx], 100 above the
   ground) under the map camera; with n >= 0 also draws marker model
   mmdl_models[n + 9] there. */
/* Screen position of map point idx (msel_points[idx], 100 above the
   ground) under the map camera; with n >= 0 also draws marker model
   mmdl_models[n + 9] there. */
Pair2 *msel_project_point(Pair2 *out, int idx, int n)
{
    int a;
    int b;
    short proj[8];
    SVECTOR sv;
    VECTOR vec;
    int *m;
    int *t;

    m = &cam_view.eye.vx;
    t = m - 8;

    sv.vx = msel_points[idx].x;
    sv.vy = -100;
    sv.vz = msel_points[idx].z;

    vec.vx = m[0] - msel_points[idx].x;
    vec.vy = cam_view.eye.vy;
    vec.vz = cam_view.eye.vz - msel_points[idx].z;

    cam_set_eye(t, (int *)&vec);
    SetTransMatrix((MATRIX *)t);
    SetRotMatrix((MATRIX *)t);

    if (n >= 0)
        mmdl_render_f((unsigned char *)(mmdl_models[n + 9]));

    cam_set_eye(t, m);
    SetTransMatrix((MATRIX *)t);
    SetRotMatrix((MATRIX *)t);

    RotTransPers((SVECTOR *)(&sv), (int *)proj, (long *)&a, (long *)&b);

    *out = *(Pair2 *)proj;
    return out;
}

#define OT_8008AC28 ((u32 *)((char *)((DispSlot *)disp_cur_slot)->ot[disp_buf]))
#define EMIT_8008AC28() \
    poly = menu_line_prims[disp_buf] + menu_line_count; \
    poly->x0 = prev.x; \
    poly->y0 = prev.y; \
    poly->x1 = cur.x; \
    poly->y1 = cur.y; \
    poly->r0 = 0xFF; \
    poly->g0 = 0; \
    poly->b0 = 0; \
    addPrim(OT_8008AC28 + 3, poly); \
    menu_line_count = menu_line_count + 1

/* Draws the route of the missions flown on the map. Links a red LINE_F2
 * between each two consecutive points of the list at
 * save_slot_rec + 0x5C (positions from msel_project_point), then, unless msel_state
 * is 6, one more to the point of a msel_choice_missions entry, and calls msel_draw_mission_info. */
int msel_draw_route(void)
{
    Pair2 cur;
    Pair2 prev;
    int i;
    int n;
    int flag;
    LINE_F2 *poly;
    int k;
    int idx;

    msel_route_len = game_state->stage;
    n = 0;
    for (i = 0; i < msel_route_len; i++) {
        if (save_slot_rec->stage_mission[i] == 0xFF)
            continue;
        flag = 1;
        if (msel_state == 6)
            flag = (i != rec_log_stage);
        msel_project_point(&cur, save_slot_rec->stage_mission[i], flag);
        if (n != 0) {
            EMIT_8008AC28();
        }
        prev = cur;
        n++;
    }
    if (msel_state != 6) {
        if (msel_choice_count == 2) {
            if (msel_choice == 1) {
                k = 1;
                idx = 0;
            } else {
                k = 0;
                idx = 1;
            }
            msel_project_point(&cur, msel_choice_missions_v[idx], 1);
        } else {
            k = 0;
        }
        msel_project_point(&cur, msel_choice_missions_v[k], -((frame_counter & 0x10) != 0));
        if (n != 0) {
            EMIT_8008AC28();
        }
        if (msel_state != 6)
            msel_draw_mission_info();
    }
    FELL_OFF(0);
}

/* Draws the selected mission's name and number: a text line from the
   mission name table msel_mission_names and a number scaled from
   msel_mission_rewards, both for the entry menu_mission, and queues a black
   semi-transparent tile behind them as wide as the longer of the two. */
void msel_draw_mission_info(void)
{
    int a, b;
    u32 t;
    char buf[16];
    TILE *sp;

    menu_font = 4;
    menu_font_clut = 6;
    menu_font_prop = 1;
    a = menu_print(((char **)msel_mission_names)[menu_mission], 0x9C, 0x124);
    menu_font_prop = 0;

    fmt_int_right(*(unsigned char *)(msel_mission_rewards + menu_mission) * 1000, buf, 9);

    b = menu_print(buf, 0x9C, 0x148);
    if (a < b)
        a = b;

    sp = menu_tile_prims[disp_buf] + menu_tile_count;
    sp->x0 = 0x98;
    sp->y0 = 0x11C;
    sp->w = a + 8;
    sp->r0 = 0;
    sp->g0 = 0;
    sp->b0 = 0;
    sp->code = sp->code | 2;
    sp->h = 0x40;

    t = getaddr(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 1);
    menu_font_clut = 0;
    menu_font = 1;
    setaddr(sp, t);
    setaddr(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 1, sp);
    menu_tile_count = menu_tile_count + 1;
}

/* Projects the place-name records at msel_place_names (x, z, text) with the map
   camera and queues the names that land inside the map area. */
void msel_draw_place_names(void)
{
    PlaceNameProj local;
    int count;
    int i;
    unsigned short *p;

    menu_font = 0;
    menu_font_clut = 6;
    count = *(int *)((char *)msel_map_data + 0x84);
    menu_font_prop = 1;
    for (i = 0; i < count; i++) {
        p = (unsigned short *)(i * 0x18 + (intptr_t)msel_place_names);
        local.in0 = p[0];
        local.in1 = 0;
        local.in2 = p[1];
        cam_apply(&cam_view, (intptr_t)&cam_view.eye);
        RotTransPers((SVECTOR *)&local.in0, (int *)&local.outx, (long *)&local.r30, (long *)&local.r34);
        if ((unsigned)(local.outy - 200) < 201
            && (unsigned)(local.outx - 24) < 137) {
            menu_print(msel_place_names + i * 0x18 + 4,
                          (short)local.outx, (short)local.outy);
        }
    }
    menu_font_clut = 0;
    menu_font = 1;
}

/* Starts the 34 grid line records at menu_line_recs moving to the projected
   ends of the ground grid's rows and columns: records 0 to 16 go to the projected
   x of the grid's points, records 17 to 33 to their projected y plus 80. Records 8
   and 28 are started. */
void msel_lines_init(void)
{
    unsigned short xy[4];
    int w;
    int h;
    int i;
    int off;

    cam_apply(&cam_view,
                  (intptr_t)&cam_view.eye);
    SetGeomScreen(0xC0);

    for (i = 0, off = 0; i < 0x11; i++, off += 0x24) {
        RotTransPers((SVECTOR *)(msel_grid_rows[0] + i * 8), (int *)xy, (long *)&w, (long *)&h);

        ((MenuLine *)(off + (intptr_t)menu_line_recs))->layer = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->r = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->g = 3;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->b = 0;

        {
            MenuLine *p = (MenuLine *)(off + (intptr_t)menu_line_recs);

            p->from_x0 = p->x0;
            p->from_x1 = p->x1;
            p->from_y0 = p->y0;
            p->from_y1 = p->y1;
            p->to_x0 = xy[0];
            p->to_x1 = xy[0];
            p->step = 0;
        }
    }

    for (i = 0, off = 0x264; i < 0x11; i++, off += 0x24) {
        RotTransPers((SVECTOR *)(msel_grid_rows[i]), (int *)xy, (long *)&w, (long *)&h);

        ((MenuLine *)(off + (intptr_t)menu_line_recs))->layer = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->r = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->g = 3;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->b = 0;

        {
            MenuLine *p = (MenuLine *)(off + (intptr_t)menu_line_recs);

            p->from_x0 = p->x0;
            p->from_x1 = p->x1;
            p->from_y0 = p->y0;
            p->from_y1 = p->y1;
            p->to_y0 = xy[1] + 0x50;
            p->to_y1 = xy[1] + 0x50;
            p->step = 0;
        }
    }

    ((MenuLine *)menu_line_recs)[8].step = 1;
    ((MenuLine *)menu_line_recs)[28].step = 1;
    SetGeomScreen(0x180);
}

/* Steps the 34 grid line records (menu_line_update), starting each next one
   as the one before arrives; returns 1 once all have stopped while the camera
   mode msel_cam_mode is 1. */
int msel_lines_step(void)
{
    int i;
    int ofs;
    int sum;
    int one;

    sum = 0;
    i = 0;
    one = 1;
    ofs = 0;

top:
    if (((MenuLine *)(ofs + (intptr_t)menu_line_recs))->step == 4) {
        if (i != 0x10 && ((MenuLine *)(ofs + (intptr_t)menu_line_recs))[2].step == 0)
            ((MenuLine *)(ofs + (intptr_t)menu_line_recs))[1].step = one;

        if (i != 0 && i != 0x11 &&
            ((MenuLine *)(ofs + (intptr_t)menu_line_recs))[-2].step == 0)
            ((MenuLine *)(ofs + (intptr_t)menu_line_recs))[-1].step = 1;

        if (i == one)
            ((MenuLine *)menu_line_recs)->step = 1;

        if (i == 0x12)
            ((MenuLine *)menu_line_recs)[17].step = 1;
    }

    {
        u8 c;

        c = ((MenuLine *)(ofs + (intptr_t)menu_line_recs))->g;
        if (c >= 4)
            ((MenuLine *)(ofs + (intptr_t)menu_line_recs))->g = c - 1;
    }

    menu_line_update(menu_line_recs + ofs);

    i++;
    sum += ((MenuLine *)(ofs + (intptr_t)menu_line_recs))->step;
    ofs += 0x24;

    if (i < 0x22)
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while hoists (12 bytes more)) */

    if (sum == 0)
        return msel_cam_mode == 1;
    return 0;
}

/* Resets the 34 records at menu_line_recs: two rows of 17, positioned 30 and 60
   apart around the middle one, with the middle record of each row flagged.
   Across, that is x = -80 to 400 about the centre at 160, wider than the
   320-pixel screen; menu_line_update draws only the lines that fall on it. */
void msel_lines_reset(void)
{
    int i;
    int j;
    MenuLine *base UNSET_INIT(0);

    for (i = 0; i < 17; i++) {
        ((MenuLine *)menu_line_recs)[i].layer = 0;
        ((MenuLine *)menu_line_recs)[i].r = 0;
        ((MenuLine *)menu_line_recs)[i].g = 3;
        ((MenuLine *)menu_line_recs)[i].b = 0;
        ((MenuLine *)menu_line_recs)[i].to_x0 = 0xA0 - (8 - i) * 30;
        ((MenuLine *)menu_line_recs)[i].to_x1 = 0xA0 - (8 - i) * 30;
        ((MenuLine *)menu_line_recs)[i].step = 0;
        ((MenuLine *)menu_line_recs)[i].from_x0 = ((MenuLine *)menu_line_recs)[i].x0;
        ((MenuLine *)menu_line_recs)[i].from_x1 = ((MenuLine *)menu_line_recs)[i].x1;
        ((MenuLine *)menu_line_recs)[i].from_y0 = ((MenuLine *)menu_line_recs)[i].y0;
        ((MenuLine *)menu_line_recs)[i].from_y1 = ((MenuLine *)menu_line_recs)[i].y1;
    }

    for (i = 0, j = 17; i < 17; i++, j++) {
        ((MenuLine *)menu_line_recs)[j].layer = 0;
        ((MenuLine *)menu_line_recs)[j].r = 0;
        ((MenuLine *)menu_line_recs)[j].g = 3;
        ((MenuLine *)menu_line_recs)[j].b = 0;
        base = (MenuLine *)menu_line_recs;
        base[j].to_y0 = 0xF0 - (8 - i) * 60;
        base[j].to_y1 = 0xF0 - (8 - i) * 60;
        base[j].from_x0 = base[j].x0;
        base[j].from_x1 = base[j].x1;
        base[j].from_y0 = base[j].y0;
        base[j].from_y1 = base[j].y1;
        base[i].step = 0;
    }

    base[8].step = 1;
    base[25].step = 1;
}

/* Briefing screen setup. Resets the per-run state: clears and sets a run of globals, takes the
   entry msel_choice_data[msel_choice] and the record for menu_mission, and picks
   brief_menu_count from bit 0x400 of the settings word. */
void brief_init(void)
{
    char *t;

    menu_page_new = 0;
    sys_heap_used = menu_screen_heap_mark;
    t = msel_choice_data[msel_choice];
    game_state->mission = menu_mission;
    game_state->wingman = -1;
    game_state->wingman_ac = -1;
    game_state->wingman_order = -1;
    brief_choice = msel_choice;
    brief_data = t;
    menu_targets = (unsigned char *)menu_mission_targets(menu_mission);
    menu_title = 1;
    if (brief_mode != 0)
        brief_mode = 1;
    brief_frames = 0;
    brief_text_state = 0;
    brief_page = 0;
    brief_caption_index = 0;
    brief_page_timer = 0;
    brief_caption_timer = 0;
    brief_pages = ((BriefHead *)brief_data)->page_count;
    brief_caption_count = ((BriefHead *)brief_data)->caption_count;
    if (game_state->flags & 0x400)
        brief_menu_count = 3;
    else
        brief_menu_count = 2;
    brief_mode_new = 1;
    brief_view_setup = 1;
    brief_bg = 8;
    menu_wipe_tick = -1;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of both briefing entries' captions: the count at
   word 1, the 0x28-byte captions from 0x908. */
void brief_load_captions(void)
{
    int i, j;

    for (i = 0; i < 2; i++)
        for (j = 0; j < *(int *)(msel_choice_data[i] + 4); j++)
            caption_glyphs_load((unsigned char *)(msel_choice_data[i] + 0x908 + j * 0x28));
}
#endif

/* Briefing screen (menu screen 4): sets up on entry, then runs the text
   pages, the Take Off / Information / Exit menu or the target information
   view by brief_mode. */
void brief_frame(void) {
    if (menu_page_new == 1) {
        brief_init();
    }
    SetGeomScreen(0x180);
    switch (brief_mode) {
    case 0:
        brief_text_frame();
        break;
    case 2:
        brief_info_frame();
        break;
    case 1:
    default:
        brief_menu_frame();
        break;
    }
    menu_draw_bg(brief_bg);
    brief_frames = brief_frames + 1;
    SetGeomScreen(0x180);
}

/* Starts the briefing text: the narration stream for the chosen mission
   (cdq_stream_ctl), and text box entry 0 on the first page at
   brief_data + 8. */
void brief_text_init(void)
{
    Win *p;
    Win *e;
    unsigned short va;

    cdq_stream_ctl(1, 0, brief_choice + 3);

    brief_mode_new = 0;
    win_active = 0;

    win_recs->mode = 0;
    win_recs->state = 3;

    e = (Win *)(*(unsigned char *)&msel_option_cursor * sizeof(Win) + (intptr_t)win_recs);
    p = win_recs;

    p->x = p->from_x = e->x;
    p->y = p->from_y = e->y;
    p->w = p->from_w = e->w;
    va = e->h;

    p->to_x = 0x14;
    p->to_y = 0x28;
    p->to_w = 0x118;
    p->text_dx = p->text_dy = 0xC;
    p->to_h = 0x58;
    p->step = 0;
    p->clut = 0;
    p->h = p->from_h = va;

    win_recs->font_on = 0;

    p = win_recs;
    p->text_mode = -1;
    p->text_pos = 0;
    p->text = brief_data + 8;
    p->bright = 0xA;

    brief_trail_on = 1;
    brief_path = brief_data + USA_FRG(0x3500, 0x3A40);

    brief_path_start();
}

/* Briefing text pages, per frame (text at brief_data + 8, 0x90 bytes a
   page). Steps the win_recs page: advances the brief_page_timer/brief_page and
   brief_caption_timer/brief_caption_index counters, runs brief_open_frame or brief_view_frame by
   brief_text_state and acts on the pad_pressed and pad_repeat bits.
   France, Germany and Japan also print caption brief_caption_index (0x90 bytes each,
   0x28 in Japan, from brief_data + 0x908), and the pad steps through those
   instead. */
void brief_text_frame(void)
{
    int t;
    int v;


    if (brief_mode_new == 1) {
        brief_text_init();
    }

    if (cdq_get_stream_index() == -1) {
        cdq_stream_ctl(1, 1, 1);
    }

    win_count = 1;
    MENU_CAPTION((char *)(brief_data + 0x908 + brief_caption_index * USA_JPN(0x90, 0x28)));
    if (MB->text_mode == 1) {
        if (brief_page < brief_pages - 1) {
            brief_page_timer++;
        }
    }

    if (brief_caption_index < brief_caption_count - 1) {
        menu_draw_arrow(2, 0x12C, 0x1C0);
        brief_caption_timer++;
    }

    if (brief_page_timer == (brief_text_durations[menu_mission] / 2 + 0x78) / brief_pages) {
        brief_page_timer = 0;
        brief_page++;
        t = brief_page * 0x90 + 8;
        MB->text_mode = 0;
        MB->text_pos = 0;
        MB->text = brief_data + t;
    }

    if (brief_caption_timer == brief_text_durations[menu_mission] / brief_caption_count) {
        brief_caption_timer = 0;
        brief_caption_index++;
    }

    if (brief_text_state == 0) {
        brief_text_state = brief_open_frame();
    } else if (brief_text_state == 1) {
        brief_view_frame();
    }

    if (brief_text_state == 1) {
        if (MB->text_mode < 0) {
            MB->text_mode = 0;
        }

        v = brief_text_state;
        if (v == 1) {
#ifdef HAS_CAPTION
            if ((pad_pressed & 0x4000000) ? brief_caption_index == brief_caption_count - 1
                                         : (pad_pressed & 0x2000000) != 0) {
#else
            if ((pad_pressed & 0x4000000) ? brief_page == brief_pages - 1
                                         : (pad_pressed & 0x2000000) != 0) {
#endif
                do { /* FAKE(block): doubles the weight of v, which then takes a0 before the earlier brief_text_state load; without it the two swap a0/a1 (5 words) */
                msel_option_cursor = 0;
                brief_mode_new = v;
                brief_mode++;
                menu_snd_queue |= 2;
                } while (0);
            }
                if (pad_repeat & 0x4000000) {
#ifdef HAS_CAPTION
                    if (brief_caption_index < brief_caption_count - 1) {
                        brief_caption_index++;
                        brief_caption_timer = 0;
                        menu_snd_queue |= 0x80;
                    }
#else
                    Win *p = win_recs;

                    if (p->text_mode == 1) {
                        if (brief_page < brief_pages - 1) {
                            int u;
                            brief_page++;
                            u = brief_page * 0x90 + 8;
                            p->text_mode = 0;
                            p->text_pos = 0;
                            brief_page_timer = 0;
                            p->text = brief_data + u;
                            menu_snd_queue |= 0x80;
                        }
                    } else {
                        p->text_mode = 1;
                        brief_page_timer = 0;
                        menu_snd_queue |= 0x80;
                    }
#endif
                }
        }
    }

    if (pad_pressed & 0x8000000) {
        if (!(game_state->flags & 0x400)) {
            menu_page_step = -1;
        }
        menu_page_new = 1;
        menu_snd_queue |= 4;
    }
}

/* Sets up the briefing menu: "Take Off", "Information" and "Exit"
   (str_take_off, str_information, str_exit). Entries 0-2 of the win_recs
   records: state bytes in a loop,
   then fixed positions and sizes, entries 1 and 2 copying entry 0's
   position. */
void brief_menu_init(void)
{
    Win *p, *q, *r, *s;
    int i;

    brief_mode_new = 0;
    win_active = 0;

    for (i = 0; i < 3; i++) {
        win_recs[i].state = 4;
        win_recs[i].bright = 0xB;
        p = EN(i);
        p->font_on = 0;
        p->step = 0;
        q = EN(i);
        q->clut = 7;
        q->text_dy = 0xC;
        q->text_dx = 0xC;
        r = EN(i);
        r->text_pos = 0;
        r->text_mode = 0;
    }

    p = &win_recs[0];
    p->to_x = 0x14;
    p->to_y = 0x28;
    p->to_w = 0x50;
    p->to_h = 0x28;
    p->text = (char *)str_take_off;
    p[1].text_dx = 8;
    p[1].to_w = p[1].w = p[1].from_w = 0x50;
    p[1].to_h = p[1].h = p[1].from_h = 0x28;
    p[1].to_x = 0x78;
    p[1].to_y = 0x28;
    p->from_x = p->x;
    p->from_y = p->y;
    p->from_w = p->w;
    p->from_h = p->h;
    p[1].x = p[1].from_x = p->to_x;
    p[1].y = p[1].from_y = p->to_y;
    s = &win_recs[0];
    s[1].text = (char *)str_information;
    s[2].x = s[2].from_x = s->to_x;
    s[2].y = s[2].from_y = s->to_y;
    s[2].to_x = 0xDC;
    s[2].to_w = s[2].w = s[2].from_w = 0x50;
    s[2].to_y = s[2].to_h = s[2].h = s[2].from_h = 0x28;
    s[2].text = (char *)"Exit";
}

/* Briefing menu, per frame: "Take Off" asks for request 9 and, after the
   wipe, steps to the support or the aircraft select screen; "Information"
   opens the target information view (brief_mode = 2); the third entry is
   shown only with bit 0x400 of the settings word.
   Flags the selected entry msel_option_cursor in the entry table, moves the
   selection on the up/down bits of pad_pressed and acts on a confirm. */
void brief_menu_frame(void)
{
    int i;
    int d78;
    unsigned char sel;

    if (brief_mode_new == 1)
        brief_menu_init();

    if (cdq_get_stream_index() != 1)
        cdq_stream_ctl(1, 1, 1);

    if (brief_path_key == ((BriefPathKey *)brief_path)->duration) {
        brief_trail_on = 0;
        brief_path = brief_data + USA_FRG(0x3900, 0x3B80);
        brief_path_start();
    }

    if (game_state->flags & 0x400)
        win_count = 3;
    else
        win_count = 2;

    for (i = 0; i < win_count; i++) {
        if (i == *(unsigned char *)&msel_option_cursor)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    if (menu_wipe_tick < 0) {
        brief_view_frame();
    } else {
        win_count = 1;
        brief_bg = -1;
        if (menu_wipe_step(1, 0x10) == 1) {
            if (*(int *)(brief_data + USA_FRG(0xC28, 0x1208)) == 0 || (save_slot_rec->wingman_down[0] != 0 && save_slot_rec->stage_mission[0] != 0))
                menu_page_step = 2;
            else
                menu_page_step = 1;
            menu_page_new = 1;
            brief_trail_on = 0;
            brief_path = brief_data + USA_FRG(0x3900, 0x3B80);
        }
    }

    if (menu_wipe_tick < 0) {
        unsigned char c = *(unsigned char *)&msel_option_cursor;
        if (c != 0 && (pad_pressed & 0x800000)) {
            msel_option_cursor = c - 1;
            menu_snd_queue |= 1;
        } else {
            unsigned char d = *(unsigned char *)&msel_option_cursor;
            if (d < brief_menu_count - 1 && (pad_pressed & 0x1000000)) {
                msel_option_cursor = d + 1;
                menu_snd_queue |= 1;
            }
        }
    }

    d78 = pad_pressed;
    if (d78 & 0x6000000) {
        sel = *(unsigned char *)&msel_option_cursor;
        if (sel == 0) {
            if (menu_wipe_tick < 0) {
                menu_page_step = 9;
                menu_snd_queue |= 0x20;
            }
        } else if (sel == 1) {
            brief_mode = 2;
            brief_mode_new = sel;
            menu_snd_queue |= 2;
        } else if (sel == 2) {
            sys_mode_done = 1;
            sys_next_mode = sel;
            snd_play(2, 0x54, 0x54);
        }
    } else if (d78 & 0x8000000) {
        if (menu_wipe_tick < 0) {
            menu_page_step = -1;
        }
        menu_page_new = 1;
        menu_snd_queue |= 4;
    }
}

/* Target information view setup (briefing "Information").
   Sets up entity 0's box and text fields, finds the first of the 0x40-byte
   records at brief_data + USA_FRG(0x12FC, 0x183C) whose flag byte has the bit of the current
   slot (index left in brief_point_index), and places both camera moves from the
   record's three shorts and the positions at cam_view_eye and cam_view_at. */
void brief_info_init(void)
{
    int idx;
    int mask;
    unsigned char *rec;
    int s38, s3A, s3C;
    unsigned short w30, w32, w34, w36;
    Win *p;
    Win *q;

    idx = save_slot_rec->level;
    brief_mode_new = 0;
    brief_trail_on = 0;
    win_active = 0;
    win_recs->mode = 1;
    win_recs->state = 3;

    p = win_recs;
    w30 = p[1].x;
    w32 = p[1].y;
    w34 = p[1].w;
    w36 = p[1].h;
    p->to_x = 0xDC;
    p->to_y = 0x28;
    p->clut = 3;
    p->text_dx = 8;
    p->step = 0;
    p->from_x = w30;
    p->x = w30;
    p->from_y = w32;
    p->y = w32;
    p->from_w = w34;
    p->w = w34;
    p->to_w = w34;
    p->from_h = w36;
    p->h = w36;
    p->to_h = w36;

    win_recs->text_dy = 0xC;
    win_recs->font_on = 0;

    q = win_recs;
    q->text_pos = 0;
    q->text = (char *)str_information_title;
    q->text_mode = 0;
    q->bright = 0xA;

    mask = 1 << idx;
    brief_labels_on = 1;
    brief_point_index = 0;
    rec = (unsigned char *)brief_data + USA_FRG(0x12FC, 0x183C);
    while ((*rec & mask) == 0) {
        brief_point_index = brief_point_index + 1;
        rec = (unsigned char *)brief_data + USA_FRG(0x12FC, 0x183C) + (brief_point_index << 6);
    }

    menu_cam.c[1].from.w[0] = cam_view.at.vx + brief_map_ox;
    menu_cam.c[1].from.w[1] = cam_view.at.vy;
    menu_cam.c[1].from.w[2] = brief_map_oz - cam_view.at.vz;
    s38 = ((BriefPoint *)rec)->x;
    menu_cam.c[1].to.w[0] = s38;
    s3A = ((BriefPoint *)rec)->y;
    menu_cam.c[1].to.w[1] = s3A;
    s3C = ((BriefPoint *)rec)->z;
    menu_cam.c[1].to.w[2] = s3C;
    menu_cam.c[0].from.w[0] = cam_view.eye.vx + brief_map_ox;
    menu_cam.c[0].from.w[1] = cam_view.eye.vy;
    menu_cam.c[0].from.w[2] = brief_map_oz - cam_view.eye.vz;
    menu_cam.c[0].to.w[0] = s38;
    menu_cam.c[0].to.w[1] = s3A - 0x258;
    menu_cam.c[0].to.w[2] = s3C + 0x190;
    menu_cam.c[1].count = 1;
    menu_cam.c[0].count = 1;

    brief_info_panel_init();
}

/* Sets up the information panel record menu_boxes[0] (type 6, opening,
   fixed rectangle). */
void brief_info_panel_init(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->flags = 6;
    p->state = 1;
    q = menu_boxes;
    q->kind = 1;
    q->tx = 0x38;
    q->ty = 0x60;
    q->tw = 0x44;
    q->timer = 0;
    q->x = 0;
    q->sx = 0;
    q->y = 0;
    q->sy = 0;
    q->w = 0;
    q->sw = 0;
    q->h = 0;
    q->sh = 0;
    q->th = 0x74;
}

/* Target information view, per frame: shows the record's name, rank text
   (ROOKIE, VETERAN, ACE, TOP GUN by save_slot_rec[0]) and type label (TARGET,
   ENEMY, GUARD, HOLD FIRE, FRIEND by its byte 1).
   On input moves brief_point_index up or down to the next
   record (of the count at brief_data + 0x12F8) that is not 0x55 and has the
   current bit set, then starts and steps the 20-frame interpolations
   towards its position. */
void brief_info_frame(void) {
    /* ALIAS: The vectors at cam_view_eye and cam_view_at_y seen sized (small data) in
       this function only; the rest of the unit reaches them unsized. */
    PART_ASM_NAME_N(int, bd1f8, 2, "cam_view_eye", &cam_view.eye.vx);
    PART_ASM_NAME_N(int, bd20c, 1, "cam_view_at_y", &cam_view.at.vy);
    VECTOR tmp;
    unsigned char found = 0;
    unsigned char moving = 0;
    int m;
    unsigned char *r;
    unsigned char *q;

    m = 1 << save_slot_rec->level;
    if (brief_mode_new == 1) {
        brief_info_init();
    }
    win_count = 1;
    if (pad_pressed & 0x5000000) {
        menu_snd_queue |= 0x80;
        STEP_UP();
        while (q[USA_FRG(0x12FD, 0x183D)] == 0x55 || !(q[USA_FRG(0x12FC, 0x183C)] & m)) {
            STEP_UP();
        }
        found = 1;
    } else if (pad_pressed & 0x800000) {
        menu_snd_queue |= 0x80;
        STEP_DOWN();
        while (q[USA_FRG(0x12FD, 0x183D)] == 0x55 || !(q[USA_FRG(0x12FC, 0x183C)] & m)) {
            STEP_DOWN();
        }
        found = 1;
    }
    r = (unsigned char *)brief_data + (brief_point_index * 64 + USA_FRG(0x12FC, 0x183C));
    if (found == 1) {
        int x, y, z;
        menu_cam.c[1].from.w[0] = cam_view.at.vx + brief_map_ox;
        menu_cam.c[1].from.w[1] = bd20c[0];
        menu_cam.c[1].from.w[2] = brief_map_oz - cam_view.at.vz;
        menu_cam.c[1].to.w[0] = x = ((BriefPoint *)r)->x;
        menu_cam.c[1].to.w[1] = y = ((BriefPoint *)r)->y;
        menu_cam.c[1].to.w[2] = z = ((BriefPoint *)r)->z;
        menu_cam.c[0].from.w[0] = bd1f8[0] + brief_map_ox;
        menu_cam.c[0].from.w[1] = bd1f8[1];
        menu_cam.c[0].from.w[2] = brief_map_oz - bd1f8[2];
        menu_cam.c[0].to.w[0] = x;
        menu_cam.c[0].to.w[1] = y - 600;
        menu_cam.c[0].to.w[2] = z + 400;
        menu_cam.c[1].count = found;
        menu_cam.c[0].count = found;
    }
    {
        int *c = &menu_cam.c[1].count;
        if (menu_cam.c[1].count > 0) {
            moving = 1;
            if (menu_cam.c[1].count >= 20) {
                *(V16 *)&cam_view.at = menu_cam.c[1].to;
                *c = 0;
                menu_cam.dist = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.at = tmp;
                *c = *c + 1;
            }
        }
    }
    {
        int *c = &menu_cam.c[0].count;
        if (menu_cam.c[0].count > 0) {
            moving = 1;
            if (menu_cam.c[0].count >= 20) {
                *(V16 *)&cam_view.eye = menu_cam.c[0].to;
                *c = 0;
                menu_cam.dist = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                *(VECTOR *)bd1f8 = tmp;
                *c = *c + 1;
            }
        }
    }
    if (menu_boxes->state == 0) {
        menu_font_clut = 0;
        menu_font = 0;
        menu_print((char *)(r + 4), 0x1B, 0x32);
        menu_font = 0;
        if ((r + save_slot_rec->level)[0x34] == 0) {
            menu_print("ROOKIE", 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 1) {
            menu_print("VETERAN", 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 2) {
            menu_print("ACE", 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 3) {
            menu_print("TOP GUN", 0x1B, 0x80);
        }
        menu_font = 4;
        menu_print((char *)(r + 0x2C), 0x1B, 0x6C);
        menu_font = 0;
        if (r[1] == 'T') {
            menu_box_band(menu_boxes, 2, 4);
            menu_font_clut = -0x178;
            menu_print("TARGET", 0x1B, 0x4F);
        } else if (r[1] == 'E') {
            menu_box_band(menu_boxes, 2, 5);
            menu_font_clut = -0x174;
            menu_print("ENEMY", 0x1B, 0x4F);
        } else if (r[1] == 'G') {
            menu_box_band(menu_boxes, 2, 0);
            menu_font_clut = -0x175;
            menu_print("GUARD", 0x1B, 0x4F);
        } else if (r[1] == 'H') {
            menu_box_band(menu_boxes, 2, 0);
            menu_font_clut = -0x175;
            menu_print("HOLD FIRE", 0x1B, 0x4F);
        } else if (r[1] == 'F') {
            menu_box_band(menu_boxes, 2, -0x16E);
            menu_font_clut = -0x16C;
            menu_print("FRIEND", 0x1B, 0x4F);
        }
        if (found == 1) {
            menu_boxes->state = 3;
            menu_boxes->sx = menu_boxes->x;
            menu_boxes->sy = menu_boxes->y;
            menu_boxes->sw = menu_boxes->w;
            menu_boxes->sh = menu_boxes->h;
        }
    }
    menu_font = 1;
    if (!moving) {
        if (menu_page_switching == 0) {
            cam_orbit(&cam_view, -4, menu_cam.dist);
        }
    } else {
        int x = cam_view.at.vx;
        int z = cam_view.at.vz;
        int ox, oz;
        brief_map_cx = (x >> 7) - 8;
        brief_map_cz = (z >> 7) - 8;
        if (brief_map_cx < 0) brief_map_cx = 0;
        if (brief_map_cz < 0) brief_map_cz = 0;
        if (brief_map_cx >= 0x70) brief_map_cx = 0x6F;
        if (brief_map_cz >= 0x70) brief_map_cz = 0x6F;
        ox = (brief_map_cx + 8) << 7;
        oz = (brief_map_cz + 8) << 7;
        brief_map_ox = ox;
        brief_map_oz = oz;
        cam_view.at.vx = x - ox;
        cam_view.at.vz = oz - z;
        bd20c[0] = bd20c[0];
        bd1f8[0] = bd1f8[0] - ox;
        bd1f8[2] = oz - bd1f8[2];
        bd1f8[1] = bd1f8[1];
    }
    brief_view_frame();
    if (pad_pressed & 0xA000000) {
        menu_snd_queue |= 4;
        brief_info_exit();
    }
    menu_box_step(menu_boxes);
}

/* Leaves the target information view for the briefing menu. */
void brief_info_exit(void) { brief_mode_new = 1; brief_mode = 1; msel_option_cursor = 0; brief_path = brief_data + USA_FRG(0x3900, 0x3B80); brief_path_start(); menu_snd_queue |= 4; }

/* The briefing's and the support screen's data: its strings follow those of
   brief_info_frame. */
#if defined(REGION_EUROPE)
int brief_text_durations[33] = {
    0x462, 0x6FB, 0x90D, 0xA9D, 0xC0A, 0xB10, 0x85A, 0x837,
    0x7AA, 0x909, 0x9EA, 0x9D5, 0xA48, 0, 0x7EB, 0xAED,
    0xA50, 0, 0xC8A, 0, 0xB25, 0x915, 0xA00, 0xA0A,
    0xC28, 0x7AA, 0xA38, 0x848, 0x92D, 0x730, 0x818, 0x600,
    0x7AB,
};
#else
int brief_text_durations[33] = {
    0x543, 0x860, 0xADC, 0xCBC, 0xE73, 0xD46, 0xA06, 0x9DC,
    0x933, 0xAD8, 0xBE6, 0xBCC, 0xC56, 0, 0x980, 0xD1C,
    0xC60, 0, 0xF0C, 0, 0xD60, 0xAE6, 0xC00, 0xC0C,
    0xE96, 0x933, 0xC43, 0x9F0, 0xB03, 0x8A0, 0x9B6, 0x733,
    0x934,
};
#endif
char str_take_off[12] = "Take Off";
char str_information[12] = "Information";
char str_information_title[12] = "Information";
char *sup_choice_labels[] = {
    "No Support",
    "With Support",
};
char *sup_wingman_names[] = { "\"SLASH\"", "\"EDGE\"" };
char *sup_order_texts[8] = {
    "Cover my tail.",
    "Engage enemy aircraft.",
    "Secure the city.",
    "Secure the Base.",
    "Secure airspace over target.",
    "Commence escort operation.",
    "Attack enemy fleet.",
    "Attack enemy ground unit.",
};
#if defined(REGION_FRA)
char *D_800B15AC[8] = {
    "Couvre mon arri\350re.",
    "Attaque l'avion ennemi.",
    "Prot\350ge la ville.",
    "Prot\350ge la base.",
    "Garde-toi de l'espace au-dessus de la cible.",
    "Commence l'op\351ration d'escorte.",
    "Attaque la flotte ennemie.",
    "Attaque l'unit\351 au sol ennemie.",
}; /* captions of the wingman orders */
#elif defined(REGION_GER)
char *D_800B15AC[8] = {
    "Gib mir Deckung.",
    "Lenk feindliches Flugzeug ab.",
    "Sichere die Stadt.",
    "Sichere die Basis.",
    "Sichere den Luftraum \374ber dem Ziel.",
    "Beginne Begleitoperation.",
    "Greife feindliche Flotte an.",
    "Greife feindliche Bodeneinheit an.",
}; /* captions of the wingman orders */
#endif

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of both briefing entries' wingman order texts:
   the count at 0xC28, the 0x28-byte records from 0xC2C, text at 4. */
void sup_load_captions(void)
{
    int i, j, n;
    unsigned char *p;

    for (i = 0; i < 2; i++) {
        n = *(int *)(msel_choice_data[i] + 0xC28);
        p = (unsigned char *)msel_choice_data[i] + 0xC2C;
        for (j = 0; j < n; j++)
            caption_glyphs_load(p + j * 0x28 + 4);
    }
}
#endif

/* Allocates the textured quads of the support screen's four sprite sets, two buffers
   each, and fills in their fixed texture and screen coordinates. */
void sup_init_prims(void)
{
    POLY_FT4 *p;
    int i;
    int j;

    sup_flicker_quads = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        sup_marker_quads[i] = (POLY_FT4 *)sys_heap_alloc(0x78);
        sup_icon_quads[i] = (POLY_FT4 *)sys_heap_alloc(0x78);
        sup_label_quads[i] = (POLY_FT4 *)sys_heap_alloc(0x50);

        p = sup_flicker_quads + i;
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
        p->tpage = 0x3C;
        SetSemiTrans(p, 1);
        p->clut = 0x7A8E;
        p->u0 = 0x78;
        p->v0 = 0xC0;
        p->u1 = 0x7F;
        p->v1 = 0xC0;
        p->u2 = 0x78;
        p->v2 = 0xCF;
        p->u3 = 0x7F;
        p->v3 = 0xCF;

        for (j = 0; j < 3; j++) {
            p = sup_icon_quads[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x1C;
            p->clut = 0x7A88;
            p->u0 = 0;
            p->v0 = 0xC8;
            p->u1 = 0x10;
            p->v1 = 0xC8;
            p->u2 = 0;
            p->v2 = 0xE8;
            p->u3 = 0x10;
            p->v3 = 0xE8;
            if (j == 0) {
                p->x0 = 0x99;
                p->y0 = 0xFC;
                p->x1 = 0xA9;
                p->y1 = 0xFC;
                p->x2 = 0x99;
                p->y2 = 0x11C;
                p->x3 = 0xA9;
                p->y3 = 0x11C;
            } else if (j == 1) {
                p->x0 = 0x88;
                p->y0 = 0x13C;
                p->x1 = 0x98;
                p->y1 = 0x13C;
                p->x2 = 0x88;
                p->y2 = 0x15C;
                p->x3 = 0x98;
                p->y3 = 0x15C;
            } else if (j == 2) {
                p->x0 = 0xA8;
                p->y0 = 0x13C;
                p->x1 = 0xB8;
                p->y1 = 0x13C;
                p->x2 = 0xA8;
                p->y2 = 0x15C;
                p->x3 = 0xB8;
                p->y3 = 0x15C;
            }

            p = sup_marker_quads[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x94;
                p->y0 = 0xF5;
                p->x1 = 0xAE;
                p->y1 = 0xF5;
                p->x2 = 0x94;
                p->y2 = 0x125;
                p->x3 = 0xAE;
                p->y3 = 0x125;
                p->u0 = 0x44;
                p->v0 = 0xC8;
                p->u1 = 0x5D;
                p->v1 = 0xC8;
                p->u2 = 0x44;
                p->v2 = 0xF7;
                p->u3 = 0x5D;
                p->v3 = 0xF7;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x2A;
                p->v0 = 0xC8;
                p->u1 = 0x43;
                p->v1 = 0xC8;
                p->u2 = 0x2A;
                p->v2 = 0xF7;
                p->u3 = 0x43;
                p->v3 = 0xF7;
            } else if (j == 2) {
                p->clut = 0x7A8C;
                p->x0 = 0xA3;
                p->y0 = 0x135;
                p->x1 = 0xBD;
                p->y1 = 0x135;
                p->x2 = 0xA3;
                p->y2 = 0x165;
                p->x3 = 0xBD;
                p->y3 = 0x165;
                p->u0 = 0x10;
                p->v0 = 0xC8;
                p->u1 = 0x29;
                p->v1 = 0xC8;
                p->u2 = 0x10;
                p->v2 = 0xF7;
                p->u3 = 0x29;
                p->v3 = 0xF7;
            }
        }

        for (j = 0; j < 2; j++) {
            p = sup_label_quads[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x84;
                p->y0 = 0xF8;
                p->x1 = 0x92;
                p->y1 = 0xF8;
                p->x2 = 0x84;
                p->y2 = 0x100;
                p->x3 = 0x92;
                p->y3 = 0x100;
                p->u0 = 0x60;
                p->v0 = 0xC8;
                p->u1 = 0x6D;
                p->v1 = 0xC8;
                p->u2 = 0x60;
                p->v2 = 0xCF;
                p->u3 = 0x6D;
                p->v3 = 0xCF;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x60;
                p->v0 = 0xC0;
                p->u1 = 0x73;
                p->v1 = 0xC0;
                p->u2 = 0x60;
                p->v2 = 0xC7;
                p->u3 = 0x73;
                p->v3 = 0xC7;
            }
        }
    }
}

/* Support screen setup. Resets the state of a screen: counters and flags, copies of menu_screen_heap_mark,
   of the halfword at 0x58 of the save_slot_rec record and of the word at 0xC28
   of the brief_data block, the two vectors at cam_view_eye and cam_view_at, and
   menu_cam.dist from cam_distance_xz; calls cdq_stream_ctl(1, 1, 2) unless
   cdq_get_stream_index returns 2. */
void sup_init(void)
{
    menu_page_new = 0;
    sup_setup = 1;
    sup_state = 0;
    sup_with = 0;
    D_800B8618 = 2;
    sup_order_cursor = 0;
    sys_heap_used = menu_screen_heap_mark;
    sup_wingman = save_slot_rec->wingman;
    sup_order_count = ((Blk7EFC_C28 *)brief_data)->wC28;
    menu_ac_loaded = -1;
    D_800B8268 = -1;
    menu_scene_time = 1;
    cam_view_eye[0] = 0;
    cam_view.eye.vy = -100;
    cam_view.eye.vz = 0x4B0;
    cam_view.at.vx = 0;
    cam_view.at.vy = -100;
    cam_view.at.vz = 800;
    menu_cam.dist = cam_distance_xz((CamView *)(cam_view_eye - 8));
    if (cdq_get_stream_index() != 2)
        cdq_stream_ctl(1, 1, 2);
}

/* Lays out the support choice: entries 0 and 1 "No Support" and "With
   Support" (sup_choice_labels), 2 and 3 the wingmen "SLASH" and "EDGE"
   (sup_wingman_names). Entries 0 and 1 from entry 0,
   2 and 3 from entry 1, with fixed sizes and the words of sup_choice_labels and
   sup_wingman_names. */
void sup_choice_layout(void)
{
    int i;
    Win *p1, *p2;
    Win *q1, *q2, *q3;
    unsigned short u;
    unsigned short t;

    sup_setup = 0;
    win_active = 0;
    for (i = 0; i < 2; i++) {
        win_recs[i].state = 2;
        p1 = EN(i);
        p1->from_x = p1->x = win_recs[0].to_x;
        p1->from_y = p1->y = win_recs[0].to_y;
        p1->from_w = p1->w = win_recs[0].to_w;
        t = win_recs[0].to_h;
        p1->to_y = i * 60 + 0x28;
        p1->font_on = 0;
        p1->to_x = 0x78;
        p1->to_w = 0x50;
        p1->to_h = 0x28;
        p1->step = 0;
        p1->h = t;
        p1->from_h = t;
        p2 = EN(i);
        p2->clut = 7;
        p2->text_mode = 0;
        p2->text_pos = 0;
        p2->text = sup_choice_labels[i];
    }
    win_recs[0].text_dx = 8;
    win_recs[1].text_dx = 3;
    for (i = 2; i < 4; i++) {
        win_recs[i].state = 0;
        q1 = EN(i);
        q1->from_x = q1->x = win_recs[1].to_x;
        q1->from_y = q1->y = win_recs[1].to_y;
        q1->from_w = q1->w = win_recs[1].to_w;
        u = win_recs[1].to_h;
        q1->font_on = 0;
        q1->to_y = 0x64;
        q1->to_w = 0x3C;
        q1->to_h = 0x28;
        q1->step = 0;
        q1->h = u;
        q1->from_h = u;
        q2 = EN(i);
        q2->clut = 7;
        q2->text_dy = 0xC;
        q3 = EN(i);
        q3->text_pos = 0;
        q3->text_mode = 0;
        q3->text = sup_wingman_names[i - 2];
    }
    win_recs[2].to_x = 0x28;
    win_recs[2].text_dx = 6;
    win_recs[3].to_x = 0xDC;
    win_recs[3].text_dx = 0xA;
}

/* Fills in the three 0x24-byte records at menu_boxes. */
void sup_panels_init(void) {
    int i;

    menu_boxes->flags = 3;
    menu_boxes[1].flags = 7;
    menu_boxes[2].flags = 7;
    menu_boxes->state = 1;
    menu_boxes[1].state = menu_boxes[2].state = 5;
    for (i = 0; i < 3; i++) {
        menu_boxes[i].kind = 1;
        menu_boxes[i].timer = 0;
        menu_boxes[i].x = 0x140;
        menu_boxes[i].sx = 0x140;
        menu_boxes[i].y = 0x1E0;
        menu_boxes[i].sy = 0x1E0;
        menu_boxes[i].w = 0;
        menu_boxes[i].sw = 0;
        menu_boxes[i].h = 0;
        menu_boxes[i].sh = 0;
    }
    menu_boxes->tx = 0xA0;
    menu_boxes->ty = 0x12C;
    menu_boxes->tw = 0x44;
    menu_boxes->th = 0x88;
    menu_boxes[1].tx = 0x46;
    menu_boxes[1].ty = 0x12C;
    menu_boxes[1].tw = 0x48;
    menu_boxes[1].th = 0x120;
    menu_boxes[2].tx = 0xFA;
    menu_boxes[2].ty = 0x12C;
    menu_boxes[2].tw = 0x48;
    menu_boxes[2].th = 0x120;
}

/* Lays out the wingman order list (orders such as "Cover my tail." from
   sup_order_texts), one row per 0x28-byte record. The list screen's entry
   records (EN): the entry after the
   sup_order_count rows takes the rectangle of entry sup_wingman + 2 and the label
   sup_wingman_names[sup_wingman], the one after it a fixed rectangle and the label of
   the selected row's byte 0x24 (through menu_ac_types and menu_obj_names); then each
   row entry gets the first one's rectangle, its own line 0x36 apart and the
   label sup_order_texts[] of its 0x28-byte record at brief_data + 0xC2C. */
void sup_order_layout(void)
{
    char *rec;
    char *base;
    Win *p1, *p2, *p3, *p4;
    Win *q1, *q2, *q3, *q4, *q5, *q6;
    int i;
    int n;
    unsigned short t;
    unsigned short u;

    base = (char *)brief_data;
    sup_setup = 0;
    win_active = sup_order_count;
    win_recs[sup_order_count].state = 3;
    p1 = EN(sup_order_count);
    p1->from_x = p1->x = win_recs[sup_wingman + 2].x;
    p1->from_y = p1->y = win_recs[sup_wingman + 2].y;
    p1->from_w = p1->w = win_recs[sup_wingman + 2].w;
    t = win_recs[sup_wingman + 2].h;
    p1->to_x = 0x28;
    p1->to_y = 0x28;
    p1->to_w = 0x50;
    p1->to_h = 0x28;
    p1->bright = 0xB;
    p1->h = t;
    p1->from_h = t;
    p2 = EN(sup_order_count);
    p2->font_on = 0;
    p2->step = 0;
    p3 = EN(sup_order_count);
    p3->text_dy = 0xC;
    p3->text_dx = 0xC;
    p4 = EN(sup_order_count);
    p4->text_mode = 0;
    p4->text_pos = 0;
    p4->text = sup_wingman_names[sup_wingman];

    n = sup_order_count + 1;
    win_recs[n].state = 3;
    q1 = EN(n);
    q1->bright = 0xB;
    q1->x = 0x28;
    q1->from_x = 0x28;
    q1->y = 0x28;
    q1->from_y = 0x28;
    q1->w = 0x50;
    q1->from_w = 0x50;
    q1->h = 0x28;
    q1->from_h = 0x28;
    q1->to_x = 0x82;
    q1->to_y = 0x28;
    q1->to_w = 0x50;
    q1->to_h = 0x28;
    q2 = EN(n);
    q2->font_on = 0;
    q2->step = 0;
    q3 = EN(n);
    q3->text_dy = 0xC;
    q3->text_dx = 0xC;
    rec = base + USA_FRG(0xC2C, 0x120C);
    q4 = EN(n);
    q4->text_mode = 0;
    q4->text_pos = 0;
    q4->text = menu_obj_names[(unsigned char)menu_ac_types[((SupOrder *)rec)[sup_order_cursor].wingman_ac[0][0]]];

    for (i = 0; i < sup_order_count; i++) {
        win_recs[i].state = 5;
        q5 = EN(i);
        q5->from_x = q5->x = win_recs[sup_order_count].to_x;
        q5->from_y = q5->y = win_recs[sup_order_count].to_y;
        q5->from_w = q5->w = win_recs[sup_order_count].to_w;
        u = win_recs[sup_order_count].to_h;
        q5->text_dy = 0xC;
        q5->text_dx = 0xC;
        q5->to_x = 0x3C;
        q5->to_w = 0xC8;
        q5->to_h = 0x28;
        q5->to_y = i * 0x36 + 0x64;
        q5->step = 0;
        q5->clut = 7;
        q5->h = u;
        q5->from_h = u;
        win_recs[i].font_on = 0;
        q6 = EN(i);
        q6->text_mode = 0;
        q6->text_pos = 0;
        /* FAKE(var): copy of rec; France and Germany need it for the
           register allocation, the other releases match without it */
        base = rec;
        q6->text = sup_order_texts[((SupOrder *)base)->text];
        rec += sizeof(SupOrder);
    }
}

/* Support screen (menu screen 5): sets up on entry, then runs the support
   choice ("No Support" / "With Support", wingman "SLASH" or "EDGE") or the
   wingman's order list by sup_state. */
void sup_frame(void) {
    if (menu_page_new == 1) {
        sup_init();
    }
    if (sup_state == 1) {
        sup_order_frame();
    } else {
        sup_choice_frame();
    }
    menu_draw_bg(0);
}

/* Sets up the support choice page: entries, panels and page state. */
void sup_choice_init(void) { sup_choice_layout(); menu_title = 2; menu_scene_time = 0; menu_move_step = 0; sup_panels_init(); menu_lines_init(); }

/* Starts the two wingman name entries (2 and 3) opening from entry 1
   ("With Support"). */
void sup_show_wingmen(void) {
    int i;
    for (i = 2; i < 4; i++) {
        Win *p;
        unsigned short x, y;
        win_recs[i].state = 5;
        x = win_recs[1].to_x;
        p = EN(i);
        p->x = x;
        p->from_x = x;
        y = win_recs[1].to_y;
        p->font_on = 0;
        p->step = 0;
        p->text_pos = 0;
        p->y = y;
        p->from_y = y;
        win_recs[i].text_mode = 0;
    }
    menu_move_step = 0;
}

#define OTD (((Disp8008 *)disp_cur_slot)->ot[disp_buf])

/* Support choice page, per frame: "No Support" / "With Support" (page
   sup_with), then wingman SLASH or EDGE (sup_wingman); a wingman whose
   byte 0x5A/0x5B of save_slot_rec is set is shown "DOWN" and cannot be taken.
   pad_pressed input bits move the page
   (sup_with) and the cursor (sup_wingman), the cursor prims get their clut
   and animation frame from sup_anim, the prims are linked, and 0x6000000 /
   0x8000000 end the screen. Declared int with no value returned. */
int sup_choice_frame(void)
{
    int sel;
    int i;
    int n;
    POLY_FT4 *p;

    sel = -1;
    if (sup_setup == 1)
        sup_choice_init();
    n = sup_with;
    if (n <= 0) {
        if (pad_pressed & 0x400000) {
            sup_with = n + 1;
            sup_anim = 0;
            menu_snd_queue |= 1;
            sup_show_wingmen();
        }
    } else if (pad_pressed & 0x200000) {
        sup_with = n - 1;
        menu_move_step = 0;
        menu_snd_queue |= 1;
    }
    if (sup_with == 1) {
        win_count = 4;
        if (save_slot_rec->wingman_down[0] != 0) {
            sup_wingman = 1;
            sel = 0;
        } else if (save_slot_rec->wingman_down[1] != 0) {
            sup_wingman = 0;
            sel = 1;
        } else if (sup_wingman == 1 && (pad_pressed & 0x800000)) {
            sup_wingman = 0;
            menu_move_step = 0;
            sup_anim = 0;
            menu_snd_queue |= 1;
        } else if (sup_wingman == 0 && (pad_pressed & 0x1000000)) {
            sup_wingman = 1;
            menu_move_step = 0;
            sup_anim = 0;
            menu_snd_queue |= 1;
        }
        if (sup_wingman == 0) {
            if (menu_boxes[1].w == 0 &&
                menu_boxes[1].x == menu_boxes[1].tx)
                menu_boxes[1].state = 2;
            if (menu_boxes[2].w == menu_boxes[2].tw)
                menu_boxes[2].state = 4;
        } else {
            if (menu_boxes[1].w == menu_boxes[1].tw)
                menu_boxes[1].state = 4;
            if (menu_boxes[2].w == 0 &&
                menu_boxes[2].x == menu_boxes[2].tx)
                menu_boxes[2].state = 2;
        }
        menu_draw_arrow(1, 0x74, 0x78);
        menu_draw_arrow(0, 0xCC, 0x78);
    } else {
        win_count = 2;
        if (menu_boxes[1].state == 0)
            menu_boxes[1].state = 4;
        if (menu_boxes[2].state == 0)
            menu_boxes[2].state = 4;
    }
    if (menu_boxes->state == 0) {
        for (i = 0; i < 3; i++) {
            p = sup_icon_quads[disp_buf] + i;
            if (i > 0) {
                if (sup_with == 1 && i == sup_wingman + 1) {
                    if (sup_anim < 4)
                        p->clut = 0x7A8A;
                    else if (sup_anim < 8)
                        p->clut = 0x7A89;
                    else
                        p->clut = 0x7A88;
                } else
                    p->clut = 0x7A8F;
            }
            addPrim(OTD + 1, p);
        }
        p = sup_marker_quads[disp_buf];
        addPrim(OTD, p);
        p = sup_label_quads[disp_buf];
        addPrim(OTD, p);
        if (sup_with == 1) {
            if (sup_anim > 0x10) {
                p = sup_marker_quads[disp_buf] + 1;
                if (sup_anim < 0x20)
                    setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                else
                    setUV4(p, 0x2A, 0xC8, 0x43, 0xC8, 0x2A, 0xF7, 0x43, 0xF7);
                if (sup_wingman == 0)
                    setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                else
                    setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                addPrim(OTD, p);
                if (sel >= 0) {
                    p = sup_marker_quads[disp_buf] + 2;
                    if (sup_anim < 0x20)
                        setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                    else
                        setUV4(p, 0x10, 0xC8, 0x29, 0xC8, 0x10, 0xF7, 0x29, 0xF7);
                    if (sup_wingman == 1)
                        setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                    else
                        setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                    addPrim(OTD, p);
                }
            }
            if (sup_anim > 0x30) {
                p = sup_label_quads[disp_buf] + 1;
                if (sup_wingman == 0)
                    setXY4(p, 0x9C, 0x13C, 0xB0, 0x13C, 0x9C, 0x144, 0xB0, 0x144);
                else
                    setXY4(p, 0x90, 0x13C, 0xA4, 0x13C, 0x90, 0x144, 0xA4, 0x144);
                addPrim(OTD, p);
            }
            sup_anim++;
        }
    }
    for (i = 0; i < 4; i++) {
        win_recs[i].mode = 0;
        if (i == sup_with) {
            if (i == 0)
                win_recs[0].mode = 2;
            else if (i == 1)
                win_recs[1].mode = i;
        }
        if (i == sup_wingman + 2)
            win_recs[i].mode = 2;
    }
    if (sup_state == 2) {
        sup_leave();
        RETURN_UNSET;
    }
    if (sup_with == 1 && menu_boxes[sup_wingman + 1].state == 0)
        sup_draw_wingmen();
    menu_font_clut = 4;
    if (save_slot_rec->wingman_down[0] != 0)
        menu_print("DOWN", 0x32, 0xF0);
    if (save_slot_rec->wingman_down[1] != 0)
        menu_print("DOWN", 0xE6, 0xF0);
    menu_font_clut = 0;
    menu_box_step(menu_boxes + 1);
    menu_box_step(menu_boxes + 2);
    menu_box_step(menu_boxes);
    menu_lines_step();
    if (pad_pressed & 0x6000000) {
        if (sup_with == 0) {
            sup_state = 2;
            game_state->wingman = -1;
            game_state->wingman_ac = -1;
            game_state->wingman_order = -1;
            menu_snd_queue |= 2;
        } else {
            sup_state = 1;
            sup_setup = 1;
            menu_snd_queue |= 2;
            game_state->wingman = sup_wingman;
            save_slot_rec->wingman = sup_wingman;
        }
    } else if (pad_pressed & 0x8000000) {
        menu_page_step = -1;
        menu_page_new = 1;
        menu_snd_queue |= 4;
    }
    FELL_OFF(0);
}

/* In the small data after sup_choice_frame's "DOWN". */
int sup_orbit_step = 4;
int sup_proj_dist = 0x100;
int acsel_takeoff = 0;

/* Wingman order list setup: lays out the list, copies two vector blocks
   and sets the camera limits for the current side. */
void sup_order_init(void) {
    sup_order_layout();
    menu_cam.c[0].from = *(V16 *)&cam_view.eye;
    menu_cam.c[1].from = *(V16 *)&cam_view.at;
    menu_scene_time = 0;
    sup_order_cursor = 0;
    menu_title = 3;
    menu_move_step = 0;
    if (sup_wingman == 0) {
        menu_cam.c[1].to.w[0] = 0x3C0;
        menu_cam.c[0].to.w[0] = -0x7F8;
    } else {
        menu_cam.c[1].to.w[0] = -0x3C0;
        menu_cam.c[0].to.w[0] = 0x7F8;
    }
    menu_cam.c[1].to.w[1] = -0x64;
    menu_cam.c[1].to.w[2] = 0x3C0;
    menu_cam.c[0].to.w[1] = -0x428;
    menu_cam.c[0].to.w[2] = 0x2F8;
}

/* Wingman order list, per frame: shows the chosen wingman's aircraft for the
   order under the cursor and stores wingman, aircraft and order in the work
   area on confirm. Update of a list with a cursor: steps sup_order_cursor up or down on bits of
   pad_pressed, refreshes the row entries in win_recs, passes the selected
   row's item to sup_draw_aircraft and stores the choice on two further bits.
   France and Germany: 8-byte order records (see sup_order_layout), and the
   order's caption printed from D_800B15AC. Japan prints the order record's
   text (at 4 in it) as the caption. */
void sup_order_frame(void)
{
    int n;
    char *p;
    int idx UNSET_INIT(0);
    unsigned char val;
    int i;

    n = 0;
    if (sup_setup == 1) {
        sup_order_init();
        n = 1;
    }

    p = (char *)brief_data + USA_FRG(0xC2C, 0x120C);

    if (sup_order_cursor < sup_order_count - 1 && (pad_pressed & 0x400000)) {
        sup_order_cursor = sup_order_cursor + 1;
        menu_snd_queue = menu_snd_queue | 1;
        n++;
    }
    else if (sup_order_cursor > 0 && (pad_pressed & 0x200000)) {
        sup_order_cursor = sup_order_cursor - 1;
        menu_snd_queue = menu_snd_queue | 1;
        n++;
    }

    if (save_slot_rec->ac_set == 0) {
        if (sup_wingman == 0) {
            idx = ((SupOrder *)p)[sup_order_cursor].wingman_ac[0][0];
        }
        else if (sup_wingman == 1) {
            idx = ((SupOrder *)p)[sup_order_cursor].wingman_ac[0][1];
        }
    }
    else {
        if (sup_wingman == 0) {
            idx = ((SupOrder *)p)[sup_order_cursor].wingman_ac[1][0];
        }
        else if (sup_wingman == 1) {
            idx = ((SupOrder *)p)[sup_order_cursor].wingman_ac[1][1];
        }
    }

    val = menu_ac_types[idx];

    if (n > 0) {
        Win *q;

        i = sup_order_count + 1;

        win_recs[i].state = 3;
        q = EN(i);
        q->font_on = 0;
        q->x = 0x28;
        q->from_x = 0x28;
        q->step = 0;
        win_recs[i].text_mode = 0;
        win_recs[i].text_pos = 0;
        win_recs[i].text = menu_obj_names[val];
    }

    for (i = 0; i < sup_order_count; i++) {
        if (i == sup_order_cursor)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    win_recs[sup_order_count].mode = 1;
    win_recs[sup_order_count + 1].mode = 1;
#ifdef REGION_FRA_GER
    {
        char *c = D_800B15AC[*(short *)(p + sup_order_cursor * 8 + 2)];
        win_count = sup_order_count + 2;
        caption_print_boxed(c);
    }
#elif defined(REGION_JAPAN)
    {
        char *c = p + sup_order_cursor * 0x28 + 4;
        win_count = sup_order_count + 2;
        MENU_CAPTION(c);
    }
#else
    win_count = sup_order_count + 2;
#endif

    sup_draw_aircraft(idx, 1);

    if (pad_pressed & 0x6000000) {
        GameState *obj;
        int prod;

        obj = game_state;
        prod = obj->wingman * sup_order_count;

        menu_page_new = 1;
        obj->wingman_ac = val;
        menu_page_step = 1;
        menu_snd_queue = menu_snd_queue | 2;
        obj->wingman_order = prod + sup_order_cursor;
    }
    else if (pad_pressed & 0x8000000) {
        sup_state = 0;
        sup_with = 0;
        menu_move_step = 0;
        menu_page_new = 1;
        sup_setup = 1;
        menu_snd_queue = menu_snd_queue | 4;
    }
}

/* Draws the wingman's aircraft (id entity) in the hangar view, loading it
   when it changes. Per-frame view step: on a new entity resets the counters, interpolates two
   vectors for 16 frames, then sets the geometry and draws the entity parts. */
void sup_draw_aircraft(int entity, int unused)
{
    int pad[18]; /* FAKE(pad): frame size */
    int vec[4];
    short rot[4];
    VECTOR out1;
    VECTOR out2;
    int *p;


    if (sup_last_entity != entity) {
        menu_move_step = 0;
        menu_scene_time = 0;
        if (sup_last_entity < entity)
            menu_cam.c[1].from.w[2] = -0x3C0;
        else
            menu_cam.c[1].from.w[2] = 0x780;
        sup_last_entity = entity;
    }

    if (menu_move_step < 0x11) {
        p = (int *)&menu_cam.c[1].from;
        out1 = vec_lerp((VECTOR *)p, (VECTOR *)(p + 4), menu_move_step, 0x10);
        *(V16 *)&cam_view.at = *(V16 *)&out1;
        out2 = vec_lerp((VECTOR *)(p - 9), (VECTOR *)(p - 5), menu_move_step, 0x10);
        *(V16 *)&cam_view.eye = *(V16 *)&out2;
        menu_move_step = menu_move_step + 1;
    }

    if (menu_scene_time >= 0x41) {
        if (sup_wingman != 0)
            sup_orbit_step = 3;
        else
            sup_orbit_step = -3;
        cam_view_eye_y[0] =
            mat_sin(((menu_scene_time - 0x40) << 3) & 0xFF8) / 24 - 0x460;
        cam_orbit((CamView *)&cam_view_eye_y[-9], sup_orbit_step, menu_cam.dist);
    } else {
        menu_cam.dist = cam_distance_xz(&cam_view);
    }

    menu_scene_time++;
    SetGeomScreen(sup_proj_dist + 0x80);
    SetGeomOffset(0xA0, 0x140);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);

    if (menu_ac_loaded != entity) {
        hgr_load_aircraft(entity, entity);
        menu_ac_loaded = entity;
    }

    if (sup_wingman == 0) {
        vec[0] = -0x3C0;
        rot[1] = -0x400;
    } else {
        vec[0] = 0x3C0;
        rot[1] = 0x400;
    }
    vec[1] = 0;
    vec[2] = -0x3C0;
    rot[2] = 0;
    rot[0] = 0;

    cam_model_matrix(&cam_view, vec, rot);

    if (menu_scene_time >= 0x31) {
        hgr_draw_floor();
        hgr_draw_props();
        mmdl_render_aircraft(entity, entity, 1);
        mmdl_render_aircraft(entity + 0x10, entity, 1);
        mmdl_render_aircraft(entity + 0x20, entity, 1);
    } else {
        mmdl_render_dark(entity, entity, 1);
    }

    SetRotMatrix((MATRIX *)&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Draws the two wingman models with the view matrix at cam_view, then a
   flickering bar and a black cover that shrinks as menu_move_step counts up. */
void sup_draw_wingmen(void)
{
    int pad[10]; /* FAKE(pad): frame size */
    VECTOR v;
    SVECTOR c;
    int pad2[8]; /* FAKE(pad): frame size */
    int x, y, w, t;
    POLY_FT4 *p;
    TILE *tile;
    int *m;

    cam_view_at[0] = 0;
    cam_view_at_y[0] = 0;
    cam_view_at_z[0] = 0;
    cam_view_eye[0] = 0;
    cam_view_eye_y[0] = 0;
    cam_view_eye_z[0] = -0x690;

    SetGeomOffset(sup_wingman == 0 ? 0x46 : 0xFA, 0x1B8);
    SetGeomScreen(sup_proj_dist + 0x80);

    m = (int *)&cam_view;
    cam_apply((CamView *)m, (intptr_t)(m + 8));

    v.vy = 0;
    v.vz = 0;
    v.vx = -m[8];

    if ((unsigned)(menu_move_step - 0x119) < 0xFF)
        c.vy = 0xF80;
    else
        c.vy = (menu_move_step - 0x20) << 4;

    if (sup_wingman == 1)
        c.vy = -c.vy;

    c.vz = 0;
    c.vx = 0;
    cam_model_matrix(&cam_view, (int *)&v, &c);

    if (sup_wingman == 0) {
        mmdl_render_gt(mmdl_models[6]);
        mmdl_render_gt(mmdl_models[5]);
    } else {
        mmdl_render_gt(mmdl_models[7]);
        mmdl_render_gt(mmdl_models[8]);
    }

    SetRotMatrix((MATRIX *)&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);

    t = menu_move_step;
    if (t < 0x118) {
        x = 0xD7;
        y = t + 0xA0;
        if (sup_wingman == 0)
            x = 0x23;

        w = frame_counter % 60 + (frame_counter & 0xF);

        if (frame_counter % 3 == 0) {
            p = sup_flicker_quads + disp_buf;
            p->x0 = x + w - 4;
            p->y0 = y - 8;
            p->x1 = x + w + 4;
            p->y1 = y - 8;
            p->x2 = x + w - 4;
            p->y2 = y + 8;
            p->x3 = x + w + 4;
            p->y3 = y + 8;
            addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf], p);
        }

        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        tile->code &= ~2;
        tile->x0 = x;
        tile->y0 = y;
        tile->w = w;
        tile->h = 2;
        tile->r0 = 0xC0;
        tile->g0 = 0xE0;
        tile->b0 = 0xC0;
        addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, tile);
        menu_tile_count++;

        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        tile->code &= ~2;
        tile->x0 = x + 1;
        tile->y0 = y;
        tile->w = 0x3C;
        tile->h = 0x118 - menu_move_step;
        tile->r0 = tile->g0 = tile->b0 = 0;
        addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, tile);
        menu_tile_count++;
    }

    menu_move_step += menu_move_step < 0x218 ? 4 : 1;
}

/* After "No Support": moves the camera away and then steps to the next
   menu screen. */
void sup_leave(void) {
    cam_view_at_z[0] -= 0x7D0;
    if (cam_view_at_z[0] < -0x707) {
        menu_page_step = 1;
        menu_page_new = 1;
    }
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Aircraft select screen setup. Lists the aircraft owned (the enabled
   entries of the save_slot_rec
   record in acsel_types (acsel_count of them, acsel_cursor the current one),
   clears the screen state, places the two camera vectors at cam_view_eye and
   cam_view_at for the current entry and copies them to both camera records as
   position and target, then loads the current entry and a neighbour with
   hgr_load_aircraft. The second vector's x is stored as p[4] and read back as
   cam_view_at (one object under two symbols). */
void acsel_init(void)
{
    int i;
    int n;
    SaveSlot *base;
    int v;
    int *p;
    int neg;

    i = 0;
    n = 0;
    menu_page_new = 0;
    menu_title = 4;
    acsel_count = 0;
    acsel_cursor = 0;
    sys_heap_used = menu_screen_heap_mark;

    for (; i < 16; i++) {
        base = save_slot_rec;
        if (base->ac_seen[i] != 0) {
            if (base->last_ac == i)
                acsel_cursor = n;
            acsel_types[n] = i;
            n++;
            acsel_count++;
        }
    }

    acsel_takeoff_tick = 0;
    p = &cam_view.eye.vx;

    acsel_takeoff_end = 0xC0;
    acsel_takeoff = 0;
    acsel_load_delay = 0;
    acsel_slide_timer = 0;
    menu_move_step = 0;
    menu_scene_time = 0;
    acsel_frames = 0;
    acsel_skip = 0;
    acsel_path_index = 0;

    cam_view.eye.vy = -800;
    cam_view.eye.vz = 1800;
    cam_view.at.vy = -100;
    cam_view.at.vz = 100;
    menu_proj_from = 0x180;
    menu_proj_to = 0x180;

    v = -acsel_cursor * 3000;
    *p = v + 800;
    p[4] = v;
    menu_cam.c[0].from = *(V16 *)p;

    menu_cam.c[1].from = *(V16 *)&cam_view.at;
    menu_cam.c[0].to.w[0] = -acsel_cursor * 3000 + 800;
    menu_cam.c[0].to.w[1] = -800;
    menu_cam.c[0].to.w[2] = 1800;
    menu_cam.c[1].to.w[0] = -acsel_cursor * 3000;
    menu_cam.c[1].to.w[1] = -100;
    menu_cam.c[1].to.w[2] = 100;

    menu_cam.dist = cam_distance_xz((CamView *)(p - 8));
    hgr_load_aircraft(acsel_types[acsel_cursor], acsel_cursor);

    if (acsel_count >= 2) {
        if (acsel_cursor + 1 < acsel_count)
            hgr_load_aircraft(acsel_types[acsel_cursor + 1], acsel_cursor + 1);
        else
            hgr_load_aircraft(acsel_types[acsel_cursor - 1], acsel_cursor - 1);
    }

    neg = -1;
    acsel_load_index = neg;
    acsel_layout();
    menu_wipe_tick = neg;
    if (cdq_get_stream_index() != 2)
        cdq_stream_ctl(1, 1, 2);
    pad_repeat = 0;
}

/* Copies the position of menu entry sup_order_cursor (entry 0 when sup_wingman is
   0) to the selected entry acsel_cursor, then sets up the acsel_count entries
   spaced 100 apart around the selected one, each other entry taking its
   position from the selected entry's x and its own fields. `idx`, `cd` and
   `b` are reused in the loop for the selected index, the entry address and
   the table base. */
void acsel_layout(void)
{
    int idx;
    intptr_t cd;
    int i;
    intptr_t b;

    if (sup_wingman == 0)
        idx = 0;
    else
        idx = sup_order_cursor;
    cd = acsel_cursor;
    b = (intptr_t)win_recs;
    {
        Win *d = (Win *)(cd * sizeof(Win) + b);
        Win *s = (Win *)(idx * sizeof(Win) + b);
        d->from_x = d->x = s->x;
        d->from_y = d->y = s->y;
        d->from_w = d->w = s->w;
        win_active = cd;
        d->from_h = d->h = s->h;
    }
    for (i = 0; i < acsel_count; i++) {
        win_recs[i].state = 4;
        {
            Win *p;
            b = (intptr_t)win_recs;
            cd = i * sizeof(Win) + b;
            p = (Win *)cd;
            idx = acsel_cursor;
            p->to_x = (i - idx) * 100 + 0x78;
            p->to_y = 0x28;
            p->to_w = 0x50;
            p->to_h = 0x28;
            if (i != idx) {
                Win *s = (Win *)(idx * sizeof(Win) + b);
                p->from_x = p->x = s->to_x;
                p->from_y = p->y = p->to_y;
                p->from_w = p->w = p->to_w;
                p->from_h = p->h = p->to_h;
            }
        }
        {
            Win *e = EN(i);
            e->font_on = 0;
            e->step = 0;
            e->clut = 7;
        }
        {
            Win *e = EN(i);
            e->text_dy = 0xC;
            e->text_dx = 0xC;
        }
        {
            Win *e = EN(i);
            e->text_mode = 1;
            e->text_pos = 0;
            e->text = menu_obj_names[((unsigned char *)menu_ac_types)[acsel_types[i]]];
        }
    }
}

/* When menu_wipe_step(0, 0x20) reports 1, records entry acsel_cursor (its byte
   at acsel_types) in the work areas and bumps its two counters; input bits
   0x6000000 set acsel_takeoff, bits 0x8000000 set menu_page_new and the
   menu_page_step request. Declared int: retail leaves v0 live at its exits. */
/* Aircraft select screen (menu screen 6), per frame. */
int acsel_frame(void)
{
    int i;
    int c;
    GameState *p;
    unsigned char *r;
    int t;
    int v;
    int a;
    int b;
    unsigned char u;
    unsigned char *q;

    if (menu_page_new == 1)
        acsel_init();

    if (menu_wipe_tick < 0) {
        acsel_input();
        acsel_draw(acsel_cursor, 0);
        menu_draw_bg(0);
    } else if (menu_wipe_step(0, 0x20) == 1) {
        i = acsel_cursor;
        q = (unsigned char *)menu_ac_types;
        p = game_state;
        c = acsel_types[i];
        acsel_chosen_index = i;
        do { } while (0); /* FAKE(block): keeps the loads below after the store */
        r = (unsigned char *)save_slot_rec;
        p->aircraft = q[c];
        r += c;
        u = r[0x40];
        if (u < 0xFA)
            r[0x40] = u + 1;

        c = ((unsigned char *)menu_ac_types)[c];
        v = save_sys_rec->ac_flown[c];
        if (v < 0x7FFF) {
            if (v < 0)
                save_sys_rec->ac_flown[c] = 0;
            save_sys_rec->ac_flown[c] =
                save_sys_rec->ac_flown[c] + 1;
        }

        sys_mode_done = 1;
        do { } while (0); /* FAKE(block): as above */
        {
            SaveSlot *r2 = save_slot_rec;
            GameState *p2 = game_state;
            SaveSys *m2;
            a = r2->aces_down;
            m2 = save_sys_rec;
            b = p2->flags;
            sys_next_mode = 4;
            p2->aces_down = a;
            m2->flags = b;
        }
    }

    if (pad_pressed & 0x6000000) {
        t = win_recs[0].state;
        if (t == 1) {
            acsel_takeoff = t;
            save_slot_rec->last_ac = acsel_types[acsel_cursor];
            RETURN_UNSET;
        }
    }

    if (pad_pressed & 0x8000000) {
        t = win_recs[0].state;
        if (t == 1) {
            menu_page_new = 1;
            if (menu_wipe_tick < 0 && acsel_takeoff == 0) {
                if (save_slot_rec->wingman_down[0] != 0 && save_slot_rec->wingman_down[1] != 0)
                    menu_page_step = -2;
                else if (*(int *)(brief_data + USA_FRG(0xC28, 0x1208)) == 0)
                    menu_page_step = -2;
                else
                    menu_page_step = -1;
            }
            snd_stop(0x18);
            snd_stop(0x1A);
            menu_snd_queue |= 4;
        }
    }
    FELL_OFF(0);
}

/* Aircraft select cursor. Update of a row of acsel_count entries with a
   cursor acsel_cursor: once every
   entry is in state 1 the bits of pad_repeat step the cursor, the entries
   are given new target positions and hgr_unpack_aircraft is called for the row
   acsel_load_index after a delay counted in acsel_load_delay. */
void acsel_input(void)
{
    int moved;
    int i;
    int count;
    Win *p;

    moved = 0;

    if (acsel_takeoff != 1 && win_recs[acsel_cursor].state == 1 && menu_page_step == 0) {
        count = acsel_count;
        for (i = 0; i < count; i++) {
            if (win_recs[i].state != 1) break;
        }
        if (i == acsel_count) {
            if (pad_repeat & 0x1000000) {
                if (acsel_cursor < i - 1) {
                    moved = 1;
                    acsel_cursor = acsel_cursor + 1;
                    acsel_slide_dir = 1;
                    acsel_slide_timer = 0;
                    acsel_load_index = acsel_cursor + 1;
                    menu_snd_queue = menu_snd_queue | 1;
                }
            } else if (pad_repeat & 0x800000) {
                if (acsel_cursor > 0) {
                    moved = 1;
                    acsel_cursor = acsel_cursor - 1;
                    acsel_slide_dir = -1;
                    acsel_slide_timer = 0;
                    acsel_load_index = acsel_cursor;
                    menu_snd_queue = menu_snd_queue | 1;
                }
            }

            if (acsel_cursor > 0 &&
                win_recs[acsel_cursor].state == 1) {
                menu_draw_arrow(1, 0xC, 0x60);
            }
            if (acsel_cursor < acsel_count - 1 &&
                win_recs[acsel_cursor].state == 1) {
                menu_draw_arrow(0, 0x12C, 0x60);
            }
        }
    }

    if (acsel_load_delay == 1) {
        hgr_unpack_aircraft(acsel_types[acsel_load_index], acsel_load_index);
        acsel_load_delay = 0;
    } else if (acsel_load_delay == 0xF) {
        acsel_load_delay = 1;
    } else if (moved == 1) {
        if (acsel_load_index >= 0 && acsel_load_index < acsel_count) {
            if (menu_move_step >= 2) menu_move_step = menu_move_step - 1;
            if (menu_scene_time >= 2) menu_scene_time = menu_scene_time - 1;
            acsel_load_delay = 0xF;
        }
    }

    if (moved == 1) {
        for (i = 0; i < acsel_count; i++) {
            win_recs[i].state = 3;
            p = EN(i);
            p->to_x = 100 * (i - acsel_cursor) + 0x78;
            p->step = 0;
            p->from_x = p->x;
        }
    }

    for (i = 0; i < acsel_count; i++) {
        if (i == acsel_cursor)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    win_count = acsel_count;
}

/* The pitch per tick of the take-off run (acsel_draw). */
const S96 acsel_takeoff_pitch = { {
    -5, -10, -15, -20, -25, -30, -35, -40, -45, -50, -55, -60, -65, -70, -75, -80,
    -85, -90, -95, -100, -105, -110, -115, -120, -125, -130, -135, -140, -145, -150, -155, -160,
    -165, -170, -175, -180, -185, -190, -195, -200, -200, -200, -200, -200, -200, -200, -200, -200,
    -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200, -200,
    -180, -160, -140, -120, -100, -90, -80, -70, -60, -50, -40, -30, -20, -10, 0, 10,
    20, 30, 40, 50, 40, 30, 20, 10, 0, 10, 20, 30, 40, 20, 40, 20,
} };

/* Draws the hangar with aircraft k and its neighbour, and the take-off run
   once an aircraft is chosen (acsel_takeoff). Camera step for entry k: while acsel_slide_dir is set, slides the camera 3000
   units sideways over 12 frames (saving and restoring the camera records in
   acsel_saved_cams); otherwise steps along the six-point path in acsel_path_eye and
   acsel_path_target. Then sets the view matrix, runs the acsel_takeoff sequence and
   draws entry k and the next one. */
void acsel_draw(int k, int a1)
{
    Blk32 m;
    int gap[2]; /* FAKE(pad): frame size */
    short r[4];
    Blk32 m2;
    int v[4];
    VECTOR ra;
    VECTOR rb;
    S96 tab;
    int *cnt UNSET_INIT(0);
    int lim UNSET_INIT(0);
    int d;
    int i;
    int j;
    int t;
    int u;

    if (acsel_slide_dir != 0) {
        if (acsel_slide_timer == 0) {
            acsel_saved_cams = menu_cam;
            menu_cam.c[0].from = *(V16 *)&cam_view.eye;
            menu_cam.c[1].from = *(V16 *)&cam_view.at;
            menu_cam.c[0].to = *(V16 *)&cam_view.eye;
            menu_cam.c[1].to = *(V16 *)&cam_view.at;
            d = 3000;
            if (acsel_slide_dir > 0)
                d = -3000;
            menu_cam.c[0].to.w[0] += d;
            menu_cam.c[1].to.w[0] += d;
            acsel_saved_cams.c[0].from.w[0] += d;
            acsel_saved_cams.c[1].from.w[0] += d;
            acsel_saved_cams.c[0].to.w[0] += d;
            acsel_saved_cams.c[1].to.w[0] += d;
            acsel_saved_proj_from = menu_proj_from;
            acsel_saved_proj_to = menu_proj_to;
            menu_proj_to = menu_proj_dist;
            menu_proj_from = menu_proj_dist;
        }
        cnt = &acsel_slide_timer;
        lim = 12;
        acsel_frames = 0;
        if (acsel_slide_timer == lim) {
            acsel_slide_dir = 0;
            menu_cam = acsel_saved_cams;
            menu_proj_from = acsel_saved_proj_from;
            menu_proj_to = acsel_saved_proj_to;
        }
    }
    if (acsel_slide_dir == 0) {
        i = acsel_path_index;
        if (menu_scene_time == acsel_path_start[i]) {
            if (++acsel_path_index == 6)
                acsel_path_index = 0;
            menu_move_step = 0;
            menu_cam.c[0].from = acsel_path_eye[i];
            menu_cam.c[1].from = acsel_path_target[i];
            menu_cam.c[0].to = acsel_path_eye[acsel_path_index];
            menu_cam.c[1].to = acsel_path_target[acsel_path_index];
            menu_cam.c[0].from.w[0] -= k * 3000;
            menu_cam.c[1].from.w[0] -= k * 3000;
            menu_cam.c[0].to.w[0] -= k * 3000;
            menu_cam.c[1].to.w[0] -= k * 3000;
            menu_proj_from = acsel_path_proj[i];
            menu_proj_to = acsel_path_proj[acsel_path_index];
        }
        if (menu_scene_time >= acsel_path_start[5])
            menu_scene_time = 0;
        cnt = &menu_move_step;
        lim = acsel_path_len[acsel_path_index];
        menu_scene_time++;
    }
    acsel_frames++;
    if (*cnt <= lim) {
        ra = vec_lerp((VECTOR *)&menu_cam.c[1].from, (VECTOR *)&menu_cam.c[1].to, *cnt, lim);
        cam_view.at = ra;
        rb = vec_lerp((VECTOR *)&menu_cam.c[0].from, (VECTOR *)&menu_cam.c[0].to, *cnt, lim);
        cam_view.eye = rb;
        menu_proj_dist = (menu_proj_to - menu_proj_from) * *cnt / lim + menu_proj_from;
        *cnt += 1;
    }

    k = (0x5DC - cam_view.at.vx) / 3000;
    SetGeomScreen(menu_proj_dist);
    SetGeomOffset(0xA0, 0x140);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);
    m = *(Blk32 *)&cam_view.m;
    v[0] = cam_view.eye.vx + k * 3000;
    v[1] = cam_view.eye.vy;
    v[2] = cam_view.eye.vz;
    cam_set_eye((int *)&cam_view, v);
    SetTransMatrix((MATRIX *)&cam_view);
    SetRotMatrix((MATRIX *)&m);
    if (acsel_load_index == k) {
        hgr_upload_aircraft_tex(acsel_types[k], k);
        acsel_load_index = -1;
    }
    if (acsel_frames == 0x10)
        menu_snd_queue |= 0x100;
    if (acsel_frames > 0x10) {
        hgr_draw_floor();
        hgr_draw_props();
        if (acsel_takeoff == 1) {
            tab = acsel_takeoff_pitch;
            if (acsel_takeoff_tick == 0) {
                snd_play(0x18, 0x30, 0x30);
                cdq_stream_ctl(2, 0, 0);
            }
            if (acsel_takeoff_tick < 0x40) {
                t = acsel_takeoff_tick * acsel_takeoff_tick >> 3;
                t = (t & 0x7F) + ((t & 0xFFF80) << 1);
                snd_set_note(0x18, t + 0x2100);
            }
            if (acsel_takeoff_tick == 0x40)
                snd_play(0x1A, 0x40, 0x40);
            v[0] = k * 3000;
            v[1] = 0;
            if (acsel_takeoff_tick > 0x40) {
                if (acsel_takeoff_tick == acsel_takeoff_end - 1)
                    u = acsel_takeoff_end - 0x42;
                else
                    u = acsel_takeoff_tick - 0x40;
                v[2] = -(u * u >> 3);
            } else
                v[2] = 0;
            if (acsel_takeoff_tick < 0x60)
                r[0] = tab.s[acsel_takeoff_tick] / 8;
            else
                r[0] = 0;
            r[2] = 0;
            r[1] = 0;
            cam_model_matrix(&cam_view, v, r);
            if (acsel_takeoff_tick >= 0x40 || (frame_counter & 1))
                acsel_takeoff_tick++;
            if (acsel_skip < 3) {
                if (pad_pressed & 0x4000000)
                    acsel_skip++;
                if (pad_pressed & 0x2000000)
                    acsel_skip = 3;
            }
            if (acsel_skip == 3) {
                acsel_skip = 4;
                acsel_takeoff_end = acsel_takeoff_tick + 1;
            }
            if (acsel_takeoff_tick == acsel_takeoff_end) {
                menu_page_step = 9;
                menu_snd_queue |= 0x20;
            }
        } else {
            acsel_skip = 0;
            acsel_takeoff_end = 0xC0;
            snd_stop(0x18);
            snd_stop(0x1A);
        }
        if (menu_page_switching == 1 && menu_page_switch_latch == menu_page_switching) {
            acsel_takeoff_tick = 0;
            win_count = 0;
            acsel_takeoff = 0;
        }
        mmdl_render_aircraft(acsel_types[k], k, 0);
        r[2] = 0;
        r[1] = 0;
        r[0] = 0;
        RotMatrix((SVECTOR *)r, (MATRIX *)&m2);
        SetRotMatrix((MATRIX *)&m);
        SetMulRotMatrix((MATRIX *)&m2);
        mmdl_render_aircraft(acsel_types[k] + 0x10, k, 0);
        mmdl_render_aircraft(acsel_types[k] + 0x20, k, 0);
    } else {
        mmdl_render_ft((unsigned char *)mmdl_models[2]);
        mmdl_render_dark(acsel_types[k], k, 0);
    }

    if (acsel_takeoff_tick == 0 && menu_page_step == 0
        && win_recs->y == win_recs->to_y) {
        acsel_draw_gauges(acsel_types[k++]);
    } else {
        if (acsel_takeoff_tick == 1) {
            menu_title = -1;
            for (j = 0; j < 16; j++) {
                win_active = -1;
                if (j != k) {
                    Win *e = EN(j);
                    e->to_y = -0x40;
                    e->state = 3;
                    e->from_x = e->x;
                    e->from_y = e->y;
                    e->from_w = e->w;
                    e->from_h = e->h;
                }
            }
        }
        k++;
    }

    v[0] = cam_view.eye.vx + k * 3000;
    if (k >= 0 && k < acsel_count) {
        v[1] = cam_view.eye.vy;
        v[2] = cam_view.eye.vz;
        cam_set_eye((int *)&cam_view, v);
        SetTransMatrix((MATRIX *)&cam_view);
        SetRotMatrix((MATRIX *)&m);
        if (acsel_load_index == k) {
            hgr_upload_aircraft_tex(acsel_types[k], k);
            acsel_load_index = -1;
        }
        mmdl_render_dark(acsel_types[k], k, 0);
        mmdl_render_ft((unsigned char *)mmdl_models[2]);
        if (menu_tick & 0x20)
            acsel_draw_marker(k, -0x3E8, -0x1388);
        else
            acsel_draw_marker(k, 0x3E8, -0x1B58);
    }
    SetRotMatrix((MATRIX *)&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Draws model mmdl_models[4] beside aircraft slot i of the aircraft select,
   at offset x or y along the row (by the camera's facing); acsel_draw passes
   one of two offsets by menu_tick bit 0x20, so it bobs between them. */
void acsel_draw_marker(int i, int x, int y) {
    int v[3];
    if (cam_view.m.m[0][2] > 0) {
        v[0] = cam_view.eye.vx + x + i * 3000;
    } else {
        v[0] = cam_view.eye.vx + y + i * 3000;
    }
    v[1] = cam_view.eye.vy;
    v[2] = cam_view.eye.vz;
    cam_set_eye((int *)&cam_view, v);
    SetTransMatrix((MATRIX *)&cam_view);
    SetRotMatrix((MATRIX *)&cam_view);
    mmdl_render_ft((unsigned char *)mmdl_models[4]);
}

/* Allocates the hangar floor: two rings of 16 points (and a centre) at
   hgr_floor_rings and 32 shaded quads per buffer at hgr_floor_quads shading from the
   centre outwards to black; then the gauge primitives. */
void hgr_init_floor(void)
{
    int i;
    int j;
    int k;
    int n;
    int n0;
    unsigned char col[3][4];
    void **pp;
    void **pp2;
    char *p;
    char *base;
    POLY_G4 *q;

    j = 0;
    n0 = 0x400;
    pp = hgr_floor_rings;

    while (j < 2) {
        *pp = sys_heap_alloc(0x88);
        i = 0;
        pp2 = pp;
        n = n0;
        while (i < 0x10) {
            ((SVECTOR *)*pp2)[i].vx = (mat_sin(n) << j) >> 5;
            ((SVECTOR *)*pp2)[i].vy = 0;
            ((SVECTOR *)*pp2)[i].vz =
                (mat_sin(i << 8) << j) >> 5;
            n -= 0x100;
            i++;
        }
        j++;
        pp++;
    }

    p = (char *)hgr_floor_rings[0];
    base = (char *)hgr_floor_quads;
    ((SVECTOR *)p)[16].vz = 0;
    ((SVECTOR *)p)[16].vy = 0;
    ((SVECTOR *)p)[16].vx = 0;

    p = (char *)hgr_floor_rings[1];
    k = 0;
    ((SVECTOR *)p)[16].vz = 0;
    ((SVECTOR *)p)[16].vy = 0;
    ((SVECTOR *)p)[16].vx = 0;

    col[0][0] = 0x80;
    col[0][1] = 0x80;
    col[0][2] = 0xB0;
    col[1][0] = 0x60;
    col[1][1] = 0x60;
    col[1][2] = 0x90;
    col[2][0] = 0;
    col[2][1] = 0;
    col[2][2] = 0;

    while (k < 8) {
        *(void **)base = sys_heap_alloc(0x480);
        j = 0;
        while (j < 0x20) {
            q = (POLY_G4 *)*(void **)base + j;
            setTagLen(q, 8);
            *(u_long *)&q->r0 = 0x38000000;

            if (j < 0x10) {
                q->r0    = col[0][0];
                q->g0    = col[0][1];
                q->b0    = col[0][2];
                q->r1  = col[1][0];
                q->g1  = col[1][1];
                q->b1  = col[1][2];
                q->r2 = col[0][0];
                q->g2 = col[0][1];
                q->b2 = col[0][2];
                q->r3 = col[1][0];
                q->g3 = col[1][1];
                q->b3 = col[1][2];
            } else {
                q->r0    = col[1][0];
                q->g0    = col[1][1];
                q->b0    = col[1][2];
                q->r1  = col[2][0];
                q->g1  = col[2][1];
                q->b1  = col[2][2];
                q->r2 = col[1][0];
                q->g2 = col[1][1];
                q->b2 = col[1][2];
                q->r3 = col[2][0];
                q->g3 = col[2][1];
                q->b3 = col[2][2];
            }

            if (j != 0) {
                *(u32 *)(q - 1) =
                    (*(u32 *)(q - 1) & 0xFF000000) |
                    ((uintptr_t)q & 0xFFFFFF);
            }
            j++;
        }
        k += 4;
        base += sizeof(void *);
    }

    acsel_init_gauges();
}

/* Draws the hangar floor. Projects two rings of 17 points with the GTE and
   fills the 32 quad texture
   coordinates of the ring primitives, then links the last one into the
   current ordering table. */
void hgr_draw_floor(void)
{
    struct {
        u16 uv[2][17][2];
        u16 out[2][17];
    } s;
    int i, j, k, m;
    int t0, t1;
    u16 *p UNSET_INIT(0);
    int idx;
    u32 *ot;

    i = 0;
    for (; i < 2; i++) {
        for (j = 0; j < 17; j++) {
            s.out[i][j] = RotTransPers((SVECTOR *)((u8 *)hgr_floor_rings[i] + j * 8),
                                        (int *)s.uv[i][j], (long *)&t0, (long *)&t1);
        }
    }

    i = 0;
    for (; i < 32; i++) {
        p = (u16 *)((u8 *)hgr_floor_quads[disp_buf] + i * 0x24);
        if (i < 16) {
            m = i + 1;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][16][0];
            p[5] = s.uv[0][16][1];
            p[8] = s.uv[0][i][0];
            p[9] = s.uv[0][i][1];
            p[12] = s.uv[0][16][0];
            p[13] = s.uv[0][16][1];
            p[16] = s.uv[0][m][0];
            p[17] = s.uv[0][m][1];
        } else {
            k = i - 16;
            m = i - 15;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][k][0];
            p[5] = s.uv[0][k][1];
            p[8] = s.uv[1][k][0];
            p[9] = s.uv[1][k][1];
            p[12] = s.uv[0][m][0];
            p[13] = s.uv[0][m][1];
            p[16] = s.uv[1][m][0];
            p[17] = s.uv[1][m][1];
        }
    }

    idx = disp_buf;
    ot = (u32 *)(*(char **)(idx * sizeof(u32 *) + disp_cur_slot + OFFSET_OF(DispSlot, ot)) + 0x1FFC);
    setaddr(p, getaddr(ot));
    setaddr(*(char **)(idx * sizeof(u32 *) + disp_cur_slot + OFFSET_OF(DispSlot, ot)) + 0x1FFC, hgr_floor_quads[idx]);
}

/* Draws the hangar models mmdl_models[0], [1] and [3]. */
void hgr_draw_props(void) { mmdl_render_ft((unsigned char *)mmdl_models[0]); mmdl_render_ft((unsigned char *)mmdl_models[1]); mmdl_render_ft((unsigned char *)mmdl_models[3]); }

/* Loads aircraft a for display slot b: unpacks its data and uploads its
   texture and palette. */
void hgr_load_aircraft(int a, int b) { hgr_unpack_aircraft(a, b); hgr_upload_aircraft_tex(a, b); }

/* Uploads the unpacked aircraft data at hgr_unpack_buf to VRAM: a 128-entry
   palette row and a 64x256 texture, at one of two places by the parity of
   slot a1. */
void hgr_upload_aircraft_tex(int a0, int a1) {
    TimHead *p = (TimHead *)hgr_unpack_buf;
    RECT r, r2;
    r.x = (a1 & 1) ? 0x180 : 0x100;
    r.y = 0x1EA;
    r.w = 0x80;
    r.h = 1;
    LoadImage(&r, (u_long *)p->clut.data);
    r2.x = (a1 & 1) ? 0x340 : 0x300;
    r2.y = 0;
    r2.w = 0x40;
    r2.h = 0x100;
    /* FAKE(expr): the pixel block's data, 0x14 being the file head and that block's own; as the data member of a TimBlock after the palette the two addends swap */
    LoadImage(&r2, (u_long *)((u8 *)p + ((p->clut.len >> 2) << 2) + 0x14));
    DrawSync(0);
}

/* Unpacks entry a of the aircraft archive sys_parts into hgr_unpack_buf. Both
   callers pass the display slot as well, which it does not use. */
void hgr_unpack_aircraft(int a, int b) { lzss_decode((u8 *)((intptr_t)sys_parts[0] + *(int *)((char *)sys_parts[0] + a * 4 + 4)), hgr_unpack_buf); }

/* Queues a box: six green TILE strokes marking its corners and edges, and
   a black semi-transparent TILE filling it. */
void menu_draw_frame(int x, int y, int w, int h)
{
    TILE *tile;
    int i;
    int code;

    for (i = 0; i < 6; i++) {
        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        code = tile->code;
        tile->r0 = 0;
        tile->g0 = 0xFF;
        tile->b0 = 0;

        code &= 0xFD;
        tile->code = code;

        if (i == 0) {
            tile->x0 = x;
            tile->y0 = y + h;
            tile->w = w;
            tile->h = 2;
        } else if (i == 1) {
            tile->x0 = x + w / 2;
            tile->y0 = y + h - 8;
            tile->w = i;
            tile->h = 8;
        } else if (i == 2) {
            tile->x0 = x + w - 1;
            tile->y0 = y + h - 0x10;
            tile->w = 1;
            tile->h = 0x10;
        } else if (i == 3) {
            tile->x0 = x;
            tile->y0 = y;
            tile->w = w;
            tile->h = 2;
        } else if (i == 4) {
            tile->x0 = x + w / 2;
            tile->y0 = y + 2;
            tile->w = 1;
            tile->h = 8;
        } else if (i == 5) {
            tile->x0 = x + w - 1;
            tile->y0 = y + 2;
            tile->w = 1;
            tile->h = 0x10;
        }

        addPrim((u32 *)(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 2),
                (u32 *)tile);
        menu_tile_count++;
    }

    tile = menu_tile_prims[disp_buf] + menu_tile_count;
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    tile->x0 = x;
    tile->y0 = y;
    tile->w = w;
    tile->h = h;

    tile->code |= 2;

    addPrim((u32 *)(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 3),
            (u32 *)tile);
    menu_tile_count++;
}

/* The aircraft selection's camera path and captions: their strings follow
   acsel_takeoff_pitch. */
int acsel_path_start[6] = { 0x100, 0x180, 0x280, 0x380, 0x3C0, 0x4C0 };
int acsel_path_len[6] = { 0x100, 0x60, 0x100, 0xE0, 0x40, 0x100 };
V16 acsel_path_eye[6] = {
    { { 0x320, -800, 0x708 } },
    { { 0x190, -100, 0x4B0 } },
    { { 0xBB8, -600 } },
    { { 0x12C, -200, -1200 } },
    { { 0, -800, -1800 } },
    { { -200, -3000 } },
};
int acsel_path_proj[6] = { 0x180, 0xEA, 0x2AC, 0xEA, 0x180, 0x180 };
V16 acsel_path_target[6] = {
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
    { { 0, -100 } },
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
};
#if defined(REGION_FRA)
char *D_800B16D4[24] = {
    "Stable et facile \340 manier",
    "Bon \351quilibre et facile \340 manier",
    "Stable et facile \340 manier",
    "Excellent en attaque au sol",
    "Bon \351quilibre et excellente souplesse",
    "Excellente souplesse",
    "Excellent en d\351fense, \nexcellent en attaque au sol",
    "Bon \351quilibre et excellente souplesse",
    "Excellent en combat a\351rien",
    "Furtif",
    "Bon \351quilibre",
    "Bon \351quilibre",
    "Excellent en attaque au sol",
    "Bon \351quilibre et excellente souplesse",
    "Furtif",
    "Furtif",
    "Bon \351quilibre",
    "Excellente stabilit\351",
    "Excellent en d\351fense, \nexcellent en attaque au sol",
    "Bon \351quilibre et excellente stabilit\351",
    "Excellent en d\351fense, \nexcellent en combat a\351rien",
    "Excellente souplesse",
    "Excellente souplesse, \nexcellente puissance de tir",
    "Stup\351fiant dans tous les cas !",
}; /* the caption per aircraft type (Europe: D_800AF698) */
#elif defined(REGION_GER)
char *D_800B16D4[24] = {
    "Stabil und leicht zu kontrollieren.",
    "Gut ausbalanciert und leicht zu kontrollieren.",
    "Stabil und leicht zu kontrollieren.",
    "Sehr gut im Bodenangriff.",
    "Gut ausbalanciert und sehr wendig.",
    "Sehr wendig.",
    "Sehr gut in der Verteidigung, \nsehr gut im Bodenangriff.",
    "Gut ausbalanciert und sehr wendig.",
    "Sehr gut im Luftkampf.",
    "Sehr gut f\374r \334berraschungsangriff.",
    "Gut ausbalanciert.",
    "Gut ausbalanciert.",
    "Sehr gut im Bodenangriff.",
    "Gut ausbalanciert und sehr wendig.",
    "Sehr gut f\374r \334berraschungsangriff.",
    "Sehr gut f\374r \334berraschungsangriff.",
    "Gut ausbalanciert.",
    "Sehr stabil.",
    "Sehr gut in der Verteidigung, \nsehr gut im Bodenangriff.",
    "Gut ausbalanciert und sehr stabil.",
    "Sehr gut in der Verteidigung, \nsehr gut im Luftkampf.",
    "Sehr wendig.",
    "Sehr wendig und sehr gute Feuerkraft.",
    "\334berzeugend in allen Bereichen !",
}; /* the caption per aircraft type (Europe: D_800AF698) */
#elif defined(REGION_JAPAN)
char *D_800B16D4[24] = {
    "\210\300\222\350\220\253\202\311\227D\202\352\202\275\210\265\202\242\202\342\202\267\202\242\213@\221\314\202\305\202\267\201B",
    "\203o\203\211\203\223\203X\202\314\202\346\202\242\210\265\202\242\202\342\202\267\202\242\213@\221\314\202\305\202\267\201B",
    "\210\300\222\350\220\253\202\311\227D\202\352\202\275\210\265\202\242\202\342\202\267\202\242\213@\221\314\202\305\202\267\201B",
    "\221\316\222n\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\213@\223\256\220\253\202\311\227D\202\352\202\275\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\213@\223\256\220\253\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\221\317\213v\227\315\201^\221\316\222n\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\213@\223\256\220\253\202\311\227D\202\352\202\275\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\221\316\213\363\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\203X\203e\203\213\203X\220\253\224\\\202\360\216\235\202\302\213@\221\314\202\305\202\267\201B",
    "\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\221\316\222n\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\213@\223\256\220\253\202\311\227D\202\352\202\275\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\203X\203e\203\213\203X\220\253\224\\\202\360\216\235\202\302\213@\221\314\202\305\202\267\201B",
    "\203X\203e\203\213\203X\220\253\224\\\202\360\216\235\202\302\213@\221\314\202\305\202\267\201B",
    "\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\210\300\222\350\220\253\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\221\317\213v\227\315\201^\221\316\222n\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\210\300\222\350\220\253\202\311\227D\202\352\202\275\203o\203\211\203\223\203X\202\314\202\346\202\242\213@\221\314\202\305\202\267\201B",
    "\221\317\213v\227\315\201^\221\316\213\363\215U\214\202\227\315\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\213@\223\256\220\253\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\215U\214\202\227\315\201^\213@\223\256\220\253\202\311\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
    "\221S\202\304\202\311\202\250\202\242\202\304\227D\202\352\202\275\213@\221\314\202\305\202\267\201B",
}; /* the caption per aircraft type (Europe: D_800AF698) */
#endif
#if defined(REGION_EUR)
char *D_800AF698[24] = {
    "Stable and easy to control",
    "Well balanced and easy to control",
    "Stable and easy to control",
    "Excellent ground attack",
    "Well balanced with excellent mobility",
    "Excellent mobility",
    "Excellent defense, excellent ground attack",
    "Well balanced with excellent mobility",
    "Excellent air to air combat",
    "Stealth capability",
    "Well balanced",
    "Well balanced",
    "Excellent ground attack",
    "Well balanced with excellent mobility",
    "Stealth capability",
    "Stealth capability",
    "Well balanced",
    "Excellent stability",
    "Excellent defense, excellent ground attack",
    "Well balanced with excellent stability",
    "Excellent defense, excellent air to air combat",
    "Excellent mobility",
    "Excellent mobility, excellent fire power",
    "Awesome in all aspects !",
}; /* Europe only: a caption per aircraft type */
#endif

/* Allocates the 14 flat quads per buffer of the performance gauges and
   clears the seven bar widths at acsel_gauge_w. */
void acsel_init_gauges(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        acsel_gauge_prims[i] = (POLY_F4 *)sys_heap_alloc(0x150);
        for (j = 0; j < 14; j++) {
            SetPolyF4(acsel_gauge_prims[i] + j);
        }
    }
    for (j = 6; j >= 0; j--) {
        acsel_gauge_w[j] = 0;
    }
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the 24 aircraft captions (D_800B16D4). */
void acsel_load_captions(void)
{
    int i;

    for (i = 0; i < 0x18; i++)
        caption_glyphs_load(D_800B16D4[i]);
}
#endif

/* Draws the selected aircraft's performance gauges (Power, Defense,
   Mobility, Stability, Climbing ability, Air to air combat, Ground attack;
   str_stealth_fighter is "STEALTH FIGHTER"). Seven horizontal gauge bars with their
   labels: each bar's width
   in acsel_gauge_w moves towards value * 12 + 8 (the values come from row
   menu_ac_types[arg0] of the acsel_stats table) by 1 per call, or 2 while it
   is 0x11 or more away, and is
   drawn as two flat quads in the colour acsel_gauge_colors[i] and a darker shade.
   The bars start at x = 0, the panel's left edge, and the row i of the seven
   is at y + 0x12 with y = 0x118 + 0x14 * i (the USA release; the other
   regions' top is set above), the labels at x = 0x10 (a shadow at 0x11).
   Rows 9, 14, 15 and 23 get the extra label str_stealth_fighter. In Europe, at
   difficulty 0 the panel moves up 0x1C and a caption from D_800AF698 is
   drawn below it (caption_print_font1); in France, Germany and Japan it moves up
   0x2C and the caption is D_800B16D4's (MENU_CAPTION). The width is a count
   of the calls, so the bars grow with the frames drawn, not with the time. */
void acsel_draw_gauges(int arg0)
{
    char *xs[7] = {
        "Power", "Defense", "Mobility", "Stability",
        "Climbing ability", "Air to air combat", "Ground attack",
    };
    int i;
    int y;
    int h;
    int id;
    unsigned char b, r, g;
    POLY_F4 *p;
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    int top;
#endif

    id = *(unsigned char *)(menu_ac_types + arg0);
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if (save_slot_rec->level == 0) {
#ifdef HAS_CAPTION
        top = 0xEC;
        MENU_CAPTION(D_800B16D4[id]);
#else
        top = 0xFC;
        caption_print_font1(D_800AF698[id]);
#endif
    } else {
        top = 0x118;
    }
    menu_draw_frame(0, top, 0x80, 0xA0);
    y = top;
#else
    menu_draw_frame(0, 0x118, 0x80, 0xA0);
    y = 0x118;
#endif
    for (i = 0; i < 7; i++) {
        h = *(unsigned char *)(acsel_stats + (id * 7 + i)) * 12 + 8;
        if (acsel_gauge_w[i] < h) {
            if (h - acsel_gauge_w[i] < 0x11)
                acsel_gauge_w[i] = acsel_gauge_w[i] + 1;
            else
                acsel_gauge_w[i] = acsel_gauge_w[i] + 2;
        }
        if (h < acsel_gauge_w[i]) {
            if (acsel_gauge_w[i] - h < 0x11)
                acsel_gauge_w[i] = acsel_gauge_w[i] - 1;
            else
                acsel_gauge_w[i] = acsel_gauge_w[i] - 2;
        }
        h = acsel_gauge_w[i];
        r = acsel_gauge_colors[i].r;
        g = acsel_gauge_colors[i].g;
        b = acsel_gauge_colors[i].b;
        p = &acsel_gauge_prims[disp_buf][i * 2];
        p->y2 = y + 0x18;
        p->y3 = y + 0x18;
        p->r0 = r - 0x50;
        p->g0 = g - 0x50;
        p->b0 = b - 0x50;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->x3 = h;
        addPrim((P_TAG *)(((unsigned int *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 2), p);
        p = &acsel_gauge_prims[disp_buf][i * 2 + 1];
        if (h < 8)
            h = 8;
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->y2 = y + 0xE;
        p->x3 = h - 4;
        p->y3 = y + 0xE;
        addPrim((P_TAG *)(((unsigned int *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 2), p);
        menu_font = 4;
        menu_font_clut = 3;
        menu_print(xs[i], 0x11, y + 0x14);
        menu_font_clut = 1;
        menu_print(xs[i], 0x10, y + 0x12);
        y += 0x14;
    }
    if (id == 9 || id == 0xE || id == 0xF || id == 0x17)
        menu_print("STEALTH FIGHTER", 0x10, USA_EUR_JPN(0x104, top - 0x14));
    menu_font = 1;
    menu_font_clut = 0;
}

/* The menu tables: their strings follow acsel_draw_gauges' literals. */
Rgb3 acsel_gauge_colors[8] = {
    { 0xE0, 0x60, 0x60 },
    { 0xE0, 0xA0, 0x60 },
    { 0xE0, 0xE0, 0x60 },
    { 0x80, 0xE0, 0x60 },
    { 0x60, 0xE0, 0x80 },
    { 0x60, 0x80, 0xE0 },
    { 0x60, 0x60, 0xE0 },
    { 0 },
};
/* Five aircraft names, as arrays: the names table further down has the same
   texts as literals of its own. */
char str_ac_adf01[8] = "ADF-01";
char str_ac_f15s[8] = "F-15S";
char str_ac_f22[8] = "F-22";
char str_ac_fa18e[8] = "F/A-18E";
char str_ac_f14[8] = "F-14";
char *brief_ace_ac_names[5] = { str_ac_f14, str_ac_fa18e, str_ac_f22, str_ac_f15s, str_ac_adf01 };
char *brief_ace_values[5] = { "31000", "32500", "36000", "37500", "45000" };
char menu_ac_order_0[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
};
char menu_ac_order_1[16] = {
    0, 0x10, 5, 3, 4, 0x11, 0x12, 7,
    0x13, 9, 0x14, 0x15, 0x0B, 0x16, 0x0E, 0x17,
};
char *menu_obj_name_tbl[55] = {
    "A-4",
    "F-4",
    "KF-C7",
    "A-6",
    "F-16",
    "X-29",
    "A-10",
    "MiG-29",
    "F-14",
    "F-117A",
    "R-M01",
    "EF-2000",
    "F/A-18E",
    "Su-35",
    "YF-23A",
    "F-22",
    "MiG-21",
    "SF-35",
    "Su-25",
    "TND-F3",
    "MiG-31",
    "SF-39",
    "F-15S",
    "XFA-27",
    "BS-2B",
    "A-7",
    "SF-37",
    "Mr-2000",
    "JF-2A",
    "F-15E",
    "F-20",
    "XF-3",
    "Su-37",
    "AV-8B",
    "YAK-141",
    "F/A-18D",
    "ADF-01",
    "",
    "AH-64",
    "RAH-66",
    "MiL-24",
    "CH-47",
    "B-1",
    "B-2",
    "B-52",
    "XB-70",
    "SR-71",
    "E-767",
    "C-5",
    "C-17",
    "C-130",
    "B-10",
    "CONTAINER",
    "XB-10",
    "SLBM",
};
char *menu_target_name_tbl[19] = {
    "SUPERFLY",
    "RICOCHET",
    "D.COWBOY",
    "RAZORBACK",
    "TALLMAN",
    "METAL SPHERE",
    "STALKER",
    "HANGMEN",
    "MAX",
    "GOOSE",
    "D.R.2000",
    "DAO",
    "JIAN",
    "XIAO",
    "FOX FORCE FOUR",
    "",
    "Z.O.E.",
    "",
    "SHIP",
};
char acsel_stat_tbl[168] = {
    3, 2, 2, 9, 2, 4, 6, 5,
    3, 3, 7, 4, 4, 4, 5, 3,
    2, 8, 4, 4, 4, 4, 4, 3,
    7, 3, 4, 8, 7, 3, 4, 6,
    5, 6, 6, 7, 2, 6, 2, 6,
    5, 4, 2, 7, 5, 0x0A, 2, 4,
    9, 7, 4, 5, 6, 8, 6, 6,
    8, 6, 5, 7, 8, 8, 6, 6,
    6, 4, 5, 6, 6, 8, 7, 4,
    5, 4, 7, 6, 6, 8, 4, 6,
    3, 8, 7, 6, 8, 5, 6, 6,
    8, 6, 9, 9, 6, 8, 7, 9,
    8, 8, 9, 6, 6, 9, 8, 8,
    8, 8, 5, 7, 0x0A, 9, 8, 8,
    4, 3, 3, 5, 4, 4, 4, 6,
    4, 4, 7, 5, 4, 6, 3, 8,
    6, 8, 2, 6, 9, 7, 4, 5,
    0x0A, 7, 6, 8, 9, 9, 3, 7,
    0x0A, 9, 6, 8, 3, 9, 5, 8,
    8, 7, 9, 6, 8, 7, 0x0A, 8,
    8, 0x0A, 0x0A, 0x0A, 7, 0x0A, 0x0A, 0x0A,
};
char menu_obj_value_tbl[388] = {
    0xCA, 8, 0, 0, 0xC4, 9, 0, 0,
    0xB8, 0x0B, 0, 0, 0xB8, 0x0B, 0, 0,
    0x94, 0x11, 0, 0, 0x9A, 0x10, 0, 0,
    0x88, 0x13, 0, 0, 0x7C, 0x15, 0, 0,
    0x70, 0x17, 0, 0, 0x64, 0x19, 0, 0,
    0x5E, 0x1A, 0, 0, 0x34, 0x21, 0, 0,
    0x4C, 0x1D, 0, 0, 0x10, 0x27, 0, 0,
    4, 0x29, 0, 0, 0xF8, 0x2A, 0, 0,
    0xD0, 7, 0, 0, 0xA6, 0x0E, 0, 0,
    0x82, 0x14, 0, 0, 0x8E, 0x12, 0, 0,
    0x40, 0x1F, 0, 0, 0x4C, 0x1D, 0, 0,
    0xD4, 0x30, 0, 0, 0xA8, 0x61, 0, 0,
    0xC4, 9, 0, 0, 0xB8, 0x0B, 0, 0,
    0x88, 0x13, 0, 0, 0xA0, 0x0F, 0, 0,
    0x64, 0x19, 0, 0, 0x40, 0x1F, 0, 0,
    0x94, 0x11, 0, 0, 0x98, 0x3A, 0, 0,
    0x10, 0x27, 0, 0, 0xA0, 0x0F, 0, 0,
    0x94, 0x11, 0, 0, 0xA0, 0x0F, 0, 0,
    0x20, 0x4E, 0, 0, 0, 0, 0, 0,
    0xE8, 3, 0, 0, 0xD0, 7, 0, 0,
    0xD0, 7, 0, 0, 0xE8, 3, 0, 0,
    0x10, 0x27, 0, 0, 0x98, 0x3A, 0, 0,
    0xE0, 0x2E, 0, 0, 0x98, 0x3A, 0, 0,
    0x58, 0x1B, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x10, 0x27, 0, 0,
    0x88, 0x13, 0, 0, 0xA8, 0x61, 0, 0,
    0xB8, 0x0B, 0, 0, 0xA8, 0x61, 0, 0,
    0x50, 0xC3, 0, 0, 0xE8, 3, 0, 0,
    0xE8, 3, 0, 0, 0xE8, 3, 0, 0,
    0xE8, 3, 0, 0, 0, 0, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7, 0, 0,
    0, 0, 0, 0, 0xE8, 3, 0, 0,
    0, 0, 0, 0, 0x88, 0x13, 0, 0,
    0x88, 0x13, 0, 0, 0x88, 0x13, 0, 0,
    0, 0, 0, 0, 0x78, 0xEC, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x10, 0x27, 0, 0,
    0xE0, 0x2E, 0, 0, 0xE0, 0x2E, 0, 0,
    0x98, 0x3A, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x20, 0x4E, 0, 0,
    0x98, 0x3A, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x50, 0x46, 0, 0,
    0x20, 0x4E, 0, 0, 0x20, 0x4E, 0, 0,
    0x20, 0x4E, 0, 0, 0xF0, 0x55, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x10, 0x27, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7,
};
short debrief_points_tbl[88] = {
    0x0014, 0x0014, 0x0014, 0x0014, 0x001E, 0x001E, 0x0028, 0x0028,
    0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0032, 0x0032,
    0x0014, 0x0014, 0x0028, 0x001E, 0x0032, 0x0028, 0x003C, 0x0032,
    0x0014, 0x0014, 0x001E, 0x001E, 0x0028, 0x0032, 0x001E, 0x0028,
    0x0032, 0x001E, 0x001E, 0x001E, 0x0064, 0, 0x000A, 0x0014,
    0x000F, 0x000A, 0x0028, 0x0028, 0x0028, 0x003C, 0x003C, 0x001E,
    0x0028, 0x001E, 0x001E, 0x0064, 0x0014, 0x0064, 0x00C8, 0x000A,
    0x0014, 0x001E, 0x000A, 0, 0x000F, 0x0019, 0x0023, 0x0014,
    0, 0x000A, 0, 0x000A, 0x0014, 0x0064, 0, -50,
    -20, 0, 0, 0x0064, 0x0064, 0x0064, 0x0096, 0x0096,
    0x0096, 0x0096, 0x0096, 0x00C8, 0x00C8, 0x00C8, 0x00C8, 0x00C8,
};
#if defined(REGION_JPN)
unsigned int D_800B14F8[4] = { 0x00C800C8, 0, 0x00640000, 0x00140014 }; /* no symbol: nothing refers to these bytes */
#endif
#if defined(REGION_JPN1)
unsigned int D_800B14A0[4] = { 0x00C800C8, 0, 0x00640000, 0x00140014 }; /* no symbol: nothing refers to these bytes */
#endif
#if defined(REGION_JAPAN)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
unsigned int D_800AF6EC __attribute__((section(".data"))) = 0;
#else
unsigned int D_800AF6EC[5] = { 0x00C800C8, 0, 0x00640000, 0x00140014 };
#endif
char *msel_choice_name_tbl[34] = {
    "Interception of invasion unit",
    "Pursuit of reconnaissance unit",
    "Surprise attack on the supply bay",
    "Attack on the front base",
    "The destruction of the offshore oil field",
    "The breakthrough at the ravine base",
    "Night-time pursuit plane",
    "Attack on the mine",
    "Escorting our attack operation",
    "High altitude chase",
    "Interrupt the enemy's supply operation",
    "Taking over the enemy arms production base",
    "Destroying the enemy's Prototype Bomber",
    "MISSION 14",
    "Assault of the mobile fleet",
    "Breaking into the enemy submarine base",
    "Taking over the hydraulic power plant",
    "MISSION 18",
    "Destruction of the enemy missile silo base",
    "MISSION 20",
    "Attack on the enemy's elementary particle lab",
    "Escorting the break-through-channel operation",
    "Pursuit on the enemy's transport plane unit",
    "Low altitude surprise attack operation",
    "Breaking into the geothermal plant base",
    "Attack on the enemy's assembled fleet",
    "Rescue operation of the downed plane",
    "Destroying the coast radar facility",
    "Breaking through the enemy's last defense line",
    "Attack on the enemy controlled city",
    "Attack on the enemy's headquarters",
    "Pursuit of giant submarine",
    "Attack on the enemy's headquarters fortress",
    "hohoho",
};
char *msel_mission_caption_tbl[33] = {
    USA_FRA_GER("\220N\215U\225\224\221\340\214}\214\202", "[Intercepter unit\351 ennemie]", "[Abfangen der Invasionseinheit]"),
    USA_FRA_GER("\222\343\216@\225\224\221\340\222\307\214\202", "[Chasser unit\351 de reconnaissance]", "[Verfolgung einer Aufkl\344rungseinheit]"),
    USA_FRA_GER("\225\342\213\213\215`\212\357\217P", "[Attaque surprise sur baie de ravitaillement]", "[\334berraschungsangriff \n@@@@auf die Versorgungsbucht]"),
    USA_FRA_GER("\221O\220\374\212\356\222n\215U\214\202", "[Attaque de la position de front ennemie]", "[Angriff auf den Frontst\374tzpunkt]"),
    USA_FRA_GER("\212C\217\343\226\373\223c\224j\211\363", "[Destruction de champ p\351trolif\350re maritime]", "[Die Zerst\366rung der \326lfelder vor der K\374ste]"),
    USA_FRA_GER("\213\254\222J\212\356\222n\223\313\224j", "[Perc\351e du camp ennemi de la vall\351e]", "[Der Durchbruch bei der Schluchtbasis]"),
    USA_FRA_GER("\226\351\212\324\222\307\214\202\220\355", "[Chasse nocturne]", "[N\344chtlicher Verfolgungsflug]"),
    USA_FRA_GER("\216\221\214\271\215\314\214@\217\352\215U\214\202", "[Attaque contre mine ennemie]", "[Angriff auf die Mine]"),
    USA_FRA_GER("\224\232\214\202\215\354\220\355\214\354\211q", "[Escorter op\351ration de bombardement]", "[R\374ckendeckung f\374r unsere Angriffsoperation]"),
    USA_FRA_GER("\215\202\215\202\223x\222\307\214\202\220\355", "[Poursuite en haute altitude]", "[Verfolgung im H\366henflug]"),
    USA_FRA_GER("\225\342\213\213\215\354\220\355\221j\216~", "[Interrompre op\351ration de ravitaillement ennemie]", "[Unterbrechung \n@@@@der feindlichen Nachschuboperation]"),
    USA_FRA_GER("\225\272\212\355\220\266\216Y\212\356\222n\222D\216\346", "[Prendre installation \n@@@@de production d'armes ennemie]", "[Einnahme \n@@@der gegnerischen Waffenproduktionsbasis]"),
    USA_FRA_GER("\216\216\215\354\224\232\214\202\213@\224j\211\363", "[D\351truire prototype de bombardier ennemi]", "[Zerst\366rung des feindlichen Bomberprototypen]"),
    "",
    USA_FRA_GER("\213@\223\256\212\315\221\340\217P\214\202", "[Assaut contre la flotte mobile]", "[Angriff auf die mobile Flotte]"),
    USA_FRA_GER("\220\366\220\205\212\315\212\356\222n\223\313\223\374", "[Assaut contre base sous-marine ennemie]", "[Einbruch in die feindliche U-Boot-Basis]"),
    USA_FRA_GER("\220\205\227\315\224\255\223d\217\212\222D\216\346", "[Prendre centrale hydraulique]", "[Einnahme des Wasserkraftwerks]"),
    "",
    USA_FRA_GER("\203~\203T\203C\203\213\203T\203C\203\215\212\356\222n\224j\211\363", "[D\351truire le silo de missiles ennemi]", "[Zerst\366rung der feindlichen Startrampenbasis]"),
    "",
    USA_FRA_GER("\221f\227\261\216q\214\244\213\206\217\212\215U\214\202", "[Attaquer \n@@laboratoire de particules \351l\351mentaires ennemi]", "[Angriff \n@@@auf das feindliche Elementarteilchenlabor]"),
    USA_FRA_GER("\212C\213\254\223\313\224j\215\354\220\355\214\354\211q", "[Escorter op\351ration de travers\351e du canal]", "[R\374ckendeckung \n@@@@f\374r die Operation Kanaldurchbruch]"),
    USA_FRA_GER("\227A\221\227\213@\225\224\221\340\222\307\214\202", "[Chasser unit\351 a\351rienne de transport ennemie]", "[Verfolgung \n@@@@der feindlichen Transportfliegereinheit]"),
    USA_FRA_GER("\222\341\215\202\223x\212\357\217P\215\354\220\355", "[Op\351ration d'attaque surprise \340 basse altitude]", "[\334berraschungsangriff im Niedrigflug]"),
    USA_FRA_GER("\222n\224M\203v\203\211\203\223\203g\212\356\222n\223\313\223\374", "[D\351truire centrale g\351othermique]", "[Einbruch in die geothermale Kraftwerksbasis]"),
    USA_FRA_GER("\217W\214\213\212\315\221\340\215U\214\202", "[Attaque de la flotte group\351e de l'ennemi]", "[Angriff auf die gesamte feindliche Flotte]"),
    USA_FRA_GER("\222\304\227\216\213@\213~\217o\215\354\220\355", "[Sauvetage d'avion abattu]", "[Rettungsaktion \n@@@@f\374r das abgeschossene Flugzeug]"),
    USA_FRA_GER("\211\210\212\335\203\214\201[\203_\201[\216{\220\335\224j\211\363", "[D\351truire l'installation radar de la c\364te]", "[Zerst\366rung der K\374stenradareinrichtung]"),
    USA_FRA_GER("\215\305\217I\226h\211q\203\211\203C\203\223\223\313\224j", "[Perc\351e de la ligne de d\351fense arri\350re de l'ennemi]", "[Durchbrechen \n@@@der letzten Verteidigungslinie des Feindes]"),
    USA_FRA_GER("\223G\220\247\210\263\223s\216s\215U\214\202", "[Attaquer ville sous contr\364le ennemi]", "[Angriff auf die vom Feind kontrollierte Stadt]"),
    USA_FRA_GER("\223G\216i\227\337\225\224\215U\214\202", "[Attaquer quartier g\351n\351ral ennemi]", "[Angriff auf das feindliche Hauptquartier]"),
    USA_FRA_GER("\221\345\214^\220\366\220\205\212\315\222\307\214\202", "[Chasser sous-marin g\351ant]", "[Verfolgung des Riesen-U-Boots]"),
    USA_FRA_GER("\216i\227\337\227v\215\307\215U\214\202", "[Attaquer second quartier g\351n\351ral ennemi]", "[Angriff \n@@@@auf die feindliche Hauptquartierfestung]"),
};
char *msel_mission_name_tbl[33] = {
    "GAMBIT",
    "EASY MONEY",
    "CITY ON FIRE",
    "TIN CASTLE",
    "OPERA HOUSE",
    "GREASED\nLIGHTNING",
    "MIDNIGHT\nASSASSIN",
    "BEAR TRACKS",
    "SLEDGE-\nHAMMER",
    "RISING HIGH",
    "CUCKOO'S\nNEST",
    "SWORDSMITH",
    "TOY BOX",
    "",
    "SEAGULL",
    "ONE NIGHT\nSTAND",
    "POWER PLAY",
    "",
    "EL DORADO",
    "",
    "ELECTRIC\nDREAMS",
    "ST.ELMO'S\nFIRE",
    "DARK STAR",
    "DEAD END",
    "VISITING\nHOURS",
    "JUGGERNAUT",
    "CAVALRY",
    "SENTINEL",
    "FINAL\nCOUNTDOWN",
    "JEWEL BOX",
    "KINGPIN",
    "LAST RESORT",
    "FIGHTER'S\nHONOR",
};
short debrief_mission_points_tbl[34] = {
    0x0064, 0x007D, 0x0096, 0x00AF, 0x00AF, 0x00C8, 0x00E1, 0x00E1,
    0x00FA, 0x0113, 0x0113, 0x012C, 0x0145, 0x0145, 0x015E, 0x0177,
    0x0190, 0x01A9, 0x01A9, 0x01C2, 0x01C2, 0x01DB, 0x01DB, 0x01DB,
    0x01F4, 0x01F4, 0x01F4, 0x020D, 0x020D, 0x0226, 0x023F, 0x0258,
    0x0271,
};
char menu_mission_reward_tbl[36] = {
    0x14, 0x12, 0x19, 0x23, 0x0F, 0x19, 0x1E, 0x19,
    0x1E, 0x1E, 0x19, 0x28, 0x1E, 0, 0x23, 0x28,
    0x20, 0, 0x28, 0, 0x19, 0x1C, 0x16, 0x23,
    0x37, 0x26, 0x32, 0x2B, 0x2D, 0x32, 0x50, 0x1E,
    0x64,
};
char *rank_name_tbl[21] = {
    "Airman",
    "Airman First Class",
    "Senior Airman",
    "Sergeant",
    "Staff Sergeant",
    "Master Sergeant",
    "Senior Master Sergeant",
    "Chief Master Sergeant",
    "First Sergeant",
    "Warrant Officer",
    "Second Lieutenant",
    "First Lieutenant",
    "Captain",
    "Major",
    "Lieutenant Colonel",
    "Colonel",
    "Brigadier General",
    "Major General",
    "Lieutenant General",
    "General",
    "Commander in Chief",
};
char *bonus_ac_name_tbl[16] = {
    "Z.O.E. Captain",
    "Z.O.E. Major",
    "Z.O.E. Colonel",
    "Z.O.E. General",
    "Z.O.E. Commander",
    "SUPERFLY",
    "RICOCHET",
    "D.COWBOY",
    "RAZORBACK",
    "TALLMAN&METAL SPHERE",
    "STALKER",
    "HANGMEN",
    "MAX&GOOSE",
    "DEATH RAVE 2000",
    "DAO,JIAN,XIAO",
    "FOX FORCE FOUR",
};
char menu_mission_target_tbl[520] = {
    0x2A, 0x2C, 0, 1, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x10, 0x19, 0x2F, 0x31, 0x4B, 1, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0, 4, 0x26, 0x5D, 0x5F, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0, 4, 0x4C, 0x32, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    4, 0x10, 0x4D, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x30, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    1, 0x23, 3, 0x4E, 0x2F, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x13, 0x1B, 0x18, 0x4E, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x23, 0x1A, 0x2A, 0x5B, 0x26, 0x48, 0x5D, 0x5F,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    5, 0x2E, 0x2D, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x11, 0x31, 0x34, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x10, 7, 2, 0x4F, 0x50, 0x47, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x35, 0x1C, 9, 0x51, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    8, 0x23, 3, 0x21, 0x5B, 0x52, 0x5D, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x28, 0x5D, 0x5E, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x21, 0x14, 0x26, 0x5B, 0x47, 0x5D, 0x5E,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x15, 0x22, 0x53, 0x54, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x1A, 6, 0x0B, 0x26, 0x27, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x19, 0x0B, 0x27, 0x56, 0x57, 0x58, 0x48, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x13, 0x15, 0x30, 0x0A, 0x55, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x15, 0x14, 6, 0x20, 0x2B, 0x59, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0F, 8, 0x1D, 0x20, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    8, 0x0C, 0x14, 0x5D, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x14, 0x12, 0x28, 0x48, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0F, 9, 0x0E, 0x5D, 0x5E, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x12, 0x0F, 0x35, 0x2A, 0x2B, 0x20, 0x5D,
    0x5E, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x15, 0x1D, 0x20, 0x0B, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0E, 0x0C, 0x20, 0x13, 0x5B, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x36, 0x5D, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x16, 0x0C, 0x0F, 0x5B, 0x47, 0x60, 0x60, 0x60,
};

/* Makes the menu model tables absolute: brief_models from the archive at
   sys_parts[6], mmdl_models from sys_parts[5], and the sub-tables of models 12 and
   13 into mmdl_badge_models and mmdl_bonus_ac_models. */
void mmdl_init_tables(void)
{
    int i;
    int n;
    int *p;

    brief_models = (char **)sys_heap_alloc(64 * sizeof(char *));
    mmdl_models = (char **)sys_heap_alloc(16 * sizeof(char *));
    mmdl_badge_models = (char **)sys_heap_alloc(22 * sizeof(char *));
    mmdl_bonus_ac_models = (char **)sys_heap_alloc(16 * sizeof(char *));

    p = (int *)sys_parts[6];
    n = *p;
    for (i = 0; i < n; i++) {
        brief_models[i] = (char *)sys_parts[6] + p[i + 1];
    }

    p = (int *)sys_parts[5];
    n = *p;
    for (i = 0; i < n; i++) {
        if (n < 0x10) {
            mmdl_models[i] = (char *)sys_parts[5] + p[i + 1];
        }
    }

    p = (int *)mmdl_models[12];
    n = *p;
    for (i = 0; i < n; i++) {
        mmdl_badge_models[i] = mmdl_models[12] + p[i + 1];
    }

    p = (int *)mmdl_models[13];
    n = *p;
    for (i = 0; i < n; i++) {
        mmdl_bonus_ac_models[i] = mmdl_models[13] + p[i + 1];
    }
}

/* Like mmdl_render_ft, for mmdl_draw_f; also clears mmdl_flat_at_back before the call. */
void mmdl_render_f(unsigned char *arg)
{
    FontState *p;
    FontState *q;
    u32 *t;
    char *u;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    t = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    u = ((DispBuf *)sys_draw_ctx)->buf;
    MMDL_VAL(far_z) = 30000;
    mmdl_flat_at_back = 0;
    MMDL_SCRATCH->ot = t;
    MMDL_SCRATCH->prims = u;

    mmdl_draw_f(arg);

    q = (FontState *)scratch_save_buf;
    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;
}

/* Saves the scratchpad words 0..0x48 (except 0x1C) into scratch_save_buf, sets up
   the camera slots at 0x1F8003D8..E8, runs mmdl_draw_ft and restores them. */
void mmdl_render_ft(unsigned char *arg)
{
    FontState *p;
    FontState *q;
    u32 *t;
    char *u;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    t = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    u = ((DispBuf *)sys_draw_ctx)->buf;
    MMDL_SCRATCH->far_z = 30000;
    MMDL_SCRATCH->ot = t;
    MMDL_SCRATCH->prims = u;

    mmdl_draw_ft(arg);

    q = (FontState *)scratch_save_buf;
    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;
}

/* Saves the scratchpad words to scratch_save_buf, sets the OT and primitive buffer
   pointers, draws model a with mmdl_draw_gt and restores the scratchpad. */
void mmdl_render_gt(char *a)
{
    FontState *p;
    FontState *q;
    u32 *t;
    char *u;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    t = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    u = ((DispBuf *)sys_draw_ctx)->buf;
    MMDL_SCRATCH->far_z = 30000;
    MMDL_SCRATCH->ot = t;
    MMDL_SCRATCH->prims = u;

    mmdl_draw_gt(a, -1, 0);

    q = (FontState *)scratch_save_buf;
    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;
}

/* Allocates the mmdl_aircraft (32) and mmdl_aircraft_flat (16) pointer tables and
   fills them with the entries of the table at sys_parts[1], made absolute;
   entries from 32 on go to mmdl_aircraft_flat. */
void mmdl_init_aircraft_tables(void)
{
    int *h;
    int n;
    int i;

    mmdl_aircraft = (char **)sys_heap_alloc(32 * sizeof(char *));
    mmdl_aircraft_flat = (char **)sys_heap_alloc(16 * sizeof(char *));
    h = (int *)sys_parts[1];
    n = h[0];
    for (i = 0; i < n; i++) {
        if (i < 32) {
            mmdl_aircraft[i] = (char *)sys_parts[1] + h[i + 1];
        } else {
            mmdl_aircraft_flat[i - 32] = (char *)sys_parts[1] + h[i + 1];
        }
    }
}

/* Saves the scratchpad words to scratch_save_buf, sets the OT and primitive buffer
   pointers, draws mmdl_aircraft entry a with mmdl_draw_gt (or, from 0x20 on,
   mmdl_aircraft_flat entry a - 0x20 with mmdl_draw_f, every face of it at
   ordering-table place 0x7FE, the back, as mmdl_flat_at_back is set here) and
   restores the scratchpad. The aircraft select draws the selected aircraft
   (acsel_types[k]) with three calls, at a, a + 0x10 and a + 0x20 (the
   third is 0x20 or more, so a flat model), and the other aircraft in view
   with mmdl_render_dark plus mmdl_models[2] (mmdl_render_ft); the hangar's
   props are mmdl_models[0], [1] and [3] (hgr_draw_props). */
void mmdl_render_aircraft(int a, int b, int c)
{
    FontState *p;
    FontState *q;
    u32 *t;
    char *u;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    t = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    u = ((DispBuf *)sys_draw_ctx)->buf;
    MMDL_VAL(far_z) = 30000;
    MMDL_SCRATCH->ot = t;
    MMDL_SCRATCH->prims = u;

    if (a < 0x20) {
        mmdl_draw_gt(mmdl_aircraft[a], b, c);
    } else {
        mmdl_flat_at_back = 1;
        mmdl_draw_f((unsigned char *)mmdl_aircraft_flat[a - 0x20]);
    }

    q = (FontState *)scratch_save_buf;
    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;
}

/* Like mmdl_render_ft, for mmdl_draw_dark on the mmdl_aircraft entry a. */
void mmdl_render_dark(int a, int b, int c)
{
    FontState *p;
    FontState *q;
    u32 *t;
    char *u;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    t = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    u = ((DispBuf *)sys_draw_ctx)->buf;
    MMDL_SCRATCH->far_z = 30000;
    MMDL_VAL(ot) = t;
    MMDL_VAL(prims) = u;

    mmdl_draw_dark((unsigned char *)mmdl_aircraft[a], b, c);

    q = (FontState *)scratch_save_buf;
    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;
}

/* Transforms a model's vertices three at a time with the GTE, writing the
   screen coordinates and a quarter of each depth to scratchpad tables, then
   hands the data at the header's halfword offset 6 to mmdl_draw_ft3 and
   mmdl_draw_ft4 when header bytes 0 and 1 are non-zero. A model whose tag
   is not 0x5920 is only counted in dbg_count_0. The counter's two updates are in
   do { } while (0) blocks: that loop-depth weighting (7 references over 44
   insns) is what puts it in the register before the vertex offset's.
   No face is tested against the screen edges, only back-facing and
   depth-range; whatever the projection puts off screen is left to the GPU. */
void mmdl_draw_ft(unsigned char *arg)
{
    int pad[2]; /* FAKE(pad): frame size */
    MdlHead *a;
    unsigned char *v;
    int i;
    int n;
    unsigned char *p;
    intptr_t zoff;
    intptr_t sxyoff;
    intptr_t sxybase;
    intptr_t z0;
    intptr_t sz0;
    intptr_t z1;
    intptr_t sz1;
    intptr_t z2;
    intptr_t sz2;
    unsigned char *q;

    a = (MdlHead *)arg;
    if (a->tag != 0x5920) {
        dbg_count_0++;
        return;
    }
    i = 0;
    v = (unsigned char *)(a + 1);
    n = a->nvert;
    if (n > 0) {
        sxybase = (intptr_t)MMDL_SCRATCH->sxy;
        z0 = (intptr_t)&MMDL_SCRATCH->sz[0];
        sz0 = (intptr_t)&MMDL_SCRATCH->idx[0];
        z1 = (intptr_t)&MMDL_SCRATCH->sz[1];
        sz1 = (intptr_t)&MMDL_SCRATCH->idx[1];
        z2 = (intptr_t)&MMDL_SCRATCH->sz[2];
        sz2 = (intptr_t)&MMDL_SCRATCH->idx[2];
        zoff = -6;
        sxyoff = -0xC;
        p = v;
      top:
        gte_ldv3c(p);
        gte_rtpt();
        zoff += 6;
        sxyoff += 12;
        p += 24;
        do { i += 3; } while (0); /* FAKE(block): counter update; the do-while (0) loop-depth weighting puts the counter in the register before the vertex offset's */
        gte_stsxy3c((int *)(sxyoff + sxybase));
        gte_stsz3c((int *)&MMDL_SCRATCH->idx[0]);
        *(short *)(zoff + z0) = *(int *)sz0 >> 2;
        *(short *)(zoff + z1) = *(int *)sz1 >> 2;
        *(short *)(zoff + z2) = *(int *)sz2 >> 2;
        do { if (i < a->nvert) goto top; } while (0); /* FAKE(block): counter update; as the do-while (0) above */ /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: closes a gte loop from inside a do-while (0)) */
    }
    q = arg + a->faces;
    if (a->ntri)
        q = mmdl_draw_ft3((MdlFaceFT3 *)q, a->ntri);
    if (a->nquad)
        mmdl_draw_ft4((MdlFaceFT4 *)q, a->nquad);
}

/* Emits a 7-word primitive for each visible face of a list of 5-word
   records (three vertex indices, then four words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 4, linked into the ordering table.
   Returns the end of the list. */
unsigned char *mmdl_draw_ft3(MdlFaceFT3 *p, int count)
{
    int i;
    u32 *pR;
    u32 *pG;
    u32 *pB;
    u32 *base;
    s16 *tbl;
    u32 color;
    int r;
    int g;
    int b;
    int ret;
    int d1;
    int d0;
    int a2;
    POLY_FT3 *prim;
    int *e;
    int t;
    u32 w;

    for (i = 0; i < count; i++, p++) {
        pR = (u32 *)&MMDL_SCRATCH->idx[0];
        pG = (u32 *)&MMDL_SCRATCH->idx[1];
        base = MMDL_SCRATCH->sxy;
        color = p->idx;
        r = color & 0xFF;
        g = (color >> 8) & 0xFF;
        b = (color >> 16) & 0xFF;

        *pR = r;
        *pG = g;
        MMDL_VAL(idx[2]) = b;
        tbl = MMDL_SCRATCH->sz;
        pB = (u32 *)&MMDL_SCRATCH->idx[2];

        ret = NormalClip(base[r], base[g], base[b]);
        if (ret < 0)
            continue;

        d0 = tbl[*pR];
        d1 = tbl[*pG];
        if (d1 < d0)
            MMDL_SCRATCH->otz = d0;
        else
            MMDL_SCRATCH->otz = d1;

        e = (int *)&MMDL_SCRATCH->otz;
        ret = tbl[*pB];
        if (*e < ret)
            *e = ret;

        a2 = *e >> 2;
        *e = a2;
        if ((u32)(a2 - 1) >= 0x87F)
            continue;

        prim = (POLY_FT3 *)(MMDL_SCRATCH->prims +  sys_prim_ofs);
        t = sys_prim_ofs;
        setTagLen(prim, 7);
        w = p->col;
        sys_prim_ofs = t + 0x20;
        *(u_long *)&prim->r0 = w;
        *(u32 *)&prim->u0 = p->uv[0];
        *(u32 *)&prim->u1 = p->uv[1];
        *(u32 *)&prim->u2 = p->uv[2];
        *(u32 *)&prim->x0 = base[MMDL_SCRATCH->idx[0]];
        *(u32 *)&prim->x1 = base[MMDL_SCRATCH->idx[1]];
        *(u32 *)&prim->x2 = base[*pB];

        addPrim(MMDL_VAL(ot) + a2, prim);
    }
    return (unsigned char *)p;
}

/* Emits n textured quads from 6-word records (four vertex indices, then the
 * colour/code and uv words): back-face test on the projected vertices in the
 * scratchpad, depth from the largest of the four table entries, and a 10-word
 * primitive linked into the ordering table. Returns the list's end. */
unsigned char *mmdl_draw_ft4(MdlFaceFT4 *p, int n)
{
    int i;
    unsigned v;
    POLY_FT4 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        MMDL_VAL(idx[0]) = v & 0xFF;
        MMDL_VAL(idx[1]) = (v >> 8) & 0xFF;
        MMDL_VAL(idx[2]) = (v >> 16) & 0xFF;
        MMDL_VAL(idx[3]) = v >> 24;
        if (NormalClip(MMDL_VAL(sxy)[MMDL_VAL(idx[0])], MMDL_VAL(sxy)[MMDL_VAL(idx[1])], MMDL_VAL(sxy)[MMDL_VAL(idx[2])]) < 0)
            continue;
        if (MMDL_PTR(sz[0])[MMDL_VAL(idx[0])] > MMDL_PTR(sz[0])[MMDL_VAL(idx[1])])
            MMDL_VAL(otz) = MMDL_PTR(sz[0])[MMDL_VAL(idx[0])];
        else
            MMDL_VAL(otz) = MMDL_PTR(sz[0])[MMDL_VAL(idx[1])];
        if (MMDL_PTR(sz[0])[MMDL_VAL(idx[2])] > MMDL_VAL(otz))
            MMDL_VAL(otz) = MMDL_PTR(sz[0])[MMDL_VAL(idx[2])];
        if (MMDL_VAL(otz) < MMDL_PTR(sz[0])[MMDL_VAL(idx[3])])
            MMDL_VAL(otz) = MMDL_PTR(sz[0])[MMDL_VAL(idx[3])];
        MMDL_VAL(otz) = MMDL_VAL(otz) >> 2;
        d = MMDL_VAL(otz);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_FT4 *)(MMDL_VAL(prims) + sys_prim_ofs);
            t = sys_prim_ofs;
            setTagLen(prim, 9);
            w = p->col;
            sys_prim_ofs = t + 0x28;
            *(u_long *)&prim->r0 = w;
            *(int *)&prim->u0 = p->uv[0];
            *(int *)&prim->u1 = p->uv[1];
            *(int *)&prim->u2 = p->uv[2];
            *(int *)&prim->u3 = p->uv[3];
            *(int *)&prim->x0 = MMDL_VAL(sxy)[MMDL_VAL(idx[0])];
            *(int *)&prim->x1 = MMDL_VAL(sxy)[MMDL_VAL(idx[1])];
            *(int *)&prim->x2 = MMDL_VAL(sxy)[MMDL_VAL(idx[2])];
            *(int *)&prim->x3 = MMDL_VAL(sxy)[MMDL_VAL(idx[3])];
            addPrim(MMDL_VAL(ot) + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depth halves) and then runs its two optional follow-up routines. */
void mmdl_draw_f(unsigned char *a)
{
    MdlHead *p;
    int i;
    unsigned char *t, *q;

    p = (MdlHead *)a;
    q = (unsigned char *)(p + 1);
    for (i = 0; i < p->nvert; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)MMDL_VAL(sxy) + i);
        gte_stsz3c((int *)&MMDL_SCRATCH->idx[0]);
        *(MMDL_PTR(sz[0]) + i) = MMDL_VAL(idx[0]) >> 2;
        *(MMDL_PTR(sz[1]) + i) = MMDL_VAL(idx[1]) >> 2;
        *(MMDL_PTR(sz[2]) + i) = MMDL_VAL(idx[2]) >> 2;
    }
    t = a + p->faces;
    if (p->ntri != 0)
        t = mmdl_draw_f3((MdlFaceF *)t, p->ntri);
    if (p->nquad != 0)
        mmdl_draw_f4((MdlFaceF *)t, p->nquad);
}

/* Emits a 5-word primitive for each visible face of a list of 2-word
   records (three vertex indices, then one word copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   mean of the three table entries / 4 (or 0x7FE when mmdl_flat_at_back is set),
   linked into the ordering table. Returns the end of the list. The dead
   load of the depth slot keeps its address in a register for that store. */
unsigned char *mmdl_draw_f3(MdlFaceF *p, int n)
{
    int i;
    unsigned v;
    POLY_F3 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        MMDL_VAL(idx[0]) = v & 0xFF;
        MMDL_VAL(idx[1]) = (v >> 8) & 0xFF;
        MMDL_VAL(idx[2]) = (v >> 16) & 0xFF;
        if (NormalClip(MMDL_VAL(sxy)[MMDL_VAL(idx[0])], MMDL_VAL(sxy)[MMDL_VAL(idx[1])], MMDL_VAL(sxy)[MMDL_VAL(idx[2])]) < 0)
            continue;
        if (mmdl_flat_at_back == 0) {
            d = MMDL_VAL(otz); /* FAKE(dead): read before its store; keeps that address in a register */
            MMDL_VAL(otz) = (MMDL_PTR(sz[0])[MMDL_VAL(idx[0])] + MMDL_PTR(sz[0])[MMDL_VAL(idx[1])] + MMDL_PTR(sz[0])[MMDL_VAL(idx[2])]) / 3 >> 2;
        } else
            MMDL_VAL(otz) = 0x7FE;
        d = MMDL_VAL(otz);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_F3 *)(MMDL_VAL(prims) + sys_prim_ofs);
            t = sys_prim_ofs;
            setTagLen(prim, 4);
            w = p->col;
            sys_prim_ofs = t + 0x14;
            *(u_long *)&prim->r0 = w;
            *(int *)&prim->x0 = MMDL_VAL(sxy)[MMDL_VAL(idx[0])];
            *(int *)&prim->x1 = MMDL_VAL(sxy)[MMDL_VAL(idx[1])];
            *(int *)&prim->x2 = MMDL_VAL(sxy)[MMDL_VAL(idx[2])];
            addPrim(MMDL_VAL(ot) + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Emits n flat quads from a list of (four vertex indices, colour/code word)
 * pairs: back-face test on the projected vertices in the scratchpad, depth
 * from the average of the four table entries (or fixed 0x7FE), and a 6-word
 * primitive linked into the ordering table. Returns the list's end.
 * The read of MMDL_SCRATCH->otz before its store is dead; it is what keeps that
 * address in a register of its own. */
unsigned char *mmdl_draw_f4(MdlFaceF *p, int n)
{
    int i;
    unsigned v;
    POLY_F4 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        MMDL_VAL(idx[0]) = v & 0xFF;
        MMDL_VAL(idx[1]) = (v >> 8) & 0xFF;
        MMDL_VAL(idx[2]) = (v >> 16) & 0xFF;
        MMDL_VAL(idx[3]) = v >> 24;
        if (NormalClip(MMDL_VAL(sxy)[MMDL_VAL(idx[0])], MMDL_VAL(sxy)[MMDL_VAL(idx[1])], MMDL_VAL(sxy)[MMDL_VAL(idx[2])]) < 0)
            continue;
        if (mmdl_flat_at_back == 0) {
            d = MMDL_VAL(otz); /* FAKE(dead): read before its store; keeps that address in a register */
            MMDL_VAL(otz) = (MMDL_PTR(sz[0])[MMDL_VAL(idx[0])] + MMDL_PTR(sz[0])[MMDL_VAL(idx[1])] + MMDL_PTR(sz[0])[MMDL_VAL(idx[2])] + MMDL_PTR(sz[0])[MMDL_VAL(idx[3])]) >> 4;
        } else
            MMDL_VAL(otz) = 0x7FE;
        d = MMDL_VAL(otz);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_F4 *)(MMDL_VAL(prims) + sys_prim_ofs);
            t = sys_prim_ofs;
            setTagLen(prim, 5);
            w = p->col;
            sys_prim_ofs = t + 0x18;
            *(u_long *)&prim->r0 = w;
            *(int *)&prim->x0 = MMDL_VAL(sxy)[MMDL_VAL(idx[0])];
            *(int *)&prim->x1 = MMDL_VAL(sxy)[MMDL_VAL(idx[1])];
            *(int *)&prim->x2 = MMDL_VAL(sxy)[MMDL_VAL(idx[2])];
            *(int *)&prim->x3 = MMDL_VAL(sxy)[MMDL_VAL(idx[3])];
            addPrim(MMDL_VAL(ot) + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Draws a model dark (colour 0x101010, tpage 0xC or 0xD by the low bit of
   flags): projects the vertex triples of a record through the GTE into the
   scratchpad, then runs its triangle and quad lists. */
void mmdl_draw_dark(unsigned char *a, int flags, int arg)
{
    MdlHead *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *q;

    p = (MdlHead *)a;
    q = (unsigned char *)(p + 1);
    n = p->nvert;
    m = n;
    for (i = 0; i < m; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)MMDL_VAL(sxy) + i);
        gte_stsz3c((int *)&MMDL_SCRATCH->sz3[0]);
        *(MMDL_PTR(sz[0]) + i) = MMDL_VAL(sz3[0]);
        *(MMDL_PTR(sz[1]) + i) = MMDL_VAL(sz3[1]);
        *(MMDL_PTR(sz[2]) + i) = MMDL_VAL(sz3[2]);
    }
    if (flags & 1)
        flags = 0xD;
    else
        flags = 0xC;
    t = a + p->faces;
    if (p->ntri != 0)
        t = mmdl_draw_dark_ft3((MdlFaceGT3 *)t, p->ntri, flags, arg);
    if (p->nquad != 0)
        mmdl_draw_dark_ft4((MdlFaceGT4 *)t, p->nquad, flags, arg);
}

/* Emits a 0x20-byte primitive for each visible face of a list of 7-word
   records (three vertex indices, then three words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 16 (not the average, as mmdl_draw_gt3
   takes), tpage id in the packet, linked into the ordering table. The
   packets are taken from MMDL_SCRATCH->prims + sys_prim_ofs (this one is
   0x20 bytes, mmdl_draw_dark_ft4's 0x28). Faces at place 0 or 0x880 and over
   are dropped. Returns the end of the list. */
unsigned char *mmdl_draw_dark_ft3(MdlFaceGT3 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        POLY_FT3 *prim;
        intptr_t t;

        if (NormalClip(MMDL_SCRATCH->sxy[b0], MMDL_SCRATCH->sxy[b1], MMDL_SCRATCH->sxy[b2]) < 0)
            continue;

        if (MMDL_PTR(sz[0])[b0] > MMDL_PTR(sz[0])[b1])
            v = MMDL_PTR(sz[0])[b0];
        else
            v = MMDL_PTR(sz[0])[b1];
        if (v < MMDL_PTR(sz[0])[b2])
            v = MMDL_PTR(sz[0])[b2];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = sys_prim_ofs;
        prim = (POLY_FT3 *)(MMDL_SCRATCH->prims +  t);
        sys_prim_ofs = t + 0x20;
        setTagLen(prim, 7);
        *(u_long *)&prim->r0 = 0x24101010;
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->x0 = MMDL_SCRATCH->sxy[b0];
        *(u32 *)&prim->x1 = MMDL_SCRATCH->sxy[b1];
        *(u32 *)&prim->x2 = MMDL_SCRATCH->sxy[b2];
        prim->tpage = id;
        if (id == 0xD)
            prim->clut += 8;
        if (flag == 1)
            prim->clut += 4;
        addPrim(MMDL_VAL(ot) + v, prim);
    }
    return (unsigned char *)rec;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x28-byte textured quads at the largest of the four depths, setting the
   tpage and blend bits from id/flag; returns the end of the records. */
unsigned char *mmdl_draw_dark_ft4(MdlFaceGT4 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 b3 = v >> 24;
        POLY_FT4 *prim;
        intptr_t t;

        if (NormalClip(MMDL_SCRATCH->sxy[b0], MMDL_SCRATCH->sxy[b1], MMDL_SCRATCH->sxy[b2]) < 0)
            continue;

        if (MMDL_PTR(sz[0])[b0] > MMDL_PTR(sz[0])[b1])
            v = MMDL_PTR(sz[0])[b0];
        else
            v = MMDL_PTR(sz[0])[b1];
        if (v < MMDL_PTR(sz[0])[b2])
            v = MMDL_PTR(sz[0])[b2];
        if (v < MMDL_PTR(sz[0])[b3])
            v = MMDL_PTR(sz[0])[b3];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = sys_prim_ofs;
        prim = (POLY_FT4 *)(MMDL_SCRATCH->prims +  t);
        sys_prim_ofs = t + 0x28;
        setTagLen(prim, 9);
        *(u_long *)&prim->r0 = 0x2C101010;
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->u3 = rec->uv[3];
        *(u32 *)&prim->x0 = MMDL_SCRATCH->sxy[b0];
        *(u32 *)&prim->x1 = MMDL_SCRATCH->sxy[b1];
        *(u32 *)&prim->x2 = MMDL_SCRATCH->sxy[b2];
        *(u32 *)&prim->x3 = MMDL_SCRATCH->sxy[b3];
        prim->tpage = id;
        if (id == 0xD)
            prim->clut += 8;
        if (flag == 1)
            prim->clut += 4;
        addPrim(MMDL_VAL(ot) + v, prim);
    }
    return (unsigned char *)rec;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depths), then runs its two optional follow-up routines with a
   mode of 0xC or 0xD from the low bit of a1 (when a1 >= 0). */
void mmdl_draw_gt(char *a0, int a1, int a2)
{
    MdlHead *p;
    int n;
    u8 *src;
    intptr_t base;
    int i;

    p = (MdlHead *)a0;
    n = p->nvert;
    src = (u8 *)(p + 1);

    for (i = 0; i < n; i += 3) {
        gte_ldv3c(src + i * 8);
        gte_rtpt();
        gte_stsxy3c(MMDL_VAL(sxy) + i);
        gte_stsz3c((u32 *)&MMDL_SCRATCH->sz3[0]);
        MMDL_PTR(sz[0])[i] = MMDL_VAL(sz3[0]);
        MMDL_PTR(sz[1])[i] = MMDL_VAL(sz3[1]);
        MMDL_PTR(sz[2])[i] = MMDL_VAL(sz3[2]);
    }

    if (a1 >= 0) {
        if (a1 & 1)
            a1 = 0xD;
        else
            a1 = 0xC;
    }

    base = (intptr_t)a0 + p->faces;

    if (p->ntri != 0)
        base = (intptr_t)mmdl_draw_gt3((MdlFaceGT3 *)base, p->ntri, a1, a2);

    if (p->nquad != 0)
        mmdl_draw_gt4((MdlFaceGT4 *)base, p->nquad, a1, a2);
}

/* Takes n bytes from the primitive buffer at prim_gt3_next. */
static inline char *GetPrim(int n)
{
    char *p = prim_gt3_next;
    prim_gt3_next = p + n;
    return p;
}

/* Draws the 0x1C-byte triangle records whose three scratchpad vertices face
   the camera as 0x28-byte primitives at the average depth, setting the tpage
   and blend bits from arg2/arg3; returns the end of the records. The
   ordering-table place is the average of the three corners' depths shifted right by
   4, so it moves in steps of 16 depth units, and a face at place 0 or 0x880
   or over is dropped. Two overlapping faces at nearly one depth can have
   the places swap between two updates as the model turns, which makes the
   hangar's and the console's models flicker; mmdl_draw_dark_ft3 uses the
   largest depth instead. The packets come from prim_gt3_next, not from
   MMDL_SCRATCH->prims. */
unsigned char *mmdl_draw_gt3(MdlFaceGT3 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = MMDL_SCRATCH->sxy + b0;
        u32 *p1 = MMDL_SCRATCH->sxy + b1;
        u32 *p2 = MMDL_SCRATCH->sxy + b2;
        POLY_GT3 *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = ((MMDL_PTR(sz[0])[b0] + MMDL_PTR(sz[0])[b1] + MMDL_PTR(sz[0])[b2]) / 3);
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (POLY_GT3 *)GetPrim(0x28);

        *(u_long *)&prim->r0 = rec->col[0];
        *(u32 *)&prim->r1 = rec->col[1];
        *(u32 *)&prim->r2 = rec->col[2];
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->x0 = *p0;
        *(u32 *)&prim->x1 = *p1;
        *(u32 *)&prim->x2 = *p2;

        if (arg2 >= 0) {
            prim->tpage = arg2;
            if (arg2 == 0xD)
                prim->clut += 8;
            if (arg3 == 1)
                prim->clut += 4;
        }

        addPrim(MMDL_VAL(ot) + v, prim);
    }
    return (unsigned char *)rec;
}

/* Takes 0x34 bytes from the primitive buffer at prim_gt4_next. */
static inline char *GetPrim34(void)
{
    char *p = prim_gt4_next;
    prim_gt4_next = p + 0x34;
    return p;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x34-byte primitives at the average depth of the four vertices, setting
   the tpage and blend bits from arg2/arg3; returns the end of the records.
   The place in the ordering table is that average shifted right by 4 and
   faces at 0 or 0x880 and over are dropped, as in mmdl_draw_gt3. */
unsigned char *mmdl_draw_gt4(MdlFaceGT4 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = MMDL_SCRATCH->sxy + b0;
        u32 *p1 = MMDL_SCRATCH->sxy + b1;
        u32 *p2 = MMDL_SCRATCH->sxy + b2;
        u32 b3 = v >> 24;
        POLY_GT4 *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = (MMDL_PTR(sz[0])[b0] + MMDL_PTR(sz[0])[b1] + MMDL_PTR(sz[0])[b2] + MMDL_PTR(sz[0])[b3]) >> 2;
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (POLY_GT4 *)GetPrim34();

        *(u_long *)&prim->r0 = rec->col[0];
        *(u32 *)&prim->r1 = rec->col[1];
        *(u32 *)&prim->r2 = rec->col[2];
        *(u32 *)&prim->r3 = rec->col[3];
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->u3 = rec->uv[3];
        *(u32 *)&prim->x0 = *p0;
        *(u32 *)&prim->x1 = *p1;
        *(u32 *)&prim->x2 = *p2;
        *(u32 *)&prim->x3 = MMDL_SCRATCH->sxy[b3];

        if (arg2 >= 0) {
            prim->tpage = arg2;
            if (arg2 == 0xD)
                prim->clut += 8;
            if (arg3 == 1)
                prim->clut += 4;
        }

        addPrim(MMDL_VAL(ot) + v, prim);
    }
    return (unsigned char *)rec;
}

/* Builds the view rotation of camera view v: from the eye looking at the
   point at, rolled by roll; rows 0 and 2 halved. The second argument is not
   read (CAM_LOOK_AT1 for the calls that pass none). */
void cam_look_at(CamView *v, intptr_t unused)
{
    Locals L;
    int t, d, s0v, s3v, c, a, b;

    t = v->roll;

    v->m.m[0][0] = 0x1000;
    v->m.m[0][1] = 0;
    v->m.m[0][2] = 0;
    v->m.m[1][0] = 0;
    v->m.m[1][1] = 0x1000;
    v->m.m[1][2] = 0;
    v->m.m[2][0] = 0;
    v->m.m[2][1] = 0;
    v->m.m[2][2] = 0x1000;

    RotMatrixZ(-t, (MATRIX *)v);

    L.dx = v->at.vx - v->eye.vx;
    L.dy = v->at.vy - v->eye.vy;
    L.dz = v->at.vz - v->eye.vz;

    d = SquareRoot0(L.dx * L.dx + L.dy * L.dy + L.dz * L.dz);
    if (d == 0)
        return;

    s0v = (L.dy << 12) / d;
    s3v = SquareRoot0(L.dx * L.dx + L.dz * L.dz);
    c = (s3v << 12) / d;

    L.m[0] = 0x1000;
    L.m[1] = 0;
    L.m[2] = 0;
    L.m[3] = 0;
    L.m[4] = c;
    L.m[5] = -s0v;
    L.m[6] = 0;
    L.m[7] = s0v;
    L.m[8] = c;
    MulMatrix((MATRIX *)v, (MATRIX *)L.m);

    if (s3v != 0) {
        a = (L.dz << 12) / s3v;
        b = (L.dx << 12) / s3v;
        L.m[0] = a;
        L.m[1] = 0;
        L.m[2] = -b;
        L.m[3] = 0;
        L.m[4] = 0x1000;
        L.m[5] = 0;
        L.m[6] = b;
        L.m[7] = 0;
        L.m[8] = a;
        MulMatrix((MATRIX *)v, (MATRIX *)L.m);
    }

    v->m.m[0][0] = v->m.m[0][0] >> 1;
    v->m.m[0][1] = v->m.m[0][1] >> 1;
    v->m.m[0][2] = v->m.m[0][2] >> 1;
    v->m.m[2][0] = v->m.m[2][0] >> 1;
    v->m.m[2][1] = v->m.m[2][1] >> 1;
    v->m.m[2][2] = v->m.m[2][2] >> 1;
}

/* Sets the translation of view a for the eye position b: a[5..7] = R * -b. */
void cam_set_eye(int *a, int *b) {
    int out[3];
    int neg[3];
    neg[0] = -b[0];
    neg[1] = -b[1];
    neg[2] = -b[2];
    ApplyMatrixLV((MATRIX *)a, (VECTOR *)neg, (VECTOR *)out);
    a[5] = out[0];
    a[6] = out[1];
    a[7] = out[2];
}

/* Builds the view of camera view p (cam_look_at, cam_set_eye with the
   eye n) and loads it into the GTE. */
void cam_apply(CamView *p, intptr_t n) {
    S32 t;
    cam_look_at(p, n);
    cam_set_eye((int *)p, (int *)n);
    t = *(S32 *)p;
    SetTransMatrix((MATRIX *)p);
    SetRotMatrix((MATRIX *)&t);
}

/* Loads the GTE for a model at offset a1 from the eye of view a0, turned by
   the angles a2. */
void cam_model_matrix(CamView *a0, int *a1, void *a2)
{
    T20 r;
    T20 m;
    CamView s;

    r = *(T20 *)a0;
    s = *a0;

    a1[0] = a0->eye.vx + a1[0];
    a1[1] = a0->eye.vy + a1[1];
    a1[2] = a0->eye.vz + a1[2];

    cam_set_eye((int *)&s, a1);
    SetTransMatrix((MATRIX *)&s);
    RotMatrix(a2, (MATRIX *)&m);
    SetRotMatrix((MATRIX *)&r);
    SetMulRotMatrix((MATRIX *)&m);
}

/* Builds a rotation matrix from rot, transforms dst by it and adds the
   translation of the matrix at src, then loads the GTE from copies of the
   matrix at src and the new rotation. */
void cam_model_matrix_local(CamView *src, int *dst, void *rot)
{
    struct {
        Blk32 m0;
        Blk32 m1;
        CamView m2;
        int pad;
        V16 v;
    } s;

    s.m0 = *(Blk32 *)src;
    s.m2 = *src;

    RotMatrix(rot, (MATRIX *)&s.m1);
    ApplyMatrixLV((MATRIX *)&s.m1, (VECTOR *)dst, (VECTOR *)&s.v);

    dst[0] = src->eye.vx + s.v.w[0];
    dst[1] = src->eye.vy + s.v.w[1];
    dst[2] = src->eye.vz + s.v.w[2];

    cam_set_eye((int *)&s.m2, dst);
    SetTransMatrix((MATRIX *)&s.m2);
    SetRotMatrix((MATRIX *)&s.m0);
    SetMulRotMatrix((MATRIX *)&s.m1);
}

/* Turns the eye of camera view sp about its target in the horizontal
   plane by angle a1, at distance a2. */
void cam_orbit(CamView *sp, int a1, int a2)
{
    int ret, s1, arg, prod, res, prod2;

    ret = ratan2(sp->eye.vz - sp->at.vz,
                        sp->eye.vx - sp->at.vx);
    s1 = ret + a1;

    prod = a2 * mat_sin(s1);
    arg = 0x400 - s1;
    res = sp->at.vz;
    sp->eye.vz = res + (prod >> 14);

    prod2 = a2 * mat_sin(arg);
    sp->eye.vx = sp->at.vx + (prod2 >> 14);
}

/* Horizontal distance between the eye and the target of a camera record. */
int cam_distance_xz(CamView *a) { int dx = a->eye.vx - a->at.vx; int dz = a->eye.vz - a->at.vz; return SquareRoot0(dx * dx + dz * dz); }

/* Moves the eye of camera view p towards the point it looks at by the fraction k/4096 of the offset. */
void cam_move_toward(CamView *p, int k) {
    VECTOR d, r;
    d.vx = p->at.vx - p->eye.vx;
    d.vy = p->at.vy - p->eye.vy;
    d.vz = p->at.vz - p->eye.vz;
    VectorNormal(&d, &r);
    r.vx = r.vx * k >> 12;
    r.vy = r.vy * k >> 12;
    r.vz = r.vz * k >> 12;
    p->eye.vx += r.vx;
    p->eye.vy += r.vy;
    p->eye.vz += r.vz;
}

/* Interpolates between two integer vectors: a + (b - a) * t / d. */
VECTOR vec_lerp(VECTOR *a, VECTOR *b, int t, int d) {
    VECTOR r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

/* Interpolates between two short vectors: a + (b - a) * t / d. */
SVECTOR vec_lerp_s(SVECTOR *a, SVECTOR *b, int t, int d) {
    SVECTOR r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

/* Allocates the briefing's primitives: two buffers of terrain triangles and
   terrain lines, the opening and map-panel quads, then the trail, map tile and
   sprite sets. Called with msel_init_prims and sup_init_prims. */
void brief_init_prims(void)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        brief_terrain_tris[i] = (POLY_F3 *)sys_heap_alloc(0x2800);

        for (j = 0; j < 0x200; j++) {
            POLY_F3 *p;

            p = brief_terrain_tris[i] + j;
            setTagLen(p, 4);
            *(u_long *)&p->r0 = 0x20000000;
        }
    }

    for (i = 0; i < 2; i++) {
        brief_terrain_lines[i] = (LINE_F4 *)sys_heap_alloc(0x1C00);

        for (j = 0; j < 0x100; j++) {
            LINE_F4 *p;

            p = brief_terrain_lines[i] + j;
            SetLineF4(p);
            p->g0 = 0x80;
            p->r0 = 0;
            p->b0 = 0;

            if (j < 0xFF) {
                CatPrim((int *)p,
                              (void *)(brief_terrain_lines[i] + (j + 1)));
            }
        }
    }

    brief_open_quads = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        POLY_FT4 *p;

        p = brief_open_quads + i;

        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
        p->clut = 0x7B50;
        p->tpage = 0x000E;
        p->x0 = 0x0030;
        p->y0 = 0x0000;
        p->x1 = 0x00F0;
        p->y1 = 0x0000;
        p->x2 = 0x0030;
        p->y2 = 0x0180;
        p->x3 = 0x00F0;
        p->y3 = 0x0180;
        p->u0 = 0x00;
        p->v0 = 0x00;
        p->u1 = USA_JPN(0xBF, 0xC0);
        p->v1 = 0x00;
        p->u2 = 0x00;
        p->v2 = USA_JPN(0xBF, 0xC0);
        p->u3 = USA_JPN(0xBF, 0xC0);
        p->v3 = USA_JPN(0xBF, 0xC0);
    }

    brief_map_quads = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        POLY_FT4 *p;

        p = brief_map_quads + i;

        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
        p->clut = 0x7B50;
        p->tpage = 0x000E;
        p->x0 = 0x0008;
        p->y0 = 0x00BF;
        p->x1 = 0x0069;
        p->y1 = 0x00BF;
        p->x2 = 0x0008;
        p->y2 = 0x0181;
        p->x3 = 0x0069;
        p->y3 = 0x0181;
        p->u0 = 0x30;
        p->v0 = 0x2F;
        p->u1 = 0x91;
        p->v1 = 0x2F;
        p->u2 = 0x30;
        p->v2 = 0x90;
        p->u3 = 0x91;
        p->v3 = 0x90;
    }

    brief_trail_init_prims();
    brief_map_init_tiles();
    brief_sprites_init();
}

/* Resets the brief_view_setup..brief_map_oz state and the cam_view_eye block, and
   expands the sixteen 15-bit colours at brief_data + 0x3D00 into 8-bit
   R, G, B entries at brief_terrain_colors. */
void brief_view_init(void)
{
    int i;
    unsigned short c;

    brief_view_setup = 0;
    brief_view_tick = 0;
    D_800B7E28 = 0;
    brief_map_cx = 0;
    brief_map_cz = 0;
    brief_map_ox = 0x400;
    brief_map_oz = 0x400;
    brief_terrain_cells = brief_data + USA_FRG(0x3D20, 0x3CE0);
    for (i = 0; i < 16; i++) {
        c = *(unsigned short *)(brief_data + i * 2 + USA_FRG(0x3D00, 0x3CC0));
        brief_terrain_colors[i].r = (c & 0x1F) << 3;
        brief_terrain_colors[i].g = (c & 0x3E0) >> 2;
        brief_terrain_colors[i].b = (c & 0x7C00) >> 7;
    }
    cam_view.eye.vy = -0x4B0;
    cam_view.eye.vz = -0x640;
    cam_view.eye.vx = 0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    cam_view.roll = 0;
    brief_trail_reset_req = 1;
}

/* Resets two counters and sets the CLUT and texture page of the two pairs
   of textured quads according to brief_choice. */
void brief_open_init(void) {
    int i;
    POLY_FT4 *bp;
    POLY_FT4 *bq;
    u8 flag;

    brief_view_setup = 0;
    brief_open_tick = 0;
    brief_open_lines_init();
    flag = brief_choice;
    bp = brief_open_quads;
    bq = brief_map_quads;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *q = bq + i;
        POLY_FT4 *p = bp + i;

        if (flag == 0) {
            p->clut = 0x7B50;
            q->clut = 0x7B50;
            p->tpage = 0x000E;
            q->tpage = 0x000E;
        } else {
            p->clut = 0x7B51;
            q->clut = 0x7B51;
            p->tpage = 0x000F;
            q->tpage = 0x000F;
        }
    }
}

/* Briefing opening animation, per frame: counts brief_open_tick to 0x50,
   starting the four opening lines between 0x20 and 0x36 and drawing the
   window that grows from the centre. Returns 1 when it has finished. */
int brief_open_frame(void)
{
    if (brief_view_setup == 1) {
        brief_open_init();
    }

    if (brief_open_tick >= 0x20) {
        if (brief_open_tick == 0x20) {
            ((MenuLine *)menu_line_recs)[34].step = 1;
        }
        if (brief_open_tick == 0x22) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x24) {
            ((MenuLine *)menu_line_recs)[35].step = 1;
        }
        if (brief_open_tick == 0x26) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x30) {
            ((MenuLine *)menu_line_recs)[36].step = 1;
        }
        if (brief_open_tick == 0x32) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x34) {
            ((MenuLine *)menu_line_recs)[37].step = 1;
        }
        if (brief_open_tick == 0x36) {
            menu_snd_queue |= 0x400;
        }
        brief_open_lines_draw();
    }

    brief_open_draw();

    if (menu_page_switching == 0) {
        brief_open_tick = brief_open_tick + 1;
    }

    if (brief_open_tick == 0x50) {
        brief_bg = 8;
        brief_view_setup = 1;
        return 1;
    }
    return 0;
}

/* Draws a textured quad centred on x = 160 whose height follows
   mat_sin of the brief_open_tick counter (clamped to 0x20), framed by four
   lines two pixels outside it (in Japan each line only as long as the
   quad's side); sets 0x800 in menu_snd_queue when the counter is
   exactly 0x20. */
void brief_open_draw(void) {
    int a;
    u32 *ot;
    POLY_FT4 *p;
    LINE_F2 *lp;
    int cy, w, h, res, d;
    int x0, x1, y0, y1;

    a = brief_open_tick;
    ot = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    if (a == 0x20) {
        menu_snd_queue |= 0x800;
    }
    if (a > 0x20) {
        a = 0x20;
    }
    p = brief_open_quads + disp_buf;
    cy = (-(a * 80) >> 5) + 320;
    w = a * 3;
    h = (w << 6) >> 5;
    res = mat_sin(0x400 - ((a + 0x20) << 6));
    x0 = 160 - w;
    x1 = 160 + w;
    p->x0 = x0;
    p->x1 = x1;
    p->x2 = x0;
    p->x3 = x1;
    d = (h * res) >> 14;
    y0 = cy - d;
    y1 = cy + d;
    p->y0 = y0;
    p->y1 = y0;
    p->y2 = y1;
    p->y3 = y1;
    addPrim(ot + 2, p);

    lp = menu_line_prims[disp_buf] + menu_line_count;
    lp->x0 = x0 - USA_JPN(2, 0);
    lp->y0 = y0 - 2;
    lp->x1 = x1 + USA_JPN(2, 0);
    lp->y1 = y0 - 2;
    lp->r0 = 0;
    lp->g0 = 0x80;
    lp->b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = x1 + 2;
    lp->y0 = y1 + USA_JPN(2, 0);
    lp->x1 = x1 + 2;
    lp->y1 = y0 - USA_JPN(2, 0);
    lp->r0 = 0;
    lp->g0 = 0x80;
    lp->b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = x1 + USA_JPN(2, 0);
    lp->y0 = y1 + 2;
    lp->x1 = x0 - USA_JPN(2, 0);
    lp->y1 = y1 + 2;
    lp->r0 = 0;
    lp->g0 = 0x80;
    lp->b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = x0 - 2;
    lp->y0 = y0 - USA_JPN(2, 0);
    lp->x1 = x0 - 2;
    lp->y1 = y1 + USA_JPN(2, 0);
    lp->r0 = 0;
    lp->g0 = 0x80;
    lp->b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
}

/* Sets up the four line records at menu_line_recs entries 0x22-0x25 of the
   opening: two horizontal lines across the screen, two vertical ones. */
void brief_open_lines_init(void)
{
    int i;
    int one;
    int fifteen;
    int height;
    int v;
    int off;
    int one2;
    int fifteen2;
    int height2;
    int v2;
    int off2;
    unsigned short h;

    i = 0;
    one = 1;
    fifteen = 0xF;
    height = 0x140;
    v = 0x8E;
    off = 0x4C8;
    for (; i < 2; i++) {
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->layer = one;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->r = 0;
        h = v;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->g = fifteen;
        v = v + 0xC1;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->b = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->x0 = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->from_x0 = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->x1 = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->from_x1 = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->to_y0 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->y0 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->from_y0 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->to_y1 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->y1 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->from_y1 = h;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->to_x0 = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->to_x1 = height;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->step = 0;
        off += 0x24;
    }

    i = 0;
    one2 = 1;
    fifteen2 = 0xF;
    height2 = 0x1E0;
    v2 = 0x70;
    off2 = 0x510;
    for (; i < 2; i++) {
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->layer = one2;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->r = 0;
        h = v2;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->g = fifteen2;
        v2 = v2 + 0x60;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->b = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->to_x0 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->x0 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->from_x0 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->to_x1 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->x1 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->from_x1 = h;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->y0 = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->from_y0 = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->y1 = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->from_y1 = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->to_y0 = 0;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->to_y1 = height2;
        ((MenuLine *)(off2 + (intptr_t)menu_line_recs))->step = 0;
        off2 += 0x24;
    }
}

/* Draws the four opening lines (menu_line_recs entries 0x22-0x25). */
void brief_open_lines_draw(void) { int i; for (i = 0x22; i < 0x26; i++) menu_line_update(menu_line_recs + i * 0x24); }

/* Builds the two-key path brief_intro_path from the first key of brief_path
   (the camera starts high above it), used before the route itself. */
void brief_path_intro(void) {
    int i = 0;
    unsigned short *src = (unsigned short *)brief_path;
    short *dst = brief_intro_path;
    for (; i < 16; i++) {
        *dst++ = src[i & 7];
    }
    brief_intro_path[2] = -10000;
    brief_intro_path[6] = 2;
    brief_intro_path[14] = 0x20;
}

/* Briefing map view, per frame: after 0x40 frames follows brief_intro_path,
   then brief_path, sets the camera cam_view and draws the terrain, the route
   trail, the object models, the labels and the sprites. */
int brief_view_frame(void)
{
    CamView *p;
    int flag;

    if (brief_view_setup == 1) {
        brief_view_init();
    }
    brief_map_draw();
    if (menu_page_switching == 0) {
        brief_view_tick++;
    }
    if (brief_mode < 2) {
        if (brief_view_tick < 0x40) {
            RETURN_UNSET;
        }
        if (brief_view_tick < 0x60) {
            brief_bg = 0;
            if (brief_view_tick == 0x40) {
                brief_path_intro();
                brief_path_start();
            }
            brief_path_frame(brief_intro_path);
        } else {
            brief_bg = 0;
            if (brief_view_tick == 0x60) {
                brief_path_start();
            }
            if (brief_mode != 4) {
                brief_path_frame((void *)brief_path);
            }
        }
    } else {
        brief_bg = 0;
    }

    p = &cam_view;
    CAM_LOOK_AT1(p);
    cam_set_eye((int *)p, &p->eye.vx);
    SetTransMatrix((MATRIX *)p);
    SetRotMatrix((MATRIX *)p);
    SetGeomOffset(0xB4, 0x104);
    brief_terrain_draw();
    flag = 1;
    if (brief_trail_on == flag) {
        brief_trail_draw();
    }
    brief_draw_models();
    if (brief_labels_on == flag) {
        brief_draw_labels();
    }
    brief_draw_sprites();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    FELL_OFF(0);
}

/* Allocates the trail's two 64-point position buffers and its 64 flat quads
   per buffer, and the two marker triangles, all yellow. */
void brief_trail_init_prims(void)
{
    int i;
    int j;
    POLY_F4 *p;
    POLY_F3 *t;

    for (i = 0; i < 2; i++) {
        brief_trails[i] = (SVECTOR *)sys_heap_alloc(0x200);
        brief_trail_polys[i] = (POLY_F4 *)sys_heap_alloc(0x600);

        for (j = 0; j < 0x40; j++) {
            p = brief_trail_polys[i] + j;
            setTagLen(p, 5);
            *(u_long *)&p->r0 = 0x28808080;
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0;
        }
    }

    for (i = 0; i < 2; i++) {
        brief_marker_polys[i] = (POLY_F3 *)sys_heap_alloc(0x28);

        for (j = 0; j < 2; j++) {
            t = brief_marker_polys[i] + j;
            setTagLen(t, 4);
            *(u_long *)&t->r0 = 0x20808080;
            t->r0 = 0xFF;
            t->g0 = 0xFF;
            t->b0 = 0;
        }
    }
}

/* Writes the head record of each of the two 64-entry trails in brief_trails
   from cam_view_at (x offset by brief_map_ox, y clamped to at most 0, z taken
   from brief_map_oz) and copies each record over the one after it. */
void brief_trail_reset(void)
{
    int i;
    SVECTOR *p;

    brief_trails[0]->vx = cam_view.at.vx + brief_map_ox;
    brief_trails[0]->vy = cam_view.at.vy;
    brief_trail_reset_req = 0;
    p = brief_trails[0];
    if (p->vy > 0)
        p->vy = 0;
    brief_trails[0]->vz = brief_map_oz - cam_view.at.vz;

    brief_trails[1]->vx = cam_view.at.vx + brief_map_ox;
    brief_trails[1]->vy = cam_view.at.vy;
    p = brief_trails[1];
    if (p->vy > 0)
        p->vy = 0;
    brief_trails[1]->vz = brief_map_oz - cam_view.at.vz;

    for (i = 1; i < 0x40; i++) {
        brief_trails[0][i] = brief_trails[0][i - 1];
        brief_trails[1][i] = brief_trails[1][i - 1];
    }
}

/* Draws the two 64-point trails of brief_trails as a strip of 63 quads and a
   two-triangle marker at cam_view_at. Unless brief_trail_reset_req asks for a reset, it
   first shifts the trails when the position has moved more than 0x40 and
   writes their head points either side of it along the heading brief_heading.
   The 63 quads are flat and untextured (code 0x28, POLY_F4, yellow), linked
   at the table entry of the mean of two corner depths from RotTransPers
   (z[0][i] and z[1][i + 1]) from entry 3 on, so the C gives each quad its own
   key, not one key for the scene.
   The scratchpad words 0..0x48 are saved to the scratch_save_buf buffer around the
   projection (0x1C is restored but not saved). */
void brief_trail_draw(void)
{
    SVECTOR v;
    SVECTOR q[4];
    int p, f;
    int *ot;
    short sn UNSET_INIT(0);
    short cs UNSET_INIT(0);
    int h;
    int i, j;
    int dx, dz;
    BriefTrailScratch *sc;
    FontState *sv;
    FontState *rs;
    POLY_F3 *t2;
    POLY_F4 *pr;
    POLY_F3 *tr;

    h = cam_view.at.vy;
    if (h > 0) {
        h = 0;
    }
    sv = (FontState *)scratch_save_buf;
    sv->x = FONT_VAL(x);
    sv->y = FONT_VAL(y);
    sv->home_x = FONT_VAL(home_x);
    sv->home_y = FONT_VAL(home_y);
    sv->color = FONT_VAL(color);
    sv->src = FONT_VAL(src);
    sv->font_no = FONT_VAL(font_no);
    sv->cell_h = FONT_VAL(cell_h);
    sv->glyph_set = FONT_VAL(glyph_set);
    sv->row_w = FONT_VAL(row_w);
    sv->u = FONT_VAL(u);
    sv->v = FONT_VAL(v);
    sv->cell_w = FONT_VAL(cell_w);
    sv->alt_glyph_set = FONT_VAL(alt_glyph_set);
    sv->alt_row_w = FONT_VAL(alt_row_w);
    sv->alt_u = FONT_VAL(alt_u);
    sv->alt_v = FONT_VAL(alt_v);
    sv->wide_w = FONT_VAL(wide_w);
    ot = ((int *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 3;
    sc = (BriefTrailScratch *)SCRATCHPAD(0);
    if (brief_trail_reset_req == 1) {
        brief_trail_reset();
    } else {
        dx = cam_view.at.vx + brief_map_ox - brief_trail_last.vx;
        dz = brief_trail_last.vz - brief_map_oz + cam_view.at.vz;
        if ((u32)(dx + 0x40) >= 0x81 || (u32)(dz + 0x40) >= 0x81 || brief_path_tick == 1) {
            for (i = 0x3F; i > 0; i--) {
                brief_trails[0][i] = brief_trails[0][i - 1];
                brief_trails[1][i] = brief_trails[1][i - 1];
            }
            brief_trail_last.vx = cam_view.at.vx + brief_map_ox;
            brief_trail_last.vy = h;
            brief_trail_last.vz = brief_map_oz - cam_view.at.vz;
            if (brief_path_key < ((BriefPathKey *)brief_path)->duration) {
                brief_heading = ratan2(brief_path_dir.vx, -brief_path_dir.vz);
            }
        }
        sn = mat_sin(brief_heading);
        cs = mat_sin(0x400 - brief_heading);
        brief_trails[0]->vx = cam_view.at.vx + brief_map_ox - (cs >> 8);
        brief_trails[0]->vy = h;
        brief_trails[0]->vz = brief_map_oz - cam_view.at.vz - (sn >> 8);
        brief_trails[1]->vx = cam_view.at.vx + brief_map_ox + (cs >> 8);
        brief_trails[1]->vy = h;
        brief_trails[1]->vz = brief_map_oz - cam_view.at.vz + (sn >> 8);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x40; j++) {
            v.vx = brief_trails[i][j].vx - brief_map_ox;
            v.vy = brief_trails[i][j].vy;
            v.vz = brief_map_oz - brief_trails[i][j].vz;
            sc->z[i][j] = RotTransPers((SVECTOR *)&v, (int *)&sc->xy[i][j], (long *)&p, (long *)&f);
        }
    }
    for (i = 0; i < 0x3F; i++) {
        pr = &brief_trail_polys[disp_buf][i];
        *(int *)&pr->x0 = *(int *)&sc->xy[0][i];
        *(int *)&pr->x1 = *(int *)&sc->xy[1][i];
        *(int *)&pr->x2 = *(int *)&sc->xy[0][i + 1];
        *(int *)&pr->x3 = *(int *)&sc->xy[1][i + 1];
        addPrim(ot + ((sc->z[0][i] + sc->z[1][i + 1]) >> 1), pr);
    }
    q[0].vy = h;
    q[0].vx = cam_view.at.vx - (sn >> 12);
    q[0].vz = cam_view.at.vz - (cs >> 12);
    q[1].vx = cam_view.at.vx + (sn >> 7);
    q[1].vy = h + (brief_path_dir.vy >> 5);
    q[1].vz = cam_view.at.vz + (cs >> 7);
    q[2].vx = cam_view.at.vx - (cs >> 7) - (sn >> 7);
    q[2].vy = h - (brief_path_dir.vy >> 5);
    q[2].vz = cam_view.at.vz + (sn >> 7) - (cs >> 7);
    q[3].vx = cam_view.at.vx + (cs >> 7) - (sn >> 7);
    q[3].vy = h - (brief_path_dir.vy >> 5);
    q[3].vz = cam_view.at.vz - (sn >> 7) - (cs >> 7);
    for (i = 0; i < 4; i++) {
        sc->z[0][i] = RotTransPers((SVECTOR *)&q[i], (int *)&sc->xy[0][i], (long *)&p, (long *)&f);
    }
    tr = brief_marker_polys[disp_buf];
    tr->x0 = sc->xy[0][0].vx;
    tr->y0 = sc->xy[0][0].vy;
    tr->x1 = sc->xy[0][1].vx;
    tr->y1 = sc->xy[0][1].vy;
    tr->x2 = sc->xy[0][2].vx;
    tr->y2 = sc->xy[0][2].vy;
    addPrim(ot + sc->z[0][i], tr);
    t2 = brief_marker_polys[disp_buf];
    t2[1].x0 = sc->xy[0][1].vx;
    t2[1].y0 = sc->xy[0][1].vy;
    t2[1].x1 = sc->xy[0][0].vx;
    t2[1].y1 = sc->xy[0][0].vy;
    t2[1].x2 = sc->xy[0][3].vx;
    t2[1].y2 = sc->xy[0][3].vy;
    tr = &t2[1];
    addPrim(ot + sc->z[0][i], tr);
    rs = (FontState *)scratch_save_buf;
    FONT_VAL(x) = rs->x;
    FONT_VAL(y) = rs->y;
    FONT_VAL(home_x) = rs->home_x;
    FONT_VAL(home_y) = rs->home_y;
    FONT_VAL(color) = rs->color;
    FONT_VAL(src) = rs->src;
    FONT_VAL(font_no) = rs->font_no;
    FONT_VAL(clut) = rs->clut;
    FONT_VAL(cell_h) = rs->cell_h;
    FONT_VAL(glyph_set) = rs->glyph_set;
    FONT_VAL(row_w) = rs->row_w;
    FONT_VAL(u) = rs->u;
    FONT_VAL(v) = rs->v;
    FONT_VAL(cell_w) = rs->cell_w;
    FONT_VAL(alt_glyph_set) = rs->alt_glyph_set;
    FONT_VAL(alt_row_w) = rs->alt_row_w;
    FONT_VAL(alt_u) = rs->alt_u;
    FONT_VAL(alt_v) = rs->alt_v;
    FONT_VAL(wide_w) = rs->wide_w;
}

/* Restarts path playback at key 1, frame 0. */
void brief_path_start(void) { brief_path_key = 1; brief_path_tick = 0; }

/* Steps the briefing path: interpolates the target cam_view_at and the eye
   cam_view_eye between keys brief_path_key - 1 and brief_path_key over the
   key's duration (orbiting when the key asks for it), then moves on to the
   next key. Returns 1 at the end of the path. */
int brief_path_step(BriefPathKey *base)
{
    SVECTOR delta;
    SVECTOR prev;
    SVECTOR cur;
    BriefPathKey *s0;
    BriefPathKey *s1;
    int ret;
    int temp;

    ret = 0;
    if (base->duration > brief_path_key) {
        s0 = (BriefPathKey *)((char *)base + (brief_path_key - 1) * 16);
        prev.vx = (unsigned short)s0->dx;
        prev.vz = (unsigned short)s0->dy;
        s1 = base + brief_path_key;
        prev.vy = (unsigned short)s0->dz;

        cur.vx = (unsigned short)s1->dx;
        cur.vz = (unsigned short)s1->dy;
        cur.vy = (unsigned short)s1->dz;

        delta.vx = cur.vx - prev.vx;
        delta.vz = cur.vz - prev.vz;
        delta.vy = cur.vy - prev.vy;

        if (delta.vx || delta.vy || delta.vz)
            VectorNormalSS((SVECTOR *)&delta, &brief_path_dir);

        brief_labels_on = 1;

        if (*(short *)((char *)s1 + 12) == 0)
            s1->duration = 100;

        delta = vec_lerp_s(&prev, &cur, brief_path_tick, s1->duration);

        if (cur.vx || cur.vz) {
            cam_view.at.vx = delta.vx;
            cam_view.at.vy = delta.vy;
            cam_view.at.vz = delta.vz;
        } else {
            ret = 1;
        }

        if (brief_path_key == 1 && brief_path_tick == 0) {
            unsigned short ta = s0->x;
            unsigned short tb = s0->y;
            unsigned short tc = s0->z;

            brief_path_prev_x = ta;
            brief_path_prev_z = tb;
            brief_path_prev_y = tc;
        }

        prev.vx = brief_path_prev_x;
        prev.vz = brief_path_prev_z;
        prev.vy = brief_path_prev_y;

        cur.vx = (unsigned short)s1->x;
        cur.vz = (unsigned short)s1->y;
        cur.vy = (unsigned short)s1->z;

        if (s1->x == 0 && s1->y == 0 && s1->z == 0)
            s1->z = -1000;

        delta = vec_lerp_s(&prev, &cur, brief_path_tick, s1->duration);

        if (cur.vx || cur.vz) {
            cam_view_eye[0] = delta.vx;
            cam_view.eye.vy = delta.vy;
            cam_view.eye.vz = delta.vz;

            if (s1->orbit_angle != 0) {
                temp = cam_distance_xz((CamView *)&cam_view_eye[-8]);
                menu_cam.dist = temp;
                cam_orbit((CamView *)&cam_view_eye[-8],
                              (s1->orbit_angle * brief_path_tick) / s1->duration, temp);
            }
        } else {
            ret = 1;
        }

        if (menu_page_switching == 0)
            brief_path_tick = brief_path_tick + 1;

        if (brief_path_tick < s1->duration) {
            if (brief_path_skip != 1)
                return ret;
        }

        brief_path_tick = 0;
        brief_path_key = brief_path_key + 1;
        brief_path_prev_x = cam_view.eye.vx;
        brief_path_prev_z = cam_view.eye.vz;
        brief_path_prev_y = cam_view.eye.vy;
    } else {
        ret = 1;
    }
    return ret;
}

/* Prints the three coordinates of cam_view_at as X/Y/Z lines, then moves the
   map window (brief_map_cx, brief_map_cz) to them and makes cam_view_at and
   cam_view_eye relative to it. */
void brief_path_frame(void *base)
{
    /* ALIAS: Words of the vectors at cam_view_eye and cam_view_at that this function
       reaches as scalars (lui each time); the unit sees them as arrays. */
    PART_ASM_NAME_N(int, w1f8, 1, "cam_view_eye", &cam_view.eye.vx);
    PART_ASM_NAME_N(int, w20c, 1, "cam_view_at_y", &cam_view.at.vy);
    PART_ASM_NAME_N(int, w1fc, 1, "cam_view_eye_y", &cam_view.eye.vy);
    PART_ASM_NAME_N(int, w200, 1, "cam_view_eye_z", &cam_view.eye.vz);
    int i, n;
    int ox, oz, vx, vz;
    int t20, t1f8, t1f2, t1fc;

    if (brief_path_step((BriefPathKey *)base) == 1) return;

    n = cam_view.at.vx;
    menu_font = 4;
    menu_font_clut = 0;
    menu_font_prop = 0;

    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    brief_coord_buf[1] = 0x20;
    brief_coord_buf[7] = 0;
    brief_coord_buf[0] = 0x58;
    menu_print((char *)brief_coord_buf, 10, 0x8C);

    n = (brief_coord_buf[6] & 0xF) - w20c[0];
    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    brief_coord_buf[0] = 0x59;
    menu_print((char *)brief_coord_buf, 10, 0x9A);

    n = cam_view.at.vz;
    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    brief_coord_buf[0] = 0x5A;
    menu_print((char *)brief_coord_buf, 10, 0xA8);

    ox = cam_view_at[0];
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    oz = cam_view_at[2];
    menu_font = 1;
    menu_font_prop = 1;
    brief_map_cx = (ox >> 7) - 8;
    brief_map_cz = (oz >> 7) - 8;
    if (brief_map_cx < 0) brief_map_cx = 0;
    if (brief_map_cz < 0) brief_map_cz = 0;
    if (brief_map_cx >= 0x70) brief_map_cx = 0x6F;
    if (brief_map_cz >= 0x70) brief_map_cz = 0x6F;

    vx = brief_map_cx + 8;
    vx <<= 7;
    vz = (brief_map_cz + 8) << 7;

    cam_view_at[0] = ox - vx;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t20 = w20c[0];
    t1f8 = w1f8[0];
    cam_view_at[2] = vz - oz;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f2 = w200[0];
    brief_map_ox = vx;
    do { brief_map_oz = vz; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f8 = t1f8 - vx;
    t1fc = w1fc[0];
    vz = vz - t1f2;
    w20c[0] = t20;
    w1f8[0] = t1f8;
    w200[0] = vz;
    w1fc[0] = t1fc;
}

/* Allocates two buffers of 64 2x4 tiles for the map panel's blips. */
void brief_map_init_tiles(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        brief_blip_tiles[i] = (TILE *)sys_heap_alloc(0x400);
        for (j = 0; j < 0x40; j++) {
            TILE *t = brief_blip_tiles[i] + j;
            SetTile(t);
            t->w = 2;
            t->h = 4;
        }
    }
}

/* Builds the map panel's primitives: the panel quad (unfolding while
   brief_view_tick is below 0x40), one TILE per visible Blip, the LINE_F2 chain
   through the route points at +0x3506 of brief_data, and four position
   marker tiles. In the line loop `i + 1` is written out at both uses and the
   base is read before the index is scaled. */
void brief_map_draw(void)
{
    int mask;
    POLY_FT4 *q;
    TILE *t UNSET_INIT(0);
    TILE *last;
    int n;
    int i;
    u8 *e;
    LINE_F2 *l UNSET_INIT(0);
    int x0, y0, x1, y1;
    int cnt;

    mask = 1 << save_slot_rec->level;
    q = brief_map_quads + disp_buf;
    if (brief_view_tick < 0x40) {
        if (brief_view_tick == 0x30)
            menu_snd_queue |= 0x800;
        if (brief_view_tick < 0x10) {
            setXYWH(q, 0x70, 0x8E, 0x61, 0xC2);
        } else if (brief_view_tick < 0x30) {
            int s, c2, d, a, b, a3, a0;
            s = mat_sin((brief_view_tick + 0x10) << 6) * 0x60 >> 15;
            c2 = mat_sin(0x400 - ((brief_view_tick + 0x10) << 6));
            d = brief_view_tick - 0x10;
            a = -(d * 0x68) >> 5;
            b = d * 0x30 >> 5;
            q->x0 = a + 0x70;
            a3 = a + 0xA0;
            q->y0 = b + 0x90;
            q->x1 = a3 + s;
            c2 = c2 * 0x60 >> 15;
            a0 = b + 0xF0;
            q->y1 = a0 - c2 - c2;
            q->x2 = a3 - s;
            q->y2 = a0 + c2 + c2;
            q->x3 = a + 0xD0;
            q->y3 = b + 0x150;
        } else {
            setXYWH(q, 8, 0xBE, 0x61, 0xC2);
        }
        addPrim(OTP + 1, q);
        return;
    }
    last = 0;
    n = 0;
    e = (u8 *)brief_data;
    setXYWH(q, 8, 0xBE, 0x61, 0xC2);
    for (i = 0; i < *(int *)(e + USA_FRG(0xCF4, 0x1234)); e = (u8 *)brief_data, i++) {
        Blip *r = (Blip *)(e + USA_FRG(0xCF8, 0x1238) + i * 0xC);
        if (!(r->mask & mask))
            continue;
        if (!((r->type == 0x54 && !(sys_frame_count & 8)) || (r->type != 0x54 && (sys_frame_count & 0x18))))
            continue;
        if (r->type == 0x58)
            continue;
        t = brief_blip_tiles[disp_buf] + n;
        {
            int xx = (((short)r->x >> 7) * 3 >> 2) + 7;
            int yy = (short)r->y;
            t->x0 = xx;
            t->y0 = ((yy >> 7) * 3 >> 1) + 0xBE;
        }
        if (r->type == 0x54) {
            t->r0 = 0xFF;
            t->g0 = 0;
            t->b0 = 0;
        } else if (r->type == 0x52 || r->type == 0x45 || r->type == 0x47) {
            t->r0 = 0xFF;
            t->g0 = 0xFF;
            t->b0 = 0xFF;
        } else if (r->type == 0x4D) {
            t->r0 = 0;
            t->g0 = 0;
            t->b0 = 0xFF;
        } else if (r->type == 0x50) {
            t->r0 = 0xFF;
            t->g0 = 0xFF;
            t->b0 = 0;
        }
        CatPrim((int *)(last ? last : (TILE *)q), (void *)t);
        last = t;
        n++;
    }
    {
    u8 *g = (u8 *)brief_data;
    x0 = SX(g, USA_FRG(0x3506, 0x3A46)) * 3 / 4 + 8;
    y0 = SX(g, USA_FRG(0x3508, 0x3A48)) * 3 / 2 + 0xC0;
    if (brief_trail_on == 1) {
        cnt = 1;
        if (brief_view_tick >= 0x80)
            cnt = brief_path_key;
    } else {
        cnt = SH(g, USA_FRG(0x350C, 0x3A4C)) - 1;
    }
    }
    for (i = 0; i < cnt; i++) {
        if (cnt == i + 1 && brief_trail_on == 1) {
            x1 = brief_map_cx * 3 / 4 + 0xE;
            y1 = brief_map_cz * 3 / 2 + 0xCC;
        } else {
            char *g = (u8 *)brief_data;
            char *f = g + (i + 1) * 16;
            x1 = SX(f, USA_FRG(0x3506, 0x3A46)) * 3 / 4 + 8;
            y1 = SX(f, USA_FRG(0x3508, 0x3A48)) * 3 / 2 + 0xC0;
        }
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = x0;
        l->y0 = y0;
        l->x1 = x1;
        l->y1 = y1;
        l->r0 = 0xFF;
        l->g0 = 0xFF;
        l->b0 = 0;
        if (i == 0) {
            if (last == 0)
                CatPrim((int *)q, (void *)l);
            else
                CatPrim((int *)t, (void *)l);
        } else {
            CatPrim((int *)&menu_line_prims[disp_buf][menu_line_count - 1], (void *)l);
        }
        x0 = x1;
        y0 = y1;
        menu_line_count++;
    }
    x1 = brief_map_cx * 3 / 4 + 8;
    y1 = brief_map_cz * 3 / 2 + 0xC0;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = y1;
            t->w = 0x68;
            t->h = 2;
        } else if (i == 1) {
            t->x0 = x1;
            t->y0 = 0xB8;
            t->w = i;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = x1 + 0xC;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = y1 + 0x18;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 2;
        }
        t->r0 = 0x40;
        t->g0 = 0xC0;
        t->b0 = 0x80;
        t->code &= ~2;
        if (i == 0)
            setaddr(l, t);
        else
            setaddr(t - 1, t);
        t++;
        menu_tile_count++;
    }
    t->w = 0xC;
    t->h = 0x18;
    t->r0 = 0x80;
    t->g0 = 0x60;
    t->b0 = 0x60;
    t->x0 = x1;
    t->y0 = y1;
    setaddr(t - 1, t);
    t->code |= 2;
    t++;
    menu_tile_count++;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 0x68;
            t->h = 1;
        } else if (i == 1) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = 0x6C;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = 0x188;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 1;
        }
        t->g0 = 0x80;
        t->b0 = 0x40;
        t->r0 = 0;
        t->code &= ~2;
        setaddr(t - 1, t);
        t++;
        menu_tile_count++;
    }
    if (brief_mode == 2)
        AddPrims((P_TAG *)(OTP + 2), (P_TAG *)q, (P_TAG *)(t - 1));
    else
        AddPrims((P_TAG *)OTP, (P_TAG *)q, (P_TAG *)(t - 1));
}

#define SC ((BriefMapScratch *)brief_map_scratch)

/* Draws the 16 x 16 cells of the height map (brief_data + 0x3D20, 128 wide)
   from the window at (brief_map_cx, brief_map_cz): two lit triangles per cell,
   coloured from brief_terrain_colors by the cell's high nibble, and the cell
   outlines. The patch is 16 x 16 cells; a cell is skipped only when all four
   of its corners are off screen by the u16 compare (past 320 across and past
   480 down, a negative coordinate counting as past), so a cell that
   straddles an edge is still drawn. */
void brief_terrain_draw(void)
{
    short v[4];
    int p, flag;
    FontState *save;
    int map;
    int m, i, k, s;
    int off, t, z3;
    u8 *t6, *t5;
    u8 c, h0, h1, h2, h3;
    int g, z UNSET_INIT(0), sh0, sh1, lum, r, gg, b;
    short col, row;
    int ci;
    u8 us;
    LINE_F4 *prim;
    POLY_F3 *tri;
    DVECTOR *a, *bb, *cc, *dd;
    u32 *ot;
    u32 *ote;
    int tz;

    ot = (u32 *)((intptr_t)((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 0x1000);
    ((FontState *)scratch_save_buf)->x = FONT_VAL(x);
    ((FontState *)scratch_save_buf)->y = FONT_VAL(y);
    ((FontState *)scratch_save_buf)->home_x = FONT_VAL(home_x);
    ((FontState *)scratch_save_buf)->home_y = FONT_VAL(home_y);
    ((FontState *)scratch_save_buf)->color = FONT_VAL(color);
    ((FontState *)scratch_save_buf)->src = FONT_VAL(src);
    ((FontState *)scratch_save_buf)->font_no = FONT_VAL(font_no);
    ((FontState *)scratch_save_buf)->cell_h = FONT_VAL(cell_h);
    ((FontState *)scratch_save_buf)->glyph_set = FONT_VAL(glyph_set);
    ((FontState *)scratch_save_buf)->row_w = FONT_VAL(row_w);
    ((FontState *)scratch_save_buf)->u = FONT_VAL(u);
    ((FontState *)scratch_save_buf)->v = FONT_VAL(v);
    ((FontState *)scratch_save_buf)->cell_w = FONT_VAL(cell_w);
    ((FontState *)scratch_save_buf)->alt_glyph_set = FONT_VAL(alt_glyph_set);
    ((FontState *)scratch_save_buf)->alt_row_w = FONT_VAL(alt_row_w);
    brief_map_scratch = SCRATCHPAD(0);
    tz = brief_map_cz;  /* FAKE(var): brief_map_cz read here and brief_map_cx two saves later; retail loads brief_map_cx between the 0x44 and 0x48 words */
    ((FontState *)scratch_save_buf)->alt_u = FONT_VAL(alt_u);
    ((FontState *)scratch_save_buf)->alt_v = FONT_VAL(alt_v);
    map = (tz << 7) + brief_map_cx;
    ((FontState *)scratch_save_buf)->wide_w = FONT_VAL(wide_w);

    for (m = 0; m < 9; m += 8) {
        for (i = 0; i < 9; i++) {
            s = map + ((i + m) << 7);  /* FAKE(var): row offset kept in the triangle counter s; retail has both in s3, a separate local takes t1 from the ordering-table slot */
            t = 8 - m;
            for (k = 0; k < 17; k++) {
                v[0] = (k - 8) << 7;
                v[2] = (t - i) << 7;
                v[1] = -(*(u8 *)(brief_terrain_cells + s + k) & 0xF) << 6;
                SC->z[i][k] = RotTransPers((SVECTOR *)v, (int *)(brief_map_scratch + i * 0x44 + k * 4), (long *)&p, (long *)&flag);
            }
        }

        t6 = (u8 *)brief_data + (map + USA_FRG(0x3D20, 0x3CE0)) + (m << 7);
        t5 = t6 + 0x81;
        for (i = 0, k = 0; i < 256; i++, k++) {
            ci = i >> 1;
            col = ci & 0xF;
            c = *t6;
            h0 = c & 0xF;
            h1 = t5[-0x80] & 0xF;
            h3 = t5[-1] & 0xF;
            h2 = t5[0] & 0xF;
            row = i >> 5;
            a = &SC->xy[row][col];
            bb = &SC->xy[row][col + 1];
            cc = &SC->xy[row + 1][col];
            dd = &SC->xy[row + 1][col + 1];
            prim = brief_terrain_lines[disp_buf] + (ci + m * 16);
            if ((menu_tick + (z >> 2)) * 2 % 256 < 0x80)
                us = (menu_tick + (z >> 2)) * 2 % 128;
            else
                us = -0x80 - (menu_tick + (z >> 2)) * 2 % 128;
            prim->g0 = (us >> 1) + 0x60;
            if (h0 == h1 && h0 == h3 && h0 == h2) {
                *(int *)&prim->x0 = *(int *)cc;
                *(int *)&prim->x1 = *(int *)a;
                *(int *)&prim->x2 = *(int *)bb;
                *(int *)&prim->x3 = *(int *)bb;
            } else {
                *(int *)&prim->x0 = *(int *)a;
                *(int *)&prim->x1 = *(int *)bb;
                *(int *)&prim->x2 = *(int *)cc;
                *(int *)&prim->x3 = *(int *)a;
            }
            if ((u16)dd->vx > 0x140 && (u16)bb->vx > 0x140 &&
                (u16)cc->vx > 0x140 && (u16)a->vx > 0x140 &&
                (u16)a->vy > 0x1E0 && (u16)dd->vy > 0x1E0 &&
                (u16)bb->vy > 0x1E0 && (u16)cc->vy > 0x1E0) {
                i++;
            } else {
                s = 0;
                b = h0 - h3;  /* FAKE(var): first difference through b; retail computes it first in a1 and adds it second */
                sh0 = ((h0 - h1) + b) << 5;
                g = h1 - h2;
                sh1 = ((h3 - h2) + g) << 5;
                off = (c >> 4) * 4;
                z = (SC->z[row][col] + SC->z[row + 1][col] + SC->z[row][col + 1] + SC->z[row + 1][col + 1]) >> 2;
                z3 = z * 3;
                ote = (u32 *)(z * 4 + (intptr_t)ot);
            stop:
                {
                    /* FAKE(block): loop-depth weight for the whole triangle body (s, i, z, m, the 0xFFFFFF mask, the offset chain); a real loop hoists the range test and the brief_terrain_tris address */
                    do {
                        lum = 0xA00 - z3;
                        if (s == 0)
                            lum += sh0;
                        else
                            lum += sh1;
                        r = (((u8 *)brief_terrain_colors)[off] * lum) >> 11;
                        if (r >= 0x100) r = 0xFF;
                        if (r < 0) r = 0;
                        gg = (((u8 *)brief_terrain_colors)[off + 1] * lum) >> 11;
                        if (gg >= 0x100) gg = 0xFF;
                        if (gg < 0) gg = 0;
                        b = (((u8 *)brief_terrain_colors)[off + 2] * lum) >> 11;
                        if (b >= 0x100) b = 0xFF;
                        if (b < 0) b = 0;
                        tri = brief_terrain_tris[disp_buf] + (i + m * 32);
                        if (s == 0) {
                            *(int *)&tri->x0 = *(int *)a;
                            *(int *)&tri->x1 = *(int *)bb;
                            *(int *)&tri->x2 = *(int *)cc;
                            i++;
                        } else {
                            *(int *)&tri->x0 = *(int *)bb;
                            /* FAKE(block): loop-depth weight for dd; purpose unknown */
                            do {
                                *(int *)&tri->x1 = *(int *)dd;
                            } while (0);
                            *(int *)&tri->x2 = *(int *)cc;
                        }
                        tri->r0 = r;
                        tri->g0 = gg;
                        tri->b0 = b;
                        if ((unsigned)(z - 2) < 0x3FE)
                            addPrim(ote, tri);
                        s++;
                    } while (0);
                    if (s < 2)
                        goto stop;  /* FAKE(goto): a real loop hoists the range test and the brief_terrain_tris address (pass 2: kept; documented phony-loop wrapper (loop.md goto-loop), not tried) */
                }
            }
            if ((k & 0xF) == 0xF && k != 0) {
                t5 += 0x70;
                t6 += 0x70;
            }
            t5++;
            t6++;
        }
    }

    save = (FontState *)scratch_save_buf;
    FONT_VAL(x) = save->x;
    FONT_VAL(y) = save->y;
    FONT_VAL(home_x) = save->home_x;
    FONT_VAL(home_y) = save->home_y;
    FONT_VAL(color) = save->color;
    FONT_VAL(src) = save->src;
    FONT_VAL(font_no) = save->font_no;
    FONT_VAL(clut) = save->clut;
    FONT_VAL(cell_h) = save->cell_h;
    FONT_VAL(glyph_set) = save->glyph_set;
    FONT_VAL(row_w) = save->row_w;
    FONT_VAL(u) = save->u;
    FONT_VAL(v) = save->v;
    FONT_VAL(cell_w) = save->cell_w;
    FONT_VAL(alt_glyph_set) = save->alt_glyph_set;
    FONT_VAL(alt_row_w) = save->alt_row_w;
    FONT_VAL(alt_u) = save->alt_u;
    FONT_VAL(alt_v) = save->alt_v;
    FONT_VAL(wide_w) = save->wide_w;
    AddPrims((P_TAG *)(ot + 1), (P_TAG *)brief_terrain_lines[disp_buf], (P_TAG *)(brief_terrain_lines[disp_buf] + 0xFF));
}

/* Renders the model of each object of the list at brief_data + 0xCF4 that is
   shown for the current mode and lies inside the map window, at its position
   and heading. */
void brief_draw_models(void)
{
    int i;
    int mask;
    int idx;
    int da;
    int pc;
    BriefModelWork w;
    BriefModel *p;

    mask = 1 << save_slot_rec->level;

    for (i = 0; i < *(int *)(brief_data + USA_FRG(0xCF4, 0x1234)); i++) {
        p = (BriefModel *)((unsigned char *)brief_data + USA_FRG(0xCF8, 0x1238) + i * 12);

        if (!(p->flags & mask))
            continue;

        idx = p->index;
        if (p->type == 1)
            idx += save_slot_rec->aces_down;

        da = ((short)p->a >> 7) - brief_map_cx;
        pc = ((short)p->c >> 7) - brief_map_cz;
        if ((unsigned)da >= 0x10)
            continue;
        if ((unsigned)pc >= 0x10)
            continue;

        w.t[0] = p->a - brief_map_ox;
        w.t[1] = p->b;
        w.t[2] = brief_map_oz - p->c;
        w.v[0] = (cam_view_eye[0] - w.t[0]) << 2;
        w.v[1] = (cam_view_eye[1] - w.t[1]) << 2;
        w.v[2] = (cam_view_eye[2] - w.t[2]) << 2;

        cam_set_eye((int *)(cam_view_eye - 8), w.v);
        SetTransMatrix((void *)(cam_view_eye - 8));

        w.rot[2] = 0;
        w.rot[0] = 0;
        w.rot[1] = p->d;
        RotMatrix((SVECTOR *)w.rot, (MATRIX *)w.m);

        SetRotMatrix((void *)(cam_view_eye - 8));
        SetMulRotMatrix((MATRIX *)w.m);

        if (idx < 12)
            mmdl_render_ft((unsigned char *)brief_models[idx]);
        else
            mmdl_render_f((unsigned char *)brief_models[p->index]);

        SetRotMatrix((void *)&cam_view);
    }
}

/* For each 64-byte entry of the list at brief_data + USA_FRG(0x12FC, 0x183C) that is shown
   for the current mode and lies in the 16 x 16 cells from (brief_map_cx,
   brief_map_cz), projects its position and draws a two-segment leader line and a dark box, with the
   entry's three text lines drawn by menu_print beside it. */
void brief_draw_labels(void)
{
    short v[4];
    unsigned short sxy[2];
    short a[2];
    short b[2];
    int p;
    int flag;
    int i, j, w, w2, dx, dz, mask;
    unsigned char *r;
    LINE_F2 *l;
    TILE *t;

    i = 0;
    mask = 1 << save_slot_rec->level;
    menu_font_clut = 6;
    menu_font = 4;
    for (; i < *(int *)(brief_data + USA_FRG(0x12F8, 0x1838)); i++) {
        if (brief_mode == 2 && i != brief_point_index)
            continue;
        r = (unsigned char *)brief_data + (i * 64 + USA_FRG(0x12FC, 0x183C));
        if (!(r[0] & mask))
            continue;
        dx = (((BriefPoint *)r)->x >> 7) - brief_map_cx;
        dz = (((BriefPoint *)r)->z >> 7) - brief_map_cz;
        cam_look_at(&cam_view, (intptr_t)&cam_view.eye);
        cam_set_eye((int *)&cam_view, &cam_view.eye.vx);
        SetTransMatrix((MATRIX *)&cam_view);
        SetRotMatrix((MATRIX *)&cam_view);
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;
        v[0] = ((BriefPoint *)r)->x - brief_map_ox;
        v[1] = ((BriefPoint *)r)->y;
        v[2] = brief_map_oz - ((BriefPoint *)r)->z;
        RotTransPers((SVECTOR *)v, (int *)sxy, (long *)&p, (long *)&flag);
        if ((unsigned)(sxy[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(sxy[1] - 0x8C) >= 0xF1)
            continue;
        if (brief_mode == 2 && (unsigned)(sxy[0] - 0xAD) < 0xF)
            sxy[0] = 0xB4;
        if (r[2] == 0) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] - 0x28) & ~1;
            if (a[1] < 0xB4)
                continue;
        } else if (r[2] == 1) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] + 0x28) & ~1;
            if (a[1] >= 0x169)
                continue;
        } else if (r[2] == 2) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] + 0x28) & ~1;
            if (b[1] >= 0x169)
                continue;
        } else if (r[2] == 3) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] - 0x28) & ~1;
            if (b[1] < 0xB4)
                continue;
        }
        if (r[0x14] == 0x5A) {
            for (j = 0; j < 8; j++) {
                (r + j)[4] = brief_ace_ac_names[save_slot_rec->aces_down][j];
                (r + j)[0x2C] = brief_ace_values[save_slot_rec->aces_down][j];
            }
        }
        if (r[2] < 2) {
            w = menu_print((char *)(r + 4), a[0], a[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += menu_print((char *)(r + 0x14), a[0] + w + 6, a[1] - 0x10);
            w += 6;
            w2 = menu_print((char *)(r + 0x24), a[0], a[1] + 4);
            if (w < w2)
                w = w2;
            b[0] = a[0] + w;
            b[1] = a[1];
        } else {
            w = menu_print((char *)(r + 4), b[0], b[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += menu_print((char *)(r + 0x14), b[0] + w + 6, b[1] - 0x10);
            w += 6;
            w2 = menu_print((char *)(r + 0x24), b[0], b[1] + 4);
            if (w < w2)
                w = w2;
            a[0] = b[0] + w;
            a[1] = b[1];
        }
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = sxy[0];
        l->y0 = sxy[1];
        l->x1 = a[0];
        l->y1 = a[1];
        l->g0 = 0xC0;
        l->r0 = 0;
        l->b0 = 0;
        addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]), l);
        menu_line_count++;
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = a[0];
        l->y0 = a[1];
        l->x1 = b[0];
        l->y1 = b[1];
        l->g0 = 0xC0;
        l->r0 = 0;
        l->b0 = 0;
        addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]), l);
        menu_line_count++;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->r0 = 0;
        t->g0 = 0;
        t->b0 = 0;
        t->code |= 2;
        if (r[2] < 2) {
            t->x0 = a[0] - 2;
            t->y0 = a[1] - 0x14;
        } else {
            t->x0 = b[0] - 2;
            t->y0 = b[1] - 0x14;
        }
        t->w = w + 4;
        t->h = 0x28;
        addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 1, t);
        menu_tile_count++;
    }
    menu_font_clut = 0;
    menu_font = 1;
}

/* Allocates two sets of four semi-transparent grey sprites and a pair of work records for each. */
void brief_sprites_init(void) {
    int i, j;
    SPRT *s;
    for (i = 0; i < 2; i++) {
        brief_sprites[i] = (SPRT *)sys_heap_alloc(0x50);
        brief_sprite_modes[i] = (char *)sys_heap_alloc(0x18);
        SetDrawMode((DR_MODE *)brief_sprite_modes[i], 0, 1, 0x28, 0);
        SetDrawMode((DR_MODE *)(brief_sprite_modes[i] + 0xC), 0, 1, 8, 0);
        for (j = 0; j < 4; j++) {
            s = brief_sprites[i] + j;
            SetSprt(s);
            s->w = 0x40;
            s->h = 0x40;
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            SetSemiTrans(s, 1);
        }
    }
}

/* Sets sprite p to cell n of the 64 x 64 icon sheet (CLUT by row). */
void brief_sprite_set_cell(S97 *p, int n) { p->a = (n & 3) << 6; p->b = (n >> 2) << 6; p->c = n < 4 ? 0x7953 : 0x7952; }

/* Projects the entries of the brief_data table whose flag matches the current
   mask and that lie near the camera, and links up to four sprites for them
   into the ordering table between two fixed primitives. */
void brief_draw_sprites(void)
{
    struct {
        short a[4];
        unsigned short b[4];
        int c;
        int d;
    } L;
    BriefSprite *e;
    int i;
    int j;
    int mask;
    SPRT *sp;
    int off;
    int dx, dz;
    short t2;
    int *p;
    int *q;
    S32 *work;

    j = 0;
    i = 0;

    p = (int *)((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    mask = 1 << save_slot_rec->level;
    addPrim(p + 1, brief_sprite_modes[disp_buf] + 0xC);

    q = p + 1;

    for (; i < *(int *)(brief_data + USA_FRG(0x32FC, 0x383C)); i++) {
        off = i * 8 + USA_FRG(0x3300, 0x3840);
        e = (BriefSprite *)(brief_data + off);
        if (!(e->flag & mask))
            continue;
        dx = ((short)e->x >> 7) - brief_map_cx;
        dz = ((short)e->z >> 7) - brief_map_cz;
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;

        work = (S32 *)&cam_view;
        cam_look_at((CamView *)work, (intptr_t)(work + 1));
        cam_set_eye((int *)work, (int *)(work + 1));
        SetTransMatrix((MATRIX *)work);
        SetRotMatrix((MATRIX *)work);

        L.a[0] = e->x - brief_map_ox;
        L.a[1] = e->y;
        t2 = brief_map_oz;
        t2 -= e->z;
        L.a[2] = t2;
        RotTransPers((SVECTOR *)L.a, (int *)L.b, (long *)&L.c, (long *)&L.d);

        if ((unsigned)(L.b[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(L.b[1] - 0x8C) >= 0x105)
            continue;
        if (brief_mode == 2) {
            if ((unsigned)(L.b[0] - 0xB1) >= 5)
                continue;
            if ((unsigned)(L.b[1] - 0xFF) >= 7)
                continue;
            j += 3;
            L.b[0] = 0xF6;
            L.b[1] = 0x124;
        }

        sp = &brief_sprites[disp_buf][j];
        brief_sprite_set_cell((S97 *)sp, e->cell);
        sp->x0 = L.b[0];
        sp->y0 = L.b[1];
        if (sys_frame_count & 4) {
            addPrim(q, sp);
        }
        j++;
        if (j >= 4)
            break;
    }

    addPrim(q, brief_sprite_modes[disp_buf]);
}

/* Empty. */
// name?: none (empty, no callers; between brief_draw_sprites and menu_bg_init)
void func_8009815C(void) {
}

/* Allocates the menu backdrop: two full-screen tiles of grey 8 and, for each,
   a DR_MODE that selects subtractive blending before it and one after it. */
void menu_bg_init(void) {
    int i;
    TILE *t;
    menu_bg_tiles = (TILE *)sys_heap_alloc(0x20);
    menu_bg_mode = (char *)sys_heap_alloc(0x18);
    menu_bg_end = (char *)sys_heap_alloc(0x18);
    for (i = 0; i < 2; i++) {
        t = menu_bg_tiles + i;
        SetTile(t);
        SetSemiTrans(t, 1);
        t->r0 = 8;
        t->g0 = 8;
        t->b0 = 8;
        t->w = 0x140;
        t->x0 = 0;
        t->y0 = 0;
        t->h = 0x1E0;
        SetDrawMode((DR_MODE *)(menu_bg_mode + i * 0xC), 0, 0, 0x40, 0);
        SetDrawMode((DR_MODE *)(menu_bg_end + i * 0xC), 0, 1, 0, 0);
    }
}

/* Draws the menu backdrop at the back of the ordering table: this frame's
   tile of menu_bg_tiles between the menu_bg_mode and menu_bg_end packets,
   opaque when a is 0, otherwise semi-transparent (subtracting 8 from the
   previous picture); nothing when a is negative. */
void menu_draw_bg(int a)
{
    intptr_t q;

    intptr_t p;
    TILE *t;

    if (a >= 0) {
        p = (intptr_t)menu_bg_mode + disp_buf * 12;
        t = &menu_bg_tiles[disp_buf];
        q = (intptr_t)menu_bg_end + disp_buf * 12;
        if (a == 0) {
            SetSemiTrans(t, 0);
        } else {
            SetSemiTrans(t, 1);
        }
        t->r0 = a;
        t->g0 = a;
        t->b0 = a;
        CatPrim((int *)p, (void *)t);
        CatPrim((int *)t, (void *)q);
        AddPrims((P_TAG *)(((char *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 0x1FFC), (P_TAG *)p, (P_TAG *)q);
    }
}

/* Empty. */
// name?: none (empty, no callers; between menu_draw_bg and menu_wipe_init)
void func_8009832C(void) {
}

/* Allocates two banks of 30 TILE strips (8x16 semi-transparent grey and
   16x16 blue) for each of two buffers, then two DR_MODE packets. */
void menu_wipe_init(void)
{
    int i;
    int j;
    TILE *t;

    for (i = 0; i < 2; i++) {
        menu_wipe_strips[i] = sys_heap_alloc(0x1E0);
        menu_wipe_bars[i] = sys_heap_alloc(0x1E0);

        for (j = 0; j < 30; j++) {
            t = (TILE *)(menu_wipe_strips[i] + j * 16);
            SetTile(t);
            SetSemiTrans(t, 1);
            t->r0 = 8;
            t->g0 = 8;
            t->b0 = 8;
            t->x0 = 0;
            t->y0 = j * 16;
            t->w = 8;
            t->h = 16;

            t = (TILE *)(menu_wipe_bars[i] + j * 16);
            SetTile(t);
            SetSemiTrans(t, 0);
            t->r0 = 0xA0;
            t->g0 = 0xA0;
            t->b0 = 0xFF;
            t->x0 = 0;
            t->y0 = j * 16;
            t->w = 16;
            t->h = 16;
        }
    }

    menu_wipe_mode = (char *)sys_heap_alloc(0x18);

    for (i = 0; i < 2; i++) {
        SetDrawMode((DR_MODE *)(menu_wipe_mode + i * 0xC), 0, 0, 0x48, 0);
    }
}

/* Steps a screen wipe: 30 strips of 16 bytes per buffer in menu_wipe_strips (and
   menu_wipe_bars when arg0 is 0) are widened with the counter menu_wipe_tick, tinted
   with arg1 and linked into the ordering table. Returns nonzero once the
   counter has passed 0x200 / arg1 + 0x28. */
int menu_wipe_step(int arg0, int arg1)
{
    intptr_t v10, v18;

    int size;
    int i, off, off2, s7, s72, t;
    unsigned char **base;
    unsigned char **base2;
    TILE *p;

    if (arg1 < 0)
        RETURN_UNSET;
    if (menu_wipe_tick < 0)
        RETURN_UNSET;

    size = 0x150;
    t = disp_buf * 12;
    v10 = (intptr_t)menu_wipe_mode + t;
    v18 = (intptr_t)menu_bg_end + t;
    if (menu_wipe_tick < 0x29) {
        size = menu_wipe_tick;
        size *= 8;
    }

    i = 0;
    if (arg0 == 0) {
        base = menu_wipe_bars;
        s7 = 0x140 - size;
        off2 = -0x10;
        off = 0;
        do {
            p = (TILE *)(base[disp_buf] + off);
            if (i & 1)
                p->x0 = s7;
            else
                p->x0 = size;
            if (i > 0)
                CatPrim((int *)(base[disp_buf] + off2), (void *)p);
            off2 += 0x10;
            i++;
            off += 0x10;
        } while (i < 0x1E);
        if (i > 0) {
            CatPrim((int *)p, (void *)menu_wipe_strips[disp_buf]);
        }
        i = 0;
    }

    base2 = menu_wipe_strips;
    s72 = 0x140 - size;
    off2 = -0x10;
    off = 0;
    do {
        p = (TILE *)(base2[disp_buf] + off);
        if (i & 1)
            p->x0 = s72;
        else
            p->x0 = 0;
        p->w = size;
        if (arg1 == 0)
            SetSemiTrans(p, 0);
        else
            SetSemiTrans(p, 1);
        p->r0 = arg1;
        p->g0 = arg1;
        p->b0 = arg1;
        if (i > 0)
            CatPrim((int *)(base2[disp_buf] + off2), (void *)p);
        off2 += 0x10;
        i++;
        off += 0x10;
    } while (i < 0x1E);

    if (arg0 == 0) {
        CatPrim((int *)v10, (void *)menu_wipe_bars[disp_buf]);
    } else if (arg0 == 1) {
        CatPrim((int *)v10, (void *)menu_wipe_strips[disp_buf]);
    }

    CatPrim((int *)(menu_wipe_strips[disp_buf] + 0x1D0), (void *)v18);

    AddPrims((P_TAG *)(((char *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 0x1FFC),
                  (P_TAG *)v10, (P_TAG *)v18);

    menu_wipe_tick = menu_wipe_tick + 1;
    return (0x200 / arg1 + 0x28) < menu_wipe_tick;
}

/* Sets up the four semi-transparent Gouraud triangles of each buffer in
   menu_arrows (the blinking arrows drawn by menu_draw_arrow). */
void menu_arrows_init(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        menu_arrows[i] = (POLY_G3 *)sys_heap_alloc(0x70);
        for (j = 0; j < 4; j++) {
            POLY_G3 *p = menu_arrows[i] + j;
            SetPolyG3(p);
            SetSemiTrans(p, 1);
        }
    }
}

/* Fills the Gouraud triangle i (28 bytes) of the current buffer's list at
   menu_arrows with a point at x offset by i and two at (x, y -/+ d), d from
   mat_sin of menu_tick; colours it by i and the sign of d and links
   it into the ordering table. */
void menu_draw_arrow(int i, int x, int y)
{
    POLY_G3 *p;
    int d;

    p = menu_arrows[disp_buf] + i;
    d = mat_sin((menu_tick & 0x1F) << 7) >> 11;

    if (i == 0) {
        p->x0 = x + 9, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    } else if (i == 1) {
        p->x0 = x - 9, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    } else if (i == 2) {
        p->x0 = x + 10, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    }

    if (i < 2) {
        if (d > 0) {
            p->r0 = 0x20, p->g0 = 0xFF, p->b0 = 0x20;
            p->r1 = 0x20, p->g1 = 0xFF, p->b1 = 0x20;
            p->r2 = 0, p->g2 = 0xFF, p->b2 = 0;
        } else {
            p->r0 = 0xA0, p->g0 = 0xFF, p->b0 = 0xA0;
            p->r1 = 0xA0, p->g1 = 0xFF, p->b1 = 0xA0;
            p->r2 = 0x80, p->g2 = 0xFF, p->b2 = 0x80;
        }

        addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 1, p);
    } else {
        if (d > 0) {
            p->r0 = 0x20, p->g0 = 0x80, p->b0 = 0x20;
            p->r1 = 0x20, p->g1 = 0x80, p->b1 = 0x20;
            p->r2 = 0, p->g2 = 0x80, p->b2 = 0;
        } else {
            p->r0 = 0, p->g0 = 0, p->b0 = 0;
            p->r1 = 0, p->g1 = 0, p->b1 = 0;
            p->r2 = 0, p->g2 = 0x10, p->b2 = 0;
        }

        addPrim(((u32 *)((DispSlot *)disp_cur_slot)->ot[disp_buf]) + 0, p);
    }
}

#ifdef REGION_JAPAN
/* Empties the caption glyph cache: the 256 character codes whose glyphs
   are in VRAM. */
void caption_glyphs_clear(void)
{
    int i;

    for (i = 0xFF; i >= 0; i--)
        caption_glyph_codes[i] = 0;
}

/* Loads into the caption glyph cache the glyphs of a string's two-byte
   characters (first byte 0x80 to 0x9F). An int function with no return
   value: retail keeps $v0 live to the end. */
int caption_glyphs_load(unsigned char *s)
{
    int c;

    while ((c = *s) != 0) {
        if (((c + 0x80) & 0xFF) < 0x20U) {
            c = (c << 8) | s[1];
            s++;
            caption_glyph_load(c);
        }
        s++;
    }
    FELL_OFF(0);
}

/* Loads the glyph of two-byte character c into the caption glyph cache,
   unless it is there already: the first free cell takes it, its Kanji ROM
   glyph outlined and copied to VRAM (4 x 16 at 0x2C0, 0x100 on, 16 cells a
   row). Nothing when all 256 are taken. An int function with no return
   value: retail keeps $v0 live to the end. */
int caption_glyph_load(int c)
{
    u8 buf[0x80];
    RECT rect;
    int i;
    int found = 0;

    for (i = 0; i < 0x100; i++) {
        if (c == caption_glyph_codes[i])
            RETURN_UNSET;
        if ((caption_glyph_codes[i] & 0xFFFF) == 0) {
            found = 1;
            break;
        }
    }
    if (found) {
        font_kanji_glyph16(buf, c);
        caption_glyph_codes[i] = c & 0xFFFF;
        caption_glyph_outline(buf);
        rect.x = (i & 0xF) * 4 + 0x2C0;
        rect.y = (i & 0xF0) + 0x100;
        rect.w = 4;
        rect.h = 16;
        LoadImage(&rect, (u_long *)buf);
        DrawSync(0);
    }
    FELL_OFF(0);
}

/* Outlines a 16 x 15 glyph of two pixels a byte (0x80 bytes, the last 8
   cleared): each blank pixel beside an inked one (7) becomes 0xF. */
void caption_glyph_outline(u8 *buf)
{
    int i;
    int x, y;

    for (i = 0x78; i < 0x80; i++)
        buf[i] = 0;
    for (y = 0; y < 15; y++) {
        for (x = 0; x < 8; buf++, x++) {
            if ((*buf & 0xF) == 7) {
                if ((*buf & 0xF0) == 0)
                    *buf |= 0xF0;
                if (x > 0 && (buf[-1] & 0xF0) == 0)
                    buf[-1] |= 0xF0;
                if (y > 0 && (buf[-8] & 0xF) == 0)
                    buf[-8] |= 0xF;
                if ((buf[8] & 0xF) == 0)
                    buf[8] |= 0xF;
            }
            if ((*buf & 0xF0) == 0x70) {
                if ((*buf & 0xF) == 0)
                    *buf |= 0xF;
                if (x > 0 && (buf[1] & 0xF) == 0)
                    buf[1] |= 0xF;
                if (y > 0 && (buf[-8] & 0xF0) == 0)
                    buf[-8] |= 0xF0;
                if ((buf[8] & 0xF0) == 0)
                    buf[8] |= 0xF0;
            }
        }
    }
}

/* Allocates the caption's glyph sprites, 80 textured quads per display
   buffer, and sets their code, colour and texture page. */
void caption_init_sprts(void)
{
    int i, j;
    POLY_FT4 *p;

    for (i = 0; i < 2; i++)
        caption_glyph_sprts[i] = (POLY_FT4 *)sys_heap_alloc(0xC80);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x50; j++) {
            p = caption_glyph_sprts[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x1B;
        }
    }
}

/* Queues the glyphs of string s from (x, y): 16 pixels a two-byte
   character, 8 a space; other one-byte characters are skipped. An int
   function with no return value: retail keeps $v0 live to the end. */
int caption_draw_str(unsigned char *s, int x, int y)
{
    int c;

    while ((c = *s) != 0) {
        if (((c + 0x80) & 0xFF) < 0x20U) {
            c = (c << 8) | s[1];
            s++;
            caption_draw_glyph(c, x, y);
            x += 16;
        } else if (c == ' ') {
            x += 8;
        }
        s++;
    }
    FELL_OFF(0);
}

/* Queues the glyph of two-byte character c at (x, y) as the next of the
   80 caption sprites, textured from its cell of the caption glyph cache. */
void caption_draw_glyph(int c, int x, int y)
{
    POLY_FT4 *p;
    int i;

    if (caption_glyph_count >= 0x50)
        return;
    p = caption_glyph_sprts[disp_buf] + caption_glyph_count;
    for (i = 0; i < 0x100; i++) {
        if (c == caption_glyph_codes[i]) {
            p->u0 = i << 4;
            p->v0 = i & ~0xF;
            p->u1 = i * 16 + 15;
            p->v1 = i & ~0xF;
            p->u2 = i << 4;
            p->v2 = (i & ~0xF) + 15;
            p->u3 = i * 16 + 15;
            p->v3 = (i & ~0xF) + 15;
            break;
        }
        if ((caption_glyph_codes[i] & 0xFFFF) == 0)
            return;
    }
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 15;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x1F;
    p->x3 = x + 15;
    p->y3 = y + 0x1F;
    p->clut = 0x791B;
    addPrim(OTP, p);
    caption_glyph_count++;
}

#endif

/* Points the menu's table globals at their data: the object names
   (menu_obj_names, "A-4", "F-4", ...), the aircraft order menu_ac_types
   (one of two by word 0x24 of game_state) and further per-type and
   per-mission tables. */
void menu_init_tables(void) {
    menu_obj_names = menu_obj_name_tbl;
    menu_target_names = menu_target_name_tbl;
    if (game_state->ac_set == 1) {
        menu_ac_types = menu_ac_order_1;
    } else {
        menu_ac_types = menu_ac_order_0;
    }
    acsel_stats = acsel_stat_tbl;
    debrief_type_points = debrief_points_tbl;
    menu_obj_values = menu_obj_value_tbl;
    debrief_mission_points = debrief_mission_points_tbl;
    msel_mission_rewards = menu_mission_reward_tbl;
    msel_mission_captions = msel_mission_caption_tbl;
    msel_choice_names = msel_choice_name_tbl;
    msel_mission_names = (char *)msel_mission_name_tbl;
    menu_bonus_ac_names = (char *)bonus_ac_name_tbl;
    rank_names = rank_name_tbl;
}

/* Selects the aircraft order menu_ac_types: the second table (with the
   types from 0x10 up) when a is 1, else types 0-15 in order. */
void menu_set_ac_types(int a) { menu_ac_types = (a == 1) ? menu_ac_order_1 : menu_ac_order_0; }

/* The 16-byte target-type list of mission a (0x60 marks an unused entry). */
char *menu_mission_targets(int a) { return menu_mission_target_tbl + a*16; }
