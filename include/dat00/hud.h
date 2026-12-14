#ifndef DAT00_HUD_H
#define DAT00_HUD_H

/* The flight HUD and its radio messages. */

#include "structs.h"

/* A host's HUD anchors (docs/port.md): the packets in [start, end) kept to
   the edges side names (HUD_ANCHOR_*, one of left and right and one of top
   and bottom) of a view wider or taller than the console's 320 by 240, slot
   (0 to 7) naming the range. Nothing on the console.
   The ranges lie in blocks from sys_heap_alloc that last only as long as
   the flight: the next mode's blocks take the same bytes (the hangar's
   acsel_gauge_prims, brief_main.c, over hud_gauge_prims, flt_init.c), so a
   host forgets the ranges when the flight or demo ends. */
#ifndef HUD_ANCHOR
#define HUD_ANCHOR(slot, start, end, side)
#endif
#define HUD_ANCHOR_LEFT 1
#define HUD_ANCHOR_RIGHT 2
#define HUD_ANCHOR_TOP 4
#define HUD_ANCHOR_BOTTOM 8

P_TAG *hud_ot;
int hud_blend_mode;
intptr_t hud_msg_table;
HudData *hud_data;
int hud_color;
unsigned short hud_clut;
int hud_flags;
int hud_target_screen_dist; /* from the sight to the target's box, on the screen (0x400: none); hud_update_targets, read by plr_steer_2axis */
Glyph *hud_msg_glyphs;
int *hud_map_center;
int hud_alert_mask;
char *hud_banner_strings;
short hud_center_x;
short hud_center_y;
intptr_t hud_msg_strings;
int hud_map_angle;
/* The flight's 17 radio-message words: frame counts, the targets and bits
   the messages were last posted for, and the mission's message numbers.
   flt_init_mission clears them as one array.
   hud_msg4_frames, hud_msg3_frames and hud_msg1_target are named for the
   radio messages they time in hud_update_alerts: two frame counts (message
   4 after 0x5A frames at alert level 2, message 3 after 10 frames with a
   grade-0 target near the heading) and the target message 1 was last
   posted for. hud_msg7_frames to hud_msg9_frames are named for the messages
   they time in hud_update_targets (7; 8; 9 and 10): frame counts of
   conditions that are local tallies not yet understood. */
extern int hud_msg4_frames[17];
/* ALIAS: the words of hud_msg4_frames after the first under their own
   symbols, as the units name them (not tried as members of one record);
   words 1 to 10 are declared by the one unit that uses each (hud_msg,
   hud_targets, tgt) */
PART_NAME(int, evt_msg_accomplished, &hud_msg4_frames[11]);
PART_NAME(int, evt_msg_phase10, &hud_msg4_frames[12]);
PART_NAME(int, evt_radio_msg_id, &hud_msg4_frames[13]);
PART_NAME(int, evt_radio_msg_count, &hud_msg4_frames[14]);
PART_NAME(int, evt_radio_cue, &hud_msg4_frames[15]);
PART_NAME(int, evt_radio_cue_last, &hud_msg4_frames[16]);
extern int hud_alert_counts[20];
extern Ent8 hud_msg_queue_id[];

#endif /* DAT00_HUD_H */
