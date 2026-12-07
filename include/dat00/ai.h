#ifndef DAT00_AI_H
#define DAT00_AI_H

/* The AI's data: the aircraft, pilot and surface specs, the script and
   manoeuvre nodes and the death records. */

#include "structs.h"

MnvNode *mnv_nodes;
char *ai_script_nodes;
AiAcSpec *ai_ac_specs;
char *death_specs; /* likely: the mission's death records, whose bytes pick the stages of a death */
AiPilotSpec *ai_pilot_specs; /* by an aircraft's weapon field */
AiSurfaceSpec *ai_surface_specs; /* by a surface actor's weapon field */

#endif /* DAT00_AI_H */
