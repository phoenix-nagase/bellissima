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





extern u32 *D_801E14F8;

extern unsigned char CD_pos;

extern unsigned char D_801E13F4[];




extern int D_801E3938;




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
extern int D_801DF51C[];
extern int D_801E13A8;
/* libgpu's packet for _clr, and its drawing-area tail. */
extern unsigned long D_801E13B0[];
extern unsigned long D_801E13D4[];
extern int D_801E14FC;
extern int D_801E1500;
extern int D_801E1504;
extern int D_801E1508;
/* libcd's timeout alarm (BIOS.OBJ). */
extern CdAlarm D_801E1528;
/* libcd's cached directory (ISO9660.OBJ): a CdlFILE per entry. */
extern CdlFILE D_801E1538[];
extern unsigned char D_801E1540[];
extern int D_801E1B14[];
extern int D_801E1B38[];
extern int D_801E1B3C[];
extern int D_801E1B40[];
extern int D_801E3948;
extern int D_801E394C;
/* Two TIM packs: a count, then offsets to each image. */
/* Memory-card event handles, opened at startup: four for the software card
   driver's results (done, error, timeout, new card), then four for the
   hardware's, in the same order. The wait routines test them in turn. */
extern int D_801F7D00;
/* Directory of the card last listed, as the BIOS fills it in. */
/* The loader's executable records, three EXECs in a row: the two read at
   startup, and the one the exit path builds from the second before handing it
   to the BIOS. It is moved to point at that one on exit. */
/* libgpu draw queue: 64 entries of {func, param, cbdata, copied packet}. */
extern volatile GpuQueue D_801F7FF0[];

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






#endif /* VARIABLES_H */
