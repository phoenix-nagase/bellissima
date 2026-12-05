# Parked drafts

Candidates that came close to matching but were left as assembly, one file
per function, with the remaining difference described in `parked.txt`. Each
compiles on its own with `tools/trycc.py drafts/<func>.c <addr> <size>`. They
are the starting point for the next attempt, not part of the build. A
function with a real name (an SDK function such as `CdInit`) has its draft
under `<name>.<program>.c`, since the name is a function in each program.

`loop/` holds the closest candidate the cheap-model loop reached for each
function it tried without a match, and `tried.tsv` says which models tried
and how close each came (`tools/integrate.py` writes both, and removes a
function's entries once it is converted). `tools/batch.py --tried` lists
those functions for the next tier.
