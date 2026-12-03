# Progress reports

One report per release, named after its boot file: `SLUS_004.04.json` (USA),
`SCES_006.99.json` (Europe), `SCES_009.01.json` (France) and
`SCES_009.02.json` (Germany). They are in objdiff's report format, which
progress trackers read; `.github/workflows/progress.yml` uploads them to
[decmp.dev](https://decmp.dev/phoenix-nagase/bellissima) on every push and
keeps each as an artifact named `<boot file>_report`, which
[ByteMatch](https://bytematch.dev/phoenix-nagase/bellissima) reads.

Every build rebuilds the retail bytes exactly, so a report measures what is
written in C: a function counts as matched once it is C, and as unmatched
while it is still included as assembly. Each C file is a unit; each program
(the boot module, `dat00`, `dat01`) is a category. Data is not measured.

The reports are written from a local build, since building needs your own
disc image:

```sh
make REGION=usa
tools/objdiff_report.py usa -o progress/SLUS_004.04.json
```
