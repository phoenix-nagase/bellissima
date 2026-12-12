# Compiling the C for a host

The C here is written for one compiler and one machine, but a native port
compiles the same files with a host compiler against a reimplemented SDK.
A few forms keep both builds possible. All are in `include/common.h` and
`include/types.h`; none changes the retail image.

| Form | In the matching build | For a host compiler |
| --- | --- | --- |
| `PSX_BUILD` | defined (the Makefile defines `__GNUC__` as 2) | not defined |
| `RETURN_UNSET` | a bare `return` in a function that is `int` | `return 0` |
| `HARD_REG("$2")` | pins a local to a register of the console | nothing |
| `setTagLen(p, n)` | one store of a packet's first word: length `n`, link cleared | `setlen` and `setaddr` |
| `SCRATCHPAD(off)` | `(char *)(0x1F800000 + off)` | may be defined before `common.h` as a buffer |
| `SCRATCHPAD_VAL(T, m)`, `SCRATCHPAD_PTR(T, m)`, `MEMBER_VAL(p, T, m)` | member `m` of a layout `T` at its offset (`OFFSET_OF`), as an object of the member's type that the compiler does not take for part of a struct | the same, with the host's offsets |
| `FIXED_RAM(addr)` | `(char *)addr`, for the few fixed addresses in main memory | may be defined before `common.h` |
| `PART_NAME(type, name, target)`, `PART_ASM_NAME`, `PART_ASM_NAME_N` | `extern type name[]`: a symbol of its own that the link puts inside another object (`ALIAS_AT` in a program's `commons.c`, or the declaration's assembler name) | `static type *const name = (type *)(target)`, a pointer to that part |
| `DISP_CLIP_LEFT`, `DISP_CLIP_RIGHT`, `DISP_CLIP_TOP`, `DISP_CLIP_BOTTOM` (`include/dat00/disp.h`) | 0, `0x140`, 0 and `0xF0`: the screen's edges for the flight's clip masks (`DISP_CLIP_ABOVE` and `DISP_CLIP_BELOW` test a packed screen position's y against the last two) | may be defined before, for a view wider than the console's 320 columns or taller than its 240 rows |
| `HUD_ANCHOR(slot, start, end, side)` (`include/dat00/hud.h`) | nothing: the HUD's packet ranges that sit at a corner of the screen (the fuel at the top left; the radar and the map at the bottom left; the damage display, the missiles and the time at the bottom right), named after the init functions allocate them, side their corner as `HUD_ANCHOR_*` flags | may be defined before, to keep them in the corners of a wider or taller view |
| `MAP_VIEW_X`, `MAP_VIEW_Y`, `MAP_VIEW_Z`, `MAP_VIEW_YAW`, `MAP_VIEW_YAW_HIGH` (`include/dat00/disp.h`) | `0x311F`, `0x24D7`, `0x75E5`, `0x138`, `0x180`: the view's corner direction and how far to the sides the outline of the ground the map draws reaches (`map_find_rows`, `map_find_rows_high`) | may be defined before, for a wider view; the outline must stay inside the 23 rows and 32 columns of the grid it is marked in |
| `SKY_BAND_PRIMS`, `SKY_BAND_QUADS`, `SKY_BAND_START`, `SKY_BAND_PRIM(j, n)` | 8, 4, `-0x138`, `(j) & 3`: the band of clouds along the horizon (`sky_init`, `sky_draw`), its quads allocated, drawn, where it starts, and the quad drawn | may be defined before, for a wider band |
| `SKY_FOG_DEPTH(d)` | `d`: how far below the horizon the sky's haze reaches (`sky_draw`) | may be defined before, deeper for a wider view |
| `FONT_ALT(src, m)` (`include/dat00/structs.h`) | member `m` of a font's kana sheet, read through `alt_set` though it is null for every font | 0 when `alt_set` is null |
| `intptr_t`, `uintptr_t` | `int`, `unsigned int` | `<stdint.h>` |

Rules that follow from them:

- A pointer is never kept in an `int`. A variable, parameter, field or table
  that holds an address has a pointer type (`char *` where the code adds
  byte offsets). Where the code really computes an address with integer
  arithmetic, or the pointer form changes what the compiler emits (an
  index times a constant plus the pointer is the usual case), the integer
  is `intptr_t` and the cast is `(intptr_t)`, never `(int)`.
- The scratchpad and the fixed addresses are reached only through
  `SCRATCHPAD` and `FIXED_RAM`, never by number. What lies in the scratchpad
  is a type, one per phase that overlays it, each reached from
  `SCRATCHPAD(0)` through its own macro (`include/dat00/structs.h`):
  `GameScratch` (`SCRATCH`: the text state `FONT_CUR`, the flight code's
  working vector, angles and matrices, the HUD's lists), `Scratch3F24`
  (`FLT_SCRATCH`: the 3D scene passes), `MenuMdlScratch` (`MMDL_SCRATCH`:
  the menu models) and the briefing's `BriefTrailScratch` and
  `BriefMapScratch`. An access is a member (`SCRATCH->sv.vx`). Where the
  code only matches when the compiler does not see a member access (GCC
  2.7.2 lets a load from one struct pass a store to a plain object, not a
  store to another struct's member), the same member is named through
  `SCRATCH_VAL(m)`, `FONT_VAL(m)`, `MMDL_VAL(m)` or, for a record reached
  by pointer, `FONT_AT(p, m)`: still the member's type at the member's
  offset, so a host's layout holds. Layouts with pointer members are
  larger on a 64-bit host (`Scratch3F24` is exactly 1024 bytes on the
  console), so its buffer has to be larger than the console's.
- An object has one name. Part of it is reached as a member or as the
  object and an offset. Where the code only matches when the compiler cannot
  tell that two accesses are to one object (it would share an address
  register, or keep a value across a store), the second name is declared
  with `PART_NAME` and its `ALIAS` tag, never with a bare `extern` or
  `__asm__("name")`: a host build must not get a second object.
- An object has its full size on a host, and a read outside an object
  reads what the console reads there. Where the console's layout differs
  (a common shorter than what the code copies into it, an index one before
  or past an array that the code tests before its bound), the matching build
  keeps the console's form under `PSX_BUILD` and the host's is the full
  object or the value read: `acsel_saved_cams` (`src/dat00/commons.c`),
  `TITLE_GAME_AVAIL` (`src/dat00/title_screens.c`), and
  `SPU_SET_VOICE_ATTR` (`src/dat00/font_print.c`) for the result of a library
  function this release returns a value from and later SDK headers declare
  `void`.
- Variable arguments are read with `va_start`, `va_arg` and `va_end`.
  `font_printf` (`src/dat00/pad_read.c`) defines the SDK header's forms of
  them for the matching build (a pointer stepped along the stack) and
  includes `<stdarg.h>` for a host.
- SDK functions are declared in `include/psyq/` with the SDK's own
  prototypes; a call that passes one of the game's own types casts it.

- A table of pointers is allocated as a count times `sizeof(T *)`, and a
  common that holds a pointer is `void *` in the program's `commons.c`.
- A record with pointer members is larger on a 64-bit host, so nothing
  about it is a number: an allocation is a count times `sizeof(T)`, a
  stride `sizeof(T)`, a member an access through the type (`p->m`,
  `&t[i]`). Where the code only matches as byte arithmetic, the numbers
  are still the type's: `i * sizeof(T)` for the stride, `sizeof(T *)` for
  an index into a pointer table, `OFFSET_OF(T, m)` for the member, and
  `MEMBER_VAL(p, T, m)` for a store that must not be a member store. A
  pointer of the member's type indexed by such a number
  (`q[(4 * sizeof(Win) + OFFSET_OF(Win, x)) / sizeof(short)]`,
  `rec_menu_layout` in `src/dat00/menu_select.c`) is still a struct access
  to GCC 2.7.2, while `MEMBER_VAL`'s cast address is a plain object; a load
  of a global may be scheduled above the first and not the second, so the
  form is the one the console's code needs. Only
  a shift that stands for a pointer's size has no such form and is split
  under `PSX_BUILD` (`OBJ_SUM` in `src/dat00/hud_targets.c`,
  `viewer_draw_model` in `src/dat00/save_card.c`).
- A local buffer is as large as what a callee writes to it or reads from
  it (`int pos[4]` for a point `fx_spawn_debris` copies as four words, a
  `short [4]` for an `SVECTOR`), and two locals a callee reads as one
  record are one object. Most of these match as they are, some with the
  frame's `FAKE(pad)` smaller by the difference; where the console's frame
  only comes out with the short or split form, that form is under
  `PSX_BUILD` with a `FAKE(var)` tag (`ai_air_update` in
  `src/dat00/ai_air.c`, `ai_fire_gun_lead` in `src/dat00/tgt.c`).
- A string a function prints ends in the array: the terminator is written
  where the console's padding supplies it (`flt_str_replay`,
  `src/dat00/flt_main.c`), and where the console reads on into the next
  object the host's array has those bytes (`demo_replay_label`,
  `src/dat00/demo_main.c`, under `PSX_BUILD`).
- A file's words stay what the file holds. Where the console turns offsets
  into addresses in place, a host keeps the offsets and adds the base at
  each use: `HUD_SECTION` (`src/dat00/hud_init.c`) for the HUD block's
  sections.

`tools/hostlint.py`, run on a host build's `compile_commands.json` with
`extern/bellissima/src` (the port's checkout) as the filter, lists the C that
still reaches into records by the console's numbers; what it reports in the
USA release's units is read and fixed or found harmless. With `--baseline` and
a file of what it reported before, it lists only what is new, and exits 1 when
something is: a port's CI keeps the file.

Reads one past an array, which the console takes from whatever data follows,
are found by running the port under AddressSanitizer. The fix keeps the
console's form under `PSX_BUILD` and gives a host the same bytes from the
object that follows on the console, as `FONT_WIDTH` (`src/dat00/menu_widgets.c`)
and `RANK_THRESHOLD_BELOW` and `BONUS_AC_NAME` (`src/dat00/debrief.c`) do.

What a 64-bit host still needs: the file table at 0x80016804 (counts and entry
addresses in one `int` array), the other records read from files whose
offsets are turned into addresses in place, `Krom2RawAdd`'s result, and
the code only Japan's releases build, which no host build has compiled
yet. The port's own documentation lists what it does
about them.

## What a step is: `PERFRAME`

The flight's logic has no time in it. `flt_frame` (`src/dat00/flt_main.c`)
runs one step, draws it and waits two vertical blanks: a 30th of a second
in the NTSC releases, a 25th in the PAL ones. Everything the logic moves is
an amount per step: a velocity is the distance of one step (`obj_move`), a
turn rate the angle of one step (4,096 angle units to a turn), a timer a
count of steps. The PAL releases change only the counts written with
`NTSC_PAL`, the times a player would check against a clock; every other
amount runs at five sixths of its speed there. The one place that scales by
the time a frame took, `plr_debug_fly`, has no caller.

A port that steps the logic at another rate has to make each of these a
function of the step's length, so each place carries a tag, the first thing
in a comment above it, as the steering tags are; the kinds are Stagecoach's (`tools/docs/tags.md`):

```c
/* PERFRAME(step): it gains 0xB2A of speed a step, up to max_speed. */
b->speed += 0xB2A;
```

| Tag | Marks | With a step of `dt` (in 30ths of a second) |
| --- | --- | --- |
| `PERFRAME(step)` | an amount added once a step: a position by its velocity, an angle by its rate, a speed or a rate by its acceleration, a level by its increment | times `dt`; an acceleration feeds a rate that is itself per step, so its effect on the rate is times `dt` and on the place times `dt` squared. Whole-number amounts (a rate of 2 angle units, `>> 8` of a control) need finer units first |
| `PERFRAME(ease)` | a share of what is left taken each step (`x += (target - x) >> n`) | `1 - (1 - k)^dt` for a share `k` |
| `PERFRAME(timer)` | a count of steps, a limit one is tested against, or a read of the step counts (`sys_frame_count`, `flt_phase_time`, `plr_stage_time`) as a time | the count advances by `dt` and keeps its fraction; a test for equality becomes "passed since the last step" |
| `PERFRAME(every)` | something done on the steps a count picks (`count & 7`, `count % 9`, odd steps), each actor often on its own by its number | a period: done when the time crosses a multiple of it, once however many steps that takes |
| `PERFRAME(chance)` | a draw per step, from the BIOS's `rand` or from a step count used as a random number | `1 - (1 - p)^dt` for a chance `p` a step; a count used as a number is a new draw at another rate, and `rand` is shared with everything else that draws |
| `PERFRAME(emit)` | one thing made per step (a puff of a missile's trail, the gun's rounds by its accumulator) | a rate: `dt` per step, the fraction kept |
| `PERFRAME(pulse)` | a flag or effect that lasts exactly one step (the hit flags `0x1000` and `0x2000`) | stays once per event, whatever the step |

The text after the colon says what the amount is, its value and units, in
the code's own numbers. `tools/tags.py --perframe` lists them (`--kind
timer` one kind, `--count` by kind and by file), and `tools/tags.py
--perframe --candidates` the lines no tag covers that read the three step
counts (`stagecoach.toml`, `[perframe]`), call `rand`, ease or step a
timer by one: the drawing's own counts below are among them. How a port
uses the tags: Stagecoach's
[`tools/docs/delta-time.md`](../tools/docs/delta-time.md).

The HUD runs from the draw (`flt_draw` calls `hud_frame`), paused or not, so
its counts are of frames drawn and each tests `sys_paused` itself. Its
reads of the step counts (`PERFRAME(timer)` in `hud_msg.c` and
`hud_targets.c`) come after the step's increment, so `count == n` there is
the end of the step that completes `n`, not the step that starts at `n`. The
world's drawing has a few of its own, not tagged: the storm's flash and
thunder (`sky_draw`), the rain's flicker (`obj_draw_all`), the exhaust's
colours and length (`obj_draw_exhaust`) and a sprite's picture from its age
(`obj_draw_sprites`), all from `sys_frame_count` or counted per frame drawn.
The camera has none: `cam_follow` places the view from the object's pose
each time and keeps nothing between steps.
