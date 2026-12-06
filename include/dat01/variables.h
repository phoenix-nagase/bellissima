#ifndef DAT01_VARIABLES_H
#define DAT01_VARIABLES_H

/* Globals of the dat01 program (ACE2.DAT entry 1), by address. See docs/disc.md
   for how they are declared. */

#include "structs.h"

extern unsigned int *D_80016800;
extern char fmt_mdec_timeout_dma[];
extern char fmt_mdec_timeout_status[];
extern char fmt_mdec_timeout[];
extern int cd_com_setloc_tbl[];
extern int CD_cbsync;
extern int CD_cbready;
extern int CD_debug;
extern WordByte CD_status;
extern int CD_status1;
extern int CD_nopen;
extern unsigned char CD_pos;
extern unsigned char CD_mode;
extern unsigned char CD_com;
extern char *CD_comstr[];
extern char *CD_intstr[];
extern int cd_com_complete_tbl[];
extern int cd_com_ack_status_tbl[];
extern volatile unsigned char *cd_reg0;
extern volatile unsigned char *cd_reg1;
extern volatile unsigned char *cd_reg2;
extern volatile unsigned char *cd_reg3;
extern volatile unsigned char cd_intr_status[];
extern unsigned short D_801822D6[];
extern volatile unsigned short *_spu_RXX;
volatile unsigned char cdld_filter_channel;
extern volatile int mov_vblanks;
extern volatile int mov_vblank_limit; /* re-read right after each store in main */
extern volatile int mov_stall_from;
extern DecEnv mov_dec;
extern char mov_ring[];
extern int mov_vlcbuf0[];
extern int mov_vlcbuf1[];
extern int mov_imgbuf0[];
extern int mov_imgbuf1[];
extern CdldRequest cdld_request;
extern CdldRequest cdq_list[];
extern u16 pad_buttons_prev[];
extern u16 pad_recv_buf[];
extern u16 pad_recv_buf2[];
extern u8 pad_send_buf[];
extern u8 pad_send_buf2[]; /* ALIAS: pad_send_buf's second 25-byte buffer under its own name */
extern int D_801E90A8;
extern int D_801E90AC;
extern int D_801E90B0;
extern int D_801E90B4;
extern int D_801E90B8;
extern unsigned long D_801E90C0[];
extern unsigned long D_801E90E4[];
extern unsigned char D_801E9104[];
extern char D_801E9208[];
extern char D_801E9210[];
extern char D_801E9218[];
extern CdAlarm D_801E9220;
extern CdlFILE D_801E9230[];
extern unsigned char D_801E9238[];
extern int D_801E980C[];
extern int D_801E9830[];
extern int D_801E9834[];
extern int D_801E9838[];
extern char D_801E983C[];
extern unsigned char D_801EAE30[];
extern unsigned char D_801EAEBC[];
extern unsigned char D_801EB630[];
extern int D_801EB634;
extern volatile unsigned short *D_801EB638;
extern int D_801EB640;
extern short D_801EB644;
extern int D_801EB648;
extern unsigned short pad_buttons_new[];
extern int D_801EB660;
extern int D_801EB664;
extern int D_801EB668;
extern int StCdIntrFlag;
extern unsigned short pad_buttons[];
extern int mov_screen_x;
extern int mov_screen_y;
extern unsigned short D_801EB688[];
extern int D_801EB69C;
extern int D_801EB6A0;
extern u16 pad_analog[][4];
extern int D_801EB6E8;
extern unsigned int mov_end_frame;
extern int D_801EB6F0;
extern volatile int mov_end;
extern int D_801EB6F8;
extern int mov_frame_no;
extern u8 pad_ids[];
extern unsigned char *sys_exec;
extern u8 pad_multitap;
extern volatile GpuQueue D_801EB710[];
extern volatile int D_801ECF10;
extern int D_801ECF14;
extern int D_801ECF1C;
extern int D_801ECF20;
extern int D_801ECF24;
extern int D_801ECF28;
extern int D_801ECF2C;
extern int D_801ECF30;
extern int D_801ECF34;
extern char D_7FFFFF[];
extern struct S24 { int w[6]; };

#endif /* DAT01_VARIABLES_H */
