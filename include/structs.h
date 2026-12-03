#ifndef STRUCTS_H
#define STRUCTS_H

#include "types.h"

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

/* A CD loader request, three words: the file-table entry to read (word 0
   holds the length in words in bits 0-27 and the type in bits 28-30, word 1
   the CD position), the mode (0 reads the file to dest, 1 plays it as an XA
   stream on the channel its type gives) and, for mode 0, the destination
   address. cdld_start copies the one it starts to cdld_request; the CD
   queue (cdq_) keeps a list of up to 60. */
typedef struct {
    unsigned int *entry;
    int mode;
    int dest;
} CdldRequest;

/* A pair of 16-bit coordinates. */
typedef struct {
    short x;
    short y;
} Point16;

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

/* Types each program defined for itself, kept once here for all three. */

typedef struct {
    unsigned char b[4];
} B4;

typedef struct {
    int w[15];
} Blob;

typedef struct {
    int w0;
    short x, y;
    int pad0[2];
    short a;
    short b;
    int pad1;
    int c;
} Dev2A0;

typedef struct {
    unsigned int pad[7];
    unsigned int tag;
    unsigned int rest[15];
} DrawEnvLocal;

typedef struct {
    unsigned int len : 28;
    unsigned int type : 3;
} FileEnt;

/* A conversion's flags, sign character, field width and precision. */
typedef struct {
    unsigned int minus : 1;
    unsigned int plus : 1;
    unsigned int alt : 1;
    unsigned int zero : 1;
    unsigned int hasprec : 1;
    unsigned int h : 1;
    unsigned int l : 1;
    unsigned int L : 1;
    char sign;
    int width;
    int prec;
} FmtSpec;

typedef struct { char data[21]; } SaveTitle;

typedef struct {
    unsigned char  pad[3];
    unsigned char  count;
    unsigned int   w0;
    unsigned int   w1;
    unsigned int   w2;
    unsigned int   w3;
    unsigned int   w4;
    unsigned int   w5;
} SpriteOut;

/* A root counter's registers (16 bytes per counter): the count at 0, then
   the mode and the target. */
typedef struct {
    u8 pad00[4];
    s16 mode;
    u8 pad06[2];
    volatile s16 target;
    u8 pad0A[6];
} RCntRegs;

/* A frame-buffer rectangle (RECT) as the image transfer routine reads it:
   x and y sent to the GPU as one word. */
typedef struct {
    int xy;
    short w;
    short h;
} RectXY;

#endif /* STRUCTS_H */
