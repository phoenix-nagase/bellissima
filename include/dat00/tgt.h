#ifndef DAT00_TGT_H
#define DAT00_TGT_H

/* Targeting: the records, candidates, attackers and the tailing actor. */

#include "structs.h"

int tgt_attacker_cap_10000;
/* One 0x58-byte targeting record per actor (index at actor + 0x8C). */
TgtRecord *tgt_records;
int tgt_attacker_cap_20000;
int tgt_player_tailing_key;
int tgt_attacker_cap_40000;
int tgt_attacker_cap_default;
int tgt_player_tailing_next;
int tgt_attacker_max;
int tgt_flyby_obj;
int tgt_detect_range; /* likely: the distance past which an actor with flag 0x20 is not shown or targeted; set by level */
int tgt_player_tailing;
extern int tgt_near_cand_keys[];
extern int tgt_tail_cand_keys[];
extern int tgt_near_cands[];
extern int tgt_tail_cands[];
extern int tgt_player_attackers[];

#endif /* DAT00_TGT_H */
