#ifndef SDK_INTERNAL_H
#define SDK_INTERNAL_H

/* Types of the SDK libraries' own objects, which the SDK's headers do not
   declare: only the units that hold library code include this. */

#include "types.h"
#include <psyq/libgte.h>
#include <psyq/libgpu.h>
#include "structs.h"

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

/* The DMA interrupt register (DICR, 0x1F8010F4) by bytes: byte 2 holds the
   channels' interrupt enables (bit n for channel n) and the master enable,
   which libcd's stream code changes a channel at a time. */
typedef struct {
    unsigned char ctl[2];
    unsigned char enable;
    unsigned char flags;
} DmaDicrBytes;

/* One voice's registers in the SPU (16 bytes each from 0x1F801C00, libspu's
   _spu_RXX): volumes, pitch, start address, envelope settings, the
   envelope's current volume and the loop address. */
typedef struct {
    unsigned short vol_left;
    unsigned short vol_right;
    unsigned short pitch;
    unsigned short addr;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned short envx;
    unsigned short loop_addr;
} SpuVoiceRegs;

/* An ISO 9660 path table record, as libcd's CD_newmedia walks the path
   table: the name's length, the extended attribute length, the directory's
   first sector (little-endian, unaligned), its parent's number and the
   name, padded to an even length. */
typedef struct {
    unsigned char name_len;
    unsigned char ext_len;
    B4 extent;
    unsigned char parent[2];
    char name[2];
} IsoPathRec;

/* An ISO 9660 directory record, as libcd's CD_cachefile walks a directory's
   sector: its length, the extended attribute length, the file's first sector
   and size (both-endian; libcd reads the little-endian halves, unaligned),
   the date, flags, unit size, gap, volume number, and the name. */
typedef struct {
    unsigned char len;
    unsigned char ext_len;
    B4 extent;
    B4 extent_be;
    B4 size;
    B4 size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap;
    unsigned char vol_seq[4];
    unsigned char name_len;
    char name[1];
} IsoDirRec;

/* libgpu's state (SYS.OBJ), one record that ResetGraph clears: the GPU
   type _reset reports, whether the command queue is used, the debug level,
   the reverse flag, the frame buffer's size, the draw-sync callback's
   pending flag and the callback, and the current drawing and display
   environments. */
typedef struct {
    unsigned char type;
    unsigned char que;
    unsigned char debug;
    unsigned char reverse;
    short w;
    short h;
    volatile int drawsync_pending;
    int drawsync_cb;
    DRAWENV drawenv;
    volatile DISPENV dispenv;
} GpuEnv;

/* An entry of libcd's directory cache, one per path table record, as
   CD_newmedia fills it: the directory's number (counting from 1), its
   parent's number, its first sector and its name. */
typedef struct {
    int id;
    int parent;
    int extent;
    char name[32];
} CdIsoDir;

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
