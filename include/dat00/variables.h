#ifndef DAT00_VARIABLES_H
#define DAT00_VARIABLES_H

/* Globals of the game program (ACE2.DAT entry 0), by address. See docs/dat00.md
   for how they are declared. */

#include "structs.h"

extern char *keycfg_action_captions[24]; /* the button actions in the release's language (Japanese in USA and Europe), the caption per action */
int opt_screen;
char *menu_bonus_ac_names;
MenuBox *menu_boxes;
unsigned char msel_choice_count;
unsigned char msel_choice;
char *rank_names;
int gamecfg_cursor;
int menu_snd_queue;
int rec_log_stage;
int msel_state;
extern POLY_G3 *opt_stick_fan_green[];
int msel_cam_mode;
extern POLY_G3 *opt_stick_fan_red[];
char **menu_target_names;
extern char *opt_bg_quads[];
int menu_page_step;
int acsel_takeoff_tick;
extern char *menu_text_sprts[];
char *brief_data;
char **mmdl_bonus_ac_models;
char **mmdl_badge_models;
unsigned char menu_mission;
char *menu_obj_values;
unsigned char *menu_targets;
int menu_tick;
char *msel_choice_data[2];
int menu_proj_dist;
int menu_page_switching;
int menu_title;
int menu_font_prop;
int menu_wipe_tick;
int win_active;
extern POLY_G4 *opt_color_bars[];
int win_count;
char **keycfg_pad1_models;
char **keycfg_pad2_models;
int menu_text_count;
char **mmdl_models;
int caption_glyph_count;
// name?: menu_x? (set to 0x50, or 0x10 by opt_menu_update, by the title and options screens; nothing reads it)
short D_800B8178;
// name?: menu_w? (set to 0x140 or 0x160 by the title and options screens beside D_800B8178; nothing reads it)
short D_800B8180;
int menu_proj_from;
int menu_proj_to;
unsigned char **title_story_models;
int ** volatile title_shapes;
char *menu_line_recs;
int menu_line_count;
int rec_kind; /* likely: which record the records screens show (rec_open's argument) */
short *debrief_type_points;
char **keycfg_pad4_models;
// name?: (set to -1 by menu_select and 70DCC as a menu screen starts; nothing reads it)
int D_800B8268;
int menu_page_switch_latch;
char title_screen_new;
char *msel_mission_names;
int menu_scene_time; /* likely: frames since the hangar or shop scene began */
char *msel_mission_rewards;
char title_wipe;
char **keycfg_pad3_models;
char title_cursor;
extern LINE_F2 *menu_line_prims[];
char *menu_ac_types;
char **menu_obj_names;
RECT title_wipe_rect;
int menu_font;
int menu_font_clut;
u8 *hgr_unpack_buf;
int menu_move_step; /* likely: step of the camera move or cover animation under way */
unsigned char msel_choice_missions[4]; /* the offered missions; size: to the next name */
/* ALIAS: msel_choice_missions indexed by a variable; under this name the assembler
   front end does not take the indexed access of a small common for a $gp one
   and put a nop before it */
PART_ASM_NAME(unsigned char, msel_choice_missions_v, "msel_choice_missions+0", msel_choice_missions);
int menu_tile_count;
char **msel_choice_names;
char **msel_mission_captions;
void *msel_map_data;
int menu_page;
unsigned char msel_branch;
int menu_screen_heap_mark;
unsigned char msel_tab;
char title_screen;
char msel_option_cursor; /* likely: the option the cursor is on, below msel_option_count */
int menu_print_reveal;
int opt_screen_new;
short *debrief_mission_points;
Win *win_recs;
/* FAKE(expr): window record i by byte arithmetic on the pointer; the uses
   left only match this way, not as &win_recs[i] */
#define EN(i) ((Win *)((i) * 0x2C + (intptr_t)win_recs))
int menu_print_only;
extern POLY_FT4 *title_label_prims[];
extern POLY_F3 *opt_arrow_tris[];
int win_frame;
int title_idle_timer;
int opt_cursor;
char title_wipe_count;
char menu_page_new; /* likely: 1 on the first frame of a menu page */
volatile int menu_load_done; /* set by the load callback menu_load_done_cb */
int brief_mode_new; /* likely: 1 on the first frame of a briefing mode */
int msel_tab_new; /* likely: 1 on the first frame of a mission-select tab */
extern TILE *menu_tile_prims[];
int acsel_load_delay;
int menu_ac_loaded;
extern unsigned char shop_offered[];
extern CamSet menu_cam; /* the menus' camera moves */
extern unsigned char acsel_types[];
extern char title_wipe_area[];
extern CamView cam_view;
/* ALIAS: cam_view.at.vx under its own symbol; some of 70DCC's and
   menu_select's accesses only match through it (70DCC declares the other
   words it alone names so) */
PART_NAME(int, cam_view_at, &cam_view.at.vx);

#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
/* France, Germany and Japan only, named after their addresses in the French
   release (config/ger/regionmap.txt; Japan's own-symbols sections give the
   ones its C uses). */
#ifdef REGION_JAPAN
extern char *keycfg_captions[17]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
#else
extern char *keycfg_captions[18]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing, the default yaw */
#endif
extern char *keycfg_calib_captions[9]; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
extern char *msel_captions[6];
#ifdef REGION_FRA_GER
extern char *caption_sprts[]; /* the caption printer's (func_800825B0) sprites (per display buffer) */
int caption_count; /* and its count of sprites queued */
#endif
#endif

#endif /* DAT00_VARIABLES_H */
