/* The boot module's commons, defined in the order and at the alignment the original
   linker gave them. No source file of the game's was like this one.

   A common is a variable declared without `static`, `extern` or an
   initialiser (`int x;`); the units and the program's variables.h declare
   them so, with their types. The original linker allocated them after every
   object's own cleared data: the small ones (reached through $gp) at the
   end of .sbss, the others at the end of .bss, in an order of its own that
   GNU ld does not repeat. Each is defined here instead, by name and size,
   and the declarations elsewhere resolve to these definitions. That linker
   put each on its size rounded up to a power of two, at most 8, and a
   definition here says so by its type and ALIGN8: a common the units
   declare as a pointer is void * (an array of them void *[n]), one they
   declare as a record is its struct, so that a host with wider pointers
   gives each its room; the others are char, short and int for 1, 2 and 4
   bytes and a char array (which cc1 puts on a multiple of 4) otherwise.
   ALIGN8 marks each one longer than 4. A size marked "to the next name" is the
   distance to the next name code uses (the declarations give none); a
   common "named by no code" fills a hole that the alignment does not
   explain (the linker allocated every common an object declared, used or
   not).

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

#include "common.h"
#include "psyq/kernel.h"
#include "structs.h"
#include "sdk_internal.h"

/* FAKE(link): the commons placed as the original linker placed them */
#define SBSS __attribute__((section(".sbss")))
#define BSS __attribute__((section(".bss")))
#define ALIGN8 __attribute__((aligned(8)))

/* .sbss, from 0x801DECC8. */
void *filetab_count SBSS;
void *filetab_entries SBSS;

/* .bss, from 0x801E3950. */
char boot_image_buf[0x14000] BSS ALIGN8;
DR_MODE boot_black_mode[2] BSS ALIGN8;
intptr_t boot_spu_data BSS;
void *boot_tim_pack0 BSS;
void *boot_tim_pack1 BSS;
void *boot_hdr_cursor BSS;
struct DIRENTRY card_dir[15] BSS ALIGN8;
GpuBuffer disp_env[2] BSS ALIGN8;
char _spu_RQ[0x18] BSS ALIGN8; /* size: to the next name */
char disp_ots[0x20] BSS ALIGN8;
void *disp_cur BSS;
int card_ev_sw_ioe BSS;
int card_ev_sw_error BSS;
int card_ev_sw_timeout BSS;
int card_ev_sw_new BSS;
int disp_buf BSS;
int PadIdentifier BSS;
void *disp_ot BSS;
int save_status BSS;
int card_ev_hw_ioe BSS;
int card_ev_hw_error BSS;
int card_ev_hw_timeout BSS;
int card_ev_hw_new BSS;
Title boot_prims[2] BSS ALIGN8;
TILE boot_black_tile[2] BSS ALIGN8;
void *sys_exec BSS;
GpuQueue gpu_queue[64] BSS ALIGN8;
int disp_frames BSS;
