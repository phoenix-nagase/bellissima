#ifndef DAT01_STRUCTS_H
#define DAT01_STRUCTS_H

/* Types for the dat01 program (ACE2.DAT entry 1), each as it was written in the
   unit that first needed it. WordByte comes from the boot module's structs.h. */

#include "../structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libspu.h"
#include "psyq/libetc.h"
#include "psyq/libgte.h"
#include "psyq/libapi.h"
#include "psyq/libpress.h"

typedef struct {
    short type;
    short pad0;
    int pad1;
    volatile int val;
    int pad2[6];
} Obj;

typedef struct {
    u32 w[15];
} S60;

typedef struct {
    int pad0[2];
    unsigned int frame_count;
    int pad1;
    unsigned short width;
    unsigned short height;
} CBCResult;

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

typedef struct { int a; int b; } Pair;

/* One DMA channel's registers (base address, block control, channel
   control), 16 bytes per channel from 0x1F801080. */
typedef struct {
    volatile unsigned long madr;
    volatile unsigned long bcr;
    volatile unsigned long chcr;
    volatile unsigned long pad;
} DmaChannel;

#endif /* DAT01_STRUCTS_H */
