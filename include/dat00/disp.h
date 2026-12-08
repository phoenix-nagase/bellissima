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

/* The view the flight's world is chosen for, which a port that draws a
   wider view defines before this header as it does the clip edges
   (docs/port.md). MAP_VIEW_X, MAP_VIEW_Y and MAP_VIEW_Z: the direction of
   the view's corner (its x and y negated for the others), where the
   ground the map draws is found from (map_find_rows and
   map_find_rows_high): the console's 160 and 120 pixels at 384, the
   screen's distance. MAP_VIEW_YAW and MAP_VIEW_YAW_HIGH: how far to each
   side of the heading the outline of that ground reaches at the horizon,
   low and high. */
#ifndef MAP_VIEW_X
#define MAP_VIEW_X 0x311F
#define MAP_VIEW_Y 0x24D7
#define MAP_VIEW_Z 0x75E5
#define MAP_VIEW_YAW 0x138
#define MAP_VIEW_YAW_HIGH 0x180
#endif

/* The band of clouds along the horizon (sky_draw): SKY_BAND_QUADS quads,
   0x9C wide each, from SKY_BAND_START to the left of the screen's middle,
   drawn with the quad SKY_BAND_PRIM(j, n) of the SKY_BAND_PRIMS allocated
   (j the cloud, of four, and n the quad); the console's four, of eight. */
/* How far below the horizon the sky's haze reaches (sky_draw), from the
   console's depth d for the camera's height: as far as the ground's far
   edge falls on the console's screen. */
#ifndef SKY_FOG_DEPTH
#define SKY_FOG_DEPTH(d) (d)
#endif

#ifndef SKY_BAND_QUADS
#define SKY_BAND_PRIMS 8
#define SKY_BAND_QUADS 4
#define SKY_BAND_START (-0x138)
#define SKY_BAND_PRIM(j, n) ((j) & 3)
#endif

#endif /* DAT00_DISP_H */
