# Compiling the C for a host

The C here is written for one compiler and one machine, but a native port
compiles the same files with a host compiler against a reimplemented SDK.
A few forms keep both builds possible. All are in `include/common.h` and
`include/types.h`; none changes the retail image.

| Form | In the matching build | For a host compiler |
| --- | --- | --- |
| `PSX_BUILD` | defined (the Makefile defines `__GNUC__` as 2) | not defined |
| `RETURN_UNSET` | a bare `return` in a function that is `int` | `return 0` |
| `HARD_REG("$2")` | pins a local to a register of the console | nothing |
| `setTagLen(p, n)` | one store of a packet's first word: length `n`, link cleared | `setlen` and `setaddr` |
| `SCRATCHPAD(off)` | `(char *)(0x1F800000 + off)` | may be defined before `common.h` as a buffer |
| `SCRATCHPAD_VAL(T, m)`, `SCRATCHPAD_PTR(T, m)`, `MEMBER_VAL(p, T, m)` | member `m` of a layout `T` at its offset (`OFFSET_OF`), as an object of the member's type that the compiler does not take for part of a struct | the same, with the host's offsets |
| `FIXED_RAM(addr)` | `(char *)addr`, for the few fixed addresses in main memory | may be defined before `common.h` |
| `PART_NAME(type, name, target)`, `PART_ASM_NAME`, `PART_ASM_NAME_N` | `extern type name[]`: a symbol of its own that the link puts inside another object (`ALIAS_AT` in a program's `commons.c`, or the declaration's assembler name) | `static type *const name = (type *)(target)`, a pointer to that part |
| `FONT_ALT(src, m)` (`include/dat00/structs.h`) | member `m` of a font's kana sheet, read through `alt_set` though it is null for every font | 0 when `alt_set` is null |
| `intptr_t`, `uintptr_t` | `int`, `unsigned int` | `<stdint.h>` |

Rules that follow from them:

- A pointer is never kept in an `int`. A variable, parameter, field or table
  that holds an address has a pointer type (`char *` where the code adds
  byte offsets). Where the code really computes an address with integer
  arithmetic, or the pointer form changes what the compiler emits (an
  index times a constant plus the pointer is the usual case), the integer
  is `intptr_t` and the cast is `(intptr_t)`, never `(int)`.
- The scratchpad and the fixed addresses are reached only through
  `SCRATCHPAD` and `FIXED_RAM`, never by number. What lies in the scratchpad
  is a type, one per phase that overlays it, each reached from
  `SCRATCHPAD(0)` through its own macro (`include/dat00/structs.h`):
  `GameScratch` (`SCRATCH`: the text state `FONT_CUR`, the flight code's
  working vector, angles and matrices, the HUD's lists), `Scratch3F24`
  (`FLT_SCRATCH`: the 3D scene passes), `MenuMdlScratch` (`MMDL_SCRATCH`:
  the menu models) and the briefing's `BriefTrailScratch` and
  `BriefMapScratch`. An access is a member (`SCRATCH->sv.vx`). Where the
  code only matches when the compiler does not see a member access (GCC
  2.7.2 lets a load from one struct pass a store to a plain object, not a
  store to another struct's member), the same member is named through
  `SCRATCH_VAL(m)`, `FONT_VAL(m)`, `MMDL_VAL(m)` or, for a record reached
  by pointer, `FONT_AT(p, m)`: still the member's type at the member's
  offset, so a host's layout holds. Layouts with pointer members are
  larger on a 64-bit host (`Scratch3F24` is exactly 1024 bytes on the
  console), so its buffer has to be larger than the console's.
- An object has one name. Part of it is reached as a member or as the
  object and an offset. Where the code only matches when the compiler cannot
  tell that two accesses are to one object (it would share an address
  register, or keep a value across a store), the second name is declared
  with `PART_NAME` and its `ALIAS` tag, never with a bare `extern` or
  `__asm__("name")`: a host build must not get a second object.
- An object has its full size on a host, and a read outside an object
  reads what the console reads there. Where the console's layout differs
  (a common shorter than what the code copies into it, an index one before
  or past an array that the code tests before its bound), the matching build
  keeps the console's form under `PSX_BUILD` and the host's is the full
  object or the value read: `acsel_saved_cams` (`src/dat00/commons.c`),
  `TITLE_GAME_AVAIL` (`src/dat00/title_screens.c`), and
  `SPU_SET_VOICE_ATTR` (`src/dat00/497F0.c`) for the result of a library
  function this release returns a value from and later SDK headers declare
  `void`.
- Variable arguments are read with `va_start`, `va_arg` and `va_end`.
  `font_printf` (`src/dat00/47220.c`) defines the SDK header's forms of
  them for the matching build (a pointer stepped along the stack) and
  includes `<stdarg.h>` for a host.
- SDK functions are declared in `include/psyq/` with the SDK's own
  prototypes; a call that passes one of the game's own types casts it.

- A table of pointers is allocated as a count times `sizeof(T *)`, and a
  common that holds a pointer is `void *` in the program's `commons.c`.

What a 64-bit host still needs: the file table at 0x80016804 (counts and entry
addresses in one `int` array), records read from files whose offsets are
turned into addresses in place (the HUD's message tables among them), and
`Krom2RawAdd`'s result. The port's own documentation lists what it does
about them.
