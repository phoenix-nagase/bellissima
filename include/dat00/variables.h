#ifndef DAT00_VARIABLES_H
#define DAT00_VARIABLES_H

/* Globals of the game program (ACE2.DAT entry 0), by address. See docs/dat00.md
   for how they are declared. */

#include "structs.h"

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
MuzzleFlash *plr_muzzle_flash;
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
int sys_vsync_mode;
int D_800B7D3C;
int gamecfg_cursor;
int menu_snd_queue;
int tgt_attacker_cap_10000;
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
MapObj *map_objs;
extern POLY_G3 *opt_stick_fan_green[];
int disp_buf;
int plr_land_flags;
int *plr_roll_ctl_yaw_tab;
int msel_cam_mode;
extern POLY_G3 *opt_stick_fan_red[];
int demo_replay_view;
int disp_interlace;
char **menu_target_names;
PlrAcSpec *plr_ac_specs;
int replay_capacity;
int disp_ofs_on;
EvtEntry *evt_table;
extern char *opt_bg_quads[];
int flt_phase_before_replay;
int replay_recording;
MnvNode *mnv_nodes;
int menu_page_step;
char **dbg_win_list;
DispSlot *disp_slots;
MapObjKind *flt_map_obj_kinds;
int flt_ceiling;
int acsel_takeoff_tick;
int map_high_prev;
extern char *menu_text_sprts[];
int dbg_cursor_x;
char *brief_data;
int dbg_cursor_y;
char *ai_script_nodes;
int snd_se_volume;
int pad_axis_mask;
P_TAG *hud_ot;
/* One 0x58-byte targeting record per actor (index at actor + 0x8C). */
TgtRecord *tgt_records;
int sys_heap_used;
int dbg_menu_count;
int *plr_roll_path_pitch_tab;
POLY_F4 *flt_fade_quads;
int hud_blend_mode;
Rec24 *replay_fx_events;
MissionInfo *flt_mission_info;
char **mmdl_bonus_ac_models;
int demo_replay_frame;
int sys_next_mode;
char **mmdl_badge_models;
int frame_counter;
unsigned char menu_mission;
int pad_held;
char *menu_obj_values;
int replay_start;
int cam_mode_saved;
char *sys_draw_ctx;
char *disp_cur_slot; /* the disp_slots entry being drawn into; its ordering tables are at 0x178 */
int tgt_attacker_cap_20000;
unsigned char *menu_targets;
int menu_tick;
int *plr_accel_tab;
PS *plr_actor;
char *msel_choice_data[2];
int tgt_player_tailing_key;
RainDrop *sky_rain;
int disp_h;
int hud_msg_table;
int menu_proj_dist;
int menu_page_switching;
HudData *hud_data;
int pad_raw_pressed;
int hud_color;
int menu_title;
int tgt_attacker_cap_40000;
ModelLods *obj_model_lods;
int tgt_attacker_cap_default;
unsigned flt_placement_count;
int cam_target;
int *plr_drift_tab;
int menu_font_prop;
int disp_w;
int menu_wipe_tick;
int win_active;
int replay_fx_per_frame;
extern POLY_G4 *opt_color_bars[];
int win_count;
extern int demo_input_seq;
char *font_states;
FontEntry *font_table;
int map_scroll_x;
int map_scroll_z;
int fx_debris_count;
AiAcSpec *ai_ac_specs;
int *plr_pitch_speed_tab;
char **keycfg_pad1_models;
char **keycfg_pad2_models;
int menu_text_count;
int font_state_count;
char **mmdl_models;
int caption_glyph_count;
int flt_start_locked;
short D_800B8178;
char *death_specs; /* likely: the mission's death records, whose bytes pick the stages of a death */
short D_800B8180;
int sys_heap_mark;
int menu_proj_from;
int menu_proj_to;
unsigned char **title_story_models;
struct EXEC *sys_exec_base; /* the loader's records, one per program */
int ** volatile title_shapes;
int dbg_error;
char *menu_line_recs;
int pad_repeat;
unsigned short hud_clut;
int menu_line_count;
int snd_cd_volume;
int rec_kind; /* likely: which record the records screens show (rec_open's argument) */
AiPilotSpec *ai_pilot_specs; /* by an aircraft's weapon field */
/* 2 intro, 1 flying, 4 accomplished, 8 shot down, 0x10 failed, also 0x40 and 0x100. */
int flt_phase;
AiSurfaceSpec *ai_surface_specs; /* by a surface actor's weapon field */
int hud_flags;
char *font_kanji_cache;
char *scratch_save_buf;
short *debrief_type_points;
int flt_phase_time;
char **keycfg_pad4_models;
int D_800B8258;
int *plr_roll_ctl_pitch_tab;
int obj_wingman_model_lod;
int D_800B8268;
int tgt_player_tailing_next;
char *flt_unused_buf;
int pad_raw;
int menu_page_switch_latch;
char title_screen_new;
int tgt_attacker_max;
char *msel_mission_names;
short **map_models;
int menu_scene_time; /* likely: frames since the hangar or shop scene began */
int demo_replay_view_prev;
int hud_target_screen_dist;
int *sys_fps_samples;
int dbg_count_0;
int cam_kill_time;
char *msel_mission_rewards;
int dbg_count_1;
int sys_vblank_count; /* vertical blanks since the last frame (sys_vsync_cb counts, each frame clears) */
char *obj_actors;
int dbg_count_2;
int dbg_count_3;
int plr_debug_ground_hits;
int dbg_count_4;
int dbg_count_5;
char title_wipe;
int disp_ofs_x;
char **keycfg_pad3_models;
int demo_text_count;
int disp_ofs_y;
int replay_frames;
int sys_frame_ticks; /* vertical blanks the last frame took */
char title_cursor;
extern LINE_F2 *menu_line_prims[];
char *menu_ac_types;
char **menu_obj_names;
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
unsigned char msel_choice_missions[4]; /* the offered missions; size: to the next name */
/* ALIAS: msel_choice_missions indexed by a variable; under this name the assembler
   front end does not take the indexed access of a small common for a $gp one
   and put a nop before it */
PART_ASM_NAME(unsigned char, msel_choice_missions_v, "msel_choice_missions+0", msel_choice_missions);
int menu_tile_count;
char **msel_choice_names;
char **msel_mission_captions;
int sys_frame_vblanks;
char *prim_f3_next;
char *prim_f4_next;
int dbg_info_format;
int map_obj_count;
int cam_circle_height;
void *msel_map_data;
Glyph *hud_msg_glyphs;
int dbg_info_page;
int menu_page;
char *wpn_bullets;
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
unsigned char msel_tab;
char title_screen;
int sys_draw_rcnt;
char msel_option_cursor; /* likely: the option the cursor is on, below msel_option_count */
int dbg_win_count;
char *replay_fx_buf;
int dbg_win_hover;
int menu_print_reveal;
int opt_screen_new;
int flt_end_phase;
int snd_mono;
short *debrief_mission_points;
FxDebris *fx_debris;
int *hud_map_center;
extern char *prim_f3_buf[];
extern int demo_flight_no;
extern char *prim_f4_buf[];
int tgt_detect_range; /* likely: the distance past which an actor with flag 0x20 is not shown or targeted; set by level */
Win *win_recs;
/* FAKE(expr): window record i by byte arithmetic on the pointer; the uses
   left only match this way, not as &win_recs[i] */
#define EN(i) ((Win *)((i) * 0x2C + (intptr_t)win_recs))
int sys_draw_vblanks;
int menu_print_only;
int sys_prim_ofs; /* likely: bytes used of the draw context's primitive buffer */
int replay_fx_count;
int D_800B85B0;
extern POLY_FT4 *title_label_prims[];
char *fx_sprites;
extern POLY_F3 *opt_arrow_tris[];
int win_frame;
int title_idle_timer;
extern char pad_ids[];
int dbg_cursor_buttons;
int opt_cursor;
int *plr_roll_path_yaw_tab;
/* KEY CONFIG: bit 0 YAW TYPE, bit 1 RESPONSE QUICK, bit 2 SLOW, bit 3 VIBRATION OFF. */
int pad_opt_flags;
char title_wipe_count;
char menu_page_new; /* likely: 1 on the first frame of a menu page */
int dbg_sp_count;
SaveSlot *save_slot_rec;
volatile int menu_load_done; /* set by the load callback menu_load_done_cb */
int brief_mode_new; /* likely: 1 on the first frame of a briefing mode */
int msel_tab_new; /* likely: 1 on the first frame of a mission-select tab */
SaveSys *save_sys_rec;
int D_800B8674;
extern TILE *menu_tile_prims[];
int plr_view_target;
int cam_mode;
int flt_mission; /* the mission number, byte 3 of the mission's data */
int D_800B8694;
int flt_options;
/* Primitive cursor. An array of one: declared as a scalar, its update in
   map_draw_quad_fan is scheduled after the stores through the primitive. */
POLY_FT3 *prim_ft3_next[1];
int acsel_load_delay;
unsigned char *wpn_missile_model_far;
char *prim_gt3_next;
char *prim_ft4_next;
unsigned char *wpn_missile_model_near;
char *prim_gt4_next;
int sky_rain_count;
int flt_wingman_obj;
int tgt_player_tailing;
int menu_ac_loaded;
int cam_circle_radius;
int obj_model_lod_count;
int flt_ace_obj;
int hud_alert_mask;
char *hud_banner_strings;
short hud_center_x;
int dbg_cursor_rel_y;
short hud_center_y;
int sky_star_count;
int *plr_alt_min_speed_tab;
unsigned char **map_high_models;
int hud_msg_strings;
int D_800B874C;
int hud_map_angle;
int *plr_shadow;
Missile *wpn_missiles;
int sys_frame_total; /* likely: frames drawn since sys_reset_state, paused or not */
int sys_work_rcnt;
extern unsigned char shop_offered[];
extern LandRect land_zone; /* land_rect widened by 0x2710000 on each side (plr_land) */
extern char *sys_parts[14]; /* the loaded packs' parts, filled by sys_load_pack */
extern CamObj cam_obj;
/* ALIAS: cam_obj as an array of words, for the accesses that only match that way */
PART_ASM_NAME(int, cam_obj_w, "cam_obj", &cam_obj);
/* ALIAS: fields of cam_obj under their own symbols (m.pos.vy, m.pos.vz,
   m.rot.pitch, m.vel.vx, m.path.pitch), for the accesses that
   only match that way: through cam_obj's fields the compiler shares one
   address register among them, which retail does not */
PART_NAME(int, cam_obj_pos_y, &cam_obj.m.pos.vy);
PART_NAME(int, cam_obj_pos_z, &cam_obj.m.pos.vz);
PART_NAME(int, cam_obj_rot, &cam_obj.m.rot.pitch);
PART_NAME(int, cam_obj_vel_x, &cam_obj.m.vel.vx);
PART_NAME(int, cam_obj_path_pitch, &cam_obj.m.path.pitch);
extern DispBuf sys_draw_ctxs[2];
extern PadCfg pad_cfg_analog;
extern CamSet menu_cam; /* the menus' camera moves */
/* ALIAS: menu_cam.c[0].from and c[1].to under their own symbols, for
   shop_open, which addresses them apart from the rest of menu_cam */
PART_NAME(V16, menu_cam_eye_from, &menu_cam.c[0].from);
PART_NAME(V16, menu_cam_at_to, &menu_cam.c[1].to);
extern PadCfg pad_cfg_joystick;

extern PadCfg pad_cfg_analog;
extern PadCfg pad_cfg_joystick;
extern char disp_ofs_env[];
extern short pad_buttons[8];
extern int tgt_near_cand_keys[];
extern unsigned char acsel_types[];
extern Actor *obj_table[64]; /* the 64 actors; entry 0 is the player's record */
/* The flight's 17 radio-message words: frame counts, the targets and bits
   the messages were last posted for, and the mission's message numbers.
   flt_init_mission clears them as one array.
   hud_msg4_frames, hud_msg3_frames and hud_msg1_target are named for the
   radio messages they time in hud_update_alerts: two frame counts (message
   4 after 0x5A frames at alert level 2, message 3 after 10 frames with a
   grade-0 target near the heading) and the target message 1 was last
   posted for. hud_msg7_frames to hud_msg9_frames are named for the messages
   they time in hud_update_targets (7; 8; 9 and 10): frame counts of
   conditions that are local tallies not yet understood. */
extern int hud_msg4_frames[17];
/* ALIAS: the words of hud_msg4_frames after the first under their own
   symbols, as the units name them (not tried as members of one record) */
PART_NAME(int, hud_msg3_frames, &hud_msg4_frames[1]);
PART_NAME(int, hud_msg1_target, &hud_msg4_frames[2]);
PART_NAME(int, hud_seek_frames, &hud_msg4_frames[3]);
PART_NAME(int, hud_seek_msg_target, &hud_msg4_frames[4]);
PART_NAME(int, hud_call_bits, &hud_msg4_frames[5]);
PART_NAME(int, hud_call_timer, &hud_msg4_frames[6]);
PART_NAME(int, hud_msg7_frames, &hud_msg4_frames[7]);
PART_NAME(int, hud_msg8_frames, &hud_msg4_frames[8]);
PART_NAME(int, hud_msg9_frames, &hud_msg4_frames[9]);
PART_NAME(int, hud_wingman_msg_target, &hud_msg4_frames[10]);
PART_NAME(int, evt_msg_accomplished, &hud_msg4_frames[11]);
PART_NAME(int, evt_msg_phase10, &hud_msg4_frames[12]);
PART_NAME(int, evt_radio_msg_id, &hud_msg4_frames[13]);
PART_NAME(int, evt_radio_msg_count, &hud_msg4_frames[14]);
PART_NAME(int, evt_radio_cue, &hud_msg4_frames[15]);
PART_NAME(int, evt_radio_cue_last, &hud_msg4_frames[16]);
extern int tgt_tail_cand_keys[];
extern int pad_axes[4]; /* throttle, pitch, roll, yaw */
extern short pad_analog[8][4];
extern short gte_light_matrix[];
extern int tgt_near_cands[];
extern char title_wipe_area[];
extern MATRIX gte_color_matrix;
extern int tgt_tail_cands[];
extern VECTOR brief_trail_last; /* the camera point at which brief_trail_draw last moved the trail: map x, height, map z */
extern int hud_alert_counts[20];
extern CamView cam_view;
/* ALIAS: fields of cam_view under their own symbols; some of 70DCC's and
   menu_select's accesses only match through these */
PART_NAME(int, cam_view_eye, &cam_view.eye.vx);
PART_NAME(int, cam_view_eye_y, &cam_view.eye.vy);
PART_NAME(int, cam_view_eye_z, &cam_view.eye.vz);
PART_NAME(int, cam_view_at, &cam_view.at.vx);
PART_NAME(int, cam_view_at_y, &cam_view.at.vy);
PART_NAME(int, cam_view_at_z, &cam_view.at.vz);

extern PadCfg pad_cfg_negcon;
extern u16 pad_cfg_digital[0x20];
extern Ent8 hud_msg_queue_id[];
extern LandRect land_rect; /* the runway plr_land lands on */
/* ALIAS: the address of rec_log_values[13], the second word past its end (the second
   entry of snd_voices), for rec_log_layout's clearing loop */
extern u16 pad_cfg_digital[0x20];
extern Ent8 hud_msg_queue_id[];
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
