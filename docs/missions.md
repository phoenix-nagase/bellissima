# How a mission is defined

A mission is part data, part code. The data is one part of a flight pack
(the mission block) plus a few bytes and tables elsewhere; the code is
the same for every mission except where it tests the mission's number.
The file layouts are in [`formats.md`](formats.md), the systems that run
a mission in [`modules.md`](modules.md).

## Two numbers

| Number | Where | Range | Used by |
|---|---|---|---|
| `game_state->mission` | set by the menus | 0 on | the menus, the debriefing, `sys_load_flight` (which flight pack) |
| `flt_mission` | byte 3 of the flight pack's environment part (`flt_init`) | 1 on | everything in the flight: `mission_flags_tbl`, the per-mission code, the music |

On the USA disc `flt_mission` is `game_state->mission + 1` in every
flight pack. `sys_load_flight` has no case for `game_state->mission` 13,
17 and 19, which take the first mission's packs; the menus never pick
them (`msel_stage_missions`, below), so `flt_mission` 14, 18 and 20 never
occur. Below, a mission's number is `flt_mission` unless said.

## Which mission is flown

The campaign is a list of stages (`save_slot_rec->stage`, at most
`0x14`). `msel_stage_missions` (`debrief.c`) gives a stage's one or two
missions from `msel_stage_first_mission` (in the executable):

- a second choice at four stages when the last debriefing set
  `msel_branch`, and always at one stage;
- an alternate route (`game_state->alt_route`) that replaces the missions
  of three stages.

`debrief_check_branch` sets `msel_branch` after five missions
(`game_state->mission` 2, 5, 8, 21, 23), each by a count of kills of a
kind the debriefing tallied. The briefing entry (6 to 29) follows the
stage and the route (`menu_entry_ids`, `menu_init.c`). The difficulty level is `game_state->level`
(`flt_level`, 0 to 2).

## What is data

| What | Where | Read by |
|---|---|---|
| The ground, the map, the models, the textures | flight pack parts 0, 1, 3, 4, 8, 9 | `flt_link_data`, `flt_init_objects` |
| The sky's colours, the fog, the two ground classes, the mission number | flight pack part 6 | `flt_init`, `flt_load_env` |
| The actors, their AI, their scripts, the events, the settings, the map objects | flight pack part 2, the mission block (below), one per level | `flt_init_mission` (`flt_init.c`) |
| The radio's texts and the message chain | flight pack part 7, the same in every mission | `hud_init`, `hud_msg_post` |
| The mission's extra sound samples | flight pack part 10 | `snd_upload_extra` |
| The mission's flags (weather, stars, landing, special rules) | `mission_flags_tbl[34]` in the executable (`flt_main.c`) | `flt_init` into `flt_mission_flags` |
| The music | two tables of 34 stream numbers in the executable (`flt_init_mission`) | `cdq_set_stream_list` |
| Points, rewards, targets for the debriefing | the executable (`menu_init_tables`, `brief_main.c`): `debrief_points_tbl`, `debrief_mission_points_tbl`, `menu_mission_reward_tbl`, `menu_mission_target_tbl` | `debrief.c` |
| The briefing (map, text, points shown) | entries 6 to 29 | `menu_init_mission`, `brief_*` |

Only the mission block differs between a mission's three levels; the
level also sets `tgt_detect_range` (`flt_init_mission`).

## The mission block

A `Reloc` (flight pack part 2): a word, then twelve offsets, each to a
section that starts with a count (except section 9) and then the records.
The record sizes below were checked against every mission block on the
USA disc. The types are in
[`include/dat00/structs.h`](../include/dat00/structs.h).

| # | Section | Record | Size | Global |
|---|---|---|---|---|
| 0 | placements | `Placement` | `0x14` | `flt_placements`, `flt_placement_count` |
| 1 | points | `FltPoint` | `0x14` | `flt_points` |
| 2 | death sequences | `DeathSpec` | 8 | `death_specs` |
| 3 | pilots | `AiPilotSpec` | `0x1C` | `ai_pilot_specs` |
| 4 | surface weapons | `AiSurfaceSpec` | `0x24` | `ai_surface_specs` |
| 5 | aircraft | `AiAcSpec` | `0x34` | `ai_ac_specs` |
| 6 | manoeuvres | `MnvNode` | `0x1C` | `mnv_nodes` |
| 7 | scripts | 24 bytes | 24 | `ai_script_nodes` |
| 8 | events | `EvtEntry` | 12 | `evt_table` |
| 9 | settings | `MissionInfo` | `0x50`, no count | `flt_mission_info` |
| 10 | map object kinds | `MapObjKind` | 12 | `flt_map_obj_kinds` |
| 11 | map objects | `MapObjPlace` | 12 | `map_objs` (`flt_init_map_objs`) |

### Placements: the actors

`flt_init_mission` turns placement 0 into the player's start (its point)
and placements 1 to n-1 into actors in `obj_table` slots 2 to n
(`obj_init_placed`, then `obj_init_aircraft` or `obj_init_surface`).
Slot 1 is cleared. `game_state->killers` is reset for each.

| Field | Meaning |
|---|---|
| `kind` | aircraft (0, 1, 4, 7: flag `0x1`) or surface unit (2, 3, 5, 6, 8, 9: flag `0x2`); the side: 0-3 the player's (`0x10000`), 7-12 the enemy's (`0x20000`), the rest a third (`0x40000`) |
| `point`, `fA` | entries of the points section for the position and, for an aircraft, a second point |
| `parent` | when set, placed relative to that actor |
| `model`, `fB` | model set (`obj_model_lods`) |
| `spec` | the record in the aircraft or surface weapons section |
| `weapon` | the weapon |
| `hp` | hit points |
| `s8E` | the target type: what the debriefing logs, counts and pays for |
| `fD` | the death sequence (`DeathSpec`) |
| `f2` | the collision box's size and whether it is solid (flags `0x4000`, `0x8000`, `0x8000000`) |
| `fF` | 4, 9, 14 or 19: a mission target (flag `0x800`); the ranges 5-9, 10-14 and 15-19 also change flags `0xC0`, `0x10` and `0x4` (meaning unknown); `fF % 5` (`fF - 15` from 20) is kept in `s90` |
| `evt` | the event run when it dies (`0xFF` none) |
| `f12` | the first script node (`0xFF` none): scripted actors start in AI mode 3 |
| `f13` | the AI mode `c88`: 0 none, 2 active, 1 and 3 active but asleep when far from the player; 5 becomes 3 |

A point (`FltPoint`, `flt_get_point`) is of kind 0 (on the ground: its
height is filled in from `map_ground_height`), 1 (relative to an actor)
or 2 (absolute), with a position and angles.

### The settings: `MissionInfo`

| Offset | Field | Use |
|---|---|---|
| `0x00` | 32 bytes | not read |
| `0x20` | `clock_min` | the HUD clock's start |
| `0x24` | `time_limit_sec` | the time shown counting down and the time warning; it does not end the flight |
| `0x28` | `time_warn_sec`, `0x41` `time_warn_mode` | when and how the time warning shows |
| `0x30` | `band_top`, `band_bottom` | a height band `hud_frame` tests the player against (use unknown) |
| `0x40` | `f40` | unknown |
| `0x42` | `wingman_count`, `wingman_first` | the placed wingmen: the one `game_state->wingman_order` picks is woken and given the player's choice of wingman aircraft, the rest removed (`flt_wingman_obj`) |
| `0x44` | `ace_count`, `ace_first` | the same for the aces: the one at `game_state->aces_down` flies (`flt_ace_obj`) |
| `0x46` | `goals_needed`, `fails_needed` | how many goal and fail events end the mission (events 3 and 4) |
| `0x48` | `radar_clear` | the radar's state at the start; event 7 sets it |
| `0x49` | `attacker_max`, `attacker_cap[3]` | how many actors may attack the player at once, and caps at three distances (`tgt_frame`) |

## The AI's data

An aircraft's `AiAcSpec` gives its class, speeds, turn rates, guns and
missiles; its `AiPilotSpec` the manoeuvre sequences it uses for each
situation; both are per mission. The manoeuvres are a tree of `MnvNode`s
(an op, a sequence of nodes, or a random pick). A surface unit's
`AiSurfaceSpec` is its weapon's arcs, range and timing. Unscripted, an
aircraft fights by its class ([`modules.md`](modules.md), "The AI").

### Scripts

A script node (24 bytes, `ai_script_nodes`) is either an op (byte 0 = 0;
byte 1 the op; byte 2 an event; words for the op's arguments) or a list
(byte 0 = 1; byte 1 a count; then node numbers). `ai_script_step`
(`ai_script.c`) runs a list's ops one after the other, going down nested
lists; when an op ends with result 1 its event is run (`0xFF` none);
when the list ends the actor goes back to unscripted flight. The ops
(`ai_run_op`):

| Op | Behaviour | Op | Behaviour |
|---|---|---|---|
| 0 | wait | 10 | take off (second form) |
| 1 | turn and level | 11 | lift off |
| 2 | guard a point | 12 | vertical take-off |
| 3 | escort | 13 | head to a point |
| 4 | go to | 14 | sink |
| 5 | go to, levelling | 15 | loiter |
| 6 | engage | 16 | hold still |
| 7 | attack an actor | 17 | head to a point |
| 8 | bomb a point | 18 | vertical launch |
| 9 | take off | | |

## Events and triggers

An event (`EvtEntry`, `evt_run` in `ai_script.c`) is a group (byte 0 not 0:
a count and up to ten event numbers, run in turn) or an action:

| Kind | Action |
|---|---|
| 0 | wake actor `a` |
| 1 | stop actor `a`'s AI |
| 2 | damage actor `a` by `b` |
| 3 | add goal bits `a`: when `goals_needed` bits are set, the mission is accomplished (phase 4) |
| 4 | add fail bits: when `fails_needed` are set, it fails (phase `0x10`) |
| 5 | accomplished |
| 6 | failed |
| 7 | a radio message and the radar back (`radar_clear`) |
| 8 | actor `a` is no longer a mission target (flag `0x800` off) |
| 9 | map object `a` takes kind `b` (model and box): a building shown destroyed |
| 10 | start a queued chain of radio messages (the mission's `evt_radio_*` words) |
| 11 | switch the music to the second stream |

`evt_run` does nothing unless `flt_phase & ~0x83` is 0 (phases 1 and 2). There is no trigger
table: an event runs when an actor dies (`Placement.evt`, from
`death_update`) or when a script op ends (the node's byte 2). Anything
else that happens at a time or place is code.

## The radio

The texts and the message chain (each message names the one that
follows) are the same in every mission (flight pack part 7). What a
mission says is code:

- `death_update` and the hit code post messages when the wingman, the
  ace or an actor of the player's side is hit or killed;
- `hud_update_alerts` posts the warnings (missile, fuel, time, height);
- `hud_phase_events` posts the start and the ending;
- `flt_init_mission` sets, for missions 9, 12, 13, 17, 22, 25, 27, 31, 32
  and 33, the message words events 7 and 10 use (`evt_radio_msg_id`,
  `evt_radio_msg_count`, `evt_radio_cue` and the rest). Their message
  numbers differ by release (`USA_JPN`, `USA_FRG`, `USA_FRA_GER`).

## The weather and the sky

Per mission: the environment part's colours (the sky's top and middle,
the fog, the clear colour), and `mission_flags_tbl`:

| Bit | Effect |
|---|---|
| `0x7` | which of the eight high-sky palettes (`sky_high_colors`) |
| `0x100` | landing offered at the end |
| `0x200` | the landing's variant (a box that crashes) |
| `0x400` | no earth curve; a cell without ground counts as ground; a lower ceiling (used with mission 6) |
| `0x800` | dark: lower light, fading |
| `0x1000` | height warnings (missions 6 and `0x10` test the player's height) |
| `0x4000` | the closing orbit's distance squared |
| `0x8000` | no sky drawn |
| `0x10000` | storm: rain, lightning, thunder |
| `0x40000`, `0x80000`, `0x100000`, `0x200000` | stars: low, high, more of them, all low |
| `0x400000` | the fog's fade case |
| `0x800000` | no replay: the flight ends at once |

## The phases and the end

`flt_phase` (`flt_main.c`, `plr_flight.c`, `hud_msg.c`):

| Phase | Meaning | Entered |
|---|---|---|
| 2 | the start | `flt_init_mission` |
| 1 | flying | `hud_phase_events` after `0x4C` steps (mission `0x10` also waits for a height) |
| 4 | accomplished | `flt_update`: no actor with flag `0x800` left in phase 1; events 3 and 5; mission `0x21` when slot 2 dies |
| 8 | shot down | `flt_update`: the player's hit points at 0 or below |
| `0x10` | failed | `hud_update`: the fuel is gone; `hud_phase_events`: the player is out of the area (beyond `0x95000` on either axis), mission `0x19` after `0x20D0` steps (`0x1B58` in the PAL releases); events 4 and 6 |
| `0x40` | the replay | after the closing view |
| `0x100` | landing | offered in phase 4 when flag `0x100` is set; `plr_land` |

The fuel is the time limit that ends a flight: the HUD block gives each
aircraft a number of seconds, and `hud_update` fails the mission when it
runs out. After phases 4, 8 and `0x10`, `plr_orbit_view` or `plr_crash`
runs the closing view, `hud_phase_events` posts the result and picks the
music (stream 2 accomplished, 3 failed or crashed, 4 to 6 the landing),
and sets `game_state->end_hp` and `end_time`. `flt_check_end` returns to
the menus (mode 3) on START or when the closing view ends.

`game_state->ok` is set at the start and cleared when the flight ends in
phase 8 or `0x10` (unless landed, `tgt_frame`) and by events 4 and 6.
Back in the menus (`menu_init` in `save_card.c`, `menu_init_result_state` in
`menu_init.c`) an accomplished mission opens the debriefing
(`debrief_frame`); otherwise the menus open on the repair bill
(`dmgcost_frame`) and load the briefing entries with `menu_entry_ids(..,
0)` instead of 1, which reads as another try at the same stage
(inferred). At stage `0x13`, a flight ended with `ok` clear and
`game_state->events` bit 1 set (mission `0x20`'s ending through event 6,
`evt_end_mission`) runs the ending movie (`dat01`) instead.

## Scoring

The flight keeps a log in `game_state->log` (`debrief_log_*`, `ai_script.c`):
the player's position every 120 steps, and each kill with its place,
time and type (the placement's `s8E`) and whether the player made it
(`game_state->killers`). The debriefing (`debrief.c`) replays the log on
the map and then:

- `debrief_tally_log`, `debrief_add_kill`: counts the kills by type and
  sums their credits (the type's value from the executable's tables);
- `debrief_kill_points`: a kill's points, the type's points times 1.5, 2
  or 2.5 by bits of the log word; the ace (type `0x5B`) has its own;
- `debrief_sum_credit`: the credits plus the mission's reward, less the
  wingman's pay and the repairs;
- `debrief_add_points`: the kill points plus the mission's points go to
  the campaign's points, which set the rank (`rank_from_points`, 20
  thresholds);
- `debrief_check_branch`, `debrief_check_unlocks`: the next stage's
  choice, bonus aircraft;
- `debrief_commit_campaign`, `debrief_commit_records`: into the save
  records (money capped at 9999990).

A free mission (`game_state->flags & 0x400`) keeps records but no
campaign.

## Per-mission code

Every test of a mission's number in the flight, by file:

| File | Missions | What |
|---|---|---|
| `flt_init.c` (`flt_init_mission`) | 9, 12, 13, 17, 22, 25, 27, 31, 32, 33 | radio words; 13 marks one of eight actors, picked at random; `0x21` makes slots 3-7 come back after death |
| `flt_init.c` (`flt_init_mission`) | all | the nine music streams: the mission's own two (tables `a` and `b`), then fixed ones for the end, the landing and the endings of `0x1F` and `0x21` |
| `flt_main.c` | 6, `0x10`, `0x18`, `0x19`, `0x1E`, `0x21` | ceiling, the start's height test, map objects (`flt_init_objects`), collisions (`col_test_world`), Japan's texture strip |
| `plr_flight.c` | 8, `0x17`, `0x19`, `0x1F`, `0x20`, `0x21` | moving models, the end at a time, the special endings |
| `fx_spawn.c` | `0xF`, `0x18`, `0x1A`, `0x1E` (`plr_land_mission_ids`) | the landing missions |
| `hud_msg.c`, `hud_draw.c`, `hud_init.c` | 6, `0x10`, `0x19`, `0x1F`, `0x20`, `0x21` | warnings, messages at the end, the readouts |
| `ai_air.c`, `ai_script.c` | `0x20`, `0x21` | deaths and events with a special ending |

## Mission 1, end to end

`game_state->mission` 0, level 0: flight pack entry 78 (`flt_mission`
1), briefing entry 6.

1. **Menus.** `menu_entry_ids` loads entries 6 and the aircraft set; the
   briefing shows the map and text; the player picks an aircraft
   (`game_state->aircraft`).
2. **Load.** `sys_load_mode(4)` → `sys_load_flight`: entry `30 +
   aircraft` into `sys_parts[0]`, entry 54 (no wingman) into `[1]`,
   entry 78 into `[2]` to `[12]`; the TIM packs are uploaded, the
   mission's sound part is empty.
3. **Set-up.** `flt_init` reads `flt_mission` 1 from part 6 and
   `mission_flags_tbl[1]`, which is 0: no stars, no storm, no landing,
   the first high-sky palette. `flt_link_data`, `flt_init_objects`,
   `flt_init_player`, then `flt_init_mission`: no radio words for
   mission 1; the music list's first stream from tables `a` and `b`.
4. **The actors.** 24 placements: the player's start, then 23 actors.
   - four enemy aircraft (kind 7) with no script, which fight as their
     class says;
   - four enemy bombers (kind 7, `fF` 4: the mission's targets), each
     running script node 0 or 1, a single op 8 (bomb a point) whose
     event is 13 or 14;
   - thirteen friendly surface units (kind 2), each with a death event
     from 16 to 28;
   - one scripted actor running a list of two op-17 nodes (head to a
     point), and one placed relative to it (`parent`).
5. **Events.** Events 13 and 14 are groups of events 0 to 12, each of
   which damages one of the thirteen surface units (kind 2): a bomber
   that reaches its point damages the base. Events 16 to 28 are kind 9:
   when a surface unit dies its map object takes another kind, a
   destroyed building. No event of kind 3 to 6 is used.
6. **Settings.** `MissionInfo`: the clock at 0 minutes, a 900-second
   limit shown, `goals_needed` and `fails_needed` 99 (never reached), the
   radar clear, at most two attackers, no wingman, no ace.
7. **Flight.** Phase 2, then phase 1 after `0x4C` steps. The bombers fly
   their scripts; the fighters attack the player, two at a time.
8. **End.** In phase 1 `flt_update` finds no actor with flag `0x800` left
   once the four bombers are down: phase 4, the orbit view, stream 2, the
   result. Otherwise it fails: the fuel runs out (the aircraft's seconds
   from the HUD block) or the player leaves the area, phase `0x10`; or
   the player is shot down, phase 8.
9. **Debriefing.** The log gives the kills by type; points, credits and
   the rank follow; `game_state->mission` 0 sets no branch; the save
   records take the result and the next stage.

## Unknown

- `MissionInfo.f40`, `band_top` and `band_bottom`; the 32 bytes at its
  start.
- `Placement.fA`, `fB` and `f2` beyond what the code that reads them
  shows; the flag bits `0x4`, `0x10`, `0x40` and `0x80` that `fF`
  changes.
- Why `sys_load_flight` has packs for no `game_state->mission` 13, 17
  and 19.
- The briefing entries' parts beyond the briefing blocks and their
  `BriefPoint` records.
