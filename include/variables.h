#ifndef VARIABLES_H
#define VARIABLES_H

#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"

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
/* Memory-card event handles, opened at startup: four for the software card
   driver's results (done, error, timeout, new card), then four for the
   hardware's, in the same order. The wait routines test them in turn. */
extern int D_801F7D00;
/* libgpu draw queue: 64 entries of {func, param, cbdata, copied packet}. */
extern volatile GpuQueue D_801F7FF0[];

#endif /* VARIABLES_H */
