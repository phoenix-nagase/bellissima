# dat00, the game

Entry 0 of `ACE2.DAT` is the game itself: a PS-X EXE that loads at
`0x80018000` (`0xA0000` bytes, entry `0x8001BF2C`), with its own crt0, `$gp`
and copy of the SDK. Entry 1 `Exec`s it (`docs/disc.md`).

```
0x80018000  +0x00000   read-only data, per object
0x8001BF24  +0x03F24   code: the game, 0x856B8 bytes
0x8009D5DC  +0x855DC   code: the SDK, 0xD298 bytes
0x800AA874  +0x92874   writable data
0x800B7088  +0x9F088   .sdata ($gp points here)
0x800B7930             .sbss: zeroed by crt0 from here to 0x801F7FB8
0x800B7C58             small common variables
0x800B8780             .bss, then common variables from about 0x800BBFC0
```

The `.sdata` and the start of `.sbss` are inside the image; the rest is beyond
its end.

## Data in link order

As in the boot module, each section is the objects' contributions in link
order, so the data says which functions share an object:

- `.sbss` holds only file-scope and function-scope statics: under GCC 2.7.2 an
  uninitialised global is common, and an initialised one goes to `.sdata`.
  A static is used only by its own unit, so the functions that use one are in
  one unit, and since units' statics are in link order, a static placed after
  another but used by an earlier function puts everything between in one unit.
- String literals are local to their unit too, and the compiler shares one
  copy per unit. The same string twice means two units.
- Under a non-zero `-G` a unit's jump tables come after all its other
  read-only data, in function order (the compiler defers the function bodies,
  and the tables with them). So read-only data that follows a jump table
  belongs to a later unit.

- The compiler aligns each jump table to 8 bytes from the start of its
  object's read-only data, and an object's data starts on any multiple of 4.
  So two tables at different addresses mod 8 are in different units, as are
  two with unneeded padding between them.
- Read-only data that no code names but a pointer array in `.data` does (the
  strings of a `char *names[]`) is still some object's: found after a jump
  table, it starts a new unit like any other data.

These give intervals that must be one unit and pairs that must be two.
`tools/analysis/units.py` combines them and prints, for each pair, the places
left for the boundary between; `--plan` lists the stretches of jump tables
and the boundary after each. A boundary is taken as found only where exactly
one place is left. Most of the game's 1,000 functions touch no unit-local
data and are not constrained either way, so most pairs leave a range: the
boundary is somewhere among functions that could be on either side of it.

## Small data

The game makes 8,835 `$gp`-relative loads and stores, to 767 addresses from
`0x800B7090` to `0x800B8778`; the SDK makes none. Every
stretch of the game code uses `$gp`, so it was all built with a non-zero
threshold, and the threshold is 8:

- GCC 2.7.2 puts a string constant no larger than `-G` in `.sdata`. The game's
  literals in `.sdata` are 2 to 8 bytes with the terminator (16 of exactly 8:
  `Defense`, `F/A-18E`, `HANGMEN`); those in `.rodata` are 9 bytes and up.
- Functions that use both have the 8-byte string in `.sdata` and a 9-byte one
  in `.rodata`.
- Every `$gp` access is a scalar load or store; none takes an address or
  indexes, so nothing larger than a word pair is reached through `$gp`.

`&var` of a small variable is `lui`/`addiu`, not `$gp`-relative, and some small
variables are read with `lui`/`lw` from units that otherwise use `$gp`
(`0x800B71A8`, 259 reads): those units declared them without a size.

## Units

A function with a `switch` can be converted only when its C file owns the
read-only data its jump table lands in, and a file can own one contiguous
slice (`docs/workflow.md`, "Converting a switch"). The game's jump tables lie
in 22 stretches: runs of tables with nothing but padding between them, each
table a multiple of 8 bytes from the first. A stretch is one object's tables,
or those of neighbouring objects that happen to line up; between two
stretches there is always an object boundary. The game code is cut so that
every stretch has a file of its own:

- Where the evidence leaves one place for the boundary between two
  stretches, the units meet there.
- Where it leaves a range, the unit before ends at the first place the
  boundary can be and the unit after starts at the last. The functions
  between are a file of their own, marked *between* below. Nothing ties them
  to either neighbour: each belongs to the unit before, the unit after, or an
  object of its own, and the build cannot tell (they compile the same in any
  file). They are not a translation unit and their two edges are limits of
  what is known, not boundaries found.

So a file is still coarse: it starts and ends on a real boundary or on the
limit of one, and may hold several objects.

| Unit | Range | Functions | Owns tables at | Its start |
|---|---|---|---|---|
| `flt_main.c` | `0x8001BF24`-`0x8002B970` | 62 | `0x80018068` | start of code: an empty function, then crt0 |
| `plr_flight.c` | `0x8002B970`-`0x80031078` | 19 | | *between*: the tables at `0x80018068` (`flt_draw`) and `0x8001807C` (`plr_m21_accomplished`) differ mod 8 |
| `19078.c` | `0x80031078`-`0x80034968` | 15 | `0x8001807C`-`0x80018180` | last place for the boundary above |
| `demo_replay.c` | `0x80034968`-`0x80034EC8` | 1 | `0x80018180` | found: `plr_land`'s table ends at `0x80018180`, not a multiple of 8 from `0x8001807C`, and `demo_replay_load_frame`'s follows unpadded; the two functions are adjacent |
| `1CEC8.c` | `0x80034EC8`-`0x80035F40` | 6 | | *between*: the table at `0x80018180` is followed by constants of `hud_update` (`0x800181A4`) |
| `hud_msg.c` | `0x80035F40`-`0x8003A8B0` | 19 | `0x80018224`-`0x8001825C` | one unit from here to its end by its interleaved `.sbss` statics (`0x800B7940`-`0x800B7998`) |
| `hud_draw.c` | `0x8003A8B0`-`0x80041FF4` | 12 | `0x800182B4`-`0x80018314` | found: the table at `0x80018244` is followed by data of `hud_init_prims`, and everything before is one unit |
| `29FF4.c` | `0x80041FF4`-`0x80042064` | 2 | | *between*: the table at `0x800182D4` (`hud_draw_radar`) is followed by constants of `hud_update_targets` (`0x80018314`) |
| `hud_targets.c` | `0x80042064`-`0x80044F84` | 8 | | `hud_init_markers` to `hud_update_targets` share `.sbss` statics (`0x800B79D0`-`0x800B79F4`); the object's read-only data is `hud_update_targets`'s table of message ids (`0x80018314`), and all of the old unit's `.data` and `.sdata` are its own |
| `2CF84.c` | `0x80044F84`-`0x80047C60` | 12 | `0x80018420`-`0x800184E4` | found: the tables are 8-aligned from `hud_init_gauges`'s constants (`0x80018330`) and not from the message-id table before them, which `hud_update_targets`, the function before, reads |
| `ai_air.c` | `0x80047C60`-`0x8004B634` | 20 | `0x8001850C`-`0x80018590` | found: one object from `ai_set_state` to `ai_surface_update`, which has `ai_set_state`, `obj_move_xz` and `obj_velocity_from_heading` expanded in place, the last two called by nothing ("Inline expansions" below). The table at `0x80018480` (`flt_init_mission`) is followed by constants of `death_update` (`0x800184E4`), so the object starts no earlier than `ai_set_state` |
| `33634.c` | `0x8004B634`-`0x8004DF98` | 17 | | *between*: the tables at `0x8001857C` (`ai_air_update`) and `0x80018590` (`mnv_loop_step`) differ mod 8 |
| `mnv_steps.c` | `0x8004DF98`-`0x80050488` | 9 | `0x80018590`-`0x800185FC` | last place for the boundary above |
| `obj_debris.c` | `0x80050488`-`0x80050640` | 1 | | *between*: the table at `0x800185E8` (`mnv_takeoff`) is followed by constants of `death_blast_puff` (`0x800185FC`) |
| `38640.c` | `0x80050640`-`0x80059B2C` | 65 | `0x800188B4`-`0x800189D0` | last place for the boundary above; the unit runs to `mnv_level_fire`, whose constant (`0x800188A4`) precedes its tables |
| `tgt.c` | `0x80059B2C`-`0x8005B670` | 25 | | *between*: the tables at `0x800189BC` (`ai_head_to_step`) and `0x800189D0` (`ai_update_speed`) differ mod 8 |
| `ai_speed.c` | `0x8005B670`-`0x8005C1E4` | 2 | `0x800189D0`-`0x80018A3C` | starts at `ai_step_speed` at the latest: nothing calls it and `ai_update_speed` has it expanded in place ("Inline expansions" below) |
| `441E4.c` | `0x8005C1E4`-`0x8005ECA4` | 33 | `0x80018A3C`-`0x80018B40` | found: `ai_update_speed`'s tables end at `0x80018A3C`, not a multiple of 8 from `0x800189D0`, and `mnv_run_op`'s follows unpadded; `debrief_log_init` on share `.sbss` statics with `evt_run`. It ends after `ai_script_step` at the earliest: that function has `ai_script_leaf`, `ai_script_next` and `ai_script_head` expanded in place, which nothing calls ("Inline expansions" below) |
| `46CA4.c` | `0x8005ECA4`-`0x8005F220` | 8 | | *between*: the table at `0x80018AF4` (`ai_run_op`) is followed by constants of `pad_read` (`0x80018B40`). `pad_init` to `pad_set_act` share `.bss` statics, so are in one object |
| `47220.c` | `0x8005F220`-`0x800617F0` | 28 | `0x80018B68` | `pad_vib_start` and `pad_read` share `.sbss` statics (`0x800B7A1C`) |
| `497F0.c` | `0x800617F0`-`0x80063A60` | 39 | | *between*: the table at `0x80018B68` (`font_printf`) is followed by a string of `sys_exec_load_and_run` (`0x80018C40`) |
| `sys_exec.c` | `0x80063A60`-`0x80063CA0` | 2 | `0x80018C50` | `sys_exec_load_done_cb` and `sys_exec_load_and_run` share a `.sbss` static (`0x800B7A28`) |
| `4BCA0.c` | `0x80063CA0`-`0x80065034` | 12 | | *between*: the tables at `0x80018C50` (`sys_exec_load_and_run`) and `0x80018C64` (`disp_init_slots`) differ mod 8 |
| `disp_slots_init.c` | `0x80065034`-`0x80065834` | 1 | `0x80018C64` | last place for the boundary above |
| `disp_slot.c` | `0x80065834`-`0x800665E0` | 4 | | *between*: the table at `0x80018C64` is followed by strings (`0x80018C8C`) that only the pointer array `dbg_menu_labels` reaches, and `dbg_menu_update`'s table follows those |
| `debug_menu.c` | `0x800665E0`-`0x8006728C` | 2 | `0x80018D24` | `dbg_menu_build` and `dbg_menu_update` share a `.bss` static (`0x800B8C48`) |
| `debug_info.c` | `0x8006728C`-`0x80067DA8` | 6 | | the table at `0x80018D24` is followed by the debug-print strings of `dbg_info_draw`, so a new object starts at `0x8006728C` or `0x800672A4`. Nothing decides between the two: the function between, `dbg_info_toggle_format`, is one statement on a common, and is placed here by subject (the info window's click handler). `game_state`'s word ends the unit's `.sdata` |
| `cd_loader.c` | `0x80067DA8`-`0x80068DC8` | 20 | `0x80018EAC` | the CD-ROM loader, twin of the boot module's `cd_loader.c`; starts on the same function |
| `cd_queue.c` | `0x80068DC8`-`0x80069B54` | 13 | `0x80018F08` | twin of `cd_queue.c`: three error strings twice, disjoint statics, read-only slices as in the boot module |
| `demo_main.c` | `0x80069B54`-`0x8006B6B0` | 6 | | the loader's last table is followed by later data. Ends before `demo_init` (`$gp` for `demo_input_seq`/`demo_flight_no`, which `demo_draw` reaches with `lui`; `docs/toolchain.md`); the boundary could as well be `0x8006B3CC` or `0x8006B5FC` |
| `demo_init.c` | `0x8006B6B0`-`0x8006C8C8` | 6 | | the boot module's next unit (`save_card.c`) starts on the twin of a function of the original `demo_main` unit, before it was split. The object defines `demo_mission_titles` and `demo_end_strings`, whose strings (`0x80018F1C`) are its read-only data |
| `sys_load.c` | `0x8006C8C8`-`0x8006DB4C` | 13 | `0x800190D0`-`0x800191C4` | the tables are 8-aligned from `loadscr_load`'s string (`0x800190C0`) and not from `demo_init`'s table strings before it, and `.sdata` has a second `""` for `loadscr_load`: a new object starts after `demo_init`, at one of the six function starts from `0x8006BF70` to `0x8006C8C8`. The five functions between reach no unit-local data and only `demo_init` calls them (nothing calls `demo_init_light`), so they are placed with it |
| `title_main.c` | `0x8006DB4C`-`0x800708E8` | 25 | | *between*: the table at `0x800191B0` (`sys_load_demo`) is followed by strings of `title_game_update` (`0x800191EC`), whose unit's tables start with `title_screen_update`'s |
| `title_screens.c` | `0x800708E8`-`0x80072F00` | 22 | `0x80019A5C`-`0x80019A94` | last place for the boundary above; its read-only data starts at `0x800191C4` with its tables' strings, the tables 8-aligned from there in every release |
| `5AF00.c` | `0x80072F00`-`0x80073D60` | 12 | | *between*: the table at `0x80019A7C` (`title_game_update`) is followed by strings of `opt_menu_update` (`0x80019BC8`), whose unit's tables start with `opt_update`'s |
| `keycfg.c` | `0x80073D60`-`0x800796E4` | 57 | `0x80019E74`-`0x80019F14` | last place for the boundary above |
| `616E4.c` | `0x800796E4`-`0x8007A720` | 13 | | *between*: the table at `0x80019EFC` (`gamecfg_update`) is followed by strings of `card_dir_count` (`0x80019F14`). `gamecfg_labels`, which only `gamecfg_draw_choice` and `gamecfg_draw_volume` read, is defined in `keycfg.c` (its literals are shared with that file's and lie before its jump tables), so the boundary is after `gamecfg_draw_volume` |
| `62720.c` | `0x8007A720`-`0x8007DF84` | 38 | | last place for the boundary above; its read-only data is strings and constants only, `0x80019F14`-`0x8001A26C`, ending with `menu_init_music`'s |
| `65F84.c` | `0x8007DF84`-`0x8007FAC4` | 34 | | *between*: `62720.c`'s strings and `menu_update`'s table are two objects (France and Japan have 4 bytes more before the table, which follows unpadded), and nothing in between reaches read-only data |
| `67AC4.c` | `0x8007FAC4`-`0x8007FCF0` | 1 | `0x8001A26C` | last place for the boundary above |
| `menu_text.c` | `0x8007FCF0`-`0x80080428` | 9 | | *between*: the tables at `0x8001A26C` (`menu_update`) and `0x8001A288` (`menu_print`) differ mod 8 |
| `menu_widgets.c` | `0x80080428`-`0x8008191C` | 15 | `0x8001A288`-`0x8001A2C0` | last place for the boundary above |
| `6991C.c` | `0x8008191C`-`0x80083530` | 27 | | *between*: the table at `0x8001A2A8` (`win_update`) is followed by strings of `rec_menu_frame` (`0x8001A2CC`), whose unit starts by `msel_frame` |
| `menu_select.c` | `0x80083530`-`0x80088DCC` | 54 | `0x8001A478`-`0x8001A4C4` | one unit from here to its end: `msel_frame`'s table follows `menu_draw_confirm`'s strings |
| `70DCC.c` | `0x80088DCC`-`0x80098B7C` | 122 | `0x8001A4C4`-`0x8001B10C` | found: `NONE` in `.sdata` twice, for `save_menu_layout` and `save_write_slot`; `0x80083530` up to here is one unit. Its read-only data is constants and strings, the last those of the tables `menu_init_tables` reads |
| `80B7C.c` | `0x80098B7C`-`0x8009D1C4` | 46 | `0x8001B10C`-`0x8001B240` | found: the tables at `0x8001B1B4` are 8-aligned from `0x8001B10C` in every release, from `0x8001A4C4` not in Europe; its data, from `debrief_row_labels`, is read by the debriefing alone. The cut may be one function later, at `debrief_init` |
| `851C4.c` | `0x8009D1C4`-`0x8009D5DC` | 2 | `0x8001B240`-`0x8001B318` | found: its strings follow `80B7C.c`'s tables, and it has its own `NOW LOADING` and `PRESS ANY BUTTON`. The cut may be earlier, after `rank_frame` |
| `libapi.c` | `0x8009D5DC`-`0x8009DEC4` | 53 |  | the SDK, `-G0` from here to the end: no `$gp` from here on; the BIOS call stubs start here; its statics follow all the game's |
| `libc_printf.c` | `0x8009DEC4`-`0x8009E6EC` | 6 | `0x8001B318` | `printf`, the twin of the function that starts the boot module's `libc_printf.c` |
| `libc_sprintf.c` | `0x8009E6EC`-`0x8009EF48` | 1 | `0x8001B52C` | the second formatter, as the boot module's `libc_sprintf.c`: digit strings twice, table aligned from its own strings |
| `libgpu.c` | `0x8009EF48`-`0x800A4AE4` | 166 |  | the twin of the function that starts the boot module's `libgpu.c`, then libgte |
| `libcd_event.c` | `0x800A4AE4`-`0x800A4BFC` | 5 |  | libcd's EVENT.OBJ and the `DeliverEvent` stub, as in the boot module; this and the units below to `libspu.c` start where a PsyQ object does (`psyqsig.py dat00 --objects`) |
| `libcd_sys.c` | `0x800A4BFC`-`0x800A5368` | 22 |  | libcd's SYS.OBJ |
| `libcd_bios.c` | `0x800A5368`-`0x800A6A50` | 13 | `0x8001BA9C` | libcd's BIOS.OBJ; its slice is `getintr`'s, as in the boot module |
| `libcd_iso9660.c` | `0x800A6A50`-`0x800A74F4` | 9 |  | libcd's ISO9660.OBJ, then `strcmp`, `strncmp` |
| `libcd_cdread.c` | `0x800A74F4`-`0x800A7AE8` | 6 |  | libcd's CDREAD.OBJ |
| `libetc.c` | `0x800A7AE8`-`0x800A88B4` | 36 |  | libetc from VSYNC.OBJ to VMODE.OBJ, with libapi's interrupt stubs and `setjmp`; the first Japanese release links crt0 at its end |
| `libspu.c` | `0x800A88B4`-`0x800A9AA4` | 26 |  | libspu from S_INI.OBJ, with `DisableEvent`; from S_RDD.OBJ (`0x800A96A4`) objects the boot module does not link |
| `libspu_common_attr.c` | `0x800A9AA4`-`0x800A9E38` | 1 | `0x8001BEA4` | dat01 links this function's twin last, after two BIOS call stubs: an object of its own |
| `libspu_voice.c` | `0x800A9E38`-`0x800AA874` | 6 | `0x8001BEE4` | the next table is 8-aligned from its own start, not from the previous unit's |

The game units are `-G8` and the SDK units, `libapi.c` to the end, `-G0`;
the Makefile names the `-G0` units of dat00 (`DAT00_G0`) and builds the rest at 8, so a new game unit needs no change
there.

Seven switch functions are converted, one each in `80B7C.c`, `menu_widgets.c`,
`keycfg.c`, `demo_main.c`, `2CF84.c`, `ai_air.c` and `38640.c`, which shows the
placement working for a table at the start of a slice, after padding, in the
middle of a stretch and next to another file's slice. The other fifteen
owning units rest on the rebuild with their tables still attached to
assembly. `tools/batch.py dat00` lists the 53 left, marked `switch`.

The *between* files hold 253 functions.

### The between files

Studied again once nearly all of their functions were in C, with
`tools/analysis/between.py` (per file: the positions a boundary can take and
what rules each out, `.bss` statics included, and the calls to and from the
neighbours) and `tools/analysis/gpmode.py` (which small variables each
function reaches with `$gp` and which with `lui`), and later with
`tools/analysis/inlines.py` (functions expanded in place). Evidence,
strongest first:

0. Inline expansions, found after this study and described below: the one
   kind that has placed functions so far.
1. Unit-local data shared with a neighbour, or placed inside a neighbour's
   span: read-only data, small literals in `.sdata`, `.sbss` and `.bss`
   statics. The functions reach almost none of it: no read-only data at
   all, two `.sdata` literals and one `.sbss` static (`6991C.c`) and the
   `.bss` statics of `46CA4.c`. No item is shared with another file, and the
   few items they own sit between their neighbours' in every section. With
   `--data` (initialised data taken as local to its users, an assumption) the
   `.data` objects of `33634.c`, `tgt.c`, `497F0.c`, `5AF00.c`, `616E4.c`,
   `menu_text.c` and `6991C.c` also sit between their neighbours' and tie only
   functions of the same file together.
2. Access mode: the only small variables reached with `$gp` in one function
   and with a plain `lui` load or store in another are `demo_input_seq` and
   `demo_flight_no` (`demo_main.c` against `demo_init.c`). A constant offset into a small
   object (`title_wipe_rect`'s fields, `title_game_avail[1]`) goes through `lui` in every
   unit, so it tells nothing. All game units build with the same flags. No
   between file needs a setting of its own or of a neighbour.
3. Calls, counted per file: functions whose only callers outside the file
   are in the unit before or the unit after, those with none outside, and
   functions of a neighbour whose only outside caller is the file. Taking
   an address (`lui`/`addiu` of a function) counts as a call.
4. Patterns in the C and twins in the other programs, noted only.

Read-only data that no code names, found after a neighbour's tables, is
another unit's and none of these files': `0x800191C4` (`FREE MISSION` and
two more, the strings of `title_game_update`'s array `title_game_labels`),
`0x80019A94`-`0x80019BC8` (control names, the arrays at `0x800AD9E8` and
`0x800ADA4C` of `keycfg_draw_label`) and `0x8001A2C0` (`Best Rank`, in the array
at `0x800AF014` of `rec_menu_frame`).

| File | Cat. 1 and 2 | Cat. 3: outside callers only before / only after / none / several; neighbour functions called only from here | Cat. 4 | Verdict |
|---|---|---|---|---|
| `plr_flight.c` | none | 1 / 3 / 14 / 1; `flt_main.c`: `flt_check_end`, `col_find_obj`, `col_find_obj_swept`, `map_tile_height`, `snd_pan_1c_at`; `19078.c`: `cam_start_kill_view`, `plr_land` | | still open |
| `1CEC8.c` | none | 0 / 0 / 2 / 4; `hud_msg.c`: `hud_reset_state`, `hud_phase_events`, `hud_update`, `hud_update_readouts` | | still open |
| `29FF4.c` | none | 0 / 0 / 0 / 2 (both called only from `hud_msg.c`) | | still open |
| `33634.c` | none; with `--data`, `vec_bearing_noroll`-`vec_bearing` share `0x800AB3F4` | 0 / 1 / 0 / 16, most from `38640.c`; `ai_air.c`: `ai_air_update`, `ai_surface_update` | the state halfwords at `+0xE4` as in `mnv_steps.c`; `mnv_roll_step`'s body is four fifths in several of `mnv_steps.c`'s steps, which is the same accelerate-and-wrap code written again, not an expansion (it has a caller and a state switch of its own) | still open; was `3296C.c`, whose first five functions are `ai_air.c`'s (below) |
| `obj_debris.c` | none | 0 / 1 / 0 / 0 | | still open |
| `tgt.c` | none; with `--data`, `ai_fire_missile_at`-`ai_fire_missile` share `0x800AB414` | 0 / 0 / 1 / 24 | `tgt_angle_diff`'s body is in `tgt_update` and `tgt_update_player`, all three inside the file | still open; its last function went to `ai_speed.c` (below) |
| `46CA4.c` | `.bss` statics `0x800B8BC0`-`0x800B8C2D` make `pad_init`-`pad_set_act` one object (known before) | 0 / 2 (`pad_decode_all`, `pad_set_act`) / 1 / 5 | dat01's `pad.c` holds twins of `pad_init` to `pad_set_act`, in the same order, after the twin of `cdld_file_frames` (`demo_main.c`) and before the SDK; the three functions before `pad_init` have none. dat01 compiles its copy `-G0`, so the two are separate compilations and the file's contents may differ between the programs: `pad_read`, which follows in `47220.c`, is pad code too | still open; was `46A68.c`, whose first function is `441E4.c`'s (below). The twins suggest a split at `0x8005EDB4` |
| `497F0.c` | none; with `--data`, `snd_voice_assign` and `snd_voice_alloc` share `0x800AC62C` | 4 / 1 / 20 / 14; `47220.c`: `pad_reset` | `sys_shutdown` is the twin of the boot module's `sys_shutdown` (`boot.c`); that unit's twins are spread over five game files | still open |
| `4BCA0.c` | none | 0 / 0 / 1 / 11 (`sys_heap_alloc`, the heap allocator, from 14 files) | `sys_load_tim`, `sys_load_tim_block`: twins of `boot.c`, as above | still open |
| `disp_slot.c` | none | 0 / 0 / 0 / 4; `disp_slot_close` is taken by `disp_slots_init.c` and called by `debug_menu.c` | | still open |
| `title_main.c` | none | 1 / 1 / 19 / 4; `title_screens.c`: `title_screen_update` | | still open; most of its functions are called only from inside it |
| `5AF00.c` | none | 3 / 1 / 1 / 7, mostly from `title_main.c`; `keycfg.c`: `keycfg_load_record`, `gamecfg_set_defaults` | `disp_clear_frame`, which nothing calls, is written again whole in `menu_run` (`62720.c`): two copies, as `keycfg.c`'s object lies between them | still open |
| `616E4.c` | none; with `--data`, `gamecfg_draw_choice`-`gamecfg_draw_volume` share `0x800AE958` | 3 / 6 / 1 / 3; the six are `card_init`-`card_clear_hw_events` but `card_stop` | `card_init`-`card_clear_hw_events` are `$gp` twins of the boot module's `0x801D0424`-`0x801D0880` (`save_card.c`), which there run on into the twin of `card_dir_count`, the next unit's first; dat00 orders `save_card.c`'s other twins differently (`cdld_file_frames`, `save_open`, `save_sys_check_sum`). The boot module's memory-card code is not known to be one object (it is the `-G0` game code between the loader and the SDK, and holds the twin of `cdld_file_frames`, which here is in another object), so its order does not settle this one | still open; calls and twins suggest a split at `0x8007A31C`, the rest to the unit after |
| `65F84.c` | none, with `--data` too | 5 / 0 / 14 / 15; `62720.c`: `menu_init_music` | `save_sys_check_sum` is the twin of the boot module's function before `card_init`'s twin; here it follows `62720.c`'s save functions, so the card and save code is in another order than there | still open; cut from `62720.c` (below) |
| `menu_text.c` | none; with `--data`, `menu_snd_reset` and `menu_snd_update` share `0x800AEC74` | 3 / 0 / 0 / 6 | | still open |
| `6991C.c` | `.sbss` `menu_title_fade` (`menu_title_draw`) and `.sdata` `Data`, `System` (`msel_tabs_init`) lie between `62720.c`'s and `menu_select.c`'s, as either side allows | 6 / 3 / 10 / 8; the six include the five handlers `win_update` (`menu_widgets.c`) dispatches to; `menu_widgets.c`: `menu_print_nth_char` | `menu_title_fade` is followed by a 4-byte hole before `menu_select.c`'s statics; if a hole ends an object (unproven, below: objects here do hold statics nothing reaches) the boundary is after `menu_title_draw` | still open |

No range has evidence of the first two kinds. A seventeenth file, `65F84.c`, was
cut later from `62720.c` when that unit's data became C in every release:
its strings and constants and `menu_update`'s jump table cannot be one
object in France and Japan, whose save status captions put the table 4
bytes off the alignment it has from the strings. What would settle one is unit-local
data in common with a neighbour, and these functions have almost none; the
realistic sources are another build of the game (a demo or another region)
whose link puts these functions elsewhere, or a symbol file. The five other
retail releases link the game objects in USA's order (`docs/regions.md`,
"Link order"); the first Japanese release gives one lead, on the start of
`5AF00.c`.

### Inline expansions

At `-O2` the compiler expands a call in place only when the callee is
declared `inline` and defined earlier in the same translation unit, and a
function declared `inline` without `static` keeps a standing copy besides.
When every use was expanded, nothing calls that copy. So a function that
nothing calls, whose body lies inside a later function, puts the two in one
object, with every function between them. A header cannot explain it: a
`static inline` or `extern inline` definition in a header leaves no standing
copy, and a plain `inline` one would leave a copy in every object.

`tools/analysis/inlines.py` lists the functions nothing calls (no `jal`, no
address taken, no pointer in the image) and the later functions that hold
the body of each; `between.py` prints the rows that cross an edge of a
between file. Each was then checked by the build: with the function declared
`inline` in the host's file and called there, one definition gives both the
standing copy and the expansion, byte for byte, in all six releases. Three
rows crossed an edge:

| Standing copy, nothing calls it | Expanded in | What it placed |
|---|---|---|
| `ai_script_leaf`, `ai_script_next`, `ai_script_head` (`441E4.c`) | `ai_script_step`, first function of `46A68.c` | `ai_script_step` is `441E4.c`'s; the between file starts at `0x8005ECA4` (`46CA4.c`) |
| `ai_step_speed`, last function of `tgt.c` | `ai_update_speed` (`ai_speed.c`) | `ai_step_speed` is `ai_speed.c`'s; `tgt.c` ends at `0x8005B670` |
| `obj_move_xz`, `obj_velocity_from_heading` (`2FC60.c`) | `ai_surface_update`, fifth function of `3296C.c` | one object from `obj_move_xz` to `ai_surface_update`, so all of `ai_air.c` between them; `ai_set_state`, `2FC60.c`'s first function, is expanded there and in `ai_air.c`'s steps too (it has callers in other units, which reach the standing copy). `2FC60.c` is merged whole and the between file after `ai_air.c` starts at `0x8004B634` (`33634.c`) |

The match is a share of instruction shapes in a window, so a row is a lead
until the build agrees. Two functions written alike show up the same way
(`mnv_roll_step` in `mnv_steps.c`'s steps, `title_init_vars` and
`menu_init_globals`). With `--all` and lower shares nothing else crosses an edge of
a between file. What the search cannot see is an expansion with a constant
argument folded into it.

### Tried and left open

For the sixteen files that remain (three of them narrowed above):

- **Cleared data** (see "Cleared data"): every object's `.sbss` and `.bss`
  start on a multiple of 8. Only `6991C.c` (`menu_title_fade`, then a 4-byte
  hole before `menu_select.c`'s statics) and `46CA4.c` (the pad buffers)
  own any. Both build as a file of their own and would build as part of the
  unit after with one unused static in the hole, so the alignment does not
  choose. Objects here do hold statics that nothing reaches: the 8 bytes
  after `cd_queue.c`'s run (`0x800B7AA0`) are not alignment, as that run
  ends on a multiple of 8. The other 4-byte holes, after the runs of
  `19078.c`, `hud_msg.c`, `cd_loader.c` and `menu_select.c`, each fall where
  a boundary was found by other evidence. That agrees with a hole ending an
  object but does not show that one must.
  The small commons are not in link order (the first user of each,
  taken in address order, jumps between units at random), so they place
  nothing.
- **Data now in C**: `.data` and `.sdata` are, with four exceptions (`SHARED`
  in `units.py`), in the order of the functions that use them, so most
  initialised data is local to its user's unit; `units.py --data` adds that
  as an assumption and narrows a few ranges by a function or two, no more.
  The objects' `.data` and `.sdata` start on any multiple of 4, so they have
  no padding to read. `gamecfg_labels` (`616E4.c`'s row above) is defined in
  `keycfg.c`'s object, which is certain from its strings, but that its two
  readers are in that object too is this assumption, not a finding: the file
  is not re-cut for it.
- **Calls into inline functions**: a later function of the same object would
  have an inline function expanded, so a `jal` to one from after its
  definition separates caller and callee. No between file calls one of the
  functions known to be inline from after it (`hud_reset_state`'s caller in
  `1CEC8.c` comes before it, where no expansion is possible).
- **Expansions at lower shares** (`inlines.py dat00 --ratio 0.6 --min 4`):
  past one whole match, no body of a function that nothing calls is held
  across an edge of a between file at more than 71%. That match,
  `disp_clear_frame` in `menu_run`, is the same code written twice
  (`5AF00.c`'s row). An expansion of `func_8005A394` (returns 1),
  `func_80062F44` and `func_80062F4C` (return their argument) or
  `6991C.c`'s four empty functions would leave nothing to find.
- **Twins and the other releases**: as above; nothing new.

The loader's two read-only slices start at `0x80018E54` and `0x80018EC0`, and
each ends in its unit's jump table at the same offset from the start as in the
boot module (`0x58` and `0x48`), so the tables are marked as the C files' own
(`0x80018EAC` and `0x80018F08`).

`map_draw_quad_fan` runs on into the code at `0x8001CD40` without returning, and
nothing calls `0x8001CD40`; it is one 1,512-byte function, not two.

The SDK holds, in this order: the BIOS call stubs; twins of the boot
module's `0x801DAAC8`-`0x801DAE38` (in `libetc.c` there, which dat01 also links
early); its `printf` (`libc_printf.c`), second formatter (`libc_sprintf.c`) and graphics
library (`libgpu.c`); `0x800A3024`-`0x800A4A44`, mostly code the boot module
does not link, with a few twins of its `0x801D78BC`-`0x801D79DC`; the CD-ROM
library, libetc and libspu, twins of the boot module's units of those names;
and more code of its own from `0x800A96A4`.

By library (PsyQ 3.7 signatures, `docs/workflow.md`, "SDK names from
signatures"): `0x8009D5DC`-`0x8009DD14` libapi (the BIOS stubs and the pad
objects); `0x8009DDAC`-`0x8009E6EC` libc2 (`rand` to `putchar`, `printf` and
`prnt` among them); `0x8009E6EC`-`0x8009F014` libc (`sprintf`, `memmove`),
`puts` and the `exit` stub; `0x8009F014`-`0x8009F398` libcard;
`0x8009F398`-`0x800A3024` libgpu; `0x800A3024`-`0x800A4A44` libgte (`rsin`
to `_patch_gte`: the geometry library the boot module does not link);
`0x800A4AE4`-`0x800A7AD0` libcd, with libc2's `strcmp` and `strncmp`;
`0x800A7AE8`-`0x800A87B8` libetc (`VSync`, interrupts, callbacks) with libapi
stubs and libc2's `setjmp`; `0x800A88B4`-`0x800AA874` libspu, the code of its
own from `0x800A96A4` being the rest of libspu (`SpuReadDecodedData` to
`_spu_pitch2note`). 327 of the 351 functions from `0x8009D5DC` are named;
the rest are listed in `docs/workflow.md`, "Left unnamed in the SDK".

## The SDK's jump tables

The SDK is `-G0`, so an object's strings and jump tables are in the order of
its functions, and the compiler aligns each table to 8 bytes from the start
of the object's read-only data. Its read-only data is `0x8001B318` to the
start of code, and five functions have tables. `libapi.c` was one unit; it is
split so that each of the five is in a unit whose slice starts where that
alignment allows:

```
slice        unit    function        tables (offset in slice)       what fixes the start
0x8001B318   libc_printf   prnt   0x8001B348 (0x30)              the game's last string ends here
0x8001B52C   libc_sprintf   sprintf   0x8001B554 (0x28)              0x23C from 0x8001B318: not aligned from there
0x8001BA9C   libcd_bios   getintr   0x8001BAE4 (0x48)              CD_sync's strings on both sides
0x8001BEA4   libspu_common_attr   SpuSetCommonAttr   0x8001BEA4, 0x8001BEC4         4 mod 8, right after the last string
0x8001BEE4   libspu_voice   _SpuSetVoiceAttr   0x8001BEE4, 0x8001BF04         4 mod 8, right after the tables before
```

The first three are the boot module's layout (`libc_printf.c`, `libc_sprintf.c`, `libcd_bios.c`)
at other addresses; `docs/executable.md` has the evidence that the two
formatters are separate objects, and it holds here too (the digit strings are
at `0x8001B318` and again at `0x8001B52C`). The last two are code the boot
module does not link. `SpuSetCommonAttr` is an object by itself: dat01 links
its twin as its last function, directly after two BIOS call stubs. Its two
8-entry tables fill `0x8001BEA4`-`0x8001BEE4`, so `_SpuSetVoiceAttr`'s, which
follow with no padding, start a slice of their own; the code boundary is
taken at the function after `SpuSetCommonAttr`. The strings between the slices
(`0x8001B608`, `0x8001BAF8`) stay assembly data.

Every one of these rebuilt byte-identical with the functions still assembly,
whose tables splat emits under `.align 3`, and then with the functions in C
except the two formatters: `getintr` carried over from the boot module,
`SpuSetCommonAttr` and `_SpuSetVoiceAttr` written here. Swapping two case labels in
`SpuSetCommonAttr` moved exactly two table words and no code.

Five more SDK functions carry a `jtbl_` label and are not switches:
`EnablePAD`, `DesablePAD`, `_patch_pad`, `StopCARD2` and
`_patch_card`, the hand-written kernel patches described in
`docs/executable.md`. They stay assembly.

`cd_loader.c` already owned its slice; its switch function, `cdld_stream_step`, is
in C.

## Cleared data

The `.sbss` and `.bss` are placed by the link as in the boot module and
dat01 (`tools/docs/workflow.md`, "Cleared data"): each unit's statics are
defined in its C file in address order, the commons in `commons.c` in the
original linker's order (`FAKE(link)`). One difference: here each object's `.sbss` starts on a
multiple of 8, as its `.bss` does (every unit's run starts on one, and a
unit whose run ends 4 bytes past one is followed by a 4-byte hole), so the
Makefile aligns the `.sbss` of each C object of dat00 too (`ldalign.py
--section .sbss`). A raw piece that follows a C object's statics starts
where they end and holds the hole.

Inside one unit's run a hole is either an unused static or an object
boundary, and nothing here tells which: `hud_draw.c`'s `.sbss` has one
before `hud_radar_prims` (an unused static there for now). If it is a
boundary, the radar functions, `hud_init_radar` on, are an object of their
own after the map's.

The image's last word before the cleared data, `0x800B792C`, is zero and
reached by nothing: the 8-byte alignment of the cleared data's start,
which the linker script makes (the Makefile's `ldalign.py --start`), so the
word is the image's padding and no object's. The
second Japanese release, whose `.sdata` ends on a multiple of 8, has none,
and links crt0 after the game, so its cleared data starts with `19078.c`'s
static (its crt0 names that static's address as where it clears from).

## Declarations

The units share `include/dat00/structs.h` (typedefs; it includes the shared
`include/structs.h` and the SDK's `include/psyq/*.h`) and
`include/dat00/functions.h` (prototypes, by address), and the globals more
than one unit uses are declared in a header per subsystem beside them, each
named for the prefix of what it holds and saying what it is in its first
comment: `ai.h`, `cam.h` (the flight camera), `dbg.h`, `debrief.h` (with the
records screens and ranks), `demo.h` (with the replay), `disp.h`, `flt.h`,
`font.h`, `hud.h`, `map.h` (with the sky), `menu.h` (what the menu screens
share, the menu scene's camera among it), `msel.h` (with aircraft select and
the briefing), `obj.h` (with weapons and effects), `opt.h` (the key and game
configuration), `pad.h`, `plr.h`, `prim.h` (the draw contexts and primitive
buffers), `save.h`, `snd.h`, `sys.h`, `tgt.h` and `title.h`. Where a name's
prefix and its users disagree, the users decide (`cam_view` is the menus',
in `menu.h`; the frame-start words cleared with `sys_prim_ofs` are in
`prim.h`). Each unit includes, after `common.h`, the ones whose declarations
it uses or defines, and declares the globals it alone uses itself, at its
top (`tools/decls.py` lists each header's declarations by how many units use
them; bellissima#9). Nothing is read by every unit, so
`include/dat00/variables.h` declares nothing: it includes all of them, for a
tool's probe or a new unit, and no unit includes it.

The SDK's functions are declared once, in `include/psyq/<library>.h`, with
the SDK's signatures and types (`u_long *`, `RECT *`, `MATRIX *`, `CdlLOC *`);
a call that passes something else casts at the call. Headers and units reach
them as `psyq/<library>.h` through the include path, so a port can put the
SDK's own headers first. Types of the libraries' own objects, which the SDK
does not declare, are in `include/sdk_internal.h`, and the libraries' own
globals that more than one of their objects reads (libcd's `CD_*` state,
libspu's `_spu_RXX`) in `include/sdk_variables.h`, for the library units
only (not `commons.c`, where a declaration before a definition changes the
order cc1 emits the definitions in).

One declaration per symbol is enough because a declaration's form only matters
for the small-data units: a small common (`int X;`) is reached with `$gp`, an
`extern` with `lui` (see `docs/toolchain.md`, "Small data and $gp"), and
since `sym+N` of a common goes through `lui` by itself few symbols need both
forms. Where one does, the header has the `extern` and the unit that uses
`$gp` a commented common: `demo_input_seq` and `demo_flight_no` (`demo_draw`
reaches them with `lui`, `demo_init` with `$gp`; `demo_main` is split at
`0x8006B6B0` for it, and `demo_init.c` declares the two commons), and
`msel_choice_missions` (common in the units that read it through `$gp`).

Where units had declared a symbol differently, the header holds one type and
the uses carry the casts: `game_state` is `GameState *` (a few uses that
need byte arithmetic cast it to `char *`), `hud_data` is `Gfx8074 *`, `save_slot_rec` and `save_sys_rec`
are `SaveSlot *` and `SaveSys *`, `sys_parts` is `char *[]`, and `SetRotMatrix` and `SetTransMatrix`
take `void *`. A few prototypes are left empty (`StopPAD`,
`rank_init_prims`, `CdMix`, `CdGetSector`) because the callers pass
arguments the definitions do not name or omit one.

## Twins

`tools/twins.py dat00` finds 355 strict twins of boot-module functions, 158
of them twins of functions in C. 151 of those are carried over. Kept as
assembly:

- `cdld_file_frames`, `card_write_file`: use string literals, which are in their
  units' read-only data, still assembly.
- `card_dir_count`, `card_read_file`, `card_format`, `save_read_file`: from the
  `-G0` `save_card.c` and reach data, so need checking at `-G8`.

Seven more memory-card functions at `0x8007A31C`-`0x8007A6D8` are `gp` twins
of `save_card.c`: the same C at `-G8`, not yet carried over.

## Loading the archive

The game reads every data entry of `ACE2.DAT` from 3 on (the table of what
each holds is in `docs/disc.md`, "The data entries"). dat01 reads none: its
copies of the two request functions, `cdq_load_list` and `cdq_load_entry`,
have no caller, and its one table lookup outside the loader
(`filetab_entry(1, n)` at `0x80161338`) is in table 1, that of `ACE2.STH`
(the boot module reads the tables of `ACE2.DAT`, `ACE2.STH` and `ACE2.STP`
in that order, `0x801CCD98`).

### The heap

`sys_heap` is a `0x138800`-byte array, `0x800BF6A0`-`0x801F7EA0`, in the
`.bss` that crt0 clears. `sys_heap_alloc(n)` returns `sys_heap +
sys_heap_used` and adds `n` to the offset `sys_heap_used` (null once it passes
`0x138800`; `n` of 0 only asks where the top is). Nothing is freed singly:
each scene's set-up puts the offset back to `sys_heap_mark`, the mark the
start-up code `sys_init` leaves after its own six allocations (`0x260`,
`0x60`, `0x70`, `0x838`, `0x8000`, `0x4800`). So `sys_heap_mark` is `0xD368` and
a scene's heap starts at `0x800CCA08`.

The heap covers the load ranges of dat01 (`0x80160000`) and of the boot
module, which is why `sys_exec_load_and_run` reads entry 1 again before it `Exec`s
it.

### Requests

The loader is `cd_loader.c` and `cd_queue.c`, twins of the boot module's. Three of
its functions matter here:

- `cdq_set_load_area(base, 0, size, 0)` (twin of `cdq_set_load_area`) sets the area
  entries are read into: upward from `base`, `Not enough mem` past
  `base + size`.
- `cdq_load_list(ids, n, callback)` (twin of `cdq_load_list`) places `n`
  entries one after another from `base`, each rounded up to whole sectors,
  overwrites each id in the array with the address its entry will have,
  starts the reads and calls `callback` when they are done.
- `cdq_load_entry(id, record, callback)` (twin of `cdq_load_entry`) reads one
  entry to the address in the record's third word. Its one call is the
  re-read of entry 1 above.

`cdq_load_list` has three call sites in the image, and every entry index
comes from one of them:

| Call | In | Area | Entries |
|---|---|---|---|
| `0x8006D6D8` | `loadscr_load(ids, n, base)`, which draws the loading screen until its callback `sys_load_done_cb` sets `sys_load_done` | `base`, `0x100000` (`0x120000` in mode 5) | whatever `sys_load_pack` passes: below |
| `0x8007E0CC` | `menu_init_async` | the heap top, `0x100000`, then reserved with `sys_heap_alloc(0x100000)` | the pair of `menu_entry_ids`: 4 or 5, and 6-29 |
| `0x8007B99C` | `viewer_load` | `viewer_buf`, a `0x5A000`-byte block from `viewer_alloc` | `viewer_sel + 0xB3`: 179-225 |

`sys_load_pack(ids, n, keep, slot)` is the blocking form. It asks for the
heap top (`sys_heap_alloc(0)`), has `loadscr_load` read the entries there,
and stores a pointer to each part of each entry in `sys_parts[slot]`
onward (the part offsets are at `+8` of an entry, the count at `+4`). Then
it advances the heap up to the first of the last `keep` parts, so those
parts, always the TIM packs and the sound, are uploaded by the caller and
then abandoned. With `keep` negative it stores the entry's address alone and
leaves the heap to the caller.

### Scenes

`main`, called from crt0 at `0x8001BFCC`, is the main loop. It runs
the start-up code with `sys_mode` at 1, then calls a scene by mode, each
returning the next mode (0 ends): 2 `title_run`, 3 `menu_run`,
4 `flt_run`, 5 `demo_run`. `sys_prev_mode` keeps the previous mode.
Each scene's set-up calls `sys_load_mode`, which switches on the mode:

| Mode | Scene, set-up | `sys_load_mode` calls | Entries |
|---|---|---|---|
| 1, default | none: no scene runs in mode 1 | `sys_load_boot` | 2, as the boot module did. Not reached |
| 2 | title and menus: `title_run`, `title_init` | `sys_load_title` | 3. Later, from the menus, `viewer_load`: 179-225 |
| 3 | briefing and hangar: `menu_run`, `menu_init` | `sys_load_menu` | 4 or 5, then one of 6-29 |
| 4 | presumably the flight: `flt_run`, `flt_init` | `sys_load_flight` | `30 + a`, `54 + b`, `78 + 3k + v` |
| 5 | `demo_run`, `demo_init` | `sys_load_demo` | one of 168-178, one of 30-53, 67 |

In mode 4, `a` is the word at `+0x34` of the game state `game_state`, `b`
the word at `+0x3C` (0 if negative), `v` the word at `+0x20` and `k` comes
from the word at `+0x30` through the 33-case switch at `0x8006CB58`.

Modes 2 and 3 are named from what they load (the logo; briefing text and
menu labels). Mode 4 is taken to be the flight because the briefing scene
asks for the next mission's entry when the previous mode was 4; it and
mode 5 run at 240 lines (`flt_init_globals`) where 2 and 3 run at 480. Neither
was looked at further.

### Entries 3 to 6

**Entry 3** is the title scene's. `title_init` resets the heap
(`title_init_vars`) and calls `sys_load_mode` first, so
`sys_load_title` (`sys_load_pack({3}, 1, 1, 0)`) reads it to the scene's heap
start, `0x800CCA08`-`0x8014A520` (whole sectors are read, so memory is
written up to `0x8014AA08`). Part 0 (`0x800CCA18`, a pack of 29) stays:
`title_link_data` shares its items out to six pointer tables (2, 4, 4, 5, 11
and 2 items; the last item is a pack of 22 more). Part 1 (`0x800ED5D4`) is
74 TIM images, uploaded with `sys_load_tim_pack` and then given back to the
heap, which resumes at `0x800ED5D4`.

**Entries 4 and 5, and 6 to 29**, are the briefing scene's, read as a pair.
`menu_entry_ids(&o1, &o2, n)` chooses them from the record `save_slot_rec`
(`game_state + 0xC14`; its first three bytes are also copied to the state's
`+0x20`, `+0x24` and `+0x28` by `save_slot_apply`):

- `o2 = record[1] + 4`: entry 4 or 5, a line-up of 16 aircraft. The same
  flag, at the state's `+0x24`, picks the table of aircraft numbers for the
  line-up (`menu_set_ac_types`): `menu_ac_order_0`, 0 to 15, or `menu_ac_order_1`, `0, 16,
  5, 3, 4, 17, 18, 7, 19, 9, 20, 21, 11, 22, 14, 23`. The entries agree:
  where the second table repeats a number of the first, entry 5 holds
  byte for byte the picture and the three models that entry 4 holds in
  that number's place;
- `o1 = record[2] + n + 6`: the mission's entry, 6-26 for missions 0-20; or
  `+ 13` instead of `+ 6` when the word at `+4` of the record is 1 and the
  mission is 14-16: entries 27-29.

They reach memory by one of two routes, chosen in `menu_init`:

- Behind the loading screen, when the previous mode was not 4, and when it
  was but the state's `+0x5C` is clear and `+0x54` not negative:
  `menu_init_sync` calls `sys_load_mode`, and `sys_load_menu` does
  `sys_load_pack({o2, o1}, 2, 2, 0)`. The set-up has by then allocated
  `0x9000`, `2 * 0x6000` and `2 * (0x5000 + 0x6800)`, so the aircraft set
  is read to `0x800F8A08` and the mission entry to `0x80151A08` (entries 4
  and 5 both round up to `0x59000`). The last sector of the longest mission
  entry, 19, ends at `0x801E8208`.
- In the background, otherwise (back from a flight; three combinations of
  mission number and flags go to `sys_exec_load_and_run` and dat01 instead):
  `menu_init_async` starts the same request, with `n` 1 if the state's `+0x5C`
  is set, which asks for the next mission, and carries on; its callback
  `menu_load_done_cb` sets `menu_load_done`. `menu_async_done` (from `debrief_frame`
  and `dmgcost_frame`) later takes the heap back to where the entries are
  (`menu_heap_mark`) and `menu_link_parts` sets the part pointers. Where that is
  depends on what the scene allocated first and was not computed.

Either way the nine part pointers are `sys_parts[0]`-`[8]`: the aircraft
set's two, then the mission's seven, and the heap keeps everything up to
the mission's part 5; parts 5 and 6, TIM packs, are uploaded
(`sys_load_tim_pack` on `sys_parts[7]` and `sys_parts[8]`) and given back.
`hgr_unpack_aircraft(i)` decompresses picture `i` of the aircraft set with
`lzss_decode` into the `0x9000`-byte buffer `hgr_unpack_buf`.

None of this is code. The parts are reached only as data through
`sys_parts`, and the entries hold no `jr $ra`.

### Evidence, and what is left

- The entry indices are the constants and expressions in the functions
  named, read from their assembly or C; the call sites are every
  `jal cdq_load_list` and `jal cdq_load_entry` in the image.
- The addresses are derived, not observed: the sizes of the allocations
  before each load are constants, and added up. They hold if no allocation
  happens through a function pointer on those paths (none was seen). A
  breakpoint on `cdq_load_list` in an emulator would confirm them, and give
  the address on the background route.
- What the parts are comes from their headers and from decoding pictures:
  the logo in entry 3, the menu labels and the map in entry 6, an aircraft
  texture sheet from entries 4 and 5. That the items with `0x59` in the top
  byte of their first word are models is an inference from their layout
  (16-bit coordinate quadruples follow). What sets the line-up flag was not
  traced.
- `sys_init_data_block` takes a 1 MB block at the heap top to be entry 2 already
  in memory (part pointers, sound and TIM upload) without reading it.
  Nothing calls it.

## Open

- The 16 *between* files: which neighbour, or which object of their own,
  each function belongs to ("The between files" above).
- The game units are still several objects each. Further boundaries are
  listed by `tools/analysis/units.py` (duplicated strings, mostly), each
  known only to a range.
- A unit's strings as C literals: its slice then has to take in the strings
  before its tables, which needs every function that uses them in C.
- The SDK's libraries as separate units, where their data tables and the
  boot module's order place them. `libgpu.c` still holds several (libc2,
  libcard, libgpu, libgte); libcd, libetc and libspu are cut at their
  objects.
- The two formatters, `prnt` and `sprintf` (twins of the boot
  module's `prnt` and `sprintf`): their units own their slices
  and they are listed by `tools/batch.py`, but they are not yet in C.
