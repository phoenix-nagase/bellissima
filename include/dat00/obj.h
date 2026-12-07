#ifndef DAT00_OBJ_H
#define DAT00_OBJ_H

/* The actors: the actor table, their models, the weapons and the effects. */

#include "structs.h"

ModelLods *obj_model_lods;
int fx_debris_count;
int obj_wingman_model_lod;
char *obj_actors;
char *wpn_bullets;
FxDebris *fx_debris;
char *fx_sprites;
unsigned char *wpn_missile_model_far;
unsigned char *wpn_missile_model_near;
int obj_model_lod_count;
Missile *wpn_missiles;
extern Actor *obj_table[64]; /* the 64 actors; entry 0 is the player's record */

#endif /* DAT00_OBJ_H */
