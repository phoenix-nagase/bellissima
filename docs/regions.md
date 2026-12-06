# Other releases

A first survey of the five releases besides the USA one: what each disc
holds, which files they share, how far each program's code is from the USA
build, and what supporting each would take. All six are built: the USA
release, the European, French and German ones ("Building the European
release" and "Building France and Germany" below) and the two Japanese ones
("Building the Japanese releases").

The numbers come from `tools/analysis/regions.py` (`ident`, `headers`,
`table`, `funcs`, `dat`), run on the files `tools/extract.py --region <tag>`
writes to `disc/<tag>/`.

| Tag | Release | Boot file | Volume date | Publisher |
|---|---|---|---|---|
| `usa` | Ace Combat 2 (USA) | `SLUS_004.04` | 1997-07-16 | NAMCO HOMETEK INC. |
| `jpn` | Ace Combat 2 (Japan) | `SLPS_008.30` | 1997-04-25 | NAMCO LIMITED |
| `jpn1` | Ace Combat 2 (Japan) (Rev 1) | `SLPS_008.30` | 1997-07-10 | NAMCO LIMITED |
| `eur` | Ace Combat 2 (Europe) | `SCES_006.99` | 1997-08-08 | NAMCO LIMITED |
| `fra` | Ace Combat 2 (France) | `SCES_009.01` | 1997-08-08 | NAMCO LIMITED |
| `ger` | Ace Combat 2 (Germany) | `SCES_009.02` | 1997-08-08 | NAMCO LIMITED |

Every dump is one `MODE2/2352` data track, volume id `ACECOMBAT2`, holding the
same five files as the USA disc (`docs/disc.md`). Rev 1 keeps the boot file
name of the first Japanese release; `tools/extract.py` tells the two apart by
the volume's date (`--region jpn1` forces it).

## Identity

`SYSTEM.CNF` is `BOOT = cdrom:<boot file>;1`, `TCB = 4`, `EVENT = 10`,
`STACK = 801FFF00` on every disc; only the boot file name differs.

SHA-1, and the releases whose bytes agree:

| File | Hashes | Same bytes |
|---|---|---|
| data track (`.bin`) | jpn `311e51e9...`, jpn1 `0c556057...`, eur `ba42b2b1...`, fra `638e7e1e...`, ger `500a51f9...` | none |
| `SYSTEM.CNF` | usa `ece58f8f...`, jpn/jpn1 `1dff7ab1...`, eur `f3880211...`, fra `523be67b...`, ger `4398906c...` | jpn = jpn1 |
| boot file | usa `5f8d8079...`, jpn `505c9cac...`, jpn1 `122f3ac3...`, eur `9e8bfb9e...`, fra `63a224ac...`, ger `24eb7981...` | none |
| `ACE2.DAT` | usa `3b9499fb...`, jpn `63d7ac6f...`, jpn1 `5a47c11e...`, eur `5cfd4977...`, fra `54fecadf...`, ger `3cc3fe6f...` | none |
| `ACE2.STH` | usa/jpn/jpn1 `8f71ccd5...`, eur/fra/ger `8456aad8...` | usa = jpn = jpn1; eur = fra = ger |
| `dat00.exe` | usa `7feb6f2d...`, jpn `506d9cef...`, jpn1 `07219378...`, eur `ab68c051...`, fra `f3a38aa1...`, ger `261c4af0...` | none |
| `dat01.exe` | usa `17d49748...`, jpn/jpn1 `9792e661...`, eur/fra/ger `af647f72...` | jpn = jpn1; eur = fra = ger |

The USA data track is not in this checkout (`disc/usa/` holds only the
extracted files), so its hash is not given. Full hashes:
`tools/analysis/regions.py ident`.

Looking past the PS-X EXE header, whose region string differs between areas:

- `dat01`: the USA image is byte-identical to the Japanese one (both
  releases). Europe, France and Germany share a second image.
- Boot module: Europe, France and Germany differ in three bytes, the product
  code in the memory card file name (`BESCES-00699ACECMBT2`, `-00901`,
  `-00902`). Their code is one build.
- `dat00`: six different images. France and Germany are the same size but
  separate builds (below).

So France and Germany are separate builds of `dat00` only; the boot module
and `dat01` are Europe's. Rev 1 changes the boot module, `dat00` and data
entry 10; its `dat01` and `ACE2.STH` are the first Japanese release's.

## Programs

Load address, entry point and image size are the PS-X EXE header's; the
header has no date. Code runs from the lowest address two `jal`s call (or the
empty function before crt0) to the last `jr $ra` of the main run; read-only
data is below it, initialised data after it. `$gp` and the cleared range are
read from crt0.

| Program | Release | Load | Entry | Image | Read-only | Code | Data | `$gp` | Cleared by crt0 |
|---|---|---|---|---|---|---|---|---|---|
| boot | usa | `0x801C8000` | `0x801CB614` | `0x17000` | `0x360C` | `0x1152C` | `0x24C8` | `0x801DEBF4` | `0x801DEC18`-`0x801F97F8` |
| boot | jpn | `0x801C8000` | `0x801CCBB8` | `0x18800` | `0x4BB0` | `0x113C8` | `0x2888` | `0x801E0034` | `0x801E0050`-`0x801FAC38` |
| boot | jpn1 | `0x801C8000` | `0x801CCBC0` | `0x18000` | `0x4BB8` | `0x110F4` | `0x2354` | `0x801DFD68` | `0x801DFD88`-`0x801FA968` |
| boot | eur, fra, ger | `0x801C8000` | `0x801CCBB8` | `0x18800` | `0x4BB0` | `0x1149C` | `0x27B4` | `0x801E0108` | `0x801E0128`-`0x801FAD08` |
| dat00 | usa | `0x80018000` | `0x8001BF2C` | `0xA0000` | `0x3F24` | `0x8E950` | `0xD78C` | `0x800B7088` | `0x800B7930`-`0x801F7FB8` |
| dat00 | jpn | `0x80018000` | `0x800AA300` | `0xA1800` | `0x4B24` | `0x8F92C` | `0xD3B0` | `0x800B8EC8` | `0x800B9770`-`0x801FA868` |
| dat00 | jpn1 | `0x80018000` | `0x8001CB50` | `0xA1800` | `0x4B48` | `0x8F8AC` | `0xD40C` | `0x800B8E4C` | `0x800B9700`-`0x801FA800` |
| dat00 | eur | `0x80018000` | `0x8001C0C0` | `0xA0000` | `0x40B8` | `0x8EBCC` | `0xD37C` | `0x800B74F8` | `0x800B7DA0`-`0x801F8428` |
| dat00 | fra | `0x80018000` | `0x8001D5EC` | `0xA2000` | `0x55E4` | `0x8F4AC` | `0xD570` | `0x800B9534` | `0x800B9DD0`-`0x801FA438` |
| dat00 | ger | `0x80018000` | `0x8001D5C4` | `0xA2000` | `0x55BC` | `0x8F48C` | `0xD5B8` | `0x800B94F4` | `0x800B9D80`-`0x801FA3E8` |
| dat01 | usa, jpn, jpn1 | `0x80160000` | `0x80160CC4` | `0x23000` | `0xCBC` | `0xEC7C` | `0x136C8` | `0x80182A40` | `0x80182A60`-`0x801ECF38` |
| dat01 | eur, fra, ger | `0x80160000` | `0x80160CC4` | `0x23000` | `0xCBC` | `0xED38` | `0x1360C` | `0x80182AFC` | `0x80182B20`-`0x801ECFF8` |

The stack is `0x801FFFF0` in all of them. The first Japanese `dat00` is the
odd one: its entry point is near the end of the code, because crt0 is linked
there (see "Link order").

## Functions

Another build has no symbols, so both sides are cut the same way: a piece
ends after `jr $ra` or `jr $t2` (the BIOS call stubs) and its delay slot, or
after a `break` that is not a division check. On the USA images this
finds 99% of the ELF's function starts (381 of 387 in the boot module,
1,303 of 1,311 in `dat00`, 346 of 351 in `dat01`) and adds seven that are not
(a second `jr $ra` inside a library function, the rest of crt0 after its
`break`); a miss joins a function to the piece before. Both sides are cut
alike, so a piece is a function in all but a handful of cases. Each piece is reduced
to its relocation-masked shape as in `tools/twins.py`, the two sequences are
aligned, and pieces are named after the USA functions they hold.

*Same*: identical shape in the aligned place. *gp*: identical but for
`$gp` against `lui` addressing. *Changed*: a different piece in the same
place (at least half its shape in common). *Moved*: identical shape out of
USA's order. *Only*: no counterpart. Counts are of USA pieces, bytes of USA
code in brackets.

Boot module (382 USA pieces, 70,956 bytes; Europe, France and Germany are one
column since their code is one build):

| | jpn | jpn1 | eur = fra = ger |
|---|---|---|---|
| same | 368 (67,032) | 364 (64,872) | 367 (66,304) |
| gp | 0 | 0 | 0 |
| changed | 7 (1,992) | 6 (1,880) | 8 (2,720) |
| moved | 1 (12) | 2 (280) | 1 (12) |
| only in USA | 6 (1,680) | 10 (3,684) | 6 (1,680) |
| only in the other build | 1 (1,192 bytes) | 10 (2,560) | 1 (1,192) |

`dat00` (1,306 USA pieces, 584,016 bytes):

| | jpn | jpn1 | eur | fra | ger |
|---|---|---|---|---|---|
| same | 1,225 (510,720) | 1,233 (517,936) | 1,270 (528,816) | 1,224 (492,836) | 1,224 (492,836) |
| gp | 0 | 0 | 0 | 0 | 0 |
| changed | 67 (71,196) | 62 (64,172) | 36 (54,868) | 79 (90,400) | 79 (90,400) |
| moved | 3 (344) | 2 (332) | 0 | 0 | 0 |
| only in USA | 11 (1,424) | 9 (1,244) | 0 | 3 (448) | 3 (448) |
| only in the other build | 35 (4,548) | 32 (4,164) | 1 (436) | 7 (1,904) | 7 (1,856) |

`dat01` (349 USA pieces, 60,540 bytes): Japan has the USA image. Europe,
France and Germany: 343 same (57,960), 6 changed (2,428), nothing moved,
added or missing.

Between the other builds: France and Germany differ in six changed pieces and
one replaced one (`hud_msg_post`, `hud_update_alerts`, `flt_init_mission`,
`evt_run`, `title_story_text_init`, `dmgcost_frame`, and a piece after
`menu_print`); Rev 1 differs from the first Japanese `dat00` in 14 changed
pieces, 3 missing and 2 added, and crt0's place.

### The largest differences

Size in bytes in each build; in brackets the instructions not in the longest
common alignment with USA's (inserted plus deleted); `-` no counterpart.

`dat00`, the thirty largest:

| USA function | USA | jpn | jpn1 | eur | fra | ger |
|---|---|---|---|---|---|---|
| `save_menu_run` | 2388 | 2204 (300) | 2204 (300) | 2388 (4) | 2324 (240) | 2324 (240) |
| `title_save_prompt` | 1076 | 1220 (218) | 1220 (218) | 1068 (22) | 1260 (228) | 1260 (228) |
| `keycfg_calib_draw_sticks` | 1696 | 1508 (223) | 1508 (223) | 1696 | 1796 (59) | 1796 (59) |
| `title_game_update` | 2696 | 2952 (156) | 2952 (156) | 2696 | 2872 (114) | 2872 (114) |
| `flt_frame` | 2136 | 2248 (150) | 2136 | 2136 | 2136 | 2136 |
| `acsel_draw_gauges` | 920 | 980 (129) | 980 (129) | 980 (129) | 980 (129) | 980 (129) |
| `hud_msg_post` | 652 | 716 (124) | 716 (124) | 664 (25) | 648 (27) | 664 (45) |
| `fmt_mission_time` | 488 | 488 | 488 | 464 (114) | 464 (114) | 464 (114) |
| `title_init_label_prims` | 496 | 496 | 532 (105) | 496 | 532 (91) | 532 (91) |
| `keycfg_custom_update` | 1172 | 1220 (100) | 1220 (100) | 1172 | 1220 (100) | 1220 (100) |
| `fmt_play_time` | 492 | 492 | 492 | 480 (91) | 480 (91) | 480 (91) |
| `hud_msg_draw_box` | 348 | - | - | 348 | 348 | 348 |
| `title_init_bg_prims` | 1464 | 1464 (8) | 1460 (85) | 1464 | 1464 | 1464 |
| `hud_msg_draw_text` | 316 | - | - | 316 | 316 | 316 |
| `sup_order_frame` | 876 | 912 (13) | 912 (13) | 876 | 888 (75) | 888 (75) |
| `menu_text_init` | 284 | 284 (4) | 284 (4) | 284 | - | - |
| `save_menu_draw_row` | 432 | 420 (69) | 420 (69) | 432 | 436 (71) | 436 (71) |
| `hud_phase_events` | 2848 | 2956 (63) | 2956 (63) | 2848 (8) | 2848 (12) | 2848 (12) |
| `keycfg_calib_update` | 1708 | 1528 (63) | 1528 (63) | 1708 (2) | 1684 (40) | 1684 (40) |
| `hud_init_packets` | 576 | 588 (61) | 588 (61) | 576 | 576 | 576 |
| `brief_text_frame` | 832 | 780 (59) | 780 (59) | 832 | 780 (59) | 780 (59) |
| `pad_read` | 2556 | 2572 (56) | 2572 (56) | 2572 (56) | 2572 (56) | 2572 (56) |
| `brief_open_draw` | 728 | 728 (54) | 728 (54) | 728 | 728 | 728 |
| `sup_order_layout` | 844 | 844 | 844 | 844 | 840 (53) | 840 (53) |
| `keycfg_calib_draw_twist` | 196 | - | - | 196 | 244 (42) | 244 (42) |
| `title_story_text_init` | 248 | 372 (43) | 372 (45) | 248 | 344 (32) | 344 (32) |
| `msel_choice_input` | 408 | 328 (44) | 408 | 408 | 408 | 408 |
| `_start` | 172 | - | 172 (2) | 172 | 172 (2) | 172 (2) |
| `rec_times_frame` | 2068 | 2188 (42) | 2188 (42) | 2068 | 2172 (36) | 2172 (36) |
| `hud_update_readouts` | 1880 | 1864 (28) | 1864 (28) | 1872 (40) | 1872 (40) | 1872 (40) |

Boot module, every difference:

| USA function | USA | jpn | jpn1 | eur = fra = ger |
|---|---|---|---|---|
| `boot_init_prims` | 1092 | - | - | - |
| `cdvol_fade` | 792 | 792 | - | 792 |
| `cdld_sync_cb` | 532 | 532 | - | 532 |
| `cdq_sort` | 352 | 352 | - | 352 |
| `boot_logo_fade` | 304 | 528 (84) | 528 (84) | 528 (84) |
| `cdvol_mute` | 328 | 328 | - | 328 |
| `card_write_file` | 264 | - | - | - |
| `cdld_vsync` | 664 | 664 (2) | 520 (54) | 664 |
| `cdld_start` | 436 | 396 (42) | 396 (42) | 436 |
| `card_check` | 124 | - | - | - |
| `card_format` | 104 | - | - | - |
| `boot_show_image` | 128 | 136 (4) | 164 (23) | 164 (23) |
| `card_free_blocks` | 84 | - | - | - |
| `cdld_request_count` | 192 | 148 (15) | 148 (15) | 192 |
| `disp_clear` | 156 | 156 (12) | 172 (4) | 156 |
| `cdld_init` | 112 | 100 (11) | 112 | 112 |
| `disp_set_640x240` | 156 | 156 | 156 | 196 (10) |
| `disp_set_640x480i` | 168 | 168 | 168 | 208 (10) |
| `disp_init` | 240 | 240 | 240 | 248 (10) |
| `boot_frame` | 484 | 484 | 484 | 484 (4) |
| `format` | 12 | - | - | - |
| `sys_init_hw` | 112 | 112 | 112 | 112 (2) |
| `save_boot_load` | 1128 | 1128 | 1128 | 1128 (2) |

`boot_init_prims` is replaced in every other build by a 1,192-byte piece that
shares less than half its shape. `dat01`, Europe: `main` 760 to 856
(70), `cdld_start` 396 to 436 (40), `mov_watchdog_cb` (18), `cdld_request_count`
148 to 192 (15), `sys_init_hw` (2), `cdld_vsync` (2).

### Present in one build only

- Boot module: `boot_init_prims`, `card_free_blocks`, `card_write_file`,
  `card_format`, `card_check` and the BIOS stub `format` are USA only;
  Rev 1 also lacks `cdld_sync_cb`, `cdvol_fade`, `cdvol_mute`,
  `cdq_sort` and has ten pieces of its own.
- `dat00`, Japan (both): `hud_msg_draw_text`, `hud_msg_measure`, `hud_msg_set_line`,
  `hud_msg_draw_box`, `title_goto_top`, `keycfg_response_update`, `keycfg_calib_draw_twist`,
  `gamecfg_set_defaults`, `rec_times_init` have no counterpart; 32 to 35 pieces of
  their own (4.2 to 4.5 KB). France and Germany lack `keycfg_response_update`,
  `gamecfg_set_defaults` and `menu_text_init` and have seven pieces of their own, two
  of them straight after `menu_print`. Europe has one piece of its own,
  after `msel_cam_to_point`.

## Link order

The question that matters for the sixteen *between* files of
`docs/dat00.md`: does any build link the game's objects in another order?
It does not. In every release, every piece that has a counterpart lies in
USA's order, with three kinds of exception, none of which moves a block of
game code:

1. **crt0 in the first Japanese `dat00`.** `_start` (168 bytes here, 172 in
   USA) and the `InitHeap` stub are at `0x800AA300` and `0x800AA480`, among
   the SDK at the end of the code, instead of at the start (no 8-byte empty
   function precedes it there: its `__main` is a 112-byte function after
   `_start`, which runs a table of functions); the game code then begins
   directly after the read-only data. Rev 1 has USA's order. The startup
   object went to a different place on the link line; nothing else moved.
2. **The `write` BIOS stub in the boot module.** USA has it among the other
   stubs before `close`; every other release has it after `putchar`. USA
   also links `format`, which no other release does. The stubs are pulled
   from the library in order of first reference, so this is library order,
   not a game object.
3. **Two changes inside game files, both releases of Japan:**
   - At the end of `title_screens.c`: USA has `title_screen5_init` (empty),
     `title_screen5_update`, then `title_goto_top`, the first function of the
     *between* file `5AF00.c`. Japan has a 32-byte function of its own, the
     twin of `title_screen5_update`, a 44-byte function, then the empty function,
     then the twin of `disp_clear_frame`. The 44-byte function is the ancestor
     of `title_goto_top`: `title_screen5_update`'s twin calls it where USA's calls
     `title_goto_top`, and like it, it sets two byte flags (and calls the empty
     function). In Japan it lies between two functions that USA puts in
     `title_screens.c`.
   - `fmt_int_right` (number to text, in the *between* file `6991C.c`) is,
     in Japan, between the twins of `debrief_draw_amount` and `debrief_sum_credit`,
     inside USA's `70DCC.c`; its USA place holds an unrelated 80-byte
     function. The function changed objects between the two versions.

What it implies for the between ranges:

- `5AF00.c` (`0x80072F00`-`0x80073D60`): a lead, not proof. If
  `title_screen5_init` and `title_screen5_update` were in one object in Japan, as they
  are in USA, `title_goto_top`'s ancestor was in that object too, which puts
  `title_goto_top` in `title_screens.c` and moves the start of the between file to
  `0x80072F14`. That assumes the source file that held them did not change
  its membership between April and July 1997, and the empty function did move
  inside it. The build allows either placement.
- `6991C.c`: nothing. `fmt_int_right` is inside the range, not at an edge,
  and its move says only that the object holding it was edited.
- The other fourteen: nothing. Around and inside each, the other builds
  change some functions (most often by a few instructions) and add or drop
  none at the edges, in the same order as USA.

No game object's `.text` is padded in any build (the only zero words between
pieces are in the SDK), so where an object ends does not show in the code of
another build either. The between files own almost no data, so the
read-only and small data of the other builds cannot help them. What would
still settle them is a build with another link order (a demo disc) or a
symbol file.

## Compiler and SDK

No sign of a different compiler or SDK anywhere:

- All three programs of all six releases carry the same Psy-Q stamps:
  `sys.c` 1.129, `bios.c` 1.81, `intr.c` 1.74.
- Every SDK function of `dat00` (323 pieces) and `dat01` (283) has the
  identical shape in every build; in the boot module all 280 do but the two
  stubs above.
- No piece anywhere matches only once the addressing mode is ignored (the
  *gp* rows are all zero): no unit changed its `-G` setting. The count of
  `$gp`-relative loads, stores and `addiu` in the code moves only with the
  changed functions (`dat00`: 8,835 USA, 8,836 to 8,878 elsewhere; boot module
  279 to 285; `dat01` 285 in both images).

## ACE2.DAT

226 entries in every release. Entries whose bytes agree are joined with `=`;
size against USA in jpn, jpn1, eur, fra, ger order.

| Entries | Same bytes | Size against USA |
|---|---|---|
| 0 (`dat00`) | all differ | +6,144, +6,144, 0, +8,192, +8,192 |
| 1 (`dat01`) | usa; jpn = jpn1; eur = fra = ger | 0 (usa and jpn differ in the header only) |
| 2 | usa = eur = fra = ger; jpn = jpn1 | 0 |
| 3 | usa = eur; jpn = jpn1; fra; ger | 0, 0, 0, +7,236, +7,236 |
| 4-5 | all the same | 0 |
| 6-9 | usa = jpn = jpn1 = eur; fra; ger | 0, 0, 0, +7,108, +7,108 |
| 10 | usa = jpn1 = eur; jpn; fra; ger | 0, 0, 0, +7,108, +7,108 |
| 11-29 | usa = jpn = jpn1 = eur; fra; ger | 0, 0, 0, +7,108, +7,108 |
| 30-77 | all the same | 0 |
| 78-167 | usa; jpn = jpn1; eur; fra; ger | -5,056, -5,056, 0, -360, -76 |
| 168-225 | all the same | 0 |

## Language data

France and Germany translate in two places:

- `dat00`: their strings (`Continuer`, `Fortsetzen`, the save prompts) are in
  `dat00`'s own data, next to the English ones, and a few functions differ
  between the two (above), so each is its own `dat00` build.
- `ACE2.DAT`: the title screen (entry 3), the mission briefings (6-29, each
  7,108 bytes larger) and the mission data (78-167) are their own.

Their boot module and `dat01` are Europe's. Europe itself is English: its
`ACE2.DAT` differs from USA's only in entries 0, 1 and 78-167, which have the
USA sizes. Japan's briefing entries are byte-identical to USA's, but for
entry 10 in the first release.

## Supporting another release

The C would be shared, with the differing functions under `#if` on a region
macro; everything else is configuration: a splat file and symbol file per
release and program (`tools/twins.py` can carry the names over by its address
map), and the read-only and initialised data, which stays assembly. Counts are
pieces that would need a regional variant (changed, missing or added), USA
code otherwise. The boot module's count leaves out the two BIOS stubs, which
follow from the library.

| Release | Boot module | `dat00` | `dat01` | Total | Notes |
|---|---|---|---|---|---|
| eur | 15 | 37 | 6 | 58 | `dat00` the same size as USA's; boot and `dat01` shared with fra and ger |
| fra | 15 | 89 | 6 | 110 | boot and `dat01` as eur; `dat00` 7 pieces from ger |
| ger | 15 | 89 | 6 | 110 | as fra |
| jpn1 | 27 | 105 | 0 | 132 | `dat01` is USA's image; built, "Building the Japanese releases" |
| jpn | 14 | 116 | 0 | 130 | plus crt0's place in the `dat00` link; 19 pieces from jpn1 in `dat00`; built |

Recommended order:

1. **Europe.** The fewest changes; its boot module and `dat01` then serve
   France and Germany unchanged (one string differs in the boot module).
2. **France and Germany together**, one `dat00` each over the Europe work;
   they differ from each other in seven pieces.
3. **Japan Rev 1.** `dat01` needs nothing but configuration; `dat00` has the
   most added code and the boot module the most rewritten.
4. **Japan.** Rev 1 plus 19 pieces and a link order with crt0 late (in the
   end it took three `#if`s as well as configuration: crt0 lies inside
   `libetc.c`'s range).

The work does not block the USA decompilation and is best started once the
functions the other releases change are in C, so each `#if` is written once.

## Building the European release

`config/eur/` configures `eur` (SCES_006.99) for all three programs, and
`make REGION=eur` (after `tools/extract.py --region eur` and
`make split REGION=eur`) builds it and ends "rebuilds byte-identical" for the
boot module, `dat00` and `dat01`. `make` alone is still the USA build;
`make progress` lists the state of each release under "releases".

What is shared and what is not:

- **The C is the USA C.** The Makefile defines `REGION_USA` or `REGION_EUR`
  (from `REGION`), and `include/common.h` derives the rest:
  `REGION_PAL` (Europe, 50 Hz), `NTSC_PAL(n, p)` for a frame-rate constant
  (most are 5/6 of USA's), `USA_EUR(u, e)` for any other constant, and
  `INCLUDE_REGION_ASM(dir, name)` for a function still in the other
  release's assembly (splat and the stub counters do not see it, so the
  USA counts are unchanged). Larger differences are `#ifdef REGION_EUR`
  blocks inside the function. For a release other than usa the Makefile
  rewrites `"asm/<region>/` in the preprocessed C to its own asm folder.
- **Per release:** `config/eur/region.mk` (boot file, entry points, region
  tag), the splat files, `gp.ld`, and per program a symbol file and
  `code_labels*.txt` (labels inside functions that the C reaches; the
  linker reads them, splat does not). The eur split disassembles every
  function (`disassemble_all`), and the Makefile leaves out the read-only
  data a C unit owns.
- **`tools/regionmap.py eur --write`** writes the splat files and symbol
  files from the USA ones: pieces aligned by `tools/twins.py`, code
  addresses mapped through the alignment, data addresses by the relocated
  fields of paired instructions (identical pieces outvote changed ones).
  Each symbol file keeps the lines after `// --- own symbols of this
  release ---` across rewrites; Europe's own functions go there.
  `--pieces` lists the pieces that differ, `--lookup` maps one address.

Of the 58 differing pieces, everything is C but two functions:
`boot_init_prims` (boot module; the best draft is two words off) and the BIOS
stub `write` (assembly, as in USA). `dat01`'s `main` is C (the permuter found
`limit = limit * 50 / 60; mov_vblank_limit = limit;`). Europe adds one function, `func_8008A1C4` (`dat00`, a caption under
the aircraft-select gauges at difficulty 0).

What changed for Europe, in short: 50 Hz timing (frame counts, the movie and
CD streaming rates, clocks), the PAL screen offsets and `SetVideoMode(1)`,
the memory card save name and header, the confirm and cancel buttons
(`pad_read`'s masks, and `pad_pressed` bits where USA reads
`pad_raw_pressed`), some button icons, the title logo as three sprites, the
HUD message queue's delays, and the key-configuration types.

## Building France and Germany

`config/fra/` and `config/ger/` configure `fra` (SCES_009.01) and `ger`
(SCES_009.02) as `config/eur/` does Europe, and `make REGION=fra`,
`make REGION=ger` (after extracting and `make split REGION=<tag>`) end
"rebuilds byte-identical" for all three programs.

- **Macros.** `include/common.h` defines `REGION_EUROPE` for eur, fra and
  ger (one build of the boot module and of `dat01`; Europe's variants of
  `dat00` hold for France and Germany too) and `REGION_FRA_GER` for the
  two translations; `REGION_PAL`, `NTSC_PAL` and `USA_EUR` follow
  `REGION_EUROPE`. `USA_FRG(u, f)` is a constant France and Germany change,
  `USA_FRA_GER(u, f, g)` one each changes. The memory card file name is the
  boot module's only difference (`save_read_file`).
- **The caption.** France and Germany print a caption at the foot of most
  menu screens (`func_8008BFE8`, which calls the caption printer
  `func_800825B0`, which maps accented characters through
  `func_80082514`); `MENU_CAPTION(s)` in `dat00/functions.h` is that call
  there (Japan's printer in Japan, "Building the Japanese releases"). Their
  captions are tables of their own (`D_800B0A98` and on, in
  `dat00/variables.h`, which Japan shares).
- **The briefing block** (`brief_data`) is laid out differently, its texts
  being longer: its offsets are `USA_FRG(...)` in the C, and the `pad` of
  `Blk7EFC_C28` and `N12F8`.
- **Functions of their own.** Three USA functions rewritten by more than
  half keep their USA names in the two symbol files (`keycfg_response_update`,
  `gamecfg_set_defaults`, `menu_text_init`: the callers are the same). Their
  own: `func_80082514`, `func_800825B0`, `func_8008BFE8` and the C library's
  `strcpy` (in C, `libapi.c`).
- **One name in both.** The C is shared, but France and Germany lay out
  `dat00` differently. Germany's own functions take France's `func_`
  names, and `config/ger/regionmap.txt` says `names-from fra` (so split fra
  with `make split REGION=fra` before `regionmap.py ger --write`): the data
  splat names `D_<address>` in France's split (and USA lacks) is written to
  Germany's symbol file under France's name, mapped through the code of the
  two. Cleared data cannot be named that way (splat names every address
  the code reaches after the address, whatever the symbol file says), so
  the few such variables the C uses have names in both own-symbol sections
  (`caption_modes`, `caption_sprts`, `caption_count`,
  `title_story_captions`); `regionmap.py` reports the rest as collisions.
- **`config/<tag>/regionmap.txt`** also fixes subsegment starts the mapping
  gets wrong: the read-only data after `sys_load.c`, `menu_widgets.c` and `70DCC.c`,
  where translated strings come before USA's first.
- **Tools.** `trycc.py --region` and `asmdiff.py --region` resolve `$gp`
  against the release's value; `make progress` counts a release's
  `INCLUDE_REGION_ASM` lines by evaluating the `REGION_` conditions.

Of the 110 differing pieces each, everything is C but six functions:
Europe's two (`boot_init_prims` and the stub `write`) and one in `dat00`,
`keycfg_calib_update` (a near-miss draft, 4 words, a compare's operand
order). `sup_order_layout` (FAKE(var): a copy of `rec`), `save_menu_run`
(FAKE(block): identical `if (mode)` arms) and `dat01`'s `main` were matched
with the permuter's form. The
same C builds both releases; where they differ it is constants
(`USA_FRA_GER`) and caption tables, not code.

Most of the change is the caption: over twenty `dat00` functions gain a
`MENU_CAPTION` call, and a few lose the `menu_print` lines the caption
replaces (`save_menu_run`, `save_menu_draw_row`). Besides it: the radio
messages are numbered differently (`hud_msg_post`, `flt_init_mission`),
the briefing block's offsets (above), the wingman order records shrink
from 0x28 bytes to 8 (`sup_order_layout`, `sup_order_frame`), the title
labels are cut differently (`title_init_label_prims`), and the story
sequences carry captions (`title_story_text_init`).

## Building the Japanese releases

`config/jpn1/` and `config/jpn/` configure Japan's Rev 1 and first release
(both `SLPS_008.30`), and `make REGION=jpn1`, `make REGION=jpn` (after
`tools/extract.py` and `make split REGION=<tag>`) end "rebuilds
byte-identical" for all three programs. Configure and split jpn1 before jpn,
whose names come from Rev 1's split.

- **Macros.** `include/common.h` defines `REGION_JAPAN` for both, besides
  `REGION_JPN1` and `REGION_JPN` from the Makefile. `USA_JPN(u, j)` is a
  constant both change, `USA_JPN_JPN1(u, j, r)` one they change apart, and
  `USA_EUR_JPN(u, e)` one they share with Europe (the button masks in
  `pad_read`, `menu_draw_confirm`). Where Japan reads the buttons as Europe
  does, the Europe conditions inside the function take Japan too
  (`opt_adjust_screen`, `msel_map_frame`, `debrief_frame`, `rank_frame`,
  `boot_logo_fade`; `boot_show_image` in Rev 1 only).
- **What is shared.** `dat01` is USA's image: `tools/regionmap.py` maps
  equal images through the identity, and the C needs nothing. The boot
  module's `boot_init_prims` is Europe's replacement (one `#if`), the
  BIOS stub `write` is after `putchar` as in Europe, and the memory card
  helpers USA alone has are missing. `strcpy` is linked where France and
  Germany link it, from the same C.
- **Rev 1 and the first release.** One C for both: a function both change is
  `#ifdef REGION_JAPAN`, and the Makefile reads its `INCLUDE_REGION_ASM`
  from the release being built. The first release takes Rev 1's names for
  their own functions (`config/jpn/`'s own-symbols section gives each
  `func_` its address there) and `names-from jpn1` for data. Where they
  differ: the first release's boot module has USA's CD loader and queue
  (`cdld_sync_cb`, `cdvol_fade`, `cdvol_mute`, `cdq_sort`, `cdld_ready_cb`
  in USA's place; Rev 1's are `#ifdef REGION_JPN1`) and a `cdld_init` of its
  own; its `dat00` changes eight more functions (`REGION_JPN`: `flt_frame`,
  `flt_init_gfx` constants only, `flt_init_light`, `death_pick_blast`,
  `hud_draw_gauges`, `keycfg_draw_label`, `msel_choice_input`) and has
  USA's `title_init_label_prims` and Rev 1's `title_top_update` constants.
- **crt0 in the first release** is linked inside `libetc.c`'s range, between
  `GetVideoMode` and `_SpuInit` (between libetc's last object and libspu's
  first, where the other releases have crt0's two data words): `_start`, a 112-byte `__main` that runs a
  table of functions (main calls it), a second such runner and the
  `InitHeap` stub, which the others link first in `libapi.c`. So
  `flt_main.c`'s `__main` and `_start` and `libapi.c`'s `InitHeap` are
  `#ifndef REGION_JPN`, and `libetc.c` includes the four at its end.
- **Link order of title_screens.c.** `title_goto_top`'s ancestor is the
  last function but one of `title_screens.c`, after `title_screen5_update`
  (see "Link order"); 5AF00.c starts at `disp_clear_frame`
  (`config/<tag>/regionmap.txt`). Japan's `title_screen5_init` is a
  32-byte function in USA's place and the empty one follows
  `title_goto_top`.
- **Names.** USA functions rewritten by more than half keep their USA names
  in the own-symbols sections, being called from the same places:
  `boot_init_prims`, `cdvol_fade`, `cdvol_mute`, `cdq_sort` (Rev 1),
  `hud_msg_draw_box`, `keycfg_response_update`, `keycfg_calib_draw_twist`,
  `gamecfg_set_defaults`, `rec_times_init`, `title_goto_top`,
  `title_screen5_init`. `tools/regionmap.py` lets an own symbol win over a
  generated one of the same name, and gives the linker a name the C uses
  that lost its address to another variable (USA's `rsin_tbl_minus_c00`
  lands on `keycfg_rows_negcon` in Rev 1).
- **Read-only data.** As in France and Germany, the strings after the jump
  tables of `sys_load.c`, `menu_widgets.c` and `70DCC.c` start with Japan's
  own (`regionmap.txt`).
- **The caption.** Japan prints a caption under the menus as France and
  Germany do, with a printer of its own, `caption_print`: `MENU_CAPTION(s)`
  in `dat00/functions.h` is that call in Japan, France's `func_8008BFE8`
  there, and nothing elsewhere; `HAS_CAPTION` is defined where there is
  one. Japan's caption tables take France's names (`D_800B0A98` and on) in
  the own-symbols sections of both releases, as does `title_story_captions`.
  The C of France's caption functions is Japan's too; where Japan differs,
  `keycfg_yaw_update` shows the first TYPE caption (`D_800B0AA4[0]`) for
  yaw 0, `brief_text_frame`'s captions are 0x28 bytes (`USA_JPN`),
  `sup_order_frame` keeps USA's order records and prints the record's text,
  `dmgcost_frame` has a caption of Japan's alone (`D_800B1A48`), and
  `acsel_draw_gauges`, `gamecfg_set_defaults`, `flt_init_mission` and
  `title_story_text_draw` take France's or Japan's constants (`USA_JPN`,
  `USA_JPN_JPN1`).

Of the differing pieces, these are C: in Rev 1's `dat00` 45 of the 62 USA
functions it changes, in the first release's 46 of 67. Before the caption
was shared: `brief_init_prims`, `debrief_frame`, `evt_run`, `flt_draw`,
`hud_update`, `hud_update_alerts`, `keycfg_select_pad`,
`menu_draw_confirm`, `menu_text_init`, `msel_map_frame`,
`opt_adjust_screen`, `pad_read`, `rank_frame`, `save_sys_init`, with
`title_top_update` in Rev 1, `flt_init_gfx` and `map_draw_tris` in the
first release, whose piece differed only by crt0's data words. With France's
caption C: `keycfg_exit_store`, `keycfg_mode_update`, `keycfg_type_update`,
`keycfg_vibration_update`, `keycfg_yaw_update`, `keycfg_custom_update`,
`gamecfg_update`, `save_draw_status`, `msel_arsenal_frame`,
`msel_data_frame`, `msel_system_frame`, `msel_mission_frame`,
`acsel_draw_gauges`, `brief_text_frame`, `sup_order_frame`,
`dmgcost_frame`, `flt_init_mission`, `title_story_text_draw`, and
`fmt_int_right` (6991C.c's C, linked in `70DCC.c` in Japan). With Japan's
calls to its caption functions in `#ifdef REGION_JAPAN` blocks:
`menu_init_common`, `menu_init_data`, `dmgcost_init`, `rec_log_start`,
`rec_log_frame`, `rec_times_frame`, `title_ending_update`,
`title_init_state`, `title_rank_init`, `title_rank_update` and
`title_game_update`, and `rec_times_init`, `title_goto_top` and
`title_screen5_init` of the functions rewritten under USA names. In the boot
module, besides the CD functions below, 2 of Rev 1's 6 changed functions and
1 of the first release's 7 are C.

Japan's 25 own functions in `dat00` are C, under `#ifdef REGION_JAPAN`
where it links them, named in the own-symbols sections of both releases:
the caption printer `caption_print` (`MENU_CAPTION`) and what it draws
with (a cache of 256 Kanji ROM glyphs in VRAM, `caption_glyphs_clear`,
`caption_glyphs_load`, `caption_glyph_load`, `caption_glyph_outline`, and
80 sprites a buffer, `caption_init_sprts`, `caption_draw_str`,
`caption_draw_glyph`), a loader per screen of its captions' glyphs
(`*_load_captions`), the uncalled `hud_msg_load_kanji` and the empty
`func_80073E64`. Rev 1's caption tables of the title screens take France's
names (`D_800AF7FC` and on).

The rest are still the release's own assembly: in `dat00` 17 rewritten
functions (22 in the first release), 2 rewritten under USA names
(`hud_msg_draw_box`, `keycfg_calib_draw_twist`) and crt0's four in the
first release; in the boot module the remaining rewritten functions and
Rev 1's own, with `write`. Of those, the ones close to a release's C differ
in code, not only in constants: statements added or dropped
(`death_update`, `hud_reset_state`, `title_save_prompt` without
the last of `title_save_msgs`), and, in the first release, `death_pick_blast`,
`keycfg_draw_label` and `flt_init_light`. Rev 1's boot `cdvol_fade`, `cdvol_mute` and `cdld_ready_cb` are `dat00`'s
C (`src/dat00/cd_loader.c`) rather than the boot module's, under
`#ifdef REGION_JPN1` (`cdld_ready_cb` twice, once where Rev 1 links it); both
Japanese releases' `cdld_request_count` is the boot module's C without the
50/60 scaling. Own functions still assembly: 31 in Rev 1, 35 in the first
release.

What changed for Japan, as far as the shapes show: the HUD message box
(three USA functions replaced by one, `hud_msg_draw_box` and `hud_msg_post`
rewritten), a caption under the menus as in France and Germany (above),
Europe's confirm and cancel buttons, other HUD message numbers, and, in
Rev 1, a rewritten CD loader and queue in the boot module.
