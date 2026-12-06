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
   definition here says so by its type: char, short and int for 1, 2 and 4
   bytes, a char array (which cc1 puts on a multiple of 4) otherwise, with
   ALIGN8 when it is longer than 4. A size marked "to the next name" is the
   distance to the next name code uses (the declarations give none); a
   common "named by no code" fills a hole that the alignment does not
   explain (the linker allocated every common an object declared, used or
   not).

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

#include "common.h"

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
int flt_fade_tpages SBSS;
int D_800B7C78 SBSS;
char title_tile_prims[8] SBSS ALIGN8; /* size: to the next name */
int D_800B7C88 SBSS;
int sys_work_vblanks SBSS;
int plr_land_off_runway_frames SBSS;
int plr_muzzle_flash SBSS;
int map_high SBSS;
int menu_bonus_ac_names SBSS;
int menu_boxes SBSS;
char brief_trails[8] SBSS ALIGN8;
char prim_ft3_buf[8] SBSS ALIGN8; /* size: to the next name */
char prim_gt3_buf[8] SBSS ALIGN8; /* size: to the next name */
char prim_ft4_buf[0xC] SBSS ALIGN8; /* size: to the next name */
char msel_choice_count SBSS;
char prim_gt4_buf[8] SBSS ALIGN8; /* size: to the next name */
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
char D_800B7D08[8] SBSS ALIGN8;
int flt_stage_model_y_ofs SBSS;
int sys_mode SBSS;
int sup_anim SBSS;
int msel_points SBSS;
int msel_grid_reveal SBSS;
char sky_body_quads[8] SBSS ALIGN8; /* size: to the next name */
int demo_loops SBSS;
int rank_names SBSS;
int sys_vsync_mode SBSS;
int D_800B7D3C SBSS;
int viewer_text SBSS;
int D_800B7D44 SBSS; /* named by no code */
char D_800B7D48[8] SBSS ALIGN8; /* named by no code */
int D_800B7D50 SBSS;
int gamecfg_cursor SBSS;
int sky_flash_f4 SBSS;
int sky_flash_g4 SBSS;
int debrief_map_quads SBSS;
int brief_open_tick SBSS;
int menu_snd_queue SBSS;
char title_game_avail[3] SBSS;
int D_800B7D70 SBSS;
int pad_mode_flags SBSS;
int pad_pressed SBSS;
int debrief_launcher_credit SBSS;
int debrief_gun_credit SBSS;
int D_800B7D84 SBSS;
int rank_state SBSS;
int plr_debug_cell SBSS;
int D_800B7D90 SBSS;
int D_800B7D94 SBSS;
int cam_circle_angle SBSS;
int debrief_ground_credit SBSS;
int rec_log_stage SBSS;
int D_800B7DA4 SBSS;
char msel_grid_quads[8] SBSS ALIGN8; /* size: to the next name */
int plr_stage SBSS;
int D_800B7DB4 SBSS; /* named by no code */
int debrief_wingman_down SBSS;
char menu_title_mode[8] SBSS ALIGN8; /* size: to the next name */
int title_rank_state SBSS;
int menu_bg_mode SBSS;
int plr_debug_ground_y SBSS;
char brief_terrain_tris[8] SBSS ALIGN8;
int brief_mode SBSS;
int plr_stage_time SBSS;
int debrief_killers SBSS;
int msel_state SBSS;
int brief_path_tick SBSS;
int map_objs SBSS;
int rank_owned SBSS;
char D_800B7E00[8] SBSS ALIGN8; /* size: to the next name */
int debrief_state SBSS;
int debrief_nontgt_credit SBSS;
int menu_bg_tiles SBSS;
int disp_buf SBSS;
int plr_land_flags SBSS;
int brief_labels_on SBSS;
int D_800B7E20 SBSS;
int D_800B7E24 SBSS;
int D_800B7E28 SBSS;
char acsel_gauge_prims[8] SBSS ALIGN8; /* size: to the next name */
int brief_view_tick SBSS;
int title_line_count SBSS;
int D_800B7E40 SBSS;
int acsel_cursor SBSS;
int msel_cam_mode SBSS;
char D_800B7E50[8] SBSS ALIGN8; /* size: to the next name */
int demo_replay_view SBSS;
int title_save_state SBSS;
int disp_interlace SBSS;
int menu_target_names SBSS;
int plr_ac_specs SBSS;
int replay_capacity SBSS;
char rank_grid_quads[8] SBSS ALIGN8; /* size: to the next name */
int sup_state SBSS;
int disp_ofs_on SBSS;
char brief_sprites[8] SBSS ALIGN8; /* size: to the next name */
int evt_table SBSS;
char opt_bg_quads[8] SBSS ALIGN8; /* size: to the next name */
char menu_text_modes[8] SBSS ALIGN8; /* size: to the next name */
int flt_phase_before_replay SBSS;
int replay_recording SBSS;
int debrief_points SBSS;
int mnv_nodes SBSS;
int D_800B7EB0 SBSS;
int D_800B7EB4 SBSS;
int brief_path SBSS;
int menu_page_step SBSS;
int disp_slots SBSS;
int sky_flash_g4_fog SBSS;
int flt_map_obj_places SBSS;
int dbg_win_list SBSS;
int flt_map_obj_kinds SBSS;
int D_800B7ED4 SBSS;
int acsel_takeoff_tick SBSS;
int title_mission_pic SBSS;
char title_pic_prims[8] SBSS ALIGN8; /* size: to the next name */
int map_high_prev SBSS;
char menu_text_sprts[8] SBSS ALIGN8; /* size: to the next name */
int dbg_cursor_x SBSS;
int brief_data SBSS;
int demo_mission_texts SBSS;
int dbg_cursor_y SBSS;
int ai_script_nodes SBSS;
int flt_placements SBSS;
int plr_exhaust_tpages SBSS;
int D_800B7F14 SBSS;
int snd_se_volume SBSS;
int pad_axis_mask SBSS;
int hud_ot SBSS;
int tgt_records SBSS;
int sys_heap_used SBSS;
int debrief_damage_cost SBSS;
int flt_mission_block SBSS;
int flt_points SBSS;
int dbg_menu_count SBSS;
int D_800B7F3C SBSS;
int D_800B7F40 SBSS; /* named by no code */
int flt_fade_quads SBSS;
int D_800B7F48 SBSS;
char hgr_floor_quads[8] SBSS ALIGN8; /* size: to the next name */
int filetab_count SBSS;
int hud_blend_mode SBSS;
int replay_fx_events SBSS;
int flt_mission_info SBSS;
int mmdl_bonus_ac_models SBSS;
int debrief_reward SBSS;
int demo_replay_frame SBSS;
int D_800B7F74 SBSS;
int D_800B7F78 SBSS;
int D_800B7F7C SBSS;
char brief_terrain_lines[8] SBSS ALIGN8;
int D_800B7F88 SBSS;
int sys_next_mode SBSS;
char brief_marker_polys[8] SBSS ALIGN8; /* size: to the next name */
char brief_trail_polys[0xC] SBSS ALIGN8; /* size: to the next name */
int mmdl_badge_models SBSS;
int frame_counter SBSS;
char menu_mission SBSS;
int pad_held SBSS;
int debrief_wingman_pay SBSS;
int rec_setup SBSS;
int menu_obj_values SBSS;
int brief_page_timer SBSS;
int replay_start SBSS;
int brief_pages SBSS;
int viewer_mdl SBSS;
int cam_mode_saved SBSS;
int sup_flicker_quads SBSS;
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
int sys_draw_ctx SBSS;
int brief_page SBSS;
int hud_circle SBSS;
int evt_count SBSS;
int disp_cur_slot SBSS;
int dmgcost_tick SBSS;
int D_800B8010 SBSS;
int brief_caption_index SBSS;
int title_game_state SBSS;
int D_800B801C SBSS;
int menu_targets SBSS;
int mnv_node_count SBSS;
int rec_menu_sel SBSS;
int menu_tick SBSS;
int brief_terrain_cells SBSS;
int plr_accel_tab SBSS;
int msel_view SBSS;
int plr_actor SBSS;
char msel_choice_data[8] SBSS ALIGN8;
int tgt_player_tailing_key SBSS;
int sky_rain SBSS;
#ifdef REGION_FRA_GER
char caption_sprts[8] SBSS ALIGN8; /* size: to the next name */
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
int hud_data SBSS;
int pad_raw_pressed SBSS;
int hud_color SBSS;
int acsel_count SBSS;
int menu_title SBSS;
int D_800B8088 SBSS;
int obj_model_lods SBSS;
int menu_bg_end SBSS;
int shop_pending SBSS;
int brief_frames SBSS;
int D_800B809C SBSS;
int msel_route_len SBSS;
int D_800B80A4 SBSS;
int ai_script_node_count SBSS;
int flt_placement_count SBSS;
int menu_title_sprt SBSS;
int D_800B80B4 SBSS;
int D_800B80B8 SBSS;
int D_800B80BC SBSS;
int cam_target SBSS;
int plr_drift_tab SBSS;
int D_800B80C8 SBSS; /* named by no code */
int menu_font_prop SBSS;
int debrief_tick SBSS;
int disp_w SBSS;
int D_800B80D8 SBSS; /* named by no code */
int sup_order_cursor SBSS;
int D_800B80E0 SBSS; /* named by no code */
int menu_wipe_tick SBSS;
int D_800B80E8 SBSS;
int flt_point_count SBSS;
#ifdef REGION_JAPAN
char caption_glyph_sprts[8] SBSS ALIGN8; /* size: to the next name */
#endif
int win_active SBSS;
int replay_fx_per_frame SBSS;
char D_800B80F8[8] SBSS ALIGN8; /* size: to the next name */
int win_count SBSS;
int D_800B8104 SBSS;
int font_states SBSS;
short D_800B810C SBSS;
int font_table SBSS;
int map_scroll_x SBSS;
char D_800B8118[8] SBSS ALIGN8;
int map_scroll_z SBSS;
int fx_debris_count SBSS;
int D_800B8128 SBSS;
char title_strip_prims[8] SBSS ALIGN8; /* size: to the next name */
int ai_ac_specs SBSS;
int D_800B813C SBSS;
int D_800B8140 SBSS;
int keycfg_pad1_models SBSS;
int msel_gauge_prims SBSS;
int shop_sel SBSS;
int keycfg_pad2_models SBSS;
int mmdl_aircraft_flat SBSS;
int menu_text_count SBSS;
int font_state_count SBSS;
int mmdl_aircraft SBSS;
int mmdl_models SBSS;
int D_800B8168 SBSS;
int viewer_bg SBSS;
int caption_glyph_count SBSS;
int D_800B8174 SBSS;
short D_800B8178 SBSS;
int death_specs SBSS;
short D_800B8180 SBSS;
int D_800B8184 SBSS;
int sys_heap_mark SBSS;
char hud_prims[8] SBSS ALIGN8;
int save_menu_state SBSS;
int menu_proj_from SBSS;
int menu_proj_to SBSS;
int D_800B81A4 SBSS;
int brief_open_quads SBSS;
int D_800B81AC SBSS;
int title_shapes SBSS;
int D_800B81B4 SBSS; /* named by no code */
int menu_heap_mark SBSS;
short brief_path_prev_x SBSS;
short brief_path_prev_y SBSS;
int D_800B81C0 SBSS;
short brief_path_prev_z SBSS;
int debrief_map_x SBSS;
int menu_line_recs SBSS;
int debrief_map_y SBSS;
int brief_trail_on SBSS;
int sys_rcnt_event SBSS;
int mmdl_flat_at_back SBSS;
int acsel_load_index SBSS;
int pad_repeat SBSS;
int D_800B81E8 SBSS;
int flt_start_pad_type SBSS;
short hud_clut SBSS;
int brief_map_quads SBSS;
int brief_map_scratch SBSS;
int menu_line_count SBSS;
int snd_cd_volume SBSS;
int rec_kind SBSS;
int ai_pilot_specs SBSS;
int flt_phase SBSS;
int title_game_choice SBSS;
int ai_surface_specs SBSS;
int hud_flags SBSS;
int D_800B821C SBSS;
int pad_repeat_count SBSS;
int font_kanji_cache SBSS;
int scratch_save_buf SBSS;
int debrief_type_points SBSS;
int flt_phase_time SBSS;
int D_800B8234 SBSS;
int card_ev_sw_ioe SBSS;
char brief_blip_tiles[8] SBSS ALIGN8; /* size: to the next name */
int viewer_buf SBSS;
int card_ev_sw_error SBSS;
int card_ev_sw_timeout SBSS;
int keycfg_pad4_models SBSS;
int D_800B8258 SBSS;
int card_ev_sw_new SBSS;
int D_800B8260 SBSS;
int D_800B8264 SBSS;
int D_800B8268 SBSS;
int tgt_player_tailing_next SBSS;
int D_800B8270 SBSS;
int title_level_sel SBSS;
int pad_raw SBSS;
int D_800B827C SBSS;
char title_screen_new SBSS;
int tgt_attacker_max SBSS;
int msel_mission_names SBSS;
int map_models SBSS;
int acsel_slide_dir SBSS;
char rec_sorties_icons[8] SBSS ALIGN8; /* size: to the next name */
int menu_scene_time SBSS;
int font_glyph_sets SBSS;
int demo_replay_view_prev SBSS;
int D_800B82AC SBSS;
#ifdef REGION_FRA_GER
int caption_count SBSS;
#endif
int sys_load_done SBSS;
int ai_ac_spec_count SBSS;
int D_800B82B8 SBSS;
int title_phase SBSS;
int D_800B82C0 SBSS;
int D_800B82C4 SBSS;
int cam_kill_time SBSS;
int msel_mission_rewards SBSS;
int D_800B82D0 SBSS;
int sys_vblank_count SBSS;
int obj_actors SBSS;
int D_800B82DC SBSS;
int menu_wipe_mode SBSS;
int D_800B82E4 SBSS;
int D_800B82E8 SBSS;
int rank_gauge_value SBSS;
int D_800B82F0 SBSS;
int D_800B82F4 SBSS;
int D_800B82F8 SBSS;
int brief_trail_reset_req SBSS;
int rec_log_mission SBSS;
char title_wipe SBSS;
int acsel_frames SBSS;
char rec_sorties_bars[8] SBSS ALIGN8; /* size: to the next name */
int viewer_model_count SBSS;
int sup_order_count SBSS;
int save_status SBSS;
char menu_wipe_strips[8] SBSS ALIGN8; /* size: to the next name */
int brief_point_index SBSS;
int loadscr_cur SBSS;
int death_spec_count SBSS;
int disp_ofs_x SBSS;
int keycfg_pad3_models SBSS;
int demo_text_count SBSS;
int disp_ofs_y SBSS;
char viewer_rot[6] SBSS ALIGN8;
int demo_title_texts SBSS;
int replay_frames SBSS;
int sys_frame_ticks SBSS;
char title_cursor SBSS;
char D_800B8368[8] SBSS ALIGN8; /* named by no code */
char menu_line_prims[8] SBSS ALIGN8; /* size: to the next name */
int D_800B8378 SBSS;
int menu_ac_types SBSS;
int brief_heading SBSS;
int D_800B8384 SBSS;
int menu_obj_names SBSS;
int shop_count SBSS;
char title_wipe_rect[8] SBSS ALIGN8;
int flt_level SBSS;
int flt_ending SBSS;
int demo_time_texts SBSS;
int D_800B83A4 SBSS;
int menu_font SBSS;
int menu_font_clut SBSS;
int sys_prev_mode SBSS;
int flt_mission_flags SBSS;
int card_ev_hw_ioe SBSS;
int title_tile_scroll SBSS;
int card_ev_hw_error SBSS;
int card_ev_hw_timeout SBSS;
int card_ev_hw_new SBSS;
int D_800B83CC SBSS;
int hgr_unpack_buf SBSS;
int title_intro_hold SBSS;
int pad_type SBSS;
int D_800B83DC SBSS;
int sup_wingman SBSS;
int menu_move_step SBSS;
int msel_choice_missions SBSS; /* size: to the next name */
int menu_tile_count SBSS;
char menu_button_quads[8] SBSS ALIGN8; /* size: to the next name */
char D_800B83F8[8] SBSS ALIGN8;
int menu_title_shown SBSS;
int msel_choice_names SBSS;
int ai_pilot_spec_count SBSS;
int ai_surface_spec_count SBSS;
int msel_mission_captions SBSS;
char menu_wipe_bars[8] SBSS ALIGN8; /* size: to the next name */
int sys_frame_vblanks SBSS;
char debrief_bonus_ac[8] SBSS ALIGN8;
int acsel_path_index SBSS;
int dmgcost_text_done SBSS;
int viewer_load_delay SBSS;
int prim_f3_next SBSS;
int fog_b SBSS;
int prim_f4_next SBSS;
int dbg_info_format SBSS;
int pad_vib_on SBSS;
int fog_g SBSS;
int D_800B8454 SBSS;
int rec_page SBSS;
int D_800B845C SBSS;
char gamecfg_bar_quads[8] SBSS ALIGN8; /* size: to the next name */
int save_menu_slot SBSS;
int title_game_wait SBSS;
int map_obj_count SBSS;
int cam_circle_height SBSS;
int msel_map_data SBSS;
int save_menu_timer SBSS;
#ifndef REGION_JAPAN /* not a common of its own in the Japanese releases */
int hud_msg_glyphs SBSS;
#endif
int dbg_info_page SBSS;
int menu_page SBSS;
int fog_r SBSS;
int rec_rank SBSS;
int wpn_bullets SBSS;
int rec_sorties_count SBSS;
#ifndef REGION_JAPAN /* no hole here in the Japanese releases */
int D_800B849C SBSS; /* named by no code */
#endif
int menu_entry_ac SBSS;
int menu_entry_mission SBSS; /* size: to the next name */
char msel_branch SBSS;
int tgt_flyby_obj SBSS;
int D_800B84B0 SBSS;
int dbg_map_win SBSS;
int D_800B84B8 SBSS;
int sys_mode_done SBSS;
int pad_raw_repeat SBSS;
int plr_brake_tab SBSS;
int debrief_ace_down SBSS;
int menu_screen_heap_mark SBSS;
int D_800B84D0 SBSS;
int sys_paused SBSS;
int map_cells SBSS;
int dbg_win_hit_part SBSS;
int sys_frame_count SBSS;
int D_800B84E4 SBSS; /* named by no code */
int viewer_rot_x SBSS;
int D_800B84EC SBSS;
int title_free_choice SBSS;
int D_800B84F4 SBSS;
int D_800B84F8 SBSS;
int pad_repeat_timer SBSS;
int pause_box SBSS;
char rank_gauge_polys[8] SBSS ALIGN8; /* size: to the next name */
char msel_option_count SBSS;
char msel_tab SBSS;
int rec_sorties_sel SBSS;
char title_screen SBSS;
int sys_draw_rcnt SBSS;
char brief_menu_count SBSS;
char msel_option_cursor SBSS;
int D_800B8524 SBSS;
int title_intro_timer SBSS;
int dbg_win_count SBSS;
int title_rank_shown SBSS;
char title_line_prims[8] SBSS ALIGN8; /* size: to the next name */
int replay_fx_buf SBSS;
int dbg_win_hover SBSS;
int menu_print_reveal SBSS;
int opt_screen_new SBSS;
int D_800B8550 SBSS;
int snd_mono SBSS;
int D_800B8558 SBSS;
int D_800B855C SBSS; /* named by no code */
int debrief_mission_points SBSS;
int fx_debris SBSS;
int hud_map_center SBSS;
int D_800B856C SBSS;
int shop_mode SBSS;
int title_fade SBSS;
char prim_f3_buf[8] SBSS ALIGN8; /* size: to the next name */
int D_800B8580 SBSS;
char prim_f4_buf[8] SBSS ALIGN8; /* size: to the next name */
int tgt_detect_range SBSS;
int win_recs SBSS;
int sys_draw_vblanks SBSS;
int debrief_total SBSS;
int menu_print_only SBSS;
char loadscr_tick SBSS;
int sys_prim_ofs SBSS;
int replay_fx_count SBSS;
int D_800B85B0 SBSS;
int D_800B85B4 SBSS;
int acsel_slide_timer SBSS;
char title_label_prims[8] SBSS ALIGN8; /* size: to the next name */
int title_ending_state SBSS;
int D_800B85CC SBSS;
int fx_sprites SBSS;
char D_800B85D8[8] SBSS ALIGN8; /* size: to the next name */
int win_frame SBSS;
int title_idle_timer SBSS;
char pad_ids[8] SBSS ALIGN8; /* size: to the next name */
int dbg_cursor_buttons SBSS;
int opt_cursor SBSS;
int D_800B85F8 SBSS;
char pad_multitap SBSS;
int pad_opt_flags SBSS;
char menu_arrows[8] SBSS ALIGN8; /* size: to the next name */
char title_wipe_count SBSS;
int D_800B8614 SBSS;
int D_800B8618 SBSS;
int save_menu_restart SBSS;
char menu_page_new SBSS;
int D_800B8624 SBSS;
int title_aircraft_sel SBSS;
char D_800B8630[8] SBSS ALIGN8; /* size: to the next name */
int debrief_new_ac SBSS;
int save_slot_rec SBSS;
char msel_marker_quads[8] SBSS ALIGN8; /* size: to the next name */
int menu_load_done SBSS;
int brief_mode_new SBSS;
int acsel_stats SBSS;
int filetab_entries SBSS;
int title_save_timer SBSS;
int msel_tab_new SBSS;
int debrief_zoom SBSS;
char brief_sprite_modes[8] SBSS ALIGN8; /* size: to the next name */
int save_sys_rec SBSS;
int D_800B8674 SBSS;
int rec_sorties_nbars SBSS;
int rank_cursor SBSS;
char menu_tile_prims[8] SBSS ALIGN8; /* size: to the next name */
int D_800B8688 SBSS;
int cam_mode SBSS;
int flt_mission SBSS;
int D_800B8694 SBSS;
int flt_options SBSS;
int prim_ft3_next SBSS;
int msel_place_names SBSS;
int D_800B86A4 SBSS;
int D_800B86A8 SBSS;
int prim_gt3_next SBSS;
int prim_ft4_next SBSS;
int D_800B86B4 SBSS;
int prim_gt4_next SBSS;
char brief_path_dir[8] SBSS ALIGN8;
int sup_setup SBSS;
int sky_rain_count SBSS;
int dmgcost_text_len SBSS;
int brief_bg SBSS;
int rec_times_top SBSS;
int D_800B86DC SBSS;
int tgt_player_tailing SBSS;
int shop_shown SBSS;
int menu_ac_loaded SBSS;
int brief_path_key SBSS;
int cam_circle_radius SBSS;
int sky_thunder_timer SBSS;
int obj_model_lod_count SBSS;
int D_800B86FC SBSS;
int D_800B8700 SBSS;
int hud_alert_mask SBSS;
char D_800B8708[8] SBSS ALIGN8; /* named by no code */
char brief_choice SBSS;
int demo_end_texts SBSS;
int hud_banner_strings SBSS;
int dbg_cursor_rel_x SBSS;
short hud_center_x SBSS;
int dbg_cursor_rel_y SBSS;
short hud_center_y SBSS;
int shop_left SBSS;
int D_800B8730 SBSS;
int msel_choice_pics SBSS;
int D_800B8738 SBSS;
int map_high_models SBSS;
int D_800B8740 SBSS;
int hud_msg_strings SBSS;
int sky_flash_timer SBSS;
int D_800B874C SBSS;
int viewer_mode SBSS;
int hud_map_angle SBSS;
int plr_shadow SBSS;
int menu_title_slide SBSS;
int wpn_missiles SBSS;
int D_800B8764 SBSS;
char hgr_floor_rings[8] SBSS ALIGN8;
int sys_frame_total SBSS;
int sys_work_rcnt SBSS;
int debrief_log SBSS;

/* ALIAS: names inside a common that units reach: each a symbol at its
   offset in the common, defined after the commons. */
ALIAS_AT(msel_choice_missions_1, msel_choice_missions, 1);
ALIAS_AT(debrief_ace_ac, debrief_bonus_ac, 4);
ALIAS_AT(brief_path_dir_y, brief_path_dir, 2);
ALIAS_AT(brief_path_dir_z, brief_path_dir, 4);

/* .bss, from 0x800BBEC0. */
char D_800BBEC0[0x100] BSS ALIGN8; /* named only as the end of libcd_iso9660's sector buffer */
char debrief_rows[0x20] BSS ALIGN8; /* size: to the next name */
char viewer_models[0x20] BSS ALIGN8; /* size: to the next name */
char rec_sorties_list[0xC0] BSS ALIGN8; /* size: to the next name */
char shop_offered[0x10] BSS ALIGN8; /* size: to the next name */
int D_800BC0D0 BSS; /* size: to the next name */
int D_800BC0D4 BSS; /* size: to the next name */
int D_800BC0D8 BSS; /* size: to the next name */
int D_800BC0DC BSS; /* size: to the next name */
int D_800BC0E0 BSS; /* size: to the next name */
int D_800BC0E4 BSS; /* size: to the next name */
int D_800BC0E8 BSS; /* size: to the next name */
int D_800BC0EC BSS; /* size: to the next name */
int sys_parts BSS; /* size: to the next name */
int sys_parts_1 BSS; /* size: to the next name */
int sys_parts_2 BSS; /* size: to the next name */
int sys_parts_3 BSS; /* size: to the next name */
int sys_parts_4 BSS; /* size: to the next name */
int sys_parts_5 BSS; /* size: to the next name */
int sys_parts_6 BSS; /* size: to the next name */
int sys_parts_7 BSS; /* size: to the next name */
int sys_parts_8 BSS; /* size: to the next name */
int sys_parts_9 BSS; /* size: to the next name */
int sys_parts_10 BSS; /* size: to the next name */
int sys_parts_11 BSS; /* size: to the next name */
char sys_parts_12[0x10] BSS ALIGN8; /* size: to the next name */
int cam_obj BSS; /* size: to the next name */
int cam_obj_pos_y BSS; /* size: to the next name */
char cam_obj_pos_z[8] BSS ALIGN8; /* size: to the next name */
char cam_obj_rot[0xE0] BSS ALIGN8; /* size: to the next name */
#ifdef REGION_JAPAN
char caption_glyph_codes[0x400] BSS ALIGN8; /* size: to the next name */
#endif
char pad_buttons_new[0x10] BSS ALIGN8;
char acsel_gauge_w[0x18] BSS ALIGN8; /* size: to the next name */
char D_800BC248[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctxs[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctx0_scr_x[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctx0_isinter[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctxs_1[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctx1_scr_x[8] BSS ALIGN8; /* size: to the next name */
char sys_draw_ctx1_isinter[8] BSS ALIGN8; /* size: to the next name */
char brief_intro_path[0x20] BSS ALIGN8; /* size: to the next name */
char snd_common_attr[0x28] BSS ALIGN8; /* size: to the next name */
char card_dir[0x258] BSS ALIGN8; /* size: to the next name */
char pad_cfg_analog[0x40] BSS ALIGN8; /* size: to the next name */
char D_800BC560[0x18] BSS ALIGN8; /* size: to the next name */
char D_800BC578[0x28] BSS ALIGN8; /* size: to the next name */
int menu_cam BSS; /* size: to the next name */
int menu_cam_dist BSS; /* size: to the next name */
char menu_cam_eye_from[0x10] BSS ALIGN8; /* size: to the next name */
int menu_cam_eye_to BSS; /* size: to the next name */
int menu_cam_eye_to_y BSS;
int menu_cam_eye_to_z BSS;
int D_800BC5C4 BSS; /* named by no code */
char menu_cam_eye_count[0x14] BSS ALIGN8; /* size: to the next name */
int menu_cam_at_to BSS; /* size: to the next name */
char menu_cam_at_to_y[0xC] BSS ALIGN8; /* size: to the next name */
int menu_cam_at_count BSS; /* size: to the next name */
char snd_voice_of[0xFE] BSS ALIGN8; /* size: to the next name */
short snd_voice_of_last BSS; /* size: to the next name */
char disp_ofs_env[0x18] BSS ALIGN8; /* size: to the next name */
char pad_cfg_joystick[0x28] BSS ALIGN8; /* size: to the next name */
char D_800BC730[0x18] BSS ALIGN8; /* size: to the next name */
char D_800BC748[0x18] BSS ALIGN8; /* size: to the next name */
char pad_buttons[0x10] BSS ALIGN8;
char tgt_near_cand_keys[0x10] BSS ALIGN8; /* size: to the next name */
char acsel_types[0x10] BSS ALIGN8; /* size: to the next name */
char obj_table[8] BSS ALIGN8; /* size: to the next name */
char obj_table_2[0xF8] BSS ALIGN8; /* size: to the next name */
int D_800BC890 BSS; /* size: to the next name */
int D_800BC894 BSS; /* size: to the next name */
int D_800BC898 BSS; /* size: to the next name */
int D_800BC89C BSS; /* size: to the next name */
int D_800BC8A0 BSS; /* size: to the next name */
int D_800BC8A4 BSS; /* size: to the next name */
int D_800BC8A8 BSS; /* size: to the next name */
int D_800BC8AC BSS; /* size: to the next name */
int D_800BC8B0 BSS; /* size: to the next name */
int D_800BC8B4 BSS; /* size: to the next name */
int D_800BC8B8 BSS; /* size: to the next name */
int D_800BC8BC BSS; /* size: to the next name */
int D_800BC8C0 BSS; /* size: to the next name */
int evt_radio_msg_id BSS; /* size: to the next name */
int evt_radio_msg_count BSS; /* size: to the next name */
int evt_radio_cue BSS; /* size: to the next name */
char evt_radio_cue_last[8] BSS ALIGN8; /* size: to the next name */
char D_800BC8D8[0x18] BSS ALIGN8; /* size: to the next name */
char tgt_tail_cand_keys[0x10] BSS ALIGN8; /* size: to the next name */
char loadscr_bufs[0x450] BSS ALIGN8; /* size: to the next name */
char debrief_slot_credit[0x40] BSS ALIGN8; /* size: to the next name */
char brief_terrain_colors[0x40] BSS ALIGN8; /* size: to the next name */
int pad_axes BSS; /* size: to the next name */
int pad_axis_pitch BSS;
int pad_axis_roll BSS;
int pad_axis_yaw BSS; /* size: to the next name */
char msel_grid_rows[0x48] BSS ALIGN8; /* size: to the next name */
char pad_analog[0x40] BSS ALIGN8; /* size: to the next name */
char gte_light_matrix[0x20] BSS ALIGN8; /* size: to the next name */
char tgt_near_cands[0x10] BSS ALIGN8; /* size: to the next name */
char title_wipe_area[0x10] BSS ALIGN8; /* size: to the next name */
short gte_color_matrix BSS; /* size: to the next name */
short gte_color_matrix_1 BSS; /* size: to the next name */
int gte_color_matrix_2 BSS; /* size: to the next name */
char gte_color_matrix_4[0x18] BSS ALIGN8; /* size: to the next name */
char tgt_tail_cands[0x10] BSS ALIGN8; /* size: to the next name */
int brief_trail_last_x BSS; /* size: to the next name */
int brief_trail_last_y BSS; /* size: to the next name */
char brief_trail_last_z[8] BSS ALIGN8; /* size: to the next name */
char D_800BCEE8[0x50] BSS ALIGN8; /* size: to the next name */
char D_800BCF38[8] BSS ALIGN8; /* size: to the next name */
char D_800BCF40[0x1C8] BSS ALIGN8; /* size: to the next name */
int hud_alert_counts BSS; /* size: to the next name */
int hud_alert_counts_1 BSS; /* size: to the next name */
int hud_alert_counts_2 BSS; /* size: to the next name */
int hud_alert_counts_3 BSS; /* size: to the next name */
int hud_alert_counts_4 BSS; /* size: to the next name */
int hud_alert_counts_5 BSS; /* size: to the next name */
int hud_alert_counts_6 BSS; /* size: to the next name */
int hud_alert_counts_7 BSS; /* size: to the next name */
int hud_alert_counts_8 BSS; /* size: to the next name */
int hud_alert_counts_9 BSS; /* size: to the next name */
char hud_alert_counts_10[0xC] BSS ALIGN8; /* size: to the next name */
int hud_alert_counts_13 BSS; /* size: to the next name */
int hud_alert_counts_14 BSS; /* size: to the next name */
int hud_alert_counts_15 BSS; /* size: to the next name */
int hud_alert_counts_16 BSS; /* size: to the next name */
int hud_alert_counts_17 BSS; /* size: to the next name */
int hud_alert_counts_18 BSS; /* size: to the next name */
int hud_alert_counts_19 BSS; /* size: to the next name */
char loadscr_pos[0x80] BSS ALIGN8; /* size: to the next name */
char cam_view[0x20] BSS ALIGN8; /* size: to the next name */
int cam_view_eye BSS; /* size: to the next name */
int cam_view_eye_y BSS; /* size: to the next name */
char cam_view_eye_z[8] BSS ALIGN8; /* size: to the next name */
int cam_view_at BSS; /* size: to the next name */
int cam_view_at_y BSS; /* size: to the next name */
char cam_view_at_z[0x10] BSS ALIGN8; /* size: to the next name */
char title_story_text_modes[0x18] BSS ALIGN8; /* size: to the next name */
char pad_cfg_negcon[0x40] BSS ALIGN8; /* size: to the next name */
char D_800BD278[0x18] BSS ALIGN8; /* size: to the next name */
char debrief_kills[0x10] BSS ALIGN8; /* size: to the next name */
char D_800BD2A0[0x2C] BSS ALIGN8; /* size: to the next name */
int D_800BD2CC BSS; /* size: to the next name */
char pad_cfg_digital[0x40] BSS ALIGN8; /* size: to the next name */
char debrief_row_credit[0x38] BSS ALIGN8; /* size: to the next name */
char D_800BD348[8] BSS ALIGN8; /* size: to the next name */
char hud_msg_queue_id[0x30] BSS ALIGN8; /* size: to the next name */
char D_800BD380[0x1800] BSS ALIGN8; /* size: to the next name */
char menu_text_static_modes[0x38] BSS ALIGN8; /* size: to the next name */
int land_rect_x0 BSS;
int land_rect_z0 BSS;
int land_rect_x1 BSS;
int land_rect_z1 BSS;
char menu_text_static_sprts[0xA00] BSS ALIGN8; /* size: to the next name */
char acsel_saved_cams[0x48] BSS ALIGN8; /* size: to the next name */
char rec_log_values[0x30] BSS ALIGN8;
char snd_voices[0x60] BSS ALIGN8; /* size: to the next name */
char sys_heap[0x138800] BSS ALIGN8; /* size: to the next name */
char demo_texts[0x108] BSS ALIGN8; /* size: to the next name */
char tgt_player_attackers[0x10] BSS ALIGN8; /* size: to the next name */
ALIAS_AT(sys_parts_13, sys_parts_12, 4);
ALIAS_AT(cam_obj_rot_yaw, cam_obj_rot, 4);
ALIAS_AT(cam_obj_vel_x, cam_obj_rot, 36);
ALIAS_AT(cam_obj_path_pitch, cam_obj_rot, 52);
ALIAS_AT(sys_draw_ctx0_scr_y, sys_draw_ctx0_scr_x, 2);
ALIAS_AT(sys_draw_ctx1_scr_y, sys_draw_ctx1_scr_x, 2);
ALIAS_AT(snd_common_mvol, snd_common_attr, 4);
ALIAS_AT(pad_cfg_analog_6, pad_cfg_analog, 12);
ALIAS_AT(D_800BC564, D_800BC560, 4);
ALIAS_AT(menu_cam_at_from, menu_cam_eye_count, 4);
ALIAS_AT(menu_cam_at_from_z, menu_cam_eye_count, 12);
ALIAS_AT(menu_cam_at_to_z, menu_cam_at_to_y, 4);
ALIAS_AT(pad_cfg_joystick_6, pad_cfg_joystick, 12);
ALIAS_AT(D_800BC74A, D_800BC748, 2);
ALIAS_AT(D_800BC74C, D_800BC748, 4);
ALIAS_AT(D_800BC964, loadscr_bufs, 100);
ALIAS_AT(D_800BC966, loadscr_bufs, 102);
ALIAS_AT(D_800BCB8C, loadscr_bufs, 652);
ALIAS_AT(D_800BCB8E, loadscr_bufs, 654);
ALIAS_AT(pad_analog_1, pad_analog, 2);
ALIAS_AT(pad_analog_2, pad_analog, 4);
ALIAS_AT(pad_analog_3, pad_analog, 6);
ALIAS_AT(gte_color_matrix_5, gte_color_matrix_4, 2);
ALIAS_AT(hud_alert_counts_11, hud_alert_counts_10, 4);
ALIAS_AT(pad_cfg_negcon_2, pad_cfg_negcon, 4);
ALIAS_AT(pad_cfg_negcon_6, pad_cfg_negcon, 12);
ALIAS_AT(D_800BD27C, D_800BD278, 4);
ALIAS_AT(pad_cfg_digital_6, pad_cfg_digital, 12);
ALIAS_AT(debrief_terms, debrief_row_credit, 28);
ALIAS_AT(hud_msg_queue_at, hud_msg_queue_id, 4);
ALIAS_AT(rec_log_values_2, rec_log_values, 8);
ALIAS_AT(rec_log_values_9, rec_log_values, 36);
ALIAS_AT(rec_log_values_10, rec_log_values, 40);
ALIAS_AT(rec_log_values_11, rec_log_values, 44);
ALIAS_AT(snd_voices_timer, snd_voices, 2);
ALIAS_AT(snd_voices_busy, snd_voices, 3);
ALIAS_AT(D_800BF644, snd_voices, 4);
