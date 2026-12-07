# The disc

Reference target: `Ace Combat 2 (USA)`, `SLUS-00404`, built 1997-07-16,
published by Namco Hometek Inc.

Retail dumps are `MODE2/2352`, so the sectors carry sync, header, subheader and
error-correction data around each 2048-byte payload. `tools/psxdisc.py` reads
that layout directly and detects the alternative 2048-byte form from the sync
pattern, rather than requiring a converted image.

## Contents

```
SLUS_004.04       96,256     resident system module (PS-EXE)
ACE2.DAT      97,918,976     bulk archive, 226 entries
ACE2.STH             552     streaming audio header
ACE2.STP     407,322,624     streaming audio (CD-XA)
SYSTEM.CNF            67     boot descriptor
```

`SYSTEM.CNF` names the boot executable and sets `TCB = 4`, `EVENT = 10` and a
stack top of `0x801FFF00`.

`ACE2.STP` is CD-XA audio and is not needed to build, so `tools/extract.py`
leaves it on the disc.

## ACE2.DAT

A single archive with a flat table at the start. All values are little endian.

```
u32  version       always 1
u32  count         number of entries (226)
entry[count]:
    u32  size      low 28 bits: size in 4-byte words; top 4 bits: kind
    u32  offset    offset from the start of the archive, in 2048-byte sectors
```

The units are the loader's. `filetab_read` reads the table of each file it
opens, adds every entry's offset to the file's first sector and stores the sum
as a CD position. `cdq_read_exec_header`, having read the first sector of an entry as
a PS-X EXE header, advances the entry's position by one sector and takes
`0x200` off its size: one sector is 0x200 words. With these units the table
covers the file exactly: the last entry ends at byte 97,918,976, the size of
the archive, and no entry runs into the next.

(An earlier reading took the size as bytes and the offset as 512-byte units.
That made the table cover only a quarter of the file, and the seven "code
overlays" extracted with it were slices of entries 0 and 1.)

Kind 2 marks entries 0 and 1, which are PS-X EXE files. Every other entry is
kind 0 and is data. `ACE2.STH` has a table in the same format (68 entries);
the boot executable reads both tables into low RAM at start-up.

## Where the code is

The game is three programs, each a PS-X EXE with its own copy of the SDK:
the boot executable and archive entries 0 and 1. `tools/extract.py` writes
the two archive programs beside the archive as `dat00.exe` and `dat01.exe`,
and their images without the header as `dat00.text` and `dat01.text`.

| | Load | Image | Entry | `$gp` | Uninitialised data cleared by crt0 |
|---|---|---|---|---|---|
| `SLUS_004.04` | `0x801C8000` | `0x17000` | `0x801CB614` | `0x801DEBF4` | `0x801DEC18`- |
| entry 0, `dat00` | `0x80018000` | `0xA0000` | `0x8001BF2C` | `0x800B7088` | `0x800B7930`-`0x801F7FB8` |
| entry 1, `dat01` | `0x80160000` | `0x23000` | `0x80160CC4` | `0x80182A40` | `0x80182A60`-`0x801ECF38` |

Load address, size and entry are the PS-X EXE header fields of each entry
(stack `0x801FFFF0` in all three); `$gp` and the cleared range are from each
crt0. Both archive programs have the same layout as the boot executable:
read-only data, an empty function, crt0 at the entry point, code, writable
data.

```
dat00  0x80018000 rodata   0x8001BF24 code  0x800AA874 data  0x800B792C zeros
dat01  0x80160000 rodata   0x80160CBC code  0x8016F938 data  0x80182A60 zeros
```

### How they run

1. The BIOS runs `SLUS_004.04`. It clears `0x80010000`-`0x80018000`, then
   `sys_init_files` has `filetab_read` read the tables of `ACE2.DAT` and
   `ACE2.STH` into `0x80016804` onward and stores the address just past them
   (three `EXEC` records, `0x8001715C`) at `0x80016800`, and in `sys_exec`.
2. The start-up loader `boot_load_step` reads the header sector of entries 0
   and 1 into `EXEC[0]` and `EXEC[1]` (`cdq_read_exec_header`, which copies the 60
   bytes at header offset `0x10`), loads entry 2 into a heap at `0x800C0000`
   and uses its three parts (a sound upload and two TIM packs) for the
   start-up screens, then loads the images of entries 0 and 1 to the
   `t_addr` of their records (`cdq_load_entry`).
3. `sys_exec_next` copies `EXEC[1]` to `EXEC[2]`, sets its stack to
   `0x801FFFF0` and calls `Exec`: entry 1 runs first. Its crt0 clears up to
   `0x801ECF38`, over the boot executable, so nothing of that stays resident.
4. Entry 1 reads the record pointer from `0x80016800` and copies `EXEC[0]` to
   `EXEC[2]` (`0x80160FAC`); at `0x80161484`-`0x801614B4` it gives that the
   same stack and calls `Exec`: entry 0 runs. Entry 1 links the MDEC
   (movie decoding) library, which the other two do not.
5. Entry 0 holds a way back: `sys_exec_load_and_run` copies `EXEC[1]` to `EXEC[2]`,
   stops the loader, reads entry 1 again to the record's `t_addr`,
   `0x80160000` (`cdq_load_entry(1, EXEC[2], sys_exec_load_done_cb)` at `0x80063BF4`,
   the twin of the boot module's `cdq_load_entry`; `FAIL REQCOMP` is what it
   prints when that request is refused), sets the stack and calls `Exec`.
   The re-read is needed because the game's heap covers entry 1's range (see
   below). Its callers are in the title and briefing scenes
   (`title_screen_update`, `title_top_update`, `menu_init`).

The only fixed interface between the programs is low RAM below `0x80018000`:
the file tables at `0x80016804` and the record pointer at `0x80016800`. No
program calls into another: every `jal` that leaves a program's own range
lands on a word that is not a function start and decodes from data.

### The data entries

Entries 2-225 are data, not programs: none starts with a PS-X EXE header and
none contains the word `0x03E00008` (`jr $ra`) at all, where entries 0 and 1
hold 1,264 and 325 (`tools/analysis/entries.py`, which also lists the parts
below). They are read into the heap of whichever program asks, used through
pointers to their parts and never entered.

Most are *packs*: the entry's own size in bytes, a part count, and the
offsets of the parts from the start of the entry. Parts are often packs in
turn, a count and offsets from the count; the commonest is a pack of TIM
images, each carrying its own VRAM position.

Entry 2 is read by the boot module. Everything from entry 3 on is read by
entry 0, the game, in the set-up of one of its scenes; entry 1 reads no data
entry (its one table lookup is in the `ACE2.STH` table). `docs/dat00.md`,
"Loading the archive", has the code, the addresses and the evidence.

| Entries | Parts | Read by | Contents |
|---|---|---|---|
| 2 | 3 | boot module, `boot_load_step`, to `0x800C0000` | a sound bank (`0x687C0` bytes) and two TIM packs, for the start-up screens |
| 3 | 2 | game, title scene (`sys_load_title`), to `0x800CCA08` | title screen: a pack of 29 (26 models, two tables, a pack of 22) and a pack of 74 TIM, the first the `ACE COMBAT 2` logo |
| 4, 5 | 2 | game, briefing scene (`sys_load_menu`, `menu_init_async`), to `0x800F8A08` behind the loading screen | two line-ups of 16 of the 24 aircraft: 16 LZSS-compressed TIM (a `128x256` texture sheet each) and 48 models, three per aircraft |
| 6-29 | 7 | the same request, straight after entry 4 or 5 (`0x80151A08`) | one per mission: 21 in order, then alternatives for missions 14-16. A `0x148`-byte table, two `0x7D20`-byte parts of briefing text, the same in most entries (`[Interception of invasion unit]` in entry 6), two packs of models (14, and 12 to 18), a pack of 111 or 128 TIM (menu graphics) and one of 4 to 14 (the map) |
| 30-53 | - | game, mode 4 (`sys_load_flight`) and mode 5 (`sys_load_demo`) | 24 entries, chosen by a word of the game state, presumably the aircraft number: word 0 is the offset of a TIM at the end, data before it |
| 54-77 | 4 | mode 4; mode 5 reads entry 67 | 24 entries, chosen by another word; the last part is a TIM |
| 78-167 | 11 | mode 4 | thirty triples, `78 + 3k + v` with `v` 0 to 2 |
| 168-178 | 10 | mode 5 | |
| 179-225 | 2-9 | title scene's menus (`viewer_load`), entry `179 + n` | no size word: the count comes first. The model display, one entry per subject: a data-sheet picture (`ACE COMBAT 2 MODEL DISPLAY`, the A-4 in entry 179), then packs |

Mode 4 is presumably the flight itself. What entries 30-225 hold has not
been examined beyond their headers and the one picture.

### Shared code

The three programs carry the same Psy-Q release: identical `sys.c` v1.129,
`bios.c` v1.81 and `intr.c` v1.74 stamps. `tools/twins.py` compares functions
with jump targets, `lui`/`%lo` pairs and `$gp` offsets masked; against the
boot executable:

| | functions | strict twin | same but for `$gp` | of boot functions in C |
|---|---|---|---|---|
| `dat00` | 1,311 (583,660 bytes) | 355 (50,224 bytes) | 10 (1,076 bytes) | 158 |
| `dat01` | 350 (60,368 bytes) | 285 (45,548 bytes) | 0 | 116 |

and 318 functions of `dat00` have a strict twin in `dat01`. A strict twin is
the same C with the same flags: 103 of `dat01`'s came over from the boot
executable's C and rebuild byte-identical. (An earlier count, which masked a
`%hi`/`%lo` pair only in some forms, gave 137 for `dat01` and put most of the
rest down to a different base register; with the pairs masked properly almost
none differ that way.) So most of `dat01`, and the SDK part of `dat00`, is
code already in the boot executable, differing only in addresses.

`$gp` use differs. The boot executable has two `$gp` units (`-G8`); `dat01`
has 284 `$gp`-relative accesses, `dat00` 8,853, so much of `dat00` was built with
a non-zero threshold. The threshold of each unit is still to be established.

Both archive programs are split (`config/usa/dat00.yaml`,
`config/usa/dat01.yaml`) and rebuild byte-identical, header included.
`dat00` is pure assembly. `dat01` has four C units over its twins of the boot
executable's code: the CD-ROM loader as the two `-G8` units of the boot
executable (`src/dat01/cd_loader.c`, `cd_queue.c`) and two `-G0` units over the twins
of `src/libgpu.c` and the CD-ROM, interrupt and sound units (`libgpu.c`, then
`libcd_*.c`, `libetc.c`, `libspu.c`, one or more PsyQ objects each).

`libspu.c` ends at `0x8016F5A4`, where `libspu_common_attr.c` holds the program's last
function alone, with its two jump tables (`0x80160C7C`-`0x80160CBC`, the last
read-only data) as the file's own. It is an object of its own: two BIOS call
stubs precede it, and the tables are 8-aligned from their own start (4 mod 8)
but not from `0x801608B8`, where the strings of libcd's BIOS.OBJ onward begin. It is the twin of
dat00's `SpuSetCommonAttr`, which the boot module does not link, and its C came
from there (`tools/twins.py dat01 --source dat00 --transplant
src/dat01/libspu_common_attr.c`). The program's other two switch functions are in its
assembly segments.

The four units share three headers, as dat00's do: `include/dat01/structs.h`
(typedefs, after the shared and SDK headers it includes), `variables.h` (the
globals more than one unit uses; the libraries' shared ones are in
`include/sdk_variables.h`) and `functions.h` (prototypes, by address). A file
declares the globals it alone uses itself. One declaration per symbol is enough here too
(`docs/dat00.md` explains why, for the `-G8` units). Where the units disagreed,
the header follows the definition: `CdPosToInt` takes `unsigned char *`
(its callers cast), `filetab_entry` takes unsigned arguments, and
`CdMix`/`CdGetSector` are left unprototyped because their callers
pass arguments the definitions ignore.

## Regions

Every retail release shares the volume id `ACECOMBAT2` and the same five-file
layout. `docs/regions.md` compares them with the USA build file by file and
function by function.

| Region | Boot file | Size | Entry point | Built |
|---|---|---|---|---|
| USA | `SLUS_004.04` | 96,256 | `0x801CB614` | 1997-07-16 |
| Japan | `SLPS_008.30` | 102,400 | `0x801CCBB8` | 1997-04-25 |
| Japan (Rev 1) | `SLPS_008.30` | 100,352 | `0x801CCBC0` | 1997-07-10 |
| Europe | `SCES_006.99` | 102,400 | `0x801CCBB8` | 1997-08-08 |
| France | `SCES_009.01` | 102,400 | `0x801CCBB8` | 1997-08-08 |
| Germany | `SCES_009.02` | 102,400 | `0x801CCBB8` | 1997-08-08 |

The C is shared; another release needs its own segment boundaries and a
regional variant of the functions it changes.
