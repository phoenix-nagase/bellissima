#ifndef DAT00_MAP_H
#define DAT00_MAP_H

/* The stage's terrain, its map objects and the sky. */

#include "structs.h"

extern u32 sky_high_colors[8][4];
int map_high;
MapObj *map_objs;
int map_high_prev;
RainDrop *sky_rain;
int map_scroll_x;
int map_scroll_z;
short **map_models;
int map_obj_count;
unsigned char *map_cells;
int sky_rain_count;
int sky_star_count;
unsigned char **map_high_models;

#endif /* DAT00_MAP_H */
