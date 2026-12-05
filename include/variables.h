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
extern int cd_read_callback;
extern int init_pad_flag;
extern int video_mode;

/* A table of function pointers reached through a global pointer. Six thin
   wrappers each expose one entry; nothing yet says what the entries do, so the
   table is indexed rather than given invented field names. */
extern void (**intr_callbacks_ptr)(void);

extern volatile int sys_load_done;

extern int cd_test_parmnum;

extern unsigned short D_801DD32A;

extern u32 *D_801E14F8;

extern unsigned char CD_pos;

extern unsigned char D_801E13F4[];

/* Reached as volatile: stores through these must not be moved into a branch
   delay slot, which is how the retail code behaves. */
extern volatile unsigned short *intr_i_mask_reg;

extern volatile unsigned int *_spu_delay;

extern volatile int _spu_transferCallback;

extern int D_801E3938;

extern int intr_vsync_callbacks[];

extern void *disp_ot;

extern int CD_status1;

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
extern int cd_com_complete_tbl[];
extern int cd_com_ready_reset_tbl[];
extern int cd_com_ack_status_tbl[];
extern int cd_com_parm_num_tbl[];
/* The CD-ROM library's three status bytes, one array: the interrupt handler
   stores to [0] through its address and to [1] and [2] directly, and reads
   back what it has just stored. */
extern volatile unsigned char cd_intr_status[3];
extern int cd_cached_dir;
extern int cd_search_nopen;
/* libcd's CdRead state (CDREAD.OBJ). */
extern CdReadState cd_read_state;
extern int vsync_last_hcount;
extern int vsync_last_vcount;
extern unsigned short D_801DD35A;
extern int intr_env_saved_dpcr;
extern int intr_stuck_count;
extern volatile int Vcount;
extern volatile int *intr_dma_madr_regs;              /* 0x1F801080  DMA channel registers */
extern int _spu_EVdma;
extern int _spu_keystat;
extern int _spu_trans_mode;
extern int _spu_rev_flag;
extern int _spu_rev_reserve_wa;
extern int _spu_rev_offsetaddr;
extern int _spu_rev_attr_mode;
extern unsigned short _spu_rev_attr_depth_left;
extern unsigned short D_801DE44A;
extern int _spu_rev_attr_delay;
extern int _spu_rev_attr_feedback;
extern int _spu_RQvoice;
extern int _spu_RQmask;
extern int _spu_env;
extern int _spu_isCalled;
extern unsigned short _spu_tsa;
extern int _spu_transMode;
extern int _spu_addrMode;
extern int _spu_mem_mode;
extern int _spu_mem_mode_plus;
extern int _spu_mem_mode_unit;
extern int _spu_mem_mode_unitM;
extern int _spu_inTransfer;
extern volatile int _spu_IRQCallback;
extern int _spu_dma_mode;
extern int _spu_transfer_startaddr;
extern volatile int _spu_transfer_time;
extern int _spu_AllocBlockNum;
extern int _spu_AllocLastNum;
extern int _spu_memList;
extern int _spu_rev_startaddr;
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

/* CD-ROM library (its data block opens with the bios.c stamp at 0x801DD2B4). */
extern volatile unsigned char *cd_reg0;   /* 0x1F801800  CD-ROM index/status */
extern volatile unsigned char *cd_reg1;   /* 0x1F801801  CD-ROM register 1 */
extern volatile unsigned char *cd_reg2;   /* 0x1F801802  CD-ROM register 2 */
extern volatile unsigned char *cd_reg3;   /* 0x1F801803  CD-ROM register 3 */
extern volatile unsigned int *cd_com_delay_reg;    /* 0x1F801020  common delay */
extern volatile unsigned short *cd_spu_regs;  /* 0x1F801C00  SPU register base */
extern volatile unsigned int *cd_rom_delay_reg;    /* 0x1F801018  CD-ROM delay */
extern volatile unsigned int *cd_dpcr_reg;    /* 0x1F8010F0  DMA control */
extern volatile unsigned int *cd_dma3_madr_reg;    /* 0x1F8010B0  DMA 3 (CD-ROM) address */
extern volatile unsigned int *cd_dma3_bcr_reg;    /* 0x1F8010B4  DMA 3 block control */
extern volatile unsigned int *cd_dma3_chcr_reg;    /* 0x1F8010B8  DMA 3 channel control */

extern volatile unsigned short *pad_patch_port_regs;  /* 0x1F801040  controller/serial port base */
extern volatile unsigned int *pad_patch_intr_regs;    /* 0x1F801070  interrupt status, mask after */
extern volatile int *vsync_gpu_stat_reg;             /* 0x1F801814  GPU status/control (GP1) */
extern volatile int *vsync_hcount_reg;             /* 0x1F801110  timer 1 counter */

/* Interrupt module (its data block opens with the intr.c stamp at 0x801DE390). */
extern volatile unsigned short *intr_i_stat_reg;  /* 0x1F801070  interrupt status */
extern volatile unsigned int *intr_dpcr_reg;    /* 0x1F8010F0  DMA control */
extern volatile unsigned int *intr_vsync_rcnt_mode_reg;    /* 0x1F801114  timer 1 mode */
extern volatile unsigned int *intr_dicr_reg;    /* 0x1F8010F4  DMA interrupt */

/* Sound. */
extern volatile unsigned short *_spu_RXX;  /* 0x1F801C00  SPU register base */
extern volatile unsigned int *_spu_madr;    /* 0x1F8010C0  DMA 4 (SPU) address */
extern volatile unsigned int *_spu_bcr;    /* 0x1F8010C4  DMA 4 block control */
extern volatile unsigned int *_spu_chcr;    /* 0x1F8010C8  DMA 4 channel control */
extern volatile unsigned int *_spu_sys_pcr;    /* 0x1F8010F0  DMA control */

/* The byte after cdld_filter_file (cd_loader), reached by its own name. */
volatile unsigned char cdld_filter_channel;

/* cd_loader's request record; cd_queue's data points into it. */
extern CdldRequest cdld_request;

#endif /* VARIABLES_H */
