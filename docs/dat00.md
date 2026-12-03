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
| `3F24.c` | `0x8001BF24`-`0x8002B970` | 62 | `0x80018068` | start of code: an empty function, then crt0 |
| `13970.c` | `0x8002B970`-`0x80031078` | 19 | | *between*: the tables at `0x80018068` (`func_8002A8B8`) and `0x8001807C` (`func_80031078`) differ mod 8 |
| `19078.c` | `0x80031078`-`0x80034968` | 15 | `0x8001807C`-`0x80018180` | last place for the boundary above |
| `1C968.c` | `0x80034968`-`0x80034EC8` | 1 | `0x80018180` | found: `func_800336EC`'s table ends at `0x80018180`, not a multiple of 8 from `0x8001807C`, and `func_80034968`'s follows unpadded; the two functions are adjacent |
| `1CEC8.c` | `0x80034EC8`-`0x80035F40` | 6 | | *between*: the table at `0x80018180` is followed by constants of `func_80039260` (`0x800181A4`) |
| `1DF40.c` | `0x80035F40`-`0x8003A8B0` | 19 | `0x80018224`-`0x8001825C` | one unit from here to its end by its interleaved `.sbss` statics (`0x800B7940`-`0x800B7998`) |
| `228B0.c` | `0x8003A8B0`-`0x80041FF4` | 12 | `0x800182B4`-`0x80018314` | found: the table at `0x80018244` is followed by data of `func_8003A8B0`, and everything before is one unit |
| `29FF4.c` | `0x80041FF4`-`0x80042064` | 2 | | *between*: the table at `0x800182D4` (`func_80040D00`) is followed by constants of `func_800436D8` (`0x80018314`) |
| `2A064.c` | `0x80042064`-`0x80047C60` | 20 | `0x80018420`-`0x800184E4` | `func_80042064` to `func_800436D8` share `.sbss` statics (`0x800B79D0`-`0x800B79F4`) |
| `2FC60.c` | `0x80047C60`-`0x80048230` | 6 | | *between*: the table at `0x80018480` (`func_800472CC`) is followed by constants of `func_80048230` (`0x800184E4`) |
| `30230.c` | `0x80048230`-`0x8004A96C` | 9 | `0x8001850C`-`0x80018590` | last place for the boundary above |
| `3296C.c` | `0x8004A96C`-`0x8004DF98` | 22 | | *between*: the tables at `0x8001857C` (`func_8004A2AC`) and `0x80018590` (`func_8004DF98`) differ mod 8 |
| `35F98.c` | `0x8004DF98`-`0x80050488` | 9 | `0x80018590`-`0x800185FC` | last place for the boundary above |
| `38488.c` | `0x80050488`-`0x80050640` | 1 | | *between*: the table at `0x800185E8` (`func_80050268`) is followed by constants of `func_80050640` (`0x800185FC`) |
| `38640.c` | `0x80050640`-`0x80059B2C` | 65 | `0x800188B4`-`0x800189D0` | last place for the boundary above; the unit runs to `func_800599DC`, whose constant (`0x800188A4`) precedes its tables |
| `41B2C.c` | `0x80059B2C`-`0x8005B7C0` | 26 | | *between*: the tables at `0x800189BC` (`func_80058900`) and `0x800189D0` (`func_8005B7C0`) differ mod 8 |
| `437C0.c` | `0x8005B7C0`-`0x8005C1E4` | 1 | `0x800189D0`-`0x80018A3C` | last place for the boundary above |
| `441E4.c` | `0x8005C1E4`-`0x8005EA68` | 32 | `0x80018A3C`-`0x80018B40` | found: `func_8005B7C0`'s tables end at `0x80018A3C`, not a multiple of 8 from `0x800189D0`, and `func_8005C910`'s follows unpadded; `func_8005C1E4` on share `.sbss` statics with `func_8005E1A4` |
| `46A68.c` | `0x8005EA68`-`0x8005F220` | 9 | | *between*: the table at `0x80018AF4` (`func_8005E700`) is followed by constants of `func_8005F508` (`0x80018B40`). `func_8005EDB4` to `func_8005F1C4` share `.bss` statics, so are in one object |
| `47220.c` | `0x8005F220`-`0x800617F0` | 28 | `0x80018B68` | `func_8005F220` and `func_8005F508` share `.sbss` statics (`0x800B7A1C`) |
| `497F0.c` | `0x800617F0`-`0x80063A60` | 39 | | *between*: the table at `0x80018B68` (`func_80060F3C`) is followed by a string of `func_80063A70` (`0x80018C40`) |
| `4BA60.c` | `0x80063A60`-`0x80063CA0` | 2 | `0x80018C50` | `func_80063A60` and `func_80063A70` share a `.sbss` static (`0x800B7A28`) |
| `4BCA0.c` | `0x80063CA0`-`0x80065034` | 12 | | *between*: the tables at `0x80018C50` (`func_80063A70`) and `0x80018C64` (`func_80065034`) differ mod 8 |
| `4D034.c` | `0x80065034`-`0x80065834` | 1 | `0x80018C64` | last place for the boundary above |
| `4D834.c` | `0x80065834`-`0x800665E0` | 4 | | *between*: the table at `0x80018C64` is followed by strings (`0x80018C8C`) that only the pointer array `D_800ACED8` reaches, and `func_800666A4`'s table follows those |
| `4E5E0.c` | `0x800665E0`-`0x80067DA8` | 8 | `0x80018D24` | `func_800665E0` and `func_800666A4` share a `.bss` static (`0x800B8C48`). Holds another boundary, at `0x8006728C` or `0x800672A4`: the table is followed by the debug-print strings of `func_800672A4` |
| `4FDA8.c` | `0x80067DA8`-`0x80068DC8` | 20 | `0x80018EAC` | the CD-ROM loader, twin of the boot module's `5AF4.c`; starts on the same function |
| `50DC8.c` | `0x80068DC8`-`0x80069B54` | 13 | `0x80018F08` | twin of `6E80.c`: three error strings twice, disjoint statics, read-only slices as in the boot module |
| `51B54.c` | `0x80069B54`-`0x8006B6B0` | 6 | | the loader's last table is followed by later data. Ends before `func_8006B6B0` (`$gp` for `D_800B8104`/`D_800B8580`, which `func_8006A290` reaches with `lui`; `docs/toolchain.md`); the boundary could as well be `0x8006B3CC` or `0x8006B5FC` |
| `536B0.c` | `0x8006B6B0`-`0x8006DB4C` | 19 | `0x800190D0`-`0x800191C4` | the boot module's next unit (`7C00.c`) starts on the twin of a function of the original `51B54` unit, before it was split. The unit runs to `func_8006D664`, whose string (`0x800190C0`) precedes its tables |
| `55B4C.c` | `0x8006DB4C`-`0x800708E8` | 25 | | *between*: the table at `0x800191B0` (`func_8006CEAC`) is followed by strings of `func_80070C38` (`0x800191EC`), whose unit's tables start with `func_800708E8`'s |
| `588E8.c` | `0x800708E8`-`0x80072F00` | 22 | `0x80019A5C`-`0x80019A94` | last place for the boundary above |
| `5AF00.c` | `0x80072F00`-`0x80073D60` | 12 | | *between*: the table at `0x80019A7C` (`func_80070C38`) is followed by strings of `func_80073E24` (`0x80019BC8`), whose unit's tables start with `func_80073D60`'s |
| `5BD60.c` | `0x80073D60`-`0x800796E4` | 57 | `0x80019E74`-`0x80019F14` | last place for the boundary above |
| `616E4.c` | `0x800796E4`-`0x8007A720` | 13 | | *between*: the table at `0x80019EFC` (`func_80078EF4`) is followed by strings of `func_8007A720` (`0x80019F14`) |
| `62720.c` | `0x8007A720`-`0x8007FCF0` | 73 | `0x8001A26C` | last place for the boundary above |
| `67CF0.c` | `0x8007FCF0`-`0x80080428` | 9 | | *between*: the tables at `0x8001A26C` (`func_8007FAC4`) and `0x8001A288` (`func_80080428`) differ mod 8 |
| `68428.c` | `0x80080428`-`0x8008191C` | 15 | `0x8001A288`-`0x8001A2C0` | last place for the boundary above |
| `6991C.c` | `0x8008191C`-`0x80083530` | 27 | | *between*: the table at `0x8001A2A8` (`func_8008188C`) is followed by strings of `func_80085438` (`0x8001A2CC`), whose unit starts by `func_80083530` |
| `6B530.c` | `0x80083530`-`0x80088DCC` | 54 | `0x8001A478`-`0x8001A4C4` | one unit from here to its end: `func_80083530`'s table follows `func_80088B50`'s strings |
| `70DCC.c` | `0x80088DCC`-`0x8009D5DC` | 170 | `0x8001B1B4`-`0x8001B240` | found: `NONE` in `.sdata` twice, for `func_80087B18` and `func_80088DCC`; `0x80083530` up to here is one unit |
| `855DC.c` | `0x8009D5DC`-`0x8009DEC4` | 53 |  | the SDK, `-G0` from here to the end: no `$gp` from here on; the BIOS call stubs start here; its statics follow all the game's |
| `85EC4.c` | `0x8009DEC4`-`0x8009E6EC` | 6 | `0x8001B318` | `printf`, the twin of the function that starts the boot module's `8F60.c` |
| `866EC.c` | `0x8009E6EC`-`0x8009EF48` | 1 | `0x8001B52C` | the second formatter, as the boot module's `97B8.c`: digit strings twice, table aligned from its own strings |
| `86F48.c` | `0x8009EF48`-`0x800A5368` | 188 |  | the twin of the function that starts the boot module's `A014.c` |
| `8D368.c` | `0x800A5368`-`0x800A58F0` | 1 | `0x8001BA9C` | an isolation for its jump table, as the boot module's `10290.c` |
| `8D8F0.c` | `0x800A58F0`-`0x800A9AA4` | 89 |  | as the boot module's `10818.c` |
| `91AA4.c` | `0x800A9AA4`-`0x800A9E38` | 1 | `0x8001BEA4` | dat01 links this function's twin last, after two BIOS call stubs: an object of its own |
| `91E38.c` | `0x800A9E38`-`0x800AA874` | 6 | `0x8001BEE4` | the next table is 8-aligned from its own start, not from the previous unit's |

The game units are `-G8` and the SDK units, `855DC.c` to the end, `-G0`;
the Makefile names the `-G0` units of dat00 (`DAT00_G0`) and builds the rest at 8, so a new game unit needs no change
there.

Seven switch functions are converted, one each in `70DCC.c`, `68428.c`,
`5BD60.c`, `51B54.c`, `2A064.c`, `30230.c` and `38640.c`, which shows the
placement working for a table at the start of a slice, after padding, in the
middle of a stretch and next to another file's slice. The other fifteen
owning units rest on the rebuild with their tables still attached to
assembly. `tools/batch.py dat00` lists the 53 left, marked `switch`.

The *between* files hold 233 functions.

### The between files

Studied again once nearly all of their functions were in C, with
`tools/analysis/between.py` (per file: the positions a boundary can take and
what rules each out, `.bss` statics included, and the calls to and from the
neighbours) and `tools/analysis/gpmode.py` (which small variables each
function reaches with `$gp` and which with `lui`). Evidence, strongest first:

1. Unit-local data shared with a neighbour, or placed inside a neighbour's
   span: read-only data, small literals in `.sdata`, `.sbss` and `.bss`
   statics. The 233 functions reach almost none of it: no read-only data at
   all, two `.sdata` literals and one `.sbss` static (`6991C.c`) and the
   `.bss` statics of `46A68.c`. No item is shared with another file, and the
   few items they own sit between their neighbours' in every section. With
   `--data` (initialised data taken as local to its users, an assumption) the
   `.data` objects of `3296C.c`, `41B2C.c`, `497F0.c`, `5AF00.c`, `616E4.c`,
   `67CF0.c` and `6991C.c` also sit between their neighbours' and tie only
   functions of the same file together.
2. Access mode: the only small variables reached with `$gp` in one function
   and with a plain `lui` load or store in another are `D_800B8104` and
   `D_800B8580` (`51B54.c` against `536B0.c`). A constant offset into a small
   object (`D_800B8390`'s fields, `D_800B7D6C[1]`) goes through `lui` in every
   unit, so it tells nothing. All game units build with the same flags. No
   between file needs a setting of its own or of a neighbour.
3. Calls, counted per file: functions whose only callers outside the file
   are in the unit before or the unit after, those with none outside, and
   functions of a neighbour whose only outside caller is the file. Taking
   an address (`lui`/`addiu` of a function) counts as a call.
4. Patterns in the C and twins in the other programs, noted only.

Read-only data that no code names, found after a neighbour's tables, is
another unit's and none of these files': `0x800191C4` (`FREE MISSION` and
two more, the strings of `func_80070C38`'s array `D_800AD5E0`),
`0x80019A94`-`0x80019BC8` (control names, the arrays at `0x800AD9E8` and
`0x800ADA4C` of `func_80074CCC`) and `0x8001A2C0` (`Best Rank`, in the array
at `0x800AF014` of `func_80085438`).

| File | Cat. 1 and 2 | Cat. 3: outside callers only before / only after / none / several; neighbour functions called only from here | Cat. 4 | Verdict |
|---|---|---|---|---|
| `13970.c` | none | 1 / 3 / 14 / 1; `3F24.c`: `func_80025D78`, `func_800260F4`, `func_80026214`, `func_80026DDC`, `func_800273A0`; `19078.c`: `func_80032FEC`, `func_800336EC` | | still open |
| `1CEC8.c` | none | 0 / 0 / 2 / 4; `1DF40.c`: `func_80035F40`, `func_80038740`, `func_80039260`, `func_8003A158` | | still open |
| `29FF4.c` | none | 0 / 0 / 0 / 2 (both called only from `1DF40.c`) | | still open |
| `2FC60.c` | none | 0 / 2 (`func_80047F14`, `func_80048040`) / 3 / 1 | `3296C.c` expands inline copies of `func_80047C60`, `func_80047CC0` and `func_80047E08`; their record-offset helper also expands in `3F24.c`, `228B0.c` and `2A064.c`, so a shared header is as likely | still open |
| `3296C.c` | none; with `--data`, `func_8004B8E0`-`func_8004BBE8` share `0x800AB3F4` | 1 / 1 / 4 / 16, most from `38640.c`; `30230.c`: `func_80048230`, `func_8004A2AC` | the state halfwords at `+0xE4` as in `35F98.c` | still open |
| `38488.c` | none | 0 / 1 / 0 / 0 | | still open |
| `41B2C.c` | none; with `--data`, `func_8005A4F4`-`func_8005AAC0` share `0x800AB414` | 0 / 0 / 2 / 24 | | still open |
| `46A68.c` | `.bss` statics `0x800B8BC0`-`0x800B8C2D` make `func_8005EDB4`-`func_8005F1C4` one object (known before) | 0 / 2 (`func_8005F050`, `func_8005F1C4`) / 1 / 6; `441E4.c`: `func_8005E700` | dat01's `3D5C.c` holds twins of `func_8005EDB4` to `func_8005F1C4`, in the same order, after the twin of `func_80069B54` (`51B54.c`) and before the SDK; the first four functions have none | still open; the twins suggest a split at `0x8005EDB4`, which data tying or separating `func_8005ED58` and `func_8005EDB4` would settle |
| `497F0.c` | none; with `--data`, `func_80062B38` and `func_80062B98` share `0x800AC62C` | 4 / 1 / 20 / 14; `47220.c`: `func_8005F294` | `func_80063A08` is the twin of the boot module's `func_801CD774` (`3610.c`); that unit's twins are spread over five game files | still open |
| `4BCA0.c` | none | 0 / 0 / 1 / 11 (`func_8006452C`, the heap allocator, from 14 files) | `func_80064F0C`, `func_80064FD8`: twins of `3610.c`, as above | still open |
| `4D834.c` | none | 0 / 0 / 0 / 4; `func_8006646C` is taken by `4D034.c` and called by `4E5E0.c` | | still open |
| `55B4C.c` | none | 1 / 1 / 19 / 4; `588E8.c`: `func_800708E8` | | still open; most of its functions are called only from inside it |
| `5AF00.c` | none | 3 / 1 / 1 / 7, mostly from `55B4C.c`; `5BD60.c`: `func_800771B4`, `func_80078EB8` | | still open |
| `616E4.c` | none; with `--data`, `func_800796E4`-`func_80079848` share `0x800AE958` | 3 / 6 / 1 / 3; the six are `func_8007A31C`-`func_8007A6D8` but `func_8007A4A4` | `func_8007A31C`-`func_8007A6D8` are `$gp` twins of the boot module's `0x801D0424`-`0x801D0880` (`7C00.c`), which there run on into the twin of `func_8007A720`, the next unit's first; dat00 orders `7C00.c`'s other twins differently (`func_80069B54`, `func_8007B390`, `func_8007F898`) | still open; calls and twins suggest a split at `0x8007A31C`, the rest to the unit after |
| `67CF0.c` | none; with `--data`, `func_8007FD14` and `func_8007FD48` share `0x800AEC74` | 3 / 0 / 0 / 6 | | still open |
| `6991C.c` | `.sbss` `D_800B7BC0` (`func_80082984`) and `.sdata` `Data`, `System` (`func_8008319C`) lie between `62720.c`'s and `6B530.c`'s, as either side allows | 6 / 3 / 10 / 8; the six include the five handlers `func_8008188C` (`68428.c`) dispatches to; `68428.c`: `func_800808A8` | `D_800B7BC0` is followed by a 4-byte hole before `6B530.c`'s statics; if a hole ends an object (unproven, below) the boundary is after `func_80082984` | still open |

No range has evidence of the first two kinds, so none is merged, split or
renamed: all sixteen files stay *between*. What would settle one is unit-local
data in common with a neighbour, and these functions have almost none; the
realistic sources are another build of the game (a demo or another region)
whose link puts these functions elsewhere, or a symbol file. The five other
retail releases link the game objects in USA's order (`docs/regions.md`,
"Link order"); the first Japanese release gives one lead, on the start of
`5AF00.c`.

Not used as evidence, but worth knowing: the `.sbss` statics of every unit
whose extent is known start on a multiple of 8, with 4-byte holes before
some. If the linker aligned each object's `.sbss` to 8, a hole marks an
object's end. And `.data` and `.sdata` are, with four exceptions (`SHARED`
in `units.py`), in the order of the functions that use them, so most initialised
data is local to its user's unit; `units.py --data` adds that as an
assumption and narrows a few ranges by a function or two, no more.

The loader's two read-only slices start at `0x80018E54` and `0x80018EC0`, and
each ends in its unit's jump table at the same offset from the start as in the
boot module (`0x58` and `0x48`), so the tables are marked as the C files' own
(`0x80018EAC` and `0x80018F08`).

`func_8001CC28` runs on into the code at `0x8001CD40` without returning, and
nothing calls `0x8001CD40`; it is one 1,512-byte function, not two.

The SDK holds, in this order: the BIOS call stubs; twins of the boot
module's `0x801DAAC8`-`0x801DAE38` (in `10818.c`, which dat01 also links
early); its `printf` (`8F60.c`), second formatter (`97B8.c`) and graphics
library (`A014.c`); `0x800A3024`-`0x800A4A44`, mostly code the boot module
does not link, with a few twins of its `0x801D78BC`-`0x801D79DC`; the CD-ROM
library and the rest of `10818.c`'s twins; and more code of its own from
`0x800A96A4`.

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
start of code, and five functions have tables. `855DC.c` was one unit; it is
split so that each of the five is in a unit whose slice starts where that
alignment allows:

```
slice        unit    function        tables (offset in slice)       what fixes the start
0x8001B318   85EC4   prnt   0x8001B348 (0x30)              the game's last string ends here
0x8001B52C   866EC   sprintf   0x8001B554 (0x28)              0x23C from 0x8001B318: not aligned from there
0x8001BA9C   8D368   getintr   0x8001BAE4 (0x48)              CD_sync's strings on both sides
0x8001BEA4   91AA4   SpuSetCommonAttr   0x8001BEA4, 0x8001BEC4         4 mod 8, right after the last string
0x8001BEE4   91E38   _SpuSetVoiceAttr   0x8001BEE4, 0x8001BF04         4 mod 8, right after the tables before
```

The first three are the boot module's layout (`8F60.c`, `97B8.c`, `10290.c`)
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

`4FDA8.c` already owned its slice; its switch function, `cdld_stream_step`, is
in C.

## Declarations

The units share three headers: `include/dat00/structs.h` (typedefs),
`include/dat00/variables.h` (every global, one per line, by address) and
`include/dat00/functions.h` (prototypes, by address). Each unit includes them
after `common.h`; its own file declares nothing. New work adds to the headers.

One declaration per symbol is enough because a declaration's form only matters
for the small-data units: a small common (`int X;`) is reached with `$gp`, an
`extern` with `lui` (see `docs/toolchain.md`, "Small data and $gp"), and
since `sym+N` of a common goes through `lui` by itself few symbols need both
forms. Where one does, the header has the `extern` and the unit that uses
`$gp` a commented common: `D_800B8104` and `D_800B8580` (`func_8006A290`
reaches them with `lui`, `func_8006B6B0` with `$gp`; `51B54` is split at
`0x8006B6B0` for it, and `536B0.c` declares the two commons), and
`D_800B83E8` (common in the units that read it through `$gp`).

Where units had declared a symbol differently, the header holds one type and
the uses carry the casts: `D_800B71A8` is `char *` (`Work71A8` fields are
reached by cast), `D_800B8074` is `Gfx8074 *`, `D_800B863C` and `D_800B8670`
are `int *`, `D_800BC0F0` is `char *[]`, and `SetRotMatrix` and `SetTransMatrix`
take `void *`. A few prototypes are left empty (`StopPAD`,
`func_8009B4C8`, `CdMix`, `CdGetSector`) because the callers pass
arguments the definitions do not name or omit one.

## Twins

`tools/twins.py dat00` finds 355 strict twins of boot-module functions, 158
of them twins of functions in C. 151 of those are carried over. Kept as
assembly:

- `func_80069B54`, `func_8007A94C`: use string literals, which are in their
  units' read-only data, still assembly.
- `func_8007A720`, `func_8007A880`, `func_8007AB84`, `func_8007B4E4`: from the
  `-G0` `7C00.c` and reach data, so need checking at `-G8`.

Seven more memory-card functions at `0x8007A31C`-`0x8007A6D8` are `gp` twins
of `7C00.c`: the same C at `-G8`, not yet carried over.

## Loading the archive

The game reads every data entry of `ACE2.DAT` from 3 on (the table of what
each holds is in `docs/disc.md`, "The data entries"). dat01 reads none: its
copies of the two request functions, `func_80163430` and `func_80163698`,
have no caller, and its one table lookup outside the loader
(`filetab_entry(1, n)` at `0x80161338`) is in table 1, that of `ACE2.STH`
(the boot module reads the tables of `ACE2.DAT`, `ACE2.STH` and `ACE2.STP`
in that order, `0x801CCD98`).

### The heap

`D_800BF6A0` is a `0x138800`-byte array, `0x800BF6A0`-`0x801F7EA0`, in the
`.bss` that crt0 clears. `func_8006452C(n)` returns `D_800BF6A0 +
D_800B7F28` and adds `n` to the offset `D_800B7F28` (null once it passes
`0x138800`; `n` of 0 only asks where the top is). Nothing is freed singly:
each scene's set-up puts the offset back to `D_800B8188`, the mark the
start-up code `func_80062FF0` leaves after its own six allocations (`0x260`,
`0x60`, `0x70`, `0x838`, `0x8000`, `0x4800`). So `D_800B8188` is `0xD368` and
a scene's heap starts at `0x800CCA08`.

The heap covers the load ranges of dat01 (`0x80160000`) and of the boot
module, which is why `func_80063A70` reads entry 1 again before it `Exec`s
it.

### Requests

The loader is `4FDA8.c` and `50DC8.c`, twins of the boot module's. Three of
its functions matter here:

- `func_80069068(base, 0, size, 0)` (twin of `func_801CF120`) sets the area
  entries are read into: upward from `base`, `Not enough mem` past
  `base + size`.
- `func_80069228(ids, n, callback)` (twin of `func_801CF2D4`) places `n`
  entries one after another from `base`, each rounded up to whole sectors,
  overwrites each id in the array with the address its entry will have,
  starts the reads and calls `callback` when they are done.
- `func_80069490(id, record, callback)` (twin of `func_801CF53C`) reads one
  entry to the address in the record's third word. Its one call is the
  re-read of entry 1 above.

`func_80069228` has three call sites in the image, and every entry index
comes from one of them:

| Call | In | Area | Entries |
|---|---|---|---|
| `0x8006D6D8` | `func_8006D664(ids, n, base)`, which draws the loading screen until its callback `func_8006D2C0` sets `D_800B82B0` | `base`, `0x100000` (`0x120000` in mode 5) | whatever `func_8006D130` passes: below |
| `0x8007E0CC` | `func_8007E000` | the heap top, `0x100000`, then reserved with `func_8006452C(0x100000)` | the pair of `func_8007EDAC`: 4 or 5, and 6-29 |
| `0x8007B99C` | `func_8007B95C` | `D_800B8248`, a `0x5A000`-byte block from `func_8007B930` | `D_800B74C8 + 0xB3`: 179-225 |

`func_8006D130(ids, n, keep, slot)` is the blocking form. It asks for the
heap top (`func_8006452C(0)`), has `func_8006D664` read the entries there,
and stores a pointer to each part of each entry in `D_800BC0F0[slot]`
onward (the part offsets are at `+8` of an entry, the count at `+4`). Then
it advances the heap up to the first of the last `keep` parts, so those
parts, always the TIM packs and the sound, are uploaded by the caller and
then abandoned. With `keep` negative it stores the entry's address alone and
leaves the heap to the caller.

### Scenes

`func_80060E64`, called from crt0 at `0x8001BFCC`, is the main loop. It runs
the start-up code with `D_800B7D14` at 1, then calls a scene by mode, each
returning the next mode (0 ends): 2 `func_8006DBBC`, 3 `func_8007D010`,
4 `func_80029F50`, 5 `func_80069B8C`. `D_800B83B0` keeps the previous mode.
Each scene's set-up calls `func_8006C8C8`, which switches on the mode:

| Mode | Scene, set-up | `func_8006C8C8` calls | Entries |
|---|---|---|---|
| 1, default | none: no scene runs in mode 1 | `func_8006C968` | 2, as the boot module did. Not reached |
| 2 | title and menus: `func_8006DBBC`, `func_8006E624` | `func_8006C9C4` | 3. Later, from the menus, `func_8007B95C`: 179-225 |
| 3 | briefing and hangar: `func_8007D010`, `func_8007DCF0` | `func_8006CA08` | 4 or 5, then one of 6-29 |
| 4 | presumably the flight: `func_80029F50`, `func_800274A4` | `func_8006CA78` | `30 + a`, `54 + b`, `78 + 3k + v` |
| 5 | `func_80069B8C`, `func_8006B6B0` | `func_8006CEAC` | one of 168-178, one of 30-53, 67 |

In mode 4, `a` is the word at `+0x34` of the game state `D_800B71A8`, `b`
the word at `+0x3C` (0 if negative), `v` the word at `+0x20` and `k` comes
from the word at `+0x30` through the 33-case switch at `0x8006CB58`.

Modes 2 and 3 are named from what they load (the logo; briefing text and
menu labels). Mode 4 is taken to be the flight because the briefing scene
asks for the next mission's entry when the previous mode was 4; it and
mode 5 run at 240 lines (`func_800276C4`) where 2 and 3 run at 480. Neither
was looked at further.

### Entries 3 to 6

**Entry 3** is the title scene's. `func_8006E624` resets the heap
(`func_8006E760`) and calls `func_8006C8C8` first, so
`func_8006C9C4` (`func_8006D130({3}, 1, 1, 0)`) reads it to the scene's heap
start, `0x800CCA08`-`0x8014A520` (whole sectors are read, so memory is
written up to `0x8014AA08`). Part 0 (`0x800CCA18`, a pack of 29) stays:
`func_800736B8` shares its items out to six pointer tables (2, 4, 4, 5, 11
and 2 items; the last item is a pack of 22 more). Part 1 (`0x800ED5D4`) is
74 TIM images, uploaded with `func_8006D250` and then given back to the
heap, which resumes at `0x800ED5D4`.

**Entries 4 and 5, and 6 to 29**, are the briefing scene's, read as a pair.
`func_8007EDAC(&o1, &o2, n)` chooses them from the record `D_800B863C`
(`D_800B71A8 + 0xC14`; its first three bytes are also copied to the state's
`+0x20`, `+0x24` and `+0x28` by `func_8007310C`):

- `o2 = record[1] + 4`: entry 4 or 5, a line-up of 16 aircraft. The same
  flag, at the state's `+0x24`, picks the table of aircraft numbers for the
  line-up (`func_80098B38`): `D_800AF2C8`, 0 to 15, or `D_800AF2D8`, `0, 16,
  5, 3, 4, 17, 18, 7, 19, 9, 20, 21, 11, 22, 14, 23`. The entries agree:
  where the second table repeats a number of the first, entry 5 holds
  byte for byte the picture and the three models that entry 4 holds in
  that number's place;
- `o1 = record[2] + n + 6`: the mission's entry, 6-26 for missions 0-20; or
  `+ 13` instead of `+ 6` when the word at `+4` of the record is 1 and the
  mission is 14-16: entries 27-29.

They reach memory by one of two routes, chosen in `func_8007DCF0`:

- Behind the loading screen, when the previous mode was not 4, and when it
  was but the state's `+0x5C` is clear and `+0x54` not negative:
  `func_8007DF84` calls `func_8006C8C8`, and `func_8006CA08` does
  `func_8006D130({o2, o1}, 2, 2, 0)`. The set-up has by then allocated
  `0x9000`, `2 * 0x6000` and `2 * (0x5000 + 0x6800)`, so the aircraft set
  is read to `0x800F8A08` and the mission entry to `0x80151A08` (entries 4
  and 5 both round up to `0x59000`). The last sector of the longest mission
  entry, 19, ends at `0x801E8208`.
- In the background, otherwise (back from a flight; three combinations of
  mission number and flags go to `func_80063A70` and dat01 instead):
  `func_8007E000` starts the same request, with `n` 1 if the state's `+0x5C`
  is set, which asks for the next mission, and carries on; its callback
  `func_8007DFF0` sets `D_800B8648`. `func_8007E0FC` (from `func_80099114`
  and `func_8009D22C`) later takes the heap back to where the entries are
  (`D_800B81B8`) and `func_8007E200` sets the part pointers. Where that is
  depends on what the scene allocated first and was not computed.

Either way the nine part pointers are `D_800BC0F0[0]`-`[8]`: the aircraft
set's two, then the mission's seven, and the heap keeps everything up to
the mission's part 5; parts 5 and 6, TIM packs, are uploaded
(`func_8006D250` on `D_800BC10C` and `D_800BC110`) and given back.
`func_80090A08(i)` decompresses picture `i` of the aircraft set with
`func_8007B790` into the `0x9000`-byte buffer `D_800B83D0`.

None of this is code. The parts are reached only as data through
`D_800BC0F0`, and the entries hold no `jr $ra`.

### Evidence, and what is left

- The entry indices are the constants and expressions in the functions
  named, read from their assembly or C; the call sites are every
  `jal func_80069228` and `jal func_80069490` in the image.
- The addresses are derived, not observed: the sizes of the allocations
  before each load are constants, and added up. They hold if no allocation
  happens through a function pointer on those paths (none was seen). A
  breakpoint on `func_80069228` in an emulator would confirm them, and give
  the address on the background route.
- What the parts are comes from their headers and from decoding pictures:
  the logo in entry 3, the menu labels and the map in entry 6, an aircraft
  texture sheet from entries 4 and 5. That the items with `0x59` in the top
  byte of their first word are models is an inference from their layout
  (16-bit coordinate quadruples follow). What sets the line-up flag was not
  traced.
- `func_800630F8` takes a 1 MB block at the heap top to be entry 2 already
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
  boot module's order place them. `86F48.c` and `8D8F0.c` each still hold
  several.
- The two formatters, `prnt` and `sprintf` (twins of the boot
  module's `prnt` and `sprintf`): their units own their slices
  and they are listed by `tools/batch.py`, but they are not yet in C.
