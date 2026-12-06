#ifndef PSYQ_LIBGPU_H
#define PSYQ_LIBGPU_H

#include "types.h"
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
    u_char r0, g0, b0, code;
} P_TAG;

#define setlen(p, n) (((P_TAG *)(p))->len = (u_char)(n))
#define setaddr(p, a) (((P_TAG *)(p))->addr = (unsigned int)(a))
#define getaddr(p) (unsigned int)(((P_TAG *)(p))->addr)
/* Link a packet in at the head of an ordering-table entry. */
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setcode(p, c) (((P_TAG *)(p))->code = (u_char)(c))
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
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1, x2, y2;
} POLY_F3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1, x2, y2, x3, y3;
} POLY_F4;

/* Textured, flat-shaded polygons: each vertex carries texture coordinates,
   with the CLUT id on the first and the texture page on the second. */
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    short x2, y2;
    u_char u2, v2;
    u_short pad1;
} POLY_FT3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    short x2, y2;
    u_char u2, v2;
    u_short pad1;
    short x3, y3;
    u_char u3, v3;
    u_short pad2;
} POLY_FT4;

/* Gouraud-shaded polygons: a colour per vertex. The first colour shares the
   tag's word with the command byte, so only the later ones are spelled out. */
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, pad1;
    short x1, y1;
    u_char r2, g2, b2, pad2;
    short x2, y2;
} POLY_G3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, pad1;
    short x1, y1;
    u_char r2, g2, b2, pad2;
    short x2, y2;
    u_char r3, g3, b3, pad3;
    short x3, y3;
} POLY_G4;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char u2, v2;
    u_short pad2;
} POLY_GT3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char u2, v2;
    u_short pad2;
    u_char r3, g3, b3, p3;
    short x3, y3;
    u_char u3, v3;
    u_short pad3;
} POLY_GT4;

/* Lines. The two-point forms need no terminator; the polylines do. */
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1;
} LINE_F2;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, p1;
    short x1, y1;
} LINE_G2;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1, x2, y2;
    unsigned int pad;
} LINE_F3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    unsigned int pad;
} LINE_F4;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char r2, g2, b2, p2;
    short x2, y2;
    unsigned int pad;
} LINE_G3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char r3, g3, b3, p3;
    short x3, y3;
    unsigned int pad;
} LINE_G4;

/* Rectangles. The fixed-size variants take their dimensions from the command
   byte, so they carry no width or height of their own. */
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, w, h;
} TILE;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
} TILE_1;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
} TILE_8;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
} TILE_16;

/* Textured rectangles. */
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short w, h;
} SPRT;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
} SPRT_8;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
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
    u_long mode;
    RECT *crect;
    u_long *caddr;
    RECT *prect;
    u_long *paddr;
} TIM_IMAGE;

/* A drawing-mode packet: the texture page and window to switch to. */
typedef struct {
    u_long tag;
    u_long code[2];
} DR_MODE;

/* Drawing-area and block-move packets. */
typedef struct {
    u_long tag;
    u_long code[2];
} DR_AREA;

typedef struct {
    u_long tag;
    u_long code[5];
} DR_MOVE;

/* Texture-window and drawing-offset packets. */
typedef struct {
    u_long tag;
    u_long code[2];
} DR_TWIN;

typedef struct {
    u_long tag;
    u_long code[2];
} DR_OFFSET;

/* A drawing-priority packet: the mask-bit (0xE6) command word and a word
   of zero. */
typedef struct {
    u_long tag;
    u_long code[2];
} DR_PRIO;

/* A frame-buffer load packet: the copy command, the rectangle's position
   and size, then room for up to 12 words of pixels and the terminator. */
typedef struct {
    u_long tag;
    u_long code[3];
    u_long p[13];
} DR_LOAD;

/* A drawing-environment packet: up to 15 command words, as PutDrawEnv builds
   it from a DRAWENV. */
typedef struct {
    u_long tag;
    u_long code[15];
} DR_ENV;

/* A texture-page packet: one draw-mode (0xE1) command word. */
typedef struct {
    u_long tag;
    u_long code[1];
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
    u_short tpage;
    u_char dtd;      /* dither */
    u_char dfe;      /* draw to the displayed area */
    u_char isbg;     /* clear the area on PutDrawEnv */
    u_char r0, g0, b0;   /* clear colour */
    DR_ENV dr_env;              /* the packet PutDrawEnv builds */
} DRAWENV;

typedef struct {
    RECT disp;              /* the frame-buffer area shown */
    RECT screen;            /* where on the screen it goes */
    u_char isinter;  /* interlaced */
    u_char isrgb24;  /* 24-bit colour */
    u_char pad0, pad1;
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
    u_char r0, g0, b0, p0;
    u_char r1, g1, b1, p1;
    u_char r2, g2, b2, p2;
    u_char r3, g3, b3, p3;
    u_short tpage, clut;
    u_char u0, v0, u1, v1;
    u_char u2, v2, u3, v3;
    SVECTOR x0, x1, x2, x3;
    SVECTOR n0, n1, n2, n3;
    SVECTOR *v_ofs;
    SVECTOR *n_ofs;
    u_short vert0, vert1, vert2, vert3;
    u_short norm0, norm1, norm2, norm3;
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
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, vert1, vert2;
    } f3l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, norm1, vert1, norm2, vert2;
    } g3l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad;
        u_short norm0, vert0, vert1, vert2;
    } ft3l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad;
        u_short norm0, vert0, norm1, vert1, norm2, vert2;
    } gt3l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, pad;
    } f3;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_short vert0, vert1, vert2, pad;
    } g3;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, pad1;
    } ft3;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_short vert0, vert1, vert2, pad1;
    } gt3;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, vert1, vert2, vert3, pad;
    } f4l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } g4l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_short norm0, vert0, vert1, vert2, vert3, pad2;
    } ft4l;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_short norm0, vert0, norm1, vert1, norm2, vert2, norm3, vert3;
    } gt4l;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, vert3;
    } f4;
    struct {
        unsigned int id;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_char r3, g3, b3, p3;
        u_short vert0, vert1, vert2, vert3;
    } g4;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_char r0, g0, b0, p0;
        u_short vert0, vert1, vert2, vert3;
    } ft4;
    struct {
        unsigned int id;
        u_char u0, v0; u_short clut;
        u_char u1, v1; u_short tpage;
        u_char u2, v2; u_short pad0;
        u_char u3, v3; u_short pad1;
        u_char r0, g0, b0, p0;
        u_char r1, g1, b1, p1;
        u_char r2, g2, b2, p2;
        u_char r3, g3, b3, p3;
        u_short vert0, vert1, vert2, vert3;
    } gt4;
} TmdPacket;

/* Prototypes, as the SDK declares them. */
extern int OpenTIM(u_long *addr);
extern void AddPrim(void *ot, void *p);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void CatPrim(void *p0, void *p1);
extern int ClearImage(RECT *rect, u_char r, u_char g, u_char b);
extern int ClearImage2(RECT *rect, u_char r, u_char g, u_char b);
extern u_long *ClearOTag(u_long *ot, int n);
extern u_long *ClearOTagR(u_long *ot, int n);
extern void DrawOTag(u_long *p);
extern void DrawOTagEnv(u_long *p, DRAWENV *env);
extern void DrawPrim(void *p);
extern int DrawSync(int mode);
extern u_int DrawSyncCallback(void (*func)(void));
extern void DumpClut(u_short clut);
extern void DumpDispEnv(DISPENV *env);
extern void DumpDrawEnv(DRAWENV *env);
extern void DumpTPage(u_short tpage);
extern u_short GetClut(int x, int y);
extern DISPENV *GetDispEnv(DISPENV *env);
extern DRAWENV *GetDrawEnv(DRAWENV *env);
extern int GetGraphDebug(void);
extern int GetODE(void);
extern u_short GetTPage(int tp, int abr, int x, int y);
extern int IsEndPrim(void *p);
extern u_short LoadClut(u_long *clut, int x, int y);
extern u_short LoadClut2(u_long *clut, int x, int y);
extern int LoadImage(RECT *rect, u_long *p);
extern u_short LoadTPage(u_long *pix, int tp, int abr, int x, int y, int w, int h);
extern int MargePrim(void *p0, void *p1);
extern int MoveImage(RECT *rect, int x, int y);
extern void *NextPrim(void *p);
extern int OpenTMD(u_long *tmd, int obj_no);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg);
extern TMD_PRIM *ReadTMD(TMD_PRIM *tmdprim);
extern int ResetGraph(int mode);
extern DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
extern void SetDispMask(int mask);
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
extern void SetDrawLoad(DR_LOAD *p, RECT *rect);
extern void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
extern void SetDrawMove(DR_MOVE *p, RECT *rect, int x, int y);
extern void SetDrawOffset(DR_OFFSET *p, u_short *ofs);
extern void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage);
extern int SetGraphDebug(int level);
extern void SetLineF2(LINE_F2 *p);
extern void SetLineF3(LINE_F3 *p);
extern void SetLineF4(LINE_F4 *p);
extern void SetLineG2(LINE_G2 *p);
extern void SetLineG3(LINE_G3 *p);
extern void SetLineG4(LINE_G4 *p);
extern void SetPolyF3(POLY_F3 *p);
extern void SetPolyF4(POLY_F4 *p);
extern void SetPolyFT3(POLY_FT3 *p);
extern void SetPolyFT4(POLY_FT4 *p);
extern void SetPolyG3(POLY_G3 *p);
extern void SetPolyG4(POLY_G4 *p);
extern void SetPolyGT3(POLY_GT3 *p);
extern void SetPolyGT4(POLY_GT4 *p);
extern void SetSemiTrans(void *p, int abe);
extern void SetShadeTex(void *p, int tge);
extern void SetSprt(SPRT *p);
extern void SetSprt16(SPRT_16 *p);
extern void SetSprt8(SPRT_8 *p);
extern void SetTexWindow(DR_TWIN *p, RECT *tw);
extern void SetTile(TILE *p);
extern void SetTile1(TILE_1 *p);
extern void SetTile16(TILE_16 *p);
extern void SetTile8(TILE_8 *p);
extern int StoreImage(RECT *rect, u_long *p);
extern void TermPrim(void *p);

#endif /* PSYQ_LIBGPU_H */
