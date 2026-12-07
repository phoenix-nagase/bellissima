#ifndef DAT00_PLR_H
#define DAT00_PLR_H

/* The player's aircraft: its actor and flight tables, landing and the debug
   readings. */

#include "structs.h"

MuzzleFlash *plr_muzzle_flash;
int plr_debug_cell;
int plr_stage;
int plr_debug_ground_y;
int plr_stage_time;
int plr_land_flags;
int *plr_roll_ctl_yaw_tab;
PlrAcSpec *plr_ac_specs;
int *plr_roll_path_pitch_tab;
int *plr_accel_tab;
PS *plr_actor;
int *plr_drift_tab;
int *plr_pitch_speed_tab;
// name?: (cleared by demo_reset_vars and flt_main beside the plr_debug_ words; nothing reads it)
int D_800B8258;
int *plr_roll_ctl_pitch_tab;
int plr_debug_ground_hits;
int *plr_brake_tab;
int *plr_roll_path_yaw_tab;
int plr_view_target;
int *plr_alt_min_speed_tab;
int *plr_shadow;
extern LandRect land_rect; /* the runway plr_land lands on */

#endif /* DAT00_PLR_H */
