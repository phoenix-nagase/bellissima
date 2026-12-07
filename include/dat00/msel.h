#ifndef DAT00_MSEL_H
#define DAT00_MSEL_H

/* Mission select, aircraft select and the briefing. */

#include "structs.h"

unsigned char msel_choice_count;
unsigned char msel_choice;
int msel_state;
int msel_cam_mode;
int acsel_takeoff_tick;
char *brief_data;
char *msel_choice_data[2];
char *msel_mission_names;
char *msel_mission_rewards;
unsigned char msel_choice_missions[4]; /* the offered missions; size: to the next name */
/* ALIAS: msel_choice_missions indexed by a variable; under this name the assembler
   front end does not take the indexed access of a small common for a $gp one
   and put a nop before it */
PART_ASM_NAME(unsigned char, msel_choice_missions_v, "msel_choice_missions+0", msel_choice_missions);
char **msel_choice_names;
char **msel_mission_captions;
void *msel_map_data;
unsigned char msel_branch;
unsigned char msel_tab;
char msel_option_cursor; /* likely: the option the cursor is on, below msel_option_count */
int brief_mode_new; /* likely: 1 on the first frame of a briefing mode */
int msel_tab_new; /* likely: 1 on the first frame of a mission-select tab */
int acsel_load_delay;
extern unsigned char acsel_types[];

#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
/* France, Germany and Japan only, named after their addresses in the French
   release (config/ger/regionmap.txt; Japan's own-symbols sections give the
   ones its C uses). */
extern char *msel_captions[6];
#endif

#endif /* DAT00_MSEL_H */
