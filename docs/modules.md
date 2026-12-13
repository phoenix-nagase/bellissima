# The game's systems

What each system of the game program (`dat00`, `ACE2.DAT` entry 0) does,
where its code is, what it owns and what it shares. The units, their
boundaries and the memory map are in [`dat00.md`](dat00.md); the files on
the disc in [`formats.md`](formats.md); how a mission is put together in
[`missions.md`](missions.md). Names are the code's; a function or global
named here is defined in the file given for its system unless another is
said.

Most of this is about mode 4, the flight. The menus, the title and the
demo are summarised at the end.

## The step

`main` (`pad_read.c`) runs one scene at a time by `sys_mode`: 2 the title,
3 the menus and briefing, 4 the flight, 5 the demo; each returns the next
mode ([`dat00.md`](dat00.md), "Scenes"). The flight is `flt_run`
(`flt_main.c`), which loops, once a step:

1. `pad_read` (`pad_read.c`): the controller.
2. `snd_update` (`font_print.c`): frees voices whose sounds ended.
3. `flt_frame` (`flt_main.c`), unless paused:
   1. every actor's distance to the player (`Actor.plr_dist`); an actor
      nearer than `0x10000` is woken (flag `0x200`).
   2. the replay record of the step is opened (`replay_recording`).
   3. `flt_update` (`plr_flight.c`), the game's step, in this order: the
      respawns; rain (`sky_rain_update`), the gun flash, the sprite effects
      (`fx_sprite_update`) and the debris (`fx_debris_update`); the 64
      gun rounds; the 16 missiles; the player (by phase, below), the
      player's gun and missiles; the kill camera's end; the player's death;
      missions 0x19 and 0x21's moving models; `tgt_frame` (`ai_script.c`); every
      awake actor: its ground height (`map_tile_height`), its distance, then
      `ai_update` (`ai_steer.c`); the flyby sound; the map objects that ride on
      an actor; the end of the mission when no target is left.
   4. the ground texture's scroll; `sys_frame_count`, `flt_phase_time`
      and `plr_stage_time` go up by one.
4. `flt_draw` (`flt_main.c`), paused or not: the camera (`cam_follow`),
   the sky (`sky_draw`), the ground (`map_draw`), the actors and effects
   (`obj_draw_all`), then `hud_frame` (`hud_init.c`), the pause menu and the
   closing texts.
5. `VSync(2)`: a step is two vertical blanks.

`flt_draw` is not only drawing. `cam_follow` moves the camera, and
`hud_frame` runs `hud_phase_events` (the phase changes of the take-off,
the end messages, the music cues), `hud_update` (the player's target, the
fuel and its end, the warnings) and `hud_update_readouts` (the clock, the
height above the ground). So part of the game's logic runs from the draw,
after the step's counters went up, and runs while paused
(`hud_phase_events`, "Runs from the draw" in its comment).

## Shared state

| What | Where | Written by | Read by |
|---|---|---|---|
| The actors: `obj_table[64]`, slot 0 the player's `PS` (`plr_actor`), slots 1-63 `Actor` records (`obj_actors`) | `include/dat00/obj.h`, `structs.h` | `flt_init_objects`, `flt_init_mission`, the AI, `flt_update` (damage), `death_update` | every flight system |
| The phase: `flt_phase`, `flt_phase_time`, `plr_stage`, `plr_stage_time` | `flt.h`, `plr.h` | `flt_update`, `hud_phase_events`, `hud_update`, `evt_run`, `flt_check_end`, `plr_land`, `plr_crash` | the HUD, the player, `evt_run` (does nothing unless `flt_phase & ~0x83` is 0: phases 1 and 2), the camera, sound cues |
| The clocks: `sys_frame_count` (steps of the mode, stopped while paused), `sys_paused` | `sys.h` | `flt_frame` | the AI's timers, the HUD's clock and fuel, the debriefing log, the respawns |
| The random numbers: one seed, `rand_seed`, `rand` (`libapi.c`) | | `rand`; `srand` only from `hud_draw_radar`, while paused and jammed | the AI's choices (most calls, `ai_orders.c`), effects, rain and stars, the demo's choice of aircraft (`sys_load_demo`), mission 13's set-up. Every draw moves the sequence for all |
| The targeting records: `tgt_records`, one per actor slot (`Actor.tgt`) | `tgt.h` | `tgt.c`, `ai_update` (bearing to the player every 16 steps), `hud_update` (the player's target) | the AI, the HUD's markers, the debriefing log (who killed whom) |
| The map objects: `map_objs`, 24 records | `map.h` | `flt_init_map_objs`, `evt_set_map_obj` and event 9, `flt_update` (riders), missions 0x19 and 0x21 | the ground's drawing, `col_test_world` |
| The game state: `game_state`, at `0x80010000` | `sys.h`, `include/structs.h` | the menus (mission, aircraft, level), the flight (results, log) | every scene; `dat01` reads its movie number from it |
| The scratchpad | `structs.h`: `GameScratch`, `Scratch3F24` | each pass, overlaid | ([`port.md`](port.md)) |
| `hud_target_screen_dist` | `hud.h` | `hud_update_targets` (from the draw) | `plr_steer_2axis`: the player's steering uses what the HUD measured the step before |
| The loaded parts: `sys_parts[14]` | `sys.h` | `sys_load_pack` | each scene's set-up |
| The heap: `sys_heap`, `sys_heap_used` | `sys.h` | `sys_heap_alloc` (`font_kanji.c`), each set-up | |

### An actor's flags

`Actor.flags` (word 0) and the same word of the player's `PS`, by the code
that sets and tests each bit. Bits not listed are not understood.

| Bit | Meaning | Set or tested by |
|---|---|---|
| `0x1`, `0x2` | aircraft, surface unit | `obj_init_placed` from the placement's kind; `ai_update` picks `ai_air_update` or `ai_surface_update` |
| `0x20` | hidden beyond `tgt_detect_range` (inferred from the range's comment); set for aircraft classes 2 and 4 and the player's aircraft 9, 14, 15 and 23 | `obj_init_aircraft`, `flt_init_mission` |
| `0x10` | the player may pick it as a target (the HUD's cycle list); cleared for the player's side and behaviours 10-14, and on death (`0x890`) | `obj_init_placed`, `hud_update_targets` |
| `0x40` | a combatant; AI targeting needs `0x140` (`tgt_find_nearest`), the HUD's automatic pick an enemy with `0x20040` on screen; cleared with `0x80` for behaviours 5-9 | `obj_init_placed`, `tgt_find_nearest`, `hud_update_targets` |
| `0x80` | listed by the HUD with a box (`hud_update_targets` tests `0x180`); cleared for behaviours 5-9 and on death | `obj_init_placed`, `hud_update_targets` |
| `0x100` | in use | everything |
| `0x200` | awake: its AI runs | `flt_frame` (near the player), events 0, `ai_update` (asleep again when far, AI modes 1 and 3) |
| `0x400` | drawn | `obj_init_placed` (no model: off) |
| `0x800` | a mission target: the mission is accomplished when none is left | `obj_init_placed` (placement byte `0xF` = 4, 9, 14 or 19), event 8 clears it, `death_update` clears it |
| `0x1000`, `0x2000` | hit this step by a missile, by a round (one step only) | `flt_update` |
| `0x4000`, `0x8000` | the half-size of its collision box: none `0x20000`, then `0x40000`, `0x80000`, `0xC0000` | `obj_init_placed` (placement byte 2), `col_test_world` |
| `0x10000`, `0x20000`, `0x40000` | its side: the player's, the enemy's, a third; rounds and missiles pass their own side (`col_test_world`) | `obj_init_placed` from the placement's kind; the player's record has `0x10741` |
| `0x100000` | dying: its blast is done | `death_update` |
| `0x200000` | comes back `0x64` steps after its death sequence ends | `obj_respawn`, `flt_update`; set in missions 0x21 (slots 3-7) by `flt_init_mission` |
| `0x1000000` | a surface unit | `obj_init_placed` |
| `0x4000000` | its death sequence has fallen to the ground | `death_update` |
| `0x8000000` | solid: rounds and missiles hit its box (`col_test_world`) | `obj_init_placed` (placement byte 2, values 4-7) |

## The player's flight model

| | |
|---|---|
| Files | `plr_flight.c`; `flt_init_player` (`flt_main.c`); `plr_land` and `plr_m21_accomplished` (`fx_spawn.c`) |
| Main functions | `plr_update_attitude` (controls to rates and angles), `plr_steer_2axis` and `plr_steer_3axis` (the two control schemes), `plr_throttle`, `plr_thrust_accel`, `plr_thrust_brake`, `plr_thrust_idle`, `plr_speed_up`, `plr_speed_down`, `plr_speed_drift`, `plr_update_matrices` (attitude matrix, then velocity from the speed), `plr_update_ground` (height above the ground, ground contact, engine sound), `plr_crash` (phase 8), `plr_orbit_view` (phases 4 and 0x10), `plr_land` (phase 0x100) |
| Owns | `plr_actor` (`PS`, `0x3F8` bytes); the aircraft table `plr_ac_specs` (`PlrAcSpec`, one per aircraft) and the curves `plr_roll_ctl_yaw_tab` to `plr_drift_tab`, all from the flight pack's part 5 (`flt_link_data`); `plr_ac_flags_tbl` (in the executable: engines, gun barrels); `plr_land_flags`, `land_rect`, `plr_muzzle_flash`, `plr_shadow` |
| Reads | the controller: `pad_held`, `pad_pressed`, `pad_axes`, `pad_axis_mask`; `game_state->expert_ctrl` (which of the two attitude models runs, `plr_update_matrices`); `hud_target_screen_dist`; `map_ground_height` and `col_test_world`; `flt_phase`, `flt_mission_flags` |
| Writes | `plr_actor`: position, attitude, speed, controls, hit points (through damage, `flt_update`); `flt_phase` (8 when the hit points are gone, `flt_update`); the camera in the closing views; sounds |
| By phase (`flt_update`) | 2: `plr_update_ground` only. 1: attitude, matrices, gun, missiles, ground. 4 and 0x10: two more seconds of flight in phase 4, then `plr_orbit_view`. 8: `plr_crash`. 0x100: `plr_land` |

The player's guns and missiles are fired from `flt_update`, not from a
weapons unit: the gun accumulates `0x50` a step while held (`0x6E` for
the aircraft that alternate barrels) and fires a round at each `0x100`;
a missile goes on a press of its button when one is left and fewer than
`missile_rails` are in flight.

## The other actors: the AI

| | |
|---|---|
| Files | `ai_steer.c` (`ai_update`; the bearings `vec_bearing`, `vec_angles_to`; the steering helpers `mnv_bank_steer` to `mnv_roll_step`), `ai_air.c` (`ai_air_update`, `ai_fighter_step`, `ai_evasive_step`, `ai_scripted_update`, `ai_scripted_step`, `ai_surface_update`, `ai_surface_fire`, `ai_fire_ahead`, `death_update`), `ai_orders.c` (the death steps `death_*`, the manoeuvres `mnv_*` and the scripted behaviours `ai_bomb_point`, `ai_escort`, `ai_guard_point`, `ai_takeoff`, `ai_head_to` and the rest), `mnv_steps.c`, `ai_script.c` (`mnv_run_op`, `mnv_seq_*`, `ai_evade`, `ai_attack_maneuvers`, `ai_run_op`, `ai_script_step`), `ai_speed.c` (`ai_update_speed`), `pad_init.c` (`obj_deactivate_marked`, `obj_wake_all`), `obj_debris.c` |
| Owns | per actor: the `Actor` record from `0x88` on (AI mode `c88`, `mode`, class `ai_kind`, the state stack `a[6]`, the step words, script and manoeuvre positions, timers, goal); the mission's AI tables (`ai_ac_specs`, `ai_pilot_specs`, `ai_surface_specs`, `mnv_nodes`, `ai_script_nodes`, `death_specs`), linked from the mission block by `flt_link_mission` (`flt_init.c`); `ai_missile_kind_tbl` (executable) |
| Reads | `obj_table` (the player and each other), `tgt_records`, `Actor.ground_y` (set by `flt_update` from `map_tile_height`), `sys_frame_count` (timers; which step an actor looks at the player), `rand`, `flt_phase`, `flt_level` through the mission block chosen by level |
| Writes | the actor's motion (`obj_move`, `obj_turn`, `obj_velocity_from_angles`, `pad_read.c`); `tgt_records`; rounds and missiles (`wpn_spawn_bullet`, `wpn_spawn_missile` through `ai_fire_gun`, `ai_fire_missile`, `ai_fire_mounted_gun` in `tgt.c`); effects; radio messages (`hud_msg_post`, `hud_msg_post_wingman`, `hud_banner_post`) on deaths and hits; `game_state->events` bit 0 (the ace shot down); events through `evt_run` (below) |
| Per step | `ai_update`: AI mode 0 none; 1 and 3 sleep when far (`0xFFFF`, `0x88B8`). Then by flag 0: `ai_air_update` moves the aircraft by last step's velocity, then runs its mode: 0 start (to 3 when it has a script, `Actor.s98`, else 2); 1 dying (`death_update`); 2 by class (`ai_kind` 1 `ai_fighter_step`, 2-4 `ai_evasive_step` with the mounted gun for 3 and 4, 5 `ai_fire_ahead`); 3 scripted (`ai_scripted_update`, back to 2 when the script ends); then the speed (`ai_update_speed`) and the turns its step asked for. Surface units run `ai_surface_update` |

An aircraft's class comes from its `AiAcSpec.kind` (`obj_init_aircraft`):
0 to 0, 1 and 2 to 1, 3 and 4 to 2, then 5 to 9 to 3 to 7. Its manoeuvres
are a tree of `mnv_nodes` (a manoeuvre, a sequence, or a pick by the
step count's low byte); the pilot record (`AiPilotSpec`) names the
sequences for each situation (far, mid, near, shaking a pursuer, evading
a missile). A death is three stages picked by `death_specs` (`DeathSpec`):
a blast, a fall, a fire.

## Targeting

| | |
|---|---|
| Files | `tgt.c`; `tgt_frame` (`ai_script.c`); `tgt_rank_candidate` (`ai_air.c`) |
| Owns | `tgt_records` (`TgtRecord`, `0x58` bytes, one per placed actor plus two, allocated by `flt_init_mission`); the player's attacker list `tgt_player_attackers` and its candidates; `tgt_attacker_max` and the caps by distance (from the mission's `MissionInfo`); `tgt_detect_range` (by level: `0xDEA8`, `0x7530`, `0x4E20`); `tgt_flyby_obj` |
| Reads | `obj_table`, `flt_placement_count` |
| Writes | each record's target, pursuer and count of pursuers, the bearings and the grade (0 gun range, 1 missile range, 2-4 farther, `tgt_update`); `Actor.target` |
| Shared | `hud_update` sets the player's target each frame from the draw (`tgt_clear_player_target`, `tgt_set_player_target`, `tgt_update_player`); the debriefing log takes the killer from the dead actor's record (`debrief_log_kill`) |

At most `tgt_attacker_max` actors attack the player at once: `tgt_frame`
rebuilds the list each step from the candidates that ranked themselves
the step before (tailing ones first).

## Weapons, collision and damage

| | |
|---|---|
| Files | `wpn_spawn_bullet`, `wpn_spawn_missile` (`fx_spawn.c`); the rounds and missiles are stepped in `flt_update` (`plr_flight.c`); `col_find_obj`, `col_find_obj_swept`, `col_test_world`, `map_tile_height`, `map_ground_height`, `vec_local_angles` (`flt_main.c`); the AI's firing in `tgt.c` |
| Owns | `wpn_bullets` (64 `Bullet`), `wpn_missiles` (16 `Missile`), the missile's two models (`wpn_missile_model_far`, `_near`, from part 5) |
| Reads | `obj_table` (boxes, hit points, sides), `map_objs`, the ground (`map_cells`, `map_models`, the height parts 3 and 4), `col_tile_kind1_end` and `col_tile_kind2_end` (from the mission's environment part), `flt_mission_flags` `0x400` (a cell without a ground model counts as ground, result 2) |
| Writes | `Actor.hp`: a round takes 7 (10 for a round with flag `0x40`), a missile the low 7 bits of its `damage`; flags `0x1000` and `0x2000`; the kill camera (`cam_start_kill_view`); `plr_view_target`; explosions, debris and sounds; vibration when the player is hit |

`col_test_world` returns 0 clear; 1 and 2 two classes of ground cell, by
the cell's number against the environment part's two thresholds (what the
classes are is not established; the rounds and missiles pick their
explosion by them); 3 a map object, an actor's box or any other ground. A missile homes between its `guide_from` and `guide_until` ages,
turning at most 7 angle units a step, and is stepped before the actors
move, so it aims at where its target was at the end of the step before.

## Effects

| | |
|---|---|
| Files | `fx_spawn.c`: `fx_spawn_smoke`, `fx_spawn_explosion`, `fx_spawn_shadow`, `fx_spawn_debris`, `fx_sprite_update`, `fx_debris_update`, `plr_muzzle_flash_init`; the death puffs and blasts in `ai_orders.c`; `hit_puffs`; `sky_rain_update` (`plr_flight.c`); drawn by `obj_draw_sprites`, `obj_draw_all`, `obj_draw_lines` (`flt_main.c`) |
| Owns | `fx_sprites` (32 `FxSprite`: smoke, explosion, the shadow), `fx_debris` (64 `FxDebris`), `plr_muzzle_flash` (2), `sky_rain` (128 `RainDrop`), `sky_stars` |
| Reads | `rand`, `col_test_world` (debris bursting on the ground) |
| Writes | the replay's effect records while `replay_recording` |

## The camera

| | |
|---|---|
| Files | `fx_spawn.c`: `cam_follow`, `cam_circle`, `cam_start_kill_view`, `cam_mode_next` (not called); `cam_init` (`flt_main.c`); the closing views in `plr_orbit_view`, `plr_crash`, `plr_land`; the replay's `demo_replay_camera` (`hud_init.c`) |
| Owns | `cam_obj` (`CamObj`: a motion state and its matrices), `cam_mode` (0 free, set by others; 1 cockpit; 2 behind; 3 the kill view), `cam_mode_saved`, `cam_target`, `cam_kill_time`, `cam_circle_*` |
| Reads | `obj_table[cam_target]`, `pad_pressed` (the view button toggles 1 and 2 in `flt_update`; any of `0x1F00` ends the kill view) |
| Writes | `cam_obj`, which the sky, the ground and the objects are drawn from; `map_high` (`flt_frame`, from its height) |

`cam_follow` runs from `flt_draw`, not from the step: the view is placed
again from the watched actor's pose each frame, with nothing kept between
frames. The menus' camera (`cam_view`, `menu_cam`) is another object
(`menu.h`).

## The HUD and the radio

| | |
|---|---|
| Files | `hud_init.c` (`hud_init`, `hud_init_state`, `hud_frame`), `hud_msg.c` (messages, banners, alerts, `hud_phase_events`, `hud_update`, `hud_update_readouts`), `hud_draw.c` (tapes, gunsight, map, radar), `hud_targets.c` (markers, lock, seeker, `hud_update_targets`), `flt_init.c` (`hud_init_gauges`, `hud_draw_gauges`: fuel, damage, missiles, time), `hud_range.c` (range classes) |
| Owns | `hud_data` (`HudData`: fuel, hit points, clock, time left, the radar's state, the warnings), the packet buffers (`HudPrims`, `RadarPrims` and the rest), `hud_flags`, the message state (`hud_msg_timer`, `hud_msg_queue_id`, priorities), the banner state, `hud_alert_counts`, the 17 mission message words `hud_msg4_frames` to `evt_radio_cue_last` (set per mission by `flt_init_mission`), the message and banner tables (`hud_msg_table`, `hud_msg_strings`, `hud_banner_strings`, from the flight pack's part 7) |
| Reads | `obj_table`, `tgt_records`, `wpn_missiles` (warnings, radar), `flt_mission_info` (clock, time limit, the height band, `radar_clear`), `game_state` (units, heading format), `flt_options` (the HUD and radio switches), the per-aircraft record of part 7 (lock ranges, seeker size, the fuel's seconds) |
| Writes | the phase (take-off to flying; failed when the fuel runs out or the player leaves the area; mission 0x19's times), `game_state->end_hp` and `end_time`, the player's target (`tgt_records[0]`), `hud_target_screen_dist`, the music cues (`cdq_stream_ctl`), sounds |

A radio message is an entry of `hud_msg_table` (four bytes: priority,
sound, string, the message that follows); `hud_msg_post` shows it unless
a higher one is showing and queues the follow-up. Banners
(`hud_banner_play`) are the large animated texts. Who posts what is code:
deaths (`death_update`), hits on the wingman, the alerts
(`hud_update_alerts`), the phases (`hud_phase_events`) and events 7 and
10.

## The mission runner

| | |
|---|---|
| Files | `flt_init.c` (`flt_init_mission`, `flt_link_mission`, `obj_init_placed`, `obj_init_aircraft`, `obj_init_surface`, `flt_init_map_objs`, `flt_get_point`, `obj_respawn`), `ai_script.c` (`evt_run` and its actions, `ai_run_op`, `ai_script_step`), `flt_check_end` (`flt_main.c`), `hud_phase_events` (`hud_msg.c`), the end tests in `flt_update` |
| Owns | the mission block's tables (`flt_placements`, `flt_points`, `evt_table`, `flt_mission_info`, the map object tables) and counts; `flt_mission`, `flt_mission_flags`, `flt_level`, `flt_phase` and its times, `flt_ending`, `flt_end_phase`, `flt_start_locked`, `flt_wingman_obj`, `flt_ace_obj`; the goal and fail masks (`evt_goal_mask`, `evt_fail_mask`, statics of `ai_script.c`) |
| Reads | `game_state` (level, aircraft, wingman, aces), `sys_parts[4]` and `[8]` |
| Writes | the actors' set-up; `game_state->killers` and `log` (cleared), `ok`, `events`; the music list (`cdq_set_stream_list`); `sys_mode_done`, `sys_next_mode` (3: back to the menus) |

[`missions.md`](missions.md) has the data, the events and the phases.

## Scoring and the debriefing

| | |
|---|---|
| Files | in the flight: `debrief_log_init`, `debrief_log_track`, `debrief_log_kill` (`ai_script.c`); in the menus: `debrief.c` (`debrief_*`, `rank_*`), `dmgcost.c` (`dmgcost_*`, the repair cost screen) |
| Owns | the log in `game_state->log` (`0x800` bytes of `DebriefLogEntry` words: the player's place every 120 steps, each kill with its place, time and type) and `game_state->killers` (who shot each actor); in the menus the tables in the executable: `debrief_points_tbl` (points per target type), `debrief_mission_points_tbl`, `rank_thresholds` (20), the bonus aircraft tables |
| Reads | `game_state` (`end_time`, `end_hp`, `events`, `mission`, `flags` `0x400` free mission), `save_slot_rec` |
| Writes | `save_slot_rec` (money, points, stage, aircraft, kills, times: `debrief_commit_campaign`), `save_sys_rec` (cleared missions, best times, totals: `debrief_commit_records`), `msel_branch` (`debrief_check_branch`) |

The kill's type is the actor's `s8E`, from its placement record; that type
indexes the points and the credits. The flight writes nothing else for
the debriefing.

## Sound and music

| | |
|---|---|
| Files | `font_print.c` (`snd_init`, `snd_play`, `snd_play_note`, `snd_update`, `snd_set_volume`, `snd_stop_all`, voices), `snd_play_at`, `snd_pan_1c_at` (`flt_main.c`: by distance and side); the CD streams in `cd_queue.c` and `cd_loader.c` (`cdq_set_stream_list`, `cdq_stream_ctl`, `cdld_stream_step`, `cdvol_*`) |
| Owns | `snd_table` (139 `SndEntry`, in the executable), the 24 voices, `snd_se_volume`, `snd_cd_volume`, `snd_mono`; the stream list `cdq_list` |
| Reads | `sys_paused` (lowers the volume), the listener (the player) for the panned sounds |
| Writes | the SPU; the CD-ROM drive's XA playback |

The flight's music is a list of nine streams set by `flt_init_mission`;
later code asks for one of them by its place in the list (below and
[`missions.md`](missions.md)).

## The ground and the sky

| | |
|---|---|
| Files | `flt_main.c`: `map_draw`, `map_find_rows`, `map_draw_*`, `map_subdiv_*`, `map_draw_objs`, `map_draw_rows_high`, `sky_init`, `sky_draw`, `flt_load_env`, `flt_init_fog_cluts`, `fog_clut_fade` (`font_kanji.c`); the models' drawing `mdl_draw_*`, `obj_draw_all` |
| Owns | `map_cells`, `map_models`, `map_high_models`, `map_objs`, `map_scroll_x`, `map_scroll_z`, `map_high`; the sky's colours (`sky_top_*`, `sky_mid_*`, `fog_*`, `flt_clear_*` from the environment part; `sky_high_colors` in the executable) and packets; `obj_model_lods` |
| Reads | `cam_obj`, `flt_mission_flags` (stars, rain, the high sky's palette, the earth's curve) |
| Writes | the ordering tables only, and the scratchpad |

## The controller

| | |
|---|---|
| Files | `pad_read.c` (`pad_read`, `pad_scale_axes`, `pad_vib_*`), `pad_init.c` (`pad_init`, `pad_decode_all`, `pad_set_act`), the key configuration in `keycfg.c` |
| Owns | `pad_held`, `pad_pressed`, `pad_raw*`, `pad_repeat`, `pad_axes[4]` (throttle, pitch, roll, yaw), `pad_type`, the four `PadCfg` configurations |
| Shared | read by the player, the camera, the pause, `flt_check_end`; the configurations are saved in `SaveSys` |

## The replay and the demo

The flight records one `Rec24` record a step for the player and up to 47
more for rounds, missiles, nearby actors and map objects
(`flt_frame`, `flt_update`), into `replay_fx_buf`, a ring of
`replay_capacity` steps sized from the heap left (`flt_init`). Phase 0x40
plays it back (`demo_replay_load_frame`, `demo_replay_camera`). Mode 5
(`demo_main.c`, `demo_init.c`) plays a recording from the disc through the
same reader: the title's demonstration and the attract runs after the
ending ([`formats.md`](formats.md), "Flight packs").

## Outside the flight

| System | Files |
|---|---|
| Start-up, heap, loading, fonts | `font_print.c` (`sys_init_hw`, `font_init`, `font_print`), `font_kanji.c` (`sys_heap_alloc`, `sys_load_tim`, the Kanji ROM glyphs), `sys_load.c`, `sys_exec.c`, `cd_loader.c`, `cd_queue.c` |
| Display slots, debug windows | `disp_slots_init.c`, `disp_slot.c`, `debug_menu.c`, `debug_info.c` |
| Title, options, key configuration | `title_main.c`, `title_screens.c`, `title_init.c`, `keycfg.c`, `card_event.c` |
| Memory card and saves | `card_event.c` (`card_*`), `save_card.c` (`save_*`), `menu_init.c` (`save_slot_*`, `save_sys_*`), `brief_main.c` (`save_write_slot`, `save_load_slot`) |
| Menus: mission select, briefing, shop, aircraft select, records | `save_card.c` (`menu_run`, the model viewer, the sound test), `menu_init.c` (`menu_init*`, `menu_entry_ids`), `menu_page.c`, `menu_text.c`, `menu_widgets.c`, `win_anim.c`, `menu_select.c` (`msel_*`, `shop_*`, `rec_*`), `brief_main.c` (`brief_*`, `sup_*`, `acsel_*`, `mmdl_*` menu models, `cam_*` menu camera) |
| Debriefing and ranks | `debrief.c`, `dmgcost.c` |
| Demo | `demo_main.c`, `demo_init.c`, `demo_replay.c` |
| Movies | `dat01` ([`dat01.md`](dat01.md), [`formats.md`](formats.md)) |
