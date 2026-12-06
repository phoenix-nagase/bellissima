#ifndef VARIABLES_H
#define VARIABLES_H

#include "structs.h"
#include <psyq/kernel.h>
#include <psyq/libgpu.h>
#include <psyq/libcd.h>

/* The boot module's globals that more than one file reads. Each object is
   defined in the C file that owns it (the commons in commons.c); a type here
   is the width of the accesses seen. */

extern int CD_cbsync;
extern int CD_cbready;
extern int CD_debug;
/* The word read a byte at a time; WordByte is in structs.h. */
extern WordByte CD_status;
extern unsigned char CD_mode;
extern unsigned char CD_com;
extern unsigned char CD_pos;
extern int CD_nopen;

#endif /* VARIABLES_H */
