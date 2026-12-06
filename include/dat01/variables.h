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
extern unsigned char D_801EB630[];
unsigned short pad_buttons_new[8];
int StCdIntrFlag;
unsigned short pad_buttons[8];
extern int D_801ECF30;
extern int D_801ECF34;

#endif /* DAT01_VARIABLES_H */
