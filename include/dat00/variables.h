#ifndef DAT00_VARIABLES_H
#define DAT00_VARIABLES_H

/* Globals of the game program (ACE2.DAT entry 0), by address. See docs/dat00.md
   for how they are declared. */

#include "structs.h"

extern short D_1F800080[];
extern int D_80010060[];
extern int D_80016800[];
extern int D_800A9524[];
extern u32 sky_high_colors[8][4];
extern int mission_flags_tbl[];
#ifdef REGION_EUR
#endif
extern int CD_cbsync;
extern int CD_cbready;
extern int CD_debug;
/* Written as a word, read a byte at a time. */
extern WordByte CD_status;
extern int CD_nopen;
extern unsigned char CD_pos;
extern unsigned char CD_mode;
extern unsigned char CD_com;
extern char *CD_comstr[];
extern char *CD_intstr[];
extern void (**intr_callbacks_ptr)(void);
extern int _spu_keystat;
extern unsigned short D_800B679A[];
extern volatile unsigned short *_spu_RXX;
extern GameState *game_state;
extern char *keycfg_action_captions[24]; /* the button actions in the release's language (Japanese in USA and Europe), the caption per action */
int replay_rec_total;
int opt_screen;
char *flt_fade_tpages;
int D_800B7C70;
int sys_work_vblanks;
int *plr_muzzle_flash;
int map_high;
char *menu_bonus_ac_names;
MenuBox *menu_boxes;
extern char *prim_ft3_buf[];
extern char *prim_gt3_buf[];
extern char *prim_ft4_buf[];
unsigned char msel_choice_count;
extern char *prim_gt4_buf[];
unsigned char msel_choice;
int flt_stage_model_y_ofs;
int sys_mode;
int demo_loops;
char *rank_names;
int D_800B7D38;
int D_800B7D3C;
int gamecfg_cursor;
int menu_snd_queue;
int D_800B7D70;
/* KEY CONFIG: bit 0 MODE, bits 1-2 axis inversions, bit 3 TYPE 4 (pad_type 5). */
int pad_mode_flags;
int pad_pressed;
int plr_debug_cell;
int cam_circle_angle;
int rec_log_stage;
int plr_stage;
int plr_debug_ground_y;
int plr_stage_time;
int msel_state;
char *map_objs;
extern POLY_G3 *D_800B7E00[];
int disp_buf;
int plr_land_flags;
int *D_800B7E40;
int msel_cam_mode;
extern POLY_G3 *D_800B7E50[];
int demo_replay_view;
int disp_interlace;
char *menu_target_names;
PlrAcSpec *plr_ac_specs;
int replay_capacity;
int D_800B7E7C;
char *evt_table;
extern char *opt_bg_quads[];
int flt_phase_before_replay;
int replay_recording;
int mnv_nodes;
int menu_page_step;
u8 *disp_slots;
u32 *dbg_win_list;
char *flt_map_obj_kinds;
int D_800B7ED4;
int acsel_takeoff_tick;
int map_high_prev;
extern char *menu_text_sprts[];
int dbg_cursor_x;
int brief_data;
int dbg_cursor_y;
int ai_script_nodes;
int snd_se_volume;
int pad_axis_mask;
P_TAG *hud_ot;
/* One 0x58-byte targeting record per actor (index at actor + 0x8C). */
TgtRecord *tgt_records;
int sys_heap_used;
int dbg_menu_count;
int *D_800B7F3C;
POLY_F4 *flt_fade_quads;
int hud_blend_mode;
Rec24 *replay_fx_events;
unsigned char *flt_mission_info;
int *mmdl_bonus_ac_models;
int demo_replay_frame;
int sys_next_mode;
int *mmdl_badge_models;
int frame_counter;
unsigned char menu_mission;
int pad_held;
char *menu_obj_values;
int replay_start;
int cam_mode_saved;
int sys_draw_ctx;
int D_800B8008;
int D_800B8010;
unsigned char *menu_targets;
int menu_tick;
int *plr_accel_tab;
PS *plr_actor;
int D_800B8040[2];
int tgt_player_tailing_key;
u8 *sky_rain;
int disp_h;
int hud_msg_table;
int D_800B8068;
int menu_page_switching;
HudData *hud_data;
int pad_raw_pressed;
int D_800B807C;
int menu_title;
int D_800B8088;
char *D_800B808C;
int D_800B809C;
unsigned flt_placement_count;
int cam_target;
int *plr_drift_tab;
int menu_font_prop;
int disp_w;
int menu_wipe_tick;
int win_active;
int D_800B80F4;
extern POLY_G4 *D_800B80F8[];
int win_count;
extern int D_800B8104;
char *font_states;
Ent24 *font_table;
int map_scroll_x;
int map_scroll_z;
int fx_debris_count;
AiAcSpec *D_800B8138;
int *D_800B8140;
int *D_800B8144;
int *D_800B8150;
int menu_text_count;
int font_state_count;
int *D_800B8164;
int D_800B8170;
int D_800B8174;
short D_800B8178;
char *D_800B817C;
short D_800B8180;
int sys_heap_mark;
int D_800B819C;
int D_800B81A0;
int *D_800B81A4;
int D_800B81AC;
int * volatile title_shapes;
int D_800B81C0;
int menu_line_recs;
int pad_repeat;
unsigned short D_800B81F0;
int menu_line_count;
int snd_cd_volume;
int D_800B8204;
int D_800B8208;
/* 2 intro, 1 flying, 4 accomplished, 8 shot down, 0x10 failed, also 0x40 and 0x100. */
int flt_phase;
char *D_800B8214;
int hud_flags;
int font_kanji_cache;
int scratch_save_buf;
short *D_800B822C;
int flt_phase_time;
int *D_800B8254;
int D_800B8258;
int *D_800B8260;
int D_800B8264;
int D_800B8268;
int tgt_player_tailing_next;
char *D_800B8270;
int pad_raw;
int D_800B827C;
char title_screen_new;
int tgt_attacker_max;
char *D_800B8288;
short **map_models;
int D_800B82A0;
int demo_replay_view_prev;
int D_800B82B8;
int D_800B82C0;
int D_800B82C4;
int cam_kill_time;
char *D_800B82CC;
int D_800B82D0;
int D_800B82D4;
char *D_800B82D8;
int D_800B82DC;
int D_800B82E4;
int D_800B82E8;
int D_800B82F0;
int D_800B82F4;
char title_wipe;
int D_800B833C;
int *D_800B8340;
int demo_text_count;
int D_800B8348;
int D_800B835C;
int D_800B8360;
char title_cursor;
extern LINE_F2 *menu_line_prims[];
char *menu_ac_types;
char *menu_obj_names;
RECT title_wipe_rect;
int D_800B8398;
int D_800B839C;
int menu_font;
int menu_font_clut;
int sys_prev_mode;
int D_800B83B4;
u8 *D_800B83D0;
int pad_type;
int D_800B83E4;
int menu_tile_count;
char *D_800B8404;
char *D_800B8410;
int sys_frame_vblanks;
char *prim_f3_next;
char *prim_f4_next;
int dbg_info_format;
int map_obj_count;
int cam_circle_height;
void *D_800B8478;
Glyph *hud_msg_glyphs;
int dbg_info_page;
int menu_page;
char *wpn_bullets;
unsigned char msel_branch;
int tgt_flyby_obj;
int sys_mode_done;
int pad_raw_repeat;
int *plr_brake_tab;
int D_800B84CC;
int D_800B84D4;
unsigned char *map_cells;
int dbg_win_hit_part;
int D_800B84E0;
int pad_repeat_timer;
unsigned char msel_tab;
char title_screen;
int sys_draw_rcnt;
char D_800B8521;
int dbg_win_count;
char *D_800B8540;
int dbg_win_hover;
int menu_print_reveal;
int D_800B854C;
int D_800B8550;
int snd_mono;
short *D_800B8560;
u32 fx_debris;
int *D_800B8568;
extern char *prim_f3_buf[];
extern int D_800B8580;
extern char *prim_f4_buf[];
int D_800B8590;
Win *win_recs;
/* FAKE(expr): window record i by byte arithmetic on the pointer; the uses
   left only match this way, not as &win_recs[i] */
#define EN(i) ((Win *)((i) * 0x2C + (int)win_recs))
int sys_draw_vblanks;
int menu_print_only;
int D_800B85A8;
int D_800B85AC;
int D_800B85B0;
extern char *title_label_prims[];
char *fx_sprites;
extern POLY_F3 *D_800B85D8[];
int win_frame;
int title_idle_timer;
extern char pad_ids[];
int dbg_cursor_buttons;
int opt_cursor;
int *D_800B85F8;
/* KEY CONFIG: bit 0 YAW TYPE, bit 1 RESPONSE QUICK, bit 2 SLOW, bit 3 VIBRATION OFF. */
int pad_opt_flags;
char title_wipe_count;
char D_800B8620;
int D_800B8624;
SaveSlot *save_slot_rec;
volatile int menu_load_done; /* set by the load callback menu_load_done_cb */
int D_800B864C;
int D_800B865C;
SaveSys *save_sys_rec;
int D_800B8674;
extern TILE *menu_tile_prims[];
int D_800B8688;
int cam_mode;
int D_800B8690;
int D_800B8694;
int flt_options;
/* Primitive cursor. An array of one: declared as a scalar, its update in
   map_draw_quad_fan is scheduled after the stores through the primitive. */
POLY_FT3 *prim_ft3_next[1];
int D_800B86A4;
unsigned char *D_800B86A8;
char *prim_gt3_next;
char *prim_ft4_next;
unsigned char *D_800B86B4;
char *prim_gt4_next;
int sky_rain_count;
int D_800B86DC;
int tgt_player_tailing;
int D_800B86E8;
int cam_circle_radius;
int D_800B86F8;
int D_800B86FC;
int hud_alert_mask;
char *hud_banner_strings;
short D_800B8720;
int dbg_cursor_rel_y;
short D_800B8728;
int D_800B8730;
int *D_800B8738;
unsigned char **map_high_models;
int hud_msg_strings;
int D_800B874C;
int D_800B8754;
int *plr_shadow;
char *wpn_missiles;
int D_800B8770;
int sys_work_rcnt;
extern unsigned char shop_offered[];
extern char *D_800BC0F0[];
extern u32 *D_800BC0F4[];
extern u32 *D_800BC0F8[];
extern int *D_800BC0FC[];
extern int D_800BC104[];
extern int D_800BC108[];
extern u32 *D_800BC10C[];
extern u32 *D_800BC110[];
extern HudBlock *D_800BC114[];
extern HudBlock *D_800BC124[];
extern CamObj cam_obj;
/* ALIAS: cam_obj as an array of words, for the accesses that only match that way */
extern int cam_obj_w[] __asm__("cam_obj");
/* ALIAS: fields of cam_obj under their own symbols (m.pos.vy, m.pos.vz,
   m.rot, m.vel.vx, m.path.pitch), for the accesses that only match that way */
extern int D_800BC140[];
extern int D_800BC174[];

extern char D_800BC250[];
extern char D_800BC260[];
extern char D_800BC268[];
extern char D_800BC278[];
extern u16 pad_cfg_analog[];
extern V16 D_800BC5A8;
extern int D_800BC5B8[];
extern int D_800BC5BC;
extern int D_800BC5C0;
extern V16 D_800BC5CC;
extern int D_800BC5DC[];
extern int D_800BC5E0[];
extern int D_800BC5E4[];
extern u16 pad_cfg_joystick[];
extern char D_800BC6F0[];
extern short pad_buttons[8];
extern int tgt_near_cand_keys[];
extern unsigned char D_800BC780[];
extern int *D_800BC790[];
extern int *D_800BC798[];
extern int D_800BC8BC[];
extern int D_800BC8C0[];
extern int D_800BC8C4[];
extern int D_800BC8C8[];
extern int D_800BC8CC[];
extern int D_800BC8D0[];
extern int tgt_tail_cand_keys[];
extern int pad_axes[];
extern int pad_axis_pitch;
extern int pad_axis_roll;
extern int pad_axis_yaw[];
extern short pad_analog[8][4];
extern short gte_light_matrix[];
extern int tgt_near_cands[];
extern char title_wipe_area[];
extern short gte_color_matrix[];
extern int tgt_tail_cands[];
extern int hud_alert_counts[];
extern int D_800BD12C[];
extern int D_800BD13C[];
extern CamView cam_view;
/* ALIAS: fields of cam_view under their own symbols; some of 70DCC's and
   menu_select's accesses only match through these */
extern int cam_view_at[];

extern u16 pad_cfg_negcon[];
extern u16 pad_cfg_digital[];
extern Ent8 hud_msg_queue_id[];
extern int D_800BEBB8;
extern int D_800BEBBC;
extern int D_800BEBC0;
extern int D_800BEBC4;
extern char sys_heap[];
extern DemoText *demo_texts[];
extern int tgt_player_attackers[];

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
