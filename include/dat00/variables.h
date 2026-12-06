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
extern unsigned char map_high_cells[];
#ifdef REGION_EUR
extern int D_800AF698[]; /* Europe only: a caption per aircraft type */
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
extern unsigned short _spu_voice_centerNote[];
extern unsigned short D_800B679A[];
extern volatile unsigned short *_spu_RXX;
extern GameState *game_state;
extern int keycfg_action_names[26]; /* the button actions' names; 24 and 25 replace ROLL_L and ROLL_R where yaw is on the roll axis */
extern int gamecfg_labels[9];
extern char *keycfg_action_captions[24]; /* the button actions in the release's language (Japanese in USA and Europe), the caption per action */
extern unsigned char keycfg_axes_saved[];
int replay_rec_total;
int opt_screen;
char *flt_fade_tpages;
extern POLY_FT4 *title_tile_prims[];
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
extern POLY_FT4 *sky_body_quads[];
int demo_loops;
char *rank_names;
int sys_vsync_mode;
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
extern int menu_title_mode[];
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
int disp_ofs_on;
char *evt_table;
extern char *opt_bg_quads[];
extern int menu_text_modes[];
int flt_phase_before_replay;
int replay_recording;
int mnv_nodes;
int menu_page_step;
u8 *disp_slots;
u32 *dbg_win_list;
char *flt_map_obj_kinds;
int D_800B7ED4;
int acsel_takeoff_tick;
extern u8 *title_pic_prims[];
int map_high_prev;
extern char *menu_text_sprts[];
int dbg_cursor_x;
int brief_data;
int dbg_cursor_y;
int ai_script_nodes;
extern char *D_800B7F14;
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
int disp_cur_slot; /* the disp_slots entry being drawn into; its ordering tables are at 0x178 */
int D_800B8010;
unsigned char *menu_targets;
int menu_tick;
int *plr_accel_tab;
PS *plr_actor;
int msel_choice_data[2];
int tgt_player_tailing_key;
u8 *sky_rain;
int disp_h;
int hud_msg_table;
int menu_proj_dist;
int menu_page_switching;
HudData *hud_data;
int pad_raw_pressed;
int hud_color;
int menu_title;
int D_800B8088;
char *obj_model_lods;
int D_800B809C;
unsigned flt_placement_count;
int cam_target;
int *plr_drift_tab;
int menu_font_prop;
int disp_w;
int menu_wipe_tick;
int win_active;
int replay_fx_per_frame;
extern POLY_G4 *D_800B80F8[];
int win_count;
extern int D_800B8104;
char *font_states;
Ent24 *font_table;
int map_scroll_x;
int map_scroll_z;
int fx_debris_count;
extern POLY_FT4 *title_strip_prims[];
AiAcSpec *ai_ac_specs;
int *D_800B8140;
int *keycfg_pad1_models;
int *keycfg_pad2_models;
int menu_text_count;
int font_state_count;
int *mmdl_models;
int caption_glyph_count;
int D_800B8174;
short D_800B8178;
char *death_specs; /* likely: the mission's death records, whose bytes pick the stages of a death */
short D_800B8180;
int sys_heap_mark;
int menu_proj_from;
int menu_proj_to;
int *D_800B81A4;
int D_800B81AC;
int * volatile title_shapes;
int D_800B81C0;
int menu_line_recs;
int pad_repeat;
unsigned short hud_clut;
int menu_line_count;
int snd_cd_volume;
int rec_kind; /* likely: which record the records screens show (rec_open's argument) */
int ai_pilot_specs; /* likely: 28-byte records by an aircraft's weapon field: attack time and the evasion sequences */
/* 2 intro, 1 flying, 4 accomplished, 8 shot down, 0x10 failed, also 0x40 and 0x100. */
int flt_phase;
char *ai_surface_specs; /* likely: 36-byte records by a surface actor's weapon field: firing limits and weapon type */
int hud_flags;
int font_kanji_cache;
int scratch_save_buf;
short *debrief_type_points;
int flt_phase_time;
extern TILE *brief_blip_tiles[];
int *keycfg_pad4_models;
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
char *msel_mission_names;
short **map_models;
extern POLY_FT4 *rec_sorties_icons[];
int menu_scene_time; /* likely: frames since the hangar or shop scene began */
int demo_replay_view_prev;
int D_800B82B8;
int D_800B82C0;
int D_800B82C4;
int cam_kill_time;
char *msel_mission_rewards;
int D_800B82D0;
int sys_vblank_count; /* vertical blanks since the last frame (sys_vsync_cb counts, each frame clears) */
char *obj_actors;
int D_800B82DC;
int D_800B82E4;
int D_800B82E8;
int D_800B82F0;
int D_800B82F4;
char title_wipe;
extern POLY_F4 *rec_sorties_bars[];
extern unsigned char *menu_wipe_strips[];
int disp_ofs_x;
int *keycfg_pad3_models;
int demo_text_count;
int disp_ofs_y;
int replay_frames;
int sys_frame_ticks; /* vertical blanks the last frame took */
char title_cursor;
extern LINE_F2 *menu_line_prims[];
char *menu_ac_types;
char *menu_obj_names;
RECT title_wipe_rect;
int flt_level; /* game_state->level, kept within 0..2 */
int flt_ending; /* likely: set when the flight is to end; flt_check_end tests it */
int menu_font;
int menu_font_clut;
int sys_prev_mode;
int flt_mission_flags; /* mission_flags_tbl[flt_mission] */
u8 *hgr_unpack_buf;
int pad_type;
int menu_move_step; /* likely: step of the camera move or cover animation under way */
int menu_tile_count;
extern POLY_FT4 *menu_button_quads[];
char *msel_choice_names;
char *msel_mission_captions;
extern unsigned char *menu_wipe_bars[];
int sys_frame_vblanks;
extern int debrief_ace_ac[];
char *prim_f3_next;
char *prim_f4_next;
int dbg_info_format;
extern POLY_F4 *gamecfg_bar_quads[];
int map_obj_count;
int cam_circle_height;
void *msel_map_data;
Glyph *hud_msg_glyphs;
int dbg_info_page;
int menu_page;
char *wpn_bullets;
extern int menu_entry_mission[];
unsigned char msel_branch;
int tgt_flyby_obj;
int sys_mode_done;
int pad_raw_repeat;
int *plr_brake_tab;
int menu_screen_heap_mark;
int sys_paused; /* 1 while the flight is paused (flt_frame toggles it) */
unsigned char *map_cells;
int dbg_win_hit_part;
int sys_frame_count; /* frames stepped since the mode began; stands still while paused */
int pad_repeat_timer;
extern POLY_F4 *rank_gauge_polys[];
unsigned char msel_tab;
char title_screen;
int sys_draw_rcnt;
char msel_option_cursor; /* likely: the option the cursor is on, below msel_option_count */
int dbg_win_count;
extern int title_line_prims[];
char *replay_fx_buf;
int dbg_win_hover;
int menu_print_reveal;
int opt_screen_new;
int D_800B8550;
int snd_mono;
short *debrief_mission_points;
u32 fx_debris;
int *hud_map_center;
extern char *prim_f3_buf[];
extern int D_800B8580;
extern char *prim_f4_buf[];
int tgt_detect_range; /* likely: the distance past which an actor with flag 0x20 is not shown or targeted; set by level */
Win *win_recs;
/* FAKE(expr): window record i by byte arithmetic on the pointer; the uses
   left only match this way, not as &win_recs[i] */
#define EN(i) ((Win *)((i) * 0x2C + (int)win_recs))
int sys_draw_vblanks;
int menu_print_only;
int sys_prim_ofs; /* likely: bytes used of the draw context's primitive buffer */
int replay_fx_count;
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
extern POLY_G3 *menu_arrows[];
char title_wipe_count;
char menu_page_new; /* likely: 1 on the first frame of a menu page */
int D_800B8624;
extern POLY_FT4 *D_800B8630[];
SaveSlot *save_slot_rec;
extern POLY_FT4 *msel_marker_quads[];
volatile int menu_load_done; /* set by the load callback menu_load_done_cb */
int brief_mode_new; /* likely: 1 on the first frame of a briefing mode */
int msel_tab_new; /* likely: 1 on the first frame of a mission-select tab */
extern int brief_sprite_modes[];
SaveSys *save_sys_rec;
int D_800B8674;
extern TILE *menu_tile_prims[];
int D_800B8688;
int cam_mode;
int flt_mission; /* the mission number, byte 3 of the mission's data */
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
extern char brief_path_dir[];
extern short brief_path_dir_y[];
extern short brief_path_dir_z[];
int sky_rain_count;
int D_800B86DC;
int tgt_player_tailing;
int menu_ac_loaded;
int cam_circle_radius;
int obj_model_lod_count;
int D_800B86FC;
int hud_alert_mask;
char *hud_banner_strings;
short hud_center_x;
int dbg_cursor_rel_y;
short hud_center_y;
int D_800B8730;
int *D_800B8738;
unsigned char **map_high_models;
int hud_msg_strings;
int D_800B874C;
int hud_map_angle;
int *plr_shadow;
char *wpn_missiles;
int sys_frame_total; /* likely: frames drawn since sys_reset_state, paused or not */
int sys_work_rcnt;
extern int D_800BBEC0;
extern int debrief_rows[];
extern int *viewer_models[];
extern RecSortie rec_sorties_list[];
extern unsigned char shop_offered[];
extern int D_800BC0D0[];
extern int D_800BC0D4[];
extern int D_800BC0D8[];
extern int D_800BC0DC[];
extern int D_800BC0E0[];
extern int D_800BC0E4[];
extern int D_800BC0E8[];
extern int D_800BC0EC[];
extern char *sys_parts[]; /* the loaded packs' parts, filled by sys_load_pack; sys_parts_N is entry N */
extern u32 *sys_parts_1[];
extern u32 *sys_parts_2[];
extern int *sys_parts_3[];
extern Reloc *sys_parts_4[];
extern int sys_parts_5[];
extern int sys_parts_6[];
extern u32 *sys_parts_7[];
extern u32 *sys_parts_8[];
extern HudBlock *sys_parts_9[];
extern u32 *sys_parts_10[];
extern u32 *sys_parts_11[];
extern int sys_parts_12[];
extern HudBlock *sys_parts_13[];
extern CamObj cam_obj;
/* ALIAS: cam_obj as an array of words, for the accesses that only match that way */
extern int cam_obj_w[] __asm__("cam_obj");
/* ALIAS: fields of cam_obj under their own symbols (m.pos.vy, m.pos.vz,
   m.rot, m.vel.vx, m.path.pitch), for the accesses that only match that way */
extern int cam_obj_pos_y[];
extern int cam_obj_pos_z[];
extern int cam_obj_rot[];
extern int cam_obj_rot_yaw[];
extern int cam_obj_rot_roll[];
extern int cam_obj_vel_x[];
extern int cam_obj_path_pitch[];
extern short pad_buttons_new[8];
extern int acsel_gauge_w[];
extern int D_800BC248[];
extern char sys_draw_ctxs[];
extern unsigned short sys_draw_ctx0_scr_x[];
extern unsigned short sys_draw_ctx0_scr_y[];
extern char sys_draw_ctx0_isinter[];
extern char sys_draw_ctxs_1[];
extern unsigned short sys_draw_ctx1_scr_x[];
extern unsigned short sys_draw_ctx1_scr_y[];
extern char sys_draw_ctx1_isinter[];
extern short brief_intro_path[];
extern Dev2A0 snd_common_attr;
extern short snd_common_mvol[];
extern DIRENTRY card_dir[];
extern u16 pad_cfg_analog[];
extern u16 pad_cfg_analog_6[];
extern unsigned char D_800BC560[];
extern u8 D_800BC564[];
extern char D_800BC578[];
extern CamSet menu_cam; /* the menus' camera moves; the menu_cam_ names are its fields */
extern int menu_cam_dist[];
extern V16 menu_cam_eye_from;
extern int menu_cam_eye_from_y;
extern int menu_cam_eye_from_z;
extern int menu_cam_eye_to[];
extern int menu_cam_eye_to_y;
extern int menu_cam_eye_to_z;
extern int menu_cam_eye_count[];
extern V16 menu_cam_at_from;
extern int menu_cam_at_from_y;
extern int menu_cam_at_from_z[];
extern int menu_cam_at_to[];
extern int menu_cam_at_to_y[];
extern int menu_cam_at_to_z[];
extern int menu_cam_at_count[];
extern unsigned char snd_voice_of[];
extern unsigned char snd_voice_of_last[];
extern u16 pad_cfg_joystick[];
extern u16 pad_cfg_joystick_6[];
extern u16 D_800BC730[];
extern char disp_ofs_env[];
extern unsigned char D_800BC748[];
extern u8 D_800BC74A[];
extern u8 D_800BC74C[];
extern short pad_buttons[8];
extern int tgt_near_cand_keys[];
extern unsigned char acsel_types[];
extern int *obj_table[]; /* the 64 actors; entry 0 is the player's record */
extern int *obj_table_2[];
extern int D_800BC890[];
extern int D_800BC894[];
extern int D_800BC898[];
extern int D_800BC89C[];
extern int D_800BC8A0[];
extern int D_800BC8A4[];
extern int D_800BC8A8[];
extern int D_800BC8AC[];
extern int D_800BC8B0[];
extern int D_800BC8B4[];
extern int D_800BC8B8[];
extern int D_800BC8BC[];
extern int D_800BC8C0[];
extern int evt_radio_msg_id[];
extern int evt_radio_msg_count[];
extern int evt_radio_cue[];
extern int evt_radio_cue_last[];
extern volatile unsigned short D_800BC8D8[];
extern int tgt_tail_cand_keys[];
extern unsigned char loadscr_bufs[];
extern unsigned short D_800BC964[];
extern unsigned short D_800BC966[];
extern unsigned short D_800BCB8C[];
extern unsigned short D_800BCB8E[];
extern int debrief_slot_credit[];
extern Rgb4 brief_terrain_colors[];
extern int pad_axes[];
extern int pad_axis_pitch;
extern int pad_axis_roll;
extern int pad_axis_yaw[];
extern char *msel_grid_rows[];
extern short pad_analog[8][4];
extern unsigned short pad_analog_1[];
extern unsigned short pad_analog_2[];
extern unsigned short pad_analog_3[];
extern short gte_light_matrix[];
extern int tgt_near_cands[];
extern char title_wipe_area[];
extern short gte_color_matrix[];
extern short gte_color_matrix_1[];
extern short gte_color_matrix_2[];
extern short gte_color_matrix_4[];
extern short gte_color_matrix_5[];
extern int tgt_tail_cands[];
extern int brief_trail_last_x[];
extern int brief_trail_last_y[];
extern int brief_trail_last_z[];
extern char D_800BCEE8[];
extern unsigned short D_800BCF38[];
extern unsigned short D_800BCF40[];
extern int hud_alert_counts[];
extern int hud_alert_counts_1[];
extern int hud_alert_counts_2[];
extern int hud_alert_counts_3[];
extern int hud_alert_counts_4[];
extern int hud_alert_counts_5[];
extern int hud_alert_counts_6[];
extern int hud_alert_counts_7[];
extern int hud_alert_counts_8[];
extern int hud_alert_counts_9[];
extern int hud_alert_counts_10[];
extern int hud_alert_counts_11[];
extern int hud_alert_counts_13[];
extern int hud_alert_counts_14[];
extern int hud_alert_counts_15[];
extern int hud_alert_counts_16[];
extern int hud_alert_counts_17[];
extern int hud_alert_counts_18[];
extern int hud_alert_counts_19[];
extern unsigned char loadscr_pos[];
extern CamView cam_view;
/* ALIAS: fields of cam_view under their own symbols; some of 70DCC's and
   menu_select's accesses only match through these */
extern int cam_view_eye[];
extern int cam_view_eye_y[];
extern int cam_view_eye_z[];
extern int cam_view_at[];
extern int cam_view_at_y[];
extern int cam_view_at_z[];
extern int cam_view_roll[];
extern char title_story_text_modes[];
extern u16 pad_cfg_negcon[];
extern u16 pad_cfg_negcon_2[];
extern u16 pad_cfg_negcon_6[];
extern unsigned char D_800BD278[];
extern u8 D_800BD27C[];
extern int debrief_kills[];
extern int D_800BD2A0[];
extern int D_800BD2CC[];
extern u16 pad_cfg_digital[];
extern u16 pad_cfg_digital_6[];
extern int debrief_row_credit[];
extern volatile GpuQueue D_800BD380[];
extern int debrief_terms[];
extern int D_800BD348[];
extern Ent8 hud_msg_queue_id[];
extern Ent8 hud_msg_queue_at[];
extern char menu_text_static_modes[];
extern int land_rect_x0;
extern int land_rect_z0;
extern int land_rect_x1;
extern int land_rect_z1;
extern char menu_text_static_sprts[];
extern CamSet acsel_saved_cams;
extern int rec_log_values[12];
extern int rec_log_values_2[];
extern int rec_log_values_9[];
extern int rec_log_values_10[];
extern int rec_log_values_11[];
extern S4 snd_voices[];
extern unsigned char snd_voices_timer[];
extern unsigned char snd_voices_busy[];
extern int D_800BF644[];
extern char sys_heap[];
extern DemoText *demo_texts[];
extern int tgt_player_attackers[];
extern struct LineF2Raw {
    unsigned long tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0;
    short y0;
    short x1;
    short y1;
};
extern struct S60 {
    int data[15];
};
extern struct SprtTagW {
    u32 tag;
    u32 rgb_code;
    short x0;
    short y0;
    u8 u0;
    u8 v0;
    short clut;
    short w;
    short h;
};
extern struct S4 { char b[4]; };

#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
/* France, Germany and Japan only, named after their addresses in the French
   release (config/ger/regionmap.txt; Japan's own-symbols sections give the
   ones its C uses). */
extern char *D_800AF7FC[8]; /* captions of the new-game choices, the levels and the aircraft sets (title_game_update) */
extern char *D_800AF81C[7]; /* captions of the save prompt (title_save_prompt) and of the free mission choice */
extern char *D_800AF8B0[]; /* captions of the prologue */
extern char *D_800AF8F0[]; /* and of the ending */
#ifdef REGION_JAPAN
extern char *keycfg_captions[17]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
#else
extern char *keycfg_captions[18]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing, the default yaw */
#endif
extern char *keycfg_calib_captions[9]; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
extern char *D_800B0E54[]; /* captions of the save statuses (save_status_msgs) */
extern char *msel_captions[6];
#ifdef REGION_FRA_GER
extern int caption_modes[]; /* the caption printer's (caption_queue_text) draw-mode packets, */
extern char *caption_sprts[]; /* sprites (per display buffer) */
int caption_count; /* and count of sprites queued */
#endif
extern char *D_800B16D4[]; /* the caption per aircraft type (Europe: D_800AF698) */
extern char *gamecfg_captions[]; /* captions of the GAME CONFIG rows */
extern unsigned char D_800B1234[]; /* glyph widths of the caption font */
extern char *save_captions[11]; /* captions of the save screen (France, Germany, Japan): 0 for a record with no play time, 1-5 its states, 8-10 overwrite and format */
extern char *D_800B15AC[]; /* captions of the wingman orders */
#endif

#ifdef REGION_JAPAN
/* Japan only, under Rev 1's names. */
extern char *D_800B1A48[]; /* captions of the damage costs screen, one per 64 ticks */
extern POLY_FT4 *caption_glyph_sprts[]; /* the caption's 80 glyph sprites per display buffer (count caption_glyph_count) */
extern int caption_glyph_codes[]; /* the caption glyph cache: the character code in each of 256 VRAM cells */
#endif

#endif /* DAT00_VARIABLES_H */
