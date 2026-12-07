#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/obj.h"
#include "dat00/functions.h"

/* Range class of a distance for hud_data radar_mode (hud_draw_radar's
   first argument): 2 below 0x35E3 - 2000, 1 below 0x6BC6 - 2000, else 0. */
int hud_range_class(int a) { a += 2000; if (a < 0x35E3) return 2; return a < 0x6BC6; }

/* Range class of actor i's distance to the player (plr_dist), with no
   2000 bias: 2 below 0x35E3, 1 below 0x6BC6, else 0; 0 also for i < 0 or
   an actor without flag 0x100. */
int hud_actor_range_class(int i) { int *p; int v; if (i < 0) return 0; p = (int *)obj_table[i]; if (!(p[0] & 0x100)) return 0; v = p[3]; if (v < 0x35E3) return 2; return v < 0x6BC6; }
