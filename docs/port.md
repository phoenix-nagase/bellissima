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
| `FIXED_RAM(addr)` | `(char *)addr`, for the few fixed addresses in main memory | may be defined before `common.h` |
| `PART_NAME(type, name, target)`, `PART_ASM_NAME`, `PART_ASM_NAME_N` | `extern type name[]`: a symbol of its own that the link puts inside another object (`ALIAS_AT` in a program's `commons.c`, or the declaration's assembler name) | `static type *const name = (type *)(target)`, a pointer to that part |
| `intptr_t`, `uintptr_t` | `int`, `unsigned int` | `<stdint.h>` |

Rules that follow from them:

- A pointer is never kept in an `int`. A variable, parameter, field or table
  that holds an address has a pointer type (`char *` where the code adds
  byte offsets). Where the code really computes an address with integer
  arithmetic, or the pointer form changes what the compiler emits (an
  index times a constant plus the pointer is the usual case), the integer
  is `intptr_t` and the cast is `(intptr_t)`, never `(int)`.
- The scratchpad and the fixed addresses are reached only through
  `SCRATCHPAD` and `FIXED_RAM`, never by number.
- An object has one name. Part of it is reached as a member or as the
  object and an offset. Where the code only matches when the compiler cannot
  tell that two accesses are to one object (it would share an address
  register, or keep a value across a store), the second name is declared
  with `PART_NAME` and its `ALIAS` tag, never with a bare `extern` or
  `__asm__("name")`: a host build must not get a second object.
- SDK functions are declared in `include/psyq/` with the SDK's own
  prototypes; a call that passes one of the game's own types casts it.

- A table of pointers is allocated as a count times `sizeof(T *)`, and a
  common that holds a pointer is `void *` in the program's `commons.c`.

What a 64-bit host still needs: the scratchpad words that hold pointers
(the menu models' ordering table and packet buffer at 0x3D8 and 0x3DC, the
text state's font entry), the file table at 0x80016804 (counts and entry
addresses in one `int` array), records read from files whose offsets are
turned into addresses in place (the HUD's message tables among them), and
`Krom2RawAdd`'s result. The port's own documentation lists what it does
about them.
