# Bellissima

[![decmp.dev: code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent)](https://decmp.dev/phoenix-nagase/bellissima)
[![decmp.dev: functions](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=functions&measure=functions)](https://decmp.dev/phoenix-nagase/bellissima)
[![ByteMatch: code](https://bytematch.dev/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SLUS_004.04)](https://bytematch.dev/phoenix-nagase/bellissima)
[![ByteMatch: functions](https://bytematch.dev/phoenix-nagase/bellissima.svg?label=functions&measure=matched_functions&version=SLUS_004.04)](https://bytematch.dev/phoenix-nagase/bellissima)

A matching decompilation of *Ace Combat 2* for the PlayStation: C source that
recompiles, with the compiler and assembler the game was built with, to an
executable byte-identical to the retail one. Every function not yet written in
C is still assembled from its original instructions, so the build reproduces
the retail bytes exactly at every commit, and converting a function means
replacing that assembly with C and confirming that the hashes are unchanged.

## Status

The reference target is the USA release, `SLUS-00404`.

| Target | Size | Rebuilds byte-exact | In C | Named |
|---|---|---|---|---|
| `SLUS_004.04` resident module | 94 KB | ✅ | 326 / 387 functions, 68,912 / 70,712 bytes | 380 / 387 functions |
| `ACE2.DAT` entry 0, `dat00` (the game) | 640 KB | ✅ | 1,219 / 1,311 functions, 566,724 / 583,656 bytes | 1,271 / 1,311 functions |
| `ACE2.DAT` entry 1, `dat01` (runs first) | 140 KB | ✅ | 312 / 351 functions, 58,520 / 60,364 bytes | 347 / 351 functions |

`make` ends by comparing each rebuilt file with the one extracted from your
disc:

```
  OK   image       fd994a1ae99dd79d28ef166b844896e12a92c534
  OK   executable  5f8d8079a3023278113921be3fc1da9653c8bf7d
  OK   dat00       d628748ad43fe9bb81744db0b2bbf0cb025a8675
  OK   dat00.exe   7feb6f2d313c19612dc1f65ff1a5e30c73b23b47
  OK   dat01       732ed717a8bb5766d393eddd7349f6d4dfcbd3e9
  OK   dat01.exe   17d4974804917323decf0c9369bed02f62dd1247
```

Because the build is byte-identical whether or not a function has been
converted, progress is measured by counting the functions that are still
included as assembly: `make progress` prints the numbers in the table, and
`tools/progress.py --readme` writes them into it. The progress reports in
[`progress/`](progress/README.md), on
[decmp.dev](https://decmp.dev/phoenix-nagase/bellissima) and on
[ByteMatch](https://bytematch.dev/phoenix-nagase/bellissima) count the way
other splat and objdiff projects do: Sony's hand-written assembly, which was
never C, counts as matched (so code reaches 100% when the last compiled
function is converted), and data counts as matched once a C file owns it.

A function is named when it has a real name in place of its address
(`func_8009DE6C`). The library half of each program is Sony's PsyQ SDK 3.7,
named from the BIOS call numbers and the library signatures; the game's own
functions are named as they are understood.

## Building

You need your own legally obtained copy of the game, dumped to a disc image.
No game code or data is distributed here; every byte the build consumes comes
from the disc you supply.

Requirements:

- Python 3.12 or newer.
- GNU binutils for MIPS in `PATH`: `mipsel-linux-gnu-as`, `mipsel-linux-gnu-ld`
  and `mipsel-linux-gnu-objcopy`.
- `clang`, used to build the period compiler and to check each C file before
  the period compiler sees it.
- `git`, to fetch the toolchain sources. On Linux the compiler is built with
  the old-gcc project's Docker setup; on macOS it is built natively.

```sh
git clone --recurse-submodules https://github.com/phoenix-nagase/bellissima.git
cd bellissima
python3 -m venv .venv && ./.venv/bin/pip install -r requirements.txt

make setup DISC="/path/to/Ace Combat 2 (USA).bin"   # extract the programs from your dump
make toolchain                                      # build GCC 2.7.2, fetch maspsx and the permuter
make split                                          # generate the assembly and linker scripts
make                                                # build and compare with your disc
```

The last line of `make` should read `Ace Combat 2 [usa] rebuilds
byte-identical.` If you cloned without `--recurse-submodules`, run
`git submodule update --init` first: the build tools live in `tools/`.

Other targets: `make diff` shows where a rebuild diverges, `make progress`
reports how much is C, `make clean` removes the build, and `make distclean`
also removes the extracted files and the generated assembly.

## Repository layout

```
src/                       decompiled C, one file per translation unit; the
                           functions not yet converted are INCLUDE_ASM stubs
src/dat00/, src/dat01/     the same for the two programs in ACE2.DAT
include/                   headers, the PsyQ declarations used, assembler macros
include/dat00/, dat01/     each program's structures, globals and prototypes
config/<region>/           splat configuration (main.yaml, dat00.yaml,
                           dat01.yaml), symbol files, the small-data anchor
                           (gp.ld) and the plain-extern list
config/tags_allow.txt      lines the tag lint accepts without a tag
docs/                      how the game is laid out
tools/                     the toolkit (Stagecoach), a git submodule
Makefile                   setup, toolchain, split, build and verify
```

Produced locally and never committed: `disc/` (files extracted from your
dump), `asm/` (generated by `make split`), `build/`, `.venv/`, and the
toolchain under `tools/`.

## Documentation

About the game:

- [`docs/disc.md`](docs/disc.md): the disc contents, the `ACE2.DAT` archive
  format, where the code lives, and how the regions differ.
- [`docs/executable.md`](docs/executable.md): the resident module: its memory
  position, section order, the recovered small-data map, and which parts are
  SDK rather than game code.
- [`docs/dat00.md`](docs/dat00.md): the game program: its units, the evidence
  for each boundary, its small-data threshold and its SDK.
- [`docs/dat01.md`](docs/dat01.md): the first program: its units and the
  evidence for them, its small-data units, and the functions it shares with
  the others.
- [`docs/graphics.md`](docs/graphics.md): GPU packet layouts and the primitive
  helpers.

About the method, in the toolkit:

- [`tools/README.md`](tools/README.md): what each tool does.
- [`tools/docs/toolchain.md`](tools/docs/toolchain.md): the compiler and
  assembler versions, every build flag and the evidence for it.
- [`tools/docs/workflow.md`](tools/docs/workflow.md): how to convert a
  function, how to verify it, how to name it, and how to choose the next one.
- [`tools/docs/matching/README.md`](tools/docs/matching/README.md): why a
  candidate differs from retail, by the compiler pass that decides it: a
  symptom index, the rules, and the blockers not yet solved.
- [`tools/docs/tags.md`](tools/docs/tags.md): the comment tags that mark forms
  which only steer the compiler.
- [`tools/docs/lessons.md`](tools/docs/lessons.md): what this project had to
  discover, for the next decompilation to start from.

[`CONTRIBUTING.md`](CONTRIBUTING.md) says how to check a change.

## How this was made

Every function in C here was matched by Claude models (Anthropic) working
under human direction. The tools and the documentation were written the same
way.

Correctness does not rest on that process. A function counts as matched only
when the whole build still reproduces the retail files byte for byte, which
`make` checks against the files extracted from your disc every time it runs.

Matching sometimes needs a form that makes the compiler emit the right
instructions without being what the original programmers wrote: an unused
local that sizes the stack frame, an empty `do { } while (0)`, a `goto` that
shapes a loop. Every such form is marked with a searchable comment tag
(`FAKE(..)`, `ALIAS`, `PROTO`), described in
[`tools/docs/tags.md`](tools/docs/tags.md); `tools/tags.py --count` lists
them, 335 at the time of writing, and `tools/tags.py --lint` fails
on an untagged one. They are the places to revisit as more of the game is
understood.

## Roadmap

1. All three programs rebuild byte-identical. Done.
2. Each program is split into its translation units, with its read-only data
   and jump tables owned by the right unit. Done, apart from a few ranges.
3. Every function is in C. In progress: 192 functions are still
   assembly. Nearly all of them are BIOS call stubs, Sony's hand-written
   library routines and data islands, which were never C and stay assembly
   (each marked `HASM` in its C file); the rest are compiled functions not yet
   matched.
4. Every function and the globals it owns are named. Done apart from the
   functions whose role is unclear (each carries a `// name?:` guess).
5. Records are structs instead of raw offsets. Mostly done; `make progress`
   counts the raw offsets left.
6. The other releases build from the same source. Europe, France, Germany
   and both Japanese releases rebuild byte-identical; the functions Japan
   rewrote are still its own assembly.
7. The data is C: what is still in splat's raw splits moves into the C file
   that owns it, and each declaration moves out of `variables.h` into that
   file or a shared header (`tools/decls.py` measures how many are left).
   This is the current finish line.

After that: describing how the game works beyond what the code needs.

## Licensing

Ace Combat 2 is © Namco. No copyrighted game code or assets are distributed
here; every byte the build consumes comes from a disc you supply.

The tools in `tools/` are under the MIT licence ([`tools/LICENSE`](tools/LICENSE)): use
them for another decompilation. One file there is a change to another project
and follows that project's terms instead:
`tools/patches/gcc-2.6.3-psx-macos.sh` (adapted from
[old-gcc](https://github.com/decompals/old-gcc)'s build script). The tools
that `tools/get_toolchain.sh` downloads (maspsx, decomp-permuter, the
compiler) and m2c, which `tools/autodraft.py` uses from `tools/m2c`, are not
part of this repository and keep their own licences.

Nothing outside `tools/` has a licence yet: the decompiled source, headers and
documentation in this repository are not covered.

Other decompilations are read as references and not copied from. Some are
under licences this project does not take on (sotn-decomp is AGPL-3.0), so
their text stays out of the repository.
