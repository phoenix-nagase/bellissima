/* dat01's commons, defined in the order and at the alignment the original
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
   declare as a record is its struct, one that keeps an address as an
   integer intptr_t, so that a host with wider pointers gives each its
   room; the others are char, short and int for 1, 2 and 4 bytes and a
   char array (which cc1 puts on a multiple of 4) otherwise.
   ALIGN8 marks each one longer than 4. A size marked "to the next name" is the
   distance to the next name code uses (the declarations give none); a
   common "named by no code" fills a hole that the alignment does not
   explain (the linker allocated every common an object declared, used or
   not).

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

#include "common.h"
#include "sdk_internal.h"

/* FAKE(link): the commons placed as the original linker placed them */
#define SBSS __attribute__((section(".sbss")))
#define BSS __attribute__((section(".bss")))
#define ALIGN8 __attribute__((aligned(8)))

/* .sbss, from 0x80182AF0. */
void *filetab_count SBSS;
void *filetab_entries SBSS;

/* .bss, from 0x801EB630. */
int st_back_loc BSS; /* size: to the next name */
int st_back_frame BSS;
void *st_sector_hdr BSS;
int D_801EB63C BSS; /* named by no code */
int st_frame_no BSS;
short st_sector_no BSS;
int st_mode BSS;
char pad_buttons_new[0x10] BSS ALIGN8;
int st_no_loc BSS;
int st_func1 BSS;
int st_func2 BSS;
int StCdIntrFlag BSS;
char pad_buttons[0x10] BSS ALIGN8;
int mov_screen_x BSS;
int mov_screen_y BSS;
char _spu_RQ[0x14] BSS ALIGN8; /* size: to the next name */
int st_channel_next BSS;
int st_start_frame BSS;
char pad_analog[0x40] BSS ALIGN8;
int st_channel BSS;
int mov_end_frame BSS;
int st_frame_done BSS;
int mov_end BSS;
int st_mem_sector BSS;
int mov_frame_no BSS;
char pad_ids[8] BSS ALIGN8;
void *sys_exec BSS;
char pad_multitap BSS;
GpuQueue gpu_queue[64] BSS ALIGN8;
int st_ring_idx_put BSS;
int st_ring_idx_frame BSS;
int D_801ECF18 BSS; /* named by no code */
int st_ring_idx_get BSS;
intptr_t st_mem_src BSS;
int st_end_frame BSS;
int st_mask BSS;
intptr_t st_sector_data BSS;
intptr_t st_ring_addr BSS;
int st_ring_size BSS;
