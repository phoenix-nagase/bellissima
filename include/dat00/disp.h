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

/* The screen's left and right edges for the flight's clip masks (a vertex
   projected left of DISP_CLIP_LEFT or at DISP_CLIP_RIGHT and past is off
   the screen): the console's 0 and 320. A port that draws a wider view
   defines them before this header (docs/port.md). */
#ifndef DISP_CLIP_LEFT
#define DISP_CLIP_LEFT 0
#endif
#ifndef DISP_CLIP_RIGHT
#define DISP_CLIP_RIGHT 0x140
#endif

#endif /* DAT00_DISP_H */
