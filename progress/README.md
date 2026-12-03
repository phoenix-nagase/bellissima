# Progress reports

One report per release, named after its boot file: `SLUS_004.04.json` (USA),
`SCES_006.99.json` (Europe), `SCES_009.01.json` (France),
`SCES_009.02.json` (Germany), `SLPS_008.30.json` (Japan) and
`SLPS_008.30_rev1.json` (Japan, Rev 1, whose boot file has the same name).
They are in objdiff's report format, which
progress trackers read; `.github/workflows/progress.yml` uploads them to
[decmp.dev](https://decmp.dev/phoenix-nagase/bellissima) on every push and
keeps each as an artifact named `<boot file>_report`, which
[ByteMatch](https://bytematch.dev/phoenix-nagase/bellissima) reads.

Every build rebuilds the retail bytes exactly, so a report measures what
other splat-based projects measure when they compare their matching build
with itself:

- **Code:** a function counts as matched once it is C, and as unmatched while
  its C file still includes it as assembly. Assembly that was never C (Sony's
  hand-written routines and the data islands in the code, marked
  `/* HASM: */` on their line) counts as matched, as splat's `hasm` segments
  do elsewhere.
- **Data:** a C file's data counts as matched. The data that splat still emits
  as raw assembly splits, not yet owned by any C file, counts as unmatched,
  one unit per split.
- **Units and categories:** each C file is a unit, complete when all its code
  and data match; each program (the boot module, `dat00`, `dat01`) is a
  category.

The reports are written from a local build, since building needs your own
disc image:

```sh
make REGION=usa
tools/objdiff_report.py usa -o progress/SLUS_004.04.json
```
