# dat01, the first program

Entry 1 of `ACE2.DAT` is the first program the resident module runs: a PS-X
EXE that loads at `0x80160000` (`0x23000` bytes, entry `0x80160CC4`), with its
own crt0, `$gp` and copy of the SDK, the MDEC (movie decoder) library
included. It ends by `Exec`ing entry 0 (`docs/disc.md`).

```
0x80160000  +0x00000   read-only data, per object
0x80160CBC  +0x00CBC   code
0x8016F938  +0x0F938   writable data
0x80182A40             .sdata ($gp points here)
0x80182A60             .sbss and the rest: zeroed by crt0 from here
```

The configuration is `config/usa/dat01.yaml`, the C `src/dat01/`, the
declarations `include/dat01/` (one header each for typedefs, globals and
prototypes, as for dat00), the names `config/usa/symbol_addrs.dat01.txt`.

## Small data

The program makes 138 `$gp`-relative accesses, to addresses from `0x80182A40`
to `0x80182AF4`, and all of them are in the two loader units, `cd_loader.c` and
`cd_queue.c`, twins of the boot module's two `$gp` units. They are built at `-G8`;
every other unit makes none and is `-G0`. The rest of the code reaches the
globals beyond `0x80182AF4` with `lui`, which a `-G0` unit does whatever the
size.

## Units

Most boundaries come from twins (`tools/twins.py dat01 --list`): a run of
twins of one boot-module unit, starting or ending on the same function as
there, is taken as that unit's code. Where only a coarse unit is supported, the
unit is coarse.

| Unit | Range | Functions | `-G` | What, and the evidence for its edges |
|---|---|---|---|---|
| `movie.c` | `0x80160CBC`-`0x80161CA4` | 19 | 0 | start-up and the main loop, with code that drives the MDEC decoder (`time out in decoding`). Starts at the start of code (an empty function, then crt0, as in the boot module's `boot.c`); ends where the loader's twin begins. No twins inside but a second empty function, so one unit |
| `cd_loader.c` | `0x80161CA4`-`0x80162FDC` | 17 | 8 | CD-ROM loader, twin of `cd_loader.c` |
| `cd_queue.c` | `0x80162FDC`-`0x80163D5C` | 11 | 8 | twin of `cd_queue.c` |
| `pad.c` | `0x80163D5C`-`0x8016421C` | 6 | 0 | memory card: starts on the twin of `save_card.c`'s first function; ends at the first BIOS call stub, where library code begins |
| `libapi.c` | `0x8016421C`-`0x8016491C` | 36 | 0 | SDK: BIOS call stubs, the root counters, twins of `libcd.c`'s `0x801D9884`-`0x801DAE38` (linked this early in dat00 too), and a hand-written routine that copies code from a data island ending at `0x8016491C` |
| `libc_printf.c` | `0x8016491C`-`0x80165CDC` | 29 | 0 | SDK: from the twin of `libc_printf.c`'s first function, after the hand-written object: `printf`, its formatter and helpers, the MDEC library (`MDEC_rest`, `MDEC_in_sync`, `MDEC_out_sync`, a status dump on timeout) and the start of the graphics library. Coarse: its end is `libgpu.c`'s start |
| `libgpu.c` | `0x80165CDC`-`0x8016A21C` | 130 | 0 | twins of `libgpu.c` (graphics library onward) |
| `libcd_getintr.c` | `0x8016A21C`-`0x8016A7A4` | 1 | 0 | the twin of `getintr` (CD-ROM library), isolated for its jump table as `libcd_getintr.c` is: a placement, not a recovered boundary |
| `libcd.c` | `0x8016A7A4`-`0x8016F938` | 101 | 0 | CD-ROM, interrupt and sound libraries, twins of `libcd.c` |

Neither the boot module nor dat00 links the MDEC library (neither has its
strings), so its functions have no twin to carry over.

The SDK from `0x8016421C` is PsyQ 3.7 by its signatures (`docs/workflow.md`,
"SDK names from signatures"): libapi (BIOS stubs and pad objects) to
`0x80164884`; libc2 `printf` to `puts` and the `exit` stub; libpress, the
MDEC library (`DecDCTReset` to `DecDCTvlc`), `0x801651E4`-`0x80165978`;
libgpu from `0x80165CDC`; libcd from `0x80169968`, with streaming
(`StSetRing`) that the other programs do not link; libetc from `0x8016D9B8`;
libspu from `0x8016E7A4`. 286 of the 300 functions from `0x8016421C` are
named; the rest are listed in `docs/workflow.md`, "Left unnamed in the SDK".

`ChangeClearPAD` is a BIOS call stub and its padding; `SetRCnt`, the first
root-counter function, follows it directly and is pinned so that splat does not
take the two as one.

## Read-only data

Read-only data runs in link order, function by function:
`0x80160000`-`0x80160040` is `movie.c`'s, then the loader's two slices with
their jump tables (owned by `cd_loader.c` and `cd_queue.c`, as before), then
`0x80160108`-`0x8016031C`, the formatter's alone: three strings and its jump
table. That slice is `libc_printf.c`'s own, so the formatter's switch can be
converted; the strings after it (`<NULL>`, the MDEC messages) stay assembly,
reached by name. `0x8016085C`-`0x801608B8` is `getintr`'s alone, its
jump table last, with `libcd.c`'s data on both sides (as in the boot module),
and is `libcd_getintr.c`'s own.

## Twins carried over

`tools/twins.py dat01 --transplant` on the new files carried 19 functions from
the boot module and, with `--source dat00`, three more (`StartRCnt`,
`StopRCnt`, `SendPAD`) whose boot twins are not in C or do not
exist. `cdld_file_frames` was carried by hand: transplant attributes `save_card.c`'s
save title, a file-scope definition emitted before the first function, to that
function and keeps it, though the function reaches no read-only data. Its
dat01 callees are declared with other types than the boot module's, hence two
casts.

Kept as assembly: the `syscall` wrappers
`EnterCriticalSection` and `ExitCriticalSection`, the hand-written `EnablePAD`,
`DesablePAD`, `_patch_pad` and `_send_pad`, and the data island
`func_80164900`. The BIOS call stubs are left out by `tools/batch.py` itself.

## Writable data

The initialised data is C, defined in the unit that owns it (how:
`docs/workflow.md`, "Moving data into C"):

| Range | Section | Unit | Objects |
|---|---|---|---|
| `0x8016F938`-`0x8016F94C` | `.data` | `movie.c` | 5 |
| `0x8016F94C`-`0x8016F970` | `.data` | `libapi.c` | 6 |
| `0x8016F970`-`0x8016FB40` | `.data` | `libc_printf.c` | 15: the character-class table, the MDEC tables and register pointers |
| `0x8016FB40`-`0x80180B48` | `.data` | assembly, `vlc_tables` | the three tables of the hand-written `DecDCTvlc`, 70 KB (`HASM(data)`) |
| `0x80180B48`-`0x80180CB0` | `.data` | `libgpu.c` | 38, defined where sys.c's functions start |
| `0x80180CB0`-`0x80182A40` | `.data` | `libcd.c` | 113: the CD-ROM, interrupt and sound libraries' |
| `0x80182A40`-`0x80182A44` | `.sdata` | `cd_loader.c` | 1 |
| `0x80182A44`-`0x80182A60` | `.sdata` | `cd_queue.c` | 7 |

`0x80182A60` to the end of the image is the start of the cleared data
(`.sbss`, then `.bss`, which goes on past the image) and is still a raw
split: the commons of the two `$gp` units are declared in those files and
placed by the linker.

The CD-ROM library's first object (bios.c) has its code in three of these
units (the end of `libgpu.c`, `libcd_getintr.c`, the start of `libcd.c`) and
its data in `libcd.c`, which is why twenty of that data's declarations stay in
`variables.h`. Words that no symbol names are defined as `D_<address>` with a
comment; several are the eight-byte stamps that end each SDK object.

## Open

- The read-only data left as raw splits: `movie.c`'s constants
  (`0x80160000`-`0x80160040`), `MDEC_timeout`'s three formats, and the
  CD-ROM, interrupt and sound libraries' strings (`0x801606D4`-`0x8016085C`,
  `0x801608B8`-`0x80160C7C`). The last need the CD-ROM library's bios.c in one
  unit first: its strings lie on both sides of `libcd_getintr.c`'s slice, and
  the command names are reached from `libcd.c`'s tables.
- The cleared data in C.

- Divide `movie.c` and `libc_printf.c` where data or statics give evidence.
- The formatter, `prnt`, needs its strings written as literals when
  converted, since its slice is now the file's.
