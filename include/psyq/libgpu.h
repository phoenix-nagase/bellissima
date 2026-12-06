#ifndef PSYQ_LIBGPU_H
#define PSYQ_LIBGPU_H

#include "psyq/libgte.h"

/* GPU primitive packets.
 *
 * Layouts recovered from the retail executable and cross-checked against the
 * GP0 command encoding. Every packet starts with a 4-byte ordering-table link
 * word holding the address of the next packet and the count of words to send;
 * the words after it are what reaches the GPU, beginning with the command byte
 * and its base colour.
 *
 *   offset 0  addr:24  link to the next packet in the ordering table
 *   offset 3  len      words to transfer, i.e. everything after the link word
 *   offset 4  r0,g0,b0 base colour
 *   offset 7  code     GP0 command
 *
 * `len` and `code` are what the Set* routines below fill in; the polyline
 * packets also need a terminator word, which is why they carry a trailing pad.
 */

typedef struct {
    unsigned int addr : 24;
    unsigned int len : 8;
    unsigned char r0, g0, b0, code;
} P_TAG;

#define setlen(p, n) (((P_TAG *)(p))->len = (unsigned char)(n))
#define setaddr(p, a) (((P_TAG *)(p))->addr = (unsigned int)(a))
#define getaddr(p) (unsigned int)(((P_TAG *)(p))->addr)
/* Link a packet in at the head of an ordering-table entry. */
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setcode(p, c) (((P_TAG *)(p))->code = (unsigned char)(c))
#define setXYWH(p, _x0, _y0, _w, _h) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), \
    (p)->x2 = (_x0), (p)->y2 = (_y0) + (_h), (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)
#define setUVWH(p, _u0, _v0, _w, _h) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), \
    (p)->u2 = (_u0), (p)->v2 = (_v0) + (_h), (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)

/* A polyline is terminated by this word rather than by its length alone. */
#define GPU_POLYLINE_END 0x55555555

/* Flat-shaded polygons: one colour for the whole primitive. */
typedef struct {
    P_TAG tag;
    short x0, y0, x1, y1, x2, y2;
} POLY_F3;

typedef struct {
    P_TAG tag;
    short x0, y0, x1, y1, x2, y2, x3, y3;
} POLY_F4;

/* Textured, flat-shaded polygons: each vertex carries texture coordinates,
   with the CLUT id on the first and the texture page on the second. */
typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad0;
} POLY_FT3;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad0;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad1;
} POLY_FT4;

/* Gouraud-shaded polygons: a colour per vertex. The first colour shares the
   tag's word with the command byte, so only the later ones are spelled out. */
typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
} POLY_G3;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
    unsigned char r3, g3, b3, pad2;
    short x3, y3;
} POLY_G4;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad2;
} POLY_GT3;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad2;
    unsigned char r3, g3, b3, pad3;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad4;
} POLY_GT4;

/* Lines. The two-point forms need no terminator; the polylines do. */
typedef struct {
    P_TAG tag;
    short x0, y0, x1, y1;
} LINE_F2;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
} LINE_G2;

typedef struct {
    P_TAG tag;
    short x0, y0, x1, y1, x2, y2;
    unsigned int pad;
} LINE_F3;

typedef struct {
    P_TAG tag;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    unsigned int pad;
} LINE_F4;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
    unsigned int pad;
} LINE_G3;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char r1, g1, b1, pad0;
    short x1, y1;
    unsigned char r2, g2, b2, pad1;
    short x2, y2;
    unsigned char r3, g3, b3, pad2;
    short x3, y3;
    unsigned int pad;
} LINE_G4;

/* Rectangles. The fixed-size variants take their dimensions from the command
   byte, so they carry no width or height of their own. */
typedef struct {
    P_TAG tag;
    short x0, y0, w, h;
} TILE;

typedef struct {
    P_TAG tag;
    short x0, y0;
} TILE_1;

typedef struct {
    P_TAG tag;
    short x0, y0;
} TILE_8;

typedef struct {
    P_TAG tag;
    short x0, y0;
} TILE_16;

/* Textured rectangles. */
typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short w, h;
} SPRT;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
} SPRT_8;

typedef struct {
    P_TAG tag;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
} SPRT_16;

/* A frame-buffer rectangle, as passed to the image transfer routine. TIM
   image blocks carry one of these ahead of their pixel data. */
typedef struct {
    short x, y;
    short w, h;
} RECT;

/* A TIM image as the TIM reader describes it: the pixel mode, and the
   palette and the pixels, each a frame-buffer rectangle and the data for it. A
   null address means the image has no such part. */
typedef struct {
    unsigned int mode;
    RECT *crect;
    unsigned int *caddr;
    RECT *prect;
    unsigned int *paddr;
} TIM_IMAGE;

/* A drawing-mode packet: the texture page and window to switch to. */
typedef struct {
    unsigned int tag;
    unsigned int code[2];
} DR_MODE;

/* Drawing-area and block-move packets. */
typedef struct {
    unsigned int tag;
    unsigned int code[2];
} DR_AREA;

typedef struct {
    unsigned int tag;
    unsigned int code[5];
} DR_MOVE;

/* Texture-window and drawing-offset packets. */
typedef struct {
    unsigned int tag;
    unsigned int code[2];
} DR_TWIN;

typedef struct {
    unsigned int tag;
    unsigned int code[2];
} DR_OFFSET;

/* A drawing-priority packet: the mask-bit (0xE6) command word and a word
   of zero. */
typedef struct {
    unsigned int tag;
    unsigned int code[2];
} DR_PRIO;

/* A frame-buffer load packet: the copy command, the rectangle's position
   and size, then room for up to 12 words of pixels and the terminator. */
typedef struct {
    unsigned int tag;
    unsigned int code[3];
    unsigned int p[13];
} DR_LOAD;

/* A drawing-environment packet: up to 15 command words, as PutDrawEnv builds
   it from a DRAWENV. */
typedef struct {
    unsigned int tag;
    unsigned int code[15];
} DR_ENV;

/* A texture-page packet: one draw-mode (0xE1) command word. */
typedef struct {
    unsigned int tag;
    unsigned int code[1];
} DR_TPAGE;

/* Drawing and display environments.
 *
 * Sizes recovered from the stride between the two buffers set up at startup:
 * each 112-byte block holds a 92-byte drawing environment followed by a
 * 20-byte display environment. The drawing environment's fields are placed by
 * the code that sets the clear colour at offsets 25-27, the clear flag at 24
 * and the texture page at 20, and the display environment's by the screen
 * offset at 8 and the interlace flag at 16.
 */
typedef struct {
    RECT clip;              /* drawing area */
    short ofs[2];           /* drawing offset */
    RECT tw;                /* texture window */
    unsigned short tpage;
    unsigned char dtd;      /* dither */
    unsigned char dfe;      /* draw to the displayed area */
    unsigned char isbg;     /* clear the area on PutDrawEnv */
    unsigned char r0, g0, b0;   /* clear colour */
    DR_ENV dr_env;              /* the packet PutDrawEnv builds */
} DRAWENV;

typedef struct {
    RECT disp;              /* the frame-buffer area shown */
    RECT screen;            /* where on the screen it goes */
    unsigned char isinter;  /* interlaced */
    unsigned char isrgb24;  /* 24-bit colour */
    unsigned char pad0, pad1;
} DISPENV;

/* The two buffers are allocated as a pair so that one can be drawn into while
   the other is displayed. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} GpuBuffer;

/* libgpu draw queue entry: the function, its parameter, the callback data
   and a copy of the packet (64 entries in each program). */
typedef struct GpuQueue {
    int (*func)();
    unsigned long *param;
    int cbdata;
    unsigned long buf[21];
} GpuQueue;

/* One TMD primitive as ReadTMD returns it, every type in one layout: the
   packet's header word, four colours, the texture page and palette, four
   texture coordinates, the four vertices and normals (filled in from the
   object's tables), the two tables, and the vertex and normal indices. */
typedef struct {
    unsigned int id;
    unsigned char r0, g0, b0, p0;
    unsigned char r1, g1, b1, p1;
    unsigned char r2, g2, b2, p2;
    unsigned char r3, g3, b3, p3;
    unsigned short tpage, clut;
    unsigned char u0, v0, u1, v1;
    unsigned char u2, v2, u3, v3;
    SVECTOR x0, x1, x2, x3;
    SVECTOR n0, n1, n2, n3;
    SVECTOR *v_ofs;
    SVECTOR *n_ofs;
    unsigned short vert0, vert1, vert2, vert3;
    unsigned short norm0, norm1, norm2, norm3;
} TMD_PRIM;

/* An object of a TMD file, in the table after its header: where its
   vertices, normals and primitives start (offsets from the table) and how
   many there are of each, and its scale. */
typedef struct {
    int vert_top;
    int n_vert;
    int normal_top;
    int n_normal;
    int prim_top;
    int n_prim;
    int scale;
} TmdObject;

/* A primitive packet of a TMD file, as the TMD reader takes it apart: the
   header word (lengths, flags, mode), then by type the colours, texture
   coordinates with the palette and texture page, and the normal and vertex
   indices. Members are named after the reader's debug labels: F flat, G one
   colour or normal per vertex, T textured, 3 or 4 vertices, L lit (with
   normals). */
typedef union {
    unsigned int id;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short norm0, vert0, vert1, vert2;
    } f3l;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short norm0, vert0, norm1, vert1, norm2, vert2;
    } g3l;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad;
        unsigned short norm0, vert0, vert1, vert2;
    } ft3l;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad;
        unsigned short norm0, vert0, norm1, vert1, norm2, vert2;
    } gt3l;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short vert0, vert1, vert2, pad;
    } f3;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned char r1, g1, b1, p1;
        unsigned char r2, g2, b2, p2;
        unsigned short vert0, vert1, vert2, pad;
    } g3;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char r0, g0, b0, p0;
        unsigned short vert0, vert1, vert2, pad1;
    } ft3;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char r0, g0, b0, p0;
        unsigned char r1, g1, b1, p1;
        unsigned char r2, g2, b2, p2;
        unsigned short vert0, vert1, vert2, pad1;
    } gt3;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short norm0, vert0, vert1, vert2, vert3, pad;
    } f4l;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } g4l;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char u3, v3; unsigned short pad1;
        unsigned short norm0, vert0, vert1, vert2, vert3, pad2;
    } ft4l;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char u3, v3; unsigned short pad1;
        unsigned short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } gt4l;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned short vert0, vert1, vert2, vert3;
    } f4;
    struct {
        unsigned int id;
        unsigned char r0, g0, b0, p0;
        unsigned char r1, g1, b1, p1;
        unsigned char r2, g2, b2, p2;
        unsigned char r3, g3, b3, p3;
        unsigned short vert0, vert1, vert2, vert3;
    } g4;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char u3, v3; unsigned short pad1;
        unsigned char r0, g0, b0, p0;
        unsigned short vert0, vert1, vert2, vert3;
    } ft4;
    struct {
        unsigned int id;
        unsigned char u0, v0; unsigned short clut;
        unsigned char u1, v1; unsigned short tpage;
        unsigned char u2, v2; unsigned short pad0;
        unsigned char u3, v3; unsigned short pad1;
        unsigned char r0, g0, b0, p0;
        unsigned char r1, g1, b1, p1;
        unsigned char r2, g2, b2, p2;
        unsigned char r3, g3, b3, p3;
        unsigned short vert0, vert1, vert2, vert3;
    } gt4;
} TmdPacket;

#endif /* PSYQ_LIBGPU_H */
