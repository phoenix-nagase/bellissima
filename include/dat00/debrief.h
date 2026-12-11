#ifndef DAT00_DEBRIEF_H
#define DAT00_DEBRIEF_H

/* The debriefing, the records screens and the ranks. */

#include "structs.h"

char **rank_names;
int rec_log_stage;
int rec_kind; /* likely: which record the records screens show (rec_open's argument) */
short *debrief_type_points;
short *debrief_mission_points;
extern unsigned char shop_offered[];

#endif /* DAT00_DEBRIEF_H */
