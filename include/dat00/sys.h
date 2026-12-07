#ifndef DAT00_SYS_H
#define DAT00_SYS_H

/* The main loop: the game state, modes, frame timing, the heap and the loaded
   parts. */

#include "structs.h"

extern GameState *game_state;
int sys_work_vblanks;
int sys_mode;
int sys_vsync_mode;
int sys_heap_used;
int sys_next_mode;
int frame_counter;
int sys_heap_mark;
struct EXEC *sys_exec_base; /* the loader's records, one per program */
char *scratch_save_buf;
int sys_vblank_count; /* vertical blanks since the last frame (sys_vsync_cb counts, each frame clears) */
int sys_frame_ticks; /* vertical blanks the last frame took */
int sys_prev_mode;
int sys_frame_vblanks;
int sys_mode_done;
int sys_paused; /* 1 while the flight is paused (flt_frame toggles it) */
int sys_frame_count; /* frames stepped since the mode began; stands still while paused */
int sys_draw_rcnt;
int sys_draw_vblanks;
int sys_frame_total; /* likely: frames drawn since sys_reset_state, paused or not */
int sys_work_rcnt;
extern char *sys_parts[14]; /* the loaded packs' parts, filled by sys_load_pack */
extern char sys_heap[];

#endif /* DAT00_SYS_H */
