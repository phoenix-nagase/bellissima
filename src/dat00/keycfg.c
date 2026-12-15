#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/opt.h"
#include "dat00/pad.h"
#include "dat00/save.h"
#include "dat00/snd.h"
#include "dat00/sys.h"
#include "dat00/title.h"
#include "dat00/functions.h"

/* keycfg's .data, 0x800AD9E8-0x800AE958 in USA. */
char *keycfg_action_names[26] = {
    "PITCH_UP",
    "PITCH_DOWN",
    "ROLL_L",
    "ROLL_R",
    "THR_UP",
    "THR_DOWN",
    "YAW_R",
    "YAW_L",
    "TGT_NEXT",
    "TGT_PREV",
    "M_GUN",
    "MISSILE",
    "MAP",
    "VIEW_UP",
    "VIEW_DOWN",
    "VIEW_LEFT",
    "VIEW_RIGHT",
    "VIEW_MODE",
    "VIEW_FUNC0",
    "VIEW_FUNC1",
    "YAW_SHIFT",
    "ROLL",
    "YAW",
    "NO USE",
    "ROLL(YAW)_L",
    "ROLL(YAW)_R",
}; /* the button actions' names; 24 and 25 replace ROLL_L and ROLL_R where yaw is on the roll axis */
char *keycfg_action_captions[24] = {
    "",
    "",
    "",
    "",
    USA_FRA_GER("\211\301\221\254", "Acc\351l\351rer", "Beschleunigen"),
    USA_FRA_GER("\214\270\221\254", "Ralentir", "Verlangsamen"),
    "",
    "",
    USA_FRA_GER("\203\215\203b\203N\203I\203\223\226\332\225W\220\330\202\350\221\326\202\246\201i\217\207\221\227\202\350\201j", "Changer cible (avant)", "Anderes Ziel anvisieren (vorw\344rts)"),
    USA_FRA_GER("\203\215\203b\203N\203I\203\223\226\332\225W\220\330\202\350\221\326\202\246\201i\213t\221\227\202\350\201j", "Changer cible (arri\350re)", "Anderes Ziel anvisieren (r\374ckw\344rts)"),
    USA_FRA_GER("\203}\203V\203\223\203K\203\223", "Mitrailleuse", "Maschinengewehr"),
    USA_FRA_GER("\203~\203T\203C\203\213", "Missile", "Gesch\374tz"),
    USA_FRA_GER("\221\316\222n\203}\203b\203v\225\\\216\246", "Afficher carte", "Gebietskarte anzeigen"),
    "",
    "",
    "",
    "",
    USA_FRA_GER("\216\213\223_\220\330\202\350\221\326\202\246", "Modifier point de vue", "Perspektive wechseln"),
    "",
    "",
    USA_FRG("\203\210\201[\203V\203t\203g", ""),
    USA_FRG("\203\215\201[\203\213", ""),
    USA_FRG("\203\210\201[", ""),
    USA_FRA_GER("\226\242\216g\227p", "Non utilis\351 ", "Ohne Funktion"),
}; /* the button actions in the release's language (Japanese in USA and Europe), the caption per action */
char *keycfg_btn_names[33] = {
    "START ",
    "SELECT",
    "UP    ",
    "DOWN  ",
    "LEFT  ",
    "RIGHT ",
    "SANKAK",
    "BATSU ",
    "SIKAKU",
    "MARU  ",
    "L1    ",
    "L2    ",
    "R1    ",
    "R2    ",
    "I     ",
    "II    ",
    "A     ",
    "B     ",
    "L     ",
    "R     ",
    "NEG   ",
    "R_ST_U",
    "R_ST_D",
    "R_ST_L",
    "R_ST_R",
    "L_ST_U",
    "L_ST_D",
    "L_ST_L",
    "L_ST_R",
    "HAT_U ",
    "HAT_D ",
    "HAT_L ",
    "HAT_R ",
};
u8 keycfg_axis_presets_analog[8] = { 0xFF, 0xFF, 1, 2, 0xFF, 0xFF, 1, 2 };
u32 keycfg_btn_masks[34] = {
    8, 1, 0x10, 0x40, 0x80, 0x20, 0x1000, 0x4000,
    0x8000, 0x2000, 0x400, 0x100, 0x800, 0x200, 0x4000, 0x8000,
    0x2000, 0x1000, 0x400, 0x800, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0x10, 0x40, 0x80,
    0x20, 0x1B191715,
};
u16 keycfg_presets_digital[42] = {
    0x0040, 0x0010, 0x0080, 0x0020, 0x0800, 0x0400, 0, 0,
    0x1000, 0, 0x4000, 0x2000, 0x8000, 0, 0, 0,
    0, 1, 0, 0, 0, 0x0010, 0x0040, 0x0080,
    0x0020, 0x0800, 0x0400, 0, 0, 0x1000, 0, 0x4000,
    0x2000, 0x8000, 0, 0, 0, 0, 1,
};
u16 keycfg_presets_digital_m1[42] = {
    0x0040, 0x0010, 0x0080, 0x0020, 0x0800, 0x0400, 0x0200, 0x0100,
    0x1000, 0, 0x4000, 0x2000, 0x8000, 0, 0, 0,
    0, 1, 0, 0, 0, 0x0010, 0x0040, 0x0080,
    0x0020, 0x0800, 0x0400, 0x0200, 0x0100, 0x1000, 0, 0x4000,
    0x2000, 0x8000, 0, 0, 0, 0, 1,
};
u16 keycfg_presets_negcon[42] = {
    0x0040, 0x0010, 0, 0, 0x4000, 0x8000, 0, 0,
    0x0400, 0, 0x0800, 0x2000, 0x1000, 0, 0, 0,
    0, 0, 0, 0, 0, 0x0010, 0x0040, 0,
    0, 0x4000, 0x8000, 0, 0, 0x0400, 0, 0x0800,
    0x2000, 0x1000,
};
u16 keycfg_presets_negcon_m1[84] = {
    0x0040, 0x0010, 0, 0, 0x4000, 0x8000, 0x0020, 0x0080,
    0x0400, 0, 0x0800, 0x2000, 0x1000, 0, 0, 0,
    0, 0, 0, 0, 0, 0x0010, 0x0040, 0,
    0, 0x4000, 0x8000, 0x0020, 0x0080, 0x0400, 0, 0x0800,
    0x2000, 0x1000, 0, 0, 0, 0, 0, 0,
    0, 0, 0x0040, 0x0010, 0x0080, 0x0020, 0x4000, 0x8000,
    0, 0, 0x0400, 0, 0x0800, 0x2000, 0x1000, 0,
    0, 0, 0, 0, 0, 0, 0, 0x0010,
    0x0040, 0x0080, 0x0020, 0x4000, 0x8000, 0, 0, 0x0400,
    0, 0x0800, 0x2000, 0x1000,
};
u8 keycfg_axis_presets_negcon[16] = {
    0xFF, 2, 0xFF, 0xFF, 0xFF, 2, 0xFF, 0xFF,
    0xFF, 3, 0xFF, 0xFF, 0xFF, 3, 0xFF, 0xFF,
};
u16 keycfg_presets_joystick[84] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0x0010, 0x0040, 0x8000, 0x4000, 0x0200, 0, 0, 0,
    0, 1, 0, 0, 0x1000, 0, 0, 0,
    0, 0, 0, 0, 0, 0x0010, 0x0040, 0x8000,
    0x4000, 0x0200, 0, 0, 0, 0, 1, 0,
    0, 0x1000, 0, 0, 0, 0, 0, 0,
    0, 0, 0x0010, 0x0040, 0x0100, 0x0400, 0x1000, 0,
    0, 0, 0, 1, 0, 0, 0x0200, 0,
    0, 0, 0, 0, 0, 0, 0, 0x0010,
    0x0040, 0x0100, 0x0400, 0x1000, 0, 0, 0, 0,
    1, 0, 0, 0x0200,
};
unsigned char keycfg_presets_joystick_e[44] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x20, 0, 0x80, 0,
    0, 8, 0, 2, 0, 0x80, 0, 0x20,
    0, 0x10, 0, 0, 0, 0, 0, 0,
    0, 0, 1,
};
u8 keycfg_axis_presets_joystick[16] = {
    1, 2, 0, 0xFF, 1, 2, 0, 0xFF,
    0, 0xFF, 1, 2, 0, 0xFF, 1, 2,
};
unsigned char keycfg_axis_preset_joystick_e[] = { 1, 2, 0, 0xFF };
unsigned char keycfg_axis_presets_joystick_m1[16] = {
    1, 2, 0, 3, 1, 2, 0, 3,
    0, 3, 1, 2, 0, 3, 1, 2,
};
unsigned char keycfg_axis_preset_joystick_e_m1[] = { 1, 2, 0, 0xFF };
u16 keycfg_presets_analog[42] = {
    0, 0, 0, 0, 0x0800, 0x0400, 0, 0,
    0x1000, 0, 0x4000, 0x2000, 0x8000, 0x0010, 0x0040, 0x0080,
    0x0020, 1, 0, 0, 0, 0, 0, 0,
    0, 0x0800, 0x0400, 0, 0, 0x1000, 0, 0x4000,
    0x2000, 0x8000, 0x0010, 0x0040, 0x0080, 0x0020, 1,
};
u16 keycfg_presets_analog_m1[42] = {
    0, 0, 0, 0, 0x0800, 0x0400, 0x0200, 0x0100,
    0x1000, 0, 0x4000, 0x2000, 0x8000, 0x0010, 0x0040, 0x0080,
    0x0020, 1, 0, 0, 0, 0, 0, 0,
    0, 0x0800, 0x0400, 0x0200, 0x0100, 0x1000, 0, 0x4000,
    0x2000, 0x8000, 0x0010, 0x0040, 0x0080, 0x0020, 1,
};
char keycfg_btn_bits_digital[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0x0A, 0x0C, 0x0B, 0x0D,
};
char keycfg_label_pos_digital[56] = {
    0, 0, 0, 0, 0x50, 0, 0x48, 0,
    0x88, -1, 0xD0, -1, 0x88, -1, 0x30, 0,
    0x88, -1, 0xF0, -1, 0x88, -1, 0x10, 0,
    0x50, 0, 0xD0, -1, 0x50, 0, 0x0C, 0,
    0x50, 0, 0x2A, 0, 0x50, 0, 0xEE, -1,
    0x88, -1, 0xA0, -1, 0x50, 0, 0xA0, -1,
    0x92, -1, 0x88, -1, 0x46, 0, 0x88, -1,
};
char keycfg_btn_points_digital[112] = {
    0x41, 0, 0x3E, 0, 0x9A, -1, 0, 0,
    0xBC, -1, 0x3E, 0, 0x9A, -1, 0, 0,
    0xC5, 0xFE, 0xBA, -1, 0x81, -1, 0, 0,
    0xC5, 0xFE, 0x37, 0, 0x81, -1, 0, 0,
    0x84, 0xFE, 0xF5, -1, 0x81, -1, 0, 0,
    3, -1, 0xF5, -1, 0x81, -1, 0, 0,
    0x3E, 1, 0x90, -1, 0x80, -1, 0, 0,
    0x3E, 1, 0x57, 0, 0x80, -1, 0, 0,
    0xDE, 0, 0xF4, -1, 0x80, -1, 0, 0,
    0x9F, 1, 0xF4, -1, 0x80, -1, 0, 0,
    0xB4, 0xFE, 0xEE, 0xFE, 0xBB, -1, 0, 0,
    0x4C, 1, 0xEE, 0xFE, 0xBB, -1, 0, 0,
    0xD4, 0xFE, 0xF5, 0xFE, 0x12, 0, 0, 0,
    0x2C, 1, 0xF5, 0xFE, 0x12,
};
char keycfg_custom_tbl_digital[280] = {
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x11, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0, 0, 1, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 3, 0, 6, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x11, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x11, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 4, 0, 5, 0, 7, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 3, 0, 4, 0,
    5, 0, 6, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x11, 0, 0x17, 0,
    2, 0, 4, 0, 5, 0, 7, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 3, 0, 4, 0,
    5, 0, 6, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x11, 0, 0x17,
};
char keycfg_btn_bits_negcon[12] = {
    0, 2, 3, 4, 5, 0x0E, 0x0F, 0x10,
    0x11, 0x12, 0x13, 0x14,
};
char keycfg_label_pos_negcon[48] = {
    0, 0, 0, 0, 0x74, -1, 0xD0, -1,
    0x74, -1, 0x20, 0, 0x74, -1, 0xEC, -1,
    0x74, -1, 4, 0, 0x50, 0, 0x10, 0,
    0x50, 0, 0x28, 0, 0x50, 0, 0xF8, -1,
    0x50, 0, 0xE0, -1, 0x50, 0, 0x98, -1,
    0x50, 0, 0xB0, -1, 0, 0, 0x64,
};
char keycfg_btn_points_negcon[96] = {
    0x22, -1, 0x88, 0, 0xBA, -1, 0, 0,
    0x93, 0xFE, 0xB2, -1, 0xB4, -1, 0, 0,
    0x93, 0xFE, 0x50, 0, 0xB4, -1, 0, 0,
    0x3E, 0xFE, 2, 0, 0xB4, -1, 0, 0,
    0xE8, 0xFE, 0xFE, -1, 0xB4, -1, 0, 0,
    0x5E, 1, 0x56, 0, 0xB6, -1, 0, 0,
    0xE1, 0, 0xF6, -1, 0xB6, -1, 0, 0,
    0xBD, 1, 0xF6, -1, 0xBA, -1, 0, 0,
    0x5E, 1, 0x97, -1, 0xBA, -1, 0, 0,
    0x48, 0xFE, 0xF4, 0xFE, 7, 0, 0, 0,
    0xB8, 1, 0xF4, 0xFE, 7,
};
char keycfg_custom_tbl_negcon[192] = {
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    3, 0, 6, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    4, 0, 5, 0, 8, 0, 0x0A, 0,
    0x0B, 0, 0x0C, 0, 0x17, 0, 0x17, 0,
    2, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17,
};
char keycfg_btn_bits_joystick[24] = {
    0, 1, 7, 9, 8, 6, 0x0A, 0x0C,
    0x0B, 0x0D, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A,
    0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
};
char keycfg_label_pos_joystick[88] = {
    0xEC, -1, 0xE2, -1, 0xCE, -1, 0xC4, -1,
    0x0A, 0, 0x74, -1, 0x50, 0, 0x60, -1,
    0x50, 0, 0x88, -1, 0xF6, -1, 0xC4, -1,
    0x88, -1, 0x60, -1, 0xD8, -1, 0x60, -1,
    0x88, -1, 0x88, -1, 0xCE, -1, 0xA6, -1,
    0x30, 0, 0xE2, -1, 0x30, 0, 0x0A, 0,
    0x1C, 0, 0xF6, -1, 0x4C, 0, 0xF6, -1,
    0xA8, -1, 0xE2, -1, 0xA8, -1, 0x0A, 0,
    0x94, -1, 0xF6, -1, 0xC4, -1, 0xF6, -1,
    0x28, 0, 0x24, -1, 0x28, 0, 0x4C, -1,
    0x14, 0, 0x38, -1, 0x46, 0, 0x38, -1,
};
char keycfg_label_pos_edit_joystick[88] = {
    0, 0, 0, 0, 0xE2, -1, 0x4C, -1,
    0xEC, -1, 0x60, -1, 0xEC, -1, 0x4C, -1,
    0xEC, -1, 0x9C, -1, 0xEC, -1, 0xB0, -1,
    0xE2, -1, 0x88, -1, 0xE2, -1, 0x74, -1,
    0xE2, -1, 0xC4, -1, 0xE2, -1, 0xD8, -1,
    0x3C, 0, 0xE2, -1, 0x3C, 0, 0x0A, 0,
    0x28, 0, 0xF6, -1, 0x58, 0, 0xF6, -1,
    0x9C, -1, 0xE2, -1, 0x9C, -1, 0x0A, 0,
    0x88, -1, 0xF6, -1, 0xB8, -1, 0xF6, -1,
    0x50, 0, 0x4C, -1, 0x50, 0, 0x60, -1,
    0x50, 0, 0x88, -1, 0x50, 0, 0x74, -1,
};
char keycfg_btn_points_joystick[176] = {
    0x8E, 0xFE, 0x9B, -1, 0x29, 1, 0, 0,
    0x43, 0xFE, 0x9B, -1, 0x29, 1, 0, 0,
    0xAD, -1, 0xB0, 0xFD, 0xF4, -1, 0, 0,
    0x4B, 0, 0x91, 0xFD, 0xFE, -1, 0, 0,
    8, 0, 0x0F, 0xFE, 0x88, 0, 0, 0,
    0xA7, -1, 0x27, -1, 0xC3, -1, 0, 0,
    0xB4, -1, 0x99, 0xFD, 0xFE, -1, 0, 0,
    0x56, 0, 0xB8, 0xFD, 0xF4, -1, 0, 0,
    0xFC, -1, 0x17, 0xFE, 0x88, 0, 0, 0,
    0x56, 0, 0x2F, -1, 0x3D, 0, 0, 0,
    0x2C, 3, 0x82, -1, 0x54, 0, 0, 0,
    0x64, 2, 0x82, -1, 0x54, 0, 0, 0,
    0x64, 2, 0x82, -1, 0x54, 0, 0, 0,
    0x64, 2, 0x82, -1, 0x54, 0, 0, 0,
    0x93, 0xFD, 0x8A, -1, 0x54, 0, 0, 0,
    0x93, 0xFD, 0x8A, -1, 0x54, 0, 0, 0,
    0x93, 0xFD, 0x8A, -1, 0x54, 0, 0, 0,
    0x93, 0xFD, 0x8A, -1, 0x54, 0, 0, 0,
    0xE9, -1, 0x90, 0xFD, 0xE6, -1, 0, 0,
    0xE9, -1, 0x90, 0xFD, 0xE6, -1, 0, 0,
    0xE9, -1, 0x90, 0xFD, 0xE6, -1, 0, 0,
    0xE9, -1, 0x90, 0xFD, 0xE6, -1,
};
short keycfg_e_list_pos[44] = {
    0x003C, 0, -80, 0, 0x003C, 0x0030, 0x003C, 0x0018,
    0x003C, 0x0048, 0x003C, 0x0060, -80, 0x0018, -80, 0x0030,
    -80, 0x0048, -80, 0x0060, 0x003C, -120, 0x003C, -72,
    0x0028, -96, 0x005A, -96, -100, -120, -100, -72,
    -120, -96, -70, -96, -20, -72, -20, -24,
    -48, -48, 8, -48,
};
char keycfg_custom_tbl_joystick[352] = {
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    3, 0, 6, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    3, 0, 6, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    5, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x0F, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x10, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17,
};
char keycfg_btn_bits_analog[24] = {
    0, 1, 7, 9, 8, 6, 0x0A, 0x0C,
    0x0B, 0x0D, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A,
    0x1B, 0x1C, 2, 3, 4, 5,
};
char keycfg_label_pos_analog[88] = {
    0, 0, 0, 0, 0x50, 0, 0x40, 0,
    0x50, 0, 0x0C, 0, 0x50, 0, 0xF2, -1,
    0x50, 0, 0x26, 0, 0x50, 0, 0xD8, -1,
    0x74, -1, 0xA0, -1, 0x50, 0, 0xA0, -1,
    0x7E, -1, 0x8C, -1, 0x46, 0, 0x8C, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0x74, -1, 0, 0, 0x74, -1, 0x42, 0,
    0x74, -1, 0x16, 0, 0x74, -1, 0x2C, 0,
    0x74, -1, 0xB0, -1, 0x74, -1, 0xEC, -1,
    0x74, -1, 0xC4, -1, 0x74, -1, 0xD8, -1,
};
char keycfg_btn_points_analog[176] = {
    0x5A, 0, 0x0C, 0, 0x8D, -1, 0, 0,
    0xA6, -1, 0x0C, 0, 0x8D, -1, 0, 0,
    0x4A, 1, 0x5A, 0, 0x80, -1, 0, 0,
    0xAE, 1, 0xF6, -1, 0x80, -1, 0, 0,
    0xE6, 0, 0xF6, -1, 0x80, -1, 0, 0,
    0x4A, 1, 0x92, -1, 0x80, -1, 0, 0,
    0xAC, 0xFE, 0xDE, 0xFE, 0xB7, -1, 0, 0,
    0x54, 1, 0xDE, 0xFE, 0xB7, -1, 0, 0,
    0xC0, 0xFE, 0xDE, 0xFE, 0x0F, 0, 0, 0,
    0x40, 1, 0xDE, 0xFE, 0x0F, 0, 0, 0,
    0, 0, 0xBF, -1, 0xA7, -1, 0, 0,
    0, 0, 0x41, 0, 0xA7, -1, 0, 0,
    0xBF, -1, 0, 0, 0xA7, -1, 0, 0,
    0x41, 0, 0, 0, 0xA7, -1, 0, 0,
    0, 0, 0xCE, -1, 0xA7, -1, 0, 0,
    0, 0, 0x32, 0, 0xA7, -1, 0, 0,
    0xCE, -1, 0, 0, 0xA7, -1, 0, 0,
    0x32, 0, 0, 0, 0xA7, -1, 0, 0,
    0xB6, 0xFE, 0xBF, -1, 0x82, -1, 0, 0,
    0xB6, 0xFE, 0x3C, 0, 0x82, -1, 0, 0,
    0x6B, 0xFE, 0xF4, -1, 0x82, -1, 0, 0,
    0xFC, 0xFE, 0xF4, -1, 0x82, -1,
};
char keycfg_custom_tbl_analog[352] = {
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 9, 0, 0x0A, 0, 0x0B, 0,
    0x0C, 0, 0x11, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    8, 0, 0x0A, 0, 0x0B, 0, 0x0C, 0,
    0x11, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    7, 0, 4, 0, 5, 0, 7, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    6, 0, 4, 0, 5, 0, 6, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    7, 0, 4, 0, 5, 0, 7, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    6, 0, 4, 0, 5, 0, 6, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    3, 0, 6, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0, 0, 1, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    2, 0, 7, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    3, 0, 6, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x0D, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x0E, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x0F, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x10, 0, 0x17, 0, 0x17, 0, 0x17, 0,
    0x17, 0, 0x17, 0, 0x17, 0, 0x17,
};
#if defined(REGION_FRA)
char *keycfg_captions[18] = {
    "Quitter",
    "Commande D\351butant",
    "Commande Expert (simulateur de vol)",
    "Lever/Baisser : simulation de vol",
    "Lever/Baisser : normal",
    "Touches directionnelles pour vol en tonneau",
    "Lever/Baisser : normal, \ntouches directionnelles pour vol en tonneau",
    "Intervertir manettes gauche et droite ",
    "Lever/Baisser : normal, \nintervertir manettes gauche et droite",
    "Autre configuration de manette analogique",
    "Touche MAJ + d\351placement du joystick \npour zigzaguer",
    "Niveau de r\351action : rapide",
    "Niveau de r\351action : normal",
    "Niveau de r\351action : lent",
    "Vibration : activ\351e",
    "Vibration : d\351sactiv\351e",
    "Configuration libre",
    "Commande par d\351faut",
}; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
char *keycfg_calib_captions[9] = {
    "",
    "Rel\342chez les deux manettes \net appuyez sur la touche Start.",
    "D\351placez les deux manettes vers l'avant.",
    "D\351placez les deux manettes vers l'arri\350re.",
    "D\351placez les deux manettes vers la gauche.",
    "D\351placez les deux manettes vers la droite.",
    "Faites pivoter la moiti\351 droite vers le haut \net appuyez sur Start.",
    "Faites pivoter la moiti\351 gauche vers le haut \net appuyez sur Start.",
    "Laissez la manette NeGcon bien droite \net appuyez sur Start.",
}; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
#elif defined(REGION_GER)
char *keycfg_captions[18] = {
    "Beenden",
    "Anf\344nger",
    "Fortgeschrittener (Flugsimulator)",
    "Hoch/Runter: Flugsimulation",
    "Hoch/Runter: Normal",
    "Richtungstasten zum Rollen",
    "Hoch/Runter: Normal, \nRichtungstasten zum Rollen",
    "Links- & Rechtssteuerung vertauscht",
    "Hoch/Runter: Normal-, \nLinks- & Rechtssteuerung vertauscht",
    "Weitere analoge Controller-Einstellung",
    "Umschalttaste + Rollen f\374r Gierung",
    "Reaktionsgeschwindigkeit:  Schnell",
    "Reaktionsgeschwindigkeit:  Normal",
    "Reaktionsgeschwindigkeit:  Langsam",
    "Vibration:  An",
    "Vibration:  Aus",
    "Freie Konfiguration",
    "Standardeinstellung",
}; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
char *keycfg_calib_captions[9] = {
    "",
    "Beide Steuerkn\374ppel loslassen \n@@@@und Start-Taste dr\374cken.",
    "Beide Steuerkn\374ppel nach oben.",
    "Beide Steuerkn\374ppel nach unten.",
    "Beide Steuerkn\374ppel nach links.",
    "Beide Steuerkn\374ppel nach rechts.",
    "Rechte H\344lfte voll nach oben ziehen \n@@@@und Start-Taste dr\374cken.",
    "Linke H\344lfte voll nach oben ziehen \n@@@@und Start-Taste dr\374cken.",
    "Controller NeGcon gerade lassen \n@@@@und Start-Taste dr\374cken.",
}; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
#elif defined(REGION_JAPAN)
char *keycfg_captions[17] = {
    "\226\337\202\351",
    "\217\211\220S\216\322\214\374\202\257\202\314\221\200\215\354",
    "\224\362\215s\213@\202\314\221\200\217c\202\311\212\356\202\303\202\242\202\275\221\200\215\354",
    "\225W\217\200\221\200\215\354",
    "\217\343\217\270\211\272\215~\202\314\221\200\215\354\202\360\224\275\223]",
    "\225\373\214\374\203L\201[\202\305\203\215\201[\203\213",
    "\217\343\217\270\211\272\215~\221\200\215\354\202\360\224\275\223]\201A\225\373\214\374\203L\201[\202\305\203\215\201[\203\213",
    "\215\266\211E\203X\203e\203B\203b\203N\202\360\224\275\223]",
    "\217\343\217\270\211\272\215~\202\314\221\200\215\354\202\306\215\266\211E\203X\203e\203B\203b\203N\202\360\224\275\223]",
    "\202\273\202\314\221\274\202\314\203A\203i\203\215\203O\203R\203\223\203g\203\215\201[\203\211\227p",
    "\203V\203t\203g\203L\201[\201{\203\215\201[\203\213\202\305\203\210\201[\202\311\202\310\202\350\202\334\202\267\201B",
    "\203A\203i\203\215\203O\223\374\227\315\202\314\224\275\211\236\201F\221\254\202\242",
    "\203A\203i\203\215\203O\223\374\227\315\202\314\224\275\211\236\201F\225W\217\200",
    "\203A\203i\203\215\203O\223\374\227\315\202\314\224\275\211\236\201F\222x\202\242",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220U\223\256\213@\224\\\203I\203\223",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220U\223\256\213@\224\\\203I\203t",
    "\215D\202\335\202\314\203{\203^\203\223\220\335\222\350\202\311\202\267\202\351",
}; /* captions of the key configuration: the EXIT row, 2 MODE values, 2 TYPE values, 4 for pad type 3, 1 for pad type 5, the yaw value, 3 RESPONSE and 2 VIBRATION values, the custom key list outside editing */
char *keycfg_calib_captions[9] = {
    "\203Z\203\223\203^\201[\202\311\215\207\202\355\202\271\202\304\203X\203^\201[\203g\203{\203^\203\223\201I",
    "\216\350\202\360\202\315\202\310\202\265\202\304\203X\203^\201[\203g\203{\203^\203\223\201I",
    "\203X\203e\203B\203b\203N\202\360\217\343\202\311\223|\202\271",
    "\203X\203e\203B\203b\203N\202\360\211\272\202\311\223|\202\271",
    "\203X\203e\203B\203b\203N\202\360\215\266\202\311\223|\202\271",
    "\203X\203e\203B\203b\203N\202\360\211E\202\311\223|\202\271",
    "\211E\221\244\202\360\211\234\202\311\202\313\202\266\202\301\202\304\203X\203^\201[\203g\203{\203^\203\223",
    "\215\266\221\244\202\360\211\234\202\311\202\313\202\266\202\301\202\304\203X\203^\201[\203g\203{\203^\203\223",
    "\202\334\202\301\202\267\202\256\202\311\202\265\202\304\203X\203^\201[\203g\203{\203^\203\223\201I",
}; /* captions of the stick calibration: 2 by mode, 4 stick directions, 3 for the neGcon twist */
#endif
char keycfg_rows_digital[] = { 0, 1, 2, 6 };
char keycfg_rows_negcon[] = { 0, 1, 2, 3, 6 };
unsigned char keycfg_rows_joystick[] = { 0, 1, 2, 3, 6 };
unsigned char keycfg_rows_joystick_m1[] = { 0, 1, 2, 5, 3, 6 };
unsigned char keycfg_rows_joystick_e[] = { 0, 1, 2, 3 };
#if defined(REGION_JAPAN)
char keycfg_rows_analog[] = { 0, 1, 2, 3, 4, 6 };
#else
char keycfg_rows_analog[] = { 0, 1, 2, 3, 6 };
#endif

/* keycfg's .bss, 0x800B97E8-0x800B9870: the buttons' screen points (x, y
   pairs) and the bindings saved on entry. */
static DVECTOR keycfg_btn_screen[22];
static unsigned short keycfg_binds_saved[24];

/* keycfg's .sbss, 0x800B7AE0-0x800B7B90. */
static unsigned char keycfg_item;
static unsigned char keycfg_row;
static unsigned char keycfg_row_count;
static unsigned char keycfg_val;
static char keycfg_val_count;
static unsigned char keycfg_row_moved;
static int keycfg_calib_stage;
static int keycfg_pad_type;
static char keycfg_calib_needed;
static unsigned char keycfg_type;
static int keycfg_type_count;
static unsigned char keycfg_mode;
static unsigned char keycfg_response;
static unsigned char keycfg_vibration;
static unsigned char keycfg_yaw_type;
static unsigned char keycfg_val_moved;
static unsigned short *keycfg_preset;
static unsigned char *keycfg_axis_preset;
static char *keycfg_label_pos;
static char *keycfg_label_pos_edit;
static char *keycfg_btn_points;
static int keycfg_custom_btn;
static int keycfg_custom_row;
static int keycfg_custom_edit;
static int keycfg_custom_sel;
static int keycfg_custom_nsel;
static char *keycfg_custom_table;
static unsigned short *keycfg_binds;
static unsigned char *keycfg_axes;
static unsigned char *keycfg_calib_tbl;
static unsigned char *keycfg_btn_bit;
static unsigned char keycfg_btn_count;
static unsigned char keycfg_axes_saved[4]; /* the analog axes saved with the bindings */
static int keycfg_line_y;
static void *keycfg_rows;
/* Stick calibration, per axis: the middle, highest and lowest reading. */
static unsigned char keycfg_calib_mid[4];
static unsigned char keycfg_calib_max[4];
static unsigned char keycfg_calib_min[4];
/* Rotations of the pad model and of its two sticks. */
static SVECTOR keycfg_pad_rot;
static SVECTOR keycfg_stick1_rot;
static SVECTOR keycfg_stick2_rot;
/* ALIAS: keycfg_axes_saved under a second assembler name for its indexed
   accesses, which ASPSX expands through $at: maspsx takes any access of a
   small static it knows by name for a $gp one and puts a load-delay nop
   before it that retail does not have. */
__asm__(".set keycfg_axes_saved_at, keycfg_axes_saved");
PART_NAME(unsigned char, keycfg_axes_saved_at, keycfg_axes_saved);

/* Options screen (title menu entry 3): runs the sub-screen chosen by
   opt_screen (1 KEY CONFIG, 2 GAME CONFIG, 3 ADJUST SCREEN, 4 MODEL DISPLAY,
   5 MUSIC PLAYER), or the options list itself for 0. */
void opt_update(void)
{
    if (title_screen_new == 1) {
        title_screen_new = 0;
        opt_enter();
    }

    switch (opt_screen) {
    case 0:
        menu_title = 0x17;
        break;
    case 1:
        keycfg_update();
        return;
    case 2:
        gamecfg_update();
        return;
    case 3:
        opt_adjust_screen();
        return;
    case 4:
        viewer_update();
        return;
    case 5:
        sndtest_update();
        return;
    }

    opt_menu_update();
}

/* Options list: draws EXIT, KEY CONFIG, GAME CONFIG, ADJUST SCREEN and,
   when unlocked (bits 3 and 2 of byte 0x201 of save_sys_rec), MODEL DISPLAY and
   MUSIC PLAYER; moves opt_cursor and on confirm sets opt_screen to it. The
   entry under the cursor is drawn with menu_font_clut 0 (CLUT 0x7A88,
   31368), the others with 7 (0x7A8F, 31375): menu_print adds the offset to
   0x7A88. */
int opt_menu_update(void)
{
    D_800B8178 = 0x10;
    menu_font = 1;
    menu_font_prop = 1;

    if (opt_cursor == 0)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print("EXIT", 0x20, 0x20);

    if (opt_cursor == 1)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print("KEY CONFIG", 0x20, 0x40);

    if (opt_cursor == 2)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print("GAME CONFIG", 0x20, 0x60);

    if (opt_cursor == 3)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print("ADJUST SCREEN", 0x20, 0x80);

    /* MODEL DISPLAY with unlocks bit 8, which debrief_commit_records sets
       once all 16 bonus aircraft are earned (not in a free mission); MUSIC
       PLAYER with bit 4, which debrief_tally_log sets at rank 0xB or above. */
    if (save_sys_rec->unlocks & 8) {
        if (opt_cursor == 4)
            menu_font_clut = 0;
        else
            menu_font_clut = 7;
        menu_print("MODEL DISPLAY", 0x20, 0xA0);
    }
    if (save_sys_rec->unlocks & 4) {
        if (opt_cursor == 5)
            menu_font_clut = 0;
        else
            menu_font_clut = 7;
        menu_print("MUSIC PLAYER", 0x20, 0xC0);
    }

    if (title_wipe == 0) {
        int keys = pad_pressed;
        if (keys & 0x400000) {
            int st;
            int ns;
            snd_play(0, 0x54, 0x54);
            st = opt_cursor;
            ns = st + 1;
            opt_cursor = ns;
            if (!(save_sys_rec->unlocks & 8) && ns == 4)
                opt_cursor = st + 2;
            if (!(save_sys_rec->unlocks & 4) && opt_cursor == 5)
                opt_cursor = 6;
            if (opt_cursor >= 6)
                opt_cursor = 0;
        } else if (keys & 0x200000) {
            int ns;
            snd_play(0, 0x54, 0x54);
            ns = opt_cursor - 1;
            opt_cursor = ns;
            if (ns < 0)
                opt_cursor = 5;
            if (!(save_sys_rec->unlocks & 4) && opt_cursor == 5)
                opt_cursor = 4;
            if (!(save_sys_rec->unlocks & 8) && opt_cursor == 4)
                opt_cursor = 3;
        }
    }

    {
        int k2 = pad_pressed;
        if (k2 & 0x6000000) {
            int st;
            int a;
            st = opt_cursor;
            title_wipe = 2;
            a = 1;
            if (st == 0) {
                opt_cursor = 0xF;
                a = 2;
            }
            snd_play(a, 0x54, 0x54);
        } else if (k2 & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            title_wipe = 2;
            opt_cursor = 0xF;
        }
    }

    if (title_wipe == 3) {
        int st = opt_cursor;
        opt_screen_new = 1;
        opt_screen = st;
        if (st == 0xF) {
            title_screen = 0;
            title_screen_new = 1;
        }
    }
    FELL_OFF(0);
}

/* KEY CONFIG entry: clears the cursor state and reads MODE, TYPE,
   RESPONSE, VIBRATION and YAW TYPE back from the pad flags (pad_mode_flags,
   pad_opt_flags) and the current bindings, for the connected pad_type. */
void keycfg_init(void)
{
    keycfg_custom_btn = 0;
    keycfg_custom_row = 0;
    keycfg_custom_edit = 0;
    keycfg_custom_sel = 0;
    keycfg_calib_stage = 0;
    keycfg_val_moved = 0;
    keycfg_row = 0;
    keycfg_item = 0;
    keycfg_val = 0;
    keycfg_val_count = 0;
    keycfg_yaw_type = 0;
    if (pad_mode_flags & 1)
    {
        keycfg_mode = 0;
    }
    else
    {
        keycfg_mode = 1;
    }
    keycfg_select_pad();
    keycfg_type = 0;
    if (pad_type == 3 || pad_type == 4 || pad_type == 5)
    {
        if (pad_mode_flags & 4)
        {
            keycfg_type = 1;
        }
    }
    else
    {
        if (*keycfg_binds & 0x10)
        {
            keycfg_type = 1;
        }
    }
    if (pad_type == 2)
    {
        if (*(keycfg_binds + 2) & 0x80)
        {
            keycfg_type += 2;
        }
    }
    if (pad_type == 3 || pad_type == 5)
    {
        if (keycfg_axes[2] == 1)
        {
            keycfg_type += 2;
        }
        if (pad_mode_flags & 8)
        {
            keycfg_type = 4;
            keycfg_rows = &keycfg_rows_joystick_e;
            keycfg_row_count = 4;
        }
        if (pad_opt_flags & 1)
        {
            keycfg_yaw_type = 1;
        }
    }
    if (pad_type != 0)
    {
        if (pad_type == 5)
        {
            keycfg_pad_type = 3;
        }
        else
        {
            keycfg_pad_type = pad_type;
        }
    }
    keycfg_response = 1;
    if (pad_opt_flags & 2)
    {
        keycfg_response = 0;
    }
    else if (pad_opt_flags & 4)
    {
        keycfg_response = 2;
    }
    if (pad_opt_flags & 8)
    {
        GameState *p = game_state;
        keycfg_vibration = 1;
        p->flags &= ~8;
    }
    else
    {
        GameState *p = game_state;
        int v = p->flags;
        keycfg_vibration = 0;
        p->flags = v | 8;
    }
    keycfg_apply_type();
}

/* Points keycfg_binds to keycfg_rows at the tables of the connected
   pad_type (1 to 5) after zeroing the eye and target of cam_view and
   setting the eye's z to -0xAF0. */
void keycfg_select_pad(void)
{
    int state;
    char *base;
    unsigned char *b40;

    state = pad_type;
    cam_view.eye.vz = -0xAF0;
    cam_view.eye.vx = 0;
    cam_view.eye.vy = 0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;

    if (state == 1) {
        keycfg_binds = (unsigned short *)pad_cfg_digital;
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_digital;
        keycfg_btn_count = 0xE;
        keycfg_type_count = 2;
        keycfg_label_pos = keycfg_label_pos_digital;
        keycfg_label_pos_edit = keycfg_label_pos_digital;
        keycfg_btn_points = keycfg_btn_points_digital;
        keycfg_row_count = 4;
        {
            void *ptr = keycfg_rows_digital;
            keycfg_calib_needed = 0;
            keycfg_rows = ptr;
        }
    } else if (state == 2) {
        unsigned char t;

        base = (char *)pad_cfg_negcon.keys;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_axes = b40;
        t = keycfg_mode;
        keycfg_binds = (unsigned short *)base;
        keycfg_calib_tbl = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_negcon;
        keycfg_btn_count = 0xC;
        keycfg_calib_needed = 1;
        if (!t) {
            keycfg_type_count = 2;
        } else {
            keycfg_type_count = 4;
        }
        keycfg_label_pos = keycfg_label_pos_negcon;
        keycfg_label_pos_edit = keycfg_label_pos_negcon;
        keycfg_btn_points = keycfg_btn_points_negcon;
        keycfg_row_count = 5;
        keycfg_rows = keycfg_rows_negcon;
    } else if (state == 3 || state == 5) {
        int t;

        base = (char *)pad_cfg_joystick.keys;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_binds = (unsigned short *)base;
        keycfg_calib_tbl = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_joystick;
        keycfg_btn_count = 0x16;
        keycfg_calib_needed = 1;
        keycfg_type_count = 5;
        keycfg_label_pos = keycfg_label_pos_joystick;
        keycfg_label_pos_edit = keycfg_label_pos_edit_joystick;
        t = pad_mode_flags;
        keycfg_axes = b40;
        keycfg_btn_points = keycfg_btn_points_joystick;
        if (t & 8) {
            keycfg_row_count = 4;
            keycfg_rows = (void *)keycfg_rows_joystick_e;
        } else {
            if (!keycfg_mode) {
                keycfg_row_count = 5;
                keycfg_rows = (void *)keycfg_rows_joystick;
            } else {
                keycfg_row_count = 6;
                keycfg_rows = (void *)keycfg_rows_joystick_m1;
            }

        }
    } else if (state == 4) {
        base = (char *)pad_cfg_analog.keys;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_binds = (unsigned short *)base;
        keycfg_calib_tbl = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_analog;
        keycfg_btn_count = 0x16;
        keycfg_calib_needed = 1;
        keycfg_label_pos = keycfg_label_pos_analog;
        keycfg_label_pos_edit = keycfg_label_pos_analog;
        keycfg_btn_points = keycfg_btn_points_analog;
        keycfg_row_count = USA_JPN(5, 6);
        {
            void *ptr = keycfg_rows_analog;
            keycfg_axes = b40;
            keycfg_type_count = 2;
            keycfg_rows = ptr;
        }
    } else {
        return;
    }
}

/* KEY CONFIG screen (opt_screen 1): re-enters on a pad change, runs the
   stick calibration (keycfg_item 8), otherwise moves the cursor, runs the
   current row's handler, draws the pad model and every row in keycfg_rows,
   then the button labels. */
void keycfg_update(void)
{
    int mode;
    int i;

    mode = pad_type;
    if (mode == 5)
        mode = 3;

    if (mode != keycfg_pad_type && pad_type != 0)
        opt_screen_new = 1;

    if (opt_screen_new == 1) {
        opt_screen_new = 0;
        keycfg_init();
    }

    menu_title = 0x14;
    if (pad_type == 0) {
        if (frame_counter & 0x10)
            menu_print(" NO CONTROLLER", 0x60, 0xC8);
        return;
    }

    if (keycfg_item == 8) {
        menu_title = 0x1B;
        keycfg_calib_update();
        keycfg_save_record();
        return;
    }

    menu_font = 1;
    menu_font_prop = 1;
    keycfg_move_cursor();

    if ((pad_pressed & 0x8000000) && keycfg_item == 0)
        snd_play(2, 0x54, 0x54);

    switch (keycfg_item) {
    case 0:
        keycfg_exit_update();
        keycfg_exit_store();
        break;
    case 1:
        keycfg_mode_update();
        break;
    case 2:
        keycfg_type_update();
        break;
    case 5:
        keycfg_yaw_update();
        break;
    case 3:
        keycfg_response_update();
        break;
    case 4:
        keycfg_vibration_update();
        break;
    case 6:
        keycfg_custom_update();
        break;
    case 7:
        keycfg_item = 0;
        break;
    }

    keycfg_draw_pad();
    i = 0;
    menu_font = 0;
    keycfg_line_y = 0x20;

    for (; i < keycfg_row_count; i++) {
        switch (((unsigned char *)keycfg_rows)[i]) {
        case 0:
            keycfg_exit_draw();
            break;
        case 1:
            keycfg_mode_draw();
            break;
        case 2:
            keycfg_type_draw();
            break;
        case 3:
            keycfg_response_draw();
            break;
        case 4:
            keycfg_vibration_draw();
            break;
        case 5:
            keycfg_yaw_draw();
            break;
        case 6:
            keycfg_custom_draw();
            break;
        }
    }

    menu_font = 0;
    menu_font_clut = 0;
    if (keycfg_item < 6)
        keycfg_draw_labels();
    menu_font = 1;
}

/* Up/down moves keycfg_row (keycfg_row_moved), left/right keycfg_val
   (keycfg_val_moved); confirm on CUSTOM BUTTON (row kind 6) starts editing,
   cancel while editing stops it. */
void keycfg_move_cursor(void)
{
    keycfg_val_moved = 0;
    if (keycfg_custom_edit == 0) {
        if (keycfg_val != 0 && (pad_pressed & 0x800000)) {
            snd_play(0xB, 0x54, 0x54);
            keycfg_val_moved = 1;
            keycfg_val = keycfg_val - 1;
        } else if (keycfg_val < keycfg_val_count - 1 && (pad_pressed & 0x1000000)) {
            snd_play(0xB, 0x54, 0x54);
            keycfg_val_moved = 1;
            keycfg_val = keycfg_val + 1;
        }

        if (keycfg_row < keycfg_row_count - 1 && (pad_pressed & 0x400000)) {
            snd_play(0, 0x54, 0x54);
            keycfg_row_moved = 1;
            keycfg_row = keycfg_row + 1;
        } else if (keycfg_row != 0 && (pad_pressed & 0x200000)) {
            snd_play(0, 0x54, 0x54);
            keycfg_row_moved = 1;
            keycfg_row = keycfg_row - 1;
        }

        {
            unsigned char v = ((unsigned char *)keycfg_rows)[keycfg_row];
            keycfg_item = v;
            if (v == 6 && (pad_pressed & 0x2000000)) {
                snd_play(1, 0x54, 0x54);
                keycfg_custom_edit = 1;
            }
        }
    } else {
        if (pad_pressed & 0x2000000) {
            unsigned char v;

            snd_play(2, 0x54, 0x54);
            keycfg_custom_edit = 0;
            keycfg_row = keycfg_row - 1;
            v = ((unsigned char *)keycfg_rows)[keycfg_row];
            keycfg_row_moved = 1;
            keycfg_item = v;
        }
    }
}

/* Returns the action bound to button entry idx: the index of the
   keycfg_binds mask holding the entry's bit, else the stick axis action from
   keycfg_axis_action, else 0x17 (none). */
int keycfg_button_action(int idx)
{
    int i;
    int b;
    u16 *p;
    u32 mask;
    int t;

    t = keycfg_btn_bit[idx];
    p = keycfg_binds;
    mask = keycfg_btn_masks[t];

    for (i = 0; i < 0x15; i++, p++) {
        if (mask & *p)
            return i;
    }

    if (t == 0x14) {
        if (keycfg_type < 2)
            return 0x15;
        return 0x16;
    } else if (t == 0x15) {
        i = 0;
        b = 0;
    } else if (t == 0x16) {
        i = 0;
        b = 1;
    } else if (t == 0x17) {
        i = 1;
        b = 0;
    } else if (t == 0x18) {
        i = 1;
        b = 1;
    } else if (t == 0x19) {
        i = 2;
        b = 0;
    } else if (t == 0x1A) {
        i = 2;
        b = 1;
    } else if (t == 0x1B) {
        i = 3;
        b = 0;
    } else if (t == 0x1C) {
        i = 3;
        b = 1;
    } else {
        return 0x17;
    }

    return keycfg_axis_action(i, b);
}

/* Returns b plus 4, 1 (0 while bit 2 of pad_mode_flags is set), 2 or 7 for
   kinds 0 to 3 of entry i of keycfg_axes (b of 1 becomes -1 for kinds 1 and
   3), or -1 for any other kind. The unused far case keeps the compare tree:
   five cases spread over more than 50 values are not a jump table. */
int keycfg_axis_action(int i, int b)
{
    int r;

    switch (keycfg_axes[i]) {
    case 2:
        r = 2;
        break;
    case 3:
        r = 7;
        if (b == 1)
            b = -1;
        break;
    case 1:
        if (pad_mode_flags & 4) {
            r = 0;
            break;
        }
        r = 1;
        if (b == 1)
            b = -1;
        break;
    case 0:
        r = 4;
        break;
    case 0xFF: /* FAKE(dead): unused far case; keeps the compare tree (five cases over more than 50 values are not a jump table) */
    default:
        return -1;
    }
    return r + b;
}

/* Draws the label of entry idx of the current screen (pad_type) and its
   pointer: looks up the entry's text number with keycfg_button_action (0x17 when
   there is none, for 13..16, and for 0x14 while keycfg_yaw_type is 0; then only some entries are drawn, others
   return -1), adds the entry's offset from keycfg_label_pos or keycfg_label_pos_edit to the
   screen's base position, draws the text with menu_print, adds a dark
   TILE behind it and two green line TILEs (red-green when menu_font_clut is 5)
   from the entry's screen point in keycfg_btn_screen to the label. Returns the
   text number. */
int keycfg_draw_label(int idx)
{
    int x UNSET_INIT(0);
    int y UNSET_INIT(0);
    int t;
    int w;
    int lx;
    int ly;
    int j;
    int k;
    char *s;
    TILE *p;

    if (pad_type == 1) {
        x = 0xA0;
        y = 0x118;
    } else if (pad_type == 2) {
        x = 0xA0;
        y = 0x118;
    } else if (pad_type == 3 || pad_type == 5) {
        x = 0xA0;
        y = 0x17C;
    } else if (pad_type == 4) {
        x = 0xA0;
        y = 0x12C;
    }
    menu_font_prop = 1;
    t = keycfg_button_action(idx);
    if (t < 0)
        t = 0x17;
    if ((unsigned)(t - 0xD) < 2 || (unsigned)(t - 0xF) < 2)
        t = 0x17;
    if (keycfg_yaw_type == 0 && t == 0x14)
        t = 0x17;
    if (t == 0x17 && keycfg_custom_edit == 0) {
        if (pad_type == 4) {
            if ((unsigned)(idx - 0xE) >= 4)
                return -1;
        } else if (pad_type == 1 || idx < 10) {
            return -1;
        }
    }
    s = 0; /* FAKE(dead): dead store: keeps the two keycfg_custom_edit tests apart */
    if (keycfg_custom_edit == 0) {
        x += ((Pair2 *)keycfg_label_pos)[idx].x;
        y += ((Pair2 *)keycfg_label_pos)[idx].y;
    } else {
        x += ((Pair2 *)keycfg_label_pos_edit)[idx].x;
        y += ((Pair2 *)keycfg_label_pos_edit)[idx].y;
    }
    if (keycfg_mode == 0) {
        if (t == 3)
            s = "TURN_R";
        else if (t == 2)
            s = "TURN_L";
#ifndef REGION_JPN /* the first Japanese release has no TURN label */
        else if (t == 0x15)
            s = "TURN";
#endif
        else
            goto def; /* FAKE(goto): reaches the final else arm from two branches; kept from the matched draft (pass 2: kept; three copies of the default arm swap two saved registers (jump-reorg cross-jump)) */
    } else if (keycfg_yaw_type == 1) {
        if (t == 2) {
            s = keycfg_action_names[24];
            x -= 0x20;
        } else if (t == 3) {
            s = keycfg_action_names[25];
        } else if ((unsigned)(t - 6) < 2) {
            return t;
        } else {
            goto def;
        }
    } else {
    def:
        s = keycfg_action_names[t];
    }
    w = menu_print(s, x, y);

    p = menu_tile_prims[disp_buf] + menu_tile_count;
    lx = keycfg_btn_screen[idx].vx;
    ly = keycfg_btn_screen[idx].vy;
    p->x0 = x - 2;
    p->y0 = y - 4;
    p->w = w + 4;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->h = 0x14;
    p->code |= 2;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 1, p);
    menu_tile_count++;
    if (x + w < lx)
        x = x + w;
    y += 8;
    j = 0;
    k = 2;
    do {
        p = menu_tile_prims[disp_buf] + menu_tile_count;
        p->code &= ~2;
        if (menu_font_clut == 5) {
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0;
        } else {
            p->r0 = 0;
            p->g0 = 0x80;
            p->b0 = 0;
        }
        if (j == 0) {
            if (ly < y) {
                w = y - ly;
                p->x0 = lx;
                p->y0 = ly;
            } else {
                w = ly - y;
                p->x0 = lx;
                p->y0 = y;
            }
            p->w = 2;
            p->h = w;
        } else {
            if (lx < x) {
                w = x - lx;
                p->x0 = lx;
            } else {
                w = lx - x + 1;
                p->x0 = x;
            }
            p->y0 = y;
            p->w = w;
            p->h = 2;
        }
        j++;
        addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + k, p);
        menu_tile_count++;
    } while (j < 2);
    return t;
}

/* Draws the label of every button entry of the current pad (keycfg_draw_label), or the TYPE E list. */
void keycfg_draw_labels(void) {
    int i, n, j;
    int a;
    if (pad_type == 3 || pad_type == 5) {
        a = keycfg_type;
        if (a == 4) { keycfg_draw_labels_e(); return; }
        a = keycfg_item;
        if (a == 1) { i = 0xA; n = 0x16; } else { i = 2; n = 0x16; }
    } else { i = 1; n = keycfg_btn_count; }
    j = i;
    for (; j < n; j++) keycfg_draw_label(j);
}

/* TYPE E layout of the analog pad: the action of every entry as a list,
   the button glyphs and the L1, R1, L2, R2, stick and direction captions. */
void keycfg_draw_labels_e(void)
{
    int i;
    char **pt;
    short *pb;
    short *ps1;
    short *ps2;
    intptr_t a0; /* the action's index, then its name */
    int a1;
    int a2;

    i = 0;
    pt = keycfg_action_names;
    pb = keycfg_e_list_pos;
    ps2 = pb + 1;
    ps1 = pb;

    for (; i < 0x16; i++) {
        a0 = keycfg_button_action(i);
        if (a0 < 0)
            a0 = 0x17;
        a1 = *ps1 + 0xA0;
        a2 = *ps2 + 0x118;
        if (keycfg_mode != 0) {
            a0 = (intptr_t)pt[a0];
        } else if (a0 == 3) {
            a0 = (intptr_t)"TURN_R";
        } else if (a0 == 2) {
            a0 = (intptr_t)"TURN_L";
        } else if ((unsigned)(a0 - 6) < 2) {
            a0 = (intptr_t)"NO USE";
        } else {
            a0 = (intptr_t)pt[a0];
        }
        menu_print((char *)a0, a1, a2);
        ps2 += 2;
        ps1 += 2;
    }

    menu_draw_button(0, 1, 0x3C, 0x110);
    menu_draw_button(1, 1, 0xC8, 0x110);
    menu_draw_button(2, 1, 0xC8, 0x128);
    menu_draw_button(3, 1, 0xC8, 0x158);
    menu_draw_button(4, 1, 0xC8, 0x140);
    menu_draw_button(5, 1, 0xC8, 0x170);

    menu_font_clut = 6;
    menu_font = 1;
    menu_print("+", 0xF0, 0xB8);
    menu_print("+", 0x50, 0xB8);
    menu_print("+", 0x9A, 0xE8);
    menu_font = 0;
    menu_print("L1", 0x3C, 0x130);
    menu_print("R1", 0x3C, 0x148);
    menu_print("L2", 0x3C, 0x160);
    menu_print("R2", 0x3C, 0x178);
    menu_print("Left Stick", 0x14, 0xE8);
    menu_print("Right Stick", 0xF0, 0xE8);
    menu_print("Directional\nButton", 0x8C, 0xA0);
    menu_font_clut = 0;
}

/* EXIT row: one value; stores the settings into the options record each frame. */
void keycfg_exit_store(void) {
    keycfg_val_count = 1;
    keycfg_val = 0;
    keycfg_save_record();
    MENU_CAPTION(keycfg_captions[0]);
}

/* Draws the EXIT row. */
void keycfg_exit_draw(void) { if (keycfg_item == 0) menu_font_clut = 0; else menu_font_clut = 7; menu_print("EXIT", 0x20, keycfg_line_y); keycfg_line_y += 0x18; }

/* MODE row: two values, starting at keycfg_mode. */
void keycfg_mode_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_mode; }

/* MODE row: takes the value as keycfg_mode (bit 0 of pad_mode_flags set for 0) and reapplies the bindings. */
void keycfg_mode_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_mode_enter();
        keycfg_row_moved = 0;
    }
    keycfg_mode = keycfg_val;
    if (pad_type == 2) {
        if (keycfg_val == 0) {
            keycfg_type_count = pad_type;
        } else {
            keycfg_type_count = 4;
        }
    }
    if (keycfg_mode == 0) {
        pad_mode_flags |= 1;
        MENU_CAPTION(keycfg_captions[1]);
    } else {
        pad_mode_flags &= ~1;
        MENU_CAPTION(keycfg_captions[2]);
    }
    keycfg_apply_mode();
    keycfg_apply_type();
}

/* The MODE row's two values. */
char *keycfg_mode_names[] = {
    "NOVICE",
    "EXPERT",
};

/* Draws the MODE row with its two choices (keycfg_mode_names), the current one highlighted. */
void keycfg_mode_draw(void) {
    if (keycfg_item == 1) menu_font_clut = 0; else menu_font_clut = 7;
    menu_print("MODE", 0x20, keycfg_line_y);
    if (pad_mode_flags & 1) {
        menu_font_clut = 0;
        menu_print(keycfg_mode_names[0], 0x78, keycfg_line_y);
        menu_font_clut = 7;
        menu_print(keycfg_mode_names[1], 0xB8, keycfg_line_y);
    } else {
        menu_font_clut = 7;
        menu_print(keycfg_mode_names[0], 0x78, keycfg_line_y);
        menu_font_clut = 0;
        menu_print(keycfg_mode_names[1], 0xB8, keycfg_line_y);
    }
    keycfg_line_y += 0x18;
}

/* TYPE row: keycfg_type_count values, starting at keycfg_type. */
void keycfg_type_enter(void) { unsigned a = keycfg_type_count; keycfg_val_count = a; if (keycfg_type >= (a & 0xFF)) keycfg_type = a - 1; keycfg_val = keycfg_type; }

/* TYPE row: takes the value as keycfg_type and applies its preset; on the
   analog pad, saves the bindings on moving to TYPE E and restores them on
   moving back, and on moving between B and C swaps button bits 6-13 with
   their mirrors (0x13 - bit) in every binding. */
void keycfg_type_update(void)
{
    int i;
    int j;
    unsigned short h;

    if (keycfg_row_moved == 1) {
        keycfg_type_enter();
        keycfg_row_moved = 0;
    }

    if ((pad_type == 3 || pad_type == 5) && keycfg_val_moved == 1) {
        if (keycfg_val == 4 && (pad_pressed & 0x1000000)) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds_saved[i] = keycfg_binds[i];
            for (i = 0; i < 4; i++)
                keycfg_axes_saved_at[i] = keycfg_axes[i];
        } else if (keycfg_val == 3 && (pad_pressed & 0x800000)) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds[i] = keycfg_binds_saved[i];
            for (i = 0; i < 4; i++)
                keycfg_axes[i] = keycfg_axes_saved_at[i];
        }

        if ((keycfg_val == 2 && (pad_pressed & 0x1000000)) ||
            (keycfg_val == 1 && (pad_pressed & 0x800000))) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds_saved[i] = keycfg_binds[i];

            for (i = 0; i < 0x15; i++) {
                for (j = 6; j < 0xA; j++) {
                    h = keycfg_binds_saved[i];
                    if (h & keycfg_btn_masks[j]) {
                        if ((h & keycfg_btn_masks[0x13 - j]) == 0)
                            keycfg_binds[i] &= ~keycfg_btn_masks[j];
                        keycfg_binds[i] |= keycfg_btn_masks[0x13 - j];
                    }
                }
                for (j = 0xA; j < 0xE; j++) {
                    h = keycfg_binds_saved[i];
                    if (h & keycfg_btn_masks[j]) {
                        if ((h & keycfg_btn_masks[0x13 - j]) == 0)
                            keycfg_binds[i] &= ~keycfg_btn_masks[j];
                        keycfg_binds[i] |= keycfg_btn_masks[0x13 - j];
                    }
                }
            }
        }
    }

#ifdef HAS_CAPTION
    if (pad_type == 3 && keycfg_type >= 2)
        MENU_CAPTION(keycfg_captions[5 + keycfg_type]);
    else if (pad_type == 5)
        MENU_CAPTION(keycfg_captions[9]);
    else
        MENU_CAPTION(keycfg_captions[3 + keycfg_type]);
#endif

    keycfg_type = keycfg_val;
    if (pad_type == 3 || pad_type == 5) {
        if (keycfg_type == 4)
            pad_mode_flags |= 8;
        else
            pad_mode_flags &= ~8;
    }

    keycfg_apply_type();
}

/* The TYPE row's values. */
char *keycfg_type_names[5] = {
    "A",
    "B",
    "C",
    "D",
    "E",
};

/* Draws the list of entries, highlighting the current one. */
void keycfg_type_draw(void) {
    int i;
    if (keycfg_item == 2) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }
    menu_print("TYPE", 0x20, keycfg_line_y);
    for (i = 0; i < keycfg_type_count; i++) {
        if (keycfg_type == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        if (pad_type == 3 || pad_type == 5) {
            menu_print(keycfg_type_names[i], 0x78 + i * 0x18, keycfg_line_y);
        } else {
            menu_print(keycfg_type_names[i], 0x78 + i * 0x30, keycfg_line_y);
        }
    }
    keycfg_line_y += 0x18;
}

/* RESPONSE row: three values, starting at keycfg_response. */
void keycfg_response_enter(void) { keycfg_val_count = 3; keycfg_val = keycfg_response; }

/* Latches keycfg_val into keycfg_response and sets bits 1 and 2 of pad_opt_flags
   from it. Returns nothing but is not void, as title_ending_update. */
int keycfg_response_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_response_enter();
        keycfg_row_moved = 0;
    }
    keycfg_response = keycfg_val;
    pad_opt_flags &= ~6;
    MENU_CAPTION(keycfg_captions[11 + keycfg_response]);
    if (keycfg_response == 0) {
        pad_opt_flags &= ~4;
        pad_opt_flags |= 2;
    } else if (keycfg_response == 1) {
        pad_opt_flags &= ~6;
    } else if (keycfg_response == 2) {
        pad_opt_flags &= ~2;
        pad_opt_flags |= 4;
    }
    FELL_OFF(0);
}

/* The RESPONSE row's values. */
char *keycfg_response_names[3] = {
    "QUICK",
    "NORMAL",
    "SLOW",
};

/* Draws the RESPONSE row (QUICK, NORMAL, SLOW), the current one highlighted. */
void keycfg_response_draw(void)
{
    int i;

    if (keycfg_item == 3) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print("RESPONSE", 0x20, keycfg_line_y);

    for (i = 0; i < 3; i++) {
        if (keycfg_response == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_response_names[i], 0x78 + i * 0x40, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* VIBRATION row: two values, starting at keycfg_vibration. */
void keycfg_vibration_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_vibration; }

/* VIBRATION row: takes the value as keycfg_vibration (ON 0, OFF 1; OFF sets
   bit 3 of pad_opt_flags and clears bit 3 of game_state's flags), and pulses the
   motor when switched back on. */
void keycfg_vibration_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_vibration_enter();
        keycfg_row_moved = 0;
    }
    keycfg_vibration = keycfg_val;
    if ((pad_pressed & 0x800000) && (pad_opt_flags & 8)) {
        pad_vib_start(1, 0x10);
    }
    MENU_CAPTION(keycfg_captions[14 + keycfg_vibration]);
    if (keycfg_vibration == 0) {
        int *q = &game_state->flags;
        int t = *q;
        pad_opt_flags &= ~8;
        *q = t | 8;
    } else {
        pad_opt_flags |= 8;
        game_state->flags &= ~8;
    }
}

/* The VIBRATION row's values. */
char *keycfg_vibration_names[] = {
    "ON",
    "OFF",
};

/* Draws the label "VIBRATION" and the two strings of keycfg_vibration_names, the one
 * selected by keycfg_vibration in colour 0 and the other in colour 7, then
 * advances the line position keycfg_line_y. */
void keycfg_vibration_draw(void)
{
    int i;

    if (keycfg_item == 4) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print("VIBRATION", 0x20, keycfg_line_y);

    for (i = 0; i < 2; i++) {
        if (keycfg_vibration == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_vibration_names[i], i * 0x40 + 0x78, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* YAW TYPE row: two values, starting at keycfg_yaw_type. */
void keycfg_yaw_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_yaw_type; }

/* YAW TYPE row: takes the value as keycfg_yaw_type (bit 0 of pad_opt_flags) and reapplies the preset. */
void keycfg_yaw_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_yaw_enter();
        keycfg_row_moved = 0;
    }
    keycfg_yaw_type = keycfg_val;
    if (keycfg_val == 0) {
        pad_opt_flags &= ~1;
#ifdef REGION_JAPAN
        /* Japan shows the first TYPE caption here. */
        MENU_CAPTION(keycfg_captions[3]);
#else
        MENU_CAPTION(keycfg_captions[17]);
#endif
    } else {
        pad_opt_flags |= 1;
        MENU_CAPTION(keycfg_captions[10]);
    }
    keycfg_apply_type();
}

/* The YAW TYPE row's values, then the custom key lists, the calibration defaults and the pad pictures' button lists. */
char *keycfg_yaw_names[] = {
    "NORMAL",
    "SHIFT",
};
int keycfg_custom_btns_digital[5] = { 6, 9, 7, 8, 1 };
int keycfg_custom_btns_negcon[14] = {
    9, 0xA, 8, 7, 5, 6, 3, 2,
    7, 6, 4, 5, 8, 9,
};
int keycfg_custom_btns_joystick[7] = { 3, 2, 7, 6, 4, 8, 9 };
int keycfg_custom_btns_joystick2[7] = { 3, 2, 7, 6, 4, 5, 8 };
int keycfg_custom_btns_analog[5] = { 5, 3, 2, 4, 1 };
u8 keycfg_calib_defaults_negcon[16] = {
    0, 0, 0xFF, 0, 0x40, 0x80, 0xBF, 0x10,
    0, 0, 0xFF, 0, 0, 0, 0xFF,
};
u8 keycfg_calib_defaults_joystick[16] = {
    0x30, 0x7F, 0xCF, 0x10, 0x30, 0x7F, 0xCF, 0x10,
    0x30, 0x7F, 0xCF, 0x10, 0x30, 0x7F, 0xCF, 0x10,
};
u8 keycfg_calib_defaults_analog[16] = {
    0x30, 0x7F, 0xCF, 0x20, 0x30, 0x7F, 0xCF, 0x20,
    0x30, 0x7F, 0xCF, 0x20, 0x30, 0x7F, 0xCF, 0x20,
};
unsigned char keycfg_negcon_btns_a[] = { 1, 2, 3, 4, 9, 0x0B };
unsigned char keycfg_negcon_btns_b[] = { 5, 6, 7, 8, 0x0A };
unsigned char keycfg_joystick_body_btns[12] = {
    0, 1, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11,
};
unsigned char keycfg_joystick_stick2_btns[] = { 6, 7, 8, 9 };
unsigned char keycfg_joystick_stick1_btns[] = { 2, 3, 4, 5, 0x12, 0x13, 0x14, 0x15 };
unsigned char keycfg_analog_body_btns[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0x12, 0x13, 0x14, 0x15,
};
unsigned char keycfg_analog_rstick_btns[] = { 0x0E, 0x0F, 0x10, 0x11 };
unsigned char keycfg_analog_lstick_btns[] = { 0x0A, 0x0B, 0x0C, 0x0D };

/* Draws the label "YAW TYPE" and the two strings of keycfg_yaw_names, the one
 * selected by keycfg_yaw_type in colour 0 and the other in colour 7, then
 * advances the line position keycfg_line_y. */
void keycfg_yaw_draw(void) {
    int i;

    if (keycfg_item == 5) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print("YAW TYPE", 0x20, keycfg_line_y);
    for (i = 0; i < 2; i++) {
        if (keycfg_yaw_type == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_yaw_names[i], i * 0x40 + 0x78, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* Loads the preset bindings of keycfg_type (and keycfg_mode) for the
   current pad_type into keycfg_binds and the pad's stick tables. For pad
   type 2 in mode 0, Europe first takes 2 off a keycfg_type of 2 or more. */
void keycfg_apply_type(void)
{
    int i;

    if (pad_type == 1) {
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_digital_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_digital + 21 * keycfg_type;
        for (i = 0; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    else if (pad_type == 2) {
#ifdef REGION_EUROPE
        if (keycfg_mode == 0 && keycfg_type >= 2)
            keycfg_type -= 2;
#endif
        for (i = 0; i < 4; i++) {
            unsigned char *p = keycfg_axis_presets_negcon + 4 * keycfg_type;
            pad_cfg_negcon.axes[i] = p[i];
        }
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_negcon_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_negcon + 21 * keycfg_type;
        for (i = 0; i < 4; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 6; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    else if (pad_type == 3 || pad_type == 5) {
        keycfg_preset = keycfg_presets_joystick + 21 * keycfg_type;
        if (keycfg_mode == 1)
            keycfg_axis_preset = keycfg_axis_presets_joystick_m1 + 4 * keycfg_type;
        else
            keycfg_axis_preset = keycfg_axis_presets_joystick + 4 * keycfg_type;
        for (i = 0; i < 4; i++)
            pad_cfg_joystick.axes[i] = keycfg_axis_preset[i];
        if (keycfg_type == 1 || keycfg_type == 3)
            pad_mode_flags |= 4;
        else
            pad_mode_flags &= ~4;
        if (keycfg_type == 4) {
            for (i = 0; i < 21; i++)
                keycfg_binds[i] = keycfg_preset[i];
            keycfg_row_count = 4;
            keycfg_rows = keycfg_rows_joystick_e;
        }
        else if (keycfg_mode == 1) {
            unsigned short *src = keycfg_preset;
            unsigned short *dst = keycfg_binds;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            if (pad_opt_flags & 1)
                dst[20] = src[20];
            else
                dst[20] = 0;
            keycfg_row_count = 6;
            keycfg_rows = keycfg_rows_joystick_m1;
        }
        else {
            unsigned short *src = keycfg_preset;
            unsigned short *dst = keycfg_binds;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            dst[20] = 0;
            keycfg_row_count = 5;
            keycfg_rows = keycfg_rows_joystick;
        }
    }
    else if (pad_type == 4) {
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_analog_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_analog + 21 * keycfg_type;
        keycfg_axis_preset = keycfg_axis_presets_analog + 4 * keycfg_type;
        for (i = 0; i < 4; i++)
            pad_cfg_analog.axes[i] = keycfg_axis_preset[i];
        if (keycfg_type == 1 || keycfg_type == 3)
            pad_mode_flags |= 4;
        else
            pad_mode_flags &= ~4;
        for (i = 0; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
}

/* Copies entries of the constant tables at keycfg_presets_digital..keycfg_presets_analog_m1 into the
 * work areas at pad_cfg_negcon.keys, pad_cfg_joystick.keys[6] and pad_cfg_analog.keys[6], choosing the tables
 * by keycfg_mode and by flag bits (Europe tests the bit of pad_cfg_negcon.keys[2] only in
 * mode 1). */
void keycfg_apply_mode(void)
{
    int i;
    int type;
    int f;
    int mask;
    u16 m, n;
    u8 *bp;

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_digital_m1;
    else
        keycfg_preset = keycfg_presets_digital;

    for (i = 6; i < 8; i++)
        pad_cfg_digital[i] = keycfg_preset[i];

    m = pad_cfg_negcon.keys[0] & 0x10;
#ifdef REGION_EUROPE
    type = (m != 0);
    if (keycfg_mode == 1 && (pad_cfg_negcon.keys[2] & 0x80))
        type += 2;
#else
    n = pad_cfg_negcon.keys[2] & 0x80;
    type = (m != 0);
    if (n)
        type += 2;
#endif

    for (i = 0, bp = keycfg_axis_presets_negcon, bp += type * 4; i < 4; i++)
        pad_cfg_negcon.axes[i] = bp[i];

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_negcon_m1 + type * 21;
    else
        keycfg_preset = keycfg_presets_negcon + type * 21;

    for (i = 0; i < 4; i++)
        pad_cfg_negcon.keys[i] = keycfg_preset[i];

    for (i = 6; i < 8; i++)
        pad_cfg_negcon.keys[i] = keycfg_preset[i];

    f = pad_mode_flags;
    mask = f & 4;
    type = (mask != 0);
    if (pad_cfg_joystick.axes[2] == 1)
        type += 2;
    mask = f & 8;
    if (mask)
        type = 4;

    if (keycfg_mode == 1)
        keycfg_axis_preset = keycfg_axis_presets_joystick_m1 + type * 4;
    else
        keycfg_axis_preset = keycfg_axis_presets_joystick + type * 4;

    for (i = 0; i < 4; i++)
        pad_cfg_joystick.axes[i] = keycfg_axis_preset[i];

    keycfg_preset = keycfg_presets_joystick + type * 21;

    for (i = 6; i < 8; i++)
        pad_cfg_joystick.keys[i] = keycfg_preset[i];

    if (keycfg_mode == 0 && (pad_opt_flags & 1))
        pad_cfg_joystick.keys[20] = keycfg_preset[20];
    else
        pad_cfg_joystick.keys[20] = 0;

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_analog_m1;
    else
        keycfg_preset = keycfg_presets_analog;

    for (i = 6; i < 8; i++)
        pad_cfg_analog.keys[i] = keycfg_preset[i];
}

/* CUSTOM BUTTON choices for pad_type 1. */
void keycfg_custom_set1(void) { keycfg_custom_nsel = 10; keycfg_custom_table = keycfg_custom_tbl_digital; keycfg_custom_btn = 1; }

/* CUSTOM BUTTON choices for pad_type 2. */
void keycfg_custom_set2(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_negcon; keycfg_custom_btn = 9; }

/* CUSTOM BUTTON choices for pad_type 3 and 5. */
void keycfg_custom_set3(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_joystick; keycfg_custom_btn = 6; }

/* CUSTOM BUTTON choices for pad_type 4. */
void keycfg_custom_set4(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_analog; keycfg_custom_btn = 1; }

/* CUSTOM BUTTON row: one value; picks the choice table for pad_type. Returns nothing but is not void. */
int keycfg_custom_enter(void) {
    keycfg_val_count = 1;
    keycfg_val = 0;
    keycfg_custom_row = 0;
    switch (pad_type) {
    case 1:
        keycfg_custom_set1();
        break;
    case 2:
        keycfg_custom_set2();
        break;
    case 3:
    case 5:
        keycfg_custom_set3();
        break;
    case 4:
        keycfg_custom_set4();
        break;
    case 0:
        break;
    }
    FELL_OFF(0);
}

/* List menu step: rows chosen by pad_type, up/down moves the row,
   left/right the row's setting, whose bit is moved between the keycfg_binds
   masks; then keycfg_draw_label runs for each row, flagged for the current one.
   France and Germany also print a caption: the chosen action's, or
   keycfg_captions[16] outside editing. */
void keycfg_custom_update(void)
{
    int i;
    int n UNSET_INIT(0);
    int v3;
    int *p UNSET_INIT(0);
    int r;
    int k;
    int m;
    int val;

    if (keycfg_row_moved == 1) {
        keycfg_custom_enter();
        keycfg_row_moved = 0;
    }
    if (keycfg_custom_edit == 0) {
        MENU_CAPTION(keycfg_captions[16]);
        return;
    }
    if (pad_type == 1) {
        p = keycfg_custom_btns_digital;
        n = 5;
    } else if (pad_type == 2) {
        p = keycfg_custom_btns_negcon;
        n = 6;
        if (pad_analog[0][0] > 0x50)
            pad_buttons[0] |= 0x4000;
        if (pad_analog[0][3] > 0x50)
            pad_buttons[0] |= 0x8000;
    } else if (pad_type == 3 || pad_type == 5) {
        if (keycfg_type < 2) {
            p = keycfg_custom_btns_joystick;
            n = 7;
        } else {
            p = keycfg_custom_btns_joystick2;
            n = 7;
        }
    } else if (pad_type == 4) {
        p = keycfg_custom_btns_analog;
        n = 5;
    }
    menu_font = 0;
    i = 0;
    if ((pad_pressed & 0x40000000) ||
        ((pad_held & 0x10000000) && (pad_pressed & 0x20000000) && pad_type == 2)) {
        for (; i < 0x15; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    if (pad_repeat & 0x400000) {
        snd_play(0, 0x54, 0x54);
        keycfg_custom_row++;
    } else if (pad_repeat & 0x200000) {
        snd_play(0, 0x54, 0x54);
        keycfg_custom_row--;
    }
    if (keycfg_custom_row >= n)
        keycfg_custom_row = 0;
    if (keycfg_custom_row < 0)
        keycfg_custom_row = n - 1;
    keycfg_custom_btn = p[keycfg_custom_row];
    v3 = keycfg_btn_bit[keycfg_custom_btn];
    i = 0;
    m = keycfg_button_action(keycfg_custom_btn);
    for (; i < keycfg_custom_nsel; i++) {
        if (m == ((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + i]) {
            keycfg_custom_sel = i;
            break;
        }
    }
    for (i = 0; i < keycfg_custom_nsel; i++) {
        if (((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + i] == 0x17)
            break;
    }
    if (pad_repeat & 0x1000000) {
        snd_play(0xB, 0x54, 0x54);
        keycfg_custom_sel++;
    } else if (pad_repeat & 0x800000) {
        snd_play(0xB, 0x54, 0x54);
        keycfg_custom_sel--;
    }
    if (i < keycfg_custom_sel)
        keycfg_custom_sel = 0;
    if (keycfg_custom_sel < 0)
        keycfg_custom_sel = i;
    val = ((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + keycfg_custom_sel];
    for (r = 0; r < 0x15; r++) {
        if (keycfg_binds[r] & keycfg_btn_masks[v3])
            keycfg_binds[r] &= ~keycfg_btn_masks[v3];
    }
    if (val != 0x17)
        keycfg_binds[val] |= keycfg_btn_masks[v3];
    for (i = 0; i < n; i++) {
        k = p[i];
        if (keycfg_custom_btn == k)
            menu_font_clut = 5;
        else
            menu_font = 0;
        keycfg_draw_label(k);
        menu_font = 0;
        menu_font_clut = 0;
    }
    MENU_CAPTION(keycfg_action_captions[val]);
}

/* In mode 6, passes strings to menu_print (chosen by keycfg_custom_edit and
   pad_type) and adds a semi-transparent black tile; then one more
   string at keycfg_line_y, which advances by 0x18. */
void keycfg_custom_draw(void)
{
    TILE *t;
    if (keycfg_item == 6) {
        menu_font_clut = 0;
        menu_font = 0;
        if (keycfg_custom_edit == 0) {
            menu_print("Enter: Press Start Button", 0xA0, keycfg_line_y + 8);
        } else {
            menu_print("Exit: Press Start Button", 0xA0, keycfg_line_y + 8);
            if (pad_type == 2)
                menu_print("Default: Press L + R Button", 0xA0, 0x184);
            else
                menu_print("Default: Press Select Button", 0xA0, 0x184);
            t = menu_tile_prims[disp_buf] + menu_tile_count;
            t->x0 = 0xA0;
            t->y0 = 0x184;
            t->w = 0xA0;
            t->r0 = 0; t->g0 = 0; t->b0 = 0;
            t->h = 0xC;
            t->code |= 2;
            addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 1, t);
            menu_tile_count++;
        }
    } else {
        menu_font_clut = 7;
    }
    menu_print("CUSTOM BUTTON", 0x20, keycfg_line_y);
    keycfg_line_y += 0x18;
}

/* Flags the stick calibration as needed (keycfg_calib_needed). */
void keycfg_request_calib(void) { keycfg_calib_needed = 1; }

/* Writes the default bindings, stick tables and calibration of every pad
   type into options record p (offsets 0x218-0x350). */
void keycfg_record_defaults(SaveSys *p)
{
    int i;
    u16 *s1, *s2, *s3, *s4;
    u8 *sA, *sB, *sC;
    u8 *pA, *pB, *pC;
    u8 *row, *d1, *d2, *d3, *end;
    u8 c;

    i = 0;
    s1 = keycfg_presets_analog;
    s2 = keycfg_presets_joystick;
    s3 = keycfg_presets_negcon;
    s4 = keycfg_presets_digital;
    for (; i < 0x15; i++) {
        p->keys_digital[i] = *s4++;
        p->keys_negcon[i] = *s3++;
        p->keys_joystick[i] = *s2++;
        p->keys_analog[i] = *s1++;
    }

    i = 0;
    for (; i < 4; i++) {
        p->axes_negcon[i] = keycfg_axis_presets_negcon[i];
        p->axes_joystick[i] = keycfg_axis_presets_joystick[i];
        p->axes_analog[i] = keycfg_axis_presets_analog[i];
    }

    i = 0;
    sA = keycfg_calib_defaults_analog;
    sB = keycfg_calib_defaults_joystick;
    sC = keycfg_calib_defaults_negcon;
    row = (u8 *)p; /* the record, a row of four further on each pass */
    do {
        d3 = ((SaveSys *)row)->calib_analog;
        pA = sA;
        d2 = ((SaveSys *)row)->calib_joystick;
        pB = sB;
        d1 = ((SaveSys *)row)->calib_negcon;
        pC = sC;
        end = &((SaveSys *)row)->calib_analog[4];
        do {
            c = *pC++;
            *d1 = c;
            c = *pB++;
            d1++;
            *d2 = c;
            c = *pA++;
            *d3 = c;
            d3++;
            d2++;
        } while ((intptr_t)d3 < (intptr_t)end);
        sA += 4;
        sB += 4;
        sC += 4;
        i++;
        row += 4;
    } while (i < 4);

    p->pad_mode = 1;
    p->pad_opts = 0;
}

/* Copies the input tables (21 halfwords each, and 4-byte rows) into the
 * record at save_sys_rec, choosing between two sources by bit 3 of pad_mode_flags. */
void keycfg_save_record(void)
{
    SaveSys *r;
    int flag, i, j;
    intptr_t k;
    u8 *q;
    u8 *src0, *src1, *src2;
    u8 *r0, *r1, *r2;

    r = save_sys_rec;
    flag = pad_mode_flags & 8;
    r->pad_mode = pad_mode_flags;
    r->pad_opts = pad_opt_flags;

    for (i = 0; i < 21; i++) {
        r->keys_digital[i] = pad_cfg_digital[i];
        r->keys_negcon[i] = pad_cfg_negcon.keys[i];
        if (flag != 0) {
            r->keys_joystick[i] = keycfg_binds_saved[i];
        } else {
            r->keys_joystick[i] = pad_cfg_joystick.keys[i];
        }
        r->keys_analog[i] = pad_cfg_analog.keys[i];
    }

    for (i = 0; i < 4; i++) {
        save_sys_rec->axes_negcon[i] = pad_cfg_negcon.axes[i];
        if (pad_mode_flags & 8) {
            save_sys_rec->axes_joystick[i] = keycfg_axes_saved_at[i];
        } else {
            save_sys_rec->axes_joystick[i] = pad_cfg_joystick.axes[i];
        }
        save_sys_rec->axes_analog[i] = pad_cfg_analog.axes[i];
    }

    i = 0;
    src0 = pad_cfg_analog.calib[0];
    src1 = pad_cfg_joystick.calib[0];
    src2 = pad_cfg_negcon.calib[0];
    for (; i < 4; i++) {
        j = 0;
        k = i * 4;
        r0 = src0;
        r1 = src1;
        r2 = src2;
        for (; j < 4; j++) {
            q = (u8 *)(k + (intptr_t)save_sys_rec + 0x2A4);
            q[j] = *r2++;
            q = (u8 *)(k + (intptr_t)save_sys_rec + 0x2F8);
            q[j] = *r1++;
            q = (u8 *)(k + (intptr_t)save_sys_rec + 0x34C);
            q[j] = *r0++;
        }
        src0 += 4;
        src1 += 4;
        src2 += 4;
    }
}

/* Reads the bindings, flags and calibration back from the options record
   at save_sys_rec into the per-pad tables; the reverse of keycfg_save_record. */
void keycfg_load_record(void)
{
    unsigned short *out;
    unsigned short *d1;
    unsigned short *d2;
    unsigned short *d3;
    unsigned short *d4;
    unsigned short *p;
    unsigned short *pend;
    SaveSys *base;
    int flags;
    int x;
    int mask;
    int k;
    unsigned char *q;
    int i;
    int j;
    intptr_t off;
    unsigned char *s1;
    unsigned char *s2;
    unsigned char *s3;
    unsigned char *a1;
    unsigned char *a2;
    unsigned char *a3;

    out = pad_cfg_analog.keys;
    k = 0;
    d1 = pad_cfg_joystick.keys;
    d2 = keycfg_binds_saved;
    d3 = pad_cfg_negcon.keys;
    d4 = pad_cfg_digital;
    base = save_sys_rec;
    flags = base->pad_mode;
    x = base->pad_opts;
    p = (unsigned short *)base;
    pend = out + 21;

    mask = flags & 8;
    pad_mode_flags = flags;
    pad_opt_flags = x;

top:
    {
        *d4 = p[0x110];
        *d3 = p[0x130];
        if (mask) {
            *d2 = p[0x15A];
            *d1 = *(unsigned short *)(keycfg_presets_joystick_e + k);
        } else {
            *d1 = p[0x15A];
        }
        *out = p[0x184];
        p++;
        k += 2;
        d1++;
        d2++;
        d3++;
        out++;
        d4++;
    }
    if ((intptr_t)out < (intptr_t)pend) goto top; /* FAKE(goto): an unoptimised loop; as a do-while the record pointer is reduced to one at +776 and the test is unsigned, as a for with a counter the counter stays */

    i = 0;
    q = pad_cfg_joystick.axes;
    do {
        pad_cfg_negcon.axes[i] = save_sys_rec->axes_negcon[i];
        if (pad_mode_flags & 8) {
            keycfg_axes_saved_at[i] = save_sys_rec->axes_joystick[i];
            if (pad_mode_flags & 1)
                *q = keycfg_axis_preset_joystick_e[i];
            else
                *q = keycfg_axis_preset_joystick_e_m1[i];
        } else {
            *q = save_sys_rec->axes_joystick[i];
        }
        pad_cfg_analog.axes[i] = save_sys_rec->axes_analog[i];
        q++;
        i++;
    } while (i < 4);

    i = 0;
    s1 = pad_cfg_analog.calib[0];
    s2 = pad_cfg_joystick.calib[0];
    s3 = pad_cfg_negcon.calib[0];
    do {
        j = 0;
        off = i << 2;
        a3 = s1;
        a2 = s2;
        a1 = s3;
        do {
            *a1 = *((unsigned char *)(off + (intptr_t)save_sys_rec) + j + 0x2A4);
            a1++;
            *a2 = *((unsigned char *)(off + (intptr_t)save_sys_rec) + j + 0x2F8);
            a2++;
            *a3 = *((unsigned char *)(off + (intptr_t)save_sys_rec) + j + 0x34C);
            a3++;
            j++;
        } while (j < 4);
        s1 += 4;
        s2 += 4;
        s3 += 4;
        i++;
    } while (i < 4);
}

/* Runs the stick calibration and returns 1 while it is needed on a pad with sticks (pad_type 2 to 5), else 0. */
int keycfg_calib_if_needed(void) {
    if (keycfg_calib_needed == 1) {
        int v = pad_type;
        if ((unsigned)(v - 2) < 2 || (unsigned)(v - 4) < 2) {
            keycfg_calib_update();
            return 1;
        }
    }
    return 0;
}

/* EXIT row: no values. */
void keycfg_exit_enter(void) { keycfg_val_count = 0; }

/* EXIT row: confirm or cancel leaves, through the stick calibration first
   when it is needed and the pad has sticks; on leaving stores the settings
   and returns to the options list. */
void keycfg_exit_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_exit_enter();
        keycfg_row_moved = 0;
    }
    if (pad_pressed & 0xE000000) {
        snd_play(2, 0x54, 0x54);
        if (keycfg_calib_needed == 0) {
            title_wipe = 2;
            keycfg_row = 0;
            keycfg_item = 0;
        } else if (pad_type == 1) {
            title_wipe = 2;
            keycfg_row = 0;
            keycfg_item = 0;
        } else {
            keycfg_item = 8;
            keycfg_calib_reset();
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
}

/* Starts the stick calibration: every axis's max at 0x90 and min at 0x70. */
void keycfg_calib_reset(void) { int i; for (i = 0; i < 4; i++) { keycfg_calib_max[i] = 0x90; keycfg_calib_min[i] = 0x70; } }

#define OT(i) (((DispSlot *)disp_cur_slot)->ot[disp_buf] + (i))

/* Tracks the lowest and highest value seen on each input axis (pad_analog),
   draws the prompt and, on confirm with every axis near 0x80 and its range
   wide enough, stores low, centre, high and dead zone per axis. It returns
   no value in any release (the callers ignore it); Japan's, France's and
   Germany's leave early with a bare return, which the console's compiler
   let pass and newer host compilers refuse by default (Clang 16, GCC 14). */
#if defined(REGION_JAPAN)
/* Japan: the prompt elsewhere and no tile behind it ("CANCEL: " misspelt
   in the first release). */
int keycfg_calib_update(void)
{
    unsigned char start UNSET_INIT(0), n UNSET_INIT(0), hi UNSET_INIT(0), lo UNSET_INIT(0), c UNSET_INIT(0);
    int i, y;
    unsigned char *w;
    char pad[8]; /* FAKE(pad): frame size */

    cam_view.eye.vz = -0xAF0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    if (pad_type == 2) {
        start = 1; n = 2; hi = 0xC0; lo = 0x40; c = 0x10;
    } else if (pad_type == 3) {
        n = 4; hi = 0xD0; lo = 0x30; start = 0; c = 0x10;
    } else if (pad_type == 5) {
        n = 3; hi = 0xB0; start = 0; c = 0x10;
        keycfg_calib_max[3] = 0xFF;
        keycfg_calib_min[3] = 0;
        lo = 0x50;
    } else if (pad_type == 4) {
        start = 0; n = 4; hi = 0xD0; lo = 0x30; c = 0x20;
    }
    for (i = start; i < n; i++) {
        if (keycfg_calib_max[i] < pad_analog[0][i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_max[i] = pad_analog[0][i];
                    if (keycfg_calib_max[i] < hi) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (keycfg_calib_max[i] < hi && pad_analog[0][i] >= hi)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_max[i] = pad_analog[0][i];
            }
        }
        if (pad_analog[0][i] < keycfg_calib_min[i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_min[i] = pad_analog[0][i];
                    if (lo < keycfg_calib_min[i]) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (lo < keycfg_calib_min[i] && pad_analog[0][i] <= lo)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_min[i] = pad_analog[0][i];
            }
        }
    }
    if (pad_type == 2)
        keycfg_calib_draw_twist(keycfg_calib_stage);
    else if (pad_type == 3 || pad_type == 5 || pad_type == 4)
        keycfg_calib_draw_sticks(keycfg_calib_stage);
    if (keycfg_calib_stage == 0) {
        for (i = start; i < n; i++) {
            if (lo < keycfg_calib_min[i] || keycfg_calib_max[i] < hi) {
                keycfg_calib_stage = 0;
                break;
            }
            keycfg_calib_stage = 1;
        }
    }
    menu_font = 0;
    y = 0xBC;
    if (pad_type == 2)
        y = 0x78;
    menu_print((char *)USA_JPN_JPN1("CANCEL: ", "CANSEL: ", "CANCEL: "), 0x6E, y);
    menu_draw_button(pad_type == 2 ? 9 : 4, 1, 0xA0, y - 4);
    menu_print("Button", 0xB4, y);
    menu_font = 1;
    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
        RETURN_UNSET;
    }
    if (title_wipe == 0 && (pad_pressed & 0x2000000)) {
        for (i = start; i < n; i++) {
            keycfg_calib_mid[i] = pad_analog[0][i];
            if (pad_type == 5 && i == 2)
                keycfg_calib_mid[2] = (keycfg_calib_min[2] + keycfg_calib_max[2]) >> 1;
            if (keycfg_calib_mid[i] < 0x80 - c)
                RETURN_UNSET;
            if (0x80 + c < keycfg_calib_mid[i])
                RETURN_UNSET;
            if (keycfg_calib_min[i] > lo)
                RETURN_UNSET;
            if (keycfg_calib_max[i] < hi)
                RETURN_UNSET;
        }
        snd_play(1, 0x54, 0x54);
        title_wipe = 2;
        keycfg_calib_needed = 0;
        if (pad_type == 2)
            w = pad_cfg_negcon.calib[0];
        else if (pad_type == 3 || pad_type == 5)
            w = pad_cfg_joystick.calib[0];
        else if (pad_type == 4)
            w = pad_cfg_analog.calib[0];
        else
            RETURN_UNSET;
        for (i = start; i < n; i++) {
            w[i * 4 + 0] = keycfg_calib_min[i];
            w[i * 4 + 1] = keycfg_calib_mid[i];
            w[i * 4 + 2] = keycfg_calib_max[i];
            w[i * 4 + 3] = c;
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
    FELL_OFF(0);
}
#elif defined(REGION_FRA_GER)
/* The two strings, reached by name: "CANCEL: " and "Button". */
const char D_8001A968[] = "CANCEL: ";
char D_800B9908[8] = "Button";
/* France and Germany: the prompt row is fixed at y 0x180 for both pad
   kinds (y is set to it in either arm of its own test), and the button is
   9 or 4. */
int keycfg_calib_update(void)
{
    unsigned char start UNSET_INIT(0), n UNSET_INIT(0), hi UNSET_INIT(0), lo UNSET_INIT(0), c UNSET_INIT(0);
    int i, y;
    int v; /* FAKE(var): holds the tile index, then the 1 stored to menu_font; the reuse keeps that store below the tile address */
    TILE *t;
    intptr_t w; /* FAKE(var): one variable for the tile table offset and the calibration table address */
    char pad[8]; /* FAKE(pad): frame size */

    cam_view.eye.vz = -0xAF0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    if (pad_type == 2) {
        start = 1; n = 2; hi = 0xC0; lo = 0x40; c = 0x10;
    } else if (pad_type == 3) {
        n = 4; hi = 0xD0; lo = 0x30; start = 0; c = 0x10;
    } else if (pad_type == 5) {
        n = 3; hi = 0xB0; start = 0; c = 0x10;
        keycfg_calib_max[3] = 0xFF;
        keycfg_calib_min[3] = 0;
        lo = 0x50;
    } else if (pad_type == 4) {
        start = 0; n = 4; hi = 0xD0; lo = 0x30; c = 0x20;
    }
    for (i = start; i < n; i++) {
        if (keycfg_calib_max[i] < pad_analog[0][i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_max[i] = pad_analog[0][i];
                    if (keycfg_calib_max[i] < hi) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (keycfg_calib_max[i] < hi && pad_analog[0][i] >= hi)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_max[i] = pad_analog[0][i];
            }
        }
        if (pad_analog[0][i] < keycfg_calib_min[i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_min[i] = pad_analog[0][i];
                    if (lo < keycfg_calib_min[i]) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (lo < keycfg_calib_min[i] && pad_analog[0][i] <= lo)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_min[i] = pad_analog[0][i];
            }
        }
    }
    if (pad_type == 2)
        keycfg_calib_draw_twist(keycfg_calib_stage);
    else if (pad_type == 3 || pad_type == 5 || pad_type == 4)
        keycfg_calib_draw_sticks(keycfg_calib_stage);
    if (keycfg_calib_stage == 0) {
        for (i = start; i < n; i++) {
            if (lo < keycfg_calib_min[i] || keycfg_calib_max[i] < hi) {
                keycfg_calib_stage = 0;
                break;
            }
            keycfg_calib_stage = 1;
        }
    }
    menu_font = 0;
    menu_print((char *)D_8001A968, 200, 0x180);
    if (pad_type == 2)
        y = 0x180;
    else
        y = 0x180;
    if (pad_type == 2)
        menu_draw_button(9, 1, 0xFA, y - 4);
    else
        menu_draw_button(USA_EUR(5, 4), 1, 0xFA, y - 4);
    menu_print((char *)D_800B9908, 0x10E, y);
    w = disp_buf;
    v = menu_tile_count;
    w *= sizeof(TILE *);
    v <<= 4;
    t = (TILE *)(*(char **)((intptr_t)menu_tile_prims + w) + v);
    v = 1;
    menu_font = v;
    t->x0 = 0xC4;
    t->y0 = y - 4;
    t->w = 0x78;
    t->r0 = 0; t->g0 = 0; t->b0 = 0;
    t->h = 0x18;
    t->code |= 2;
    addPrim(OT(1), t);
    menu_tile_count++;
    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
        RETURN_UNSET;
    }
    if (title_wipe == 0 && (pad_pressed & 0x2000000)) {
        for (i = start; i < n; i++) {
            keycfg_calib_mid[i] = pad_analog[0][i];
            if (pad_type == 5 && i == 2)
                keycfg_calib_mid[2] = (keycfg_calib_min[2] + keycfg_calib_max[2]) >> 1;
            if (keycfg_calib_mid[i] < 0x80 - c)
                RETURN_UNSET;
            if (0x80 + c < keycfg_calib_mid[i])
                RETURN_UNSET;
            if (keycfg_calib_min[i] > lo)
                RETURN_UNSET;
            if (keycfg_calib_max[i] < hi)
                RETURN_UNSET;
        }
        snd_play(1, 0x54, 0x54);
        title_wipe = 2;
        keycfg_calib_needed = 0;
        if (pad_type == 2)
            w = (intptr_t)(pad_cfg_negcon.calib[0]);
        else if (pad_type == 3 || pad_type == 5)
            w = (intptr_t)(pad_cfg_joystick.calib[0]);
        else if (pad_type == 4)
            w = (intptr_t)(pad_cfg_analog.calib[0]);
        else
            RETURN_UNSET;
        for (i = start; i < n; i++) {
            ((unsigned char *)w)[i * 4 + 0] = keycfg_calib_min[i];
            ((unsigned char *)w)[i * 4 + 1] = keycfg_calib_mid[i];
            ((unsigned char *)w)[i * 4 + 2] = keycfg_calib_max[i];
            ((unsigned char *)w)[i * 4 + 3] = c;
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
    FELL_OFF(0);
}
#else
int keycfg_calib_update(void)
{
    unsigned char start UNSET_INIT(0), n UNSET_INIT(0), hi UNSET_INIT(0), lo UNSET_INIT(0), c UNSET_INIT(0);
    int i, y;
    int v; /* FAKE(var): holds the tile index, then the 1 stored to menu_font; the reuse keeps that store below the tile address */
    TILE *t;
    intptr_t w; /* FAKE(var): one variable for the tile table offset and the calibration table address */
    char pad[8]; /* FAKE(pad): frame size */

    cam_view.eye.vz = -0xAF0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    if (pad_type == 2) {
        start = 1; n = 2; hi = 0xC0; lo = 0x40; c = 0x10;
    } else if (pad_type == 3) {
        n = 4; hi = 0xD0; lo = 0x30; start = 0; c = 0x10;
    } else if (pad_type == 5) {
        n = 3; hi = 0xB0; start = 0; c = 0x10;
        keycfg_calib_max[3] = 0xFF;
        keycfg_calib_min[3] = 0;
        lo = 0x50;
    } else if (pad_type == 4) {
        start = 0; n = 4; hi = 0xD0; lo = 0x30; c = 0x20;
    }
    for (i = start; i < n; i++) {
        if (keycfg_calib_max[i] < pad_analog[0][i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_max[i] = pad_analog[0][i];
                    if (keycfg_calib_max[i] < hi) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (keycfg_calib_max[i] < hi && pad_analog[0][i] >= hi)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_max[i] = pad_analog[0][i];
            }
        }
        if (pad_analog[0][i] < keycfg_calib_min[i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_min[i] = pad_analog[0][i];
                    if (lo < keycfg_calib_min[i]) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (lo < keycfg_calib_min[i] && pad_analog[0][i] <= lo)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_min[i] = pad_analog[0][i];
            }
        }
    }
    if (pad_type == 2)
        keycfg_calib_draw_twist(keycfg_calib_stage);
    else if (pad_type == 3 || pad_type == 5 || pad_type == 4)
        keycfg_calib_draw_sticks(keycfg_calib_stage);
    if (keycfg_calib_stage == 0) {
        for (i = start; i < n; i++) {
            if (lo < keycfg_calib_min[i] || keycfg_calib_max[i] < hi) {
                keycfg_calib_stage = 0;
                break;
            }
            keycfg_calib_stage = 1;
        }
    }
    menu_font = 0;
    y = 0x1B8;
    if (pad_type == 2)
        y = 0x1A4;
    menu_print("CANCEL: ", 200, y);
    if (pad_type == 2)
        menu_draw_button(9, 1, 0xFA, y - 4);
    else
        menu_draw_button(USA_EUR(5, 4), 1, 0xFA, y - 4);
    menu_print("Button", 0x10E, y);
    w = disp_buf;
    v = menu_tile_count;
    w *= sizeof(TILE *);
    v <<= 4;
    t = (TILE *)(*(char **)((intptr_t)menu_tile_prims + w) + v);
    v = 1;
    menu_font = v;
    t->x0 = 0xC4;
    t->y0 = y - 4;
    t->w = 0x78;
    t->r0 = 0; t->g0 = 0; t->b0 = 0;
    t->h = 0x18;
    t->code |= 2;
    addPrim(OT(1), t);
    menu_tile_count++;
    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
        RETURN_UNSET;
    }
    if (title_wipe == 0 && (pad_pressed & 0x2000000)) {
        for (i = start; i < n; i++) {
            keycfg_calib_mid[i] = pad_analog[0][i];
            if (pad_type == 5 && i == 2)
                keycfg_calib_mid[2] = (keycfg_calib_min[2] + keycfg_calib_max[2]) >> 1;
            if (keycfg_calib_mid[i] < 0x80 - c)
                RETURN_UNSET;
            if (0x80 + c < keycfg_calib_mid[i])
                RETURN_UNSET;
            if (keycfg_calib_min[i] > lo)
                RETURN_UNSET;
            if (keycfg_calib_max[i] < hi)
                RETURN_UNSET;
        }
        snd_play(1, 0x54, 0x54);
        title_wipe = 2;
        keycfg_calib_needed = 0;
        if (pad_type == 2)
            w = (intptr_t)(pad_cfg_negcon.calib[0]);
        else if (pad_type == 3 || pad_type == 5)
            w = (intptr_t)(pad_cfg_joystick.calib[0]);
        else if (pad_type == 4)
            w = (intptr_t)(pad_cfg_analog.calib[0]);
        else
            RETURN_UNSET;
        for (i = start; i < n; i++) {
            ((unsigned char *)w)[i * 4 + 0] = keycfg_calib_min[i];
            ((unsigned char *)w)[i * 4 + 1] = keycfg_calib_mid[i];
            ((unsigned char *)w)[i * 4 + 2] = keycfg_calib_max[i];
            ((unsigned char *)w)[i * 4 + 3] = c;
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
    FELL_OFF(0);
}
#endif

/* NeGcon calibration prompts ("Twist the ... half fully upwards"), then the
   pad model. Japan shows only the captions, the last one blinking. */
#ifdef REGION_JAPAN
void keycfg_calib_draw_twist(int a0) {
    if (a0 == 0) {
        if (keycfg_calib_max[1] < 0xC0)
            MENU_CAPTION(keycfg_calib_captions[6]);
        else if (keycfg_calib_min[1] >= 0x41)
            MENU_CAPTION(keycfg_calib_captions[7]);
    } else if (frame_counter & 0x20) {
        MENU_CAPTION(keycfg_calib_captions[8]);
    }
    keycfg_draw_pad2();
}
#else
void keycfg_calib_draw_twist(int a0) {
    if (a0 == 0) {
        if (keycfg_calib_max[1] < 0xC0) {
            MENU_CAPTION(keycfg_calib_captions[6]);
            menu_print("Twist the right half fully upwards", 0x40, 0x78);
            menu_print("and press Start button.", 0x68, 0x96);
        } else if (keycfg_calib_min[1] >= 0x41) {
            MENU_CAPTION(keycfg_calib_captions[7]);
            menu_print("Twist the left half fully upwards", 0x40, 0x78);
            menu_print("and press Start button.", 0x68, 0x96);
        }
    } else {
        if (frame_counter & 0x30) {
            menu_print("Leave NeGcon straight,", 0x50, 0x78);
            menu_print("and press Start button.", 0x78, 0x96);
        }
        MENU_CAPTION(keycfg_calib_captions[8]);
    }
    keycfg_draw_pad2();
}
#endif

/* Draw the analog stick calibration panel: in mode 0 a prompt ("Move both
   sticks to the top !" and the like) for the first direction not yet
   reached, otherwise the prompt to release them and press Start; a marker
   per stick and the triangles showing both sticks' range; then the scene's
   camera in modes 3 and 4. France and Germany add a caption to each
   prompt, and one per mode outside mode 0; Japan shows only the captions
   (the one outside mode 0 blinking), without the tile behind them. */
int keycfg_calib_draw_sticks(int mode)
{
    int lo, hi;
    int a[4];
    int b[4];
    int i;
    TILE *t;
    POLY_G3 *p;

    switch (pad_type) {
    case 3:
        hi = 0x30;
        lo = 0x30;
        break;
    case 5:
        hi = 0x50;
        lo = 0x50;
        break;
    default:
        hi = 0x30;
        lo = 0x30;
        break;
    }
#ifdef REGION_JAPAN
    if (mode == 0) {
        if (lo < keycfg_calib_min[0] || lo < keycfg_calib_min[2])
            MENU_CAPTION(keycfg_calib_captions[2]);
        else if (keycfg_calib_max[0] < 0x100 - hi || keycfg_calib_max[2] < 0x100 - hi)
            MENU_CAPTION(keycfg_calib_captions[3]);
        else if (lo < keycfg_calib_min[1] || lo < keycfg_calib_min[3])
            MENU_CAPTION(keycfg_calib_captions[4]);
        else if (keycfg_calib_max[1] < 0x100 - hi || keycfg_calib_max[3] < 0x100 - hi)
            MENU_CAPTION(keycfg_calib_captions[5]);
    } else if (frame_counter & 0x20) {
        MENU_CAPTION(keycfg_calib_captions[mode]);
    }
#else
    menu_font = 1;
    if (mode == 0) {
        if (lo < keycfg_calib_min[0] || lo < keycfg_calib_min[2]) {
            MENU_CAPTION(keycfg_calib_captions[2]);
            menu_print("Move both sticks to the top !", 0x48, 0xBC);
        } else if (keycfg_calib_max[0] < 0x100 - hi || keycfg_calib_max[2] < 0x100 - hi) {
            MENU_CAPTION(keycfg_calib_captions[3]);
            menu_print("Move both sticks to the bottom !", 0x48, 0xBC);
        } else if (lo < keycfg_calib_min[1] || lo < keycfg_calib_min[3]) {
            MENU_CAPTION(keycfg_calib_captions[4]);
            menu_print("Move both sticks to the left !", 0x48, 0xBC);
        } else if (keycfg_calib_max[1] < 0x100 - hi || keycfg_calib_max[3] < 0x100 - hi) {
            MENU_CAPTION(keycfg_calib_captions[5]);
            menu_print("Move both sticks to the right !", 0x48, 0xBC);
        }
    } else {
        if (frame_counter & 0x30)
            menu_print("Release both sticks and press Start button !", 0x20, 0xBC);
        MENU_CAPTION(keycfg_calib_captions[mode]);
    }
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x1C;
    t->y0 = 0xB4;
    t->w = 0x108;
    t->r0 = 0; t->g0 = 0; t->b0 = 0;
    t->h = 0x20;
    t->code |= 2;
    addPrim(OT(1), t);
    menu_tile_count++;
#endif

    b[0] = (keycfg_calib_min[0] - 0x80) / 2;
    b[1] = (keycfg_calib_max[0] - 0x80) / 2;
    b[2] = (keycfg_calib_min[2] - 0x80) / 2;
    b[3] = (keycfg_calib_max[2] - 0x80) / 2;
    a[0] = (keycfg_calib_min[1] - 0x80) / 4;
    a[1] = (keycfg_calib_max[1] - 0x80) / 4;
    a[2] = (keycfg_calib_min[3] - 0x80) / 4;
    a[3] = (keycfg_calib_max[3] - 0x80) / 4;
    for (i = 0; i < 4; i += 2) {
        int x, q;
        x = (pad_analog[0][i + 1] - 0x80) / 4 - (i - 5) * 40 - 2;
        q = (pad_analog[0][i] - 0x80) / 2 + 0x74;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->r0 = 0xFF; t->g0 = 0xFF; t->b0 = 0xFF;
        t->x0 = x;
        t->y0 = q;
        t->w = 4;
        t->h = 8;
        t->code &= ~2;
        addPrim(OT(0x7FC), t);
        menu_tile_count++;
    }
    for (i = 0; i < 8; i++) {
        int x, q;
        p = opt_stick_fan_red[disp_buf] + i;
        addPrim(OT(0x7FE), p);
        p = opt_stick_fan_green[disp_buf] + i;
        if (i < 4) {
            x = 0xC8;
            p->x0 = 0xC8;
        } else {
            x = 0x78;
            p->x0 = 0x78;
        }
        p->y0 = 0x78;
        q = i / 4;
        switch (i & 3) {
        case 0:
            p->x1 = x;
            p->y1 = a[q*2+4] + 0x78;
            p->x2 = x + a[q*2+0];
            p->y2 = 0x78;
            break;
        case 1:
            p->x1 = x + a[q*2+0];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = b[q*2+1] + 0x78;
            break;
        case 2:
            p->x1 = x;
            p->y1 = b[q*2+1] + 0x78;
            p->x2 = x + a[q*2+1];
            p->y2 = 0x78;
            break;
        case 3:
            p->x1 = x + a[q*2+1];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = a[q*2+4] + 0x78;
            break;
        }
        addPrim(OT(0x7FD), p);
    }
    if (pad_type == 3) {
        if (mode == 1) {
            cam_view.eye.vx = 0;
            if (cam_view.eye.vy < -600)
                cam_view.eye.vy += 100;
            if (cam_view.eye.vz >= -0xAEF)
                cam_view.eye.vz -= 100;
        } else {
            cam_view.eye.vy = -0xAF0;
            cam_view.eye.vx = 0;
            cam_view.eye.vz = -100;
        }
        keycfg_draw_pad3();
    } else if (pad_type == 5) {
    } else if (pad_type == 4) {
        keycfg_draw_pad4();
    }
    FELL_OFF(0);
}

/* Draws the model of the connected pad (pad_type), except on the analog pad's TYPE E. */
void keycfg_draw_pad(void)
{
    switch (pad_type) {
    case 1:
        keycfg_draw_pad1();
        break;
    case 2:
        keycfg_draw_pad2();
        break;
    case 3:
    case 5:
        if (keycfg_type != 4) {
            keycfg_draw_pad3();
        }
        break;
    case 4:
        keycfg_draw_pad4();
        break;
    }
}

/* Draws the pad_type 1 model, tilted while bit 28 or 29 of pad_held is set, and projects its button points.
   Those bits (pad_held & 0x30000000) are the shoulder buttons: the pad's
   halfword shifted left 16. The tilt moves 0x40 a call, up to 0x1C0, and back
   to 0. */
void keycfg_draw_pad1(void) {
    int buf[22];
    int i;

    SetGeomOffset(0xA0, 0x118);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);

    buf[16] = buf[17] = buf[18] = 0;

    if (pad_held & 0x30000000) {
        if (keycfg_pad_rot.vx < 0x1C0)
            keycfg_pad_rot.vx += 0x40;
    } else {
        keycfg_pad_rot.vx -= 0x40;
    }
    if (keycfg_pad_rot.vx < 0)
        keycfg_pad_rot.vx = 0;

    keycfg_pad_rot.vy = 0;
    keycfg_pad_rot.vz = 0;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_pad_rot);

    mmdl_render_gt(((DK2 *)keycfg_pad1_models)->f4);
    mmdl_render_gt(((DK2 *)keycfg_pad1_models)->f0);

    for (i = 0; i < keycfg_btn_count; i++) {
        RotTransPers((SVECTOR *)(keycfg_btn_points + i * 8), (int *)&keycfg_btn_screen[i], (long *)&buf[20], (long *)&buf[21]);
    }

    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the pad_type 2 (NeGcon) model, its two halves turned by the twist axis, and projects its button points. */
void keycfg_draw_pad2(void)
{
    int pad[15]; /* FAKE(pad): frame size */
    int local[3];
    int x;
    int y;
    int b;
    int i;

    SetGeomOffset(0xA0, 0x118);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    keycfg_pad_rot.vy = 0;
    keycfg_pad_rot.vz = 0;
    keycfg_pad_rot.vx = ((u16)pad_analog[0][1] - 0x80) * 8;
    cam_model_matrix(&cam_view, local, &keycfg_pad_rot);
    mmdl_render_gt(keycfg_pad2_models[2]);
    mmdl_render_gt(keycfg_pad2_models[0]);
    for (i = 0; i < 6; i++) {
        b = keycfg_negcon_btns_a[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + b * 8), (int *)&keycfg_btn_screen[b], (long *)&x, (long *)&y);
    }
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    keycfg_pad_rot.vx = (0x80 - (u16)pad_analog[0][1]) * 8;
    cam_model_matrix(&cam_view, local, &keycfg_pad_rot);
    mmdl_render_gt(keycfg_pad2_models[3]);
    mmdl_render_gt(keycfg_pad2_models[1]);
    for (i = 0; i < 5; i++) {
        b = keycfg_negcon_btns_b[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + b * 8), (int *)&keycfg_btn_screen[b], (long *)&x, (long *)&y);
    }
    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the stick and trigger indicators: projects the model points with
   RotTransPers and eases keycfg_stick2_rot.vy and keycfg_stick1_rot.vy by 0x80 per frame. */
void keycfg_draw_pad3(void)
{
    int buf[24];
    int i;
    unsigned short a;
    unsigned short b;
    int s0;
    int s1;
    int v;
    int x, y;

    if (keycfg_item != 8) {
        cam_view.eye.vz = -0xE10;
        cam_view.at.vx = 0;
        cam_view.at.vy = 0;
        cam_view.at.vz = 0;
        keycfg_pan_view(0, -0x600);
    }

    SetGeomOffset(0xA0, 0x17C);
    SetGeomScreen(0x180);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);

    i = 0;
    do {
        unsigned char idx = keycfg_joystick_body_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx],
                      (long *)&buf[22], (long *)&buf[23]);
    } while (++i < 10);

    s0 = 0;
    s1 = 0;
    if (keycfg_item != 6) {
        mmdl_render_gt(keycfg_pad3_models[1]);
        mmdl_render_gt(keycfg_pad3_models[0]);
        if (pad_held & 0x20000) {
            s0 = 1;
            s1 = 1;
        }
    } else {
        v = keycfg_custom_btn;
        if ((unsigned)(v - 8) < 2) {
            s0 = 1;
        }
        if ((unsigned)(v - 4) < 2) {
            s1 = 1;
        }
    }

    a = (u16)pad_analog[0][2];
    b = (u16)pad_analog[0][3];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    keycfg_stick2_rot.vx = x;
    keycfg_stick2_rot.vz = y;

    if (s0 == 1) {
        if (keycfg_stick2_rot.vy < 0x800)
            keycfg_stick2_rot.vy = keycfg_stick2_rot.vy + 0x80;
    } else {
        keycfg_stick2_rot.vy = keycfg_stick2_rot.vy - 0x80;
    }
    if (keycfg_stick2_rot.vy < 0) {
        keycfg_stick2_rot.vy = 0;
    }

    a = *(unsigned short *)pad_analog;
    b = (u16)pad_analog[0][1];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    keycfg_stick1_rot.vx = x;
    keycfg_stick1_rot.vz = y;

    if (s1 == 1) {
        if (keycfg_stick1_rot.vy >= -0x7FF)
            keycfg_stick1_rot.vy = keycfg_stick1_rot.vy - 0x80;
    } else {
        keycfg_stick1_rot.vy = keycfg_stick1_rot.vy + 0x80;
    }
    if (keycfg_stick1_rot.vy > 0) {
        keycfg_stick1_rot.vy = 0;
    }

    buf[16] = 0x264;
    buf[17] = 0x7E;
    buf[18] = -0x54;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_stick2_rot);

    mmdl_render_gt(keycfg_pad3_models[2]);
    i = 0;
    do {
        unsigned char idx = keycfg_joystick_stick2_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx],
                      (long *)&buf[22], (long *)&buf[23]);
    } while (++i < 4);

    buf[16] = -0x26D;
    buf[17] = 0x76;
    buf[18] = -0x54;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_stick1_rot);

    mmdl_render_gt(keycfg_pad3_models[3]);
    i = 0;
    do {
        unsigned char idx = keycfg_joystick_stick1_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx],
                      (long *)&buf[22], (long *)&buf[23]);
    } while (++i < 8);

    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the pad_type 4 model with its two sticks following the axes, and projects its button points. */
void keycfg_draw_pad4(void)
{
    struct {
        char pad0[0x40];
        int v[3];
        int pad2;
        short c[4];
        int o68;
        int o6c;
    } s;
    short t;
    int i;

    SetGeomOffset(0xA0, 0x12C);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);

    s.v[0] = s.v[1] = s.v[2] = 0;

    if (pad_held & 0x30000000) {
        t = keycfg_pad_rot.vx;
        if (t < 0x1C0) {
            keycfg_pad_rot.vx = t + 0x40;
        }
    } else {
        keycfg_pad_rot.vx = *(unsigned short *)&keycfg_pad_rot - 0x40;
    }
    if (keycfg_pad_rot.vx < 0) {
        keycfg_pad_rot.vx = 0;
    }

    keycfg_pad_rot.vy = 0;
    keycfg_pad_rot.vz = 0;
    cam_model_matrix(&cam_view, s.v, (void *)&keycfg_pad_rot);

    mmdl_render_gt(keycfg_pad4_models[2]);
    mmdl_render_gt(keycfg_pad4_models[1]);
    mmdl_render_gt(keycfg_pad4_models[0]);

    for (i = 0; i < 14; i++) {
        int idx = keycfg_analog_body_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx], (long *)&s.o68, (long *)&s.o6c);
    }

    s.v[0] = 0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&keycfg_pad_rot + ((u16)pad_analog[0][2] - 0x80) * 2;
    s.c[1] = (0x80 - (u16)pad_analog[0][3]) * 2;
    s.c[2] = 0;
    cam_model_matrix(&cam_view, s.v, s.c);

    mmdl_render_gt(keycfg_pad4_models[3]);

    for (i = 0; i < 4; i++) {
        int idx = keycfg_analog_rstick_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx], (long *)&s.o68, (long *)&s.o6c);
    }

    s.v[0] = -0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&keycfg_pad_rot + ((u16)pad_analog[0][0] - 0x80) * 2;
    s.c[1] = (0x80 - (u16)pad_analog[0][1]) * 2;
    s.c[2] = 0;
    cam_model_matrix(&cam_view, s.v, s.c);

    mmdl_render_gt(keycfg_pad4_models[4]);

    for (i = 0; i < 4; i++) {
        int idx = keycfg_analog_lstick_btns[i];
        RotTransPers((SVECTOR *)(keycfg_btn_points + idx * 8),
                      (int *)&keycfg_btn_screen[idx], (long *)&s.o68, (long *)&s.o6c);
    }
}

/* Pans the pad view's eye with the direction buttons, easing it back
   towards (x, y) and keeping it within a step of it. */
void keycfg_pan_view(int x, int y)
{
    int step;

    if (pad_type == 2)
        step = 0x200;
    else
        step = 0x400;

    if (pad_held & 0x1000000)
        cam_view.eye.vx -= 0x80;
    else if (pad_held & 0x800000)
        cam_view.eye.vx += 0x80;

    if (x < cam_view.eye.vx)
        cam_view.eye.vx -= 0x40;
    if (x + step < cam_view.eye.vx)
        cam_view.eye.vx = x + step;
    if (cam_view.eye.vx < x)
        cam_view.eye.vx += 0x40;
    if (cam_view.eye.vx < x - step)
        cam_view.eye.vx = x - step;

    if (pad_held & 0x400000)
        cam_view.eye.vy -= 0x80;
    else if (pad_held & 0x200000)
        cam_view.eye.vy += 0x80;

    if (y < cam_view.eye.vy)
        cam_view.eye.vy -= 0x40;
    if (y + step < cam_view.eye.vy)
        cam_view.eye.vy = y + step;
    if (cam_view.eye.vy < y)
        cam_view.eye.vy += 0x40;
    if (cam_view.eye.vy < y - step)
        cam_view.eye.vy = y - step;
}

/* The GAME CONFIG rows' labels (row 0, EXIT, is printed apart) and, where the release has captions, theirs. */
char *gamecfg_labels[9] = {
    "",
    "CAPTION",
    "HUD_UNIT",
    "HUD_DIR",
    "ADVICE",
    "TARGET VIEW",
    "SOUND MODE",
    "S.E. LEVEL",
    "MUSIC LEVEL",
};
#if defined(REGION_FRA)
char *gamecfg_captions[9] = {
    "Quitter",
    "Messages en cours de vol : \n@@@@@@ACTIV\311 / D\311SACTIV\311",
    "Ecran t\352te haute : M\350tres / Pieds",
    "Direction de l'\351cran t\352te haute : NSEO / Degr\351s",
    "Conseils du technicien radar : \n@@@@@@ACTIV\311 / D\311SACTIV\311",
    "Param\350tres de visualisation de la cible",
    "Mode son : St\351r\351o / Mono",
    "Volume effets sonores et texte parl\351 ",
    "Volume musique et instructions",
}; /* captions of the GAME CONFIG rows */
#elif defined(REGION_GER)
char *gamecfg_captions[9] = {
    "Beenden",
    "Meldungen w\344hrend des Fluges:  AN / AUS",
    "HUD-Einheit:  Meter / Fu\337",
    "HUD-Richtung:  NOSW / Grad",
    "Info des Radartechnikers: AN / AUS",
    "Visiereinstellungen",
    "Sound-Modus :  Stereo / Mono ",
    "Lautst\344rke f\374r Soundeffekte und Stimmen",
    "Lautst\344rke f\374r Musik und Text",
}; /* captions of the GAME CONFIG rows */
#elif defined(REGION_JAPAN)
char *gamecfg_captions[9] = {
    "\226\337\202\351",
    "\203Q\201[\203\200\222\206\202\314\216\232\226\213\201F\202n\202m\201^\202n\202e\202e",
    "\202g\202t\202c\202\314\222P\210\312\220\335\222\350\201F\203\201\201[\203g\203\213\201^\203t\203B\201[\203g",
    "\202g\202t\202c\202\314\225\373\210\312\220\335\222\350\201F\223\214\220\274\223\354\226k\201^\223x\220\224",
    "\203\214\201[\203_\201[\216\350\202\314\203A\203h\203o\203C\203X\201F\202n\202m\201^\202n\202e\202e",
    "\203^\201[\203Q\203b\203g\203r\203\205\201[\202\314\203\212\203Z\203b\203g\220\335\222\350",
    "\203T\203E\203\223\203h\220\335\222\350\201F\203X\203e\203\214\203I\201^\203\202\203m\203\211\203\213",
    "\214\370\211\312\211\271\201A\220\272\202\314\211\271\227\312\220\335\222\350",
    "\202a\202f\202l\201A\203i\203\214\201[\203V\203\207\203\223\202\314\211\271\227\312\220\335\222\350",
}; /* captions of the GAME CONFIG rows */
#endif

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the nine GAME CONFIG row captions. */
void gamecfg_load_captions(void)
{
    int i;

    for (i = 0; i < 9; i++)
        caption_glyphs_load(gamecfg_captions[i]);
}
#endif

/* Default GAME CONFIG settings in game_state: option flags 0xB0C at 0x4C,
   0 at 0x49 (HUD_DIR) and 1 at 0x48 (distance unit; 0 in France, Germany
   and Japan), the fields gamecfg_update copies from the options record. */
void gamecfg_set_defaults(void) {
    game_state->flags = 0xB0C;
    game_state->hud_dir = 0;
    game_state->units = USA_JPN(USA_FRG(1, 0), 0);
}

/* GAME CONFIG entry: sets menu_title and puts the cursor on EXIT. */
void gamecfg_enter(void) { menu_title = 0x18; gamecfg_cursor = 0; }

/* GAME CONFIG screen: moves the cursor (gamecfg_cursor, rows 0-8), toggles the byte
   options at 0x210-0x215 of save_sys_rec, steps the two levels at 0x208 and
   0x20A, copies them into game_state and draws the rows. */
void gamecfg_update(void)
{
    int changed;
    int up, down;
    int pad[4]; /* FAKE(pad): frame size */

    if (opt_screen_new == 1) {
        opt_screen_new = 0;
        gamecfg_enter();
    }
    if (pad_pressed & 0x06000000) {
        if (gamecfg_cursor == 0) {
            title_wipe = 2;
            snd_play(2, 0x54, 0x54);
        }
    } else if (pad_pressed & 0x08000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
    }
    if ((unsigned char)title_wipe == 3) {
        opt_screen = 0;
        if (cdq_get_stream_index() != -1) {
            cdq_stream_ctl(2, 0, 0);
        }
    }
    if ((pad_pressed & 0x400000) && gamecfg_cursor < 8) {
        snd_play(0, 0x54, 0x54);
        gamecfg_cursor++;
    } else if ((pad_pressed & 0x200000) && gamecfg_cursor > 0) {
        snd_play(0, 0x54, 0x54);
        gamecfg_cursor--;
    }
    snd_se_volume = save_sys_rec->se_volume;
    changed = 0;
    up = pad_pressed & 0x1000000;
    down = pad_pressed & 0x800000;
    snd_cd_volume = save_sys_rec->cd_volume;
    switch (gamecfg_cursor) {
    case 1:
        if (up && save_sys_rec->f212 == 1) {
            save_sys_rec->f212 = 0;
            changed = 1;
        } else if (down && save_sys_rec->f212 == 0) {
            save_sys_rec->f212 = 1;
            changed = 1;
        }
        break;
    case 2:
        if (up && save_sys_rec->opt_units == 0) {
            save_sys_rec->opt_units = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_units == 1) {
            save_sys_rec->opt_units = 0;
            changed = 1;
        }
        break;
    case 3:
        if (up && save_sys_rec->opt_hud_dir == 0) {
            save_sys_rec->opt_hud_dir = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_hud_dir == 1) {
            save_sys_rec->opt_hud_dir = 0;
            changed = 1;
        }
        break;
    case 4:
        if (up && save_sys_rec->f211 == 1) {
            save_sys_rec->f211 = 0;
            changed = 1;
        } else if (down && save_sys_rec->f211 == 0) {
            save_sys_rec->f211 = 1;
            changed = 1;
        }
        break;
    case 5:
        if (up && save_sys_rec->opt_per_mission == 1) {
            save_sys_rec->opt_per_mission = 0;
            changed = 1;
        } else if (down && save_sys_rec->opt_per_mission == 0) {
            save_sys_rec->opt_per_mission = 1;
            changed = 1;
        }
        break;
    case 6:
        if (up && save_sys_rec->opt_mono == 0) {
            save_sys_rec->opt_mono = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_mono == 1) {
            save_sys_rec->opt_mono = 0;
            changed = 1;
        }
        break;
    }
    up = pad_repeat & 0x1000000;
    down = pad_repeat & 0x800000;
    switch (gamecfg_cursor) {
    case 7:
        if (up) {
            if (snd_se_volume < 0x3FFF) {
                snd_se_volume += 0x200;
                changed = 1;
            }
            if (snd_se_volume >= 0x4000) {
                snd_se_volume = 0x3FFF;
            }
        } else if (down) {
            if (snd_se_volume > 0) {
                snd_se_volume -= 0x200;
                changed = 1;
            }
            if (snd_se_volume < 0) {
                snd_se_volume = 0;
            }
        }
        break;
    case 8:
        if (up) {
            if (snd_cd_volume < 0x7FFF) {
                snd_cd_volume += 0x400;
            }
            if (snd_cd_volume > 0x7FFF) {
                snd_cd_volume = 0x7FFF;
            }
            snd_set_cd_volume(1);
        } else if (down) {
            if (snd_cd_volume > 0) {
                snd_cd_volume -= 0x400;
            }
            if (snd_cd_volume < 0) {
                snd_cd_volume = 0;
            }
            snd_set_cd_volume(1);
        }
        break;
    }
    if (changed == 1) {
        snd_play(0xB, 0x54, 0x54);
    }
    game_state->hud_dir = save_sys_rec->opt_hud_dir;
    game_state->units = save_sys_rec->opt_units;
    if (save_sys_rec->f212 == 1) {
        game_state->flags |= 0x100;
    } else {
        game_state->flags &= ~0x100;
    }
    if (save_sys_rec->f211 == 1) {
        game_state->flags |= 0x200;
    } else {
        game_state->flags &= ~0x200;
    }
    if (save_sys_rec->opt_per_mission == 1) {
        game_state->flags |= 0x800;
    } else {
        game_state->flags &= ~0x800;
    }
    snd_mono = save_sys_rec->opt_mono;
    cdvol_set_mono(snd_mono);
    menu_font = 1;
    menu_font_prop = 1;
    save_sys_rec->flags = game_state->flags;
    menu_font_clut = 7;
    save_sys_rec->se_volume = snd_se_volume;
    save_sys_rec->cd_volume = snd_cd_volume;
    if (gamecfg_cursor == 0) {
        menu_font_clut = 0;
    }
    menu_print("EXIT", 0x20, 0x20);
    gamecfg_draw_choice(1, save_sys_rec->f212, 1, 0x40, "ON", "OFF");
    gamecfg_draw_choice(3, save_sys_rec->opt_hud_dir, 0, 0x80, "NESW", "DEGREES");
    gamecfg_draw_choice(2, save_sys_rec->opt_units, 0, 0x60, "METERS", "FEET");
    gamecfg_draw_choice(4, save_sys_rec->f211, 1, 0xA0, "ON", "OFF");
    gamecfg_draw_choice(5, save_sys_rec->opt_per_mission, 1, 0xC0, "PER MISSION", "ALL");
    gamecfg_draw_choice(6, save_sys_rec->opt_mono, 0, 0x100, "STEREO", "MONO");
    gamecfg_draw_volume(7, snd_se_volume >> 7, 0x128);
    gamecfg_draw_volume(8, snd_cd_volume >> 8, 0x150);
    if (gamecfg_cursor == 8 && cdq_get_stream_index() == -1) {
        cdq_stream_ctl(0, 0xB40, 0x400);
        cdq_stream_ctl(1, 0, 3);
    }
    MENU_CAPTION(gamecfg_captions[gamecfg_cursor]);
}
