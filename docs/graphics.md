# GPU primitive packets

The module links the Psy-Q graphics library's primitive helpers. They are small
and self-contained, which made them the first functions converted to C, and
recovering them pinned down the packet layouts that the rest of the rendering
code will need.

## Packet layout

Every primitive begins with a 4-byte ordering-table link word, followed by the
words that are handed to the GPU:

```
offset 0   addr:24    address of the next packet in the ordering table
offset 3   len        count of words to transfer, i.e. everything after
                      the link word
offset 4   r0, g0, b0 base colour
offset 7   code       GP0 command
```

`len` and `code` are what the initialisers fill in. The remaining fields —
vertices, texture coordinates, per-vertex colours — are written by the caller,
and their arrangement follows from the command.

The definitions live in [`include/psyq/libgpu.h`](../include/psyq/libgpu.h),
reconstructed from the recovered `(len, code)` pairs and the command encoding.
Their members have the SDK's names and order (the link word `tag`, then
`r0, g0, b0, code`), so that the C which fills them in also compiles against
the SDK's own header.

## The initialisers

Each writes `len` at offset 3 and `code` at offset 7, and nothing else. Every
pair matches the documented GP0 command encoding, which is what identified
them: the `code` values rise in the hardware's order and the `len` values are
exactly the word counts those commands require.

| Address | Function | len | code | Primitive |
|---|---|---|---|---|
| `0x801D2A60` | `SetPolyF3` | 4 | `0x20` | flat triangle |
| `0x801D2A74` | `SetPolyFT3` | 7 | `0x24` | textured triangle |
| `0x801D2A88` | `SetPolyG3` | 6 | `0x30` | shaded triangle |
| `0x801D2A9C` | `SetPolyGT3` | 9 | `0x34` | shaded textured triangle |
| `0x801D2AB0` | `SetPolyF4` | 5 | `0x28` | flat quad |
| `0x801D2AC4` | `SetPolyFT4` | 9 | `0x2C` | textured quad |
| `0x801D2AD8` | `SetPolyG4` | 8 | `0x38` | shaded quad |
| `0x801D2AEC` | `SetPolyGT4` | 12 | `0x3C` | shaded textured quad |
| `0x801D2B00` | `SetSprt8` | 3 | `0x74` | 8×8 sprite |
| `0x801D2B14` | `SetSprt16` | 3 | `0x7C` | 16×16 sprite |
| `0x801D2B28` | `SetSprt` | 4 | `0x64` | sprite |
| `0x801D2B3C` | `SetTile1` | 2 | `0x68` | 1×1 rectangle |
| `0x801D2B50` | `SetTile8` | 2 | `0x70` | 8×8 rectangle |
| `0x801D2B64` | `SetTile16` | 2 | `0x78` | 16×16 rectangle |
| `0x801D2B78` | `SetTile` | 3 | `0x60` | rectangle |
| `0x801D2B8C` | `SetLineF2` | 3 | `0x40` | flat line |
| `0x801D2BA0` | `SetLineG2` | 4 | `0x50` | shaded line |

## Polylines

The four polyline forms additionally write a terminator word, because a
polyline's extent is marked in the data rather than by its length alone.

| Address | Function | len | code | Terminator at |
|---|---|---|---|---|
| `0x801D2BB4` | `SetLineF3` | 5 | `0x48` | `0x14` |
| `0x801D2BD4` | `SetLineG3` | 7 | `0x58` | `0x1C` |
| `0x801D2BF4` | `SetLineF4` | 6 | `0x4C` | `0x18` |
| `0x801D2C14` | `SetLineG4` | 9 | `0x5C` | `0x24` |

The terminator is `0x55555555`, and its offset is the link word plus one word
per transferred word except the terminator itself. All four offsets were
derived from the command format before being read out of the binary, and all
four agreed — which is the main reason to trust the structure definitions.

## Command-byte flags

Two functions modify an existing packet rather than initialising one.

| Address | Function | Effect |
|---|---|---|
| `0x801D2A10` | `SetSemiTrans` | sets or clears bit 1 of `code`, semi-transparency |
| `0x801D2A38` | `SetShadeTex` | sets or clears bit 0 of `code`, texture blending |

Both are worth a note for what they revealed about the compiler. Each loads and
modifies the command byte on both arms of its branch, and then both arms
converge on a single shared store. That looks deliberate, but writing the plain
if/else in C reproduces it exactly: the duplicate stores are merged by the
optimiser's cross-jumping, not by anything in the original source.
