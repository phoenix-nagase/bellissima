/* dat00's commons, defined in the order and at the alignment the original
   linker gave them. No source file of the game's was like this one.

   A common is a variable declared without `static`, `extern` or an
   initialiser (`int x;`); the units and the program's variables.h declare
   them so, with their types. The original linker allocated them after every
   object's own cleared data: the small ones (reached through $gp) at the
   end of .sbss, the others at the end of .bss, in an order of its own that
   GNU ld does not repeat. Each is defined here instead, by name and size,
   and the declarations elsewhere resolve to these definitions. That linker
   put each on its size rounded up to a power of two, at most 8, and a
   definition here says so by its type and ALIGN8: a common the units
   declare as a pointer is void * (an array of them void *[n]), one they
   declare as a record is its struct, so that a host with wider pointers
   gives each its room; the others are char, short and int for 1, 2 and 4
   bytes and a char array (which cc1 puts on a multiple of 4) otherwise.
   ALIGN8 marks each one longer than 4. A size marked "to the next name" is the
   distance to the next name code uses (the declarations give none); a
   common "named by no code" fills a hole that the alignment does not
   explain (the linker allocated every common an object declared, used or
   not).

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

#include "common.h"
#include "dat00/structs.h"
#include "sdk_internal.h"
#include "psyq/libspu.h"

/* FAKE(link): the commons placed as the original linker placed them */
#define SBSS __attribute__((section(".sbss")))
#define BSS __attribute__((section(".bss")))
#define ALIGN8 __attribute__((aligned(8)))
#define ALIAS_AT(name, base, offset) \
    __asm__(".globl " #name "\n\t" #name " = " #base " + " #offset)

/* .sbss, from 0x800B7C58. */
int title_strip_scroll SBSS;
int D_800B7C5C SBSS;
int D_800B7C60 SBSS;
int replay_rec_total SBSS;
int sup_with SBSS;
int opt_screen SBSS;
int D_800B7C70 SBSS;
void *flt_fade_tpages SBSS;
void *sky_high_quad SBSS;
void *title_tile_prims[2] SBSS ALIGN8; /* size: to the next name */
int D_800B7C88 SBSS;
int sys_work_vblanks SBSS;
int plr_land_off_runway_frames SBSS;
void *plr_muzzle_flash SBSS;
int map_high SBSS;
void *menu_bonus_ac_names SBSS;
void *menu_boxes SBSS;
void *brief_trails[2] SBSS ALIGN8;
void *prim_ft3_buf[2] SBSS ALIGN8; /* size: to the next name */
void *prim_gt3_buf[2] SBSS ALIGN8; /* size: to the next name */
void *prim_ft4_buf[3] SBSS ALIGN8; /* size: to the next name */
char msel_choice_count SBSS;
void *prim_gt4_buf[2] SBSS ALIGN8; /* size: to the next name */
char msel_choice SBSS;
int D_800B7CDC SBSS;
int D_800B7CE0 SBSS;
int D_800B7CE4 SBSS;
int acsel_saved_proj_from SBSS;
int D_800B7CEC SBSS;
int D_800B7CF0 SBSS;
int acsel_saved_proj_to SBSS;
int rec_sorties_grow SBSS;
int viewer_entry SBSS;
int D_800B7D00 SBSS;
void *sup_marker_quads[2] SBSS ALIGN8;
int flt_stage_model_y_ofs SBSS;
int sys_mode SBSS;
int sup_anim SBSS;
void *msel_points SBSS;
int msel_grid_reveal SBSS;
void *sky_body_quads[2] SBSS ALIGN8; /* size: to the next name */
int demo_loops SBSS;
void *rank_names SBSS;
int sys_vsync_mode SBSS;
int D_800B7D3C SBSS;
void *viewer_text SBSS;
int D_800B7D44 SBSS; /* named by no code */
char D_800B7D48[8] SBSS ALIGN8; /* named by no code */
int D_800B7D50 SBSS;
int gamecfg_cursor SBSS;
void *sky_flash_f4 SBSS;
void *sky_flash_g4 SBSS;
void *debrief_map_quads SBSS;
int brief_open_tick SBSS;
int menu_snd_queue SBSS;
char title_game_avail[3] SBSS;
int tgt_attacker_cap_10000 SBSS;
int pad_mode_flags SBSS;
int pad_pressed SBSS;
void *debrief_launcher_credit SBSS;
void *debrief_gun_credit SBSS;
int D_800B7D84 SBSS;
int rank_state SBSS;
int plr_debug_cell SBSS;
int D_800B7D90 SBSS;
int D_800B7D94 SBSS;
int cam_circle_angle SBSS;
void *debrief_ground_credit SBSS;
int rec_log_stage SBSS;
int D_800B7DA4 SBSS;
void *msel_grid_quads[2] SBSS ALIGN8; /* size: to the next name */
int plr_stage SBSS;
int D_800B7DB4 SBSS; /* named by no code */
int debrief_wingman_down SBSS;
void *menu_title_mode[2] SBSS ALIGN8; /* size: to the next name */
int title_rank_state SBSS;
void *menu_bg_mode SBSS;
int plr_debug_ground_y SBSS;
void *brief_terrain_tris[2] SBSS ALIGN8;
int brief_mode SBSS;
int plr_stage_time SBSS;
void *debrief_killers SBSS;
int msel_state SBSS;
int brief_path_tick SBSS;
void *map_objs SBSS;
void *rank_owned SBSS;
void *opt_stick_fan_green[2] SBSS ALIGN8; /* size: to the next name */
int debrief_state SBSS;
void *debrief_nontgt_credit SBSS;
void *menu_bg_tiles SBSS;
int disp_buf SBSS;
int plr_land_flags SBSS;
int brief_labels_on SBSS;
int D_800B7E20 SBSS;
int D_800B7E24 SBSS;
int D_800B7E28 SBSS;
void *acsel_gauge_prims[2] SBSS ALIGN8; /* size: to the next name */
int brief_view_tick SBSS;
int title_line_count SBSS;
void *plr_roll_ctl_yaw_tab SBSS;
int acsel_cursor SBSS;
int msel_cam_mode SBSS;
void *opt_stick_fan_red[2] SBSS ALIGN8; /* size: to the next name */
int demo_replay_view SBSS;
int title_save_state SBSS;
int disp_interlace SBSS;
void *menu_target_names SBSS;
void *plr_ac_specs SBSS;
int replay_capacity SBSS;
void *rank_grid_quads[2] SBSS ALIGN8; /* size: to the next name */
int sup_state SBSS;
int disp_ofs_on SBSS;
void *brief_sprites[2] SBSS ALIGN8; /* size: to the next name */
void *evt_table SBSS;
void *opt_bg_quads[2] SBSS ALIGN8; /* size: to the next name */
void *menu_text_modes[2] SBSS ALIGN8; /* size: to the next name */
int flt_phase_before_replay SBSS;
int replay_recording SBSS;
int debrief_points SBSS;
void *mnv_nodes SBSS;
int debrief_slide_pos SBSS;
int D_800B7EB4 SBSS;
void *brief_path SBSS;
int menu_page_step SBSS;
void *disp_slots SBSS;
void *sky_flash_g4_fog SBSS;
void *flt_map_obj_places SBSS;
void *dbg_win_list SBSS;
void *flt_map_obj_kinds SBSS;
int flt_ceiling SBSS;
int acsel_takeoff_tick SBSS;
void *title_mission_pic SBSS;
void *title_pic_prims[2] SBSS ALIGN8; /* size: to the next name */
int map_high_prev SBSS;
void *menu_text_sprts[2] SBSS ALIGN8; /* size: to the next name */
int dbg_cursor_x SBSS;
void *brief_data SBSS;
void *demo_mission_texts SBSS;
int dbg_cursor_y SBSS;
void *ai_script_nodes SBSS;
void *flt_placements SBSS;
void *plr_exhaust_tpages SBSS;
void *sky_tpages SBSS;
int snd_se_volume SBSS;
int pad_axis_mask SBSS;
void *hud_ot SBSS;
void *tgt_records SBSS;
int sys_heap_used SBSS;
void *debrief_damage_cost SBSS;
void *flt_mission_block SBSS;
void *flt_points SBSS;
int dbg_menu_count SBSS;
void *plr_roll_path_pitch_tab SBSS;
int D_800B7F40 SBSS; /* named by no code */
void *flt_fade_quads SBSS;
void *hud_unused_buf SBSS;
void *hgr_floor_quads[2] SBSS ALIGN8; /* size: to the next name */
void *filetab_count SBSS;
int hud_blend_mode SBSS;
void *replay_fx_events SBSS;
void *flt_mission_info SBSS;
void *mmdl_bonus_ac_models SBSS;
void *debrief_reward SBSS;
int demo_replay_frame SBSS;
int D_800B7F74 SBSS;
int D_800B7F78 SBSS;
int D_800B7F7C SBSS;
void *brief_terrain_lines[2] SBSS ALIGN8;
int D_800B7F88 SBSS;
int sys_next_mode SBSS;
void *brief_marker_polys[2] SBSS ALIGN8;
void *brief_trail_polys[2] SBSS ALIGN8;
int D_800B7FA0 SBSS; /* named by no code */
void *mmdl_badge_models SBSS;
int frame_counter SBSS;
char menu_mission SBSS;
int pad_held SBSS;
void *debrief_wingman_pay SBSS;
int rec_setup SBSS;
void *menu_obj_values SBSS;
int brief_page_timer SBSS;
int replay_start SBSS;
int brief_pages SBSS;
void *viewer_mdl SBSS;
int cam_mode_saved SBSS;
void *sup_flicker_quads SBSS;
int brief_caption_timer SBSS;
int brief_view_setup SBSS;
int brief_caption_count SBSS;
int brief_map_cx SBSS;
#ifdef REGION_FRA_GER
char caption_modes[8] SBSS ALIGN8; /* size: to the next name */
#endif
int brief_text_state SBSS;
int brief_map_ox SBSS;
int brief_map_cz SBSS;
int brief_map_oz SBSS;
void *sys_draw_ctx SBSS;
int brief_page SBSS;
void *hud_circle SBSS;
int evt_count SBSS;
void *disp_cur_slot SBSS;
int dmgcost_tick SBSS;
int tgt_attacker_cap_20000 SBSS;
int brief_caption_index SBSS;
int title_game_state SBSS;
int acsel_chosen_index SBSS;
void *menu_targets SBSS;
int mnv_node_count SBSS;
int rec_menu_sel SBSS;
int menu_tick SBSS;
void *brief_terrain_cells SBSS;
void *plr_accel_tab SBSS;
int msel_view SBSS;
void *plr_actor SBSS;
void *msel_choice_data[2] SBSS ALIGN8;
int tgt_player_tailing_key SBSS;
void *sky_rain SBSS;
#ifdef REGION_FRA_GER
void *caption_sprts[2] SBSS ALIGN8; /* size: to the next name */
#endif
int flt_map_obj_place_count SBSS;
int D_800B8054 SBSS; /* named by no code */
int disp_h SBSS;
int flt_map_obj_kind_count SBSS;
int hud_msg_table SBSS;
int D_800B8064 SBSS; /* named by no code */
int menu_proj_dist SBSS;
int menu_page_switching SBSS;
int title_intro_phase SBSS;
void *hud_data SBSS;
int pad_raw_pressed SBSS;
int hud_color SBSS;
int acsel_count SBSS;
int menu_title SBSS;
int tgt_attacker_cap_40000 SBSS;
void *obj_model_lods SBSS;
void *menu_bg_end SBSS;
int shop_pending SBSS;
int brief_frames SBSS;
int tgt_attacker_cap_default SBSS;
int msel_route_len SBSS;
int brief_path_skip SBSS;
int ai_script_node_count SBSS;
int flt_placement_count SBSS;
void *menu_title_sprt SBSS;
int plr_land_speed SBSS;
void *sky_stars SBSS;
int flt_clear_b SBSS;
int cam_target SBSS;
void *plr_drift_tab SBSS;
int D_800B80C8 SBSS; /* named by no code */
int menu_font_prop SBSS;
int debrief_tick SBSS;
int disp_w SBSS;
int D_800B80D8 SBSS; /* named by no code */
int sup_order_cursor SBSS;
int D_800B80E0 SBSS; /* named by no code */
int menu_wipe_tick SBSS;
int flt_clear_g SBSS;
int flt_point_count SBSS;
#ifdef REGION_JAPAN
void *caption_glyph_sprts[2] SBSS ALIGN8; /* size: to the next name */
#endif
int win_active SBSS;
int replay_fx_per_frame SBSS;
void *opt_color_bars[2] SBSS ALIGN8; /* size: to the next name */
int win_count SBSS;
int demo_input_seq SBSS;
void *font_states SBSS;
short D_800B810C SBSS;
void *font_table SBSS;
int map_scroll_x SBSS;
void *sup_icon_quads[2] SBSS ALIGN8;
int map_scroll_z SBSS;
int fx_debris_count SBSS;
int flt_clear_r SBSS;
void *title_strip_prims[2] SBSS ALIGN8; /* size: to the next name */
void *ai_ac_specs SBSS;
int flt_stage_model_y_ofs_copy SBSS;
void *plr_pitch_speed_tab SBSS;
void *keycfg_pad1_models SBSS;
void *msel_gauge_prims SBSS;
int shop_sel SBSS;
void *keycfg_pad2_models SBSS;
void *mmdl_aircraft_flat SBSS;
int menu_text_count SBSS;
int font_state_count SBSS;
void *mmdl_aircraft SBSS;
void *mmdl_models SBSS;
void *brief_models SBSS;
void *viewer_bg SBSS;
int caption_glyph_count SBSS;
int flt_start_locked SBSS;
short D_800B8178 SBSS;
void *death_specs SBSS;
short D_800B8180 SBSS;
int D_800B8184 SBSS;
int sys_heap_mark SBSS;
void *hud_prims[2] SBSS ALIGN8;
int save_menu_state SBSS;
int menu_proj_from SBSS;
int menu_proj_to SBSS;
void *title_story_models SBSS;
void *brief_open_quads SBSS;
void *sys_exec_base SBSS;
void *title_shapes SBSS;
int D_800B81B4 SBSS; /* named by no code */
int menu_heap_mark SBSS;
short brief_path_prev_x SBSS;
short brief_path_prev_y SBSS;
int dbg_error SBSS;
short brief_path_prev_z SBSS;
int debrief_map_x SBSS;
void *menu_line_recs SBSS;
int debrief_map_y SBSS;
int brief_trail_on SBSS;
int sys_rcnt_event SBSS;
int mmdl_flat_at_back SBSS;
int acsel_load_index SBSS;
int pad_repeat SBSS;
int col_tile_kind1_end SBSS;
int flt_start_pad_type SBSS;
short hud_clut SBSS;
void *brief_map_quads SBSS;
void *brief_map_scratch SBSS;
int menu_line_count SBSS;
int snd_cd_volume SBSS;
int rec_kind SBSS;
void *ai_pilot_specs SBSS;
int flt_phase SBSS;
int title_game_choice SBSS;
void *ai_surface_specs SBSS;
int hud_flags SBSS;
int col_tile_kind2_end SBSS;
int pad_repeat_count SBSS;
void *font_kanji_cache SBSS;
void *scratch_save_buf SBSS;
void *debrief_type_points SBSS;
int flt_phase_time SBSS;
int D_800B8234 SBSS;
int card_ev_sw_ioe SBSS;
void *brief_blip_tiles[2] SBSS ALIGN8; /* size: to the next name */
void *viewer_buf SBSS;
int card_ev_sw_error SBSS;
int card_ev_sw_timeout SBSS;
void *keycfg_pad4_models SBSS;
int D_800B8258 SBSS;
int card_ev_sw_new SBSS;
void *plr_roll_ctl_pitch_tab SBSS;
int obj_wingman_model_lod SBSS;
int D_800B8268 SBSS;
int tgt_player_tailing_next SBSS;
void *flt_unused_buf SBSS;
int title_level_sel SBSS;
int pad_raw SBSS;
int menu_page_switch_latch SBSS;
char title_screen_new SBSS;
int tgt_attacker_max SBSS;
void *msel_mission_names SBSS;
void *map_models SBSS;
int acsel_slide_dir SBSS;
void *rec_sorties_icons[2] SBSS ALIGN8; /* size: to the next name */
int menu_scene_time SBSS;
void *font_glyph_sets SBSS;
int demo_replay_view_prev SBSS;
int D_800B82AC SBSS;
#ifdef REGION_FRA_GER
int caption_count SBSS;
#endif
int sys_load_done SBSS;
int ai_ac_spec_count SBSS;
int hud_target_screen_dist SBSS;
int title_phase SBSS;
void *sys_fps_samples SBSS;
int dbg_count_0 SBSS;
int cam_kill_time SBSS;
void *msel_mission_rewards SBSS;
int dbg_count_1 SBSS;
int sys_vblank_count SBSS;
void *obj_actors SBSS;
int dbg_count_2 SBSS;
void *menu_wipe_mode SBSS;
int dbg_count_3 SBSS;
int plr_debug_ground_hits SBSS;
int rank_gauge_value SBSS;
int dbg_count_4 SBSS;
int dbg_count_5 SBSS;
int debrief_branch_count SBSS;
int brief_trail_reset_req SBSS;
int rec_log_mission SBSS;
char title_wipe SBSS;
int acsel_frames SBSS;
void *rec_sorties_bars[2] SBSS ALIGN8; /* size: to the next name */
int viewer_model_count SBSS;
int sup_order_count SBSS;
int save_status SBSS;
void *menu_wipe_strips[2] SBSS ALIGN8; /* size: to the next name */
int brief_point_index SBSS;
void *loadscr_cur SBSS;
int death_spec_count SBSS;
int disp_ofs_x SBSS;
void *keycfg_pad3_models SBSS;
int demo_text_count SBSS;
int disp_ofs_y SBSS;
char viewer_rot[6] SBSS ALIGN8;
void *demo_title_texts SBSS;
int replay_frames SBSS;
int sys_frame_ticks SBSS;
char title_cursor SBSS;
char D_800B8368[8] SBSS ALIGN8; /* named by no code */
void *menu_line_prims[2] SBSS ALIGN8; /* size: to the next name */
int sky_mid_b SBSS;
void *menu_ac_types SBSS;
int brief_heading SBSS;
int D_800B8384 SBSS;
void *menu_obj_names SBSS;
int shop_count SBSS;
RECT title_wipe_rect SBSS ALIGN8;
int flt_level SBSS;
int flt_ending SBSS;
void *demo_time_texts SBSS;
int sky_mid_g SBSS;
int menu_font SBSS;
int menu_font_clut SBSS;
int sys_prev_mode SBSS;
int flt_mission_flags SBSS;
int card_ev_hw_ioe SBSS;
int title_tile_scroll SBSS;
int card_ev_hw_error SBSS;
int card_ev_hw_timeout SBSS;
int card_ev_hw_new SBSS;
int debrief_type48_count SBSS;
void *hgr_unpack_buf SBSS;
int title_intro_hold SBSS;
int pad_type SBSS;
int sky_mid_r SBSS;
int sup_wingman SBSS;
int menu_move_step SBSS;
int msel_choice_missions SBSS;
int menu_tile_count SBSS;
void *menu_button_quads[2] SBSS ALIGN8; /* size: to the next name */
void *sup_label_quads[2] SBSS ALIGN8;
int menu_title_shown SBSS;
void *msel_choice_names SBSS;
int ai_pilot_spec_count SBSS;
int ai_surface_spec_count SBSS;
void *msel_mission_captions SBSS;
void *menu_wipe_bars[2] SBSS ALIGN8; /* size: to the next name */
int sys_frame_vblanks SBSS;
char debrief_bonus_ac[8] SBSS ALIGN8;
int acsel_path_index SBSS;
int dmgcost_text_done SBSS;
int viewer_load_delay SBSS;
void *prim_f3_next SBSS;
int fog_b SBSS;
void *prim_f4_next SBSS;
int dbg_info_format SBSS;
int pad_vib_on SBSS;
int fog_g SBSS;
void *sky_low_f4 SBSS;
int rec_page SBSS;
void *sky_low_g4 SBSS;
void *gamecfg_bar_quads[2] SBSS ALIGN8; /* size: to the next name */
int save_menu_slot SBSS;
int title_game_wait SBSS;
int map_obj_count SBSS;
int cam_circle_height SBSS;
void *msel_map_data SBSS;
int save_menu_timer SBSS;
#ifndef REGION_JAPAN /* not a common of its own in the Japanese releases */
void *hud_msg_glyphs SBSS;
#endif
int dbg_info_page SBSS;
int menu_page SBSS;
int fog_r SBSS;
int rec_rank SBSS;
void *wpn_bullets SBSS;
int rec_sorties_count SBSS;
#ifndef REGION_JAPAN /* no hole here in the Japanese releases */
int D_800B849C SBSS; /* named by no code */
#endif
int menu_entry_ac SBSS;
int menu_entry_mission SBSS; /* size: to the next name */
char msel_branch SBSS;
int tgt_flyby_obj SBSS;
void *sky_high_f4 SBSS;
int dbg_map_win SBSS;
void *sky_high_g4 SBSS;
int sys_mode_done SBSS;
int pad_raw_repeat SBSS;
void *plr_brake_tab SBSS;
int debrief_ace_down SBSS;
int menu_screen_heap_mark SBSS;
int sky_top_b SBSS;
int sys_paused SBSS;
void *map_cells SBSS;
int dbg_win_hit_part SBSS;
int sys_frame_count SBSS;
int D_800B84E4 SBSS; /* named by no code */
int viewer_rot_x SBSS;
int sky_top_g SBSS;
int title_free_choice SBSS;
void *title_upper_quad SBSS;
int plr_land_roll_frames SBSS;
int pad_repeat_timer SBSS;
void *pause_box SBSS;
void *rank_gauge_polys[2] SBSS ALIGN8; /* size: to the next name */
char msel_option_count SBSS;
char msel_tab SBSS;
int rec_sorties_sel SBSS;
char title_screen SBSS;
int sys_draw_rcnt SBSS;
char brief_menu_count SBSS;
char msel_option_cursor SBSS;
int sky_top_r SBSS;
int title_intro_timer SBSS;
int dbg_win_count SBSS;
int title_rank_shown SBSS;
void *title_line_prims[2] SBSS ALIGN8; /* size: to the next name */
void *replay_fx_buf SBSS;
int dbg_win_hover SBSS;
int menu_print_reveal SBSS;
int opt_screen_new SBSS;
int flt_end_phase SBSS;
int snd_mono SBSS;
int D_800B8558 SBSS;
int D_800B855C SBSS; /* named by no code */
void *debrief_mission_points SBSS;
void *fx_debris SBSS;
void *hud_map_center SBSS;
int D_800B856C SBSS;
int shop_mode SBSS;
int title_fade SBSS;
void *prim_f3_buf[2] SBSS ALIGN8; /* size: to the next name */
int demo_flight_no SBSS;
void *prim_f4_buf[2] SBSS ALIGN8; /* size: to the next name */
int tgt_detect_range SBSS;
void *win_recs SBSS;
int sys_draw_vblanks SBSS;
void *debrief_total SBSS;
int menu_print_only SBSS;
char loadscr_tick SBSS;
int sys_prim_ofs SBSS;
int replay_fx_count SBSS;
int D_800B85B0 SBSS;
void *sky_low_g4_fog SBSS;
int acsel_slide_timer SBSS;
void *title_label_prims[2] SBSS ALIGN8; /* size: to the next name */
int title_ending_state SBSS;
void *title_lower_quad SBSS;
void *fx_sprites SBSS;
void *opt_arrow_tris[2] SBSS ALIGN8; /* size: to the next name */
int win_frame SBSS;
int title_idle_timer SBSS;
char pad_ids[8] SBSS ALIGN8; /* size: to the next name */
int dbg_cursor_buttons SBSS;
int opt_cursor SBSS;
void *plr_roll_path_yaw_tab SBSS;
char pad_multitap SBSS;
int pad_opt_flags SBSS;
void *menu_arrows[2] SBSS ALIGN8; /* size: to the next name */
char title_wipe_count SBSS;
void *sky_high_g4_fog SBSS;
int D_800B8618 SBSS;
int save_menu_restart SBSS;
char menu_page_new SBSS;
int dbg_sp_count SBSS;
int title_aircraft_sel SBSS;
void *sky_horizon_quads[2] SBSS ALIGN8; /* size: to the next name */
int debrief_new_ac SBSS;
void *save_slot_rec SBSS;
void *msel_marker_quads[2] SBSS ALIGN8; /* size: to the next name */
int menu_load_done SBSS;
int brief_mode_new SBSS;
void *acsel_stats SBSS;
void *filetab_entries SBSS;
int title_save_timer SBSS;
int msel_tab_new SBSS;
int debrief_zoom SBSS;
void *brief_sprite_modes[2] SBSS ALIGN8; /* size: to the next name */
void *save_sys_rec SBSS;
int D_800B8674 SBSS;
int rec_sorties_nbars SBSS;
int rank_cursor SBSS;
void *menu_tile_prims[2] SBSS ALIGN8; /* size: to the next name */
int plr_view_target SBSS;
int cam_mode SBSS;
int flt_mission SBSS;
int D_800B8694 SBSS;
int flt_options SBSS;
void *prim_ft3_next SBSS;
void *msel_place_names SBSS;
int acsel_load_delay SBSS;
void *wpn_missile_model_far SBSS;
void *prim_gt3_next SBSS;
void *prim_ft4_next SBSS;
void *wpn_missile_model_near SBSS;
void *prim_gt4_next SBSS;
SVECTOR brief_path_dir SBSS ALIGN8;
int sup_setup SBSS;
int sky_rain_count SBSS;
int dmgcost_text_len SBSS;
int brief_bg SBSS;
int rec_times_top SBSS;
int flt_wingman_obj SBSS;
int tgt_player_tailing SBSS;
int shop_shown SBSS;
int menu_ac_loaded SBSS;
int brief_path_key SBSS;
int cam_circle_radius SBSS;
int sky_thunder_timer SBSS;
int obj_model_lod_count SBSS;
int flt_ace_obj SBSS;
int plr_land_ground_y SBSS;
int hud_alert_mask SBSS;
char D_800B8708[8] SBSS ALIGN8; /* named by no code */
char brief_choice SBSS;
void *demo_end_texts SBSS;
void *hud_banner_strings SBSS;
int dbg_cursor_rel_x SBSS;
short hud_center_x SBSS;
int dbg_cursor_rel_y SBSS;
short hud_center_y SBSS;
int shop_left SBSS;
int sky_star_count SBSS;
void *msel_choice_pics SBSS;
void *plr_alt_min_speed_tab SBSS;
void *map_high_models SBSS;
int sup_last_entity SBSS;
int hud_msg_strings SBSS;
int sky_flash_timer SBSS;
int D_800B874C SBSS;
int viewer_mode SBSS;
int hud_map_angle SBSS;
void *plr_shadow SBSS;
int menu_title_slide SBSS;
void *wpn_missiles SBSS;
int D_800B8764 SBSS;
void *hgr_floor_rings[2] SBSS ALIGN8;
int sys_frame_total SBSS;
int sys_work_rcnt SBSS;
void *debrief_log SBSS;

/* .bss, from 0x800BBEC0. */
char cd_iso_load_buf_end[0x100] BSS ALIGN8; /* named only as the end of libcd_iso9660's sector buffer */
char debrief_rows[0x20] BSS ALIGN8; /* size: to the next name */
void *viewer_models[8] BSS ALIGN8; /* size: to the next name */
RecSortie rec_sorties_list[24] BSS ALIGN8;
char shop_offered[0x10] BSS ALIGN8; /* size: to the next name */
int land_zone_x0 BSS; /* size: to the next name */
int land_zone_z0 BSS; /* size: to the next name */
int land_zone_x1 BSS; /* size: to the next name */
int land_zone_z1 BSS; /* size: to the next name */
int debrief_ground_kills BSS; /* size: to the next name */
int debrief_gun_kills BSS; /* size: to the next name */
int debrief_launcher_kills BSS; /* size: to the next name */
int debrief_nontgt_kills BSS; /* size: to the next name */
void *sys_parts[14] BSS ALIGN8;
char D_800BC128[8] BSS ALIGN8; /* named by no code; not part of sys_parts, whose last entry the code fills is [13] (the packs read at slot 2 hold at most 11 parts, [2]-[12]; sys_load_demo sets [13]) */
CamObj cam_obj BSS ALIGN8;
#ifdef REGION_JAPAN
char caption_glyph_codes[0x400] BSS ALIGN8; /* size: to the next name */
#endif
char pad_buttons_new[0x10] BSS ALIGN8;
char acsel_gauge_w[0x18] BSS ALIGN8; /* size: to the next name */
char acsel_gauge_w_end[8] BSS ALIGN8; /* size: to the next name */
DispBuf sys_draw_ctxs[2] BSS ALIGN8;
char brief_intro_path[0x20] BSS ALIGN8; /* size: to the next name */
SpuCommonAttr snd_common_attr BSS ALIGN8;
struct DIRENTRY card_dir[15] BSS ALIGN8;
PadCfg pad_cfg_analog BSS ALIGN8;
SPRT sys_unused_sprts[2] BSS ALIGN8;
CamSet menu_cam BSS ALIGN8;
char snd_voice_of[0xFE] BSS ALIGN8; /* size: to the next name */
short snd_voice_of_last BSS; /* size: to the next name */
char disp_ofs_env[0x18] BSS ALIGN8; /* size: to the next name */
PadCfg pad_cfg_joystick BSS ALIGN8;
char pad_buttons[0x10] BSS ALIGN8;
char tgt_near_cand_keys[0x10] BSS ALIGN8; /* size: to the next name */
char acsel_types[0x10] BSS ALIGN8; /* size: to the next name */
void *obj_table[64] BSS ALIGN8;
int hud_msg4_frames BSS; /* size: to the next name */
int hud_msg3_frames BSS; /* size: to the next name */
int hud_msg1_target BSS; /* size: to the next name */
int hud_seek_frames BSS; /* size: to the next name */
int hud_seek_msg_target BSS; /* size: to the next name */
int hud_call_bits BSS; /* size: to the next name */
int hud_call_timer BSS; /* size: to the next name */
int hud_msg7_frames BSS; /* size: to the next name */
int hud_msg8_frames BSS; /* size: to the next name */
int hud_msg9_frames BSS; /* size: to the next name */
int hud_wingman_msg_target BSS; /* size: to the next name */
int evt_msg_accomplished BSS; /* size: to the next name */
int evt_msg_phase10 BSS; /* size: to the next name */
int evt_radio_msg_id BSS; /* size: to the next name */
int evt_radio_msg_count BSS; /* size: to the next name */
int evt_radio_cue BSS; /* size: to the next name */
char evt_radio_cue_last[8] BSS ALIGN8; /* size: to the next name */
char _spu_RQ[0x18] BSS ALIGN8; /* size: to the next name */
char tgt_tail_cand_keys[0x10] BSS ALIGN8; /* size: to the next name */
LoadScreen loadscr_bufs[2] BSS ALIGN8;
char debrief_slot_credit[0x40] BSS ALIGN8; /* size: to the next name */
Rgb4 brief_terrain_colors[16] BSS ALIGN8;
char pad_axes[0x10] BSS ALIGN8;
void *msel_grid_rows[18] BSS ALIGN8; /* size: to the next name */
char pad_analog[0x40] BSS ALIGN8; /* size: to the next name */
char gte_light_matrix[0x20] BSS ALIGN8; /* size: to the next name */
char tgt_near_cands[0x10] BSS ALIGN8; /* size: to the next name */
char title_wipe_area[0x10] BSS ALIGN8; /* size: to the next name */
MATRIX gte_color_matrix BSS ALIGN8;
char tgt_tail_cands[0x10] BSS ALIGN8; /* size: to the next name */
int brief_trail_last_x BSS; /* size: to the next name */
int brief_trail_last_y BSS; /* size: to the next name */
char brief_trail_last_z[8] BSS ALIGN8; /* size: to the next name */
SaveSlot title_free_slot BSS ALIGN8;
char hud_alert_counts[0x50] BSS ALIGN8;
char loadscr_pos[0x80] BSS ALIGN8; /* size: to the next name */
CamView cam_view BSS ALIGN8;
char title_story_text_modes[0x18] BSS ALIGN8; /* size: to the next name */
PadCfg pad_cfg_negcon BSS ALIGN8;
char debrief_kills[0x40] BSS ALIGN8;
char pad_cfg_digital[0x40] BSS ALIGN8;
char debrief_row_credit[0x40] BSS ALIGN8;
Ent8 hud_msg_queue_id[6] BSS ALIGN8;
GpuQueue gpu_queue[64] BSS ALIGN8;
char menu_text_static_modes[0x38] BSS ALIGN8; /* size: to the next name */
LandRect land_rect BSS ALIGN8;
char menu_text_static_sprts[0xA00] BSS ALIGN8; /* size: to the next name */
char acsel_saved_cams[0x48] BSS ALIGN8; /* a CamSet, 8 bytes short: the code copies all of menu_cam into it, over the first two words of rec_log_values */
char rec_log_values[0x30] BSS ALIGN8;
S4 snd_voices[24] BSS ALIGN8;
char sys_heap[0x138800] BSS ALIGN8; /* size: to the next name */
void *demo_texts[66] BSS ALIGN8; /* size: to the next name */
char tgt_player_attackers[0x10] BSS ALIGN8; /* size: to the next name */
/* ALIAS: names inside a common that units reach where the code only matches so (PART_NAME in the
   units and variables.h): each a symbol at its offset in the common,
   defined after the commons. */
ALIAS_AT(cam_obj_pos_y, cam_obj, 4);
ALIAS_AT(cam_obj_pos_z, cam_obj, 8);
ALIAS_AT(cam_obj_rot, cam_obj, 0x10);
ALIAS_AT(cam_obj_vel_x, cam_obj, 0x34);
ALIAS_AT(cam_obj_path_pitch, cam_obj, 0x44);
ALIAS_AT(cam_view_eye, cam_view, 0x20);
ALIAS_AT(cam_view_eye_y, cam_view, 0x24);
ALIAS_AT(cam_view_eye_z, cam_view, 0x28);
ALIAS_AT(cam_view_at, cam_view, 0x30);
ALIAS_AT(cam_view_at_y, cam_view, 0x34);
ALIAS_AT(cam_view_at_z, cam_view, 0x38);
ALIAS_AT(menu_cam_eye_from, menu_cam, 8);
ALIAS_AT(menu_cam_at_to, menu_cam, 0x3C);
ALIAS_AT(hud_alert_counts_7, hud_alert_counts, 0x1C);
ALIAS_AT(rec_log_values_13, rec_log_values, 0x34);
