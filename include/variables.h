#ifndef VARIABLES_H
#define VARIABLES_H

#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"

/* Module globals, declared as they are needed. The data itself still lives in
   the split data sections; these only let C reach it. Names and types are
   derived from how the code touches each one, so a type here means "the width
   of the accesses seen so far", not a recovered declaration. */

extern unsigned char D_801DCE08;
extern unsigned char D_801DCE0A;
extern int D_801DCFC0;
extern int D_801DCFC4;
extern int D_801DCFCC;
/* The word read a byte at a time; WordByte is in structs.h. */
extern WordByte D_801DCFD0;
extern unsigned char D_801DCFE0;
extern unsigned char D_801DCFE1;
extern int D_801DD2D4;
extern int D_801DD304;
extern int D_801DE414;

/* A table of function pointers reached through a global pointer. Six thin
   wrappers each expose one entry; nothing yet says what the entries do, so the
   table is indexed rather than given invented field names. */
extern void (**D_801DE3B0)(void);

extern volatile int D_801DECD0;

/* Calls made on the current stream; zero starts a new one. */
extern short D_801DCB70;

extern int D_801DD268;

extern unsigned short D_801DD32A;

extern u32 *D_801E14F8;

extern unsigned char D_801DCFDC;

extern unsigned char D_801E13F4[];

extern volatile unsigned int *D_801DCEDC;

/* Reached as volatile: stores through these must not be moved into a branch
   delay slot, which is how the retail code behaves. */
extern volatile unsigned short *D_801DE3B8;

extern volatile unsigned int *D_801DE8A8;

extern volatile int D_801DE8CC;

extern int D_801E3938;

extern int D_801DE3C4[];

extern unsigned char D_801DCD19[];

extern void *D_801F7D04;

extern volatile unsigned int *D_801DCED8;

extern int D_801DCF20;

extern int D_801DCF24;

extern volatile unsigned int *D_801DCEE0;

extern volatile unsigned int *D_801DCEE4;

extern volatile unsigned int *D_801DCEE8;

extern int D_801DCFD4;

/* ------------------------------------------------------------------------
 * Recovered from how the code accesses each address, by tools/dataref.py:
 * the width of every load and store across the whole module, and whether an
 * index is added before the access. A type here therefore states the size of
 * the storage and nothing more. It is evidence rather than a guess, but it is
 * not a recovered declaration: signedness is only known where a sign-extending
 * load appears, an array bound is not known at all, and anything the code
 * dereferences is left out of this list because width alone cannot give its
 * target type.
 * ------------------------------------------------------------------------ */

extern int D_80010000;
extern unsigned short D_801CB494;
extern short D_801CB498;
extern signed char D_801CB49A;
/* Set when the boot sequence has finished; written by the main state machine. */
extern int D_801DCB38;
/* The main state machine's state. */
extern int D_801DCB3C;
/* Compressed title images, one per screen; see func_801CD7CC. */
extern u8 *D_801DCB40[];
extern int D_801DCB48;
extern int D_801DCB4C;
extern int D_801DCB50;
extern int D_801DCB54;
extern int D_801DCB58;
extern u32 *D_801DCB60;
extern volatile int D_801DCB64;
extern int D_801DCB68;
extern unsigned char D_801DCB6C;
extern unsigned char D_801DCB6D;
extern unsigned char D_801DCB6E;
extern unsigned char D_801DCE09;
extern unsigned char D_801DCE0B;
extern short D_801DCE0C;
extern short D_801DCE0E;
extern volatile int D_801DCE10;              /* draw-sync callback pending */
extern int D_801DCE14;
extern volatile DISPENV D_801DCE74;           /* current display environment */
extern int D_801DCE88[];
extern int D_801DCE9C[];
extern int D_801DCEB8[];                    /* last three words of MoveImage's packet */
extern volatile int D_801DCEFC[];
extern volatile int D_801DCF00;
extern volatile int D_801DCF04;
extern volatile int D_801DCF0C;
extern volatile int D_801DCF10;
extern int D_801DCF14;
extern int D_801DCF18;
extern int D_801DCF1C;
extern int D_801DCF28;
extern int D_801DCFD8;
extern int D_801DD084[];
extern int D_801DD104[];
extern int D_801DD184[];
extern int D_801DD204[];
/* The CD-ROM library's three status bytes, one array: the interrupt handler
   stores to [0] through its address and to [1] and [2] directly, and reads
   back what it has just stored. */
extern volatile unsigned char D_801DD29C[3];
extern int D_801DD2CC;
extern int D_801DD2D0;
/* libcd's CdRead state (CDREAD.OBJ): sectors requested, destination,
   current address, mode, sector size in words, sectors left, last and
   first VSync, current sector, and the callbacks CdRead replaced. */
extern struct CdReadState {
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
} D_801DD2D8;
extern int D_801DD320;
extern int D_801DD324;
extern unsigned short D_801DD358;
extern unsigned short D_801DD35A;
extern int D_801DD35C;
extern int D_801DE3C0;
extern volatile int D_801DE3E4;
extern volatile int *D_801DE410;              /* 0x1F801080  DMA channel registers */
extern int D_801DE418;
extern int D_801DE428;
extern int D_801DE42C;
extern int D_801DE430;
extern int D_801DE434;
extern int D_801DE438;
extern int D_801DE43C;
extern int D_801DE444;
extern unsigned short D_801DE448;
extern unsigned short D_801DE44A;
extern int D_801DE44C;
extern int D_801DE450;
extern int D_801DE454;
extern int D_801DE458;
extern int D_801DE88C;
extern int D_801DE890;
extern unsigned short D_801DE8AC;
extern int D_801DE8B0;
extern int D_801DE8B4;
extern int D_801DE8B8;
extern int D_801DE8BC;
extern int D_801DE8C0;
extern int D_801DE8C4;
extern int D_801DE8C8;
extern volatile int D_801DE8D0;
extern int D_801DE8E4;
extern int D_801DE8E8;
extern volatile int D_801DE8EC;
extern int D_801DE8F0;
extern int D_801DE8F4;
extern int D_801DE8F8;
extern int D_801DE8FC;
extern int D_801DEC18;
extern int D_801DEC88;
extern int D_801DEC98;
extern int D_801DECA8;
extern int D_801DECB8;
/* The resumable LZSS decoder's state between calls; see func_801CD8C0. */
extern u32 D_801DECD8;      /* bytes to produce per call */
extern u32 D_801DECDC;      /* 0 flag byte next, 1 an item, 2 copying */
extern u8 *D_801DECE0;      /* input */
extern u8 *D_801DECE4;      /* output */
extern int D_801DECE8;      /* distance bits */
extern int D_801DECEC;      /* distance mask */
extern int D_801DECF0;      /* longest copy */
extern u8 *D_801DECF4;      /* copy source */
extern int D_801DECF8;      /* copy length */
extern int D_801DECFC;      /* bytes copied so far */
extern unsigned char D_801DED00;    /* flag byte */
extern int D_801DF51C[];
extern int D_801E13A8;
/* libgpu's packet for _clr, and its drawing-area tail. */
extern unsigned long D_801E13B0[];
extern unsigned long D_801E13D4[];
extern int D_801E13B4;
extern int D_801E13B8;
extern int D_801E13BC;
extern int D_801E13C0;
extern int D_801E13C4;
extern int D_801E13C8;
extern int D_801E13CC;
extern int D_801E13D0;
extern int D_801E13D8;
extern int D_801E13DC;
extern int D_801E13E0;
extern int D_801E14FC;
extern int D_801E1500;
extern int D_801E1504;
extern int D_801E1508;
/* libcd's timeout alarm (BIOS.OBJ): the VSync count to give up at, a
   polling count, and the name of the waiting function. */
extern struct CdAlarm {
    int time;
    int count;
    char *name;
} D_801E1528;
/* libcd's cached directory (ISO9660.OBJ): a CdlFILE per entry. */
extern struct CdlFILE {
    struct CdlLOC {
        unsigned char minute;
        unsigned char second;
        unsigned char sector;
        unsigned char track;
    } pos;
    unsigned long size;
    char name[16];
} D_801E1538[];
extern unsigned char D_801E1539[];
extern unsigned char D_801E153A[];
extern int D_801E153C[];
extern unsigned char D_801E1540[];
extern int D_801E1B14[];
extern int D_801E1B38[];
extern int D_801E1B3C[];
extern int D_801E1B40[];
extern int D_801E3948;
extern int D_801E394C;
extern volatile int D_801F7968;
/* Two TIM packs: a count, then offsets to each image. */
extern u32 *volatile D_801F796C;
extern u32 *volatile D_801F7970;
extern u32 *D_801F7974;
extern unsigned short D_801F7BE4[];
extern unsigned char D_801F7BE8;
extern unsigned char D_801F7BE9[];
extern unsigned char D_801F7BEA[];
extern unsigned char D_801F7BEB[];
extern unsigned short D_801F7C34[];
extern unsigned short D_801F7C36[];
extern unsigned char D_801F7C3C[];
extern unsigned char D_801F7C58;
extern unsigned char D_801F7C59;
extern unsigned char D_801F7C5A;
extern unsigned char D_801F7C5B;
extern unsigned char D_801F7CAC;
/* Memory-card event handles, opened at startup: four for the software card
   driver's results (done, error, timeout, new card), then four for the
   hardware's, in the same order. The wait routines test them in turn. */
extern int D_801F7CEC;
extern int D_801F7CF0;
extern int D_801F7CF4;
extern int D_801F7CF8;
extern int D_801F7D00;
extern int D_801F7D08;
extern int D_801F7D0C;
extern int D_801F7D10;
extern int D_801F7D14;
extern int D_801F7D18;
/* Directory of the card last listed, as the BIOS fills it in. */
extern DIRENTRY D_801F7978[];
extern unsigned char D_801F7FCC[];
extern unsigned char D_801F7FCD[];
extern unsigned char D_801F7FCE[];
/* The loader's executable records, three EXECs in a row: the two read at
   startup, and the one the exit path builds from the second before handing it
   to the BIOS. It is moved to point at that one on exit. */
extern EXEC *D_801F7FE8;
/* libgpu draw queue: 64 entries of {func, param, cbdata, copied packet}. */
extern volatile struct GpuQueue {
    int (*func)();
    unsigned long *param;
    int cbdata;
    unsigned long buf[21];
} D_801F7FF0[];
extern int D_801F7FF4[];
extern int D_801F7FF8[];
extern int D_801F97F0;

/* ------------------------------------------------------------------------
 * Library data that the hardware and the drivers are reached through.
 *
 * Every pointer below is initialised in the image to a hardware register
 * address, and the width the code accesses it at matches the register: the
 * CD-ROM registers are bytes and are accessed with byte loads, the DMA
 * registers are words. Each library keeps its own table of these in its
 * writable data, which is why the DMA control register is pointed to four
 * times; the tables therefore also mark which library each stretch of data
 * belongs to. Register names follow the console's documented memory map.
 * ------------------------------------------------------------------------ */

/* Graphics library (its data block opens with the sys.c stamp at 0x801DCDC0). */
extern GpuDriver D_801DCDC0;
extern GpuDriver *D_801DCE00;                /* -> D_801DCDC0 */
extern int (*D_801DCE04)();                  /* print hook, -> printf at 0x801D0F60 */
extern volatile unsigned int *D_801DCEEC;    /* 0x1F8010E0  DMA 6 (ordering table) address */
extern volatile unsigned int *D_801DCEF0;    /* 0x1F8010E4  DMA 6 block control */
extern volatile unsigned int *D_801DCEF4;    /* 0x1F8010E8  DMA 6 channel control */
extern volatile unsigned int *D_801DCEF8;    /* 0x1F8010F0  DMA control */

/* CD-ROM library (its data block opens with the bios.c stamp at 0x801DD2B4). */
extern volatile unsigned char *D_801DD284;   /* 0x1F801800  CD-ROM index/status */
extern volatile unsigned char *D_801DD288;   /* 0x1F801801  CD-ROM register 1 */
extern volatile unsigned char *D_801DD28C;   /* 0x1F801802  CD-ROM register 2 */
extern volatile unsigned char *D_801DD290;   /* 0x1F801803  CD-ROM register 3 */
extern volatile unsigned int *D_801DD294;    /* 0x1F801020  common delay */
extern volatile unsigned short *D_801DD298;  /* 0x1F801C00  SPU register base */
extern volatile unsigned int *D_801DD2B8;    /* 0x1F801018  CD-ROM delay */
extern volatile unsigned int *D_801DD2BC;    /* 0x1F8010F0  DMA control */
extern volatile unsigned int *D_801DD2C0;    /* 0x1F8010B0  DMA 3 (CD-ROM) address */
extern volatile unsigned int *D_801DD2C4;    /* 0x1F8010B4  DMA 3 block control */
extern volatile unsigned int *D_801DD2C8;    /* 0x1F8010B8  DMA 3 channel control */

extern volatile unsigned short *D_801DD308;  /* 0x1F801040  controller/serial port base */
extern volatile unsigned int *D_801DD30C;    /* 0x1F801070  interrupt status, mask after */
extern volatile int *D_801DD318;             /* 0x1F801814  GPU status/control (GP1) */
extern volatile int *D_801DD31C;             /* 0x1F801110  timer 1 counter */

/* Interrupt module (its data block opens with the intr.c stamp at 0x801DE390). */
extern volatile unsigned short *D_801DE3B4;  /* 0x1F801070  interrupt status */
extern volatile unsigned int *D_801DE3BC;    /* 0x1F8010F0  DMA control */
extern volatile unsigned int *D_801DE3E8;    /* 0x1F801114  timer 1 mode */
extern volatile unsigned int *D_801DE3EC;    /* 0x1F8010F4  DMA interrupt */

/* Sound. */
extern volatile unsigned short *D_801DE894;  /* 0x1F801C00  SPU register base */
extern volatile unsigned int *D_801DE898;    /* 0x1F8010C0  DMA 4 (SPU) address */
extern volatile unsigned int *D_801DE89C;    /* 0x1F8010C4  DMA 4 block control */
extern volatile unsigned int *D_801DE8A0;    /* 0x1F8010C8  DMA 4 channel control */
extern volatile unsigned int *D_801DE8A4;    /* 0x1F8010F0  DMA control */

/* Points at 0x80010000, the start of overlay RAM; the resident code reaches
   overlay data through it at offsets such as 0x8AC and 0xE30. */
extern unsigned char *D_801DCD14;

/* Added once splat was given the $gp value and could name the variables in
   small data; typed the same way as the block above.

   Sixteen of them are volatile: the CD-ROM loader's state, private to the $gp
   unit, which its interrupt-driven callbacks update. Which ones was settled by
   tools/volsearch.py rather than guessed — six functions in the unit match with
   exactly this set, and making the neighbouring D_801DEC04, D_801DEC60 and
   D_801DEC80 volatile too breaks one of them. The evidence in the output is no
   reuse of a loaded value, no forwarding of a stored one, and no folding of an
   unsigned halfword load into a signed one. */
extern volatile unsigned short cdvol_mono;
extern volatile int D_801DEBF8;
extern volatile int D_801DEBFC;
extern int D_801DEC04;
extern unsigned D_801DEC0C;
extern int D_801DEC10;
extern volatile int cdld_mode;
extern volatile int cdld_stage;
extern volatile int cdld_error;
extern volatile int cdld_remaining;
extern int cdld_start_sector;
extern volatile int cdld_frames;
extern volatile int cdld_ready_count;
extern volatile int cdld_ready_result0;
extern volatile int cdld_ready_result1;
extern volatile int D_801DEC40;
extern volatile int cdld_last_sector;
extern int cdld_dest;
extern unsigned char cdld_filter_file;
extern volatile unsigned char cdld_filter_channel;
extern volatile unsigned short cdvol_level;
extern unsigned short cdvol_start_level;
extern int D_801DEC58;
extern int D_801DEC64;
extern volatile int D_801DEC6C;
extern int D_801DEC70;
extern int D_801DEC74;
extern int D_801DEC78;
extern int D_801DEC7C;
extern int D_801DEC80;
extern volatile int D_801DEC84;

/* Written as words, and read as a signed halfword — the low half — only by
   func_801CF7FC. Declared by the storage width; that reader will need a union,
   as D_801DCFD0 did, when it is converted. */
extern int D_801DEC00;
extern int D_801DEC08;
extern int D_801DEC60;

#endif /* VARIABLES_H */
