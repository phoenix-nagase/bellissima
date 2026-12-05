#ifndef VARIABLES_H
#define VARIABLES_H

#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"

/* Module globals, declared as they are needed. The data itself still lives in
   the split data sections; these only let C reach it. Names and types are
   derived from how the code touches each one, so a type here means "the width
   of the accesses seen so far", not a recovered declaration. */

extern int CD_cbsync;
extern int CD_cbready;
extern int CD_debug;
/* The word read a byte at a time; WordByte is in structs.h. */
extern WordByte CD_status;
extern unsigned char CD_mode;
extern unsigned char CD_com;


extern volatile int sys_load_done;



extern u32 *D_801E14F8;

extern unsigned char CD_pos;

extern unsigned char D_801E13F4[];




extern int D_801E3938;


extern void *disp_ot;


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
extern unsigned short str_dot;
extern short str_dotdot;
extern signed char D_801CB49A;
extern int CD_nopen;
/* The resumable LZSS decoder's state between calls; see lzss_decode_step. */
extern u32 lzss_st_budget;      /* bytes to produce per call */
extern u32 lzss_st_state;      /* 0 flag byte next, 1 an item, 2 copying */
extern u8 *lzss_st_in;      /* input */
extern u8 *lzss_st_out;      /* output */
extern int lzss_st_shift;      /* distance bits */
extern int lzss_st_mask;      /* distance mask */
extern int lzss_st_maxlen;      /* longest copy */
extern u8 *lzss_st_from;      /* copy source */
extern int lzss_st_len;      /* copy length */
extern int lzss_st_copied;      /* bytes copied so far */
extern unsigned char lzss_st_flags;    /* flag byte */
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
/* libcd's timeout alarm (BIOS.OBJ). */
extern CdAlarm D_801E1528;
/* libcd's cached directory (ISO9660.OBJ): a CdlFILE per entry. */
extern CdlFILE D_801E1538[];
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
extern volatile int boot_spu_data;
/* Two TIM packs: a count, then offsets to each image. */
extern u32 *volatile boot_tim_pack0;
extern u32 *volatile boot_tim_pack1;
extern u32 *boot_hdr_cursor;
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
extern int card_ev_sw_ioe;
extern int card_ev_sw_error;
extern int card_ev_sw_timeout;
extern int card_ev_sw_new;
extern int D_801F7D00;
extern int save_status;
extern int card_ev_hw_ioe;
extern int card_ev_hw_error;
extern int card_ev_hw_timeout;
extern int card_ev_hw_new;
/* Directory of the card last listed, as the BIOS fills it in. */
extern DIRENTRY card_dir[];
extern unsigned char D_801F7FCC[];
extern unsigned char D_801F7FCD[];
extern unsigned char D_801F7FCE[];
/* The loader's executable records, three EXECs in a row: the two read at
   startup, and the one the exit path builds from the second before handing it
   to the BIOS. It is moved to point at that one on exit. */
extern EXEC *sys_exec;
/* libgpu draw queue: 64 entries of {func, param, cbdata, copied packet}. */
extern volatile GpuQueue D_801F7FF0[];
extern int D_801F7FF4[];
extern int D_801F7FF8[];
extern int disp_frames;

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





/* The byte after cdld_filter_file (cd_loader), reached by its own name. */
volatile unsigned char cdld_filter_channel;

/* cd_loader's request record; cd_queue's data points into it. */
extern CdldRequest cdld_request;

#endif /* VARIABLES_H */
