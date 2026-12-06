#ifndef SDK_INTERNAL_H
#define SDK_INTERNAL_H

/* Types of the SDK libraries' own objects, which the SDK's headers do not
   declare: only the units that hold library code include this. */

#include "types.h"
#include <psyq/libgte.h>
#include <psyq/libgpu.h>

/* libetc's interrupt state (INTR.OBJ). */
typedef struct {
    unsigned short started;
    unsigned short inInterrupt;
    void (*handlers[11])(void);
    unsigned short enMask;
    unsigned short saveMask;
    int savePcr;
    int jmpbuf[12];
    int stack[1024];
} IntrEnv;

/* A polyline is terminated by this word rather than by its length alone. */
#define GPU_POLYLINE_END 0x55555555

/* A drawing-priority packet: the mask-bit (0xE6) command word and a word
   of zero. */
typedef struct {
    u_long tag;
    u_long code[2];
} DR_PRIO;

/* libgpu draw queue entry: the function, its parameter, the callback data
   and a copy of the packet (64 entries in each program). */
typedef struct GpuQueue {
    int (*func)();
    unsigned long *param;
    int cbdata;
    unsigned long buf[21];
} GpuQueue;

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

/* libcd's timeout alarm (BIOS.OBJ): the VSync count to give up at, a
   polling count, and the name of the waiting function. */
typedef struct CdAlarm {
    int time;
    int count;
    char *name;
} CdAlarm;

/* libcd's CdRead state (CDREAD.OBJ): sectors requested, destination,
   current address, mode, sector size in words, sectors left, last and
   first VSync, current sector, and the callbacks CdRead replaced. */
typedef struct CdReadState {
    volatile int nsector;
    volatile int addr;
    volatile int buf;
    volatile int mode;
    volatile int sectsize;
    volatile int remain;
    volatile int ltime;
    int start;
    volatile int pos;
    volatile int oldsync;
    volatile int oldready;
} CdReadState;

#endif /* SDK_INTERNAL_H */
