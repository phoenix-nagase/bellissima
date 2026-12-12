# The file formats

Every file the game reads from the disc, laid out so that an importer can
be written from this page and the headers it links. All values are little
endian. The archive and its table are in [`disc.md`](disc.md); which
scene reads which entry, the heap and the loader in
[`dat00.md`](dat00.md), "Loading the archive". The records named here are
defined, with a comment per field, in
[`include/dat00/structs.h`](../include/dat00/structs.h) and
[`include/structs.h`](../include/structs.h); this page gives where each
lies and what reads it.

What was checked against the USA disc (part counts, record sizes, which
parts are the same in every entry) says so; the rest is read from the
code.

## The disc

| File | Format | Read by |
|---|---|---|
| `SYSTEM.CNF` | the console's boot text | the BIOS |
| `SLUS_004.04` | PS-X EXE ([`executable.md`](executable.md)) | the BIOS |
| `ACE2.DAT` | the archive: a table, 226 entries ([`disc.md`](disc.md)) | `filetab_read` (boot module), then `cdq_load_list`, `cdq_load_entry` |
| `ACE2.STH` | the table of `ACE2.STP`, same form, 68 entries | `filetab_read` |
| `ACE2.STP` | CD-XA streams: music and movies | the CD-ROM drive, through `cdld_stream_step` (music) and `dat01`'s `mov_play` (movies) |

### Tables

`filetab_read` (`src/cd_loader.c`, twin in each program) reads the tables
of `ACE2.DAT` and `ACE2.STH` into low RAM, `0x80016804` on, as table 0
and table 1, and turns every entry's offset into a CD position:
table 0's from the start of `ACE2.DAT`, table 1's from the start of
`ACE2.STP` (the file found third). `filetab_entry(t, n)` returns entry
`n` of table `t`.

```
u32 version             1
u32 count
entry[count]:
    u32 word            ACE2.DAT: size in 4-byte words (bits 0-27), kind (bits 28-31)
                        ACE2.STH: length (bits 0-27), XA channel (bits 28-30), bit 31 a movie
    u32 offset          in 2048-byte sectors from the start of the data file
```

In `ACE2.STH` (checked on the USA disc) entries 0 to 63 are music, each
on one of channels 0 to 6 of an interleaved run (entries 0 to 6 start on
sectors 0 to 6); entries 64 to 67 have bit 31 set and are the movies
`dat01` plays (`main` in `src/dat01/movie.c`: `0x40 + n`, `n` the
opening 0 or ending 1 to 3 from `game_state->ending`). For a movie the
length is in sectors: `dat01` allows `length * 6 / 15` vertical blanks
(at 150 sectors a second, inferred) and takes `length / 5` as its last
frame. The unit of a music entry's length is not established.

## Packs

Most data entries of `ACE2.DAT` are packs:

```
u32 size                the entry's size in bytes
u32 count
u32 offset[count]       of each part, from the start of the entry
```

`sys_load_pack(ids, n, keep, slot)` (`sys_load.c`) reads `n` entries one
after another and stores a pointer to each part in `sys_parts[slot]`
onward (with `keep` negative, the entry's own address alone). A part is
often a pack itself, without the size word: a count, then offsets from
the count. The entries from 179 on have no size word either. `PackHdr`
is the form.

A **TIM pack** is a pack of TIM images; `sys_load_tim_pack` uploads
each. A **model pack** is a pack of models (below).

### Relocated blocks

Two parts carry offsets that the code turns into pointers in place, the
first time they are used, and mark as done:

- The mission block (flight pack part 2, `Reloc`): a word, non-zero on
  the disc, then twelve offsets from the block's start.
  `flt_link_mission` (`flt_init.c`) adds the block's address to each and
  clears the word. The sections are in [`missions.md`](missions.md).
- The HUD block (flight pack part 7, `HudBlock`): a word, 0 on the disc,
  then five offsets; `hud_init` (`hud_init.c`) adds the address and sets the
  word to 1.

A port that loads a pack once and reuses it, or loads it again, has to
keep to this: the conversion runs only while the word says it has not.

## Flight packs: entries 78 to 167

Three entries a mission, one per difficulty level: entry `base + level`
(`sys_load_flight`, `sys_load.c`; the bases are by `game_state->mission`,
`0x4E` + 3 for each mission flown, 30 missions). Read with
`sys_load_pack(v, 1, 3, 2)`, so part `i` is `sys_parts[2 + i]`; the last
three parts are uploaded and given back to the heap.

On the USA disc every flight pack has 11 parts; the three entries of a
mission differ only in part 2, and parts 5 and 7 are the same in all 90.

| Part | `sys_parts` | Contents | Read by |
|---|---|---|---|
| 0 | `[2]` | the ground's models and the map: a pack of `count` items, items 0-255 `MapModel`s (`map_models[0..255]`), item 256 the map (`map_cells`, 256 by 256 bytes), items 257 on more models (`map_models[256..]`, map objects' among them) | `flt_link_data` (`flt_main.c`) |
| 1 | `[3]` | the actors' models: a pack of `3n` items, a far, a middle and a near model for each of `n` sets (`obj_model_lods`) | `flt_init_objects` |
| 2 | `[4]` | the mission block: placements, points, AI tables, events, the mission's settings, map objects ([`missions.md`](missions.md)) | `flt_init_mission`, `flt_link_mission` |
| 3 | `[5]` | the ground's heights, index: a word, then one word per cell kind, the offset of its 8 by 8 grid of 16-bit pattern numbers (-1 for none) | `map_ground_height`, `col_test_world` |
| 4 | `[6]` | the ground's heights, patterns: 16 bytes each, 4 by 4 heights | the same |
| 5 | `[7]` | a pack of 19: the 16 high-altitude ground models (`map_high_models`), the missile's far and near models, then the player's flight tables (below) | `flt_link_data` |
| 6 | `[8]` | the environment, 20 bytes (below) | `flt_init`, `flt_load_env` |
| 7 | `[9]` | the HUD block (below) | `hud_init` |
| 8, 9 | `[10]`, `[11]` | TIM packs: the ground's and the objects' textures, the HUD's | `sys_load_tim_pack` |
| 10 | `[12]` | sound samples for the mission, uploaded to SPU address `0x697D0`; 4 bytes in the missions that have none | `snd_upload_extra` (`font_print.c`) |

The two entries read before it:

| Entry | `sys_parts` | Contents |
|---|---|---|
| `30 + game_state->aircraft` | `[0]`, the entry itself | the player's aircraft: word 0 the offset of a TIM at the end; from the start a `PlrModelHead` (exhaust, light, shadow, then twelve 16-bit offsets of the parts), followed by the 3 offsets of each part 1-11, the rest angles of four parts and the offsets of the far, middle and near whole models (`flt_init_player`). The parts are lit models (`0x5940`) |
| `54 + game_state->wingman_ac` (54 with none) | `[1]`, the entry itself | the wingman's aircraft: a pack of four, its far, middle and near models and a TIM (`flt_init_objects`, `sys_load_flight`) |

### The environment (part 6)

| Offset | Type | Field |
|---|---|---|
| 0 | `u8` | `col_tile_kind1_end`: cells numbered below it are ground of the first class (`col_test_world`) |
| 1 | `u8` | `col_tile_kind2_end`: below it, the second class |
| 2 | `u8` | not read |
| 3 | `u8` | the mission number, `flt_mission` (`flt_init`) |
| 4 | `u8[3]`, pad | the top of the sky, red, green, blue (`sky_top_*`) |
| 8 | `u8[3]`, pad | the sky's middle (`sky_mid_*`) |
| 12 | `u8[3]`, pad | the fog (`fog_*`; the palettes fade to it, `flt_init_fog_cluts`) |
| 16 | `u8[3]`, pad | the screen's clear colour (`flt_clear_*`) |

### The player's flight tables (part 5, item 18)

A word, then ten offsets from the item's start (`flt_link_data`):
`plr_ac_specs` (24 `PlrAcSpec`, `0x34` bytes, by aircraft), then
`plr_roll_ctl_yaw_tab`, `plr_roll_ctl_pitch_tab`, `plr_roll_path_yaw_tab`,
`plr_roll_path_pitch_tab`, `plr_pitch_speed_tab`, `plr_accel_tab`,
`plr_brake_tab`, `plr_alt_min_speed_tab` and `plr_drift_tab`, arrays of
words.

### The HUD block (part 7)

| Offset | Field |
|---|---|
| 0 | relocated: 0 on the disc |
| 4 | the banner strings (`hud_banner_strings`, 16 bytes each) |
| 8 | the message strings (`hud_msg_strings`, 32 bytes each) |
| 12 | the message table (`hud_msg_table`): 4 bytes a message: priority, sound, string number, the message that follows it (0 none) (`hud_msg_post`) |
| 16 | per aircraft, 20 bytes: five words, the HUD's flags, two lock ranges (`HudData.fA8` and `fAC`, the two target classes), the seeker's size and the fuel in seconds (`hud_init` passes them to `hud_init_state`) |
| 20 | the glyphs of the message font (`Glyph`, 8 bytes each); not in the Japanese release, which draws its messages from the console's Kanji ROM |

## Demo packs: entries 168 to 178

Read by `sys_load_demo` like a flight pack (`sys_load_pack(.., 1, 2, 2)`),
with ten parts: parts 0 to 6, 8 and 9 laid out as a flight pack's (no
HUD block, no extra sounds), and part 7 a recorded flight (`sys_parts[9]`,
copied to `sys_parts[13]`). The recording is an 8-byte `Hdr` and then
`Rec24` records, each step's player record first with the count of the
step's records in its last halfword (`demo_init`,
`demo_replay_load_frame`):

| Offset | Type | Field |
|---|---|---|
| 0 | `u16` | steps recorded (`replay_frames`, `replay_capacity`) |
| 2 | `u8` | the circling camera's angle, halved (`cam_circle_angle`) |
| 3 | `u8` | not read by `demo_init` |
| 4 | `u16` | the first step played (`replay_start`) |
| 6 | `u8` | low 6 bits: records a step, at most 48 (`replay_fx_per_frame`) |
| 7 | `u8` | the flight's number in the attract run (`demo_flight_no`) |

The aircraft is one of entries 30 to 53 and the wingman's slot holds
entry 67. On the USA disc the eleven recordings are of flight packs with
mission numbers 1, 3, 5, 6, 10, 15, 28, 29, 19, 29 and 32 (byte 3 of
their part 6).

## Menu entries

| Entries | Contents | Read by |
|---|---|---|
| 2 | a sound bank (`0x687C0` bytes, uploaded whole to SPU address `0x1010`, `snd_init`) and two TIM packs | boot module; `sys_load_boot` |
| 3 | the title: a pack of 29 (models, two tables, a pack of 22) and a TIM pack | `sys_load_title`, `title_link_data` |
| 4, 5 | the two line-ups of aircraft: part 0 a pack of 16 LZSS-compressed TIM (`hgr_unpack_aircraft`, `lzss_decode`) and part 1 48 models, three an aircraft | `sys_load_menu`, `menu_link_parts` |
| 6-29 | one per mission briefing, 7 parts: a `0x148`-byte table (`msel_map_data`), two `0x7D20`-byte briefing blocks, one per choice of mission (`msel_choice_data`; `BriefPoint` records and the briefing's text), two model packs and two TIM packs | `sys_load_menu`, `menu_init_mission` |
| 179-225 | the model viewer, one per subject: `ViewerFile`, a count, then the offset of a TIM and of each model | `viewer_load` |

[`dat00.md`](dat00.md), "Entries 3 to 6", has the addresses and the
choice of entries.

## Models

Every model starts with a header that the drawing checks by its tag.

| Tag | Header | Faces | Drawn by | Where |
|---|---|---|---|---|
| `0x5907` | `MapModel`, 16 bytes: `level`, `height` (16-bit, for the collision), triangle and quad counts, tag, vertex count, face count, offset of the faces, a word | `MapFaceT` (36 bytes), `MapFaceQ` (44) | `map_draw_*` | the ground's cells and map objects (part 0), the high ground (part 5) |
| `0x5920` | `MdlHead`, 8 bytes: triangle and quad counts, tag, vertex count, face count, offset of the faces | `MdlFaceFT3` (20), `MdlFaceFT4` (24) | `mdl_draw_ft`, `mmdl_draw_ft` | actors' far and middle models; menu models |
| `0x5930` | `MdlHead` | `MdlFaceGT3` (28), `MdlFaceGT4` (36) | `mdl_draw_gt` | actors' near models |
| `0x5940` | `MdlHeadLit`, 12 bytes: as `MdlHead` with a normal count and the offset of the normals | `MdlFaceLT3` (20), `MdlFaceLT4` (24) | `mdl_draw_lit` | the player's aircraft parts |

The vertices follow the header, `SVECTOR`s (four 16-bit values, the last
0), at most 158 (64 in a ground model); in the lit form the normals (length 4096) follow the
vertices; then the triangles' face records, then the quads'. A ground
model has two vertex lists, the far one and the near one at four times
the scale. A face record holds the vertex indices one per byte, the
packet's colour and command word (or the normals' indices in the lit
form) and the texture words as the GPU takes them (u, v, and the CLUT or
the texture page in the high half). The ground's faces have a second set
of texture words for a half-size copy of the texture, used far away, and
a flags word (subdivision of near faces, fog fan). The comments on these
types in `structs.h` give every bit.

The units: a position word is a world unit shifted left by 11
(`pos >> 11`). The map is 256 by 256 cells, a cell `0x1000` world units:
the cell of a position is `((x >> 11) + 0x80000) >> 12` across and
`(0x81000 - (z >> 11)) >> 12` down (`map_tile_height`), and out of range
it wraps onto the 8 cells at the map's edge.

### The ground's height

`map_ground_height` (`flt_main.c`) at a position: the cell's number from
`map_cells`; its model `map_models[c]` (none, or not a `0x5907`: no
ground, height `-0x20000`); the cell's 8 by 8 grid from part 3 and in it
the sub-cell's pattern number; in the pattern (part 4) the byte of the 4
by 4 block. The height is that byte negated and shifted left 16, or the
model's `level` shifted left 12 if that is lower (nearer the top), less
`0x20000`. `map_tile_height` takes the cell's `height` alone.

## Textures and palettes

TIM files, Sony's format: `sys_load_tim` (`font_kanji.c`) accepts id `0x10`
with pixel modes 0 to 3 and uploads the palette block, if the flags say
there is one, and the image block to the positions they give in VRAM.
Nothing else positions a texture: the models' texture words name the
page and the CLUT.

LZSS (`lzss_decode`, `save_card.c`), used by the aircraft line-ups and by the
boot module's two title images: a byte, the number of a back-reference's
bits that are the distance (the rest are the length); then runs of
eight items, each run led by a flag byte read from bit 0 up, 1 a literal
byte, 0 a big-endian 16-bit back-reference; a set bit above the last item
ends the run, a zero flag byte the stream; a distance or length of 0
stands for the largest.

The fog's palettes are made at run time: `flt_init_fog_cluts` copies every
16-colour CLUT of two VRAM areas 15 times, each a step nearer the fog's
colour.

## Skies

No sky file. The colours are the environment part's (above) and, above
`map_high`, the eight sets of `sky_high_colors` in the executable picked
by the mission's flags (`flt_mission_flags & 7`); six sky bodies are
textured quads whose sizes and texture words are tables in the executable
(`sky_body_*`); the stars and rain are
made with `rand` (`flt_init_objects`). Which mission has stars, rain or a
dark sky is `mission_flags_tbl` ([`missions.md`](missions.md)).

## Sounds

| What | Where | Format |
|---|---|---|
| The main bank | entry 2, part 0, at SPU address `0x1010` | SPU ADPCM samples, uploaded as they are (`snd_upload`); no header is read |
| The mission's extra samples | flight pack part 10, at `0x697D0` | the same; `0x128E0` bytes are uploaded whatever the part's size |
| The sound table | `snd_table` in the executable (139 `SndEntry`, 16 bytes) | per sound: the SPU address, a voice group, two pitches (the note played and the sample's own), the two ADSR words; `snd_play` |

## Music and movies

Music is CD-XA audio in `ACE2.STP`, found through table 1 (`ACE2.STH`,
above) and played by the CD-ROM drive with a channel filter
(`cdld_stream_step`: Setfilter, Setmode `0xC8`, ReadN). A scene sets a
list of up to 60 stream numbers (`cdq_set_stream_list`) and then asks
for one by its place in the list (`cdq_stream_ctl(1, .., n)`); the
flight's nine are in [`missions.md`](missions.md).

Movies are MDEC streams in the same file, entries 64 to 67, played by
`dat01` ([`dat01.md`](dat01.md)) with the SDK's streaming and MDEC
libraries (`mov_play`, `mov_next`).

## Text and fonts

| Text | Where | Read by |
|---|---|---|
| Menu captions, names, the briefing's labels | the executable's data (`brief_main.c` and others) | the menus |
| The briefing's text | the mission entries' `0x7D20`-byte blocks | `brief_*` (`brief_main.c`) |
| Radio messages and banners | the flight pack's HUD block (above) | `hud_msg_post`, `hud_banner_play` |
| Fixed strings of the flight (`PAUSE`, `REPLAY`) | the executable | `flt_draw` |

The fonts are glyph sheets in VRAM, uploaded with the TIM packs; four
`FontEntry` records (`font_init`, `font_print.c`) give each one's cell sizes,
texture page, origin and CLUT (`FontGlyphSet`, values in the code).
Two-byte (Shift-JIS) characters are drawn from the console's Kanji ROM
(`font_kanji_glyph16`, `font_kanji_glyph12`, `font_kanji.c`) into a cache
uploaded to VRAM (`KanjiCache`).

## Save files

One file on the memory card, one block, named for the release
(`BASLUS-00404ACECMBT2` in the USA; `SAVE_FILE_NAME`, `save_card.c`), written
whole from `game_state->file` by `save_write_file` (`SaveFile`,
`include/structs.h`):

| Offset | Size | Record |
|---|---|---|
| `0x0000` | `0x200` | `SaveHead`: `SC`, the icon's frame count, the title (Shift-JIS), the icon's palette and frames |
| `0x0200` | `0x360` | `SaveSys`: the records over all games (missions reached and cleared, best times by level, totals), the options, the four controller configurations |
| `0x0560` | 8 x `0x21C` | `SaveSlot`: one saved campaign each (level, stage, route, money, points, aircraft, per-stage kills and times) |
| `0x1640` | `0x360` | a second copy of `SaveSys` |
| `0x19A0` | `0x21C` | a second copy of the slot last written |

Each record ends in a word that is the sum of its bytes before it
(`save_sys_set_sum`, `save_slot_set_sum`, checked by
`save_sys_check_sum`). The boot module has its own copy of the card code
(`src/save_card.c`).

## Unknown

- The unit of a music entry's length in `ACE2.STH`, and how the drive's
  channel interleave is laid out beyond the first seven entries.
- Word 0 of the player's flight tables (203 on the USA disc) and of part
  3 (255): no code reads them.
- What parts of the title entry and the briefing's `0x148`-byte table
  hold beyond what the code linking them shows.
- The format of the briefing's text inside the `0x7D20`-byte blocks
  beyond the `BriefPoint` records `brief_data` is read as.
