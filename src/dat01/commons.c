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
   definition here says so by its type: char, short and int for 1, 2 and 4
   bytes, a char array (which cc1 puts on a multiple of 4) otherwise, with
   ALIGN8 when it is longer than 4. A size marked "to the next name" is the
   distance to the next name code uses (the declarations give none); a
   common "named by no code" fills a hole that the alignment does not
   explain (the linker allocated every common an object declared, used or
   not).

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

/* FAKE(link): the commons placed as the original linker placed them */
#define SBSS __attribute__((section(".sbss")))
#define BSS __attribute__((section(".bss")))
#define ALIGN8 __attribute__((aligned(8)))

/* .sbss, from 0x80182AF0. */
int filetab_count SBSS;
int filetab_entries SBSS;

/* .bss, from 0x801EB630. */
int D_801EB630 BSS; /* size: to the next name */
int D_801EB634 BSS;
int D_801EB638 BSS;
int D_801EB63C BSS; /* named by no code */
int D_801EB640 BSS;
short D_801EB644 BSS;
int D_801EB648 BSS;
char pad_buttons_new[0x10] BSS ALIGN8;
int D_801EB660 BSS;
int D_801EB664 BSS;
int D_801EB668 BSS;
int StCdIntrFlag BSS;
char pad_buttons[0x10] BSS ALIGN8;
int mov_screen_x BSS;
int mov_screen_y BSS;
char D_801EB688[0x14] BSS ALIGN8; /* size: to the next name */
int D_801EB69C BSS;
int D_801EB6A0 BSS;
char pad_analog[0x40] BSS ALIGN8;
int D_801EB6E8 BSS;
int mov_end_frame BSS;
int D_801EB6F0 BSS;
int mov_end BSS;
int D_801EB6F8 BSS;
int mov_frame_no BSS;
char pad_ids[8] BSS ALIGN8;
int sys_exec BSS;
char pad_multitap BSS;
char D_801EB710[0x1800] BSS ALIGN8; /* size: to the next name */
int D_801ECF10 BSS;
int D_801ECF14 BSS;
int D_801ECF18 BSS; /* named by no code */
int D_801ECF1C BSS;
int D_801ECF20 BSS;
int D_801ECF24 BSS;
int D_801ECF28 BSS;
int D_801ECF2C BSS;
int D_801ECF30 BSS;
int D_801ECF34 BSS;
