/* The boot module's commons, defined in the order and at the alignment the
   original linker gave them. No source file of the game's was like this one.

   A common is a variable declared without `static`, `extern` or an
   initialiser (`int x;`); the units and include/variables.h declare them so,
   with their types. The original linker allocated them after every object's
   own cleared data: the small ones (reached through $gp) at the end of
   .sbss, the others at the end of .bss, in an order of its own that GNU ld
   does not repeat. Each is defined here instead, by name and size, and the
   declarations elsewhere resolve to these definitions. In .bss an object of
   8 bytes or more starts on a multiple of 8.

   Built with -fno-common (Makefile), without which cc1 ignores a section
   attribute on a variable that has no initialiser. */
#include "common.h"

/* FAKE(link): the commons placed as the original linker placed them */
#define SMALL_COMMON(name, size) char name[size] __attribute__((section(".sbss")))
#define COMMON(name, size) \
    char name[size] __attribute__((section(".bss"), aligned((size) >= 8 ? 8 : 4)))

/* .sbss, from 0x801DECC8. */
SMALL_COMMON(filetab_count, 4);
SMALL_COMMON(filetab_entries, 4);

/* .bss, from 0x801E3950. */
COMMON(boot_image_buf, 0x14000);
COMMON(boot_black_mode, 0x18);
COMMON(boot_spu_data, 4);
COMMON(boot_tim_pack0, 4);
COMMON(boot_tim_pack1, 4);
COMMON(boot_hdr_cursor, 4);
COMMON(card_dir, 0x258);
COMMON(disp_env, 0xE0);
COMMON(D_801F7CB0, 0x18);
COMMON(disp_ots, 0x20);
COMMON(disp_cur, 4);
COMMON(card_ev_sw_ioe, 4);
COMMON(card_ev_sw_error, 4);
COMMON(card_ev_sw_timeout, 4);
COMMON(card_ev_sw_new, 4);
COMMON(disp_buf, 4);
COMMON(D_801F7D00, 4);
COMMON(disp_ot, 4);
COMMON(save_status, 4);
COMMON(card_ev_hw_ioe, 4);
COMMON(card_ev_hw_error, 4);
COMMON(card_ev_hw_timeout, 4);
COMMON(card_ev_hw_new, 4);
COMMON(boot_prims, 0x2A8);
COMMON(boot_black_tile, 0x20);
COMMON(sys_exec, 4);
COMMON(D_801F7FF0, 0x1800);
COMMON(disp_frames, 4);
