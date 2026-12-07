#ifndef DAT00_FLT_H
#define DAT00_FLT_H

/* The flight: the mission, its phase and options, and the stage's data. */

#include "structs.h"

extern int mission_flags_tbl[];
char *flt_fade_tpages;
int flt_stage_model_y_ofs;
EvtEntry *evt_table;
int flt_phase_before_replay;
MapObjKind *flt_map_obj_kinds;
int flt_ceiling;
POLY_F4 *flt_fade_quads;
MissionInfo *flt_mission_info;
unsigned flt_placement_count;
int flt_start_locked;
/* 2 intro, 1 flying, 4 accomplished, 8 shot down, 0x10 failed, also 0x40 and 0x100. */
int flt_phase;
int flt_phase_time;
char *flt_unused_buf;
int flt_level; /* game_state->level, kept within 0..2 */
int flt_ending; /* likely: set when the flight is to end; flt_check_end tests it */
int flt_mission_flags; /* mission_flags_tbl[flt_mission] */
int flt_end_phase;
int flt_mission; /* the mission number, byte 3 of the mission's data */
int flt_options;
int flt_wingman_obj;
int flt_ace_obj;

#endif /* DAT00_FLT_H */
