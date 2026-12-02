# Other releases

A first survey of the five releases besides the USA one: what each disc
holds, which files they share, how far each program's code is from the USA
build, and what supporting each would take. Only the USA release is built.
Nothing here is configured yet.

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
name of the first Japanese release, so `tools/extract.py` cannot tell the two
apart: extract it with `--region jpn1`.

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
one replaced one (`func_80036190`, `func_80037360`, `func_800472CC`,
`func_8005E1A4`, `func_80071F44`, `func_8009D22C`, and a piece after
`func_80080428`); Rev 1 differs from the first Japanese `dat00` in 14 changed
pieces, 3 missing and 2 added, and crt0's place.

### The largest differences

Size in bytes in each build; in brackets the instructions not in the longest
common alignment with USA's (inserted plus deleted); `-` no counterpart.

`dat00`, the thirty largest:

| USA function | USA | jpn | jpn1 | eur | fra | ger |
|---|---|---|---|---|---|---|
| `func_80087D18` | 2388 | 2204 (300) | 2204 (300) | 2388 (4) | 2324 (240) | 2324 (240) |
| `func_80071980` | 1076 | 1220 (218) | 1220 (218) | 1068 (22) | 1260 (228) | 1260 (228) |
| `func_80077CC4` | 1696 | 1508 (223) | 1508 (223) | 1696 | 1796 (59) | 1796 (59) |
| `func_80070C38` | 2696 | 2952 (156) | 2952 (156) | 2696 | 2872 (114) | 2872 (114) |
| `func_8002A060` | 2136 | 2248 (150) | 2136 | 2136 | 2136 | 2136 |
| `func_80090D58` | 920 | 980 (129) | 980 (129) | 980 (129) | 980 (129) | 980 (129) |
| `func_80036190` | 652 | 716 (124) | 716 (124) | 664 (25) | 648 (27) | 664 (45) |
| `func_80082E0C` | 488 | 488 | 488 | 464 (114) | 464 (114) | 464 (114) |
| `func_800706F8` | 496 | 496 | 532 (105) | 496 | 532 (91) | 532 (91) |
| `func_8007687C` | 1172 | 1220 (100) | 1220 (100) | 1172 | 1220 (100) | 1220 (100) |
| `func_80082C20` | 492 | 492 | 492 | 480 (91) | 480 (91) | 480 (91) |
| `func_80037204` | 348 | - | - | 348 | 348 | 348 |
| `func_8006F3D8` | 1464 | 1464 (8) | 1460 (85) | 1464 | 1464 | 1464 |
| `func_80035F74` | 316 | - | - | 316 | 316 | 316 |
| `func_8008E154` | 876 | 912 (13) | 912 (13) | 876 | 888 (75) | 888 (75) |
| `func_8007FEE4` | 284 | 284 (4) | 284 (4) | 284 | - | - |
| `func_800889A0` | 432 | 420 (69) | 420 (69) | 432 | 436 (71) | 436 (71) |
| `func_80038740` | 2848 | 2956 (63) | 2956 (63) | 2848 (8) | 2848 (12) | 2848 (12) |
| `func_80077554` | 1708 | 1528 (63) | 1528 (63) | 1708 (2) | 1684 (40) | 1684 (40) |
| `func_80035D00` | 576 | 588 (61) | 588 (61) | 576 | 576 | 576 |
| `func_8008B8D8` | 832 | 780 (59) | 780 (59) | 832 | 780 (59) | 780 (59) |
| `func_8005F508` | 2556 | 2572 (56) | 2572 (56) | 2572 (56) | 2572 (56) | 2572 (56) |
| `func_80094AE4` | 728 | 728 (54) | 728 (54) | 728 | 728 | 728 |
| `func_8008D2CC` | 844 | 844 | 844 | 844 | 840 (53) | 840 (53) |
| `func_80077C00` | 196 | - | - | 196 | 244 (42) | 244 (42) |
| `func_80071F44` | 248 | 372 (43) | 372 (45) | 248 | 344 (32) | 344 (32) |
| `func_80089C6C` | 408 | 328 (44) | 408 | 408 | 408 | 408 |
| `_start` | 172 | - | 172 (2) | 172 | 172 (2) | 172 (2) |
| `func_800870A4` | 2068 | 2188 (42) | 2188 (42) | 2068 | 2172 (36) | 2172 (36) |
| `func_8003A158` | 1880 | 1864 (28) | 1864 (28) | 1872 (40) | 1872 (40) | 1872 (40) |

Boot module, every difference:

| USA function | USA | jpn | jpn1 | eur = fra = ger |
|---|---|---|---|---|
| `func_801CBAC4` | 1092 | - | - | - |
| `cdvol_fade` | 792 | 792 | - | 792 |
| `cdld_sync_cb` | 532 | 532 | - | 532 |
| `func_801CF174` | 352 | 352 | - | 352 |
| `func_801CBF08` | 304 | 528 (84) | 528 (84) | 528 (84) |
| `cdvol_mute` | 328 | 328 | - | 328 |
| `func_801D0B04` | 264 | - | - | - |
| `cdld_vsync` | 664 | 664 (2) | 520 (54) | 664 |
| `cdld_start` | 436 | 396 (42) | 396 (42) | 436 |
| `func_801D0DA4` | 124 | - | - | - |
| `func_801D0D3C` | 104 | - | - | - |
| `func_801CCC90` | 128 | 136 (4) | 164 (23) | 164 (23) |
| `func_801D0958` | 84 | - | - | - |
| `cdld_request_count` | 192 | 148 (15) | 148 (15) | 192 |
| `func_801CCB58` | 156 | 156 (12) | 172 (4) | 156 |
| `cdld_init` | 112 | 100 (11) | 112 | 112 |
| `func_801CCA14` | 156 | 156 | 156 | 196 (10) |
| `func_801CCAB0` | 168 | 168 | 168 | 208 (10) |
| `func_801CD598` | 240 | 240 | 240 | 248 (10) |
| `func_801CD288` | 484 | 484 | 484 | 484 (4) |
| `format` | 12 | - | - | - |
| `func_801CD528` | 112 | 112 | 112 | 112 (2) |
| `func_801CFC58` | 1128 | 1128 | 1128 | 1128 (2) |

`func_801CBAC4` is replaced in every other build by a 1,192-byte piece that
shares less than half its shape. `dat01`, Europe: `func_801611E0` 760 to 856
(70), `cdld_start` 396 to 436 (40), `func_80160E50` (18), `cdld_request_count`
148 to 192 (15), `func_80161054` (2), `cdld_vsync` (2).

### Present in one build only

- Boot module: `func_801CBAC4`, `func_801D0958`, `func_801D0B04`,
  `func_801D0D3C`, `func_801D0DA4` and the BIOS stub `format` are USA only;
  Rev 1 also lacks `cdld_sync_cb`, `cdvol_fade`, `cdvol_mute`,
  `func_801CF174` and has ten pieces of its own.
- `dat00`, Japan (both): `func_80035F74`, `func_800360B0`, `func_80036100`,
  `func_80037204`, `func_80072F00`, `func_80075AE8`, `func_80077C00`,
  `func_80078EB8`, `func_8008709C` have no counterpart; 32 to 35 pieces of
  their own (4.2 to 4.5 KB). France and Germany lack `func_80075AE8`,
  `func_80078EB8` and `func_8007FEE4` and have seven pieces of their own, two
  of them straight after `func_80080428`. Europe has one piece of its own,
  after `func_80089E04`.

## Link order

The question that matters for the sixteen *between* files of
`docs/dat00.md`: does any build link the game's objects in another order?
It does not. In every release, every piece that has a counterpart lies in
USA's order, with three kinds of exception, none of which moves a block of
game code:

1. **crt0 in the first Japanese `dat00`.** `_start` (168 bytes here, 172 in
   USA) and the `InitHeap` stub are at `0x800AA300` and `0x800AA480`, among
   the SDK at the end of the code, instead of at the start (no 8-byte empty
   function precedes it there, so USA's `__main` has no counterpart); the game code then begins
   directly after the read-only data. Rev 1 has USA's order. The startup
   object went to a different place on the link line; nothing else moved.
2. **The `write` BIOS stub in the boot module.** USA has it among the other
   stubs before `close`; every other release has it after `putchar`. USA
   also links `format`, which no other release does. The stubs are pulled
   from the library in order of first reference, so this is library order,
   not a game object.
3. **Two changes inside game files, both releases of Japan:**
   - At the end of `588E8.c`: USA has `func_80072E48` (empty),
     `func_80072E50`, then `func_80072F00`, the first function of the
     *between* file `5AF00.c`. Japan has a 32-byte function of its own, the
     twin of `func_80072E50`, a 44-byte function, then the empty function,
     then the twin of `func_80072F14`. The 44-byte function is the ancestor
     of `func_80072F00`: `func_80072E50`'s twin calls it where USA's calls
     `func_80072F00`, and like it, it sets two byte flags (and calls the empty
     function). In Japan it lies between two functions that USA puts in
     `588E8.c`.
   - `func_80082FF4` (number to text, in the *between* file `6991C.c`) is,
     in Japan, between the twins of `func_8009A988` and `func_8009AA80`,
     inside USA's `70DCC.c`; its USA place holds an unrelated 80-byte
     function. The function changed objects between the two versions.

What it implies for the between ranges:

- `5AF00.c` (`0x80072F00`-`0x80073D60`): a lead, not proof. If
  `func_80072E48` and `func_80072E50` were in one object in Japan, as they
  are in USA, `func_80072F00`'s ancestor was in that object too, which puts
  `func_80072F00` in `588E8.c` and moves the start of the between file to
  `0x80072F14`. That assumes the source file that held them did not change
  its membership between April and July 1997, and the empty function did move
  inside it. The build allows either placement.
- `6991C.c`: nothing. `func_80082FF4` is inside the range, not at an edge,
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
| jpn1 | 27 | 105 | 0 | 132 | `dat01` is USA's image |
| jpn | 14 | 116 | 0 | 130 | plus crt0's place in the `dat00` link; 19 pieces from jpn1 in `dat00` |

Recommended order:

1. **Europe.** The fewest changes; its boot module and `dat01` then serve
   France and Germany unchanged (one string differs in the boot module).
2. **France and Germany together**, one `dat00` each over the Europe work;
   they differ from each other in seven pieces.
3. **Japan Rev 1.** `dat01` needs nothing but configuration; `dat00` has the
   most added code and the boot module the most rewritten.
4. **Japan.** Rev 1 plus 19 pieces and a link order with crt0 late, which
   needs its own link script but no source change.

The work does not block the USA decompilation and is best started once the
functions the other releases change are in C, so each `#if` is written once.
