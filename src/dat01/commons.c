/* dat01's commons, defined in the order and at the alignment the
   original linker gave them. No source file of the game's was like this one.

   A common is a variable declared without `static`, `extern` or an
   initialiser (`int x;`); the units and the program's variables.h declare
   them so, with their types. The original linker allocated them after every
   object's own cleared data: the small ones (reached through $gp) at the
   end of .sbss, the others at the end of .bss, in an order of its own that
   GNU ld does not repeat. Each is defined here instead, by name and size,
   and the declarations elsewhere resolve to these definitions. In .bss an
   object of 8 bytes or more starts on a multiple of 8.

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */

/* FAKE(link): the commons placed as the original linker placed them */
#define SMALL_COMMON(name, size) char name[size] __attribute__((section(".sbss")))
#define COMMON(name, size) \
    char name[size] __attribute__((section(".bss"), aligned((size) >= 8 ? 8 : 4)))

/* .sbss, from 0x80182AF0. */
SMALL_COMMON(filetab_count, 4);
SMALL_COMMON(filetab_entries, 4);

/* .bss, from 0x801EB630. */
COMMON(D_801EB630, 4); /* size: to the next name */
COMMON(D_801EB634, 4);
COMMON(D_801EB638, 4);
COMMON(D_801EB63C, 4); /* named by no code */
COMMON(D_801EB640, 4);
COMMON(D_801EB644, 2);
COMMON(D_801EB648, 4);
COMMON(pad_buttons_new, 0x10);
COMMON(D_801EB660, 4);
COMMON(D_801EB664, 4);
COMMON(D_801EB668, 4);
COMMON(StCdIntrFlag, 4);
COMMON(pad_buttons, 0x10);
COMMON(mov_screen_x, 4);
COMMON(mov_screen_y, 4);
COMMON(D_801EB688, 0x14); /* size: to the next name */
COMMON(D_801EB69C, 4);
COMMON(D_801EB6A0, 4);
COMMON(pad_analog, 0x40);
COMMON(D_801EB6E8, 4);
COMMON(mov_end_frame, 4);
COMMON(D_801EB6F0, 4);
COMMON(mov_end, 4);
COMMON(D_801EB6F8, 4);
COMMON(mov_frame_no, 4);
COMMON(pad_ids, 8);
COMMON(sys_exec, 4);
COMMON(pad_multitap, 1);
COMMON(D_801EB710, 0x1800); /* size: to the next name */
COMMON(D_801ECF10, 4);
COMMON(D_801ECF14, 4);
COMMON(D_801ECF18, 4); /* named by no code */
COMMON(D_801ECF1C, 4);
COMMON(D_801ECF20, 4);
COMMON(D_801ECF24, 4);
COMMON(D_801ECF28, 4);
COMMON(D_801ECF2C, 4);
COMMON(D_801ECF30, 4);
COMMON(D_801ECF34, 4);
