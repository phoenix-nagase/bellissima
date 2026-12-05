# Contributing

Changes are welcome: a converted function, a better name with its evidence, a
correction to a document. This page says what a change has to satisfy.
[`tools/docs/workflow.md`](tools/docs/workflow.md) describes how to convert a
function and which tools help.

## Checking a change

Build from a clean state with your own disc dump (see "Building" in
[`README.md`](README.md)) and run:

```sh
make                      # must end with "Ace Combat 2 [usa] rebuilds byte-identical."
tools/tags.py --lint      # must exit 0
tools/audit.py . tools    # must end with "audit: 0 failure(s)"
make progress             # the counts your change moved
```

- **The build stays byte-identical.** Every commit must rebuild all three
  programs to the retail bytes. A converted function counts only once
  `make` says so; `tools/trycc.py` matching a function on its own is not
  enough, since a candidate is compiled there against its own declarations
  and not the unit's.
- **The tag lint passes.** `tools/tags.py --lint` reports a form that steers
  the compiler without a tag and exits 1.
- **The audit passes.** `tools/audit.py` fails on disassembly, binary files
  and private names in tracked files (see below); CI runs it on every push
  and pull request.
- A name changes through `tools/rename.py`, which updates the symbol file,
  every use and the function's twins in the other programs, and the build must
  stay byte-identical after it. Give the evidence for a name in a comment.
- Raw offsets become struct fields through `tools/structs.py retype`, which
  keeps only the rewrites that leave the unit's assembly unchanged
  (`docs/workflow.md`, "Recovering a struct"). A struct name defined twice
  with different bodies fails the tag lint.

## Forms that only steer the compiler

Sometimes the only C that reproduces retail contains something the original
programmers probably did not write: an unused local that sizes the stack
frame, an empty `do { } while (0)`, a `goto` that shapes a loop, an `__asm__`
barrier, a second name for a piece of data, a prototype that is knowingly
wrong. Such a form is allowed, but it must carry the tag that says so, as the
first thing in a comment on the same line or the line above:

```c
int pad[2]; /* FAKE(pad): frame size */
```

The tags (`FAKE(pad|dead|block|goto|expr|var|asm)`, `ALIAS`, `PROTO`) and
the rule for each are in [`tools/docs/tags.md`](tools/docs/tags.md). Write the
reason as what the form does for the compiler, or plainly that its purpose is
unknown; never invent a meaning for it. Prefer the plain form whenever one
matches, and remove a tag when a later change makes its form unnecessary.

## What must not be committed

- **No game data.** Nothing extracted from the disc: not the executables, not
  the archive, not images, sounds or text from it. The build reads those from
  `disc/`, which is ignored.
- **No disassembly.** The `asm/` tree that `make split` writes is generated
  from your disc and stays out of the repository, and so do listings,
  instruction dumps and diffs of retail code, in commits, issues and pull
  request descriptions alike. Describe a difference in words, or quote the one
  or two instructions that show it.
- **No copied code.** Do not copy code from other decompilation projects or
  from Sony's SDK sources, headers or samples, even where it would match.
  Reading them to understand a function is fine; the C here is written from
  the retail assembly. Some of those projects are under licences this one
  does not take on.

## Drafts

A function that came close but does not match yet can leave its best C in
[`drafts/`](drafts/README.md), with a row in `drafts/parked.txt` saying what
still differs. Drafts are not built; `tools/checkdrafts.py` lists those that
no longer compile against the current headers.

## Tools

The tools are a separate repository, included here as the `tools/`
submodule. A change to them goes to that repository, with its tests
(`python3 -m unittest discover -s tools/tests -p "test_*.py"`); update the
submodule here once it is merged there.
