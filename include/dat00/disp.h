#ifndef DAT00_DISP_H
#define DAT00_DISP_H

/* The display slots, the buffer being drawn and the display offset. */

#include "structs.h"

int disp_buf;
int disp_interlace;
int disp_ofs_on;
DispSlot *disp_slots;
char *disp_cur_slot; /* the disp_slots entry being drawn into; its ordering tables are at 0x178 */
int disp_h;
int disp_w;
int disp_ofs_x;
int disp_ofs_y;
extern char disp_ofs_env[];

#endif /* DAT00_DISP_H */
