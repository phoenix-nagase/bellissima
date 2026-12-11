# Ace Combat 2 decompilation

A matching decompilation of *Ace Combat 2* (Namco, 1997) for the PlayStation.
The C source compiles, with the compiler and assembler the game was built
with, to executables byte-identical to the retail ones.

This repository contains no game code or assets. Building requires your own
copy of the game.

## Progress

Every release below rebuilds byte-identical. USA is the reference.

| Release | Serial | `REGION` | Code | Data |
|---|---|---|:-:|:-:|
| USA | SLUS-00404 | `usa` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SLUS_004.04)](https://decmp.dev/phoenix-nagase/bellissima?version=SLUS_004.04) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SLUS_004.04)](https://decmp.dev/phoenix-nagase/bellissima?version=SLUS_004.04) |
| Europe | SCES-00699 | `eur` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SCES_006.99)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_006.99) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SCES_006.99)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_006.99) |
| France | SCES-00901 | `fra` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SCES_009.01)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_009.01) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SCES_009.01)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_009.01) |
| Germany | SCES-00902 | `ger` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SCES_009.02)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_009.02) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SCES_009.02)](https://decmp.dev/phoenix-nagase/bellissima?version=SCES_009.02) |
| Japan | SLPS-00830 | `jpn` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SLPS_008.30)](https://decmp.dev/phoenix-nagase/bellissima?version=SLPS_008.30) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SLPS_008.30)](https://decmp.dev/phoenix-nagase/bellissima?version=SLPS_008.30) |
| Japan (Rev 1) | SLPS-00830 | `jpn1` | [![code](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=code&measure=matched_code_percent&version=SLPS_008.30_rev1)](https://decmp.dev/phoenix-nagase/bellissima?version=SLPS_008.30_rev1) | [![data](https://api.decmp.dev/badge/phoenix-nagase/bellissima.svg?label=data&measure=matched_data_percent&version=SLPS_008.30_rev1)](https://decmp.dev/phoenix-nagase/bellissima?version=SLPS_008.30_rev1) |

**Code** is the share of compiled code matched by C; Sony's hand-written
library assembly, which was never C, counts as matched. **Data** is the
share of the game's data defined in C. Functions that are
not yet C, and data not yet in C, are assembled from the original
instructions, so every commit builds a complete, identical game.

## Building

Requirements: Python 3.12+, `clang`, `git`, and GNU binutils for
`mipsel-linux-gnu` in `PATH`. On Linux the compiler is built with Docker.

```sh
git clone --recurse-submodules https://github.com/phoenix-nagase/bellissima.git
cd bellissima
python3 -m venv .venv && ./.venv/bin/pip install -r requirements.txt

make setup DISC="/path/to/Ace Combat 2 (USA).bin"   # extract the programs from your disc image
make toolchain                                      # build GCC 2.7.2 and fetch maspsx
make split                                          # generate assembly and linker scripts
make                                                # build and verify
```

`make` ends with `Ace Combat 2 [usa] rebuilds byte-identical.` For another
release, extract its disc the same way and add `REGION=<tag>` from the table
to `make split` and `make`. `make diff` shows where a build diverges and
`make progress` prints detailed counts.

## Layout

```
src/            C source, one file per translation unit
include/        headers
config/         splat configuration and symbols, per release
docs/           how the game is put together
drafts/         close but unmatched C, and the parked list
tools/          the toolkit (Stagecoach), as a submodule
```

## Documentation

- [`docs/disc.md`](docs/disc.md): the disc, the `ACE2.DAT` archive, and the
  three programs.
- [`docs/executable.md`](docs/executable.md), [`docs/dat00.md`](docs/dat00.md),
  [`docs/dat01.md`](docs/dat01.md): each program's units and memory layout.
- [`docs/modules.md`](docs/modules.md): the game's systems (the flight
  model, the AI, the HUD, the camera, the mission runner, scoring, weapons,
  effects), their code, their state and what they share.
- [`docs/formats.md`](docs/formats.md): every file format on the disc, for
  writing an importer.
- [`docs/missions.md`](docs/missions.md): how a mission is defined, what is
  data and what is code, with the first mission traced end to end.
- [`docs/regions.md`](docs/regions.md): how the releases differ.
- [`docs/port.md`](docs/port.md): the forms that let a native port compile
  the same C for a host (scratchpad and fixed addresses, pointer types),
  and the `PERFRAME` tags on what the flight's logic does once per step
  (`tools/tags.py --perframe`; [delta time](tools/docs/delta-time.md)).
- [`tools/docs/workflow.md`](tools/docs/workflow.md): converting, verifying
  and naming a function.
- [`tools/docs/matching/`](tools/docs/matching/README.md): how GCC 2.7.2
  decides the code it emits, and the source forms that match it.

## Roadmap

- [x] All six releases rebuild byte-identical from one source
- [x] Every compiled function in C, in every release (what stays assembly
  was hand-written: crt0 and the BIOS call stubs)
- [x] Data in C (all but 12 bytes per release, which no evidence assigns to
  an object; see `tools/decls.py` and `make progress`)
- [ ] Every function, global and record named and typed

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md).

## Used by

[Alphaville](https://github.com/phoenix-nagase/alphaville), a native port
for Windows, Linux, macOS and the web, compiles this C for the host
([`docs/port.md`](docs/port.md) has the forms that make that possible).

## Acknowledgements

Built on the decompilation community's tools:
[splat](https://github.com/ethteck/splat),
[spimdisasm](https://github.com/Decompollaborate/spimdisasm),
[maspsx](https://github.com/mkst/maspsx),
[old-gcc](https://github.com/decompals/old-gcc),
[m2c](https://github.com/matt-kempster/m2c),
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) and
[objdiff](https://github.com/encounter/objdiff)'s report format.

The decompiled code, tools and documentation were written with Anthropic's
Claude models under human direction. A function counts as matched only when
the whole build reproduces the retail bytes.

## Licence

*Ace Combat 2* is © Namco. The tools in `tools/` are MIT-licensed
([`tools/LICENSE`](tools/LICENSE)).
