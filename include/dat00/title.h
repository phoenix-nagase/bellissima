#ifndef DAT00_TITLE_H
#define DAT00_TITLE_H

/* The title screens. */

#include "structs.h"

// name?: menu_x? (set to 0x50, or 0x10 by opt_menu_update, by the title and options screens; nothing reads it)
short D_800B8178;
// name?: menu_w? (set to 0x140 or 0x160 by the title and options screens beside D_800B8178; nothing reads it)
short D_800B8180;
unsigned char **title_story_models;
int ** volatile title_shapes;
char title_screen_new;
char title_wipe;
char title_cursor;
RECT title_wipe_rect;
char title_screen;
extern POLY_FT4 *title_label_prims[];
int title_idle_timer;
char title_wipe_count;
extern char title_wipe_area[];

#endif /* DAT00_TITLE_H */
