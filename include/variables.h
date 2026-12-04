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

extern unsigned char gpu_env_type;
extern unsigned char D_801DCE0A;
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

/* Calls made on the current stream; zero starts a new one. */
extern short lzss_stream_calls;

extern int cd_test_parmnum;

extern unsigned short D_801DD32A;

extern u32 *D_801E14F8;

extern unsigned char CD_pos;

extern unsigned char D_801E13F4[];

extern volatile unsigned int *gpu_gp1_reg;

/* Reached as volatile: stores through these must not be moved into a branch
   delay slot, which is how the retail code behaves. */
extern volatile unsigned short *intr_i_mask_reg;

extern volatile unsigned int *_spu_delay;

extern volatile int _spu_transferCallback;

extern int D_801E3938;

extern int intr_vsync_callbacks[];

extern unsigned char D_801DCD19[];

extern void *disp_ot;

extern volatile unsigned int *gpu_gp0_reg;

extern int gpu_alarm_vsync;

extern int gpu_alarm_count;

extern volatile unsigned int *gpu_dma_madr_reg;

extern volatile unsigned int *gpu_dma_bcr_reg;

extern volatile unsigned int *gpu_dma_chcr_reg;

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
/* Set when the boot sequence has finished; written by the main state machine. */
extern int boot_done;
/* The main state machine's state. */
extern int boot_state;
/* Compressed title images, one per screen; see lzss_decode. */
extern u8 *boot_images[];
extern int boot_logo_t;
extern int boot_screen2_t;
extern int boot_screen2_phase;
extern int boot_full_t;
extern int boot_black_t;
extern u32 *boot_data_file;
extern volatile int boot_load_state;
extern int boot_loading;
extern unsigned char disp_clear_r;
extern unsigned char disp_clear_g;
extern unsigned char disp_clear_b;
extern unsigned char D_801DCE09;
extern unsigned char D_801DCE0B;
extern short gpu_env_w;
extern short D_801DCE0E;
extern volatile int gpu_env_drawsync_pending;              /* draw-sync callback pending */
extern int gpu_env_drawsync_cb;
extern volatile DISPENV gpu_env_dispenv;           /* current display environment */
extern int gpu_fb_w_tbl[];
extern int gpu_fb_h_tbl[];
extern int gpu_move_packet_args[];                    /* last three words of MoveImage's packet */
extern volatile int gpu_last_func[];
extern volatile int gpu_last_param;
extern volatile int gpu_last_cbdata;
extern volatile int _qin;
extern volatile int _qout;
extern int gpu_addque_intr_mask;
extern int gpu_exeque_intr_mask;
extern int gpu_reset_intr_mask;
extern int D_801DCF28;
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
extern unsigned short D_801DD358;
extern unsigned short D_801DD35A;
extern int intr_env_saved_dpcr;
extern int intr_stuck_count;
extern volatile int Vcount;
extern volatile int *intr_dma_madr_regs;              /* 0x1F801080  DMA channel registers */
extern int D_801DE418;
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
extern int D_801DEC18;
extern int D_801DEC88;
extern int D_801DEC98;
extern int D_801DECA8;
extern int D_801DECB8;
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

/* Graphics library (its data block opens with the sys.c stamp at 0x801DCDC0). */
extern GpuDriver gpu_driver_tbl;
extern GpuDriver *gpu_driver_ptr;                /* -> gpu_driver_tbl */
extern int (*GPU_printf)();                  /* print hook, -> printf at 0x801D0F60 */
extern volatile unsigned int *gpu_otc_madr_reg;    /* 0x1F8010E0  DMA 6 (ordering table) address */
extern volatile unsigned int *gpu_otc_bcr_reg;    /* 0x1F8010E4  DMA 6 block control */
extern volatile unsigned int *gpu_otc_chcr_reg;    /* 0x1F8010E8  DMA 6 channel control */
extern volatile unsigned int *gpu_dma_dpcr_reg;    /* 0x1F8010F0  DMA control */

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

/* Points at 0x80010000, the start of overlay RAM; the resident code reaches
   overlay data through it at offsets such as 0x8AC and 0xE30. */
extern unsigned char *sys_data;

/* Added once splat was given the $gp value and could name the variables in
   small data; typed the same way as the block above.

   Sixteen of them are volatile: the CD-ROM loader's state, private to the $gp
   unit, which its interrupt-driven callbacks update. Which ones was settled by
   tools/volsearch.py rather than guessed — six functions in the unit match with
   exactly this set, and making the neighbouring cdq_end_action, cdq_fade_target and
   cdq_load_callback volatile too breaks one of them. The evidence in the output is no
   reuse of a loaded value, no forwarding of a stored one, and no folding of an
   unsigned halfword load into a signed one. */
volatile unsigned short cdvol_mono;
volatile int cdq_flags;
volatile int cdq_state;
int cdq_end_action;
unsigned cdq_exec_stage;
int cdq_sector_buf;
volatile int cdld_mode;
volatile int cdld_stage;
volatile int cdld_error;
volatile int cdld_remaining;
int cdld_start_sector;
volatile int cdld_frames;
volatile int cdld_ready_count;
volatile int cdld_ready_result0;
volatile int cdld_ready_result1;
volatile int cdld_read_state;
volatile int cdld_last_sector;
int cdld_dest;
unsigned char cdld_filter_file;
volatile unsigned char cdld_filter_channel;
volatile unsigned short cdvol_level;
unsigned short cdvol_start_level;
int cdq_count;
int cdq_next_end_action;
volatile int cdq_stream_index;
int cdq_area_base;
int cdq_area_top;
int cdq_area_limit;
int cdq_area_bottom;
int cdq_load_callback;
volatile int cdq_load_index;

/* Written as words, and read as a signed halfword — the low half — only by
   cdq_update. Declared by the storage width; that reader will need a union,
   as CD_status did, when it is converted. */
int cdq_start_level;
int cdq_fade_step;
int cdq_fade_target;

#endif /* VARIABLES_H */
