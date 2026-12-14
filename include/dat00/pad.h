#ifndef DAT00_PAD_H
#define DAT00_PAD_H

/* The controllers: raw and decoded buttons, axes and key configurations. */

#include "structs.h"

/* KEY CONFIG: bit 0 MODE, bits 1-2 axis inversions, bit 3 TYPE 4 (pad_type 5). */
int pad_mode_flags;
/* pad_pressed 0x100 is next target (mode 1 of hud_update_targets), 0x200
   previous (mode 2), on whichever buttons KEY CONFIG assigns. */
int pad_pressed;
int pad_axis_mask;
int pad_held;
int pad_raw_pressed;
int pad_repeat;
int pad_raw;
int pad_type;
int pad_raw_repeat;
int pad_repeat_timer;
extern char pad_ids[];
/* KEY CONFIG: bit 0 YAW TYPE, bit 1 RESPONSE QUICK, bit 2 SLOW, bit 3 VIBRATION OFF. */
int pad_opt_flags;
extern PadCfg pad_cfg_analog;
extern PadCfg pad_cfg_joystick;
extern short pad_buttons[8];
extern int pad_axes[4]; /* throttle, pitch, roll, yaw */
/* Per port, the sticks as pad_decode stores them from the reply's bytes:
   [0] right vertical, [1] right across, [2] left vertical, [3] left across,
   0x80 at rest. KEY CONFIG's test draws [0] and [2] up and down, [1] and [3]
   across (keycfg.c). */
extern short pad_analog[8][4];
extern PadCfg pad_cfg_negcon;
extern u16 pad_cfg_digital[0x20];

#endif /* DAT00_PAD_H */
