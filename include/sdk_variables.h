#ifndef SDK_VARIABLES_H
#define SDK_VARIABLES_H

/* The SDK libraries' own globals that more than one of their objects reads,
   in every program that links those objects. Each is defined in the unit
   that holds it (or, for a common, in the program's commons.c); only the
   library units that read them include this, and commons.c does not: a
   declaration seen before a definition there changes the order cc1 emits
   the definitions in. */

#include "structs.h"

/* libcd's state (BIOS.OBJ and SYS.OBJ; CdSearchFile reads CD_debug and
   CD_nopen). CD_status is written as a word and read a byte at a time. */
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

/* libcd's streaming ring buffer (dat01: CdRead2's stream and StSetRing). */
extern intptr_t st_ring_addr;
extern int st_ring_size;

/* libspu's register base and key state. */
extern int _spu_keystat;
extern volatile unsigned short *_spu_RXX;

#endif /* SDK_VARIABLES_H */
