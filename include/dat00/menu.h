#ifndef DAT00_MENU_H
#define DAT00_MENU_H

/* What the menu screens share: fonts, titles, tiles, lines, pages, windows,
   captions, and the menu scene's camera and models. */

#include "structs.h"

char *menu_bonus_ac_names;
MenuBox *menu_boxes;
int menu_snd_queue;
char **menu_target_names;
int menu_page_step;
extern char *menu_text_sprts[];
char **mmdl_bonus_ac_models;
char **mmdl_badge_models;
unsigned char menu_mission;
char *menu_obj_values;
unsigned char *menu_targets;
int menu_tick;
int menu_proj_dist;
int menu_page_switching;
int menu_title;
int menu_font_prop;
int menu_wipe_tick;
int win_active;
int win_count;
int menu_text_count;
char **mmdl_models;
int caption_glyph_count;
int menu_proj_from;
int menu_proj_to;
char *menu_line_recs;
int menu_line_count;
// name?: (set to -1 by menu_select and brief_main as a menu screen starts; nothing reads it)
int D_800B8268;
int menu_page_switch_latch;
int menu_scene_time; /* likely: frames since the hangar or shop scene began */
extern LINE_F2 *menu_line_prims[];
char *menu_ac_types;
char **menu_obj_names;
int menu_font;
int menu_font_clut;
u8 *hgr_unpack_buf;
int menu_move_step; /* likely: step of the camera move or cover animation under way */
int menu_tile_count;
int menu_page;
int menu_screen_heap_mark;
int menu_print_reveal;
Win *win_recs;
/* FAKE(expr): window record i by byte arithmetic on the pointer; the uses
   left only match this way, not as &win_recs[i] */
#define EN(i) ((Win *)((i) * sizeof(Win) + (intptr_t)win_recs))
int menu_print_only;
int win_frame;
char menu_page_new; /* likely: 1 on the first frame of a menu page */
volatile int menu_load_done; /* set by the load callback menu_load_done_cb */
extern TILE *menu_tile_prims[];
int menu_ac_loaded;
extern CamSet menu_cam; /* the menus' camera moves */
extern CamView cam_view;
/* ALIAS: cam_view.at.vx under its own symbol; some of brief_main's and
   menu_select's accesses only match through it (brief_main declares the other
   words it alone names so) */
PART_NAME(int, cam_view_at, &cam_view.at.vx);

#ifdef REGION_FRA_GER
/* France and Germany only, named after their addresses in the French release
   (config/ger/regionmap.txt). */
extern char *caption_sprts[]; /* the caption printer's (func_800825B0) sprites (per display buffer) */
int caption_count; /* and its count of sprites queued */
#endif

#endif /* DAT00_MENU_H */
