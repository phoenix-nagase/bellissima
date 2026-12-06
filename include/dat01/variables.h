#ifndef DAT01_VARIABLES_H
#define DAT01_VARIABLES_H

/* Globals of the dat01 program (ACE2.DAT entry 1), by address. See docs/disc.md
   for how they are declared. */

#include "structs.h"

extern unsigned int *D_80016800;
extern int CD_cbsync;
extern int CD_cbready;
extern int CD_debug;
extern WordByte CD_status;
extern int CD_nopen;
extern unsigned char CD_pos;
extern unsigned char CD_mode;
extern unsigned char CD_com;
extern char *CD_comstr[];
extern char *CD_intstr[];
extern unsigned short D_801822D6[];
extern volatile unsigned short *_spu_RXX;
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
unsigned short pad_buttons_new[8];
extern int D_801EB660;
extern int D_801EB664;
extern int D_801EB668;
int StCdIntrFlag;
unsigned short pad_buttons[8];
extern unsigned short D_801EB688[];
extern int StCdIntrFlag;
extern unsigned short pad_buttons[];
extern int mov_screen_x;
extern int mov_screen_y;
extern volatile unsigned short D_801EB688[];
extern int D_801EB69C;
extern int D_801EB6A0;
extern int D_801EB6E8;
extern int D_801EB6F0;
extern int D_801EB6F8;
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
