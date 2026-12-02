#ifndef DAT01_STRUCTS_H
#define DAT01_STRUCTS_H

/* Types for the dat01 program (ACE2.DAT entry 1), each as it was written in the
   unit that first needed it. WordByte comes from the boot module's structs.h. */

#include "../structs.h"
#include "../psyq/libgpu.h"
#include "../psyq/kernel.h"

typedef struct {
    u32 *p;
    int b;
    int c;
} Request;

typedef struct {
    unsigned int *ptr;
    int mode;
} PosSource;

typedef struct {
    int a;
    int b;
    int c;
} Triple;

typedef struct {
    int w[15];
} Blob;

typedef struct {
    short x, y;
    unsigned short w, h;
} Rect4;

typedef struct {
    char b[4];
} Unk4;

typedef struct {
    short type;
    short pad0;
    int pad1;
    volatile int val;
    int pad2[6];
} Obj;

typedef struct {
    short x0, x1, x2, x3, x4, x5, x6, x7;
    unsigned char b0, b1;
} S801667E4;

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
    short left;
    short right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    int reverb;
    int mix;
} SpuExtAttr;

typedef struct {
    unsigned int mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

typedef struct {
    int f0;
    s16 f4;
    s16 f6;
    u8 pad8[8];
    s16 f10;
    s16 f12;
    u8 pad14[4];
    int f18;
    u8 pad1C[0xC];
} S80160E14;

typedef struct {
    u32 w[15];
} S60;

typedef struct {
    int   f0;
    int   f4;
    int   f8;
    int   fC;
    int   f10;
    int   f14;
    short f18;
    short f1A;
    int   f1C;
    short f20;
    short f22;
    int   f24;
    int   f28;
    short f2C;
    short f2E;
    short f30;
    short f32;
    int   f34;
} CBC_801616EC_t;

typedef struct {
    int pad0[2];
    unsigned int f8;
    int pad1;
    unsigned short f16;
    unsigned short f18;
} CBCResult;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fa;
    s16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    u16 f14;
    u8  f16;
    u8  f17;
} unk_80166664;

typedef struct {
    unsigned int pad[7];
    unsigned int tag;
    unsigned int rest[15];
} DrawEnvLocal;

typedef struct {
    u32 w[23];
} AlignedDrawEnv;

typedef struct {
    u8 pad00[4];
    s16 field4;
    u8 pad06[2];
    volatile s16 field8;
    u8 pad0A[6];
} Unk9D72C;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned short dx;
    unsigned short dy;
    unsigned char  pad[8];
    unsigned short tp;
    unsigned char  b16;
    unsigned char  b17;
    unsigned char  flag;
    unsigned char  r;
    unsigned char  g;
    unsigned char  b;
} SpriteIn;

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

typedef struct {
    int field0;
    short field4;
    short field6;
} Unk_800A2118;

struct CdfileRec {
    int pos;
    int size;
    char name[16];
};

typedef struct {
    char pad00[0x18];
    struct { unsigned short x, y, w, h; } area[2];
    int cur;
    unsigned short x;
    unsigned short y;
    int pad30;
    int done;
} Flip161B6C;

typedef struct {
    unsigned char b[4];
} B4;

/* libetc's interrupt state (INTR.OBJ). */
typedef struct {
    unsigned short started;
    unsigned short inInterrupt;
    void (*handlers[11])(void);
    unsigned short enMask;
    unsigned short saveMask;
} IntrEnv;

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

/* libcd's CdlLOC and CdlFILE (ISO9660.OBJ's directory cache). */
typedef struct CdlLOC {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdlLOC;

typedef struct CdlFILE {
    CdlLOC pos;
    unsigned long size;
    char name[16];
} CdlFILE;

typedef struct {
    int vlcbuf[2];
    int vlcid;
    int imgbuf[2];
    int imgid;
    RECT rect[2];
    int rectid;
    RECT slice;
    int isdone;
} DecEnv;

typedef struct {
    unsigned int len : 28;
    unsigned int type : 3;
} FileEnt;

typedef struct { int v[4]; } Ids4;

typedef struct { int a; int b; } Pair;

#endif /* DAT01_STRUCTS_H */
