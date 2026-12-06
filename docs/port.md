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
- SDK functions are declared in `include/psyq/` with the SDK's own
  prototypes; a call that passes one of the game's own types casts it.

What a 64-bit host still needs is listed in the port's own documentation:
records that keep pointers in `int` members or in scratchpad words, sizes
passed to the allocator for tables of pointers, and files whose offsets are
turned into addresses in place.
