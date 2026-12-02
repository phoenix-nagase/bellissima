#ifndef DAT00_STRUCTS_H
#define DAT00_STRUCTS_H

/* Types for the game program (ACE2.DAT entry 0), each as it was written in the
   unit that first needed it; see docs/dat00.md. WordByte comes from the boot
   module's structs.h. */

#include "../structs.h"
#include "../psyq/libgpu.h"
#include "../psyq/kernel.h"

typedef struct { int a, b, c, d, e, f; } Ent24;

typedef struct { int w[4]; } V16;

/* The two camera records at D_800BC5A8 and D_800BC5CC: a position, a target
   and a step count. */
typedef struct { V16 pos; V16 tgt; int n; } Cam5A8;

typedef struct { int w[8]; } Blk32;

typedef struct {
    int w0;
    short x, y;
    int pad0[2];
    short a;
    short b;
    int pad1;
    int c;
} Dev2A0;

typedef struct { int f[22]; } S58;

typedef struct { unsigned char a, b, c, d; } S4;

typedef struct { unsigned char a, n, d[1]; } S2D;

typedef struct { char a; unsigned char n; unsigned char d[1]; } S2C;

/* Fields of the block D_800B71A8 points at are reached as struct members:
   stores through it do not hold back loads of other globals. D_800B71A8 is
   declared char *, so cast to this where fields are used. */
typedef struct { int w[0x1000]; } Work71A8;

typedef struct { int f[9]; } S36;

typedef struct {
    char pad0[0xA8];
    short a[6];
    char pad1[0xE4 - 0xB4];
    short b[4];
    char pad2[0x114 - 0xEC];
    int x, y, z;
} T47C60;

typedef struct { unsigned short a, b, c, d; short x, y; } Rect12;

typedef struct { unsigned int tag; unsigned int w; } Ent8;

typedef struct {
    int f0, f4, f8, fC;
    int f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34;
    int f38, f3C;
    int f40;
    char pad44[0x58 - 0x44];
    int f58, f5C, f60, f64, f68, f6C;
    char pad70[0x7C - 0x70];
    int f7C, f80, f84, f88;
    int f8C, f90;
    int f94, f98, f9C, fA0;
    char padA4[0xB0 - 0xA4];
    int fB0;
    int n;
    P_TAG *rec[28];
    Ent8 ent[2];
} Gfx8074;

typedef struct { short x, y, z; } Vec3S;

typedef struct { unsigned int w0, w1; short v[8]; } Quad24;

typedef struct {
    u32 *p;
    int b;
    int c;
} Request;

typedef struct {
    int a;
    int b;
    int c;
} Triple;

typedef struct {
    int w[15];
} Blob;

typedef struct { short x, y, w, h; } R4;

typedef struct { int w[135]; } B21C;

typedef struct { int vx, vy, vz, pad; } VecI;

/* A camera move: from, to and a frame count. */
typedef struct { V16 from; V16 to; int count; } CamMove;

typedef struct { short vx, vy, vz, pad; } VecS;

/* Camera-like record at D_800BD1D8: a short count at 4, two words at 0x24 and 0x28. */
typedef struct { int unk0; short n; char pad[0x1E]; int a; int b; } S1;

typedef struct { char pad[0xC]; unsigned char a, b; unsigned short c; } S97;

typedef struct { int w[8]; } S32;

typedef struct {
    char c0; char c1; char c2; char c3;
    short s4; short s6; short s8; short sA; short sC; short sE;
    char c10; char c11; char c12; char c13;
    short s14; short s16; short s18; unsigned short s1A_; short s1C; short s1E;
    short s20; short s22; short s24; short s26; int w28;
} E;

/* An actor record of the game program: flags at 0, position at 0x24, a set of
   state shorts at 0xA8 and a second set at 0xE4. */
typedef struct {
    int flags;
    int f4;
    char pad0[0x10];
    int f18;
    int f1C;
    int f20;
    int vx, vy, vz, f30, f34, f38;
    int f3C;
    int f40, f44, f48;
    int f4C;
    int f50, f54, f58;
    int f5C;
    int f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84;
    unsigned char c88;
    unsigned char c89;
    char c8A;
    unsigned char c8B;
    short s8C;
    short s8E;
    short s90;
    short s92;
    short s94;
    short s96;
    short s98;
    char pad3c[2];
    short s9C;
    char pad3d[2];
    int fA0;
    int fA4;
    short a[6];
    int fB4;
    char pad5a[8];
    int fC0;
    char pad5b[4];
    int fC8;
    char pad5c[8];
    int fD4;
    char pad5c2[4];
    int fDC;
    int fE0;
    short st[4];
    int fEC;
    int fF0;
    int fF4;
    char pad6[0x10];
    int f108;
    int f10C;
    int f110;
    int f114, f118, f11C;
    int f120, f124;
    int f128;
    int f12C, f130;
    int f134;
    int f138, f13C, f140, f144;
    int f148;
    char pad10b[8];
    int f154;
    int f158;
} Actor;

/* One 8-byte entry of the font table: texture coordinates, size and a vertical offset. */
typedef struct { unsigned char u, v; unsigned short w, h, yo; } Glyph;

typedef struct { int w[4]; } Blk16;

typedef struct { int w[9]; } Blk36;

typedef struct { int w[25]; } Blk100;

typedef struct {
    int f0;
    int f4;
    int f8;
    int pad0a[3];
    int f18;
    int pad0b[2];
    int f24, f28, f2C;
    int pad0c;
    Blk16 f34;      
    int pad1[4];    
    int f54;        
    int f58;        
    int pad2[3];    
    Blk16 f68;      
    int pad3[4];    
    Blk36 f88;      
    Blk36 fAC;      
    Blk16 fD0;      
    Blk16 fE0;      
    Blk16 fF0;      
    Blk16 f100;     
    int f110;       
    int f114;
    int f118;
    int f11C;
    int f120;
    int f124;
    int f128;
    int pad11[0x42];
    int f234;
    int f238;
    int f23C;
} PS;

typedef struct {
    int pad0[4];    
    Blk16 f10;      
    int pad1[9];    
    Blk16 f44;      
} PQ;

typedef struct {
    int flag;
    char *p[12];
} Reloc;

typedef struct { int v[4]; } V4;

typedef struct {
    int a;
    int b;
    int c;
    int d;
} V4_53330;

typedef struct {
    int w[9];
} Head;

typedef struct {
    int x[4];
} Tail;

typedef struct {
    Head head;
    Tail tail;
    char pad[0x144];
} Big;

typedef struct {
    Head head;
    char pad[0x7C];
    int fieldA0;
} InStruct;

typedef struct {
    char pad00[0x14];
    int f14;
    char pad18[0x74];
    short f8C;
    char pad8E[4];
    short f92;
    short f94;
    char pad96[0x3A];
    int fD0;
} S8005AAC0;

typedef struct {
    char pad00[4];
    int f4;
    char pad08[0x10];
    unsigned int f18;
} T8005AAC0;

typedef struct {
    int w;
    int h;
    int x;
    int c;
    int d;
    int arr[256];
    char *e;
    int f;
} Room18;

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
    int field_10;
    u32 arr[256];
    int field_414;
    int field_418;
} Unk80064570;

typedef struct {
    u32 unk0;       
    u32 flags;
    u32 idx;
    u8  pad[0x30];  
    u32 *ptr;       
} T0;

typedef struct {
    u8  pad0;
    u8  f1;
    u8  f2;
    u8  pad3;
    u16 f4;
    u8  pad6[6];
    u16 fC;
    u8  padE[10];
    u16 f18;
    u8  pad1A[6];
    u16 f20;
    u8  pad22[10];
} Ent847;

typedef struct { short x; short z; } Vec2s;

typedef struct { int vx, vy, vz, pad; } Vec16;

typedef struct { short vx, vy, vz, pad; } Vec8;

typedef struct { short x, y; } Pair2;

typedef struct {
    unsigned short outx;   
    unsigned short outy;   
    unsigned short pad0;   
    unsigned short pad1;   
    unsigned short in0;    
    unsigned short in1;    
    unsigned short in2;    
    unsigned short pad2;   
    int pad3[4];           
    int r30;               
    int r34;               
} L8008B074;

typedef struct {
    char pad0[4];
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fa;
} Entry_8B7B4;

typedef struct {
    char pad0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned short h4;
    unsigned short h6;
    unsigned short h8;
    unsigned short ha;
    unsigned short hc;
    unsigned short he;
    unsigned char b10;
    unsigned char b11;
    char pad12;
    unsigned char b13;
    short h14;
    unsigned short h16;
    unsigned short h18;
    unsigned short h1a;
    unsigned short h1c;
    unsigned short h1e;
    unsigned short h20;
    unsigned short h22;
    unsigned short h24;
    unsigned short h26;
    int w28;
} Big_8B7B4;

typedef struct {
    unsigned short m[9];
    char pad0[14];
    int a20, a24, a28;
    int pad1;
    int b30, b34, b38;
    int pad2;
    int c40;
} Unit70DCC;

typedef struct {
    int dx, dy, dz;
    int pad0;
    short m[9];
    short pad1[7];
} Locals;

typedef struct { int w[8]; } T20;

typedef struct { int w[17]; } T44;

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
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 unk8;
    u16 unkA;
    u8 unkC[8];
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 flag;
    u8 r;
    u8 g;
    u8 b;
} Unk800A1588Src;

typedef struct {
    int field0;
    short field4;
    short field6;
} Unk_800A2118;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
} S_35428;

typedef struct {
    int f0;
    int f1;
    int f2;
    int f3;
    int f4;
    int f5;
    int f6;
    int f7;
    int f8;
} A_35428;
typedef struct { char data[21]; } SaveTitle;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 w;
    s16 h;
} Tile16;

typedef struct {
    int x, y, z, pad, rx, ry;
} S8004B8E0;

typedef struct {
    int a, b, c, pad, d;
} T8004B8E0;

typedef struct {
    int x, y, z, pad, rx, ry, rz;
} S8004BBE8;

typedef struct {
    char pad00[0x34];
    int unk34;
    char pad38[0x1C];
    int unk54;
    char pad58[0x48];
    unsigned int unkA0;
    char padA4[0x68];
    int unk10C;
} Func8005B670Obj;

typedef struct {
    u8  b0;
    u8  b1;
    s16 h2;
    s16 h4;
    s16 h6;
    int w8;
    int wC;
    int w10;
} St_8004665C;

typedef struct {
    u8 pad00[4];
    s16 field4;
    u8 pad06[2];
    volatile s16 field8;
    u8 pad0A[6];
} Unk9D72C;

typedef struct {
    int v[3];
} S3;

typedef struct {
    char s[21];
} Unk8007B23C;

typedef struct {
    short f0;
    short f1;
    short f2;
    short f3;
    short f4;
    short f5;
    short f6;
    short f7;
    unsigned char f8;
    unsigned char f9;
} DispInfo8009FEA0;

typedef struct {
    short f0;
    short f2;
    char f4[3];
    char f7;
    short f8;
    short fA;
    short fC;
    short fE;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f1A;
    short f1C;
    short f1E;
    short f20;
    short f22;
} Rec7CA0;

typedef struct {
    int w[4];
} Quad;

typedef struct { int r, g, b; u16 a; } ClutRGB;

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
    unsigned int voice;
    unsigned int mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    unsigned short pitch;
    unsigned short note;
    unsigned short sample_note;
    short envx;
    unsigned int addr;
    unsigned int loop_addr;
    int a_mode;
    int s_mode;
    int r_mode;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    unsigned short sl;
    unsigned short adsr1;
    unsigned short adsr2;
} SpuVoiceAttr;

typedef struct {
    int x;
    int y;
    int z;
    int unk0C;
    int f10;
    int f14;
    int f18;
    int unk1C;
    int pad20[4];
    int f30;
    int pad34[8];
    int f54;
    int f58;
    int f5C;
} Unk3F24;

typedef struct { int w[9]; } Copy24;

typedef struct { int w[4]; } Copy16;

typedef struct {
    unsigned char pad0[0x44];
    int f44;
    int pad1;
    int f4C;
    unsigned char pad2[0x44];
    short f94;
    unsigned char pad3[0x4E];
    short state[4];
    int fEC;
} Obj599;

typedef struct {
    int w[4];
} Tmp599;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    s16 h14;
    s16 h16;
    u8 pad[16];
    int ptr;
} S82040;

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
} S82564;

typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} Prim82564;

typedef struct {
    short f0;
    short f1;
    short f2;
    short f3;
} Rec800B8768;

typedef struct {
    short x0, x1, x2, x3, x4, x5, x6, x7, x8, x9;
    unsigned short x10;
    unsigned char x11, x12;
} T8009FD20;

typedef struct {
    unsigned int pad[7];
    unsigned int tag;
    unsigned int rest[15];
} DrawEnvLocal;

typedef struct {
    int f[0x88 / 4];
    char v0[0x20];
    char v1[0x20];
    int uv;
} Obj3F24;

typedef struct {
    int f0[0x48 / 4];
    int sxy[4];
    int f58[(0x6C - 0x58) / 4];
    int sz[4];
    int f7C[(0x224 - 0x7C) / 4];
    int *f224;
    u32 *f228;
    int f22C;
    int f230;
    int f234;
    int f238[(0x308 - 0x238) / 4];
    int m308[(0x3B8 - 0x308) / 4];
    u32 *ot;
    int dist;
    int f3C0[(0x3D4 - 0x3C0) / 4];
    int *cam;
    short sv[4];
    int m3E0[8];
} Scratch3F24;

typedef struct {
    int v[4];
} Four;

typedef struct {
    char pad0[0x8C];
    short f_8C;
    char pad1[0x1A];
    short a[6];
    char pad2[0x10];
    int f_C4;
} T5810C;

typedef struct { int v[3]; } Three;

/* The actor fields func_800495DC uses (see Actor). */
typedef struct {
    u32 flags;
    u32 pad04[7];
    int f20;
    u8  pad24[0x66];
    u8  f8A;
    u8  pad8B[7];
    s16 f92;
    u8  pad94[0xC];
    int fA0;
    u32 padA4;
    s16 h[6];
    int fB4;
    u8  padB8[0x2C];
    s16 h4[4];
    u8  padEC[0x1C];
    int f108;
    u8  pad10C[8];
    int f114;
    int f118;
    int f11C;
} Unk800495DC;

/* Display context D_800B8008 points to: an ordering-table pointer per buffer at 0x178. */
typedef struct { char pad[0x178]; u32 *ot[2]; } Disp8008;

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

typedef struct { int a; int b; int c; int d; } Quad4;

typedef struct {
    char pad0[0x18];
    int f18;
    char pad1[0xC];
    int f28;
    char pad2[0x18];
    int f44;
    char pad3[0x4];
    int f4C;
    char pad4[0x44];
    short f94;
    char pad5[0xA];
    int fA0;
    char pad6[0x40];
    short fE4[4];
} Ent55864;

typedef struct {
    char pad0[0x18];
    int f18;
    char pad1[0x4];
    int f20;
    char pad2[0x10];
} Rec800B;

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

typedef struct { int w0; int x, y, z; short a, b, c, d; } Rec24;

typedef struct { int w0, w4, w8, wC, w10, w14, w18, w1C; char pad[0x10]; short h30, h32, h34; char pad2[0x12]; } Rec72;

typedef struct { int w[24]; } Rec96;

typedef struct { u32 w[10]; } PrimWords;

/* Saved copy of the first 19 scratchpad words. */
typedef struct { int w[19]; } ScratchSave;

/* Option bytes and levels at 0x208 of D_800B8670 (func_80078EF4). */
typedef struct {
    char pad0[0x208];
    unsigned short f208, f20A;
    int f20C;
    unsigned char f210, f211, f212, f213, f214, f215;
} Opt8670;

/* Fields of D_800B71A8 set from the options (func_80078EF4). */
typedef struct {
    char pad0[0x48];
    unsigned char f48, f49;
    char pad4A[2];
    int f4C;
} Sys71A8;

/* A 0x4C-byte record from D_800B8108, copied to the scratchpad at 0x14. */
typedef struct {
    int f0, f4, f8, fC, f10;
    Ent24 *src;
    int f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48;
} Rec4C;

/* A textured quadrilateral packet written as words. */
typedef struct {
    u32 tag, code, xy0;
    union { u32 w; struct { u8 u, v; u16 c; } b; } uv0;
    u32 xy1;
    union { u32 w; struct { u8 u, v; u16 c; } b; } uv1;
    u32 xy2;
    union { u32 w; struct { u8 u, v; u16 c; } b; } uv2;
    u32 xy3;
    union { u32 w; struct { u8 u, v; u16 c; } b; } uv3;
} FT4W;

/* A flag, a drawing-mode packet and a two-entry ordering table. */
typedef struct {
    int flag;
    DR_MODE dm;
    u32 ot[2];
    int pad;
} Mode1C;

/* One of the 0x6A8-byte slots at D_800B7EC0 (func_80065034). */
typedef struct {
    int id, flags, f8, depth;
    int x, y, w, h;
    int r, g, b, f2C;
    void (*fn)();
    int f34, f38;
    Rec4C *rec;
    DRAWENV env[2];
    u32 drenv[2][16];
    u32 *ot[2];
    Mode1C *mode[2];
    u32 tile[2][4];
    FT4W ft[2];
    FT4W digit[2][11];
    u32 ot1[2];
    DRAWENV env2[2];
    u32 drenv2[2][16];
} Slot6A8;

typedef struct {
    int flags;
    int unk4;
    int unk8;
    int field_C;
    int field_10;
    int field_14;
    int field_18;
    short field_1C;
    short field_1E;
} Ent8006B3CC;

typedef struct { int f0; int f4; } DK2;

typedef struct { int w[135]; } CpA;

typedef struct { int w[216]; } CpB;

typedef struct {
    char pad00[0x28];
    unsigned int f28;
    unsigned int f2c;
    char pad30[0x14];
    int f44;
    char pad48[0x4];
    int f4c;
    char pad50[0x44];
    short f94;
    char pad96[0x4E];
    short fe4;
    char padE6[0x62];
    unsigned int f148;
} S54988;

typedef struct {
    char pad00[0x10];
    int f10;
    char pad14[0x4];
    int f18;
    char pad1C[0x4];
    int f20;
    char pad24[4];
    unsigned int f28;
    unsigned int f2c;
} S54988b;

typedef struct { int a; int b; int c; int d; } Q16_53080;

typedef struct { int w[135]; } S540;

typedef struct { int w[216]; } S864;

typedef struct {
    int kind;
    int x, y;
    int fC, f10;
    int f14, f18;
    unsigned short f1C, f1E;
    char str[0x18];
} Item38;

typedef struct {
    int x, y, f8, fC, f10, f14;
    int x2, y2, f20, f24, f28;
    int x3, y3, f34, f38, f3C;
} MisRow;

typedef struct { unsigned short f0; unsigned char f2, f3; unsigned short f4; short f6; } Hdr;

typedef struct {
    unsigned char pad[4];
    unsigned char f4;
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    unsigned short f8;
    unsigned short fA;
    unsigned short fC;
    unsigned short fE;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f1A;
    short f1C;
    short f1E;
    short f20;
    short f22;
} S8008B4A0;

typedef struct { int w[4]; } LBlk16;

typedef struct { short s[9]; } Mat;

typedef struct {
    short idx;
    short val;
    int w;
} Ent85CF0;

typedef struct {
    char pad0[0x218];
    int f218;
    int f21C;
    u16 a220[0x20];
    u16 a260[0x20];
    u8 a2A0[4];
    u8 a2A4[16];
    u16 a2B4[0x20];
    u8 a2F4[4];
    u8 a2F8[16];
    u16 a308[0x20];
    u8 a348[4];
    u8 a34C[16];
} Rec5BD60;

typedef struct {
    u8 flag;
    u8 type;
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 e;
} Ent80036514;

typedef struct {
    u32 f0;
    int pad0[3];
    int f10;
} SA;

typedef struct {
    int pad0[4];
    int v[3];
    int pad1[6];
    int f34;
    int f38;
    int f3C;
} SB;

typedef struct {
    int f0, f4, f8, fC;
} SC;

typedef struct {
    u32 f0;
    int f4, f8, fC, f10;
    int f14, f18, f1C;
    int f20;
    int f24, f28, f2C;
    int f30;
    int f34, f38, f3C;
    int pad[8];
} SP;

typedef struct {
    short m[3][3];
    short pad;
    int t[3];
} SM;

typedef struct { int w[4]; } Chunk16;

typedef struct {
    unsigned char flags;
    unsigned char index;
    unsigned char pad;
    unsigned char type;
    unsigned short a;
    unsigned short b;
    unsigned short c;
    unsigned short d;
} Rec_80097428;

typedef struct {
    int v[4];
    short rot[3];
    short pad1;
    short t[3];
    short pad2;
    int m[8];
} Work_80097428;

typedef struct {
    int a, b, c, d;
} Tmp4;

typedef struct { int x, y, z, w; } Vec4_59788;

typedef struct {
    char pad0[0x10];
    Vec4_59788 v1;
    char pad1[0x10];
    int f;
    char pad2[0x10];
    Vec4_59788 v2;
    char pad3[0x14];
} Local_59788;

typedef struct {
    char _0[0xC];
    int f0c;
    char _1[0x14];
    int f24;
    int f28;
    int f2c;
    char _2[4];
    int f34;
    int f38;
    int f3c;
} Obj3E6BC;

typedef struct { unsigned a, b, c, d; } Words16;

typedef struct {
    unsigned w00;        
    unsigned pad04[3];
    unsigned w10;        
    int      f14;        
    unsigned pad18[15];
    int      f54;        
} Owner32B00;

typedef struct {
    unsigned w00;        
    unsigned pad04[3];
    unsigned w10;        
    unsigned w14;        
    unsigned w18;        
    unsigned pad1C[6];
    unsigned w34;        
    unsigned w38;        
    unsigned w3C;        
} Src32B00;

typedef struct {
    Words16       q0;         
    unsigned w10;        
    unsigned w14;        
    unsigned w18;        
    unsigned pad1C[5];
    unsigned w30;        
    unsigned w34;        
    unsigned w38;        
    unsigned w3C;        
    unsigned pad40;
    void    *p44;        
    unsigned w48;        
    unsigned w4C;        
    short    s50;        
    short    s52;        
    int      w54;        
    unsigned w58;        
    short    s5C;        
    short    s5E;        
} Slot8760;

typedef struct {
    int f0, f4;
    char pad8[0x94 - 8];
    int f94, f98, f9C, fA0;
} G8074;

typedef struct {
    unsigned short flags;
    unsigned char unk2[5];
    unsigned char state;
    short x;
    short y;
    short z;
    short w;
    short timer;
    short unk12;
    short a14;
    short a16;
    short a18;
    short a1A;
    short a1C;
    short a1E;
    short a20;
    short a22;
} Unk51B54;

/* Unk51B54 seen as a box: colour at 4, centre at 8, width and height at 12. */
typedef struct {
    u16 flag;
    s16 kind;
    u8  r0, g0, b0, pad;
    s16 x0, y0;
    u16 w0, h0;
} Unk51B54Box;

typedef struct {
    u32 flags;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    volatile int f34;
    u8 pad38[0x50];
    s16 s88[30];
} Entry8003203C;

typedef V16 Rec4;

typedef struct { unsigned short f0, f2, f4, f6; short f8, fA; } Tbl12;

typedef struct {
    char pad0[0x24];
    int x, y, z;
    char pad1[0x12C];
    int f15C, f160, f164, f168, f16C;
} Obj170;

typedef struct {
    char pad0[0x10];
    int a10;
    char pad1[4];
    int a18;
    char pad2[4];
    int a20;
    int a24;
    int a28;
    int a2C;
} SubObj;

typedef struct { int v[3]; } Tri;

typedef struct {
    unsigned char f0[0x24];
    int rows[3][0x21];
    int w1B0;
    int w1B4;
    unsigned char b1B8[0x10];
    int w1C8;
    int w1CC;
    short h1D0[0x18];
    unsigned char b200;
    unsigned char b201;
    unsigned char b202;
    unsigned char b203;
} Rec7F548;

typedef struct Rec31C9C_ {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    s16 f10;
    s16 f12;
    u32 f14;
} Rec31C9C_;

typedef struct Vtx31C9C_ {
    s16 a;
    s16 b;
    s16 c;
} Vtx31C9C_;

typedef struct Prim31C9C_ {
    u32 f00, f04, f08, f0C;
    u32 f10, f14, f18, f1C;
    u32 f20, f24, f28;
    u16 f2C, f2E;
    s16 f30, f32;
    u16 f34;
    s16 f36;
    u16 f38;
    s16 f3A;
    u16 f3C;
    s16 f3E;
    u16 f40;
    s16 f42, f44, f46;
    s16 f48, f4A, f4C, f4E;
    s16 f50, f52, f54, f56;
    s16 f58, f5A, f5C, f5E;
    s16 f60;
    u16 f62;
    s16 f64, f66;
    u32 f68, f6C, f70, f74, f78, f7C;
    u32 f80, f84, f88, f8C, f90;
    u32 f94, f98, f9C, fA0, fA4;
} Prim31C9C_;

typedef struct {
    short x;
    short y;
    short z;
    short dx;
    short dy;
    short dz;
    short duration;
    short unkE;
} Frame80095C14;

typedef struct {
    short delta[4];
    unsigned short prev[4];
    short cur[4];
} Vars80095C14;

typedef struct {
    short x, y;
    u16 num;
    u16 icon;
    u16 flags;
    u16 type;
} Rec43088;

/* 0x28-byte primitive written by func_8009374C. */
typedef struct { u32 tag, f4, f8, fC, f10, f14, f18, f1C, f20, f24; } Prim374C;

/* 0x34-byte primitive written by func_800939BC. */
typedef struct { u32 tag, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30; } Prim39BC;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} Vec32394;

typedef struct { int w[4]; } Four32394;

typedef struct {
    int flags;
    int v0;         
    int v1;         
    int v2;         
    int v3;         
    int f14;        
    int f18;        
    int f1C;        
    int f20;        
    int f24;        
    int f28;        
    int f2C;        
    int f30;        
    int f34;        
    char pad[0x50]; 
    Vec32394 v[8];  
    int *cb;        
} Eff32394;

typedef struct {
    unsigned char flag;
    unsigned char unk1;
    unsigned short x;
    unsigned short y;
    unsigned short z;
} Ent97E38;

typedef struct {
    u32 id;
    u32 flags;
    u32 unk8;    
    u32 unkC;
    int x;
    int y;
    int w;
    int h;
} Unk80063CA0;

typedef struct { short v[34]; } Tab472CC;

typedef struct { int v[9]; } Arg472CC;

typedef struct { int w[0x60]; } Obj472CC;

typedef struct {
    int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
    char pad10[0x14];
    int f24;
    char pad28[0xC];
} Spd5B7C0;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    unsigned int f18;
    char pad1C[0x10];
    int f2C;
    char pad30[0x28];
} Trk5B7C0;


/* Views used by func_800666A4: the record D_800B8228 points to, the table
   entry at its 0x14, and the block at D_800B7EC0. */
typedef struct { int w[8]; } Sub66A4;

typedef struct {
    int f0, f4;
    int f8;
    Sub66A4 *fC;
    Sub66A4 *f10;
    int f14;
} Ent66A4;

typedef struct {
    int w[5];
    Ent66A4 *f14;
    int f18;
    int f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48;
} Rec66A4;

typedef struct {
    char pad[0x214C];
    int f214C;
    int pad2150[2];
    int f2158;
    int f215C;
} Base66A4;

typedef struct { int w[3]; } Blk12;

typedef struct { int w[5]; } Blk20;

typedef struct { int w[6]; } Blk24;

typedef struct {
    int d;
    short x, y;
    unsigned char kind, type, zc, ang;
} Blip40D00;

typedef struct { int x, y; } Pt40D00;

/* Target list of func_800436D8, at D_800B70F8 (doubly linked). */
typedef struct Node436D8 {
    struct Node436D8 *prev;
    struct Node436D8 *next;
    int key;
    int idx;
    short sx, sy;
} Node436D8;

typedef struct { int w[5]; } Vec436D8;
typedef struct { int w[7]; } Tab436D8;

typedef struct {
    int pos[3];
    int pad0C;
    int ang[3];
    int pad1C[11];
    int flags;
    int pad4C[5];
} Obj8760;

typedef struct {
    int flags;
    int pad04[4];
    int t;
    int pad18[5];
    int n;
    int pad30[2];
    POLY_FT4 prim[2];
    int pad88[16];
    int *uv;
} Obj7C94;

typedef struct {
    int vis[3];
    short v[6][4];
    LINE_F2 l[2][3];
} Obj804C;

typedef struct {
    int mask;
    short v[3][4];
    TILE_1 t[2][3];
} Obj80B8;

typedef struct {
    int flags;
    int pad04[3];
    int pos[3];
    int pad1C[5];
    short v[2][3][4];
    short ang[3];
    short pad66;
    POLY_F3 f3[2];
    TILE_1 t1[2];
} Obj8564;

typedef struct { u32 w[0xD8]; } Tbl360;

typedef struct { u32 w[0x87]; } Tbl21C;

typedef struct { int w[6]; } Blk5F508;

typedef struct { int w[10]; } Uv10;

/* The sprite func_8003DFE4 fills for one readout digit. */
typedef struct {
    u32 tag;
    u32 rgbc;
    u32 xy;
    u32 uvclut;
    u32 wh;
} NumSprt;

typedef struct {
    int a, b, c, d;
} Vec4_535A0;

typedef struct {
    int f0;
    int pad[3];
    int f10;
    int f14;
    int f18;
} Node80061ED0;

typedef struct {
    char pad0[0x30];
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int pad44[2];
    int f4C;
} Rec8008B604;

typedef struct {
    int f0;
    int f4;
} Pair8008B604;

/* One word of the record stream at D_800B7A00. */
typedef struct {
    unsigned int x : 8;
    unsigned int z : 8;
    unsigned int f16 : 1;
    unsigned int f17 : 1;
    int h : 9;
    unsigned int t : 5;
} Rec7A00;

/* The first twelve words of the record func_8002604C fills. */
typedef struct {
    int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C;
} A_2604C;

typedef struct { unsigned char a, n, res[13], thr[1]; } S8005CABC;

typedef struct { unsigned char r, g, b, cd; } Rgb4;

/* One of the 0x24-byte records at D_800B7CA0. */
typedef struct {
    short s0, s2;
    char c4, c5, c6, c7;
    unsigned short s8, sA, sC, sE, s10, s12, s14, s16, s18, s1A;
    unsigned short s1C, s1E, s20, s22;
} R7CA0;

typedef struct { char pad[0x12F8]; int n; } N12F8;

typedef struct { u8 b0, b1; char pad2[0x38 - 2]; short x, y, z; } Rec40;

typedef struct {
    u8 mask;
    u8 pad1;
    u8 type;
    u8 pad3;
    u16 x;
    u16 pad6;
    u16 y;
    u16 padA;
} Blip;

typedef struct {
    unsigned int len : 28;
    unsigned int type : 3;
} FileEnt;

typedef struct { int w[0xA8 / 4]; } Rec8564;

typedef struct { int w[7]; } Rec808C;

typedef struct { int w[0x174 / 4]; } Rec82D8;

typedef struct { int w[0x3F8 / 4]; } Rec803C;

typedef struct { int w[0x60 / 4]; } Rec8760;

typedef struct { int f[19]; } Ctx;

typedef struct { int f[12]; } Obj803C;

typedef struct { int w[7]; } Blk28;

typedef struct { unsigned char r, g, b; } Rgb3;

typedef struct {
    char pad[0x14];
    void *field;
} T800BC250;

/* The record D_800B863C points to and the block D_800B7EFC points to, as
   func_8008CF44 reads them. */
typedef struct { char pad[0x58]; short s58; } Rec863C_58;
typedef struct { char pad[0xC28]; int wC28; } Blk7EFC_C28;

/* Texture corners of one quad, in primitive layout (clut and tpage beside
   the first two corners). */
typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad2;
    u8 u3, v3;
    u16 pad3;
} UvQuad;

typedef struct {
    char pad00;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned short h4;
    unsigned short h6;
    unsigned short h8;
    unsigned short hA;
    unsigned short hC;
    unsigned short hE;
    unsigned char b10;
    unsigned char b11;
    unsigned char pad12;
    unsigned char b13;
    unsigned short h14;
    unsigned short h16;
    unsigned short h18;
    unsigned short h1A;
    unsigned short h1C;
    unsigned short h1E;
    unsigned short h20;
    unsigned short h22;
    unsigned short h24;
    unsigned short h26;
    int w28;
    int pad2C;
    unsigned short h30;
    unsigned short h32;
    unsigned short h34;
    unsigned short h36;
    short h38;
    short h3A;
    short h3C;
} Unk800B8594;

typedef struct { int p[4]; } PosCopy4;

/* POLY_FT4 with its tag and colour/code words whole. */
typedef struct {
    u32 tag;
    u32 code;
    short x0, y0;
    u8 u0, v0;
    u16 clut;
    short x1, y1;
    u8 u1, v1;
    u16 tpage;
    short x2, y2;
    u8 u2, v2;
    u16 pad0;
    short x3, y3;
    u8 u3, v3;
    u16 pad1;
} PolyFT4W;

/* A record of D_800B70E8 (func_8003671C): flags 0x10 = active, low nibble = kind
   of animation; `kind` indexes the SparkTex table D_800AAFFC. */
typedef struct { unsigned char flags, kind; short delay, life, age; unsigned short x, y; } Spark;

/* Texture rectangle of a Spark, 8 bytes each at D_800AAFFC. */
typedef struct { unsigned char u, v; unsigned short w, h, pad; } SparkTex;

typedef struct { u32 tag; u8 r0, g0, b0, code; u32 xy; u32 uv; u32 wh; } SprtW;

typedef struct { u32 tag; u32 rgbc; u32 xy0, xy1, xy2; u32 pad; } LineF3W;

typedef struct { u32 tag; u32 rgbc; u32 xy0, xy1, xy2, xy3; u32 pad; } LineF4W;

typedef struct { u32 tag; u32 rgbc; u32 xy0, xy1; } LineF2W;

typedef struct { u32 tag; u32 rgbc0; u32 xy0; u32 rgbc1; u32 xy1; u32 rgbc2; u32 xy2; u32 rgbc3; u32 xy3; } PolyG4W;

typedef struct { u8 pad[3]; u8 len; u32 code; } TpageW;

typedef struct {
    LineF3W l0, l1;
    LineF4W l2;
    LineF2W l3;
    SprtW s[26];
    PolyG4W g;
    SprtW t[14];
    TpageW tp[3];
} Panel44F84;

typedef struct { short x, y; } Ofs44F84;

typedef struct { V16 v[4]; } V16x4;

typedef struct { V16 v[2]; } V16x2;

typedef struct { int n[6]; } Cnt6;

/* Scratchpad as func_800953D4 uses it: projected screen points and depths
   of the two 64-point trails. */
typedef struct {
    int xy[2][0x40];
    short z[2][0x40];
} Scr953D4;

typedef struct { unsigned long tag; unsigned long code[2]; } RadarEnv2;

typedef struct { unsigned long tag; unsigned long code[1]; } RadarEnv1;

typedef struct {
    SPRT s0[9];
    LINE_F3 l3[3];
    LINE_F4 l4[6];
    LINE_F3 box[2];
    TILE bg;
    RadarEnv2 area[2];
    RadarEnv2 ofs[2];
    RadarEnv1 mode[4];
    TILE t0[0x23];
    SPRT s1[0x20];
    TILE t1[0x20];
    TILE t2[0x10];
    SPRT s2[0x20];
    LINE_F2 la;
    LINE_F2 lb;
    LINE_F3 lc;
} RadarPrims;

typedef struct { short x, y; } XY16;

typedef struct { unsigned char c[30]; } Order30;

typedef struct { short v[4]; } Short4;

/* Two camera records (eye and look-at) behind a two-word header. */
typedef struct { int h[2]; Cam5A8 c[2]; } CamSet;

typedef struct { short s[96]; } S96;

typedef struct { u32 tag; u32 c; int xy0; int xy1; } StarLine;

typedef struct { int h[3]; VecS v[6]; StarLine l[2][3]; } StarRec;

typedef struct { u32 tag; u32 c; int xy0; } Tl1;

typedef struct { int mask; VecS v[3]; Tl1 t[2][3]; } Spk;

typedef struct {
    int flags;              
    char pad04[0x14];
    int unk18;              
    char pad1C[0x08];
    int x;                  
    int y;                  
    int z;                  
    char pad30[0x08];
    int angle;              
    char pad3C[0x18];
    int unk54;              
    int unk58;              
    char pad5C[0x04];
    int unk60;              
    char pad64[0x04];
    int unk68;              
    char pad6C[0x1D];
    unsigned char state;    
    char pad8A[0x14];
    short index;            
    int flags2;             
    char padA4[0x04];
    short arrA8[6];         
    int unkB4;              
    char padB8[0x08];
    int unkC0;              
    char padC4[0x20];
    short arrE4[4];         
    char padEC[0x28];
    int unk114;             
    int unk118;             
    int unk11C;             
    char pad120[0x3C];
    int unk15C;             
    int unk160;             
    int unk164;             
} Obj4B200;

typedef struct { int w[19]; } ScrSave96BD8;

typedef struct { int xy[9][17]; short z[9][17]; } Scr96BD8;

#endif /* DAT00_STRUCTS_H */
