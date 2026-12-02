#ifndef STRUCTS_H
#define STRUCTS_H

/* Structures recovered from the code that touches them.
 *
 * These live in a header rather than beside the function that first needed
 * them, so that signatures mentioning them can appear in include/functions.h
 * and the drafting context can resolve them.
 *
 * Field names and widths come from the offsets and instruction widths of the
 * accesses seen so far, so a struct here describes what the code does with the
 * storage, not a declaration anyone wrote.
 */

/* A pair of 16-bit coordinates. */
typedef struct {
    short x;
    short y;
} Point16;

/* Only as much as the stores reveal: a byte at offset 3, words at 4 and 8. */
typedef struct {
    unsigned char unk0[3];
    unsigned char unk3;
    unsigned int unk4;
    unsigned int unk8;
} Record801D42B4;

/* The graphics library's table of driver routines, at 0x801DCDC0. Its first
   word is the library's own RCS stamp for sys.c; the fifteen after it are the
   routines it dispatches through, several of which are already converted —
   the status read, the transfer request and the control write among them. A
   pointer to the table follows it immediately, which is how the library
   reaches it. */
typedef struct {
    const char *version;
    int (*call[15])();
} GpuDriver;

/* Written as a whole word but read a byte at a time. Its neighbours either
   side are words and it is four-byte aligned, so the storage is a word and the
   byte read takes its low end; a union is how both views are expressed. */
typedef union {
    int word;
    unsigned char byte;
} WordByte;

#endif /* STRUCTS_H */
