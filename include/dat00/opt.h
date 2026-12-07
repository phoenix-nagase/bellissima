#ifndef DAT00_OPT_H
#define DAT00_OPT_H

/* The options screens: the key and game configuration. */

#include "structs.h"

extern char *keycfg_action_captions[24]; /* the button actions in the release's language (Japanese in USA and Europe), the caption per action */
int opt_screen;
int gamecfg_cursor;
extern POLY_G3 *opt_stick_fan_green[];
extern POLY_G3 *opt_stick_fan_red[];
extern char *opt_bg_quads[];
extern POLY_G4 *opt_color_bars[];
char **keycfg_pad1_models;
char **keycfg_pad2_models;
char **keycfg_pad4_models;
char **keycfg_pad3_models;
int opt_screen_new;
extern POLY_F3 *opt_arrow_tris[];
int opt_cursor;

#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
/* France, Germany and Japan only, named after their addresses in the French
   release (config/ger/regionmap.txt; Japan's own-symbols sections give the
   ones its C uses). */
#ifdef REGION_JAPAN
extern char *keycfg_captions[17]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
#else
extern char *keycfg_captions[18]; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing, the default yaw */
#endif
extern char *keycfg_calib_captions[9]; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
#endif

#endif /* DAT00_OPT_H */
