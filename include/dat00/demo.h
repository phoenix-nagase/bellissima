#ifndef DAT00_DEMO_H
#define DAT00_DEMO_H

/* The demo player and the replay recorder. */

#include "structs.h"

int replay_rec_total;
int demo_loops;
int demo_replay_view;
int replay_capacity;
int replay_recording;
Rec24 *replay_fx_events;
int demo_replay_frame;
int replay_start;
int replay_fx_per_frame;
extern int demo_input_seq;
int demo_replay_view_prev;
int demo_text_count;
int replay_frames;
char *replay_fx_buf;
extern int demo_flight_no;
int replay_fx_count;
extern DemoText *demo_texts[];

#endif /* DAT00_DEMO_H */
