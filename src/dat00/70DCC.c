#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/inline_c.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: other units reach D_800B83E8 as a scalar with $gp; this
   one indexes it with lui. */
/* ALIAS: D_800B83E8 indexed; as D_800B83E8+0 maspsx does not take an indexed
   access of this file's small common (b83e8 below) for a $gp one and put a nop
   before it */
extern unsigned char D_800B83E8[] __asm__("D_800B83E8+0");

/* Corner fields of a quad from its top-left and size (rank_grid_init_prims).
   SETBOX assigns the caller's x0 and y0. */
#define SETBOX(p, X0, Y0, W, H) \
    x0 = (X0); \
    y0 = (Y0); \
    p->x0 = x0; \
    p->y0 = y0; \
    p->x1 = x0 + (W); \
    p->y1 = y0; \
    p->x2 = x0; \
    p->y2 = y0 + (H); \
    p->x3 = x0 + (W); \
    p->y3 = y0 + (H)
#define SETUV(p, U, V, W, H) \
    p->u0 = (U); \
    p->v0 = (V); \
    p->u1 = (U) + (W); \
    p->v1 = (V); \
    p->u2 = (U); \
    p->v2 = (V) + (H); \
    p->u3 = (U) + (W); \
    p->v3 = (V) + (H)
#define OTP (*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178))
#define SH(p, o) (*(short *)((char *)(p) + (o)))
#define SX(p, o) ((short)*(u16 *)((char *)(p) + (o)) >> 7)
#define STEP_UP()                                                         \
    if (++D_800B8330 == ((N12F8 *)brief_data)->n) {                  \
        if (pad_pressed & 0x4000000) {                                     \
            brief_info_exit();                                              \
            return;                                                       \
        }                                                                 \
        D_800B8330 = 0;                                                   \
    }                                                                     \
    q = (unsigned char *)brief_data + D_800B8330 * 64;
#define STEP_DOWN()                                                       \
    if (--D_800B8330 < 0) {                                               \
        D_800B8330 = ((N12F8 *)brief_data)->n - 1;                   \
    }                                                                     \
    q = (unsigned char *)brief_data + D_800B8330 * 64;
#define PUT_NUM2(base, k) do { int *b = (base); int *q = b + (k); D_800B7BFA = *q / 10 + 0x30; D_800B7BFB = *q % 10 + 0x30; menu_print((int)out, x + 0x70, y); } while (0)
#define SCR(a) (*(int *)(0x1F800000 + (a)))
#define BASE ((int *)0x1F800000)
#define TBL ((short *)0x1F80027C)
/* The two camera records starting at D_800BC5A8. */
#define CAM ((CamMove *)&D_800BC5A8)
#define MB win_recs

#ifdef REGION_USA /* REGION(data): defined for USA only; the other releases differ here and keep the range as assembly */
/* 70DCC's .data, 0x800AF0A8-0x800AFCB8. */
extern char D_8001B240[];
extern char D_800B7664[];
extern char D_800B766C[];
extern char D_800B7698[];
extern char D_800B76A0[];
extern char D_800B76A8[];
extern char D_800B76B0[];
extern char D_800B76B8[];
extern char D_800B76C0[];
extern char D_800B76C8[];
extern char D_800B76D0[];
extern char D_800B76D8[];
extern char D_800B76E0[];
extern char D_800B76E8[];
extern char D_800B76F0[];
extern char D_800B76F8[];
extern char D_800B7700[];
extern char D_800B7708[];
extern char D_800B7710[];
extern char D_800B7714[];
extern char D_800B771C[];
extern char D_800B7724[];
extern char D_800B772C[];
extern char D_800B7734[];
extern char D_800B7738[];
extern char D_800B773C[];
extern char D_800B7744[];
extern char D_800B774C[];
extern char D_800B7754[];
extern char D_800B775C[];
extern char D_800B7760[];
extern char D_800B7768[];
extern char D_800B7770[];
extern char D_800B7778[];
extern char D_800B7780[];
extern char D_800B7788[];
extern char D_800B7790[];
extern char D_800B7798[];
extern char D_800B77A0[];
extern char D_800B77A8[];
extern char D_800B77B0[];
extern char D_800B77B8[];
extern char D_800B77BC[];
extern char D_800B77C4[];
extern char D_800B77CC[];
extern char D_800B77D4[];
extern char D_800B77DC[];
extern char D_800B77E4[];
extern char D_800B77EC[];
extern char D_800B77F4[];
extern char D_800B77FC[];
extern char D_800B7804[];
extern char D_800B780C[];
extern char D_800B7814[];
extern char D_800B781C[];
extern char D_800B7824[];
extern char D_800B782C[];
extern char D_800B7834[];
extern char D_800B783C[];
extern char D_800B7844[];
extern char D_800B784C[];
extern char D_800B7854[];
extern char D_800B785C[];
extern char D_800B7864[];
extern char D_800B7868[];
extern char D_800B7870[];
extern char D_800B7874[];
extern char D_800B7878[];
extern char D_800B7880[];
extern char D_800B7888[];
extern char D_800B7890[];
extern char D_800B7898[];
extern char D_800B789C[];
extern char D_800B78A4[];
extern char D_800B78A8[];
extern char D_800B78B0[];
extern char D_800B78B8[];
extern char D_800B78C0[];
extern char D_800B78C8[];
extern char D_800B78D0[];
extern char D_800B78D8[];
extern char D_800B78E0[];
extern char D_800B78E8[];
extern char D_800B78F0[];
extern char D_800B78F8[];
extern char D_800B7900[];
extern char D_800B7908[];
extern char D_800B7910[];
extern char D_800B7918[];
extern char D_800B7920[];
extern char msel_caption_jp_00[];
extern char msel_caption_jp_01[];
extern char msel_caption_jp_02[];
extern char msel_caption_jp_03[];
extern char msel_caption_jp_04[];
extern char msel_caption_jp_05[];
extern char msel_caption_jp_06[];
extern char msel_caption_jp_07[];
extern char msel_caption_jp_08[];
extern char msel_caption_jp_09[];
extern char msel_caption_jp_10[];
extern char msel_caption_jp_11[];
extern char msel_caption_jp_12[];
extern char msel_caption_jp_14[];
extern char msel_caption_jp_15[];
extern char msel_caption_jp_16[];
extern char msel_caption_jp_18[];
extern char msel_caption_jp_20[];
extern char msel_caption_jp_21[];
extern char msel_caption_jp_22[];
extern char msel_caption_jp_23[];
extern char msel_caption_jp_24[];
extern char msel_caption_jp_25[];
extern char msel_caption_jp_26[];
extern char msel_caption_jp_27[];
extern char msel_caption_jp_28[];
extern char msel_caption_jp_29[];
extern char msel_caption_jp_30[];
extern char msel_caption_jp_31[];
extern char msel_caption_jp_32[];
extern char str_Airman_First_Class[];
extern char str_Assault_of_the_mobile_fl[];
extern char str_Attack_enemy_fleet[];
extern char str_Attack_enemy_ground_unit[];
extern char str_Attack_on_the_enemy_cont[];
extern char str_Attack_on_the_enemy_s_as[];
extern char str_Attack_on_the_enemy_s_el[];
extern char str_Attack_on_the_enemy_s_he[];
extern char str_Attack_on_the_enemy_s_he_8001A7B8[];
extern char str_Attack_on_the_front_base[];
extern char str_Attack_on_the_mine[];
extern char str_BEAR_TRACKS[];
extern char str_Breaking_into_the_enemy_[];
extern char str_Breaking_into_the_geothe[];
extern char str_Breaking_through_the_ene[];
extern char str_Brigadier_General[];
extern char str_CITY_ON_FIRE[];
extern char str_CONTAINER[];
extern char str_CUCKOO_S_NEST[];
extern char str_Chief_Master_Sergeant[];
extern char str_Commander_in_Chief[];
extern char str_Commence_escort_operatio[];
extern char str_Cover_my_tail[];
extern char str_DAO_JIAN_XIAO[];
extern char str_DARK_STAR[];
extern char str_DEAD_END[];
extern char str_DEATH_RAVE_2000[];
extern char str_D_COWBOY[];
extern char str_D_R_2000[];
extern char str_Destroying_the_coast_rad[];
extern char str_Destroying_the_enemy_s_P[];
extern char str_Destruction_of_the_enemy[];
extern char str_EASY_MONEY[];
extern char str_ELECTRIC_DREAMS[];
extern char str_EL_DORADO[];
extern char str_Engage_enemy_aircraft[];
extern char str_Escorting_our_attack_ope[];
extern char str_Escorting_the_break_thro[];
extern char str_FIGHTER_S_HONOR[];
extern char str_FINAL_COUNTDOWN[];
extern char str_FOX_FORCE_FOUR[];
extern char str_First_Lieutenant[];
extern char str_First_Sergeant[];
extern char str_GREASED_LIGHTNING[];
extern char str_GROUND_TGT[];
extern char str_High_altitude_chase[];
extern char str_Interception_of_invasion[];
extern char str_Interrupt_the_enemy_s_su[];
extern char str_JEWEL_BOX[];
extern char str_JUGGERNAUT[];
extern char str_LAST_RESORT[];
extern char str_Lieutenant_Colonel[];
extern char str_Lieutenant_General[];
extern char str_Low_altitude_surprise_at[];
extern char str_MACHINE_GUN[];
extern char str_MAX_GOOSE[];
extern char str_METAL_SPHERE[];
extern char str_MIDNIGHT_ASSASSIN[];
extern char str_MISSION_14[];
extern char str_MISSION_18[];
extern char str_MISSION_20[];
extern char str_MISSION_REWARD[];
extern char str_MSSL_LAUNCHER[];
extern char str_Major_General[];
extern char str_Master_Sergeant[];
extern char str_Night_time_pursuit_plane[];
extern char str_No_Support[];
extern char str_ONE_NIGHT_STAND[];
extern char str_OPERA_HOUSE[];
extern char str_POWER_PLAY[];
extern char str_Pursuit_of_giant_submari[];
extern char str_Pursuit_of_reconnaissanc[];
extern char str_Pursuit_on_the_enemy_s_t[];
extern char str_RAZORBACK[];
extern char str_RICOCHET[];
extern char str_RISING_HIGH[];
extern char str_Rescue_operation_of_the_[];
extern char str_SENTINEL[];
extern char str_SLEDGE_HAMMER[];
extern char str_ST_ELMO_S_FIRE[];
extern char str_SUPERFLY[];
extern char str_SWORDSMITH[];
extern char str_Second_Lieutenant[];
extern char str_Secure_airspace_over_tar[];
extern char str_Secure_the_Base[];
extern char str_Secure_the_city[];
extern char str_Senior_Airman[];
extern char str_Senior_Master_Sergeant[];
extern char str_Sergeant[];
extern char str_Staff_Sergeant[];
extern char str_Surprise_attack_on_the_s[];
extern char str_TALLMAN_METAL_SPHERE[];
extern char str_TIN_CASTLE[];
extern char str_TOTAL_CREDIT[];
extern char str_Taking_over_the_enemy_ar[];
extern char str_Taking_over_the_hydrauli[];
extern char str_The_breakthrough_at_the_[];
extern char str_The_destruction_of_the_o[];
extern char str_VISITING_HOURS[];
extern char str_WINGMAN_S_PAY[];
extern char str_Warrant_Officer[];
extern char str_With_Support[];
extern char str_Z_O_E_Captain[];
extern char str_Z_O_E_Colonel[];
extern char str_Z_O_E_Commander[];
extern char str_Z_O_E_General[];
extern char str_Z_O_E_Major[];
int brief_text_durations[33] = {
    0x543, 0x860, 0xADC, 0xCBC, 0xE73, 0xD46, 0xA06, 0x9DC,
    0x933, 0xAD8, 0xBE6, 0xBCC, 0xC56, 0, 0x980, 0xD1C,
    0xC60, 0, 0xF0C, 0, 0xD60, 0xAE6, 0xC00, 0xC0C,
    0xE96, 0x933, 0xC43, 0x9F0, 0xB03, 0x8A0, 0x9B6, 0x733,
    0x934,
};
char str_take_off[12] = "Take Off";
char str_information[12] = "Information";
char D_800AF144[12] = "Information";
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int sup_choice_labels[2] __attribute__((section(".data"))) = { (int)str_No_Support, (int)str_With_Support };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int sup_wingman_names[2] __attribute__((section(".data"))) = { (int)D_800B766C, (int)D_800B7664 };
int sup_order_texts[8] = {
    (int)str_Cover_my_tail,
    (int)str_Engage_enemy_aircraft,
    (int)str_Secure_the_city,
    (int)str_Secure_the_Base,
    (int)str_Secure_airspace_over_tar,
    (int)str_Commence_escort_operatio,
    (int)str_Attack_enemy_fleet,
    (int)str_Attack_enemy_ground_unit,
};
int acsel_path_start[6] = { 0x100, 0x180, 0x280, 0x380, 0x3C0, 0x4C0 };
int acsel_path_len[6] = { 0x100, 0x60, 0x100, 0xE0, 0x40, 0x100 };
V16 acsel_path_eye[6] = {
    { { 0x320, -800, 0x708 } },
    { { 0x190, -100, 0x4B0 } },
    { { 0xBB8, -600 } },
    { { 0x12C, -200, -1200 } },
    { { 0, -800, -1800 } },
    { { -200, -3000 } },
};
int acsel_path_proj[6] = { 0x180, 0xEA, 0x2AC, 0xEA, 0x180, 0x180 };
V16 acsel_path_target[6] = {
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
    { { 0, -100 } },
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
    { { 0, -100, 0x64 } },
};
Rgb3 acsel_gauge_colors[8] = {
    { 0xE0, 0x60, 0x60 },
    { 0xE0, 0xA0, 0x60 },
    { 0xE0, 0xE0, 0x60 },
    { 0x80, 0xE0, 0x60 },
    { 0x60, 0xE0, 0x80 },
    { 0x60, 0x80, 0xE0 },
    { 0x60, 0x60, 0xE0 },
    { 0 },
};
char *D_800AF2A0[5] = { D_800B76B8, D_800B76B0, D_800B76A8, D_800B76A0, D_800B7698 };
char *D_800AF2B4[5] = { D_800B76E0, D_800B76D8, D_800B76D0, D_800B76C8, D_800B76C0 };
char menu_ac_order_0[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
};
char menu_ac_order_1[16] = {
    0, 0x10, 5, 3, 4, 0x11, 0x12, 7,
    0x13, 9, 0x14, 0x15, 0x0B, 0x16, 0x0E, 0x17,
};
char *menu_obj_name_tbl[55] = {
    D_800B7874, D_800B7870, D_800B7868, D_800B7864,
    D_800B785C, D_800B7854, D_800B784C, D_800B7844,
    D_800B783C, D_800B7834, D_800B782C, D_800B7824,
    D_800B781C, D_800B7814, D_800B780C, D_800B7804,
    D_800B77FC, D_800B77F4, D_800B77EC, D_800B77E4,
    D_800B77DC, D_800B77D4, D_800B77CC, D_800B77C4,
    D_800B77BC, D_800B77B8, D_800B77B0, D_800B77A8,
    D_800B77A0, D_800B7798, D_800B7790, D_800B7788,
    D_800B7780, D_800B7778, D_800B7770, D_800B7768,
    D_800B7760, D_800B775C, D_800B7754, D_800B774C,
    D_800B7744, D_800B773C, D_800B7738, D_800B7734,
    D_800B772C, D_800B7724, D_800B771C, D_800B7714,
    D_800B7710, D_800B7708, D_800B7700, D_800B76F8,
    str_CONTAINER, D_800B76F0, D_800B76E8,
};
char *menu_target_name_tbl[19] = {
    str_SUPERFLY, str_RICOCHET, str_D_COWBOY, str_RAZORBACK,
    D_800B78B8, str_METAL_SPHERE, D_800B78B0, D_800B78A8,
    D_800B78A4, D_800B789C, str_D_R_2000, D_800B7898,
    D_800B7890, D_800B7888, str_FOX_FORCE_FOUR, D_800B775C,
    D_800B7880, D_800B775C, D_800B7878,
};
char acsel_stat_tbl[168] = {
    3, 2, 2, 9, 2, 4, 6, 5,
    3, 3, 7, 4, 4, 4, 5, 3,
    2, 8, 4, 4, 4, 4, 4, 3,
    7, 3, 4, 8, 7, 3, 4, 6,
    5, 6, 6, 7, 2, 6, 2, 6,
    5, 4, 2, 7, 5, 0x0A, 2, 4,
    9, 7, 4, 5, 6, 8, 6, 6,
    8, 6, 5, 7, 8, 8, 6, 6,
    6, 4, 5, 6, 6, 8, 7, 4,
    5, 4, 7, 6, 6, 8, 4, 6,
    3, 8, 7, 6, 8, 5, 6, 6,
    8, 6, 9, 9, 6, 8, 7, 9,
    8, 8, 9, 6, 6, 9, 8, 8,
    8, 8, 5, 7, 0x0A, 9, 8, 8,
    4, 3, 3, 5, 4, 4, 4, 6,
    4, 4, 7, 5, 4, 6, 3, 8,
    6, 8, 2, 6, 9, 7, 4, 5,
    0x0A, 7, 6, 8, 9, 9, 3, 7,
    0x0A, 9, 6, 8, 3, 9, 5, 8,
    8, 7, 9, 6, 8, 7, 0x0A, 8,
    8, 0x0A, 0x0A, 0x0A, 7, 0x0A, 0x0A, 0x0A,
};
char menu_obj_value_tbl[388] = {
    0xCA, 8, 0, 0, 0xC4, 9, 0, 0,
    0xB8, 0x0B, 0, 0, 0xB8, 0x0B, 0, 0,
    0x94, 0x11, 0, 0, 0x9A, 0x10, 0, 0,
    0x88, 0x13, 0, 0, 0x7C, 0x15, 0, 0,
    0x70, 0x17, 0, 0, 0x64, 0x19, 0, 0,
    0x5E, 0x1A, 0, 0, 0x34, 0x21, 0, 0,
    0x4C, 0x1D, 0, 0, 0x10, 0x27, 0, 0,
    4, 0x29, 0, 0, 0xF8, 0x2A, 0, 0,
    0xD0, 7, 0, 0, 0xA6, 0x0E, 0, 0,
    0x82, 0x14, 0, 0, 0x8E, 0x12, 0, 0,
    0x40, 0x1F, 0, 0, 0x4C, 0x1D, 0, 0,
    0xD4, 0x30, 0, 0, 0xA8, 0x61, 0, 0,
    0xC4, 9, 0, 0, 0xB8, 0x0B, 0, 0,
    0x88, 0x13, 0, 0, 0xA0, 0x0F, 0, 0,
    0x64, 0x19, 0, 0, 0x40, 0x1F, 0, 0,
    0x94, 0x11, 0, 0, 0x98, 0x3A, 0, 0,
    0x10, 0x27, 0, 0, 0xA0, 0x0F, 0, 0,
    0x94, 0x11, 0, 0, 0xA0, 0x0F, 0, 0,
    0x20, 0x4E, 0, 0, 0, 0, 0, 0,
    0xE8, 3, 0, 0, 0xD0, 7, 0, 0,
    0xD0, 7, 0, 0, 0xE8, 3, 0, 0,
    0x10, 0x27, 0, 0, 0x98, 0x3A, 0, 0,
    0xE0, 0x2E, 0, 0, 0x98, 0x3A, 0, 0,
    0x58, 0x1B, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x10, 0x27, 0, 0,
    0x88, 0x13, 0, 0, 0xA8, 0x61, 0, 0,
    0xB8, 0x0B, 0, 0, 0xA8, 0x61, 0, 0,
    0x50, 0xC3, 0, 0, 0xE8, 3, 0, 0,
    0xE8, 3, 0, 0, 0xE8, 3, 0, 0,
    0xE8, 3, 0, 0, 0, 0, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7, 0, 0,
    0, 0, 0, 0, 0xE8, 3, 0, 0,
    0, 0, 0, 0, 0x88, 0x13, 0, 0,
    0x88, 0x13, 0, 0, 0x88, 0x13, 0, 0,
    0, 0, 0, 0, 0x78, 0xEC, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x10, 0x27, 0, 0,
    0xE0, 0x2E, 0, 0, 0xE0, 0x2E, 0, 0,
    0x98, 0x3A, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x20, 0x4E, 0, 0,
    0x98, 0x3A, 0, 0, 0x98, 0x3A, 0, 0,
    0x98, 0x3A, 0, 0, 0x50, 0x46, 0, 0,
    0x20, 0x4E, 0, 0, 0x20, 0x4E, 0, 0,
    0x20, 0x4E, 0, 0, 0xF0, 0x55, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0x10, 0x27, 0, 0,
    0xD0, 7, 0, 0, 0xD0, 7,
};
short debrief_points_tbl[88] = {
    0x0014, 0x0014, 0x0014, 0x0014, 0x001E, 0x001E, 0x0028, 0x0028,
    0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0028, 0x0032, 0x0032,
    0x0014, 0x0014, 0x0028, 0x001E, 0x0032, 0x0028, 0x003C, 0x0032,
    0x0014, 0x0014, 0x001E, 0x001E, 0x0028, 0x0032, 0x001E, 0x0028,
    0x0032, 0x001E, 0x001E, 0x001E, 0x0064, 0, 0x000A, 0x0014,
    0x000F, 0x000A, 0x0028, 0x0028, 0x0028, 0x003C, 0x003C, 0x001E,
    0x0028, 0x001E, 0x001E, 0x0064, 0x0014, 0x0064, 0x00C8, 0x000A,
    0x0014, 0x001E, 0x000A, 0, 0x000F, 0x0019, 0x0023, 0x0014,
    0, 0x000A, 0, 0x000A, 0x0014, 0x0064, 0, -50,
    -20, 0, 0, 0x0064, 0x0064, 0x0064, 0x0096, 0x0096,
    0x0096, 0x0096, 0x0096, 0x00C8, 0x00C8, 0x00C8, 0x00C8, 0x00C8,
};
unsigned int D_800AF6EC[5] = { 0x00C800C8, 0, 0x00640000, 0x00140014 };
char *msel_choice_name_tbl[34] = {
    str_Interception_of_invasion,
    str_Pursuit_of_reconnaissanc,
    str_Surprise_attack_on_the_s,
    str_Attack_on_the_front_base,
    str_The_destruction_of_the_o,
    str_The_breakthrough_at_the_,
    str_Night_time_pursuit_plane,
    str_Attack_on_the_mine,
    str_Escorting_our_attack_ope,
    str_High_altitude_chase,
    str_Interrupt_the_enemy_s_su,
    str_Taking_over_the_enemy_ar,
    str_Destroying_the_enemy_s_P,
    str_MISSION_14,
    str_Assault_of_the_mobile_fl,
    str_Breaking_into_the_enemy_,
    str_Taking_over_the_hydrauli,
    str_MISSION_18,
    str_Destruction_of_the_enemy,
    str_MISSION_20,
    str_Attack_on_the_enemy_s_el,
    str_Escorting_the_break_thro,
    str_Pursuit_on_the_enemy_s_t,
    str_Low_altitude_surprise_at,
    str_Breaking_into_the_geothe,
    str_Attack_on_the_enemy_s_as,
    str_Rescue_operation_of_the_,
    str_Destroying_the_coast_rad,
    str_Breaking_through_the_ene,
    str_Attack_on_the_enemy_cont,
    str_Attack_on_the_enemy_s_he_8001A7B8,
    str_Pursuit_of_giant_submari,
    str_Attack_on_the_enemy_s_he,
    D_800B78C0,
};
char *msel_mission_caption_tbl[33] = {
    msel_caption_jp_00, msel_caption_jp_01, msel_caption_jp_02, msel_caption_jp_03,
    msel_caption_jp_04, msel_caption_jp_05, msel_caption_jp_06, msel_caption_jp_07,
    msel_caption_jp_08, msel_caption_jp_09, msel_caption_jp_10, msel_caption_jp_11,
    msel_caption_jp_12, D_800B775C, msel_caption_jp_14, msel_caption_jp_15,
    msel_caption_jp_16, D_800B775C, msel_caption_jp_18, D_800B775C,
    msel_caption_jp_20, msel_caption_jp_21, msel_caption_jp_22, msel_caption_jp_23,
    msel_caption_jp_24, msel_caption_jp_25, msel_caption_jp_26, msel_caption_jp_27,
    msel_caption_jp_28, msel_caption_jp_29, msel_caption_jp_30, msel_caption_jp_31,
    msel_caption_jp_32,
};
char *msel_mission_name_tbl[33] = {
    D_800B78E8, str_EASY_MONEY, str_CITY_ON_FIRE, str_TIN_CASTLE,
    str_OPERA_HOUSE, str_GREASED_LIGHTNING, str_MIDNIGHT_ASSASSIN, str_BEAR_TRACKS,
    str_SLEDGE_HAMMER, str_RISING_HIGH, str_CUCKOO_S_NEST, str_SWORDSMITH,
    D_800B78E0, D_800B775C, D_800B78D8, str_ONE_NIGHT_STAND,
    str_POWER_PLAY, D_800B775C, str_EL_DORADO, D_800B775C,
    str_ELECTRIC_DREAMS, str_ST_ELMO_S_FIRE, str_DARK_STAR, str_DEAD_END,
    str_VISITING_HOURS, str_JUGGERNAUT, D_800B78D0, str_SENTINEL,
    str_FINAL_COUNTDOWN, str_JEWEL_BOX, D_800B78C8, str_LAST_RESORT,
    str_FIGHTER_S_HONOR,
};
short debrief_mission_points_tbl[34] = {
    0x0064, 0x007D, 0x0096, 0x00AF, 0x00AF, 0x00C8, 0x00E1, 0x00E1,
    0x00FA, 0x0113, 0x0113, 0x012C, 0x0145, 0x0145, 0x015E, 0x0177,
    0x0190, 0x01A9, 0x01A9, 0x01C2, 0x01C2, 0x01DB, 0x01DB, 0x01DB,
    0x01F4, 0x01F4, 0x01F4, 0x020D, 0x020D, 0x0226, 0x023F, 0x0258,
    0x0271,
};
char menu_mission_reward_tbl[36] = {
    0x14, 0x12, 0x19, 0x23, 0x0F, 0x19, 0x1E, 0x19,
    0x1E, 0x1E, 0x19, 0x28, 0x1E, 0, 0x23, 0x28,
    0x20, 0, 0x28, 0, 0x19, 0x1C, 0x16, 0x23,
    0x37, 0x26, 0x32, 0x2B, 0x2D, 0x32, 0x50, 0x1E,
    0x64,
};
char *rank_name_tbl[21] = {
    D_800B7910,
    str_Airman_First_Class,
    str_Senior_Airman,
    str_Sergeant,
    str_Staff_Sergeant,
    str_Master_Sergeant,
    str_Senior_Master_Sergeant,
    str_Chief_Master_Sergeant,
    str_First_Sergeant,
    str_Warrant_Officer,
    str_Second_Lieutenant,
    str_First_Lieutenant,
    D_800B7908,
    D_800B7900,
    str_Lieutenant_Colonel,
    D_800B78F8,
    str_Brigadier_General,
    str_Major_General,
    str_Lieutenant_General,
    D_800B78F0,
    str_Commander_in_Chief,
};
char *bonus_ac_name_tbl[16] = {
    str_Z_O_E_Captain, str_Z_O_E_Major, str_Z_O_E_Colonel, str_Z_O_E_General,
    str_Z_O_E_Commander, str_SUPERFLY, str_RICOCHET, str_D_COWBOY,
    str_RAZORBACK, str_TALLMAN_METAL_SPHERE, D_800B78B0, D_800B78A8,
    str_MAX_GOOSE, str_DEATH_RAVE_2000, str_DAO_JIAN_XIAO, str_FOX_FORCE_FOUR,
};
char menu_mission_target_tbl[520] = {
    0x2A, 0x2C, 0, 1, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x10, 0x19, 0x2F, 0x31, 0x4B, 1, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0, 4, 0x26, 0x5D, 0x5F, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0, 4, 0x4C, 0x32, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    4, 0x10, 0x4D, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x30, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    1, 0x23, 3, 0x4E, 0x2F, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x13, 0x1B, 0x18, 0x4E, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x23, 0x1A, 0x2A, 0x5B, 0x26, 0x48, 0x5D, 0x5F,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    5, 0x2E, 0x2D, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x11, 0x31, 0x34, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x10, 7, 2, 0x4F, 0x50, 0x47, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x35, 0x1C, 9, 0x51, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    8, 0x23, 3, 0x21, 0x5B, 0x52, 0x5D, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x28, 0x5D, 0x5E, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x21, 0x14, 0x26, 0x5B, 0x47, 0x5D, 0x5E,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x15, 0x22, 0x53, 0x54, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x1A, 6, 0x0B, 0x26, 0x27, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x19, 0x0B, 0x27, 0x56, 0x57, 0x58, 0x48, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x13, 0x15, 0x30, 0x0A, 0x55, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x15, 0x14, 6, 0x20, 0x2B, 0x59, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0F, 8, 0x1D, 0x20, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    8, 0x0C, 0x14, 0x5D, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x14, 0x12, 0x28, 0x48, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0F, 9, 0x0E, 0x5D, 0x5E, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0A, 0x12, 0x0F, 0x35, 0x2A, 0x2B, 0x20, 0x5D,
    0x5E, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x15, 0x1D, 0x20, 0x0B, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x0E, 0x0C, 0x20, 0x13, 0x5B, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x36, 0x5D, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x60,
    0x16, 0x0C, 0x0F, 0x5B, 0x47, 0x60, 0x60, 0x60,
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int debrief_row_labels[2] __attribute__((section(".data"))) = { 0x60606060, 0x60606060 };
int debrief_ace_types[13] = {
    8, 0xC, 0xF, 0x16,
    0x24, (int)str_MISSION_REWARD, (int)str_GROUND_TGT, (int)str_MACHINE_GUN,
    (int)str_MSSL_LAUNCHER, (int)D_800B7920, (int)str_WINGMAN_S_PAY, (int)D_800B7918,
    (int)str_TOTAL_CREDIT,
};
unsigned char debrief_bonus_kill_counts[36] = {
    0, 1, 0, 1, 2, 0, 2, 2,
    0, 0, 0, 2, 1, 0, 2, 0,
    0, 0, 2, 0, 0, 3, 3, 4,
};
unsigned char debrief_bonus_ac_tbl[36] = {
    0xFF, 5, 0xFF, 6, 7, 0xFF, 8, 8,
    0xFF, 0xFF, 0xFF, 9, 0x0A, 0xFF, 0x0B, 0xFF,
    0xFF, 0xFF, 0x0C, 0xFF, 0xFF, 0x0E, 0x0D, 0x0F,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF,
};
unsigned char debrief_ace_ac_tbl[20] = {
    0, 1, 2, 3, 4, 0, 0, 0,
    3, 5, 5, 7, 9, 0x0A, 0x0B, 0x0E,
    0x0E, 0x0F, 0x0F,
};
int rank_thresholds[20] = {
    0x64, 0x1F4, 0x3E8, 0x7D0, 0xDAC, 0x1388, 0x1964, 0x1D4C,
    0x2134, 0x2710, 0x2EE0, 0x36B0, 0x3E80, 0x4650, 0x4E20, 0x55F0,
    0x5DC0, 0x6590, 0x6D60, 0x7530,
};
unsigned char msel_stage_first_mission[24] = {
    0, 1, 2, 3, 4, 6, 7, 9,
    0x0A, 0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x13, 0x16,
    0x19, 0x1C, 0x1E, 0x1F, 0x20, 0x21,
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = { D_8001B240 };
u32 dmgcost_clut[8] = {
    0x80000000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0xA5698000,
};
#else
extern int brief_text_durations[];
extern char str_take_off[];
extern char str_information[];
extern char D_800AF144[];
extern int sup_choice_labels[];
extern int sup_wingman_names[];
extern int sup_order_texts[];
extern int acsel_path_start[6];
extern int acsel_path_len[];
extern V16 acsel_path_eye[];
extern int acsel_path_proj[];
extern V16 acsel_path_target[];
extern Rgb3 acsel_gauge_colors[];
extern char *D_800AF2A0[];
extern char *D_800AF2B4[];
extern char menu_ac_order_0[];
extern char menu_ac_order_1[];
extern char *menu_obj_name_tbl[];
extern char *menu_target_name_tbl[];
extern char acsel_stat_tbl[];
extern char menu_obj_value_tbl[];
extern short debrief_points_tbl[];
extern char *msel_choice_name_tbl[];
extern char *msel_mission_caption_tbl[];
extern char *msel_mission_name_tbl[];
extern short debrief_mission_points_tbl[];
extern char menu_mission_reward_tbl[];
extern char *rank_name_tbl[];
extern char *bonus_ac_name_tbl[];
extern char menu_mission_target_tbl[];
extern int debrief_row_labels[];
extern int debrief_ace_types[];
extern unsigned char debrief_bonus_kill_counts[];
extern unsigned char debrief_bonus_ac_tbl[];
extern unsigned char debrief_ace_ac_tbl[20];
extern int rank_thresholds[];
extern unsigned char msel_stage_first_mission[];
extern char *dmgcost_texts[];
extern u32 dmgcost_clut[];
#endif

/* 70DCC's uninitialised data: commons, which the linker places. */
int sup_orbit_step;
int D_800B7680;
int acsel_takeoff;
int msel_ofs_x;
int msel_ofs_y;
int acsel_takeoff_end;
int acsel_skip;
u8 brief_coord_buf[8];
char debrief_count_buf;
char debrief_count_buf_term;
int dmgcost_percent;
int dmgcost_amount;
int sup_with;
char *menu_bonus_ac_names;
SVECTOR *brief_trails[2];
int acsel_saved_proj_from;
int acsel_saved_proj_to;
POLY_FT4 *D_800B7D08[2];
int sup_anim;
Vec2s *msel_points;
int msel_grid_reveal;
POLY_FT4 *debrief_map_quads;
int brief_open_tick;
int *D_800B7D7C;
int *D_800B7D80;
int rank_state;
int *D_800B7D9C;
int debrief_wingman_down;
int menu_bg_mode;
POLY_F3 *brief_terrain_tris[2];
int brief_mode;
unsigned char *debrief_killers;
int brief_path_tick;
unsigned char *rank_owned;
int debrief_state;
int *D_800B7E0C;
TILE *menu_bg_tiles;
int brief_labels_on;
int D_800B7E28;
int brief_view_tick;
int acsel_cursor;
int sup_state;
int debrief_points;
int D_800B7EB0;
int D_800B7EB4;
int brief_path;
int *debrief_damage_cost;
int *mmdl_bonus_ac_models;
int *debrief_reward;
LINE_F4 *brief_terrain_lines[2];
int *debrief_wingman_pay;
int brief_page_timer;
int brief_pages;
POLY_FT4 *D_800B7FD4;
int brief_caption_timer;
int brief_view_setup;
int brief_caption_count;
int brief_map_cx;
int brief_text_state;
int brief_map_ox;
int brief_map_cz;
int brief_map_oz;
int brief_page;

/* Saves the game to card slot id. Records id in save_sys_rec, clears bits 0x3400 of a flag word, copies two
   blocks of game_state into the slots for id, and returns save_write_card(). */
int save_write_slot(int id)
{
    int ret;
    int x;
    char *p;

    keycfg_save_record();
    save_sys_rec->last_slot = id;
    save_sys_rec->menu_slot = id;
    save_sys_rec->flags = game_state->flags & ~0x3400;
    save_sys_merge(&game_state->file.sys);
    save_slot_set_sum(&game_state->slot);
    save_sys_set_sum(&game_state->sys);

    game_state->file.slot[id] = game_state->slot;
    game_state->file.slot_bak = game_state->slot;
    game_state->file.sys = game_state->sys;
    game_state->file.sys_bak = game_state->sys;

    ret = save_write_card();
    x = game_state->slot.play_time;
    if (x == 0) {
        win_recs[id].text = (int)str_no_play_time;
    } else {
        p = (char *)D_800B98D0 + id * 12;
        fmt_play_time(x, p);
        win_recs[id].text = (int)p;
    }
    return ret;
}

/* Rewrites the save file: reads it back from the card (save_read_card; on
   status 7 restores a slot from the backup record), merges the 0x360-byte
   record of the card into the current one, refreshes both copies and writes
   the file with save_write_card. Returns the card status. */
int save_merge_write(int a0)
{
    SaveSlot buf;
    int r;
    r = save_read_card();
    if (r != 0) {
        if (r != 7)
            return r;
        buf = game_state->file.slot_bak;
        save_slot_init_all();
        if (a0 == 0) {
            game_state->file.slot[0] = buf;
        } else if (a0 == 1) {
            game_state->file.slot[0].play_time = a0;
        }
        save_slot_set_sum(game_state->file.slot);
        game_state->file.slot_bak = game_state->file.slot[0];
        save_sys_rec->last_slot = 0;
        save_sys_rec->menu_slot = 0;
    }
    save_sys_rec->flags = game_state->flags & ~0x3400;
    if (save_sys_check_sum(&game_state->file.sys) == 1) {
        save_sys_merge(&game_state->file.sys);
    } else if (save_sys_check_sum(&game_state->file.sys_bak) == 1) {
        save_sys_merge(&game_state->file.sys_bak);
    }
    save_sys_set_sum(&game_state->sys);
    game_state->file.sys = game_state->sys;
    game_state->file.sys_bak = game_state->sys;
    return save_write_card();
}

/* Takes save slot id from the save file read from the card.
 * Loads the 0x360-byte block from the first of two slots that validates,
 * then the 0x21C-byte entry `id` (or the backup entry when it is the one
 * recorded at +0xAB4). Returns 0, 8 or 0xA, or the error of the opening call. */
int save_load_slot(int id) {
    int r = save_check_card();
    if (r) return r;

    if (save_sys_check_sum(&game_state->file.sys) == 1) {
        save_sys_merge(&game_state->file.sys);
        game_state->sys = game_state->file.sys;
    } else if (save_sys_check_sum(&game_state->file.sys_bak) == 1) {
        save_sys_merge(&game_state->file.sys_bak);
        game_state->sys = game_state->file.sys_bak;
    } else {
        return 0xA;
    }

    if (save_slot_check_sum(&game_state->file.slot[id]) == 1) {
        game_state->slot = game_state->file.slot[id];
    } else if (id == game_state->sys.last_slot) {
        if (save_slot_check_sum(&game_state->file.slot_bak) == 1) {
            game_state->slot = game_state->file.slot_bak;
            game_state->file.sys = game_state->file.sys_bak;
        } else {
            return 8;
        }
    } else {
        return 0xA;
    }
    return r;
}

/* Back to the mission select map from one of its pages: flags the page for
   setup (D_800B865C), resets the page entries and the map camera vectors, and
   starts the camera towards the selected mission's point. */
void msel_reenter(void) {
    D_800B865C = 1;
    menu_title = 0;
    msel_tabs_init();
    menu_lines_init();
    cam_view.eye.vx = 0x320;
    cam_view.eye.vy = -0x320;
    cam_view.eye.vz = -0x640;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    msel_cam_to_point(D_800B83E8[msel_choice]);
    menu_snd_queue |= 4;
    msel_panel_init(1);
}

/* Mission select map setup: camera intro mode 1, grid reveal at 0, then the
   ground grid and its line records. */
void msel_map_init(void) { msel_cam_mode = 1; brief_mode = 0; msel_grid_reveal = 0; msel_grid_init(); msel_lines_init(); }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the 33 mission captions (D_800B8410). */
void msel_load_mission_captions(void)
{
    int i;

    for (i = 0; i < 0x21; i++)
        caption_glyphs_load(((char **)D_800B8410)[i]);
}
#endif

/* ALIAS: the common D_800B83E8, reached through $gp as a scalar in two
   functions of this unit and indexed elsewhere in it. */
unsigned char b83e8 __asm__("D_800B83E8");
extern unsigned char D_800B83E9[];

/* Mission select: the boxes of the two offered missions.
 * Initialises the two window records 4 and 5 (box geometry, flags), then points
 * two fields of win_recs at D_800B8404 entries chosen by D_800B83E8/E9. */
void msel_choice_boxes_init(void)
{
    int i;
    Win *p, *q, *r;

    for (i = 4; i < 6; i++) {
        win_recs[i].state = 3;
        p = EN(i);
        p->from_x = 0x14;
        p->x = 0x14;
        p->from_y = 0x28;
        p->y = 0x28;
        p->w = 0x3C;
        p->from_w = 0x3C;
        p->h = 0x28;
        p->from_h = 0x28;
        p->to_w = 0x118;
        p->text_dx = 8;
        q = EN(i);
        p->to_x = 0x14;
        p->to_h = 0x28;
        p->step = 0;
        p->clut = 7;
        q->text_dy = 0xC;
        win_recs[i].font_on = 0;
        r = EN(i);
        r->bright = 0xA;
        r->text_mode = 0;
        r->text_pos = 0;
        win_recs[i].mode = 0;
    }
    win_recs[4].to_y = 0x64;
    win_recs[5].to_y = 0xA0;
    win_recs[4].text = ((int *)D_800B8404)[b83e8];
    win_recs[5].text = ((int *)D_800B8404)[D_800B83E9[0]];
}

/* Mission select map, per frame: draws the grid (msel_grid_draw), runs the
   line records and the camera. Camera update: advances the msel_cam_mode mode (2 raises
   msel_grid_reveal to 0x100 by 4 and moves to 3; 3, or a button in pad_raw_pressed in
   any non-zero mode, resets both camera records to the current points with
   the target at the selected point and returns to mode 0), runs
   msel_draw_gauge in mode 0, and calls menu_draw_bg with 8 in modes 1 and 2. */
void msel_map_frame(void)
{
    V16 pos;
    int idx;
    int sel;
    Vec2s *v;

    msel_grid_draw();
    if (msel_lines_step() == 1)
        msel_cam_mode = 2;

    if ((unsigned)(msel_grid_reveal - 1) < 0xFF) {
        idx = ((msel_grid_reveal >> 4) + 0x11) * 36;
        *(unsigned char *)(idx + menu_line_recs + 0x2A) = 10;
        *(unsigned char *)(idx + menu_line_recs + 0x28) = 1;
        *(unsigned char *)(idx + menu_line_recs + 0x4) = 0;
    }

    if (msel_cam_mode == 2) {
        if (msel_grid_reveal < 0x100)
            msel_grid_reveal += 4;
        if (msel_grid_reveal == 0x100)
            msel_cam_mode = 3;
    }

    v = (Vec2s *)(D_800B83E8[msel_choice] * 4 + (int)msel_points);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;

    if (msel_cam_mode == 3) {
        sel = win_recs[msel_choice_count + 3].state;
        if (sel == 1) {
            CAM[1].from = *(V16 *)&cam_view.at;
            CAM[1].to = pos;
            CAM[1].count = sel;
            CAM[0].from = *(V16 *)&cam_view.eye;
            CAM[0].to = pos;
            CAM[0].count = sel;
            D_800BC5BC -= 0x640;
            D_800BC5C0 -= 0x708;
            msel_lines_reset();
            msel_cam_mode = 0;
        }
    }

    if (msel_cam_mode == 0)
        msel_draw_gauge();

#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if ((pad_pressed & 0x0E000000) && msel_cam_mode != 0) {
#else
    if ((pad_raw_pressed & 0x8F0) && msel_cam_mode != 0) {
#endif
        CAM[1].from = *(V16 *)&cam_view.at;
        CAM[1].to = pos;
        CAM[1].count = 1;
        CAM[0].from = *(V16 *)&cam_view.eye;
        CAM[0].to = pos;
        CAM[0].count = 1;
        msel_grid_reveal = 0x100;
        D_800BC5BC -= 0x640;
        D_800BC5C0 -= 0x708;
        msel_lines_reset();
        msel_cam_mode = 0;
    }

    if ((unsigned)(msel_cam_mode - 1) < 2)
        menu_draw_bg(8);
    else
        menu_draw_bg(0);
}

/* Draws the gauge beside the map for the selected mission: calls
   menu_draw_arrow at a height taken from a 33-byte table indexed by
   menu_mission, then links this frame's msel_gauge_prims packet into the ordering
   table. */
void msel_draw_gauge(void)
{
    unsigned char buf[0x28];

    memcpy(buf, msel_gauge_levels, 0x21);

    menu_draw_arrow(1, 0x20, 0x190 - buf[menu_mission] * 9);

    addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178), msel_gauge_prims + disp_buf);
}

/* Mission select input: left/right moves between the offered missions
   (msel_choice into D_800B83E8) and starts the camera towards the new one,
   bit 0x20000 cycles the three camera views (msel_view); the selected
   mission goes to menu_mission. */
#ifdef REGION_JPN
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/70DCC", msel_choice_input);
#else
void msel_choice_input(void)
{
    int idx;
    int newv;

    idx = msel_choice;
    if (idx != 0 && (pad_pressed & 0x200000)) {
        newv = idx - 1;
        msel_choice = newv;
        msel_panel_init(1);
        menu_snd_queue |= 1;
    } else {
        idx = msel_choice;
        if (msel_choice_count - 1 > idx && (pad_pressed & 0x400000)) {
            newv = idx + 1;
            msel_choice = newv;
            msel_panel_init(1);
            menu_snd_queue |= 1;
        } else if (pad_pressed & 0x20000) {
            newv = msel_view + 1;
            msel_view = newv;
            if (newv >= 3)
                msel_view = 0;
        } else {
            SaveSlot *p;
            unsigned char val;

            p = save_slot_rec;
            val = D_800B83E8[msel_choice];
            menu_mission = val;
            if (p->stage == 0xD) {
                if (val == 0x16) {
                    game_state->alt_route = 1;
                    p->alt_route = 1;
                } else {
                    game_state->alt_route = 0;
                    p->alt_route = 0;
                }
            }
            return;
        }
    }

    {
        SaveSlot *p;
        unsigned char val;

        p = save_slot_rec;
        val = D_800B83E8[msel_choice];
        menu_mission = val;
        if (p->stage == 0xD) {
            if (val == 0x16) {
                game_state->alt_route = 1;
                p->alt_route = 1;
            } else {
                game_state->alt_route = 0;
                p->alt_route = 0;
            }
        }
        msel_cam_to_point(menu_mission);
    }
}
#endif

/* Starts both camera moves: record 1 from the vector at cam_view_at towards
   the point msel_points[arg] at count 1, record 0 from cam_view_eye (its target
   too when idle) with the target x of record 1, the offsets at D_800BC5BC and
   D_800BC5C0 chosen by msel_view. */
void msel_cam_to_point(int arg)
{
    V16 pos;
    Vec2s *v;

    v = (Vec2s *)(arg * 4 + (int)msel_points);
    pos.w[0] = v->x;
    pos.w[1] = 0;
    pos.w[2] = v->z;
    CAM[1].from = *(V16 *)&cam_view.at;
    CAM[1].to = pos;
    CAM[1].count = 1;
    CAM[0].from = *(V16 *)&cam_view.eye;
    if (CAM[0].count == 0)
        /* ALIAS: cam_view_eye, named from cam_view_at so its address is not shared */
        CAM[0].to = ((V16 *)&cam_view.at)[-1];
    CAM[0].to.w[0] = CAM[1].to.w[0];
    if (msel_view == 0) {
        D_800BC5BC = -0x640;
        D_800BC5C0 = D_800BC5E4[0] - 0x708;
    } else if (msel_view == 1) {
        D_800BC5BC = -0x352;
        D_800BC5C0 = D_800BC5E4[0] - 0x3E8;
    } else if (msel_view == 2) {
        D_800BC5BC = -0xC80;
        D_800BC5C0 = D_800BC5E4[0] - 0x190;
    }
    CAM[0].count = 1;
}

#ifdef REGION_JAPAN
/* Japan: prints caption s at the foot of the screen (caption_draw_str) over
   two translucent light-green boxes, 0x130 x 0x30 and 0x12C x 0x28. */
void caption_print(char *s)
{
    TILE *t;

    *(int *)0x1F800010 = 0;
    caption_draw_str(s, 0x10, 0x1A0);
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 8;
    t->y0 = 0x198;
    t->w = 0x130;
    t->h = 0x30;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0;
    t->tag.code |= 2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0xA;
    t->y0 = 0x19C;
    t->w = 0x12C;
    t->h = 0x28;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0;
    t->tag.code |= 2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
}
#endif

#ifdef REGION_EUR
/* Europe: prints a string in font 1 at (0x10, 0x1B8) and draws two black
   tiles behind it, an inner 0x12E x 0x2C and an outer 0x130 x 0x30. */
void func_8008A1C4(int s)
{
    int font = menu_font;
    int clut = menu_font_clut;
    TILE *t;

    menu_font = 1;
    menu_font_clut = 0;
    menu_print(s, 0x10, 0x1B8);
    menu_font = font;
    menu_font_clut = clut;

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 9;
    t->y0 = 0x1AA;
    t->w = 0x12E;
    t->h = 0x2C;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0;
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->tag.code &= ~2;
    addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 2, t);
    menu_tile_count++;

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 8;
    t->y0 = 0x1A8;
    t->tag.code &= ~2;
    t->w = 0x130;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0;
    t->h = 0x30;
    addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 2, t);
    menu_tile_count++;
}
#endif
#ifdef REGION_FRA_GER
/* France and Germany: prints caption s at the foot of the screen
   (func_800825B0) over a black box on a slightly larger light-green one. */
void func_8008BFE8(char *s)
{
    TILE *t;

    func_800825B0((int)s, 0x28, 0x1A0);
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x21;
    t->y0 = 0x19A;
    t->w = 0xFE;
    t->h = 0x42;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0; /* then black */
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->tag.code &= ~2;
    addPrim(OTP + 2, t);
    menu_tile_count++;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x20;
    t->y0 = 0x198;
    t->w = 0x100;
    t->h = 0x46;
    t->tag.code &= ~2;
    t->tag.r0 = 0xA0; t->tag.g0 = 0xC0; t->tag.b0 = 0xA0;
    addPrim(OTP + 2, t);
    menu_tile_count++;
}
#endif

/* Allocates and fills the mission select map's primitives: the two gauge
   quads at msel_gauge_prims, the 256 grid quads per buffer at msel_grid_quads and the
   22 marker quads per buffer at D_800B8640. */
void msel_init_prims(void)
{
    POLY_FT4 *p;
    int i, j;

    msel_gauge_prims = (void *)sys_heap_alloc(0x50);
    for (i = 0; i < 2; i++) {
        p = msel_gauge_prims + i;
        *(u32 *)&p->tag = 0x09000000;
        *(u32 *)&p->tag.r0 = 0x2C606060;
        p->clut = 0x7951;
        p->tpage = 0x1C;
        p->x0 = 0x10;
        p->y0 = 0x104;
        p->x1 = 0x18;
        p->y1 = 0x104;
        p->x2 = 0x10;
        p->y2 = 0x198;
        p->x3 = 0x18;
        p->y3 = 0x198;
        p->u0 = 0x0;
        p->v0 = 0xC8;
        p->u1 = 0x0;
        p->v1 = 0xC0;
        p->u2 = 0x4A;
        p->v2 = 0xC8;
        p->u3 = 0x4A;
        p->v3 = 0xC0;
    }

    for (i = 0; i < 2; i++) {
        msel_grid_quads[i] = (void *)sys_heap_alloc(0x2800);
        for (j = 0; j < 0x100; j++) {
            int t, v, w;

            p = msel_grid_quads[i] + j;
            *(u32 *)&p->tag = 0x09000000;
            *(u32 *)&p->tag.r0 = 0x2C606060;
            p->clut = 0x7810;
            p->tpage = 0x85;

            t = j & 0xF;
            v = j & -0x10;
            w = (t << 4) + 0xF;

            p->u0 = t << 4;
            p->v0 = v;
            p->u1 = w;
            p->v1 = v;
            p->u2 = t << 4;
            p->v2 = v + 0xF;
            p->u3 = w;
            p->v3 = v + 0xF;
        }
    }

    for (i = 0; i < 2; i++) {
        D_800B8640[i] = (void *)sys_heap_alloc(0x370);
        for (j = 0; j < 0x16; j++) {
            p = D_800B8640[i] + j;
            *(u32 *)&p->tag = 0x09000000;
            p->clut = 0x7950;
            *(u32 *)&p->tag.r0 = 0x2C808080;
            p->tpage = 0x8;
            SetSemiTrans(p, 0);
            p->u0 = 0x10;
            p->v0 = 0x0;
            p->u1 = 0x1F;
            p->v1 = 0x0;
            p->u2 = 0x10;
            p->v2 = 0xF;
            p->u3 = 0x1F;
            p->v3 = 0xF;
        }
    }
}

/* ALIAS: cam_view_at is cleared through its own symbol and copied
   through a cached address. */
extern int bd208[] __asm__("cam_view_at");

/* The two camera moves at D_800BC5A8 and D_800BC5CC, as one array. */

/* Sets up the ground grid: allocates the 17 rows of 17 vertices at
   msel_grid_rows (x from -0x800 in steps of 0x100, z = (8 - row) << 8), clears
   the vectors at cam_view_eye and cam_view_at, and starts both camera moves
   towards the point msel_points[D_800B83E8], the first one at count 1. */
void msel_grid_init(void)
{
    VECTOR v;
    Vec2s *q;
    int i, j, a, y;
    char *w;
    int *p;

    msel_points = (Vec2s *)D_800B8478;
    msel_place_names = (int)D_800B8478 + 0x88;

    for (i = 0; i < 17; i++) {
        msel_grid_rows[i] = sys_heap_alloc(0x88);
    }

    i = 0;
    do {
        j = 0;
        a = (8 - i) << 8;
        y = -0x800;
        do {
            w = msel_grid_rows[i] + j * 8;
            j++;
            *(short *)(w + 0) = y;
            y += 0x100;
            *(short *)(w + 2) = 0;
            *(short *)(w + 4) = a;
        } while (j < 17);
        i++;
    } while (i < 17);

    p = &cam_view.eye.vx;
    p[0] = 0;
    cam_view.eye.vy = -0x1F40;
    cam_view.eye.vz = 0;
    bd208[0] = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    cam_view.roll = 0;

    q = (Vec2s *)(b83e8 * 4 + (int)msel_points);
    msel_view = 0;
    v.vx = q->x;
    v.vy = 0;
    v.vz = q->z;

    CAM[1].from = *(V16 *)&cam_view.at;
    CAM[1].to = *(V16 *)&v;
    CAM[1].count = 1;
    CAM[0].from = *(V16 *)p;
    CAM[0].to = *(V16 *)&v;
    CAM[0].count = 1;
    CAM[0].to.w[1] -= 0x640;
    CAM[0].to.w[2] -= 0x708;
}

/* Draws the 16x16 ground grid: while msel_grid_reveal is 0x100 it steps the two
   camera moves (D_800BC5CC towards D_800BC5DC, D_800BC5A8 towards D_800BC5B8,
   over 20 frames) into cam_view, eases the geometry offset, projects the
   17x17 vertices at msel_grid_rows and links each on-screen quad of msel_grid_quads
   into the ordering table by its mean depth. Below 0x100 each quad's width
   is scaled by (2 * msel_grid_reveal - index) / 16, clamped to 0..1. */
void msel_grid_draw(void)
{
    int unused[8]; /* FAKE(pad): frame size */
    Pair2 sxy[17][17];
    int z[17][17];
    VECTOR tmp;
    int p, flag;
    int i, j;
    u32 *ot;

    if (msel_grid_reveal == 0x100) {
        {
        int *c = D_800BC5EC;
        if (D_800BC5EC[0] > 0) {
            if (D_800BC5EC[0] >= 20) {
                *(V16 *)&cam_view.at = *(V16 *)D_800BC5DC;
                *c = 0;
                D_800BC5A4[0] = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.at = tmp;
                *c = *c + 1;
            }
        }
        }
        {
        int *c = D_800BC5C8;
        if (D_800BC5C8[0] > 0) {
            if (D_800BC5C8[0] >= 20) {
                *(V16 *)&cam_view.eye = *(V16 *)D_800BC5B8;
                *c = 0;
                D_800BC5A4[0] = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.eye = tmp;
                *c = *c + 1;
            }
        }
        }
    }
    cam_apply(&cam_view, (int)&cam_view.eye);
    SetGeomScreen(0xC0);
    if (msel_state == 6) {
        if (msel_ofs_x > 0x78)
            msel_ofs_x -= 2;
        if (msel_ofs_y < 0x140)
            msel_ofs_y += 2;
    } else if (msel_grid_reveal == 0x100) {
        if (msel_ofs_x < 0xB4)
            msel_ofs_x += 2;
        if (msel_ofs_x > 0xB4)
            msel_ofs_x -= 2;
        if (msel_ofs_y > 0x10E)
            msel_ofs_y -= 2;
    } else {
        msel_ofs_x = 0xA0;
        msel_ofs_y = 0x140;
    }
    SetGeomOffset(msel_ofs_x, msel_ofs_y);
    for (j = 0; j < 17; j++)
        for (i = 0; i < 17; i++)
            z[j][i] = RotTransPers((short *)(msel_grid_rows[j] + i * 8), (short *)&sxy[j][i], &p, &flag);

    ot = *(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 3;
    for (j = 0; j < 256; j++) {
        int d;
        POLY_FT4 *q;
        int x = j & 15;
        int y = j >> 4;
        if (msel_grid_reveal == 0)
            break;
        q = msel_grid_quads[disp_buf] + j;
        if (!(((u16)sxy[y][x].x < 0x141 && sxy[y][x].y < 0x1E1)
              || ((u16)sxy[y][x + 1].x < 0x141 && sxy[y][x + 1].y < 0x1E1)
              || ((u16)sxy[y + 1][x].x < 0x141 && sxy[y + 1][x].y < 0x1E1)
              || ((u16)sxy[y + 1][x + 1].x < 0x141 && sxy[y + 1][x + 1].y < 0x1E1)))
            continue;
        if (msel_grid_reveal < 0x100) {
            int dx, dy;
            int t = msel_grid_reveal * 2 - j;
            if (t > 16)
                t = 16;
            if (t < 0)
                t = 0;
            dx = sxy[y + 1][x + 1].x - sxy[y][x].x;
            dx = dx * t >> 4;
            dy = sxy[y + 1][x + 1].y - sxy[y][x].y;
            if (msel_grid_reveal - 0x60 < j / 2)
                dy = dy / 2;
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x].x + dx;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y][x].y + dy;
            q->x3 = sxy[y + 1][x].x + dx;
            q->y3 = sxy[y][x + 1].y + dy;
        } else {
            q->x0 = sxy[y][x].x;
            q->y0 = sxy[y][x].y;
            q->x1 = sxy[y][x + 1].x;
            q->y1 = sxy[y][x + 1].y;
            q->x2 = sxy[y + 1][x].x;
            q->y2 = sxy[y + 1][x].y;
            q->x3 = sxy[y + 1][x + 1].x;
            q->y3 = sxy[y + 1][x + 1].y;
        }
        d = (z[y][x] + z[y][x + 1] + z[y + 1][x] + z[y + 1][x + 1]) >> 2;
        if ((u32)(d - 2) < 0x7FC)
            addPrim(ot + d, q);
    }
    if (msel_grid_reveal == 0x100) {
        msel_draw_route();
        if (msel_state != 6)
            msel_draw_place_names();
    }
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Screen position of map point idx (msel_points[idx], 100 above the
   ground) under the map camera; with n >= 0 also draws marker model
   D_800B8164[n + 9] there. */
/* Screen position of map point idx (msel_points[idx], 100 above the
   ground) under the map camera; with n >= 0 also draws marker model
   D_800B8164[n + 9] there. */
Pair2 *msel_project_point(Pair2 *out, int idx, int n)
{
    int a;
    int b;
    short proj[8];
    SVECTOR sv;
    VECTOR vec;
    int *m;
    int *t;

    m = &cam_view.eye.vx;
    t = m - 8;

    sv.vx = msel_points[idx].x;
    sv.vy = -100;
    sv.vz = msel_points[idx].z;

    vec.vx = m[0] - msel_points[idx].x;
    vec.vy = cam_view.eye.vy;
    vec.vz = cam_view.eye.vz - msel_points[idx].z;

    cam_set_eye(t, (int *)&vec);
    SetTransMatrix(t);
    SetRotMatrix(t);

    if (n >= 0)
        mmdl_render_f(D_800B8164[n + 9]);

    cam_set_eye(t, m);
    SetTransMatrix(t);
    SetRotMatrix(t);

    RotTransPers((short *)(&sv), proj, &a, &b);

    *out = *(Pair2 *)proj;
    return out;
}

#define OT_8008AC28 ((u32 *)*(int *)((char *)(disp_buf * 4 + D_800B8008) + 0x178))
#define EMIT_8008AC28() \
    poly = menu_line_prims[disp_buf] + menu_line_count; \
    poly->x0 = prev.x; \
    poly->y0 = prev.y; \
    poly->x1 = cur.x; \
    poly->y1 = cur.y; \
    poly->tag.r0 = 0xFF; \
    poly->tag.g0 = 0; \
    poly->tag.b0 = 0; \
    addPrim(OT_8008AC28 + 3, poly); \
    menu_line_count = menu_line_count + 1

/* Draws the route of the missions flown on the map. Links a red LINE_F2
 * between each two consecutive points of the list at
 * save_slot_rec + 0x5C (positions from msel_project_point), then, unless msel_state
 * is 6, one more to the point of a D_800B83E8 entry, and calls msel_draw_mission_info. */
int msel_draw_route(void)
{
    Pair2 cur;
    Pair2 prev;
    int i;
    int n;
    int flag;
    LINE_F2 *poly;
    int k;
    int idx;

    msel_route_len = game_state->stage;
    n = 0;
    for (i = 0; i < msel_route_len; i++) {
        if (save_slot_rec->stage_mission[i] == 0xFF)
            continue;
        flag = 1;
        if (msel_state == 6)
            flag = (i != rec_log_stage);
        msel_project_point(&cur, save_slot_rec->stage_mission[i], flag);
        if (n != 0) {
            EMIT_8008AC28();
        }
        prev = cur;
        n++;
    }
    if (msel_state != 6) {
        if (msel_choice_count == 2) {
            if (msel_choice == 1) {
                k = 1;
                idx = 0;
            } else {
                k = 0;
                idx = 1;
            }
            msel_project_point(&cur, D_800B83E8[idx], 1);
        } else {
            k = 0;
        }
        msel_project_point(&cur, D_800B83E8[k], -((frame_counter & 0x10) != 0));
        if (n != 0) {
            EMIT_8008AC28();
        }
        if (msel_state != 6)
            msel_draw_mission_info();
    }
}

/* Draws the selected mission's name and number: a text line from the
   mission name table D_800B8288 and a number scaled from
   D_800B82CC, both for the entry menu_mission, and queues a black
   semi-transparent tile behind them as wide as the longer of the two. */
void msel_draw_mission_info(void)
{
    int a, b;
    int str;
    u32 t;
    char buf[16];
    TILE *sp;

    menu_font = 4;
    menu_font_clut = 6;
    str = *(int *)(D_800B8288 + menu_mission * 4);
    menu_font_prop = 1;
    a = ((int (*)(int, int, int))menu_print)(str, 0x9C, 0x124);
    menu_font_prop = 0;

    fmt_int_right(*(unsigned char *)(D_800B82CC + menu_mission) * 1000, buf, 9);

    b = ((int (*)(int, int, int))menu_print)((int)buf, 0x9C, 0x148);
    if (a < b)
        a = b;

    sp = menu_tile_prims[disp_buf] + menu_tile_count;
    sp->x0 = 0x98;
    sp->y0 = 0x11C;
    sp->w = a + 8;
    sp->tag.r0 = 0;
    sp->tag.g0 = 0;
    sp->tag.b0 = 0;
    sp->tag.code = sp->tag.code | 2;
    sp->h = 0x40;

    t = getaddr(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1);
    menu_font_clut = 0;
    menu_font = 1;
    setaddr(sp, t);
    setaddr(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1, sp);
    menu_tile_count = menu_tile_count + 1;
}

/* Projects the place-name records at msel_place_names (x, z, text) with the map
   camera and queues the names that land inside the map area. */
void msel_draw_place_names(void)
{
    PlaceNameProj local;
    int count;
    int i;
    unsigned short *p;

    menu_font = 0;
    menu_font_clut = 6;
    count = *(int *)((char *)D_800B8478 + 0x84);
    menu_font_prop = 1;
    for (i = 0; i < count; i++) {
        p = (unsigned short *)(i * 0x18 + msel_place_names);
        local.in0 = p[0];
        local.in1 = 0;
        local.in2 = p[1];
        cam_apply(&cam_view, (int)&cam_view.eye);
        RotTransPers(&local.in0, &local.outx, &local.r30, &local.r34);
        if ((unsigned)(local.outy - 200) < 201
            && (unsigned)(local.outx - 24) < 137) {
            menu_print(msel_place_names + i * 0x18 + 4,
                          (short)local.outx, (short)local.outy);
        }
    }
    menu_font_clut = 0;
    menu_font = 1;
}

/* Starts the 34 grid line records at menu_line_recs moving to the projected
   ends of the ground grid's rows and columns. */
void msel_lines_init(void)
{
    unsigned short xy[4];
    int w;
    int h;
    int i;
    int off;

    cam_apply(&cam_view,
                  (int)&cam_view.eye);
    SetGeomScreen(0xC0);

    for (i = 0, off = 0; i < 0x11; i++, off += 0x24) {
        RotTransPers((short *)(msel_grid_rows[0] + i * 8), xy, &w, &h);

        *(unsigned char *)(off + menu_line_recs + 4) = 0;
        *(unsigned char *)(off + menu_line_recs + 5) = 0;
        *(unsigned char *)(off + menu_line_recs + 6) = 3;
        *(unsigned char *)(off + menu_line_recs + 7) = 0;

        {
            unsigned short *p = (unsigned short *)(off + menu_line_recs);

            p[14] = p[4];
            p[16] = p[6];
            p[15] = p[5];
            p[17] = p[7];
            p[10] = xy[0];
            p[12] = xy[0];
            p[8] = 0;
        }
    }

    for (i = 0, off = 0x264; i < 0x11; i++, off += 0x24) {
        RotTransPers((short *)(msel_grid_rows[i]), xy, &w, &h);

        *(unsigned char *)(off + menu_line_recs + 4) = 0;
        *(unsigned char *)(off + menu_line_recs + 5) = 0;
        *(unsigned char *)(off + menu_line_recs + 6) = 3;
        *(unsigned char *)(off + menu_line_recs + 7) = 0;

        {
            unsigned short *p = (unsigned short *)(off + menu_line_recs);

            p[14] = p[4];
            p[16] = p[6];
            p[15] = p[5];
            p[17] = p[7];
            p[11] = xy[1] + 0x50;
            p[13] = xy[1] + 0x50;
            p[8] = 0;
        }
    }

    *(unsigned short *)(menu_line_recs + 0x130) = 1;
    *(unsigned short *)(menu_line_recs + 0x400) = 1;
    SetGeomScreen(0x180);
}

/* Steps the 34 grid line records (menu_line_update), starting each next one
   as the one before arrives; returns 1 once all have stopped while the camera
   mode msel_cam_mode is 1. */
int msel_lines_step(void)
{
    int i;
    int ofs;
    int sum;
    int one;

    sum = 0;
    i = 0;
    one = 1;
    ofs = 0;

top:
    if (*(short *)((u8 *)(ofs + menu_line_recs) + 0x10) == 4) {
        if (i != 0x10 && *(short *)((u8 *)(ofs + menu_line_recs) + 0x58) == 0)
            *(short *)((u8 *)(ofs + menu_line_recs) + 0x34) = one;

        if (i != 0 && i != 0x11 &&
            *(short *)((u8 *)(ofs + menu_line_recs) - 0x38) == 0)
            *(short *)((u8 *)(ofs + menu_line_recs) - 0x14) = 1;

        if (i == one)
            *(short *)((u8 *)menu_line_recs + 0x10) = 1;

        if (i == 0x12)
            *(short *)((u8 *)menu_line_recs + 0x274) = 1;
    }

    {
        u8 c;

        c = *(u8 *)((u8 *)(ofs + menu_line_recs) + 6);
        if (c >= 4)
            *(u8 *)((u8 *)(ofs + menu_line_recs) + 6) = c - 1;
    }

    menu_line_update(menu_line_recs + ofs);

    i++;
    sum += *(short *)((u8 *)(ofs + menu_line_recs) + 0x10);
    ofs += 0x24;

    if (i < 0x22)
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while hoists (12 bytes more)) */

    if (sum == 0)
        return msel_cam_mode == 1;
    return 0;
}

/* Resets the 34 records at menu_line_recs: two rows of 17, positioned 30 and 60
   apart around the middle one, with the middle record of each row flagged. */
void msel_lines_reset(void)
{
    int i;
    int j;
    MenuLine *base;

    for (i = 0; i < 17; i++) {
        ((MenuLine *)menu_line_recs)[i].layer = 0;
        ((MenuLine *)menu_line_recs)[i].r = 0;
        ((MenuLine *)menu_line_recs)[i].g = 3;
        ((MenuLine *)menu_line_recs)[i].b = 0;
        ((MenuLine *)menu_line_recs)[i].to_x0 = 0xA0 - (8 - i) * 30;
        ((MenuLine *)menu_line_recs)[i].to_x1 = 0xA0 - (8 - i) * 30;
        ((MenuLine *)menu_line_recs)[i].step = 0;
        ((MenuLine *)menu_line_recs)[i].from_x0 = ((MenuLine *)menu_line_recs)[i].x0;
        ((MenuLine *)menu_line_recs)[i].from_x1 = ((MenuLine *)menu_line_recs)[i].x1;
        ((MenuLine *)menu_line_recs)[i].from_y0 = ((MenuLine *)menu_line_recs)[i].y0;
        ((MenuLine *)menu_line_recs)[i].from_y1 = ((MenuLine *)menu_line_recs)[i].y1;
    }

    for (i = 0, j = 17; i < 17; i++, j++) {
        ((MenuLine *)menu_line_recs)[j].layer = 0;
        ((MenuLine *)menu_line_recs)[j].r = 0;
        ((MenuLine *)menu_line_recs)[j].g = 3;
        ((MenuLine *)menu_line_recs)[j].b = 0;
        base = (MenuLine *)menu_line_recs;
        base[j].to_y0 = 0xF0 - (8 - i) * 60;
        base[j].to_y1 = 0xF0 - (8 - i) * 60;
        base[j].from_x0 = base[j].x0;
        base[j].from_x1 = base[j].x1;
        base[j].from_y0 = base[j].y0;
        base[j].from_y1 = base[j].y1;
        base[i].step = 0;
    }

    base[8].step = 1;
    base[25].step = 1;
}

/* Briefing screen setup. Resets the per-run state: clears and sets a run of globals, takes the
   entry D_800B8040[msel_choice] and the record for menu_mission, and picks
   brief_menu_count from bit 0x400 of the settings word. */
void brief_init(void)
{
    int t;

    D_800B8620 = 0;
    sys_heap_used = D_800B84CC;
    t = D_800B8040[msel_choice];
    game_state->mission = menu_mission;
    game_state->wingman = -1;
    game_state->wingman_ac = -1;
    game_state->wingman_order = -1;
    D_800B8710 = msel_choice;
    brief_data = t;
    menu_targets = (unsigned char *)menu_mission_targets(menu_mission);
    menu_title = 1;
    if (brief_mode != 0)
        brief_mode = 1;
    brief_frames = 0;
    brief_text_state = 0;
    brief_page = 0;
    D_800B8014 = 0;
    brief_page_timer = 0;
    brief_caption_timer = 0;
    brief_pages = ((BriefHead *)brief_data)->page_count;
    brief_caption_count = ((BriefHead *)brief_data)->caption_count;
    if (game_state->flags & 0x400)
        brief_menu_count = 3;
    else
        brief_menu_count = 2;
    D_800B864C = 1;
    brief_view_setup = 1;
    D_800B86D4 = 8;
    menu_wipe_tick = -1;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of both briefing entries' captions: the count at
   word 1, the 0x28-byte captions from 0x908. */
void brief_load_captions(void)
{
    int i, j;

    for (i = 0; i < 2; i++)
        for (j = 0; j < *(int *)(D_800B8040[i] + 4); j++)
            caption_glyphs_load((unsigned char *)(D_800B8040[i] + 0x908 + j * 0x28));
}
#endif

/* Briefing screen (menu screen 4): sets up on entry, then runs the text
   pages, the Take Off / Information / Exit menu or the target information
   view by brief_mode. */
void brief_frame(void) {
    if (D_800B8620 == 1) {
        brief_init();
    }
    SetGeomScreen(0x180);
    switch (brief_mode) {
    case 0:
        brief_text_frame();
        break;
    case 2:
        brief_info_frame();
        break;
    case 1:
    default:
        brief_menu_frame();
        break;
    }
    menu_draw_bg(D_800B86D4);
    brief_frames = brief_frames + 1;
    SetGeomScreen(0x180);
}

/* Starts the briefing text: the narration stream for the chosen mission
   (cdq_stream_ctl), and text box entry 0 on the first page at
   brief_data + 8. */
void brief_text_init(void)
{
    Win *p;
    Win *e;
    unsigned short va;

    cdq_stream_ctl(1, 0, D_800B8710 + 3);

    D_800B864C = 0;
    win_active = 0;

    win_recs->mode = 0;
    win_recs->state = 3;

    e = (Win *)(*(unsigned char *)&D_800B8521 * 44 + (int)win_recs);
    p = win_recs;

    p->x = p->from_x = e->x;
    p->y = p->from_y = e->y;
    p->w = p->from_w = e->w;
    va = e->h;

    p->to_x = 0x14;
    p->to_y = 0x28;
    p->to_w = 0x118;
    p->text_dx = p->text_dy = 0xC;
    p->to_h = 0x58;
    p->step = 0;
    p->clut = 0;
    p->h = p->from_h = va;

    win_recs->font_on = 0;

    p = win_recs;
    p->text_mode = -1;
    p->text_pos = 0;
    p->text = brief_data + 8;
    p->bright = 0xA;

    brief_trail_on = 1;
    brief_path = brief_data + USA_FRG(0x3500, 0x3A40);

    brief_path_start();
}

/* Briefing text pages, per frame (text at brief_data + 8, 0x90 bytes a
   page). Steps the win_recs page: advances the brief_page_timer/brief_page and
   brief_caption_timer/D_800B8014 counters, runs brief_open_frame or brief_view_frame by
   brief_text_state and acts on the pad_pressed and pad_repeat bits.
   France, Germany and Japan also print caption D_800B8014 (0x90 bytes each,
   0x28 in Japan, from brief_data + 0x908), and the pad steps through those
   instead. */
void brief_text_frame(void)
{
    int t;
    int v;


    if (D_800B864C == 1) {
        brief_text_init();
    }

    if (cdq_get_stream_index() == -1) {
        cdq_stream_ctl(1, 1, 1);
    }

    win_count = 1;
    MENU_CAPTION((char *)(brief_data + 0x908 + D_800B8014 * USA_JPN(0x90, 0x28)));
    if (MB->text_mode == 1) {
        if (brief_page < brief_pages - 1) {
            brief_page_timer++;
        }
    }

    if (D_800B8014 < brief_caption_count - 1) {
        menu_draw_arrow(2, 0x12C, 0x1C0);
        brief_caption_timer++;
    }

    if (brief_page_timer == (brief_text_durations[menu_mission] / 2 + 0x78) / brief_pages) {
        brief_page_timer = 0;
        brief_page++;
        t = brief_page * 0x90 + 8;
        MB->text_mode = 0;
        MB->text_pos = 0;
        MB->text = brief_data + t;
    }

    if (brief_caption_timer == brief_text_durations[menu_mission] / brief_caption_count) {
        brief_caption_timer = 0;
        D_800B8014++;
    }

    if (brief_text_state == 0) {
        brief_text_state = brief_open_frame();
    } else if (brief_text_state == 1) {
        brief_view_frame();
    }

    if (brief_text_state == 1) {
        if (MB->text_mode < 0) {
            MB->text_mode = 0;
        }

        v = brief_text_state;
        if (v == 1) {
#ifdef HAS_CAPTION
            if ((pad_pressed & 0x4000000) ? D_800B8014 == brief_caption_count - 1
                                         : (pad_pressed & 0x2000000) != 0) {
#else
            if ((pad_pressed & 0x4000000) ? brief_page == brief_pages - 1
                                         : (pad_pressed & 0x2000000) != 0) {
#endif
                do { /* FAKE(block): kept from the matched draft; purpose unknown */
                D_800B8521 = 0;
                D_800B864C = v;
                brief_mode++;
                menu_snd_queue |= 2;
                } while (0);
            }
                if (pad_repeat & 0x4000000) {
#ifdef HAS_CAPTION
                    if (D_800B8014 < brief_caption_count - 1) {
                        D_800B8014++;
                        brief_caption_timer = 0;
                        menu_snd_queue |= 0x80;
                    }
#else
                    Win *p = win_recs;

                    if (p->text_mode == 1) {
                        if (brief_page < brief_pages - 1) {
                            int u;
                            brief_page++;
                            u = brief_page * 0x90 + 8;
                            p->text_mode = 0;
                            p->text_pos = 0;
                            brief_page_timer = 0;
                            p->text = brief_data + u;
                            menu_snd_queue |= 0x80;
                        }
                    } else {
                        p->text_mode = 1;
                        brief_page_timer = 0;
                        menu_snd_queue |= 0x80;
                    }
#endif
                }
        }
    }

    if (pad_pressed & 0x8000000) {
        if (!(game_state->flags & 0x400)) {
            menu_page_step = -1;
        }
        D_800B8620 = 1;
        menu_snd_queue |= 4;
    }
}

/* Sets up the briefing menu: "Take Off", "Information" and "Exit"
   (str_take_off, str_information, str_exit). Entries 0-2 of the win_recs
   records: state bytes in a loop,
   then fixed positions and sizes, entries 1 and 2 copying entry 0's
   position. */
void brief_menu_init(void)
{
    Win *p, *q, *r, *s;
    int i;

    D_800B864C = 0;
    win_active = 0;

    for (i = 0; i < 3; i++) {
        win_recs[i].state = 4;
        win_recs[i].bright = 0xB;
        p = EN(i);
        p->font_on = 0;
        p->step = 0;
        q = EN(i);
        q->clut = 7;
        q->text_dy = 0xC;
        q->text_dx = 0xC;
        r = EN(i);
        r->text_pos = 0;
        r->text_mode = 0;
    }

    p = &win_recs[0];
    p->to_x = 0x14;
    p->to_y = 0x28;
    p->to_w = 0x50;
    p->to_h = 0x28;
    p->text = (int)str_take_off;
    p[1].text_dx = 8;
    p[1].to_w = p[1].w = p[1].from_w = 0x50;
    p[1].to_h = p[1].h = p[1].from_h = 0x28;
    p[1].to_x = 0x78;
    p[1].to_y = 0x28;
    p->from_x = p->x;
    p->from_y = p->y;
    p->from_w = p->w;
    p->from_h = p->h;
    p[1].x = p[1].from_x = p->to_x;
    p[1].y = p[1].from_y = p->to_y;
    s = &win_recs[0];
    s[1].text = (int)str_information;
    s[2].x = s[2].from_x = s->to_x;
    s[2].y = s[2].from_y = s->to_y;
    s[2].to_x = 0xDC;
    s[2].to_w = s[2].w = s[2].from_w = 0x50;
    s[2].to_y = s[2].to_h = s[2].h = s[2].from_h = 0x28;
    s[2].text = (int)str_exit;
}

/* Briefing menu, per frame: "Take Off" asks for request 9 and, after the
   wipe, steps to the support or the aircraft select screen; "Information"
   opens the target information view (brief_mode = 2); the third entry is
   shown only with bit 0x400 of the settings word.
   Flags the selected entry D_800B8521 in the entry table, moves the
   selection on the up/down bits of pad_pressed and acts on a confirm. */
void brief_menu_frame(void)
{
    int i, r;
    int d78;
    unsigned char sel;

    if (D_800B864C == 1)
        brief_menu_init();

    if (cdq_get_stream_index() != 1)
        cdq_stream_ctl(1, 1, 1);

    if (brief_path_key == *(short *)(brief_path + 0xC)) {
        brief_trail_on = 0;
        brief_path = brief_data + USA_FRG(0x3900, 0x3B80);
        brief_path_start();
    }

    if (game_state->flags & 0x400)
        win_count = 3;
    else
        win_count = 2;

    for (i = 0; i < win_count; i++) {
        if (i == *(unsigned char *)&D_800B8521)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    if (menu_wipe_tick < 0) {
        brief_view_frame();
    } else {
        win_count = 1;
        D_800B86D4 = -1;
        if (menu_wipe_step(1, 0x10) == 1) {
            if (*(int *)(brief_data + USA_FRG(0xC28, 0x1208)) == 0 || (save_slot_rec->wingman_down[0] != 0 && save_slot_rec->stage_mission[0] != 0))
                r = 2;
            else
                r = 1;
            *(volatile int *)&menu_page_step = r; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
            D_800B8620 = 1;
            brief_trail_on = 0;
            brief_path = *(volatile int *)&brief_data + USA_FRG(0x3900, 0x3B80); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        }
    }

    if (menu_wipe_tick < 0) {
        unsigned char c = *(unsigned char *)&D_800B8521;
        if (c != 0 && (pad_pressed & 0x800000)) {
            D_800B8521 = c - 1;
            menu_snd_queue |= 1;
        } else {
            unsigned char d = *(unsigned char *)&D_800B8521;
            if (d < brief_menu_count - 1 && (pad_pressed & 0x1000000)) {
                D_800B8521 = d + 1;
                menu_snd_queue |= 1;
            }
        }
    }

    d78 = pad_pressed;
    if (d78 & 0x6000000) {
        sel = *(unsigned char *)&D_800B8521;
        if (sel == 0) {
            if (menu_wipe_tick < 0) {
                menu_page_step = 9;
                menu_snd_queue |= 0x20;
            }
        } else if (sel == 1) {
            brief_mode = 2;
            D_800B864C = sel;
            menu_snd_queue |= 2;
        } else if (sel == 2) {
            sys_mode_done = 1;
            sys_next_mode = sel;
            snd_play(2, 0x54, 0x54);
        }
    } else if (d78 & 0x8000000) {
        if (menu_wipe_tick < 0) {
            menu_page_step = -1;
        }
        D_800B8620 = 1;
        menu_snd_queue |= 4;
    }
}

/* Target information view setup (briefing "Information").
   Sets up entity 0's box and text fields, finds the first of the 0x40-byte
   records at brief_data + USA_FRG(0x12FC, 0x183C) whose flag byte has the bit of the current
   slot (index left in D_800B8330), and places both camera moves from the
   record's three shorts and the positions at cam_view_eye and cam_view_at. */
void brief_info_init(void)
{
    int idx;
    int mask;
    unsigned char *rec;
    int s38, s3A, s3C;
    unsigned short w30, w32, w34, w36;
    Win *p;
    Win *q;

    idx = save_slot_rec->level;
    D_800B864C = 0;
    brief_trail_on = 0;
    win_active = 0;
    win_recs->mode = 1;
    win_recs->state = 3;

    p = win_recs;
    w30 = p[1].x;
    w32 = p[1].y;
    w34 = p[1].w;
    w36 = p[1].h;
    p->to_x = 0xDC;
    p->to_y = 0x28;
    p->clut = 3;
    p->text_dx = 8;
    p->step = 0;
    p->from_x = w30;
    p->x = w30;
    p->from_y = w32;
    p->y = w32;
    p->from_w = w34;
    p->w = w34;
    p->to_w = w34;
    p->from_h = w36;
    p->h = w36;
    p->to_h = w36;

    win_recs->text_dy = 0xC;
    win_recs->font_on = 0;

    q = win_recs;
    q->text_pos = 0;
    q->text = (int)D_800AF144;
    q->text_mode = 0;
    q->bright = 0xA;

    mask = 1 << idx;
    brief_labels_on = 1;
    D_800B8330 = 0;
    rec = (unsigned char *)brief_data + USA_FRG(0x12FC, 0x183C);
    while ((*rec & mask) == 0) {
        D_800B8330 = D_800B8330 + 1;
        rec = (unsigned char *)brief_data + USA_FRG(0x12FC, 0x183C) + (D_800B8330 << 6);
    }

    D_800BC5CC.w[0] = cam_view.at.vx + brief_map_ox;
    D_800BC5CC.w[1] = cam_view.at.vy;
    D_800BC5CC.w[2] = brief_map_oz - cam_view.at.vz;
    s38 = *(short *)(rec + 0x38);
    D_800BC5DC[0] = s38;
    s3A = *(short *)(rec + 0x3A);
    D_800BC5E0[0] = s3A;
    s3C = *(short *)(rec + 0x3C);
    D_800BC5E4[0] = s3C;
    D_800BC5A8.w[0] = cam_view.eye.vx + brief_map_ox;
    D_800BC5A8.w[1] = cam_view.eye.vy;
    D_800BC5A8.w[2] = brief_map_oz - cam_view.eye.vz;
    D_800BC5B8[0] = s38;
    D_800BC5BC = s3A - 0x258;
    D_800BC5C0 = s3C + 0x190;
    D_800BC5E4[2] = 1;
    (&D_800BC5C0)[2] = 1;

    brief_info_panel_init();
}

/* Sets up the information panel record menu_boxes[0] (type 6, opening,
   fixed rectangle). */
void brief_info_panel_init(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->flags = 6;
    p->state = 1;
    q = menu_boxes;
    q->kind = 1;
    q->tx = 0x38;
    q->ty = 0x60;
    q->tw = 0x44;
    q->timer = 0;
    q->x = 0;
    q->sx = 0;
    q->y = 0;
    q->sy = 0;
    q->w = 0;
    q->sw = 0;
    q->h = 0;
    q->sh = 0;
    q->th = 0x74;
}

/* Target information view, per frame: shows the record's name, rank text
   (ROOKIE, VETERAN, ACE, TOP GUN by save_slot_rec[0]) and type label (TARGET,
   ENEMY, GUARD, HOLD FIRE, FRIEND by its byte 1).
   On input moves D_800B8330 up or down to the next
   record (of the count at brief_data + 0x12F8) that is not 0x55 and has the
   current bit set, then starts and steps the 20-frame interpolations
   towards its position. */
void brief_info_frame(void) {
    /* ALIAS: The vectors at cam_view_eye and cam_view_at_y seen sized (small data) in
       this function only; the rest of the unit reaches them unsized. */
    extern int bd1f8[2] __asm__("cam_view_eye");
    extern int bd20c[1] __asm__("cam_view_at_y");
    VECTOR tmp;
    unsigned char found = 0;
    unsigned char moving = 0;
    int m;
    unsigned char *r;
    unsigned char *q;
    unsigned char *b;

    m = 1 << save_slot_rec->level;
    if (D_800B864C == 1) {
        brief_info_init();
    }
    win_count = 1;
    if (pad_pressed & 0x5000000) {
        menu_snd_queue |= 0x80;
        if (++D_800B8330 == ((N12F8 *)brief_data)->n) {
            if (pad_pressed & 0x4000000) {
            quit:
                brief_info_exit();
                return;
            }
            D_800B8330 = 0;
        }
        q = (unsigned char *)brief_data + D_800B8330 * 64;
        goto up_test; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: up/down scans closed by backward gotos) */
    up_next:
        b = (unsigned char *)brief_data;
        if (++D_800B8330 == ((N12F8 *)b)->n) {
            if (pad_pressed & 0x4000000) goto quit;
            D_800B8330 = 0;
        }
        q = b + D_800B8330 * 64;
    up_test:
        if (q[USA_FRG(0x12FD, 0x183D)] == 0x55) goto up_next;
        if (!(q[USA_FRG(0x12FC, 0x183C)] & m)) goto up_next;
        found = 1;
    } else if (pad_pressed & 0x800000) {
        menu_snd_queue |= 0x80;
        STEP_DOWN();
        goto down_test;
    down_next:
        STEP_DOWN();
    down_test:
        if (q[USA_FRG(0x12FD, 0x183D)] == 0x55) goto down_next;
        if (!(q[USA_FRG(0x12FC, 0x183C)] & m)) goto down_next;
        found = 1;
    }
    r = (unsigned char *)brief_data + (D_800B8330 * 64 + USA_FRG(0x12FC, 0x183C));
    if (found == 1) {
        int x, y, z;
        D_800BC5CC.w[0] = cam_view.at.vx + brief_map_ox;
        D_800BC5CC.w[1] = bd20c[0];
        D_800BC5CC.w[2] = brief_map_oz - cam_view.at.vz;
        D_800BC5DC[0] = x = *(short *)(r + 0x38);
        D_800BC5E0[0] = y = *(short *)(r + 0x3A);
        D_800BC5E4[0] = z = *(short *)(r + 0x3C);
        D_800BC5A8.w[0] = bd1f8[0] + brief_map_ox;
        D_800BC5A8.w[1] = bd1f8[1];
        D_800BC5A8.w[2] = brief_map_oz - bd1f8[2];
        D_800BC5B8[0] = x;
        D_800BC5BC = y - 600;
        D_800BC5C0 = z + 400;
        D_800BC5EC[0] = found;
        D_800BC5C8[0] = found;
    }
    {
        int *c = D_800BC5EC;
        if (D_800BC5EC[0] > 0) {
            moving = 1;
            if (D_800BC5EC[0] >= 20) {
                *(V16 *)&cam_view.at = *(V16 *)D_800BC5DC;
                *c = 0;
                D_800BC5A4[0] = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                cam_view.at = tmp;
                *c = *c + 1;
            }
        }
    }
    {
        int *c = D_800BC5C8;
        if (D_800BC5C8[0] > 0) {
            moving = 1;
            if (D_800BC5C8[0] >= 20) {
                *(V16 *)&cam_view.eye = *(V16 *)D_800BC5B8;
                *c = 0;
                D_800BC5A4[0] = cam_distance_xz(&cam_view);
            } else {
                tmp = vec_lerp((VECTOR *)(c - 8), (VECTOR *)(c - 4), *c, 20);
                *(VECTOR *)bd1f8 = tmp;
                *c = *c + 1;
            }
        }
    }
    if (menu_boxes->state == 0) {
        menu_font_clut = 0;
        menu_font = 0;
        menu_print((int)(r + 4), 0x1B, 0x32);
        menu_font = 0;
        if ((r + save_slot_rec->level)[0x34] == 0) {
            menu_print((int)str_rookie, 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 1) {
            menu_print((int)str_veteran, 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 2) {
            menu_print((int)str_ace, 0x1B, 0x80);
        } else if ((r + save_slot_rec->level)[0x34] == 3) {
            menu_print((int)str_top_gun, 0x1B, 0x80);
        }
        menu_font = 4;
        menu_print((int)(r + 0x2C), 0x1B, 0x6C);
        menu_font = 0;
        if (r[1] == 'T') {
            menu_box_band(menu_boxes, 2, 4);
            menu_font_clut = -0x178;
            menu_print((int)str_target, 0x1B, 0x4F);
        } else if (r[1] == 'E') {
            menu_box_band(menu_boxes, 2, 5);
            menu_font_clut = -0x174;
            menu_print((int)str_enemy, 0x1B, 0x4F);
        } else if (r[1] == 'G') {
            menu_box_band(menu_boxes, 2, 0);
            menu_font_clut = -0x175;
            menu_print((int)str_guard, 0x1B, 0x4F);
        } else if (r[1] == 'H') {
            menu_box_band(menu_boxes, 2, 0);
            menu_font_clut = -0x175;
            menu_print((int)str_hold_fire, 0x1B, 0x4F);
        } else if (r[1] == 'F') {
            menu_box_band(menu_boxes, 2, -0x16E);
            menu_font_clut = -0x16C;
            menu_print((int)str_friend, 0x1B, 0x4F);
        }
        if (found == 1) {
            menu_boxes->state = 3;
            menu_boxes->sx = menu_boxes->x;
            menu_boxes->sy = menu_boxes->y;
            menu_boxes->sw = menu_boxes->w;
            menu_boxes->sh = menu_boxes->h;
        }
    }
    menu_font = 1;
    if (!moving) {
        if (menu_page_switching == 0) {
            cam_orbit(&cam_view, -4, D_800BC5A4[0]);
        }
    } else {
        int x = cam_view.at.vx;
        int z = cam_view.at.vz;
        int ox, oz;
        brief_map_cx = (x >> 7) - 8;
        brief_map_cz = (z >> 7) - 8;
        if (brief_map_cx < 0) brief_map_cx = 0;
        if (brief_map_cz < 0) brief_map_cz = 0;
        if (brief_map_cx >= 0x70) brief_map_cx = 0x6F;
        if (brief_map_cz >= 0x70) brief_map_cz = 0x6F;
        ox = (brief_map_cx + 8) << 7;
        oz = (brief_map_cz + 8) << 7;
        brief_map_ox = ox;
        brief_map_oz = oz;
        cam_view.at.vx = x - ox;
        cam_view.at.vz = oz - z;
        bd20c[0] = bd20c[0];
        bd1f8[0] = bd1f8[0] - ox;
        bd1f8[2] = oz - bd1f8[2];
        bd1f8[1] = bd1f8[1];
    }
    brief_view_frame();
    if (pad_pressed & 0xA000000) {
        menu_snd_queue |= 4;
        brief_info_exit();
    }
    menu_box_step(menu_boxes);
}

/* Leaves the target information view for the briefing menu. */
void brief_info_exit(void) { D_800B864C = 1; brief_mode = 1; D_800B8521 = 0; brief_path = brief_data + USA_FRG(0x3900, 0x3B80); brief_path_start(); menu_snd_queue |= 4; }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of both briefing entries' wingman order texts:
   the count at 0xC28, the 0x28-byte records from 0xC2C, text at 4. */
void sup_load_captions(void)
{
    int i, j, n;
    unsigned char *p;

    for (i = 0; i < 2; i++) {
        n = *(int *)(D_800B8040[i] + 0xC28);
        p = (unsigned char *)D_800B8040[i] + 0xC2C;
        for (j = 0; j < n; j++)
            caption_glyphs_load(p + j * 0x28 + 4);
    }
}
#endif

/* Allocates the textured quads of the support screen's four sprite sets, two buffers
   each, and fills in their fixed texture and screen coordinates. */
void sup_init_prims(void)
{
    POLY_FT4 *p;
    int i;
    int j;

    D_800B7FD4 = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        D_800B7D08[i] = (POLY_FT4 *)sys_heap_alloc(0x78);
        D_800B8118[i] = (POLY_FT4 *)sys_heap_alloc(0x78);
        D_800B83F8[i] = (POLY_FT4 *)sys_heap_alloc(0x50);

        p = D_800B7FD4 + i;
        *(u32 *)p = 0x09000000;
        *(u32 *)((u8 *)p + 4) = 0x2C808080;
        p->tpage = 0x3C;
        SetSemiTrans(p, 1);
        p->clut = 0x7A8E;
        p->u0 = 0x78;
        p->v0 = 0xC0;
        p->u1 = 0x7F;
        p->v1 = 0xC0;
        p->u2 = 0x78;
        p->v2 = 0xCF;
        p->u3 = 0x7F;
        p->v3 = 0xCF;

        for (j = 0; j < 3; j++) {
            p = D_800B8118[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            p->clut = 0x7A88;
            p->u0 = 0;
            p->v0 = 0xC8;
            p->u1 = 0x10;
            p->v1 = 0xC8;
            p->u2 = 0;
            p->v2 = 0xE8;
            p->u3 = 0x10;
            p->v3 = 0xE8;
            if (j == 0) {
                p->x0 = 0x99;
                p->y0 = 0xFC;
                p->x1 = 0xA9;
                p->y1 = 0xFC;
                p->x2 = 0x99;
                p->y2 = 0x11C;
                p->x3 = 0xA9;
                p->y3 = 0x11C;
            } else if (j == 1) {
                p->x0 = 0x88;
                p->y0 = 0x13C;
                p->x1 = 0x98;
                p->y1 = 0x13C;
                p->x2 = 0x88;
                p->y2 = 0x15C;
                p->x3 = 0x98;
                p->y3 = 0x15C;
            } else if (j == 2) {
                p->x0 = 0xA8;
                p->y0 = 0x13C;
                p->x1 = 0xB8;
                p->y1 = 0x13C;
                p->x2 = 0xA8;
                p->y2 = 0x15C;
                p->x3 = 0xB8;
                p->y3 = 0x15C;
            }

            p = D_800B7D08[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x94;
                p->y0 = 0xF5;
                p->x1 = 0xAE;
                p->y1 = 0xF5;
                p->x2 = 0x94;
                p->y2 = 0x125;
                p->x3 = 0xAE;
                p->y3 = 0x125;
                p->u0 = 0x44;
                p->v0 = 0xC8;
                p->u1 = 0x5D;
                p->v1 = 0xC8;
                p->u2 = 0x44;
                p->v2 = 0xF7;
                p->u3 = 0x5D;
                p->v3 = 0xF7;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x2A;
                p->v0 = 0xC8;
                p->u1 = 0x43;
                p->v1 = 0xC8;
                p->u2 = 0x2A;
                p->v2 = 0xF7;
                p->u3 = 0x43;
                p->v3 = 0xF7;
            } else if (j == 2) {
                p->clut = 0x7A8C;
                p->x0 = 0xA3;
                p->y0 = 0x135;
                p->x1 = 0xBD;
                p->y1 = 0x135;
                p->x2 = 0xA3;
                p->y2 = 0x165;
                p->x3 = 0xBD;
                p->y3 = 0x165;
                p->u0 = 0x10;
                p->v0 = 0xC8;
                p->u1 = 0x29;
                p->v1 = 0xC8;
                p->u2 = 0x10;
                p->v2 = 0xF7;
                p->u3 = 0x29;
                p->v3 = 0xF7;
            }
        }

        for (j = 0; j < 2; j++) {
            p = D_800B83F8[i] + j;
            *(u32 *)p = 0x09000000;
            *(u32 *)((u8 *)p + 4) = 0x2C808080;
            p->tpage = 0x1C;
            if (j == 0) {
                p->clut = 0x7A8D;
                p->x0 = 0x84;
                p->y0 = 0xF8;
                p->x1 = 0x92;
                p->y1 = 0xF8;
                p->x2 = 0x84;
                p->y2 = 0x100;
                p->x3 = 0x92;
                p->y3 = 0x100;
                p->u0 = 0x60;
                p->v0 = 0xC8;
                p->u1 = 0x6D;
                p->v1 = 0xC8;
                p->u2 = 0x60;
                p->v2 = 0xCF;
                p->u3 = 0x6D;
                p->v3 = 0xCF;
            } else if (j == 1) {
                p->clut = 0x791A;
                p->u0 = 0x60;
                p->v0 = 0xC0;
                p->u1 = 0x73;
                p->v1 = 0xC0;
                p->u2 = 0x60;
                p->v2 = 0xC7;
                p->u3 = 0x73;
                p->v3 = 0xC7;
            }
        }
    }
}

/* Support screen setup. Resets the state of a screen: counters and flags, copies of D_800B84CC,
   of the halfword at 0x58 of the save_slot_rec record and of the word at 0xC28
   of the brief_data block, the two vectors at cam_view_eye and cam_view_at, and
   D_800BC5A4 from cam_distance_xz; calls cdq_stream_ctl(1, 1, 2) unless
   cdq_get_stream_index returns 2. */
void sup_init(void)
{
    D_800B8620 = 0;
    sup_setup = 1;
    sup_state = 0;
    sup_with = 0;
    D_800B8618 = 2;
    sup_order_cursor = 0;
    sys_heap_used = D_800B84CC;
    sup_wingman = save_slot_rec->wingman;
    sup_order_count = ((Blk7EFC_C28 *)brief_data)->wC28;
    D_800B86E8 = -1;
    D_800B8268 = -1;
    D_800B82A0 = 1;
    cam_view_eye[0] = 0;
    cam_view.eye.vy = -100;
    cam_view.eye.vz = 0x4B0;
    cam_view.at.vx = 0;
    cam_view.at.vy = -100;
    cam_view.at.vz = 800;
    D_800BC5A4[0] = cam_distance_xz((CamView *)(cam_view_eye - 8));
    if (cdq_get_stream_index() != 2)
        cdq_stream_ctl(1, 1, 2);
}

/* Lays out the support choice: entries 0 and 1 "No Support" and "With
   Support" (sup_choice_labels), 2 and 3 the wingmen "SLASH" and "EDGE"
   (sup_wingman_names). Entries 0 and 1 from entry 0,
   2 and 3 from entry 1, with fixed sizes and the words of sup_choice_labels and
   sup_wingman_names. */
void sup_choice_layout(void)
{
    int i;
    Win *p1, *p2;
    Win *q1, *q2, *q3;
    unsigned short u;
    unsigned short t;

    sup_setup = 0;
    win_active = 0;
    for (i = 0; i < 2; i++) {
        win_recs[i].state = 2;
        p1 = EN(i);
        p1->from_x = p1->x = win_recs[0].to_x;
        p1->from_y = p1->y = win_recs[0].to_y;
        p1->from_w = p1->w = win_recs[0].to_w;
        t = win_recs[0].to_h;
        p1->to_y = i * 60 + 0x28;
        p1->font_on = 0;
        p1->to_x = 0x78;
        p1->to_w = 0x50;
        p1->to_h = 0x28;
        p1->step = 0;
        p1->h = t;
        p1->from_h = t;
        p2 = EN(i);
        p2->clut = 7;
        p2->text_mode = 0;
        p2->text_pos = 0;
        p2->text = sup_choice_labels[i];
    }
    win_recs[0].text_dx = 8;
    win_recs[1].text_dx = 3;
    for (i = 2; i < 4; i++) {
        win_recs[i].state = 0;
        q1 = EN(i);
        q1->from_x = q1->x = win_recs[1].to_x;
        q1->from_y = q1->y = win_recs[1].to_y;
        q1->from_w = q1->w = win_recs[1].to_w;
        u = win_recs[1].to_h;
        q1->font_on = 0;
        q1->to_y = 0x64;
        q1->to_w = 0x3C;
        q1->to_h = 0x28;
        q1->step = 0;
        q1->h = u;
        q1->from_h = u;
        q2 = EN(i);
        q2->clut = 7;
        q2->text_dy = 0xC;
        q3 = EN(i);
        q3->text_pos = 0;
        q3->text_mode = 0;
        q3->text = sup_wingman_names[i - 2];
    }
    win_recs[2].to_x = 0x28;
    win_recs[2].text_dx = 6;
    win_recs[3].to_x = 0xDC;
    win_recs[3].text_dx = 0xA;
}

/* Fills in the three 0x24-byte records at menu_boxes. */
void sup_panels_init(void) {
    int i;

    menu_boxes->flags = 3;
    menu_boxes[1].flags = 7;
    menu_boxes[2].flags = 7;
    menu_boxes->state = 1;
    menu_boxes[1].state = menu_boxes[2].state = 5;
    for (i = 0; i < 3; i++) {
        menu_boxes[i].kind = 1;
        menu_boxes[i].timer = 0;
        menu_boxes[i].x = 0x140;
        menu_boxes[i].sx = 0x140;
        menu_boxes[i].y = 0x1E0;
        menu_boxes[i].sy = 0x1E0;
        menu_boxes[i].w = 0;
        menu_boxes[i].sw = 0;
        menu_boxes[i].h = 0;
        menu_boxes[i].sh = 0;
    }
    menu_boxes->tx = 0xA0;
    menu_boxes->ty = 0x12C;
    menu_boxes->tw = 0x44;
    menu_boxes->th = 0x88;
    menu_boxes[1].tx = 0x46;
    menu_boxes[1].ty = 0x12C;
    menu_boxes[1].tw = 0x48;
    menu_boxes[1].th = 0x120;
    menu_boxes[2].tx = 0xFA;
    menu_boxes[2].ty = 0x12C;
    menu_boxes[2].tw = 0x48;
    menu_boxes[2].th = 0x120;
}

/* Lays out the wingman order list (orders such as "Cover my tail." from
   sup_order_texts), one row per 0x28-byte record. The list screen's entry
   records (EN): the entry after the
   sup_order_count rows takes the rectangle of entry sup_wingman + 2 and the label
   sup_wingman_names[sup_wingman], the one after it a fixed rectangle and the label of
   the selected row's byte 0x24 (through menu_ac_types and menu_obj_names); then each
   row entry gets the first one's rectangle, its own line 0x36 apart and the
   label sup_order_texts[] of its 0x28-byte record at brief_data + 0xC2C. */
void sup_order_layout(void)
{
    char *rec;
    char *base;
    Win *p1, *p2, *p3, *p4;
    Win *q1, *q2, *q3, *q4, *q5, *q6;
    int i;
    int n;
    unsigned short t;
    unsigned short u;

    base = (char *)brief_data;
    sup_setup = 0;
    win_active = sup_order_count;
    win_recs[sup_order_count].state = 3;
    p1 = EN(sup_order_count);
    p1->from_x = p1->x = win_recs[sup_wingman + 2].x;
    p1->from_y = p1->y = win_recs[sup_wingman + 2].y;
    p1->from_w = p1->w = win_recs[sup_wingman + 2].w;
    t = win_recs[sup_wingman + 2].h;
    p1->to_x = 0x28;
    p1->to_y = 0x28;
    p1->to_w = 0x50;
    p1->to_h = 0x28;
    p1->bright = 0xB;
    p1->h = t;
    p1->from_h = t;
    p2 = EN(sup_order_count);
    p2->font_on = 0;
    p2->step = 0;
    p3 = EN(sup_order_count);
    p3->text_dy = 0xC;
    p3->text_dx = 0xC;
    p4 = EN(sup_order_count);
    p4->text_mode = 0;
    p4->text_pos = 0;
    p4->text = sup_wingman_names[sup_wingman];

    n = sup_order_count + 1;
    win_recs[n].state = 3;
    q1 = EN(n);
    q1->bright = 0xB;
    q1->x = 0x28;
    q1->from_x = 0x28;
    q1->y = 0x28;
    q1->from_y = 0x28;
    q1->w = 0x50;
    q1->from_w = 0x50;
    q1->h = 0x28;
    q1->from_h = 0x28;
    q1->to_x = 0x82;
    q1->to_y = 0x28;
    q1->to_w = 0x50;
    q1->to_h = 0x28;
    q2 = EN(n);
    q2->font_on = 0;
    q2->step = 0;
    q3 = EN(n);
    q3->text_dy = 0xC;
    q3->text_dx = 0xC;
    rec = base + USA_FRG(0xC2C, 0x120C);
    q4 = EN(n);
    q4->text_mode = 0;
    q4->text_pos = 0;
    q4->text = ((int *)menu_obj_names)[(unsigned char)menu_ac_types[*(unsigned char *)(rec + sup_order_cursor * USA_FRG(0x28, 8) + USA_FRG(0x24, 4))]];

    for (i = 0; i < sup_order_count; i++) {
        win_recs[i].state = 5;
        q5 = EN(i);
        q5->from_x = q5->x = win_recs[sup_order_count].to_x;
        q5->from_y = q5->y = win_recs[sup_order_count].to_y;
        q5->from_w = q5->w = win_recs[sup_order_count].to_w;
        u = win_recs[sup_order_count].to_h;
        q5->text_dy = 0xC;
        q5->text_dx = 0xC;
        q5->to_x = 0x3C;
        q5->to_w = 0xC8;
        q5->to_h = 0x28;
        q5->to_y = i * 0x36 + 0x64;
        q5->step = 0;
        q5->clut = 7;
        q5->h = u;
        q5->from_h = u;
        win_recs[i].font_on = 0;
        q6 = EN(i);
        q6->text_mode = 0;
        q6->text_pos = 0;
        /* FAKE(var): copy of rec; France and Germany need it for the
           register allocation, the other releases match without it */
        base = rec;
        q6->text = sup_order_texts[*(short *)(base + 2)];
        rec += USA_FRG(0x28, 8);
    }
}

/* Support screen (menu screen 5): sets up on entry, then runs the support
   choice ("No Support" / "With Support", wingman "SLASH" or "EDGE") or the
   wingman's order list by sup_state. */
void sup_frame(void) {
    if (D_800B8620 == 1) {
        sup_init();
    }
    if (sup_state == 1) {
        sup_order_frame();
    } else {
        sup_choice_frame();
    }
    menu_draw_bg(0);
}

/* Sets up the support choice page: entries, panels and page state. */
void sup_choice_init(void) { sup_choice_layout(); menu_title = 2; D_800B82A0 = 0; D_800B83E4 = 0; sup_panels_init(); menu_lines_init(); }

/* Starts the two wingman name entries (2 and 3) opening from entry 1
   ("With Support"). */
void sup_show_wingmen(void) {
    int i;
    for (i = 2; i < 4; i++) {
        Win *p;
        unsigned short x, y;
        win_recs[i].state = 5;
        x = win_recs[1].to_x;
        p = EN(i);
        p->x = x;
        p->from_x = x;
        y = win_recs[1].to_y;
        p->font_on = 0;
        p->step = 0;
        p->text_pos = 0;
        p->y = y;
        p->from_y = y;
        win_recs[i].text_mode = 0;
    }
    D_800B83E4 = 0;
}

#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3)
#define OTD (((Disp8008 *)D_800B8008)->ot[disp_buf])

/* Support choice page, per frame: "No Support" / "With Support" (page
   sup_with), then wingman SLASH or EDGE (sup_wingman); a wingman whose
   byte 0x5A/0x5B of save_slot_rec is set is shown "DOWN" and cannot be taken.
   pad_pressed input bits move the page
   (sup_with) and the cursor (sup_wingman), the cursor prims get their clut
   and animation frame from sup_anim, the prims are linked, and 0x6000000 /
   0x8000000 end the screen. Declared int with no value returned. */
int sup_choice_frame(void)
{
    int sel;
    int i;
    int n;
    POLY_FT4 *p;

    sel = -1;
    if (sup_setup == 1)
        sup_choice_init();
    n = sup_with;
    if (n <= 0) {
        if (pad_pressed & 0x400000) {
            sup_with = n + 1;
            sup_anim = 0;
            menu_snd_queue |= 1;
            sup_show_wingmen();
        }
    } else if (pad_pressed & 0x200000) {
        sup_with = n - 1;
        D_800B83E4 = 0;
        menu_snd_queue |= 1;
    }
    if (sup_with == 1) {
        win_count = 4;
        if (save_slot_rec->wingman_down[0] != 0) {
            sup_wingman = 1;
            sel = 0;
        } else if (save_slot_rec->wingman_down[1] != 0) {
            sup_wingman = 0;
            sel = 1;
        } else if (sup_wingman == 1 && (pad_pressed & 0x800000)) {
            sup_wingman = 0;
            D_800B83E4 = 0;
            sup_anim = 0;
            menu_snd_queue |= 1;
        } else if (sup_wingman == 0 && (pad_pressed & 0x1000000)) {
            sup_wingman = 1;
            D_800B83E4 = 0;
            sup_anim = 0;
            menu_snd_queue |= 1;
        }
        if (sup_wingman == 0) {
            if (menu_boxes[1].w == 0 &&
                menu_boxes[1].x == menu_boxes[1].tx)
                menu_boxes[1].state = 2;
            if (menu_boxes[2].w == menu_boxes[2].tw)
                menu_boxes[2].state = 4;
        } else {
            if (menu_boxes[1].w == menu_boxes[1].tw)
                menu_boxes[1].state = 4;
            if (menu_boxes[2].w == 0 &&
                menu_boxes[2].x == menu_boxes[2].tx)
                menu_boxes[2].state = 2;
        }
        menu_draw_arrow(1, 0x74, 0x78);
        menu_draw_arrow(0, 0xCC, 0x78);
    } else {
        win_count = 2;
        if (menu_boxes[1].state == 0)
            menu_boxes[1].state = 4;
        if (menu_boxes[2].state == 0)
            menu_boxes[2].state = 4;
    }
    if (menu_boxes->state == 0) {
        for (i = 0; i < 3; i++) {
            p = D_800B8118[disp_buf] + i;
            if (i > 0) {
                if (sup_with == 1 && i == sup_wingman + 1) {
                    if (sup_anim < 4)
                        p->clut = 0x7A8A;
                    else if (sup_anim < 8)
                        p->clut = 0x7A89;
                    else
                        p->clut = 0x7A88;
                } else
                    p->clut = 0x7A8F;
            }
            addPrim(OTD + 1, p);
        }
        p = D_800B7D08[disp_buf];
        addPrim(OTD, p);
        p = D_800B83F8[disp_buf];
        addPrim(OTD, p);
        if (sup_with == 1) {
            if (sup_anim > 0x10) {
                p = D_800B7D08[disp_buf] + 1;
                if (sup_anim < 0x20)
                    setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                else
                    setUV4(p, 0x2A, 0xC8, 0x43, 0xC8, 0x2A, 0xF7, 0x43, 0xF7);
                if (sup_wingman == 0)
                    setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                else
                    setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                addPrim(OTD, p);
                if (sel >= 0) {
                    p = D_800B7D08[disp_buf] + 2;
                    if (sup_anim < 0x20)
                        setUV4(p, 0x44, 0xC8, 0x5D, 0xC8, 0x44, 0xF7, 0x5D, 0xF7);
                    else
                        setUV4(p, 0x10, 0xC8, 0x29, 0xC8, 0x10, 0xF7, 0x29, 0xF7);
                    if (sup_wingman == 1)
                        setXY4(p, 0x83, 0x135, 0x9D, 0x135, 0x83, 0x165, 0x9D, 0x165);
                    else
                        setXY4(p, 0xA3, 0x135, 0xBD, 0x135, 0xA3, 0x165, 0xBD, 0x165);
                    addPrim(OTD, p);
                }
            }
            if (sup_anim > 0x30) {
                p = D_800B83F8[disp_buf] + 1;
                if (sup_wingman == 0)
                    setXY4(p, 0x9C, 0x13C, 0xB0, 0x13C, 0x9C, 0x144, 0xB0, 0x144);
                else
                    setXY4(p, 0x90, 0x13C, 0xA4, 0x13C, 0x90, 0x144, 0xA4, 0x144);
                addPrim(OTD, p);
            }
            sup_anim++;
        }
    }
    for (i = 0; i < 4; i++) {
        win_recs[i].mode = 0;
        if (i == sup_with) {
            if (i == 0)
                win_recs[0].mode = 2;
            else if (i == 1)
                win_recs[1].mode = i;
        }
        if (i == sup_wingman + 2)
            win_recs[i].mode = 2;
    }
    if (sup_state == 2) {
        sup_leave();
        return;
    }
    if (sup_with == 1 && menu_boxes[sup_wingman + 1].state == 0)
        sup_draw_wingmen();
    menu_font_clut = 4;
    if (save_slot_rec->wingman_down[0] != 0)
        menu_print((int)str_down, 0x32, 0xF0);
    if (save_slot_rec->wingman_down[1] != 0)
        menu_print((int)str_down, 0xE6, 0xF0);
    menu_font_clut = 0;
    menu_box_step(menu_boxes + 1);
    menu_box_step(menu_boxes + 2);
    menu_box_step(menu_boxes);
    menu_lines_step();
    if (pad_pressed & 0x6000000) {
        if (sup_with == 0) {
            sup_state = 2;
            game_state->wingman = -1;
            game_state->wingman_ac = -1;
            game_state->wingman_order = -1;
            menu_snd_queue |= 2;
        } else {
            sup_state = 1;
            sup_setup = 1;
            menu_snd_queue |= 2;
            game_state->wingman = sup_wingman;
            save_slot_rec->wingman = sup_wingman;
        }
    } else if (pad_pressed & 0x8000000) {
        menu_page_step = -1;
        D_800B8620 = 1;
        menu_snd_queue |= 4;
    }
}

/* Wingman order list setup: lays out the list, copies two vector blocks
   and sets the camera limits for the current side. */
void sup_order_init(void) {
    sup_order_layout();
    D_800BC5A8 = *(V16 *)&cam_view.eye;
    D_800BC5CC = *(V16 *)&cam_view.at;
    D_800B82A0 = 0;
    sup_order_cursor = 0;
    menu_title = 3;
    D_800B83E4 = 0;
    if (sup_wingman == 0) {
        D_800BC5DC[0] = 0x3C0;
        D_800BC5B8[0] = -0x7F8;
    } else {
        D_800BC5DC[0] = -0x3C0;
        D_800BC5B8[0] = 0x7F8;
    }
    D_800BC5E0[0] = -0x64;
    D_800BC5E4[0] = 0x3C0;
    D_800BC5BC = -0x428;
    D_800BC5C0 = 0x2F8;
}

/* Wingman order list, per frame: shows the chosen wingman's aircraft for the
   order under the cursor and stores wingman, aircraft and order in the work
   area on confirm. Update of a list with a cursor: steps sup_order_cursor up or down on bits of
   pad_pressed, refreshes the row entries in win_recs, passes the selected
   row's item to sup_draw_aircraft and stores the choice on two further bits.
   France and Germany: 8-byte order records (see sup_order_layout), and the
   order's caption printed from D_800B15AC. Japan prints the order record's
   text (at 4 in it) as the caption. */
void sup_order_frame(void)
{
    int n;
    char *p;
    int idx;
    unsigned char val;
    int i;

    n = 0;
    if (sup_setup == 1) {
        sup_order_init();
        n = 1;
    }

    p = (char *)brief_data + USA_FRG(0xC2C, 0x120C);

    if (sup_order_cursor < sup_order_count - 1 && (pad_pressed & 0x400000)) {
        sup_order_cursor = sup_order_cursor + 1;
        menu_snd_queue = menu_snd_queue | 1;
        n++;
    }
    else if (sup_order_cursor > 0 && (pad_pressed & 0x200000)) {
        sup_order_cursor = sup_order_cursor - 1;
        menu_snd_queue = menu_snd_queue | 1;
        n++;
    }

    if (save_slot_rec->ac_set == 0) {
        if (sup_wingman == 0) {
            idx = *(unsigned char *)(p + sup_order_cursor * USA_FRG(0x28, 8) + USA_FRG(0x24, 4));
        }
        else if (sup_wingman == 1) {
            idx = *(unsigned char *)(p + sup_order_cursor * USA_FRG(0x28, 8) + USA_FRG(0x25, 5));
        }
    }
    else {
        if (sup_wingman == 0) {
            idx = *(unsigned char *)(p + sup_order_cursor * USA_FRG(0x28, 8) + USA_FRG(0x26, 6));
        }
        else if (sup_wingman == 1) {
            idx = *(unsigned char *)(p + sup_order_cursor * USA_FRG(0x28, 8) + USA_FRG(0x27, 7));
        }
    }

    val = menu_ac_types[idx];

    if (n > 0) {
        Win *q;

        i = sup_order_count + 1;

        win_recs[i].state = 3;
        q = EN(i);
        q->font_on = 0;
        q->x = 0x28;
        q->from_x = 0x28;
        q->step = 0;
        win_recs[i].text_mode = 0;
        win_recs[i].text_pos = 0;
        win_recs[i].text = ((int *)menu_obj_names)[val];
    }

    for (i = 0; i < sup_order_count; i++) {
        if (i == sup_order_cursor)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    win_recs[sup_order_count].mode = 1;
    win_recs[sup_order_count + 1].mode = 1;
#ifdef REGION_FRA_GER
    {
        char *c = D_800B15AC[*(short *)(p + sup_order_cursor * 8 + 2)];
        win_count = sup_order_count + 2;
        func_8008BFE8(c);
    }
#elif defined(REGION_JAPAN)
    {
        char *c = p + sup_order_cursor * 0x28 + 4;
        win_count = sup_order_count + 2;
        MENU_CAPTION(c);
    }
#else
    win_count = sup_order_count + 2;
#endif

    sup_draw_aircraft(idx, 1);

    if (pad_pressed & 0x6000000) {
        GameState *obj;
        int prod;

        obj = game_state;
        prod = obj->wingman * sup_order_count;

        D_800B8620 = 1;
        obj->wingman_ac = val;
        menu_page_step = 1;
        menu_snd_queue = menu_snd_queue | 2;
        obj->wingman_order = prod + sup_order_cursor;
    }
    else if (pad_pressed & 0x8000000) {
        sup_state = 0;
        sup_with = 0;
        D_800B83E4 = 0;
        D_800B8620 = 1;
        sup_setup = 1;
        menu_snd_queue = menu_snd_queue | 4;
    }
}

/* Draws the wingman's aircraft (id entity) in the hangar view, loading it
   when it changes. Per-frame view step: on a new entity resets the counters, interpolates two
   vectors for 16 frames, then sets the geometry and draws the entity parts. */
void sup_draw_aircraft(int entity, int unused)
{
    int pad[18]; /* FAKE(pad): frame size */
    int vec[4];
    short rot[4];
    VECTOR out1;
    VECTOR out2;
    int *p;


    if (D_800B8740 != entity) {
        D_800B83E4 = 0;
        D_800B82A0 = 0;
        if (D_800B8740 < entity)
            D_800BC5D4[0] = -0x3C0;
        else
            D_800BC5D4[0] = 0x780;
        D_800B8740 = entity;
    }

    if (D_800B83E4 < 0x11) {
        p = (int *)&D_800BC5CC;
        out1 = vec_lerp((VECTOR *)p, (VECTOR *)(p + 4), D_800B83E4, 0x10);
        *(V16 *)&cam_view.at = *(V16 *)&out1;
        out2 = vec_lerp((VECTOR *)(p - 9), (VECTOR *)(p - 5), D_800B83E4, 0x10);
        *(V16 *)&cam_view.eye = *(V16 *)&out2;
        D_800B83E4 = D_800B83E4 + 1;
    }

    if (D_800B82A0 >= 0x41) {
        if (sup_wingman != 0)
            sup_orbit_step = 3;
        else
            sup_orbit_step = -3;
        cam_view_eye_y[0] =
            mat_sin(((D_800B82A0 - 0x40) << 3) & 0xFF8) / 24 - 0x460;
        cam_orbit((CamView *)&cam_view_eye_y[-9], sup_orbit_step, D_800BC5A4[0]);
    } else {
        D_800BC5A4[0] = cam_distance_xz(&cam_view);
    }

    D_800B82A0++;
    SetGeomScreen(D_800B7680 + 0x80);
    SetGeomOffset(0xA0, 0x140);
    cam_apply(&cam_view, (int)&cam_view.eye);

    if (D_800B86E8 != entity) {
        hgr_load_aircraft(entity, entity);
        D_800B86E8 = entity;
    }

    if (sup_wingman == 0) {
        vec[0] = -0x3C0;
        rot[1] = -0x400;
    } else {
        vec[0] = 0x3C0;
        rot[1] = 0x400;
    }
    vec[1] = 0;
    vec[2] = -0x3C0;
    rot[2] = 0;
    rot[0] = 0;

    cam_model_matrix(&cam_view, vec, rot);

    if (D_800B82A0 >= 0x31) {
        hgr_draw_floor();
        hgr_draw_props();
        mmdl_render_aircraft(entity, entity, 1);
        mmdl_render_aircraft(entity + 0x10, entity, 1);
        mmdl_render_aircraft(entity + 0x20, entity, 1);
    } else {
        mmdl_render_dark(entity, entity, 1);
    }

    SetRotMatrix(&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Draws the two wingman models with the view matrix at cam_view, then a
   flickering bar and a black cover that shrinks as D_800B83E4 counts up. */
void sup_draw_wingmen(void)
{
    int pad[10]; /* FAKE(pad): frame size */
    VECTOR v;
    SVECTOR c;
    int pad2[8]; /* FAKE(pad): frame size */
    int x, y, w, t;
    POLY_FT4 *p;
    TILE *tile;
    int *m;

    cam_view_at[0] = 0;
    cam_view_at_y[0] = 0;
    cam_view_at_z[0] = 0;
    cam_view_eye[0] = 0;
    cam_view_eye_y[0] = 0;
    cam_view_eye_z[0] = -0x690;

    SetGeomOffset(sup_wingman == 0 ? 0x46 : 0xFA, 0x1B8);
    SetGeomScreen(D_800B7680 + 0x80);

    m = (int *)&cam_view;
    cam_apply((CamView *)m, (int)(m + 8));

    v.vy = 0;
    v.vz = 0;
    v.vx = -m[8];

    if ((unsigned)(D_800B83E4 - 0x119) < 0xFF)
        c.vy = 0xF80;
    else
        c.vy = (D_800B83E4 - 0x20) << 4;

    if (sup_wingman == 1)
        c.vy = -c.vy;

    c.vz = 0;
    c.vx = 0;
    cam_model_matrix(&cam_view, (int *)&v, &c);

    if (sup_wingman == 0) {
        mmdl_render_gt(D_800B8164[6]);
        mmdl_render_gt(D_800B8164[5]);
    } else {
        mmdl_render_gt(D_800B8164[7]);
        mmdl_render_gt(D_800B8164[8]);
    }

    SetRotMatrix(&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);

    t = D_800B83E4;
    if (t < 0x118) {
        x = 0xD7;
        y = t + 0xA0;
        if (sup_wingman == 0)
            x = 0x23;

        w = frame_counter % 60 + (frame_counter & 0xF);

        if (frame_counter % 3 == 0) {
            p = D_800B7FD4 + disp_buf;
            p->x0 = x + w - 4;
            p->y0 = y - 8;
            p->x1 = x + w + 4;
            p->y1 = y - 8;
            p->x2 = x + w - 4;
            p->y2 = y + 8;
            p->x3 = x + w + 4;
            p->y3 = y + 8;
            addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf], p);
        }

        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        tile->tag.code &= ~2;
        tile->x0 = x;
        tile->y0 = y;
        tile->w = w;
        tile->h = 2;
        tile->tag.r0 = 0xC0;
        tile->tag.g0 = 0xE0;
        tile->tag.b0 = 0xC0;
        addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, tile);
        menu_tile_count++;

        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        tile->tag.code &= ~2;
        tile->x0 = x + 1;
        tile->y0 = y;
        tile->w = 0x3C;
        tile->h = 0x118 - D_800B83E4;
        tile->tag.r0 = tile->tag.g0 = tile->tag.b0 = 0;
        addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, tile);
        menu_tile_count++;
    }

    D_800B83E4 += D_800B83E4 < 0x218 ? 4 : 1;
}

/* After "No Support": moves the camera away and then steps to the next
   menu screen. */
void sup_leave(void) {
    cam_view_at_z[0] -= 0x7D0;
    if (cam_view_at_z[0] < -0x707) {
        menu_page_step = 1;
        D_800B8620 = 1;
    }
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Aircraft select screen setup. Lists the aircraft owned (the enabled
   entries of the save_slot_rec
   record in D_800BC780 (acsel_count of them, acsel_cursor the current one),
   clears the screen state, places the two camera vectors at cam_view_eye and
   cam_view_at for the current entry and copies them to both camera records as
   position and target, then loads the current entry and a neighbour with
   hgr_load_aircraft. The second vector's x is stored as p[4] and read back as
   cam_view_at (one object under two symbols). */
void acsel_init(void)
{
    int i;
    int n;
    SaveSlot *base;
    int v;
    int *p;
    int neg;

    i = 0;
    n = 0;
    D_800B8620 = 0;
    menu_title = 4;
    acsel_count = 0;
    acsel_cursor = 0;
    sys_heap_used = D_800B84CC;

    for (; i < 16; i++) {
        base = save_slot_rec;
        if (base->ac_seen[i] != 0) {
            if (base->last_ac == i)
                acsel_cursor = n;
            D_800BC780[n] = i;
            n++;
            acsel_count++;
        }
    }

    acsel_takeoff_tick = 0;
    p = &cam_view.eye.vx;

    acsel_takeoff_end = 0xC0;
    acsel_takeoff = 0;
    D_800B86A4 = 0;
    acsel_slide_timer = 0;
    D_800B83E4 = 0;
    D_800B82A0 = 0;
    acsel_frames = 0;
    acsel_skip = 0;
    acsel_path_index = 0;

    cam_view.eye.vy = -800;
    cam_view.eye.vz = 1800;
    cam_view.at.vy = -100;
    cam_view.at.vz = 100;
    D_800B819C = 0x180;
    D_800B81A0 = 0x180;

    v = -acsel_cursor * 3000;
    *p = v + 800;
    p[4] = v;
    CAM[0].from = *(V16 *)p;

    CAM[1].from = *(V16 *)&cam_view.at;
    CAM[0].to.w[0] = -acsel_cursor * 3000 + 800;
    CAM[0].to.w[1] = -800;
    CAM[0].to.w[2] = 1800;
    CAM[1].to.w[0] = -acsel_cursor * 3000;
    CAM[1].to.w[1] = -100;
    CAM[1].to.w[2] = 100;

    D_800BC5A4[0] = cam_distance_xz((CamView *)(p - 8));
    hgr_load_aircraft(D_800BC780[acsel_cursor], acsel_cursor);

    if (acsel_count >= 2) {
        if (acsel_cursor + 1 < acsel_count)
            hgr_load_aircraft(D_800BC780[acsel_cursor + 1], acsel_cursor + 1);
        else
            hgr_load_aircraft(D_800BC780[acsel_cursor - 1], acsel_cursor - 1);
    }

    neg = -1;
    acsel_load_index = neg;
    acsel_layout();
    menu_wipe_tick = neg;
    if (cdq_get_stream_index() != 2)
        cdq_stream_ctl(1, 1, 2);
    pad_repeat = 0;
}

/* Copies the position of menu entry sup_order_cursor (entry 0 when sup_wingman is
   0) to the selected entry acsel_cursor, then sets up the acsel_count entries
   spaced 100 apart around the selected one, each other entry taking its
   position from the selected entry's x and its own fields. `idx`, `cd` and
   `b` are reused in the loop for the selected index, the entry address and
   the table base. */
void acsel_layout(void)
{
    int idx;
    int cd;
    int i;
    int b;

    if (sup_wingman == 0)
        idx = 0;
    else
        idx = sup_order_cursor;
    cd = acsel_cursor;
    b = (int)win_recs;
    {
        Win *d = (Win *)(cd * 0x2C + b);
        Win *s = (Win *)(idx * 0x2C + b);
        d->from_x = d->x = s->x;
        d->from_y = d->y = s->y;
        d->from_w = d->w = s->w;
        win_active = cd;
        d->from_h = d->h = s->h;
    }
    for (i = 0; i < acsel_count; i++) {
        win_recs[i].state = 4;
        {
            Win *p;
            b = (int)win_recs;
            cd = i * 0x2C + b;
            p = (Win *)cd;
            idx = acsel_cursor;
            p->to_x = (i - idx) * 100 + 0x78;
            p->to_y = 0x28;
            p->to_w = 0x50;
            p->to_h = 0x28;
            if (i != idx) {
                Win *s = (Win *)(idx * 0x2C + b);
                p->from_x = p->x = s->to_x;
                p->from_y = p->y = p->to_y;
                p->from_w = p->w = p->to_w;
                p->from_h = p->h = p->to_h;
            }
        }
        {
            Win *e = EN(i);
            e->font_on = 0;
            e->step = 0;
            e->clut = 7;
        }
        {
            Win *e = EN(i);
            e->text_dy = 0xC;
            e->text_dx = 0xC;
        }
        {
            Win *e = EN(i);
            e->text_mode = 1;
            e->text_pos = 0;
            e->text = ((int *)menu_obj_names)[((unsigned char *)menu_ac_types)[D_800BC780[i]]];
        }
    }
}

/* When menu_wipe_step(0, 0x20) reports 1, records entry acsel_cursor (its byte
   at D_800BC780) in the work areas and bumps its two counters; input bits
   0x6000000 set acsel_takeoff, bits 0x8000000 set D_800B8620 and the
   menu_page_step request. Declared int: retail leaves v0 live at its exits. */
/* Aircraft select screen (menu screen 6), per frame. */
/* PROTO: declared int although it returns no value; retail leaves v0 live at its exits */
int acsel_frame(void)
{
    int i;
    int c;
    GameState *p;
    unsigned char *r;
    int t;
    int v;
    int a;
    int b;
    unsigned char u;
    unsigned char *q;

    if (D_800B8620 == 1)
        acsel_init();

    if (menu_wipe_tick < 0) {
        acsel_input();
        acsel_draw(acsel_cursor, 0);
        menu_draw_bg(0);
    } else if (menu_wipe_step(0, 0x20) == 1) {
        i = acsel_cursor;
        q = (unsigned char *)menu_ac_types;
        p = game_state;
        c = D_800BC780[i];
        D_800B801C = i;
        do { } while (0); /* FAKE(block): keeps the loads below after the store */
        r = (unsigned char *)save_slot_rec;
        p->aircraft = q[c];
        r += c;
        u = r[0x40];
        if (u < 0xFA)
            r[0x40] = u + 1;

        c = ((unsigned char *)menu_ac_types)[c];
        v = save_sys_rec->ac_flown[c];
        if (v < 0x7FFF) {
            if (v < 0)
                save_sys_rec->ac_flown[c] = 0;
            save_sys_rec->ac_flown[c] =
                save_sys_rec->ac_flown[c] + 1;
        }

        sys_mode_done = 1;
        do { } while (0); /* FAKE(block): as above */
        {
            SaveSlot *r2 = save_slot_rec;
            GameState *p2 = game_state;
            SaveSys *m2;
            a = r2->aces_down;
            m2 = save_sys_rec;
            b = p2->flags;
            sys_next_mode = 4;
            p2->aces_down = a;
            m2->flags = b;
        }
    }

    if (pad_pressed & 0x6000000) {
        t = win_recs[0].state;
        if (t == 1) {
            acsel_takeoff = t;
            save_slot_rec->last_ac = D_800BC780[acsel_cursor];
            return;
        }
    }

    if (pad_pressed & 0x8000000) {
        t = win_recs[0].state;
        if (t == 1) {
            D_800B8620 = 1;
            if (menu_wipe_tick < 0 && acsel_takeoff == 0) {
                if (save_slot_rec->wingman_down[0] != 0 && save_slot_rec->wingman_down[1] != 0)
                    menu_page_step = -2;
                else if (*(int *)(brief_data + USA_FRG(0xC28, 0x1208)) == 0)
                    menu_page_step = -2;
                else
                    menu_page_step = -1;
            }
            snd_stop(0x18);
            snd_stop(0x1A);
            menu_snd_queue |= 4;
        }
    }
}

/* Aircraft select cursor. Update of a row of acsel_count entries with a
   cursor acsel_cursor: once every
   entry is in state 1 the bits of pad_repeat step the cursor, the entries
   are given new target positions and hgr_unpack_aircraft is called for the row
   acsel_load_index after a delay counted in D_800B86A4. */
void acsel_input(void)
{
    int moved;
    int i;
    int count;
    Win *p;

    moved = 0;

    if (acsel_takeoff != 1 && win_recs[acsel_cursor].state == 1 && menu_page_step == 0) {
        count = acsel_count;
        for (i = 0; i < count; i++) {
            if (win_recs[i].state != 1) break;
        }
        if (i == acsel_count) {
            if (pad_repeat & 0x1000000) {
                if (acsel_cursor < i - 1) {
                    moved = 1;
                    acsel_cursor = acsel_cursor + 1;
                    acsel_slide_dir = 1;
                    acsel_slide_timer = 0;
                    acsel_load_index = acsel_cursor + 1;
                    menu_snd_queue = menu_snd_queue | 1;
                }
            } else if (pad_repeat & 0x800000) {
                if (acsel_cursor > 0) {
                    moved = 1;
                    acsel_cursor = acsel_cursor - 1;
                    acsel_slide_dir = -1;
                    acsel_slide_timer = 0;
                    acsel_load_index = acsel_cursor;
                    menu_snd_queue = menu_snd_queue | 1;
                }
            }

            if (acsel_cursor > 0 &&
                win_recs[acsel_cursor].state == 1) {
                menu_draw_arrow(1, 0xC, 0x60);
            }
            if (acsel_cursor < acsel_count - 1 &&
                win_recs[acsel_cursor].state == 1) {
                menu_draw_arrow(0, 0x12C, 0x60);
            }
        }
    }

    if (D_800B86A4 == 1) {
        /* PROTO: the call passes a second argument the callee does not take. */
        ((void (*)(int, int))hgr_unpack_aircraft)(D_800BC780[acsel_load_index], acsel_load_index);
        D_800B86A4 = 0;
    } else if (D_800B86A4 == 0xF) {
        D_800B86A4 = 1;
    } else if (moved == 1) {
        if (acsel_load_index >= 0 && acsel_load_index < acsel_count) {
            if (D_800B83E4 >= 2) D_800B83E4 = D_800B83E4 - 1;
            if (D_800B82A0 >= 2) D_800B82A0 = D_800B82A0 - 1;
            D_800B86A4 = 0xF;
        }
    }

    if (moved == 1) {
        for (i = 0; i < acsel_count; i++) {
            win_recs[i].state = 3;
            p = EN(i);
            p->to_x = 100 * (i - acsel_cursor) + 0x78;
            p->step = 0;
            p->from_x = p->x;
        }
    }

    for (i = 0; i < acsel_count; i++) {
        if (i == acsel_cursor)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    win_count = acsel_count;
}


/* Draws the hangar with aircraft k and its neighbour, and the take-off run
   once an aircraft is chosen (acsel_takeoff). Camera step for entry k: while acsel_slide_dir is set, slides the camera 3000
   units sideways over 12 frames (saving and restoring the camera records in
   acsel_saved_cams); otherwise steps along the six-point path in acsel_path_eye and
   acsel_path_target. Then sets the view matrix, runs the acsel_takeoff sequence and
   draws entry k and the next one. */
void acsel_draw(int k, int a1)
{
    Blk32 m;
    int gap[2]; /* FAKE(pad): frame size */
    short r[4];
    Blk32 m2;
    int v[4];
    VECTOR ra;
    VECTOR rb;
    S96 tab;
    int *cnt;
    int lim;
    int d;
    int i;
    int j;
    int t;
    int u;

    if (acsel_slide_dir != 0) {
        if (acsel_slide_timer == 0) {
            acsel_saved_cams = D_800BC5A0;
            CAM[0].from = *(V16 *)&cam_view.eye;
            CAM[1].from = *(V16 *)&cam_view.at;
            CAM[0].to = *(V16 *)&cam_view.eye;
            CAM[1].to = *(V16 *)&cam_view.at;
            d = 3000;
            if (acsel_slide_dir > 0)
                d = -3000;
            CAM[0].to.w[0] += d;
            CAM[1].to.w[0] += d;
            acsel_saved_cams.c[0].from.w[0] += d;
            acsel_saved_cams.c[1].from.w[0] += d;
            acsel_saved_cams.c[0].to.w[0] += d;
            acsel_saved_cams.c[1].to.w[0] += d;
            acsel_saved_proj_from = D_800B819C;
            acsel_saved_proj_to = D_800B81A0;
            D_800B81A0 = D_800B8068;
            D_800B819C = D_800B8068;
        }
        cnt = &acsel_slide_timer;
        lim = 12;
        acsel_frames = 0;
        if (acsel_slide_timer == lim) {
            acsel_slide_dir = 0;
            D_800BC5A0 = acsel_saved_cams;
            D_800B819C = acsel_saved_proj_from;
            D_800B81A0 = acsel_saved_proj_to;
        }
    }
    if (acsel_slide_dir == 0) {
        i = acsel_path_index;
        if (D_800B82A0 == acsel_path_start[i]) {
            if (++acsel_path_index == 6)
                acsel_path_index = 0;
            D_800B83E4 = 0;
            CAM[0].from = acsel_path_eye[i];
            CAM[1].from = acsel_path_target[i];
            CAM[0].to = acsel_path_eye[acsel_path_index];
            CAM[1].to = acsel_path_target[acsel_path_index];
            CAM[0].from.w[0] -= k * 3000;
            CAM[1].from.w[0] -= k * 3000;
            CAM[0].to.w[0] -= k * 3000;
            CAM[1].to.w[0] -= k * 3000;
            D_800B819C = acsel_path_proj[i];
            D_800B81A0 = acsel_path_proj[acsel_path_index];
        }
        if (D_800B82A0 >= acsel_path_start[5])
            D_800B82A0 = 0;
        cnt = &D_800B83E4;
        lim = acsel_path_len[acsel_path_index];
        D_800B82A0++;
    }
    acsel_frames++;
    if (*cnt <= lim) {
        ra = vec_lerp((VECTOR *)&CAM[1].from, (VECTOR *)&CAM[1].to, *cnt, lim);
        cam_view.at = ra;
        rb = vec_lerp((VECTOR *)&CAM[0].from, (VECTOR *)&CAM[0].to, *cnt, lim);
        cam_view.eye = rb;
        D_800B8068 = (D_800B81A0 - D_800B819C) * *cnt / lim + D_800B819C;
        *cnt += 1;
    }

    k = (0x5DC - cam_view.at.vx) / 3000;
    SetGeomScreen(D_800B8068);
    SetGeomOffset(0xA0, 0x140);
    cam_apply(&cam_view, (int)&cam_view.eye);
    m = *(Blk32 *)&cam_view.m;
    v[0] = cam_view.eye.vx + k * 3000;
    v[1] = cam_view.eye.vy;
    v[2] = cam_view.eye.vz;
    cam_set_eye((int *)&cam_view, v);
    SetTransMatrix(&cam_view);
    SetRotMatrix(&m);
    if (acsel_load_index == k) {
        hgr_upload_aircraft_tex(D_800BC780[k], k);
        acsel_load_index = -1;
    }
    if (acsel_frames == 0x10)
        menu_snd_queue |= 0x100;
    if (acsel_frames > 0x10) {
        hgr_draw_floor();
        hgr_draw_props();
        if (acsel_takeoff == 1) {
            tab = acsel_takeoff_pitch;
            if (acsel_takeoff_tick == 0) {
                snd_play(0x18, 0x30, 0x30);
                cdq_stream_ctl(2, 0, 0);
            }
            if (acsel_takeoff_tick < 0x40) {
                t = acsel_takeoff_tick * acsel_takeoff_tick >> 3;
                t = (t & 0x7F) + ((t & 0xFFF80) << 1);
                snd_set_note(0x18, t + 0x2100);
            }
            if (acsel_takeoff_tick == 0x40)
                snd_play(0x1A, 0x40, 0x40);
            v[0] = k * 3000;
            v[1] = 0;
            if (acsel_takeoff_tick > 0x40) {
                if (acsel_takeoff_tick == acsel_takeoff_end - 1)
                    u = acsel_takeoff_end - 0x42;
                else
                    u = acsel_takeoff_tick - 0x40;
                v[2] = -(u * u >> 3);
            } else
                v[2] = 0;
            if (acsel_takeoff_tick < 0x60)
                r[0] = tab.s[acsel_takeoff_tick] / 8;
            else
                r[0] = 0;
            r[2] = 0;
            r[1] = 0;
            cam_model_matrix(&cam_view, v, r);
            if (acsel_takeoff_tick >= 0x40 || (frame_counter & 1))
                acsel_takeoff_tick++;
            if (acsel_skip < 3) {
                if (pad_pressed & 0x4000000)
                    acsel_skip++;
                if (pad_pressed & 0x2000000)
                    acsel_skip = 3;
            }
            if (acsel_skip == 3) {
                acsel_skip = 4;
                acsel_takeoff_end = acsel_takeoff_tick + 1;
            }
            if (acsel_takeoff_tick == acsel_takeoff_end) {
                menu_page_step = 9;
                menu_snd_queue |= 0x20;
            }
        } else {
            acsel_skip = 0;
            acsel_takeoff_end = 0xC0;
            snd_stop(0x18);
            snd_stop(0x1A);
        }
        if (menu_page_switching == 1 && D_800B827C == menu_page_switching) {
            acsel_takeoff_tick = 0;
            win_count = 0;
            acsel_takeoff = 0;
        }
        mmdl_render_aircraft(D_800BC780[k], k, 0);
        r[2] = 0;
        r[1] = 0;
        r[0] = 0;
        RotMatrix(r, &m2);
        SetRotMatrix(&m);
        SetMulRotMatrix(&m2);
        mmdl_render_aircraft(D_800BC780[k] + 0x10, k, 0);
        mmdl_render_aircraft(D_800BC780[k] + 0x20, k, 0);
    } else {
        mmdl_render_ft(D_800B8164[2]);
        mmdl_render_dark(D_800BC780[k], k, 0);
    }

    if (acsel_takeoff_tick == 0 && menu_page_step == 0
        && win_recs->y == ((short *)win_recs)[0xD]) { /* FAKE(expr): to_y read signed; the field is unsigned for its other users */
        acsel_draw_gauges(D_800BC780[k++]);
    } else {
        if (acsel_takeoff_tick == 1) {
            menu_title = -1;
            for (j = 0; j < 16; j++) {
                win_active = -1;
                if (j != k) {
                    Win *e = EN(j);
                    *(short *)&e->to_y = -0x40;
                    e->state = 3;
                    e->from_x = e->x;
                    e->from_y = e->y;
                    e->from_w = e->w;
                    e->from_h = e->h;
                }
            }
        }
        k++;
    }

    v[0] = cam_view.eye.vx + k * 3000;
    if (k >= 0 && k < acsel_count) {
        v[1] = cam_view.eye.vy;
        v[2] = cam_view.eye.vz;
        cam_set_eye((int *)&cam_view, v);
        SetTransMatrix(&cam_view);
        SetRotMatrix(&m);
        if (acsel_load_index == k) {
            hgr_upload_aircraft_tex(D_800BC780[k], k);
            acsel_load_index = -1;
        }
        mmdl_render_dark(D_800BC780[k], k, 0);
        mmdl_render_ft(D_800B8164[2]);
        if (menu_tick & 0x20)
            func_8009029C(k, -0x3E8, -0x1388);
        else
            func_8009029C(k, 0x3E8, -0x1B58);
    }
    SetRotMatrix(&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

// name?: acsel_draw_marker (draws model D_800B8164[4] beside aircraft i; what it shows is not known)
void func_8009029C(int i, int x, int y) {
    int v[3];
    if (cam_view.m.m[0][2] > 0) {
        v[0] = cam_view.eye.vx + x + i * 3000;
    } else {
        v[0] = cam_view.eye.vx + y + i * 3000;
    }
    v[1] = cam_view.eye.vy;
    v[2] = cam_view.eye.vz;
    cam_set_eye((int *)&cam_view, v);
    SetTransMatrix((S32 *)&cam_view);
    SetRotMatrix((S32 *)&cam_view);
    mmdl_render_ft(D_800B8164[4]);
}

/* Allocates the hangar floor: two rings of 16 points (and a centre) at
   hgr_floor_rings and 32 shaded quads per buffer at hgr_floor_quads shading from the
   centre outwards to black; then the gauge primitives. */
void hgr_init_floor(void)
{
    int i;
    int j;
    int k;
    int n;
    int n0;
    unsigned char col[3][4];
    void **pp;
    void **pp2;
    char *p;
    char *base;
    POLY_G4 *q;

    j = 0;
    n0 = 0x400;
    pp = hgr_floor_rings;

    while (j < 2) {
        *pp = sys_heap_alloc(0x88);
        i = 0;
        pp2 = pp;
        n = n0;
        while (i < 0x10) {
            ((SVECTOR *)*pp2)[i].vx = (mat_sin(n) << j) >> 5;
            ((SVECTOR *)*pp2)[i].vy = 0;
            ((SVECTOR *)*pp2)[i].vz =
                (mat_sin(i << 8) << j) >> 5;
            n -= 0x100;
            i++;
        }
        j++;
        pp++;
    }

    p = (char *)hgr_floor_rings[0];
    base = (char *)hgr_floor_quads;
    *(short *)(p + 0x84) = 0;
    *(short *)(p + 0x82) = 0;
    *(short *)(p + 0x80) = 0;

    p = (char *)hgr_floor_rings[1];
    k = 0;
    *(short *)(p + 0x84) = 0;
    *(short *)(p + 0x82) = 0;
    *(short *)(p + 0x80) = 0;

    col[0][0] = 0x80;
    col[0][1] = 0x80;
    col[0][2] = 0xB0;
    col[1][0] = 0x60;
    col[1][1] = 0x60;
    col[1][2] = 0x90;
    col[2][0] = 0;
    col[2][1] = 0;
    col[2][2] = 0;

    while (k < 8) {
        *(void **)base = sys_heap_alloc(0x480);
        j = 0;
        while (j < 0x20) {
            q = (POLY_G4 *)*(void **)base + j;
            *(u32 *)&q->tag = 0x08000000;
            *(u32 *)&q->tag.r0 = 0x38000000;

            if (j < 0x10) {
                q->tag.r0    = col[0][0];
                q->tag.g0    = col[0][1];
                q->tag.b0    = col[0][2];
                q->r1  = col[1][0];
                q->g1  = col[1][1];
                q->b1  = col[1][2];
                q->r2 = col[0][0];
                q->g2 = col[0][1];
                q->b2 = col[0][2];
                q->r3 = col[1][0];
                q->g3 = col[1][1];
                q->b3 = col[1][2];
            } else {
                q->tag.r0    = col[1][0];
                q->tag.g0    = col[1][1];
                q->tag.b0    = col[1][2];
                q->r1  = col[2][0];
                q->g1  = col[2][1];
                q->b1  = col[2][2];
                q->r2 = col[1][0];
                q->g2 = col[1][1];
                q->b2 = col[1][2];
                q->r3 = col[2][0];
                q->g3 = col[2][1];
                q->b3 = col[2][2];
            }

            if (j != 0) {
                *(u32 *)(q - 1) =
                    (*(u32 *)(q - 1) & 0xFF000000) |
                    ((u32)q & 0xFFFFFF);
            }
            j++;
        }
        k += 4;
        base += 4;
    }

    acsel_init_gauges();
}

/* Draws the hangar floor. Projects two rings of 17 points with the GTE and
   fills the 32 quad texture
   coordinates of the ring primitives, then links the last one into the
   current ordering table. */
void hgr_draw_floor(void)
{
    struct {
        u16 uv[2][17][2];
        u16 out[2][17];
    } s;
    int i, j, k, m;
    int t0, t1;
    u16 *p;
    int idx;
    u32 *ot;

    i = 0;
    for (; i < 2; i++) {
        for (j = 0; j < 17; j++) {
            s.out[i][j] = RotTransPers((short *)((u8 *)hgr_floor_rings[i] + j * 8),
                                        s.uv[i][j], &t0, &t1);
        }
    }

    i = 0;
    for (; i < 32; i++) {
        p = (u16 *)((u8 *)hgr_floor_quads[disp_buf] + i * 0x24);
        if (i < 16) {
            m = i + 1;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][16][0];
            p[5] = s.uv[0][16][1];
            p[8] = s.uv[0][i][0];
            p[9] = s.uv[0][i][1];
            p[12] = s.uv[0][16][0];
            p[13] = s.uv[0][16][1];
            p[16] = s.uv[0][m][0];
            p[17] = s.uv[0][m][1];
        } else {
            k = i - 16;
            m = i - 15;
            if (m == 16) {
                m = 0;
            }
            p[4] = s.uv[0][k][0];
            p[5] = s.uv[0][k][1];
            p[8] = s.uv[1][k][0];
            p[9] = s.uv[1][k][1];
            p[12] = s.uv[0][m][0];
            p[13] = s.uv[0][m][1];
            p[16] = s.uv[1][m][0];
            p[17] = s.uv[1][m][1];
        }
    }

    idx = disp_buf;
    ot = (u32 *)(*(int *)(idx * 4 + D_800B8008 + 0x178) + 0x1FFC);
    setaddr(p, getaddr(ot));
    setaddr(*(int *)(idx * 4 + D_800B8008 + 0x178) + 0x1FFC, hgr_floor_quads[idx]);
}

/* Draws the hangar models D_800B8164[0], [1] and [3]. */
void hgr_draw_props(void) { mmdl_render_ft(D_800B8164[0]); mmdl_render_ft(D_800B8164[1]); mmdl_render_ft(D_800B8164[3]); }

/* Loads aircraft a for display slot b: unpacks its data and uploads its
   texture and palette. */
void hgr_load_aircraft(int a, int b) { hgr_unpack_aircraft(a); hgr_upload_aircraft_tex(a, b); }

/* Uploads the unpacked aircraft data at D_800B83D0 to VRAM: a 128-entry
   palette row and a 64x256 texture, at one of two places by the parity of
   slot a1. */
void hgr_upload_aircraft_tex(int a0, int a1) {
    u8 *p = D_800B83D0;
    RECT r, r2;
    r.x = (a1 & 1) ? 0x180 : 0x100;
    r.y = 0x1EA;
    r.w = 0x80;
    r.h = 1;
    LoadImage(&r, (u32 *)(p + 0x14));
    r2.x = (a1 & 1) ? 0x340 : 0x300;
    r2.y = 0;
    r2.w = 0x40;
    r2.h = 0x100;
    LoadImage(&r2, (u32 *)(p + ((*(unsigned *)(p + 8) >> 2) << 2) + 0x14));
    DrawSync(0);
}

/* Unpacks entry a of the aircraft archive D_800BC0F0 into D_800B83D0. */
void hgr_unpack_aircraft(int a) { lzss_decode((u8 *)((int)D_800BC0F0[0] + *(int *)((char *)D_800BC0F0[0] + a * 4 + 4)), D_800B83D0); }

/* Queues a box: six green TILE strokes marking its corners and edges, and
   a black semi-transparent TILE filling it. */
void menu_draw_frame(int x, int y, int w, int h)
{
    TILE *tile;
    int i;
    int code;

    for (i = 0; i < 6; i++) {
        tile = menu_tile_prims[disp_buf] + menu_tile_count;
        code = *((u8 *)tile + 7);
        *((u8 *)tile + 4) = 0;
        *((u8 *)tile + 5) = 0xFF;
        *((u8 *)tile + 6) = 0;

        code &= 0xFD;
        *((u8 *)tile + 7) = code;

        if (i == 0) {
            *((u16 *)((u8 *)tile + 8)) = x;
            *((u16 *)((u8 *)tile + 10)) = y + h;
            *((u16 *)((u8 *)tile + 12)) = w;
            *((u16 *)((u8 *)tile + 14)) = 2;
        } else if (i == 1) {
            *((u16 *)((u8 *)tile + 8)) = x + w / 2;
            *((u16 *)((u8 *)tile + 10)) = y + h - 8;
            *((u16 *)((u8 *)tile + 12)) = i;
            *((u16 *)((u8 *)tile + 14)) = 8;
        } else if (i == 2) {
            *((u16 *)((u8 *)tile + 8)) = x + w - 1;
            *((u16 *)((u8 *)tile + 10)) = y + h - 0x10;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 0x10;
        } else if (i == 3) {
            *((u16 *)((u8 *)tile + 8)) = x;
            *((u16 *)((u8 *)tile + 10)) = y;
            *((u16 *)((u8 *)tile + 12)) = w;
            *((u16 *)((u8 *)tile + 14)) = 2;
        } else if (i == 4) {
            *((u16 *)((u8 *)tile + 8)) = x + w / 2;
            *((u16 *)((u8 *)tile + 10)) = y + 2;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 8;
        } else if (i == 5) {
            *((u16 *)((u8 *)tile + 8)) = x + w - 1;
            *((u16 *)((u8 *)tile + 10)) = y + 2;
            *((u16 *)((u8 *)tile + 12)) = 1;
            *((u16 *)((u8 *)tile + 14)) = 0x10;
        }

        addPrim((u32 *)(*(u32 **)((disp_buf << 2) + D_800B8008 + 0x178) + 2),
                (u32 *)tile);
        menu_tile_count++;
    }

    tile = menu_tile_prims[disp_buf] + menu_tile_count;
    *((u8 *)tile + 4) = 0;
    *((u8 *)tile + 5) = 0;
    *((u8 *)tile + 6) = 0;
    *((u16 *)((u8 *)tile + 8)) = x;
    *((u16 *)((u8 *)tile + 10)) = y;
    *((u16 *)((u8 *)tile + 12)) = w;
    *((u16 *)((u8 *)tile + 14)) = h;

    *((u8 *)tile + 7) |= 2;

    addPrim((u32 *)(*(u32 **)((disp_buf << 2) + D_800B8008 + 0x178) + 3),
            (u32 *)tile);
    menu_tile_count++;
}

/* Allocates the 14 flat quads per buffer of the performance gauges and
   clears the seven bar widths at acsel_gauge_w. */
void acsel_init_gauges(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        acsel_gauge_prims[i] = (POLY_F4 *)sys_heap_alloc(0x150);
        for (j = 0; j < 14; j++) {
            SetPolyF4(acsel_gauge_prims[i] + j);
        }
    }
    for (j = 6; j >= 0; j--) {
        D_800BC248[j - 6] = 0;
    }
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the 24 aircraft captions (D_800B16D4). */
void acsel_load_captions(void)
{
    int i;

    for (i = 0; i < 0x18; i++)
        caption_glyphs_load(D_800B16D4[i]);
}
#endif

/* Draws the selected aircraft's performance gauges (Power, Defense,
   Mobility, Stability, Climbing ability, Air to air combat, Ground attack;
   str_stealth_fighter is "STEALTH FIGHTER"). Seven horizontal gauge bars with their
   labels: each bar's width
   in acsel_gauge_w moves towards value * 12 + 8 (the values come from row
   menu_ac_types[arg0] of the D_800B8650 table) by 1 or 2 per call, and is
   drawn as two flat quads in the colour acsel_gauge_colors[i] and a darker shade.
   Rows 9, 14, 15 and 23 get the extra label str_stealth_fighter. In Europe, at
   difficulty 0 the panel moves up 0x1C and a caption from D_800AF698 is
   drawn below it (func_8008A1C4); in France, Germany and Japan it moves up
   0x2C and the caption is D_800B16D4's (MENU_CAPTION). */
void acsel_draw_gauges(int arg0)
{
    int xs[7];
    int i;
    int y;
    int h;
    int id;
    unsigned char b, r, g;
    POLY_F4 *p;
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    int top;
#endif

    *(Blk28 *)xs = *(Blk28 *)acsel_gauge_labels;
    id = *(unsigned char *)(menu_ac_types + arg0);
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if (save_slot_rec->level == 0) {
#ifdef HAS_CAPTION
        top = 0xEC;
        MENU_CAPTION(D_800B16D4[id]);
#else
        top = 0xFC;
        func_8008A1C4(D_800AF698[id]);
#endif
    } else {
        top = 0x118;
    }
    menu_draw_frame(0, top, 0x80, 0xA0);
    y = top;
#else
    menu_draw_frame(0, 0x118, 0x80, 0xA0);
    y = 0x118;
#endif
    for (i = 0; i < 7; i++) {
        h = *(unsigned char *)(D_800B8650 + (id * 7 + i)) * 12 + 8;
        if (acsel_gauge_w[i] < h) {
            if (h - acsel_gauge_w[i] < 0x11)
                acsel_gauge_w[i] = acsel_gauge_w[i] + 1;
            else
                acsel_gauge_w[i] = acsel_gauge_w[i] + 2;
        }
        if (h < acsel_gauge_w[i]) {
            if (acsel_gauge_w[i] - h < 0x11)
                acsel_gauge_w[i] = acsel_gauge_w[i] - 1;
            else
                acsel_gauge_w[i] = acsel_gauge_w[i] - 2;
        }
        h = acsel_gauge_w[i];
        r = acsel_gauge_colors[i].r;
        g = acsel_gauge_colors[i].g;
        b = acsel_gauge_colors[i].b;
        p = &acsel_gauge_prims[disp_buf][i * 2];
        p->y2 = y + 0x18;
        p->y3 = y + 0x18;
        p->tag.r0 = r - 0x50;
        p->tag.g0 = g - 0x50;
        p->tag.b0 = b - 0x50;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->x3 = h;
        addPrim((P_TAG *)(*(unsigned int **)(D_800B8008 + disp_buf * 4 + 0x178) + 2), p);
        p = &acsel_gauge_prims[disp_buf][i * 2 + 1];
        if (h < 8)
            h = 8;
        p->tag.r0 = r;
        p->tag.g0 = g;
        p->tag.b0 = b;
        p->x0 = 0;
        p->y0 = y + 0x12;
        p->x1 = h;
        p->y1 = y + 0x12;
        p->x2 = 0;
        p->y2 = y + 0xE;
        p->x3 = h - 4;
        p->y3 = y + 0xE;
        addPrim((P_TAG *)(*(unsigned int **)(D_800B8008 + disp_buf * 4 + 0x178) + 2), p);
        menu_font = 4;
        menu_font_clut = 3;
        menu_print(xs[i], 0x11, y + 0x14);
        menu_font_clut = 1;
        menu_print(xs[i], 0x10, y + 0x12);
        y += 0x14;
    }
    if (id == 9 || id == 0xE || id == 0xF || id == 0x17)
        menu_print((int)str_stealth_fighter, 0x10, USA_EUR_JPN(0x104, top - 0x14));
    menu_font = 1;
    menu_font_clut = 0;
}

/* Makes the menu model tables absolute: D_800B8168 from the archive at
   D_800BC108, D_800B8164 from D_800BC104, and the sub-tables of models 12 and
   13 into mmdl_badge_models and mmdl_bonus_ac_models. */
void mmdl_init_tables(void)
{
    int i;
    int n;
    int *p;

    D_800B8168 = (int *)sys_heap_alloc(0x100);
    D_800B8164 = (int *)sys_heap_alloc(0x40);
    mmdl_badge_models = (int *)sys_heap_alloc(0x58);
    mmdl_bonus_ac_models = (int *)sys_heap_alloc(0x40);

    p = (int *)D_800BC108[0];
    n = *p;
    for (i = 0; i < n; i++) {
        D_800B8168[i] = D_800BC108[0] + p[i + 1];
    }

    p = (int *)D_800BC104[0];
    n = *p;
    for (i = 0; i < n; i++) {
        if (n < 0x10) {
            D_800B8164[i] = D_800BC104[0] + p[i + 1];
        }
    }

    p = ((int **)D_800B8164)[12];
    n = *p;
    for (i = 0; i < n; i++) {
        mmdl_badge_models[i] = (int)((int **)D_800B8164)[12] + p[i + 1];
    }

    p = ((int **)D_800B8164)[13];
    n = *p;
    for (i = 0; i < n; i++) {
        mmdl_bonus_ac_models[i] = (int)((int **)D_800B8164)[13] + p[i + 1];
    }
}

/* Like mmdl_render_ft, for mmdl_draw_f; also clears mmdl_flat_at_back before the call. */
void mmdl_render_f(int arg)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)scratch_save_buf;

    p[0] = *(int *)0x1F800000;
    p[1] = *(int *)0x1F800004;
    p[2] = *(int *)0x1F800008;
    p[3] = *(int *)0x1F80000C;
    p[4] = *(int *)0x1F800010;
    p[5] = *(int *)0x1F800014;
    p[6] = *(int *)0x1F800018;
    p[8] = *(int *)0x1F800020;
    p[9] = *(int *)0x1F800024;
    p[10] = *(int *)0x1F800028;
    p[11] = *(int *)0x1F80002C;
    p[12] = *(int *)0x1F800030;
    p[13] = *(int *)0x1F800034;
    p[14] = *(int *)0x1F800038;
    p[15] = *(int *)0x1F80003C;
    p[16] = *(int *)0x1F800040;
    p[17] = *(int *)0x1F800044;
    p[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + disp_buf * 4 + 0x178);
    u = *(int *)(sys_draw_ctx + 0x14);
    *(int *)0x1F8003E8 = 30000;
    mmdl_flat_at_back = 0;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    mmdl_draw_f((unsigned char *)arg);

    q = (int *)scratch_save_buf;
    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Saves the scratchpad words 0..0x48 (except 0x1C) into scratch_save_buf, sets up
   the camera slots at 0x1F8003D8..E8, runs mmdl_draw_ft and restores them. */
void mmdl_render_ft(int arg)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)scratch_save_buf;

    p[0] = *(int *)0x1F800000;
    p[1] = *(int *)0x1F800004;
    p[2] = *(int *)0x1F800008;
    p[3] = *(int *)0x1F80000C;
    p[4] = *(int *)0x1F800010;
    p[5] = *(int *)0x1F800014;
    p[6] = *(int *)0x1F800018;
    p[8] = *(int *)0x1F800020;
    p[9] = *(int *)0x1F800024;
    p[10] = *(int *)0x1F800028;
    p[11] = *(int *)0x1F80002C;
    p[12] = *(int *)0x1F800030;
    p[13] = *(int *)0x1F800034;
    p[14] = *(int *)0x1F800038;
    p[15] = *(int *)0x1F80003C;
    p[16] = *(int *)0x1F800040;
    p[17] = *(int *)0x1F800044;
    p[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + disp_buf * 4 + 0x178);
    u = *(int *)(sys_draw_ctx + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    mmdl_draw_ft((unsigned char *)arg);

    q = (int *)scratch_save_buf;
    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Saves the scratchpad words to scratch_save_buf, sets the OT and primitive buffer
   pointers, draws model a with mmdl_draw_gt and restores the scratchpad. */
void mmdl_render_gt(int a)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)scratch_save_buf;

    p[0] = *(int *)0x1F800000;
    p[1] = *(int *)0x1F800004;
    p[2] = *(int *)0x1F800008;
    p[3] = *(int *)0x1F80000C;
    p[4] = *(int *)0x1F800010;
    p[5] = *(int *)0x1F800014;
    p[6] = *(int *)0x1F800018;
    p[8] = *(int *)0x1F800020;
    p[9] = *(int *)0x1F800024;
    p[10] = *(int *)0x1F800028;
    p[11] = *(int *)0x1F80002C;
    p[12] = *(int *)0x1F800030;
    p[13] = *(int *)0x1F800034;
    p[14] = *(int *)0x1F800038;
    p[15] = *(int *)0x1F80003C;
    p[16] = *(int *)0x1F800040;
    p[17] = *(int *)0x1F800044;
    p[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + disp_buf * 4 + 0x178);
    u = *(int *)(sys_draw_ctx + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    mmdl_draw_gt(a, -1, 0);

    q = (int *)scratch_save_buf;
    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Allocates the mmdl_aircraft (32) and mmdl_aircraft_flat (16) pointer tables and
   fills them with the entries of the table at D_800BC0F4[0], made absolute;
   entries from 32 on go to mmdl_aircraft_flat. */
void mmdl_init_aircraft_tables(void)
{
    int *h;
    int n;
    int i;

    mmdl_aircraft = (int *)sys_heap_alloc(0x80);
    mmdl_aircraft_flat = (int *)sys_heap_alloc(0x40);
    h = (int *)D_800BC0F4[0];
    n = h[0];
    for (i = 0; i < n; i++) {
        if (i < 32) {
            mmdl_aircraft[i] = (int)D_800BC0F4[0] + h[i + 1];
        } else {
            mmdl_aircraft_flat[i - 32] = (int)D_800BC0F4[0] + h[i + 1];
        }
    }
}

/* Saves the scratchpad words to scratch_save_buf, sets the OT and primitive buffer
   pointers, draws mmdl_aircraft entry a with mmdl_draw_gt (or, from 0x20 on,
   mmdl_aircraft_flat entry a - 0x20 with mmdl_draw_f) and restores the scratchpad. */
void mmdl_render_aircraft(int a, int b, int c)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)scratch_save_buf;

    ((ScratchSave *)p)->w[0] = *(int *)0x1F800000;
    ((ScratchSave *)p)->w[1] = *(int *)0x1F800004;
    ((ScratchSave *)p)->w[2] = *(int *)0x1F800008;
    ((ScratchSave *)p)->w[3] = *(int *)0x1F80000C;
    ((ScratchSave *)p)->w[4] = *(int *)0x1F800010;
    ((ScratchSave *)p)->w[5] = *(int *)0x1F800014;
    ((ScratchSave *)p)->w[6] = *(int *)0x1F800018;
    ((ScratchSave *)p)->w[8] = *(int *)0x1F800020;
    ((ScratchSave *)p)->w[9] = *(int *)0x1F800024;
    ((ScratchSave *)p)->w[10] = *(int *)0x1F800028;
    ((ScratchSave *)p)->w[11] = *(int *)0x1F80002C;
    ((ScratchSave *)p)->w[12] = *(int *)0x1F800030;
    ((ScratchSave *)p)->w[13] = *(int *)0x1F800034;
    ((ScratchSave *)p)->w[14] = *(int *)0x1F800038;
    ((ScratchSave *)p)->w[15] = *(int *)0x1F80003C;
    ((ScratchSave *)p)->w[16] = *(int *)0x1F800040;
    ((ScratchSave *)p)->w[17] = *(int *)0x1F800044;
    ((ScratchSave *)p)->w[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + disp_buf * 4 + 0x178);
    u = ((int *)sys_draw_ctx)[5];
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    if (a < 0x20) {
        mmdl_draw_gt(mmdl_aircraft[a], b, c);
    } else {
        mmdl_flat_at_back = 1;
        mmdl_draw_f((unsigned char *)mmdl_aircraft_flat[a - 0x20]);
    }

    q = (int *)scratch_save_buf;
    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Like mmdl_render_ft, for mmdl_draw_dark on the mmdl_aircraft entry a. */
void mmdl_render_dark(int a, int b, int c)
{
    int *p;
    int *q;
    int t;
    int u;

    p = (int *)scratch_save_buf;

    p[0] = *(int *)0x1F800000;
    p[1] = *(int *)0x1F800004;
    p[2] = *(int *)0x1F800008;
    p[3] = *(int *)0x1F80000C;
    p[4] = *(int *)0x1F800010;
    p[5] = *(int *)0x1F800014;
    p[6] = *(int *)0x1F800018;
    p[8] = *(int *)0x1F800020;
    p[9] = *(int *)0x1F800024;
    p[10] = *(int *)0x1F800028;
    p[11] = *(int *)0x1F80002C;
    p[12] = *(int *)0x1F800030;
    p[13] = *(int *)0x1F800034;
    p[14] = *(int *)0x1F800038;
    p[15] = *(int *)0x1F80003C;
    p[16] = *(int *)0x1F800040;
    p[17] = *(int *)0x1F800044;
    p[18] = *(int *)0x1F800048;

    t = *(int *)(D_800B8008 + disp_buf * 4 + 0x178);
    u = *(int *)(sys_draw_ctx + 0x14);
    *(int *)0x1F8003E8 = 30000;
    *(int *)0x1F8003D8 = t;
    *(int *)0x1F8003DC = u;

    mmdl_draw_dark((unsigned char *)mmdl_aircraft[a], b, c);

    q = (int *)scratch_save_buf;
    *(int *)0x1F800000 = q[0];
    *(int *)0x1F800004 = q[1];
    *(int *)0x1F800008 = q[2];
    *(int *)0x1F80000C = q[3];
    *(int *)0x1F800010 = q[4];
    *(int *)0x1F800014 = q[5];
    *(int *)0x1F800018 = q[6];
    *(int *)0x1F80001C = q[7];
    *(int *)0x1F800020 = q[8];
    *(int *)0x1F800024 = q[9];
    *(int *)0x1F800028 = q[10];
    *(int *)0x1F80002C = q[11];
    *(int *)0x1F800030 = q[12];
    *(int *)0x1F800034 = q[13];
    *(int *)0x1F800038 = q[14];
    *(int *)0x1F80003C = q[15];
    *(int *)0x1F800040 = q[16];
    *(int *)0x1F800044 = q[17];
    *(int *)0x1F800048 = q[18];
}

/* Transforms a model's vertices three at a time with the GTE, writing the
   screen coordinates and a quarter of each depth to scratchpad tables, then
   hands the data at the header's halfword offset 6 to mmdl_draw_ft3 and
   mmdl_draw_ft4 when header bytes 0 and 1 are non-zero. A model whose tag
   is not 0x5920 is only counted in D_800B82C4. The counter's two updates are in
   do { } while (0) blocks: that loop-depth weighting (7 references over 44
   insns) is what puts it in the register before the vertex offset's. */
void mmdl_draw_ft(unsigned char *arg)
{
    int pad[2]; /* FAKE(pad): frame size */
    MdlHead *a;
    unsigned char *v;
    int i;
    int n;
    unsigned char *p;
    int zoff;
    int sxyoff;
    int sxybase;
    int z0;
    int sz0;
    int z1;
    int sz1;
    int z2;
    int sz2;
    unsigned char *q;

    a = (MdlHead *)arg;
    if (a->tag != 0x5920) {
        D_800B82C4++;
        return;
    }
    i = 0;
    v = (unsigned char *)(a + 1);
    n = a->nvert;
    if (n > 0) {
        sxybase = 0x1F800000;
        z0 = 0x1F80027C;
        sz0 = 0x1F8003B8;
        z1 = 0x1F80027E;
        sz1 = 0x1F8003BC;
        z2 = 0x1F800280;
        sz2 = 0x1F8003C0;
        zoff = -6;
        sxyoff = -0xC;
        p = v;
      top:
        gte_ldv3c(p);
        gte_rtpt();
        zoff += 6;
        sxyoff += 12;
        p += 24;
        do { i += 3; } while (0); /* FAKE(block): counter update; the do-while (0) loop-depth weighting puts the counter in the register before the vertex offset's */
        gte_stsxy3c((int *)(sxyoff + sxybase));
        gte_stsz3c((int *)0x1F8003B8);
        *(short *)(zoff + z0) = *(int *)sz0 >> 2;
        *(short *)(zoff + z1) = *(int *)sz1 >> 2;
        *(short *)(zoff + z2) = *(int *)sz2 >> 2;
        do { if (i < a->nvert) goto top; } while (0); /* FAKE(block): counter update; as the do-while (0) above */ /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: closes a gte loop from inside a do-while (0)) */
    }
    q = arg + a->faces;
    if (a->ntri)
        q = mmdl_draw_ft3((MdlFaceFT3 *)q, a->ntri);
    if (a->nquad)
        mmdl_draw_ft4((MdlFaceFT4 *)q, a->nquad);
}

/* Emits a 7-word primitive for each visible face of a list of 5-word
   records (three vertex indices, then four words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 4, linked into the ordering table.
   Returns the end of the list. */
unsigned char *mmdl_draw_ft3(MdlFaceFT3 *p, int count)
{
    int i;
    u32 *pR;
    u32 *pG;
    u32 *pB;
    u32 *base;
    s16 *tbl;
    u32 color;
    int r;
    int g;
    int b;
    int ret;
    int d1;
    int d0;
    int a2;
    POLY_FT3 *prim;
    int *e;
    int t;
    u32 w;

    for (i = 0; i < count; i++, p++) {
        pR = (u32 *)0x1F8003B8;
        pG = (u32 *)0x1F8003BC;
        base = (u32 *)0x1F800000;
        color = p->idx;
        r = color & 0xFF;
        g = (color >> 8) & 0xFF;
        b = (color >> 16) & 0xFF;

        *pR = r;
        *pG = g;
        *(u32 *)0x1F8003C0 = b;
        tbl = (s16 *)0x1F80027C;
        pB = (u32 *)0x1F8003C0;

        ret = NormalClip(base[r], base[g], base[b]);
        if (ret < 0)
            continue;

        d0 = tbl[*pR];
        d1 = tbl[*pG];
        if (d1 < d0)
            *(u32 *)0x1F8003E0 = d0;
        else
            *(u32 *)0x1F8003E0 = d1;

        e = (int *)0x1F8003E0;
        ret = tbl[*pB];
        if (*e < ret)
            *e = ret;

        a2 = *e >> 2;
        *e = a2;
        if ((u32)(a2 - 1) >= 0x87F)
            continue;

        prim = (POLY_FT3 *)(*(u32 *)0x1F8003DC + D_800B85A8);
        t = D_800B85A8;
        *(u32 *)&prim->tag = 0x07000000;
        w = p->col;
        D_800B85A8 = t + 0x20;
        *(u32 *)&prim->tag.r0 = w;
        *(u32 *)&prim->u0 = p->uv[0];
        *(u32 *)&prim->u1 = p->uv[1];
        *(u32 *)&prim->u2 = p->uv[2];
        *(u32 *)&prim->x0 = base[*(u32 *)0x1F8003B8];
        *(u32 *)&prim->x1 = base[*(u32 *)0x1F8003BC];
        *(u32 *)&prim->x2 = base[*pB];

        addPrim(*(u32 **)0x1F8003D8 + a2, prim);
    }
    return (unsigned char *)p;
}

/* Emits n textured quads from 6-word records (four vertex indices, then the
 * colour/code and uv words): back-face test on the projected vertices in the
 * scratchpad, depth from the largest of the four table entries, and a 10-word
 * primitive linked into the ordering table. Returns the list's end. */
unsigned char *mmdl_draw_ft4(MdlFaceFT4 *p, int n)
{
    int i;
    unsigned v;
    POLY_FT4 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        SCR(0x3C4) = v >> 24;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (TBL[SCR(0x3B8)] > TBL[SCR(0x3BC)])
            SCR(0x3E0) = TBL[SCR(0x3B8)];
        else
            SCR(0x3E0) = TBL[SCR(0x3BC)];
        if (TBL[SCR(0x3C0)] > SCR(0x3E0))
            SCR(0x3E0) = TBL[SCR(0x3C0)];
        if (SCR(0x3E0) < TBL[SCR(0x3C4)])
            SCR(0x3E0) = TBL[SCR(0x3C4)];
        SCR(0x3E0) = SCR(0x3E0) >> 2;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_FT4 *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)&prim->tag = 0x09000000;
            w = p->col;
            D_800B85A8 = t + 0x28;
            *(int *)&prim->tag.r0 = w;
            *(int *)&prim->u0 = p->uv[0];
            *(int *)&prim->u1 = p->uv[1];
            *(int *)&prim->u2 = p->uv[2];
            *(int *)&prim->u3 = p->uv[3];
            *(int *)&prim->x0 = BASE[SCR(0x3B8)];
            *(int *)&prim->x1 = BASE[SCR(0x3BC)];
            *(int *)&prim->x2 = BASE[SCR(0x3C0)];
            *(int *)&prim->x3 = BASE[SCR(0x3C4)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depth halves) and then runs its two optional follow-up routines. */
void mmdl_draw_f(unsigned char *a)
{
    MdlHead *p;
    int i;
    unsigned char *t, *q;

    p = (MdlHead *)a;
    q = (unsigned char *)(p + 1);
    for (i = 0; i < p->nvert; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)0x1F800000 + i);
        gte_stsz3c((int *)0x1F8003B8);
        *((short *)0x1F80027C + i) = *(int *)0x1F8003B8 >> 2;
        *((short *)0x1F80027E + i) = *(int *)0x1F8003BC >> 2;
        *((short *)0x1F800280 + i) = *(int *)0x1F8003C0 >> 2;
    }
    t = a + p->faces;
    if (p->ntri != 0)
        t = mmdl_draw_f3((MdlFaceF *)t, p->ntri);
    if (p->nquad != 0)
        mmdl_draw_f4((MdlFaceF *)t, p->nquad);
}

/* Emits a 5-word primitive for each visible face of a list of 2-word
   records (three vertex indices, then one word copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   mean of the three table entries / 4 (or 0x7FE when mmdl_flat_at_back is set),
   linked into the ordering table. Returns the end of the list. The dead
   load of the depth slot keeps its address in a register for that store. */
unsigned char *mmdl_draw_f3(MdlFaceF *p, int n)
{
    int i;
    unsigned v;
    POLY_F3 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (mmdl_flat_at_back == 0) {
            d = SCR(0x3E0); /* FAKE(dead): read before its store; keeps that address in a register */
            SCR(0x3E0) = (TBL[SCR(0x3B8)] + TBL[SCR(0x3BC)] + TBL[SCR(0x3C0)]) / 3 >> 2;
        } else
            SCR(0x3E0) = 0x7FE;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_F3 *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)&prim->tag = 0x04000000;
            w = p->col;
            D_800B85A8 = t + 0x14;
            *(int *)&prim->tag.r0 = w;
            *(int *)&prim->x0 = BASE[SCR(0x3B8)];
            *(int *)&prim->x1 = BASE[SCR(0x3BC)];
            *(int *)&prim->x2 = BASE[SCR(0x3C0)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Emits n flat quads from a list of (four vertex indices, colour/code word)
 * pairs: back-face test on the projected vertices in the scratchpad, depth
 * from the average of the four table entries (or fixed 0x7FE), and a 6-word
 * primitive linked into the ordering table. Returns the list's end.
 * The read of SCR(0x3E0) before its store is dead; it is what keeps that
 * address in a register of its own. */
unsigned char *mmdl_draw_f4(MdlFaceF *p, int n)
{
    int i;
    unsigned v;
    POLY_F4 *prim;
    int d;
    int t;
    int w;

    for (i = 0; i < n; i++, p++) {
        v = p->idx;
        SCR(0x3B8) = v & 0xFF;
        SCR(0x3BC) = (v >> 8) & 0xFF;
        SCR(0x3C0) = (v >> 16) & 0xFF;
        SCR(0x3C4) = v >> 24;
        if (NormalClip(BASE[SCR(0x3B8)], BASE[SCR(0x3BC)], BASE[SCR(0x3C0)]) < 0)
            continue;
        if (mmdl_flat_at_back == 0) {
            d = SCR(0x3E0); /* FAKE(dead): read before its store; keeps that address in a register */
            SCR(0x3E0) = (TBL[SCR(0x3B8)] + TBL[SCR(0x3BC)] + TBL[SCR(0x3C0)] + TBL[SCR(0x3C4)]) >> 4;
        } else
            SCR(0x3E0) = 0x7FE;
        d = SCR(0x3E0);
        if ((unsigned)(d - 1) < 0x87F) {
            prim = (POLY_F4 *)(SCR(0x3DC) + D_800B85A8);
            t = D_800B85A8;
            *(int *)&prim->tag = 0x05000000;
            w = p->col;
            D_800B85A8 = t + 0x18;
            *(int *)&prim->tag.r0 = w;
            *(int *)&prim->x0 = BASE[SCR(0x3B8)];
            *(int *)&prim->x1 = BASE[SCR(0x3BC)];
            *(int *)&prim->x2 = BASE[SCR(0x3C0)];
            *(int *)&prim->x3 = BASE[SCR(0x3C4)];
            addPrim(*(u32 **)0x1F8003D8 + d, prim);
        }
    }
    return (unsigned char *)p;
}

/* Draws a model dark (colour 0x101010, tpage 0xC or 0xD by the low bit of
   flags): projects the vertex triples of a record through the GTE into the
   scratchpad, then runs its triangle and quad lists. */
void mmdl_draw_dark(unsigned char *a, int flags, int arg)
{
    MdlHead *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *q;

    p = (MdlHead *)a;
    q = (unsigned char *)(p + 1);
    n = p->nvert;
    m = n;
    for (i = 0; i < m; i += 3) {
        gte_ldv3c(q + i * 8);
        gte_rtpt();
        gte_stsxy3c((int *)0x1F800000 + i);
        gte_stsz3c((int *)0x1F8003EC);
        *((short *)0x1F80027C + i) = *(int *)0x1F8003EC;
        *((short *)0x1F80027E + i) = *(int *)0x1F8003F0;
        *((short *)0x1F800280 + i) = *(int *)0x1F8003F4;
    }
    if (flags & 1)
        flags = 0xD;
    else
        flags = 0xC;
    t = a + p->faces;
    if (p->ntri != 0)
        t = mmdl_draw_dark_ft3((MdlFaceGT3 *)t, p->ntri, flags, arg);
    if (p->nquad != 0)
        mmdl_draw_dark_ft4((MdlFaceGT4 *)t, p->nquad, flags, arg);
}

/* Emits a 0x20-byte primitive for each visible face of a list of 7-word
   records (three vertex indices, then three words copied into the packet):
   back-face test on the projected vertices in the scratchpad, depth from the
   largest of the three table entries / 16, tpage id in the packet, linked
   into the ordering table. Returns the end of the list. */
unsigned char *mmdl_draw_dark_ft3(MdlFaceGT3 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        POLY_FT3 *prim;
        int t;

        if (NormalClip(((u32 *)0x1F800000)[b0], ((u32 *)0x1F800000)[b1], ((u32 *)0x1F800000)[b2]) < 0)
            continue;

        if (((s16 *)0x1F80027C)[b0] > ((s16 *)0x1F80027C)[b1])
            v = ((s16 *)0x1F80027C)[b0];
        else
            v = ((s16 *)0x1F80027C)[b1];
        if (v < ((s16 *)0x1F80027C)[b2])
            v = ((s16 *)0x1F80027C)[b2];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = D_800B85A8;
        prim = (POLY_FT3 *)(*(int *)0x1F8003DC + t);
        D_800B85A8 = t + 0x20;
        *(u32 *)&prim->tag = 0x07000000;
        *(u32 *)&prim->tag.r0 = 0x24101010;
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->x0 = ((u32 *)0x1F800000)[b0];
        *(u32 *)&prim->x1 = ((u32 *)0x1F800000)[b1];
        *(u32 *)&prim->x2 = ((u32 *)0x1F800000)[b2];
        prim->tpage = id;
        if (id == 0xD)
            prim->clut += 8;
        if (flag == 1)
            prim->clut += 4;
        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x28-byte textured quads at the largest of the four depths, setting the
   tpage and blend bits from id/flag; returns the end of the records. */
unsigned char *mmdl_draw_dark_ft4(MdlFaceGT4 *rec, int count, int id, int flag)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 b3 = v >> 24;
        POLY_FT4 *prim;
        int t;

        if (NormalClip(((u32 *)0x1F800000)[b0], ((u32 *)0x1F800000)[b1], ((u32 *)0x1F800000)[b2]) < 0)
            continue;

        if (((s16 *)0x1F80027C)[b0] > ((s16 *)0x1F80027C)[b1])
            v = ((s16 *)0x1F80027C)[b0];
        else
            v = ((s16 *)0x1F80027C)[b1];
        if (v < ((s16 *)0x1F80027C)[b2])
            v = ((s16 *)0x1F80027C)[b2];
        if (v < ((s16 *)0x1F80027C)[b3])
            v = ((s16 *)0x1F80027C)[b3];
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        t = D_800B85A8;
        prim = (POLY_FT4 *)(*(int *)0x1F8003DC + t);
        D_800B85A8 = t + 0x28;
        *(u32 *)&prim->tag = 0x09000000;
        *(u32 *)&prim->tag.r0 = 0x2C101010;
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->u3 = rec->uv[3];
        *(u32 *)&prim->x0 = ((u32 *)0x1F800000)[b0];
        *(u32 *)&prim->x1 = ((u32 *)0x1F800000)[b1];
        *(u32 *)&prim->x2 = ((u32 *)0x1F800000)[b2];
        *(u32 *)&prim->x3 = ((u32 *)0x1F800000)[b3];
        prim->tpage = id;
        if (id == 0xD)
            prim->clut += 8;
        if (flag == 1)
            prim->clut += 4;
        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Projects the vertex triples of a record through the GTE into the scratchpad
   (screen XY, depths), then runs its two optional follow-up routines with a
   mode of 0xC or 0xD from the low bit of a1 (when a1 >= 0). The unsigned
   entry test keeps a reference to i that the plain n != 0 drops. */
void mmdl_draw_gt(int a0, int a1, int a2)
{
    MdlHead *p;
    int n;
    u8 *src;
    int base;
    int i;

    i = 0;
    p = (MdlHead *)a0;
    n = p->nvert;
    src = (u8 *)(p + 1);

    if ((unsigned)i < n) { /* FAKE(expr): the unsigned entry test keeps a reference to i that a plain n != 0 drops */
        do {
            gte_ldv3c(src + i * 8);
            gte_rtpt();
            gte_stsxy3c((u32 *)0x1F800000 + i);
            gte_stsz3c((u32 *)0x1F8003EC);
            ((u16 *)0x1F80027C)[i] = *(u32 *)0x1F8003EC;
            ((u16 *)0x1F80027E)[i] = *(u32 *)0x1F8003F0;
            ((u16 *)0x1F800280)[i] = *(u32 *)0x1F8003F4;
            i += 3;
        } while (i < n);
    }

    if (a1 >= 0) {
        if (a1 & 1)
            a1 = 0xD;
        else
            a1 = 0xC;
    }

    base = a0 + p->faces;

    if (p->ntri != 0)
        base = (int)mmdl_draw_gt3((MdlFaceGT3 *)base, p->ntri, a1, a2);

    if (p->nquad != 0)
        mmdl_draw_gt4((MdlFaceGT4 *)base, p->nquad, a1, a2);
}

/* Takes n bytes from the primitive buffer at prim_gt3_next. */
static inline char *GetPrim(int n)
{
    char *p = prim_gt3_next;
    prim_gt3_next = p + n;
    return p;
}

/* Draws the 0x1C-byte triangle records whose three scratchpad vertices face
   the camera as 0x28-byte primitives at the average depth, setting the tpage
   and blend bits from arg2/arg3; returns the end of the records. */
unsigned char *mmdl_draw_gt3(MdlFaceGT3 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = (u32 *)0x1F800000 + b0;
        u32 *p1 = (u32 *)0x1F800000 + b1;
        u32 *p2 = (u32 *)0x1F800000 + b2;
        POLY_GT3 *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = ((((s16 *)0x1F80027C)[b0] + ((s16 *)0x1F80027C)[b1] + ((s16 *)0x1F80027C)[b2]) / 3);
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (POLY_GT3 *)GetPrim(0x28);

        *(u32 *)&prim->tag.r0 = rec->col[0]; do {} while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
        *(u32 *)&prim->r1 = rec->col[1];
        *(u32 *)&prim->r2 = rec->col[2];
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->x0 = *p0;
        *(u32 *)&prim->x1 = *p1;
        *(u32 *)&prim->x2 = *p2;

        if (arg2 >= 0) {
            prim->tpage = arg2;
            if (arg2 == 0xD)
                prim->clut += 8;
            if (arg3 == 1)
                prim->clut += 4;
        }

        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Takes 0x34 bytes from the primitive buffer at prim_gt4_next. */
static inline char *GetPrim34(void)
{
    char *p = prim_gt4_next;
    prim_gt4_next = p + 0x34;
    return p;
}

/* Draws the 0x24-byte quad records whose scratchpad vertices face the camera
   as 0x34-byte primitives at the average depth of the four vertices, setting
   the tpage and blend bits from arg2/arg3; returns the end of the records. */
unsigned char *mmdl_draw_gt4(MdlFaceGT4 *rec, int count, int arg2, int arg3)
{
    int i;

    for (i = 0; i < count; i++, rec++) {
        u32 v = rec->idx;
        u32 b0 = v & 0xFF;
        u32 b1 = (v >> 8) & 0xFF;
        u32 b2 = (v >> 16) & 0xFF;
        u32 *p0 = (u32 *)0x1F800000 + b0;
        u32 *p1 = (u32 *)0x1F800000 + b1;
        u32 *p2 = (u32 *)0x1F800000 + b2;
        u32 b3 = v >> 24;
        POLY_GT4 *prim;

        if (NormalClip(*p0, *p1, *p2) < 0)
            continue;

        v = (((s16 *)0x1F80027C)[b0] + ((s16 *)0x1F80027C)[b1] + ((s16 *)0x1F80027C)[b2] + ((s16 *)0x1F80027C)[b3]) >> 2;
        v >>= 4;
        if (v == 0 || v >= 0x880)
            continue;

        prim = (POLY_GT4 *)GetPrim34();

        *(u32 *)&prim->tag.r0 = rec->col[0]; do {} while (0); /* FAKE(block): keeps the buffer-pointer store ahead of the copies, as in mmdl_draw_gt3 */
        *(u32 *)&prim->r1 = rec->col[1];
        *(u32 *)&prim->r2 = rec->col[2];
        *(u32 *)&prim->r3 = rec->col[3];
        *(u32 *)&prim->u0 = rec->uv[0];
        *(u32 *)&prim->u1 = rec->uv[1];
        *(u32 *)&prim->u2 = rec->uv[2];
        *(u32 *)&prim->u3 = rec->uv[3];
        *(u32 *)&prim->x0 = *p0;
        *(u32 *)&prim->x1 = *p1;
        *(u32 *)&prim->x2 = *p2;
        *(u32 *)&prim->x3 = ((u32 *)0x1F800000)[b3];

        if (arg2 >= 0) {
            prim->tpage = arg2;
            if (arg2 == 0xD)
                prim->clut += 8;
            if (arg3 == 1)
                prim->clut += 4;
        }

        addPrim(*(u32 **)0x1F8003D8 + v, prim);
    }
    return (unsigned char *)rec;
}

/* Builds the view rotation of camera view v: from the eye looking at the
   point at, rolled by roll; rows 0 and 2 halved. */
void cam_look_at(CamView *v, int arg1)
{
    Locals L;
    int t, d, s0v, s3v, c, a, b;

    t = v->roll;

    v->m.m[0][0] = 0x1000;
    v->m.m[0][1] = 0;
    v->m.m[0][2] = 0;
    v->m.m[1][0] = 0;
    v->m.m[1][1] = 0x1000;
    v->m.m[1][2] = 0;
    v->m.m[2][0] = 0;
    v->m.m[2][1] = 0;
    v->m.m[2][2] = 0x1000;

    RotMatrixZ(-t, (Blk32 *)v);

    L.dx = v->at.vx - v->eye.vx;
    L.dy = v->at.vy - v->eye.vy;
    L.dz = v->at.vz - v->eye.vz;

    d = SquareRoot0(L.dx * L.dx + L.dy * L.dy + L.dz * L.dz);
    if (d == 0)
        return;

    s0v = (L.dy << 12) / d;
    s3v = SquareRoot0(L.dx * L.dx + L.dz * L.dz);
    c = (s3v << 12) / d;

    L.m[0] = 0x1000;
    L.m[1] = 0;
    L.m[2] = 0;
    L.m[3] = 0;
    L.m[4] = c;
    L.m[5] = -s0v;
    L.m[6] = 0;
    L.m[7] = s0v;
    L.m[8] = c;
    MulMatrix((S32 *)v, (Blk32 *)L.m);

    if (s3v != 0) {
        a = (L.dz << 12) / s3v;
        b = (L.dx << 12) / s3v;
        L.m[0] = a;
        L.m[1] = 0;
        L.m[2] = -b;
        L.m[3] = 0;
        L.m[4] = 0x1000;
        L.m[5] = 0;
        L.m[6] = b;
        L.m[7] = 0;
        L.m[8] = a;
        MulMatrix((S32 *)v, (Blk32 *)L.m);
    }

    v->m.m[0][0] = v->m.m[0][0] >> 1;
    v->m.m[0][1] = v->m.m[0][1] >> 1;
    v->m.m[0][2] = v->m.m[0][2] >> 1;
    v->m.m[2][0] = v->m.m[2][0] >> 1;
    v->m.m[2][1] = v->m.m[2][1] >> 1;
    v->m.m[2][2] = v->m.m[2][2] >> 1;
}

/* Sets the translation of view a for the eye position b: a[5..7] = R * -b. */
void cam_set_eye(int *a, int *b) {
    int out[3];
    int neg[3];
    neg[0] = -b[0];
    neg[1] = -b[1];
    neg[2] = -b[2];
    ApplyMatrixLV(a, neg, out);
    a[5] = out[0];
    a[6] = out[1];
    a[7] = out[2];
}

/* Builds the view of camera view p (cam_look_at, cam_set_eye with the
   eye n) and loads it into the GTE. */
void cam_apply(CamView *p, int n) {
    S32 t;
    cam_look_at(p, n);
    cam_set_eye((int *)p, (int *)n);
    t = *(S32 *)p;
    SetTransMatrix(p);
    SetRotMatrix(&t);
}

/* Loads the GTE for a model at offset a1 from the eye of view a0, turned by
   the angles a2. */
void cam_model_matrix(CamView *a0, int *a1, void *a2)
{
    T20 r;
    T20 m;
    CamView s;

    r = *(T20 *)a0;
    s = *a0;

    a1[0] = a0->eye.vx + a1[0];
    a1[1] = a0->eye.vy + a1[1];
    a1[2] = a0->eye.vz + a1[2];

    cam_set_eye((int *)&s, a1);
    SetTransMatrix(&s);
    RotMatrix(a2, &m);
    SetRotMatrix(&r);
    SetMulRotMatrix(&m);
}

/* Builds a rotation matrix from rot, transforms dst by it and adds the
   translation of the matrix at src, then loads the GTE from copies of the
   matrix at src and the new rotation. */
void cam_model_matrix_local(CamView *src, int *dst, void *rot)
{
    struct {
        Blk32 m0;
        Blk32 m1;
        CamView m2;
        int pad;
        V16 v;
    } s;

    s.m0 = *(Blk32 *)src;
    s.m2 = *src;

    RotMatrix(rot, &s.m1);
    ApplyMatrixLV((int *)&s.m1, dst, (int *)&s.v);

    dst[0] = src->eye.vx + s.v.w[0];
    dst[1] = src->eye.vy + s.v.w[1];
    dst[2] = src->eye.vz + s.v.w[2];

    cam_set_eye((int *)&s.m2, dst);
    SetTransMatrix(&s.m2);
    SetRotMatrix(&s.m0);
    SetMulRotMatrix(&s.m1);
}

/* Turns the eye of camera view sp about its target in the horizontal
   plane by angle a1, at distance a2. */
void cam_orbit(CamView *sp, int a1, int a2)
{
    int ret, s1, arg, prod, res, prod2;

    ret = ratan2(sp->eye.vz - sp->at.vz,
                        sp->eye.vx - sp->at.vx);
    s1 = ret + a1;

    prod = a2 * mat_sin(s1);
    arg = 0x400 - s1;
    res = sp->at.vz;
    sp->eye.vz = res + (prod >> 14);

    prod2 = a2 * mat_sin(arg);
    sp->eye.vx = sp->at.vx + (prod2 >> 14);
}

/* Horizontal distance between the eye and the target of a camera record. */
int cam_distance_xz(CamView *a) { int dx = a->eye.vx - a->at.vx; int dz = a->eye.vz - a->at.vz; return SquareRoot0(dx * dx + dz * dz); }

/* Moves the eye of camera view p towards the point it looks at by the fraction k/4096 of the offset. */
void cam_move_toward(CamView *p, int k) {
    VECTOR d, r;
    d.vx = p->at.vx - p->eye.vx;
    d.vy = p->at.vy - p->eye.vy;
    d.vz = p->at.vz - p->eye.vz;
    VectorNormal(&d, &r);
    r.vx = r.vx * k >> 12;
    r.vy = r.vy * k >> 12;
    r.vz = r.vz * k >> 12;
    p->eye.vx += r.vx;
    p->eye.vy += r.vy;
    p->eye.vz += r.vz;
}

/* Interpolates between two integer vectors: a + (b - a) * t / d. */
VECTOR vec_lerp(VECTOR *a, VECTOR *b, int t, int d) {
    VECTOR r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

/* Interpolates between two short vectors: a + (b - a) * t / d. */
SVECTOR vec_lerp_s(SVECTOR *a, SVECTOR *b, int t, int d) {
    SVECTOR r;
    r.vx = a->vx + (b->vx - a->vx) * t / d;
    r.vy = a->vy + (b->vy - a->vy) * t / d;
    r.vz = a->vz + (b->vz - a->vz) * t / d;
    return r;
}

/* Allocates the briefing's primitives: two buffers of terrain triangles and
   terrain lines, the opening and map-panel quads, then the trail, map tile and
   sprite sets. Called with msel_init_prims and sup_init_prims. */
void brief_init_prims(void)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        brief_terrain_tris[i] = (POLY_F3 *)sys_heap_alloc(0x2800);

        for (j = 0; j < 0x200; j++) {
            POLY_F3 *p;

            p = brief_terrain_tris[i] + j;
            *(u32 *)&p->tag = 0x04000000;
            *(u32 *)&p->tag.r0 = 0x20000000;
        }
    }

    for (i = 0; i < 2; i++) {
        brief_terrain_lines[i] = (LINE_F4 *)sys_heap_alloc(0x1C00);

        for (j = 0; j < 0x100; j++) {
            LINE_F4 *p;

            p = brief_terrain_lines[i] + j;
            SetLineF4(p);
            p->tag.g0 = 0x80;
            p->tag.r0 = 0;
            p->tag.b0 = 0;

            if (j < 0xFF) {
                CatPrim((int *)p,
                              (int)(brief_terrain_lines[i] + (j + 1)));
            }
        }
    }

    brief_open_quads = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        POLY_FT4 *p;

        p = brief_open_quads + i;

        *(u32 *)&p->tag = 0x09000000;
        *(u32 *)&p->tag.r0 = 0x2C808080;
        p->clut = 0x7B50;
        p->tpage = 0x000E;
        p->x0 = 0x0030;
        p->y0 = 0x0000;
        p->x1 = 0x00F0;
        p->y1 = 0x0000;
        p->x2 = 0x0030;
        p->y2 = 0x0180;
        p->x3 = 0x00F0;
        p->y3 = 0x0180;
        p->u0 = 0x00;
        p->v0 = 0x00;
        p->u1 = USA_JPN(0xBF, 0xC0);
        p->v1 = 0x00;
        p->u2 = 0x00;
        p->v2 = USA_JPN(0xBF, 0xC0);
        p->u3 = USA_JPN(0xBF, 0xC0);
        p->v3 = USA_JPN(0xBF, 0xC0);
    }

    brief_map_quads = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        POLY_FT4 *p;

        p = brief_map_quads + i;

        *(u32 *)&p->tag = 0x09000000;
        *(u32 *)&p->tag.r0 = 0x2C808080;
        p->clut = 0x7B50;
        p->tpage = 0x000E;
        p->x0 = 0x0008;
        p->y0 = 0x00BF;
        p->x1 = 0x0069;
        p->y1 = 0x00BF;
        p->x2 = 0x0008;
        p->y2 = 0x0181;
        p->x3 = 0x0069;
        p->y3 = 0x0181;
        p->u0 = 0x30;
        p->v0 = 0x2F;
        p->u1 = 0x91;
        p->v1 = 0x2F;
        p->u2 = 0x30;
        p->v2 = 0x90;
        p->u3 = 0x91;
        p->v3 = 0x90;
    }

    brief_trail_init_prims();
    brief_map_init_tiles();
    brief_sprites_init();
}

/* Resets the brief_view_setup..brief_map_oz state and the cam_view_eye block, and
   expands the sixteen 15-bit colours at brief_data + 0x3D00 into 8-bit
   R, G, B entries at brief_terrain_colors. */
void brief_view_init(void)
{
    int i;
    unsigned short c;

    brief_view_setup = 0;
    brief_view_tick = 0;
    D_800B7E28 = 0;
    brief_map_cx = 0;
    brief_map_cz = 0;
    brief_map_ox = 0x400;
    brief_map_oz = 0x400;
    D_800B8030 = brief_data + USA_FRG(0x3D20, 0x3CE0);
    for (i = 0; i < 16; i++) {
        c = *(unsigned short *)(brief_data + i * 2 + USA_FRG(0x3D00, 0x3CC0));
        brief_terrain_colors[i].r = (c & 0x1F) << 3;
        brief_terrain_colors[i].g = (c & 0x3E0) >> 2;
        brief_terrain_colors[i].b = (c & 0x7C00) >> 7;
    }
    cam_view.eye.vy = -0x4B0;
    cam_view.eye.vz = -0x640;
    cam_view.eye.vx = 0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    cam_view.roll = 0;
    brief_trail_reset_req = 1;
}

/* Resets two counters and sets the CLUT and texture page of the two pairs
   of textured quads according to D_800B8710. */
void brief_open_init(void) {
    int i;
    POLY_FT4 *bp;
    POLY_FT4 *bq;
    u8 flag;

    brief_view_setup = 0;
    brief_open_tick = 0;
    brief_open_lines_init();
    flag = D_800B8710;
    bp = brief_open_quads;
    bq = brief_map_quads;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *q = bq + i;
        POLY_FT4 *p = bp + i;

        if (flag == 0) {
            p->clut = 0x7B50;
            q->clut = 0x7B50;
            p->tpage = 0x000E;
            q->tpage = 0x000E;
        } else {
            p->clut = 0x7B51;
            q->clut = 0x7B51;
            p->tpage = 0x000F;
            q->tpage = 0x000F;
        }
    }
}

/* Briefing opening animation, per frame: counts brief_open_tick to 0x50,
   starting the four opening lines between 0x20 and 0x36 and drawing the
   window that grows from the centre. Returns 1 when it has finished. */
int brief_open_frame(void)
{
    if (brief_view_setup == 1) {
        brief_open_init();
    }

    if (brief_open_tick >= 0x20) {
        if (brief_open_tick == 0x20) {
            *(short *)((char *)menu_line_recs + 0x4D8) = 1;
        }
        if (brief_open_tick == 0x22) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x24) {
            *(short *)((char *)menu_line_recs + 0x4FC) = 1;
        }
        if (brief_open_tick == 0x26) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x30) {
            *(short *)((char *)menu_line_recs + 0x520) = 1;
        }
        if (brief_open_tick == 0x32) {
            menu_snd_queue |= 0x400;
        }
        if (brief_open_tick == 0x34) {
            *(short *)((char *)menu_line_recs + 0x544) = 1;
        }
        if (brief_open_tick == 0x36) {
            menu_snd_queue |= 0x400;
        }
        brief_open_lines_draw();
    }

    brief_open_draw();

    if (menu_page_switching == 0) {
        brief_open_tick = brief_open_tick + 1;
    }

    if (brief_open_tick == 0x50) {
        D_800B86D4 = 8;
        brief_view_setup = 1;
        return 1;
    }
    return 0;
}

/* Draws a textured quad centred on x = 160 whose height follows
   mat_sin of the brief_open_tick counter (clamped to 0x20), framed by four
   lines two pixels outside it; sets 0x800 in menu_snd_queue when the counter is
   exactly 0x20. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/70DCC", brief_open_draw);
#else
void brief_open_draw(void) {
    int a;
    u32 *ot;
    POLY_FT4 *p;
    LINE_F2 *lp;
    int cy, w, h, res, d;
    int x0, x1, y0, y1;
    int l, r, t, b;

    a = brief_open_tick;
    ot = ((Disp8008 *)D_800B8008)->ot[disp_buf];
    if (a == 0x20) {
        menu_snd_queue |= 0x800;
    }
    if (a > 0x20) {
        a = 0x20;
    }
    p = brief_open_quads + disp_buf;
    cy = (-(a * 80) >> 5) + 320;
    w = a * 3;
    h = (w << 6) >> 5;
    res = mat_sin(0x400 - ((a + 0x20) << 6));
    x0 = 160 - w;
    x1 = 160 + w;
    p->x0 = x0;
    p->x2 = x0;
    p->x1 = x1;
    p->x3 = x1;
    d = (h * res) >> 14;
    y0 = cy - d;
    y1 = cy + d;
    p->y0 = y0;
    p->y1 = y0;
    p->y2 = y1;
    p->y3 = y1;
    addPrim(ot + 2, p);
    l = x0 - 2;
    r = x1 + 2;
    t = y0 - 2;
    b = y1 + 2;

    lp = menu_line_prims[disp_buf] + menu_line_count;
    lp->x0 = l;
    lp->y0 = t;
    lp->x1 = r;
    lp->y1 = t;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = r;
    lp->y0 = b;
    lp->x1 = r;
    lp->y1 = t;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = r;
    lp->y0 = b;
    lp->x1 = l;
    lp->y1 = b;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
    lp++;
    lp->x0 = l;
    lp->y0 = t;
    lp->x1 = l;
    lp->y1 = b;
    lp->tag.r0 = 0;
    lp->tag.g0 = 0x80;
    lp->tag.b0 = 0x40;
    addPrim(ot + 2, lp);
    menu_line_count++;
}
#endif

/* Sets up the four line records at menu_line_recs entries 0x22-0x25 of the
   opening: two horizontal lines across the screen, two vertical ones. */
void brief_open_lines_init(void)
{
    int i;
    int one;
    int fifteen;
    int height;
    int v;
    int off;
    int one2;
    int fifteen2;
    int height2;
    int v2;
    int off2;
    unsigned short h;

    i = 0;
    one = 1;
    fifteen = 0xF;
    height = 0x140;
    v = 0x8E;
    off = 0x4C8;
    for (; i < 2; i++) {
        *(unsigned char *)(off + menu_line_recs + 4) = one;
        *(unsigned char *)(off + menu_line_recs + 5) = 0;
        h = v;
        *(unsigned char *)(off + menu_line_recs + 6) = fifteen;
        v = v + 0xC1;
        *(unsigned char *)(off + menu_line_recs + 7) = 0;
        *(unsigned short *)(off + menu_line_recs + 8) = 0;
        *(unsigned short *)(off + menu_line_recs + 0x1C) = 0;
        *(unsigned short *)(off + menu_line_recs + 0xC) = 0;
        *(unsigned short *)(off + menu_line_recs + 0x20) = 0;
        *(unsigned short *)(off + menu_line_recs + 0x16) = h;
        *(unsigned short *)(off + menu_line_recs + 0xA) = h;
        *(unsigned short *)(off + menu_line_recs + 0x1E) = h;
        *(unsigned short *)(off + menu_line_recs + 0x1A) = h;
        *(unsigned short *)(off + menu_line_recs + 0xE) = h;
        *(unsigned short *)(off + menu_line_recs + 0x22) = h;
        *(unsigned short *)(off + menu_line_recs + 0x14) = 0;
        *(unsigned short *)(off + menu_line_recs + 0x18) = height;
        *(unsigned short *)(off + menu_line_recs + 0x10) = 0;
        off += 0x24;
    }

    i = 0;
    one2 = 1;
    fifteen2 = 0xF;
    height2 = 0x1E0;
    v2 = 0x70;
    off2 = 0x510;
    for (; i < 2; i++) {
        *(unsigned char *)(off2 + menu_line_recs + 4) = one2;
        *(unsigned char *)(off2 + menu_line_recs + 5) = 0;
        h = v2;
        *(unsigned char *)(off2 + menu_line_recs + 6) = fifteen2;
        v2 = v2 + 0x60;
        *(unsigned char *)(off2 + menu_line_recs + 7) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0x14) = h;
        *(unsigned short *)(off2 + menu_line_recs + 8) = h;
        *(unsigned short *)(off2 + menu_line_recs + 0x1C) = h;
        *(unsigned short *)(off2 + menu_line_recs + 0x18) = h;
        *(unsigned short *)(off2 + menu_line_recs + 0xC) = h;
        *(unsigned short *)(off2 + menu_line_recs + 0x20) = h;
        *(unsigned short *)(off2 + menu_line_recs + 0xA) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0x1E) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0xE) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0x22) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0x16) = 0;
        *(unsigned short *)(off2 + menu_line_recs + 0x1A) = height2;
        *(unsigned short *)(off2 + menu_line_recs + 0x10) = 0;
        off2 += 0x24;
    }
}

/* Draws the four opening lines (menu_line_recs entries 0x22-0x25). */
void brief_open_lines_draw(void) { int i; for (i = 0x22; i < 0x26; i++) menu_line_update(menu_line_recs + i * 0x24); }

/* Builds the two-key path brief_intro_path from the first key of brief_path
   (the camera starts high above it), used before the route itself. */
void brief_path_intro(void) {
    int i = 0;
    unsigned short *src = (unsigned short *)brief_path;
    short *dst = brief_intro_path;
    for (; i < 16; i++) {
        *dst++ = src[i & 7];
    }
    brief_intro_path[2] = -10000;
    brief_intro_path[6] = 2;
    brief_intro_path[14] = 0x20;
}

/* Briefing map view, per frame: after 0x40 frames follows brief_intro_path,
   then brief_path, sets the camera cam_view and draws the terrain, the route
   trail, the object models, the labels and the sprites. */
int brief_view_frame(void)
{
    CamView *p;
    int flag;

    if (brief_view_setup == 1) {
        brief_view_init();
    }
    brief_map_draw();
    if (menu_page_switching == 0) {
        brief_view_tick++;
    }
    if (brief_mode < 2) {
        if (brief_view_tick < 0x40) {
            return;
        }
        if (brief_view_tick < 0x60) {
            D_800B86D4 = 0;
            if (brief_view_tick == 0x40) {
                brief_path_intro();
                brief_path_start();
            }
            brief_path_frame(brief_intro_path);
        } else {
            D_800B86D4 = 0;
            if (brief_view_tick == 0x60) {
                brief_path_start();
            }
            if (brief_mode != 4) {
                brief_path_frame((void *)brief_path);
            }
        }
    } else {
        D_800B86D4 = 0;
    }

    p = &cam_view;
    ((void (*)(void *))cam_look_at)(p);
    cam_set_eye((int *)p, &p->eye.vx);
    SetTransMatrix(p);
    SetRotMatrix(p);
    SetGeomOffset(0xB4, 0x104);
    brief_terrain_draw();
    flag = 1;
    if (brief_trail_on == flag) {
        brief_trail_draw();
    }
    brief_draw_models();
    if (brief_labels_on == flag) {
        brief_draw_labels();
    }
    brief_draw_sprites();
    SetGeomOffset(disp_w / 2, disp_h / 2);
}

/* Allocates the trail's two 64-point position buffers and its 64 flat quads
   per buffer, and the two marker triangles, all yellow. */
void brief_trail_init_prims(void)
{
    int i;
    int j;
    POLY_F4 *p;
    POLY_F3 *t;

    for (i = 0; i < 2; i++) {
        brief_trails[i] = (SVECTOR *)sys_heap_alloc(0x200);
        brief_trail_polys[i] = (POLY_F4 *)sys_heap_alloc(0x600);

        for (j = 0; j < 0x40; j++) {
            p = brief_trail_polys[i] + j;
            *(u32 *)&p->tag = 0x05000000;
            *(u32 *)&p->tag.r0 = 0x28808080;
            p->tag.r0 = 0xFF;
            p->tag.g0 = 0xFF;
            p->tag.b0 = 0;
        }
    }

    for (i = 0; i < 2; i++) {
        brief_marker_polys[i] = (POLY_F3 *)sys_heap_alloc(0x28);

        for (j = 0; j < 2; j++) {
            t = brief_marker_polys[i] + j;
            *(u32 *)&t->tag = 0x04000000;
            *(u32 *)&t->tag.r0 = 0x20808080;
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0xFF;
            t->tag.b0 = 0;
        }
    }
}

/* Writes the head record of each of the two 64-entry trails in brief_trails
   from cam_view_at (x offset by brief_map_ox, y clamped to at most 0, z taken
   from brief_map_oz) and copies each record over the one after it. */
void brief_trail_reset(void)
{
    int i;
    SVECTOR *p;

    brief_trails[0]->vx = cam_view.at.vx + brief_map_ox;
    brief_trails[0]->vy = cam_view.at.vy;
    brief_trail_reset_req = 0;
    p = brief_trails[0];
    if (p->vy > 0)
        p->vy = 0;
    brief_trails[0]->vz = brief_map_oz - cam_view.at.vz;

    brief_trails[1]->vx = cam_view.at.vx + brief_map_ox;
    brief_trails[1]->vy = cam_view.at.vy;
    p = brief_trails[1];
    if (p->vy > 0)
        p->vy = 0;
    brief_trails[1]->vz = brief_map_oz - cam_view.at.vz;

    for (i = 1; i < 0x40; i++) {
        brief_trails[0][i] = brief_trails[0][i - 1];
        brief_trails[1][i] = brief_trails[1][i - 1];
    }
}

/* ALIAS: the common D_800B86C0, reached through $gp by brief_trail_draw; the
   header's view is unsized. */
short b86c0[4] __asm__("D_800B86C0");

/* Draws the two 64-point trails of brief_trails as a strip of 63 quads and a
   two-triangle marker at cam_view_at. Unless brief_trail_reset_req asks for a reset, it
   first shifts the trails when the position has moved more than 0x40 and
   writes their head points either side of it along the heading brief_heading.
   The scratchpad words 0..0x48 are saved to the scratch_save_buf buffer around the
   projection (0x1C is restored but not saved). */
void brief_trail_draw(void)
{
    SVECTOR v;
    SVECTOR q[4];
    int p, f;
    int *ot;
    short sn;
    short cs;
    int h;
    int i, j;
    int dx, dz;
    BriefTrailScratch *sc;
    struct { int w[19]; } *sv;
    struct { int w[19]; } *rs;
    POLY_F3 *t2;
    POLY_F4 *pr;
    POLY_F3 *tr;

    h = cam_view.at.vy;
    if (h > 0) {
        h = 0;
    }
    sv = (void *)scratch_save_buf;
    sv->w[0] = *(int *)0x1F800000;
    sv->w[1] = *(int *)0x1F800004;
    sv->w[2] = *(int *)0x1F800008;
    sv->w[3] = *(int *)0x1F80000C;
    sv->w[4] = *(int *)0x1F800010;
    sv->w[5] = *(int *)0x1F800014;
    sv->w[6] = *(int *)0x1F800018;
    sv->w[8] = *(int *)0x1F800020;
    sv->w[9] = *(int *)0x1F800024;
    sv->w[10] = *(int *)0x1F800028;
    sv->w[11] = *(int *)0x1F80002C;
    sv->w[12] = *(int *)0x1F800030;
    sv->w[13] = *(int *)0x1F800034;
    sv->w[14] = *(int *)0x1F800038;
    sv->w[15] = *(int *)0x1F80003C;
    sv->w[16] = *(int *)0x1F800040;
    sv->w[17] = *(int *)0x1F800044;
    sv->w[18] = *(int *)0x1F800048;
    ot = *(int **)(D_800B8008 + disp_buf * 4 + 0x178) + 3;
    sc = (BriefTrailScratch *)0x1F800000;
    if (brief_trail_reset_req == 1) {
        brief_trail_reset();
    } else {
        dx = cam_view.at.vx + brief_map_ox - D_800BCED8[0];
        dz = D_800BCEE0[0] - brief_map_oz + cam_view.at.vz;
        if ((u32)(dx + 0x40) >= 0x81 || (u32)(dz + 0x40) >= 0x81 || brief_path_tick == 1) {
            for (i = 0x3F; i > 0; i--) {
                brief_trails[0][i] = brief_trails[0][i - 1];
                brief_trails[1][i] = brief_trails[1][i - 1];
            }
            D_800BCED8[0] = cam_view.at.vx + brief_map_ox;
            D_800BCEDC[0] = h;
            D_800BCEE0[0] = brief_map_oz - cam_view.at.vz;
            if (brief_path_key < *(short *)(brief_path + 0xC)) {
                brief_heading = ratan2(b86c0[0], -D_800B86C4[0]);
            }
        }
        sn = mat_sin(brief_heading);
        cs = mat_sin(0x400 - brief_heading);
        brief_trails[0]->vx = cam_view.at.vx + brief_map_ox - (cs >> 8);
        brief_trails[0]->vy = h;
        brief_trails[0]->vz = brief_map_oz - cam_view.at.vz - (sn >> 8);
        brief_trails[1]->vx = cam_view.at.vx + brief_map_ox + (cs >> 8);
        brief_trails[1]->vy = h;
        brief_trails[1]->vz = brief_map_oz - cam_view.at.vz + (sn >> 8);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x40; j++) {
            v.vx = brief_trails[i][j].vx - brief_map_ox;
            v.vy = brief_trails[i][j].vy;
            v.vz = brief_map_oz - brief_trails[i][j].vz;
            sc->z[i][j] = RotTransPers((short *)&v, (short *)&sc->xy[i][j], &p, &f);
        }
    }
    for (i = 0; i < 0x3F; i++) {
        pr = &brief_trail_polys[disp_buf][i];
        *(int *)&pr->x0 = sc->xy[0][i];
        *(int *)&pr->x1 = sc->xy[1][i];
        *(int *)&pr->x2 = sc->xy[0][i + 1];
        *(int *)&pr->x3 = sc->xy[1][i + 1];
        addPrim(ot + ((sc->z[0][i] + sc->z[1][i + 1]) >> 1), pr);
    }
    q[0].vy = h;
    q[0].vx = cam_view.at.vx - (sn >> 12);
    q[0].vz = cam_view.at.vz - (cs >> 12);
    q[1].vx = cam_view.at.vx + (sn >> 7);
    q[1].vy = h + (D_800B86C2[0] >> 5);
    q[1].vz = cam_view.at.vz + (cs >> 7);
    q[2].vx = cam_view.at.vx - (cs >> 7) - (sn >> 7);
    q[2].vy = h - (D_800B86C2[0] >> 5);
    q[2].vz = cam_view.at.vz + (sn >> 7) - (cs >> 7);
    q[3].vx = cam_view.at.vx + (cs >> 7) - (sn >> 7);
    q[3].vy = h - (D_800B86C2[0] >> 5);
    q[3].vz = cam_view.at.vz - (sn >> 7) - (cs >> 7);
    for (i = 0; i < 4; i++) {
        sc->z[0][i] = RotTransPers((short *)&q[i], (short *)&sc->xy[0][i], &p, &f);
    }
    tr = brief_marker_polys[disp_buf];
    tr->x0 = ((short *)sc)[0];
    tr->y0 = ((short *)sc)[1];
    tr->x1 = ((short *)sc)[2];
    tr->y1 = ((short *)sc)[3];
    tr->x2 = ((short *)sc)[4];
    tr->y2 = ((short *)sc)[5];
    addPrim(ot + sc->z[0][i], tr);
    t2 = brief_marker_polys[disp_buf];
    t2[1].x0 = ((short *)sc)[2];
    t2[1].y0 = ((short *)sc)[3];
    t2[1].x1 = ((short *)sc)[0];
    t2[1].y1 = ((short *)sc)[1];
    t2[1].x2 = ((short *)sc)[6];
    t2[1].y2 = ((short *)sc)[7];
    tr = &t2[1];
    addPrim(ot + sc->z[0][i], tr);
    rs = (void *)scratch_save_buf;
    *(int *)0x1F800000 = rs->w[0];
    *(int *)0x1F800004 = rs->w[1];
    *(int *)0x1F800008 = rs->w[2];
    *(int *)0x1F80000C = rs->w[3];
    *(int *)0x1F800010 = rs->w[4];
    *(int *)0x1F800014 = rs->w[5];
    *(int *)0x1F800018 = rs->w[6];
    *(int *)0x1F80001C = rs->w[7];
    *(int *)0x1F800020 = rs->w[8];
    *(int *)0x1F800024 = rs->w[9];
    *(int *)0x1F800028 = rs->w[10];
    *(int *)0x1F80002C = rs->w[11];
    *(int *)0x1F800030 = rs->w[12];
    *(int *)0x1F800034 = rs->w[13];
    *(int *)0x1F800038 = rs->w[14];
    *(int *)0x1F80003C = rs->w[15];
    *(int *)0x1F800040 = rs->w[16];
    *(int *)0x1F800044 = rs->w[17];
    *(int *)0x1F800048 = rs->w[18];
}

/* Restarts path playback at key 1, frame 0. */
void brief_path_start(void) { brief_path_key = 1; brief_path_tick = 0; }

/* Steps the briefing path: interpolates the target cam_view_at and the eye
   cam_view_eye between keys brief_path_key - 1 and brief_path_key over the
   key's duration (orbiting when the key asks for it), then moves on to the
   next key. Returns 1 at the end of the path. */
int brief_path_step(BriefPathKey *base)
{
    SVECTOR delta;
    SVECTOR prev;
    SVECTOR cur;
    BriefPathKey *s0;
    BriefPathKey *s1;
    int ret;
    int temp;

    ret = 0;
    if (base->duration > brief_path_key) {
        s0 = (BriefPathKey *)((char *)base + (brief_path_key - 1) * 16);
        prev.vx = (unsigned short)s0->dx;
        prev.vz = (unsigned short)s0->dy;
        s1 = base + brief_path_key;
        prev.vy = (unsigned short)s0->dz;

        cur.vx = (unsigned short)s1->dx;
        cur.vz = (unsigned short)s1->dy;
        cur.vy = (unsigned short)s1->dz;

        delta.vx = cur.vx - prev.vx;
        delta.vz = cur.vz - prev.vz;
        delta.vy = cur.vy - prev.vy;

        if (delta.vx || delta.vy || delta.vz)
            VectorNormalSS((short *)&delta, D_800B86C0);

        brief_labels_on = 1;

        if (*(short *)((char *)s1 + 12) == 0)
            s1->duration = 100;

        delta = vec_lerp_s(&prev, &cur, brief_path_tick, s1->duration);

        if (cur.vx || cur.vz) {
            cam_view.at.vx = delta.vx;
            cam_view.at.vy = delta.vy;
            cam_view.at.vz = delta.vz;
        } else {
            ret = 1;
        }

        if (brief_path_key == 1 && brief_path_tick == 0) {
            unsigned short ta = s0->x;
            unsigned short tb = s0->y;
            unsigned short tc = s0->z;

            D_800B81BC = ta;
            D_800B81C4 = tb;
            D_800B81BE = tc;
        }

        prev.vx = D_800B81BC;
        prev.vz = D_800B81C4;
        prev.vy = D_800B81BE;

        cur.vx = (unsigned short)s1->x;
        cur.vz = (unsigned short)s1->y;
        cur.vy = (unsigned short)s1->z;

        if (s1->x == 0 && s1->y == 0 && s1->z == 0)
            s1->z = -1000;

        delta = vec_lerp_s(&prev, &cur, brief_path_tick, s1->duration);

        if (cur.vx || cur.vz) {
            cam_view_eye[0] = delta.vx;
            cam_view.eye.vy = delta.vy;
            cam_view.eye.vz = delta.vz;

            if (s1->orbit_angle != 0) {
                temp = cam_distance_xz((CamView *)&cam_view_eye[-8]);
                D_800BC5A4[0] = temp;
                cam_orbit((CamView *)&cam_view_eye[-8],
                              (s1->orbit_angle * brief_path_tick) / s1->duration, temp);
            }
        } else {
            ret = 1;
        }

        if (menu_page_switching == 0)
            brief_path_tick = brief_path_tick + 1;

        if (brief_path_tick < s1->duration) {
            if (D_800B80A4 != 1)
                return ret;
        }

        brief_path_tick = 0;
        brief_path_key = brief_path_key + 1;
        D_800B81BC = cam_view.eye.vx;
        D_800B81C4 = cam_view.eye.vz;
        D_800B81BE = cam_view.eye.vy;
    } else {
        ret = 1;
    }
    return ret;
}

/* Prints the three coordinates of cam_view_at as X/Y/Z lines, then moves the
   map window (brief_map_cx, brief_map_cz) to them and makes cam_view_at and
   cam_view_eye relative to it. */
void brief_path_frame(void *base)
{
    /* ALIAS: Words of the vectors at cam_view_eye and cam_view_at that this function
       reaches as scalars (lui each time); the unit sees them as arrays. */
    extern int w1f8 __asm__("cam_view_eye");
    extern int w20c __asm__("cam_view_at_y");
    extern int w1fc __asm__("cam_view_eye_y");
    extern int w200 __asm__("cam_view_eye_z");
    int i, n;
    int ox, oz, vx, vz;
    int t20, t1f8, t1f2, t1fc;

    if (brief_path_step((BriefPathKey *)base) == 1) return;

    n = cam_view.at.vx;
    menu_font = 4;
    menu_font_clut = 0;
    menu_font_prop = 0;

    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    D_800B7BF1 = 0x20;
    D_800B7BF7 = 0;
    brief_coord_buf[0] = 0x58;
    menu_print((int)brief_coord_buf, 10, 0x8C);

    n = (D_800B7BF6 & 0xF) - w20c;
    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    brief_coord_buf[0] = 0x59;
    menu_print((int)brief_coord_buf, 10, 0x9A);

    n = cam_view.at.vz;
    i = 6;
    do {
        brief_coord_buf[i] = n % 10 + '0';
        n /= 10;
    } while (--i >= 2);

    brief_coord_buf[0] = 0x5A;
    menu_print((int)brief_coord_buf, 10, 0xA8);

    ox = cam_view_at[0];
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    oz = cam_view_at[2];
    menu_font = 1;
    menu_font_prop = 1;
    brief_map_cx = (ox >> 7) - 8;
    brief_map_cz = (oz >> 7) - 8;
    if (brief_map_cx < 0) brief_map_cx = 0;
    if (brief_map_cz < 0) brief_map_cz = 0;
    if (brief_map_cx >= 0x70) brief_map_cx = 0x6F;
    if (brief_map_cz >= 0x70) brief_map_cz = 0x6F;

    vx = brief_map_cx + 8;
    vx <<= 7;
    vz = (brief_map_cz + 8) << 7;

    cam_view_at[0] = ox - vx;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t20 = w20c;
    t1f8 = w1f8;
    cam_view_at[2] = vz - oz;
    do { } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f2 = w200;
    brief_map_ox = vx;
    do { brief_map_oz = vz; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
    t1f8 = t1f8 - vx;
    t1fc = w1fc;
    vz = vz - t1f2;
    w20c = t20;
    w1f8 = t1f8;
    w200 = vz;
    w1fc = t1fc;
}

/* Allocates two buffers of 64 2x4 tiles for the map panel's blips. */
void brief_map_init_tiles(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        brief_blip_tiles[i] = (TILE *)sys_heap_alloc(0x400);
        for (j = 0; j < 0x40; j++) {
            TILE *t = brief_blip_tiles[i] + j;
            SetTile(t);
            t->w = 2;
            t->h = 4;
        }
    }
}

/* Builds the map panel's primitives: the panel quad (unfolding while
   brief_view_tick is below 0x40), one TILE per visible Blip, the LINE_F2 chain
   through the route points at +0x3506 of brief_data, and four position
   marker tiles. In the line loop `i + 1` is written out at both uses and the
   base is read before the index is scaled. */
void brief_map_draw(void)
{
    int mask;
    POLY_FT4 *q;
    TILE *t;
    TILE *last;
    int n;
    int i;
    u8 *e;
    LINE_F2 *l;
    int x0, y0, x1, y1;
    int cnt;
    short b, a, c;

    mask = 1 << save_slot_rec->level;
    q = brief_map_quads + disp_buf;
    if (brief_view_tick < 0x40) {
        if (brief_view_tick == 0x30)
            menu_snd_queue |= 0x800;
        if (brief_view_tick < 0x10) {
            c = 0x8E;
            q->y0 = c;
            q->y1 = c;
            a = 0x70;
            b = 0xD1;
            c = 0x150;
            q->x0 = a;
            q->x1 = b;
            q->x2 = a;
            q->y2 = c;
            q->x3 = b;
            q->y3 = c;
        } else if (brief_view_tick < 0x30) {
            int s, c2, d, a, b, a3, a0;
            s = mat_sin((brief_view_tick + 0x10) << 6) * 0x60 >> 15;
            c2 = mat_sin(0x400 - ((brief_view_tick + 0x10) << 6));
            d = brief_view_tick - 0x10;
            a = -(d * 0x68) >> 5;
            b = d * 0x30 >> 5;
            q->x0 = a + 0x70;
            a3 = a + 0xA0;
            q->y0 = b + 0x90;
            q->x1 = a3 + s;
            c2 = c2 * 0x60 >> 15;
            a0 = b + 0xF0;
            q->y1 = a0 - c2 - c2;
            q->x2 = a3 - s;
            q->y2 = a0 + c2 + c2;
            q->x3 = a + 0xD0;
            q->y3 = b + 0x150;
        } else {
            a = 8;
            c = 0xBE;
            b = 0x69;
            q->y0 = c;
            q->y1 = c;
            c = 0x180;
            q->x0 = a;
            q->x1 = b;
            q->x2 = a;
            q->y2 = c;
            q->x3 = b;
            q->y3 = c;
        }
        addPrim(OTP + 1, q);
        return;
    }
    last = 0;
    n = 0;
    a = 8;
    c = 0xBE;
    e = (u8 *)brief_data;
    b = 0x69;
    do { /* FAKE(block): kept from the matched draft; purpose unknown */
        q->y0 = c;
        q->y1 = c;
        c = 0x180;
        q->x0 = a;
        q->x1 = b;
        q->x2 = a;
        q->y2 = c;
        q->x3 = b;
        q->y3 = c;
    } while (0);
    for (i = 0; i < *(int *)(e + USA_FRG(0xCF4, 0x1234)); e = (u8 *)brief_data, i++) {
        Blip *r = (Blip *)(e + USA_FRG(0xCF8, 0x1238) + i * 0xC);
        if (!(r->mask & mask))
            continue;
        if (!((r->type == 0x54 && !(D_800B84E0 & 8)) || (r->type != 0x54 && (D_800B84E0 & 0x18))))
            continue;
        if (r->type == 0x58)
            continue;
        t = brief_blip_tiles[disp_buf] + n;
        {
            int xx = (((short)r->x >> 7) * 3 >> 2) + 7;
            int yy = (short)r->y;
            t->x0 = xx;
            t->y0 = ((yy >> 7) * 3 >> 1) + 0xBE;
        }
        if (r->type == 0x54) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0;
            t->tag.b0 = 0;
        } else if (r->type == 0x52 || r->type == 0x45 || r->type == 0x47) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0xFF;
            t->tag.b0 = 0xFF;
        } else if (r->type == 0x4D) {
            t->tag.r0 = 0;
            t->tag.g0 = 0;
            t->tag.b0 = 0xFF;
        } else if (r->type == 0x50) {
            t->tag.r0 = 0xFF;
            t->tag.g0 = 0xFF;
            t->tag.b0 = 0;
        }
        CatPrim((int *)(last ? last : (TILE *)q), (int)t);
        last = t;
        n++;
    }
    {
    u8 *g = (u8 *)brief_data;
    x0 = SX(g, USA_FRG(0x3506, 0x3A46)) * 3 / 4 + 8;
    y0 = SX(g, USA_FRG(0x3508, 0x3A48)) * 3 / 2 + 0xC0;
    if (brief_trail_on == 1) {
        cnt = 1;
        if (brief_view_tick >= 0x80)
            cnt = brief_path_key;
    } else {
        cnt = SH(g, USA_FRG(0x350C, 0x3A4C)) - 1;
    }
    }
    for (i = 0; i < cnt; i++) {
        if (cnt == i + 1 && brief_trail_on == 1) {
            x1 = brief_map_cx * 3 / 4 + 0xE;
            y1 = brief_map_cz * 3 / 2 + 0xCC;
        } else {
            char *g = (u8 *)brief_data;
            char *f = g + (i + 1) * 16;
            x1 = SX(f, USA_FRG(0x3506, 0x3A46)) * 3 / 4 + 8;
            y1 = SX(f, USA_FRG(0x3508, 0x3A48)) * 3 / 2 + 0xC0;
        }
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = x0;
        l->y0 = y0;
        l->x1 = x1;
        l->y1 = y1;
        l->tag.r0 = 0xFF;
        l->tag.g0 = 0xFF;
        l->tag.b0 = 0;
        if (i == 0) {
            if (last == 0)
                CatPrim((int *)q, (int)l);
            else
                CatPrim((int *)t, (int)l);
        } else {
            CatPrim((int *)&menu_line_prims[disp_buf][menu_line_count - 1], (int)l);
        }
        x0 = x1;
        y0 = y1;
        menu_line_count++;
    }
    x1 = brief_map_cx * 3 / 4 + 8;
    y1 = brief_map_cz * 3 / 2 + 0xC0;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = y1;
            t->w = 0x68;
            t->h = 2;
        } else if (i == 1) {
            t->x0 = x1;
            t->y0 = 0xB8;
            t->w = i;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = x1 + 0xC;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = y1 + 0x18;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 2;
        }
        t->tag.r0 = 0x40;
        t->tag.g0 = 0xC0;
        t->tag.b0 = 0x80;
        t->tag.code &= ~2;
        if (i == 0)
            setaddr(l, t);
        else
            setaddr(t - 1, t);
        t++;
        menu_tile_count++;
    }
    t->w = 0xC;
    t->h = 0x18;
    t->tag.r0 = 0x80;
    t->tag.g0 = 0x60;
    t->tag.b0 = 0x60;
    t->x0 = x1;
    t->y0 = y1;
    setaddr(t - 1, t);
    t->tag.code |= 2;
    t++;
    menu_tile_count++;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 0x68;
            t->h = 1;
        } else if (i == 1) {
            t->x0 = 4;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 2) {
            t->x0 = 0x6C;
            t->y0 = 0xB8;
            t->w = 1;
            t->h = 0xD0;
        } else if (i == 3) {
            t->y0 = 0x188;
            t->x0 = 4;
            t->w = 0x68;
            t->h = 1;
        }
        t->tag.g0 = 0x80;
        t->tag.b0 = 0x40;
        t->tag.r0 = 0;
        t->tag.code &= ~2;
        setaddr(t - 1, t);
        t++;
        menu_tile_count++;
    }
    if (brief_mode == 2)
        AddPrims((P_TAG *)(OTP + 2), (P_TAG *)q, (P_TAG *)(t - 1));
    else
        AddPrims((P_TAG *)OTP, (P_TAG *)q, (P_TAG *)(t - 1));
}

#define SC ((BriefMapScratch *)D_800B81F8)

/* Draws the 16 x 16 cells of the height map (brief_data + 0x3D20, 128 wide)
   from the window at (brief_map_cx, brief_map_cz): two lit triangles per cell,
   coloured from brief_terrain_colors by the cell's high nibble, and the cell
   outlines. */
void brief_terrain_draw(void)
{
    short v[4];
    int p, flag;
    int *save;
    int map;
    int m, i, k, s;
    int off, t, z3;
    u8 *t6, *t5;
    u8 c, h0, h1, h2, h3;
    int g, z, sh0, sh1, lum, r, gg, b;
    short col, row;
    int ci;
    u8 us;
    LINE_F4 *prim;
    POLY_F3 *tri;
    int *a, *bb, *cc, *dd;
    u32 *ot;
    u32 *ote;
    int tz;

    ot = (u32 *)((int)((Disp8008 *)D_800B8008)->ot[disp_buf] + 0x1000);
    ((ScratchSave *)scratch_save_buf)->w[0] = *(int *)0x1F800000;
    ((ScratchSave *)scratch_save_buf)->w[1] = *(int *)0x1F800004;
    ((ScratchSave *)scratch_save_buf)->w[2] = *(int *)0x1F800008;
    ((ScratchSave *)scratch_save_buf)->w[3] = *(int *)0x1F80000C;
    ((ScratchSave *)scratch_save_buf)->w[4] = *(int *)0x1F800010;
    ((ScratchSave *)scratch_save_buf)->w[5] = *(int *)0x1F800014;
    ((ScratchSave *)scratch_save_buf)->w[6] = *(int *)0x1F800018;
    ((ScratchSave *)scratch_save_buf)->w[8] = *(int *)0x1F800020;
    ((ScratchSave *)scratch_save_buf)->w[9] = *(int *)0x1F800024;
    ((ScratchSave *)scratch_save_buf)->w[10] = *(int *)0x1F800028;
    ((ScratchSave *)scratch_save_buf)->w[11] = *(int *)0x1F80002C;
    ((ScratchSave *)scratch_save_buf)->w[12] = *(int *)0x1F800030;
    ((ScratchSave *)scratch_save_buf)->w[13] = *(int *)0x1F800034;
    ((ScratchSave *)scratch_save_buf)->w[14] = *(int *)0x1F800038;
    ((ScratchSave *)scratch_save_buf)->w[15] = *(int *)0x1F80003C;
    D_800B81F8 = 0x1F800000;
    tz = brief_map_cz;  /* FAKE(var): brief_map_cz read here and brief_map_cx two saves later; retail loads brief_map_cx between the 0x44 and 0x48 words */
    ((ScratchSave *)scratch_save_buf)->w[16] = *(int *)0x1F800040;
    ((ScratchSave *)scratch_save_buf)->w[17] = *(int *)0x1F800044;
    map = (tz << 7) + brief_map_cx;
    ((ScratchSave *)scratch_save_buf)->w[18] = *(int *)0x1F800048;

    for (m = 0; m < 9; m += 8) {
        for (i = 0; i < 9; i++) {
            s = map + ((i + m) << 7);  /* FAKE(var): row offset kept in the triangle counter s; retail has both in s3, a separate local takes t1 from the ordering-table slot */
            t = 8 - m;
            for (k = 0; k < 17; k++) {
                v[0] = (k - 8) << 7;
                v[2] = (t - i) << 7;
                v[1] = -(*(u8 *)(D_800B8030 + s + k) & 0xF) << 6;
                SC->z[i][k] = RotTransPers(v, (short *)(D_800B81F8 + i * 0x44 + k * 4), &p, &flag);
            }
        }

        t6 = (u8 *)brief_data + (map + USA_FRG(0x3D20, 0x3CE0)) + (m << 7);
        t5 = t6 + 0x81;
        for (i = 0, k = 0; i < 256; i++, k++) {
            ci = i >> 1;
            col = ci & 0xF;
            c = *t6;
            h0 = c & 0xF;
            h1 = t5[-0x80] & 0xF;
            h3 = t5[-1] & 0xF;
            h2 = t5[0] & 0xF;
            row = i >> 5;
            a = &SC->xy[row][col];
            bb = &SC->xy[row][col + 1];
            cc = &SC->xy[row + 1][col];
            dd = &SC->xy[row + 1][col + 1];
            prim = brief_terrain_lines[disp_buf] + (ci + m * 16);
            if ((menu_tick + (z >> 2)) * 2 % 256 < 0x80)
                us = (menu_tick + (z >> 2)) * 2 % 128;
            else
                us = -0x80 - (menu_tick + (z >> 2)) * 2 % 128;
            prim->tag.g0 = (us >> 1) + 0x60;
            if (h0 == h1 && h0 == h3 && h0 == h2) {
                *(int *)&prim->x0 = *cc;
                *(int *)&prim->x1 = *a;
                *(int *)&prim->x2 = *bb;
                *(int *)&prim->x3 = *bb;
            } else {
                *(int *)&prim->x0 = *a;
                *(int *)&prim->x1 = *bb;
                *(int *)&prim->x2 = *cc;
                *(int *)&prim->x3 = *a;
            }
            if (((u16 *)dd)[0] > 0x140 && ((u16 *)bb)[0] > 0x140 &&
                ((u16 *)cc)[0] > 0x140 && ((u16 *)a)[0] > 0x140 &&
                ((u16 *)a)[1] > 0x1E0 && ((u16 *)dd)[1] > 0x1E0 &&
                ((u16 *)bb)[1] > 0x1E0 && ((u16 *)cc)[1] > 0x1E0) {
                i++;
            } else {
                s = 0;
                b = h0 - h3;  /* FAKE(var): first difference through b; retail computes it first in a1 and adds it second */
                sh0 = ((h0 - h1) + b) << 5;
                g = h1 - h2;
                sh1 = ((h3 - h2) + g) << 5;
                off = (c >> 4) * 4;
                z = (SC->z[row][col] + SC->z[row + 1][col] + SC->z[row][col + 1] + SC->z[row + 1][col + 1]) >> 2;
                z3 = z * 3;
                ote = (u32 *)(z * 4 + (int)ot);
            stop:
                {
                    /* FAKE(block): loop-depth weight for the whole triangle body (s, i, z, m, the 0xFFFFFF mask, the offset chain); a real loop hoists the range test and the brief_terrain_tris address */
                    do {
                        lum = 0xA00 - z3;
                        if (s == 0)
                            lum += sh0;
                        else
                            lum += sh1;
                        r = (((u8 *)brief_terrain_colors)[off] * lum) >> 11;
                        if (r >= 0x100) r = 0xFF;
                        if (r < 0) r = 0;
                        gg = (((u8 *)brief_terrain_colors)[off + 1] * lum) >> 11;
                        if (gg >= 0x100) gg = 0xFF;
                        if (gg < 0) gg = 0;
                        b = (((u8 *)brief_terrain_colors)[off + 2] * lum) >> 11;
                        if (b >= 0x100) b = 0xFF;
                        if (b < 0) b = 0;
                        tri = brief_terrain_tris[disp_buf] + (i + m * 32);
                        if (s == 0) {
                            *(int *)&tri->x0 = *a;
                            *(int *)&tri->x1 = *bb;
                            *(int *)&tri->x2 = *cc;
                            i++;
                        } else {
                            *(int *)&tri->x0 = *bb;
                            /* FAKE(block): loop-depth weight for dd; purpose unknown */
                            do {
                                *(int *)&tri->x1 = *dd;
                            } while (0);
                            *(int *)&tri->x2 = *cc;
                        }
                        tri->tag.r0 = r;
                        tri->tag.g0 = gg;
                        tri->tag.b0 = b;
                        if ((unsigned)(z - 2) < 0x3FE)
                            addPrim(ote, tri);
                        s++;
                    } while (0);
                    if (s < 2)
                        goto stop;  /* FAKE(goto): a real loop hoists the range test and the brief_terrain_tris address (pass 2: kept; documented phony-loop wrapper (loop.md goto-loop), not tried) */
                }
            }
            if ((k & 0xF) == 0xF && k != 0) {
                t5 += 0x70;
                t6 += 0x70;
            }
            t5++;
            t6++;
        }
    }

    save = (int *)scratch_save_buf;
    *(int *)0x1F800000 = save[0];
    *(int *)0x1F800004 = save[1];
    *(int *)0x1F800008 = save[2];
    *(int *)0x1F80000C = save[3];
    *(int *)0x1F800010 = save[4];
    *(int *)0x1F800014 = save[5];
    *(int *)0x1F800018 = save[6];
    *(int *)0x1F80001C = save[7];
    *(int *)0x1F800020 = save[8];
    *(int *)0x1F800024 = save[9];
    *(int *)0x1F800028 = save[10];
    *(int *)0x1F80002C = save[11];
    *(int *)0x1F800030 = save[12];
    *(int *)0x1F800034 = save[13];
    *(int *)0x1F800038 = save[14];
    *(int *)0x1F80003C = save[15];
    *(int *)0x1F800040 = save[16];
    *(int *)0x1F800044 = save[17];
    *(int *)0x1F800048 = save[18];
    AddPrims((P_TAG *)(ot + 1), (P_TAG *)brief_terrain_lines[disp_buf], (P_TAG *)(brief_terrain_lines[disp_buf] + 0xFF));
}

/* Renders the model of each object of the list at brief_data + 0xCF4 that is
   shown for the current mode and lies inside the map window, at its position
   and heading. */
void brief_draw_models(void)
{
    int i;
    int mask;
    int idx;
    int da;
    int pc;
    BriefModelWork w;
    BriefModel *p;

    mask = 1 << save_slot_rec->level;

    for (i = 0; i < *(int *)(brief_data + USA_FRG(0xCF4, 0x1234)); i++) {
        p = (BriefModel *)((unsigned char *)brief_data + USA_FRG(0xCF8, 0x1238) + i * 12);

        if (!(p->flags & mask))
            continue;

        idx = p->index;
        if (p->type == 1)
            idx += save_slot_rec->aces_down;

        da = ((short)p->a >> 7) - brief_map_cx;
        pc = ((short)p->c >> 7) - brief_map_cz;
        if ((unsigned)da >= 0x10)
            continue;
        if ((unsigned)pc >= 0x10)
            continue;

        w.t[0] = p->a - brief_map_ox;
        w.t[1] = p->b;
        w.t[2] = brief_map_oz - p->c;
        w.v[0] = (cam_view_eye[0] - w.t[0]) << 2;
        w.v[1] = (cam_view_eye[1] - w.t[1]) << 2;
        w.v[2] = (cam_view_eye[2] - w.t[2]) << 2;

        cam_set_eye((int *)(cam_view_eye - 8), w.v);
        SetTransMatrix((void *)(cam_view_eye - 8));

        w.rot[2] = 0;
        w.rot[0] = 0;
        w.rot[1] = p->d;
        RotMatrix(w.rot, w.m);

        SetRotMatrix((void *)(cam_view_eye - 8));
        SetMulRotMatrix(w.m);

        if (idx < 12)
            mmdl_render_ft(D_800B8168[idx]);
        else
            mmdl_render_f(D_800B8168[p->index]);

        SetRotMatrix((void *)&cam_view);
    }
}

/* For each 64-byte entry of the list at brief_data + USA_FRG(0x12FC, 0x183C) that is shown
   for the current mode and lies in the 16 x 16 cells from (brief_map_cx,
   brief_map_cz), projects its position and draws a two-segment leader line and a dark box, with the
   entry's three text lines drawn by menu_print beside it. */
void brief_draw_labels(void)
{
    short v[4];
    unsigned short sxy[2];
    short a[2];
    short b[2];
    int p;
    int flag;
    int i, j, w, w2, dx, dz, mask;
    unsigned char *r;
    LINE_F2 *l;
    TILE *t;

    i = 0;
    mask = 1 << save_slot_rec->level;
    menu_font_clut = 6;
    menu_font = 4;
    for (; i < *(int *)(brief_data + USA_FRG(0x12F8, 0x1838)); i++) {
        if (brief_mode == 2 && i != D_800B8330)
            continue;
        r = (unsigned char *)brief_data + (i * 64 + USA_FRG(0x12FC, 0x183C));
        if (!(r[0] & mask))
            continue;
        dx = (*(short *)(r + 0x38) >> 7) - brief_map_cx;
        dz = (*(short *)(r + 0x3C) >> 7) - brief_map_cz;
        cam_look_at(&cam_view, (int)&cam_view.eye);
        cam_set_eye((int *)&cam_view, &cam_view.eye.vx);
        SetTransMatrix(&cam_view);
        SetRotMatrix(&cam_view);
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;
        v[0] = *(short *)(r + 0x38) - brief_map_ox;
        v[1] = *(short *)(r + 0x3A);
        v[2] = brief_map_oz - *(short *)(r + 0x3C);
        RotTransPers(v, (short *)sxy, &p, &flag);
        if ((unsigned)(sxy[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(sxy[1] - 0x8C) >= 0xF1)
            continue;
        if (brief_mode == 2 && (unsigned)(sxy[0] - 0xAD) < 0xF)
            sxy[0] = 0xB4;
        if (r[2] == 0) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] - 0x28) & ~1;
            if (a[1] < 0xB4)
                continue;
        } else if (r[2] == 1) {
            a[0] = sxy[0] + 0x14;
            a[1] = (sxy[1] + 0x28) & ~1;
            if (a[1] >= 0x169)
                continue;
        } else if (r[2] == 2) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] + 0x28) & ~1;
            if (b[1] >= 0x169)
                continue;
        } else if (r[2] == 3) {
            b[0] = sxy[0] - 0x3C;
            b[1] = (sxy[1] - 0x28) & ~1;
            if (b[1] < 0xB4)
                continue;
        }
        if (r[0x14] == 0x5A) {
            for (j = 0; j < 8; j++) {
                (r + j)[4] = D_800AF2A0[save_slot_rec->aces_down][j];
                (r + j)[0x2C] = D_800AF2B4[save_slot_rec->aces_down][j];
            }
        }
        if (r[2] < 2) {
            w = menu_print((int)(r + 4), a[0], a[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += menu_print((int)(r + 0x14), a[0] + w + 6, a[1] - 0x10);
            w += 6;
            w2 = menu_print((int)(r + 0x24), a[0], a[1] + 4);
            if (w < w2)
                w = w2;
            b[0] = a[0] + w;
            b[1] = a[1];
        } else {
            w = menu_print((int)(r + 4), b[0], b[1] - 0x10);
            if (r[0x14] != 0x2D)
                w += menu_print((int)(r + 0x14), b[0] + w + 6, b[1] - 0x10);
            w += 6;
            w2 = menu_print((int)(r + 0x24), b[0], b[1] + 4);
            if (w < w2)
                w = w2;
            a[0] = b[0] + w;
            a[1] = b[1];
        }
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = sxy[0];
        l->y0 = sxy[1];
        l->x1 = a[0];
        l->y1 = a[1];
        l->tag.g0 = 0xC0;
        l->tag.r0 = 0;
        l->tag.b0 = 0;
        addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178), l);
        menu_line_count++;
        l = menu_line_prims[disp_buf] + menu_line_count;
        l->x0 = a[0];
        l->y0 = a[1];
        l->x1 = b[0];
        l->y1 = b[1];
        l->tag.g0 = 0xC0;
        l->tag.r0 = 0;
        l->tag.b0 = 0;
        addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178), l);
        menu_line_count++;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->tag.r0 = 0;
        t->tag.g0 = 0;
        t->tag.b0 = 0;
        t->tag.code |= 2;
        if (r[2] < 2) {
            t->x0 = a[0] - 2;
            t->y0 = a[1] - 0x14;
        } else {
            t->x0 = b[0] - 2;
            t->y0 = b[1] - 0x14;
        }
        t->w = w + 4;
        t->h = 0x28;
        addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1, t);
        menu_tile_count++;
    }
    menu_font_clut = 0;
    menu_font = 1;
}

/* Allocates two sets of four semi-transparent grey sprites and a pair of work records for each. */
void brief_sprites_init(void) {
    int i, j;
    SPRT *s;
    for (i = 0; i < 2; i++) {
        brief_sprites[i] = (SPRT *)sys_heap_alloc(0x50);
        brief_sprite_modes[i] = (int)sys_heap_alloc(0x18);
        SetDrawMode((DR_MODE *)brief_sprite_modes[i], 0, 1, 0x28, 0);
        SetDrawMode((DR_MODE *)(brief_sprite_modes[i] + 0xC), 0, 1, 8, 0);
        for (j = 0; j < 4; j++) {
            s = brief_sprites[i] + j;
            SetSprt(s);
            s->w = 0x40;
            s->h = 0x40;
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            SetSemiTrans(s, 1);
        }
    }
}

/* Sets sprite p to cell n of the 64 x 64 icon sheet (CLUT by row). */
void brief_sprite_set_cell(S97 *p, int n) { p->a = (n & 3) << 6; p->b = (n >> 2) << 6; p->c = n < 4 ? 0x7953 : 0x7952; }

/* Projects the entries of the brief_data table whose flag matches the current
   mask and that lie near the camera, and links up to four sprites for them
   into the ordering table between two fixed primitives. */
void brief_draw_sprites(void)
{
    struct {
        short a[4];
        unsigned short b[4];
        int c;
        int d;
    } L;
    BriefSprite *e;
    int i;
    int j;
    int mask;
    SPRT *sp;
    int off;
    int dx, dz;
    short t2;
    int *p;
    int *q;
    S32 *work;

    j = 0;
    i = 0;

    p = (int *)((Disp8008 *)D_800B8008)->ot[disp_buf];
    mask = 1 << save_slot_rec->level;
    addPrim(p + 1, brief_sprite_modes[disp_buf] + 0xC);

    q = p + 1;

    for (; i < *(int *)(brief_data + USA_FRG(0x32FC, 0x383C)); i++) {
        off = i * 8 + USA_FRG(0x3300, 0x3840);
        e = (BriefSprite *)(brief_data + off);
        if (!(e->flag & mask))
            continue;
        dx = ((short)e->x >> 7) - brief_map_cx;
        dz = ((short)e->z >> 7) - brief_map_cz;
        if ((unsigned)dx >= 0x10)
            continue;
        if ((unsigned)dz >= 0x10)
            continue;

        work = (S32 *)&cam_view;
        cam_look_at((CamView *)work, (int)(work + 1));
        cam_set_eye((int *)work, (int *)(work + 1));
        SetTransMatrix(work);
        SetRotMatrix(work);

        L.a[0] = e->x - brief_map_ox;
        L.a[1] = e->y;
        t2 = brief_map_oz;
        t2 -= e->z;
        L.a[2] = t2;
        RotTransPers(L.a, (short *)L.b, &L.c, &L.d);

        if ((unsigned)(L.b[0] - 0x78) >= 0x8D)
            continue;
        if ((unsigned)(L.b[1] - 0x8C) >= 0x105)
            continue;
        if (brief_mode == 2) {
            if ((unsigned)(L.b[0] - 0xB1) >= 5)
                continue;
            if ((unsigned)(L.b[1] - 0xFF) >= 7)
                continue;
            j += 3;
            L.b[0] = 0xF6;
            L.b[1] = 0x124;
        }

        sp = &brief_sprites[disp_buf][j];
        brief_sprite_set_cell((S97 *)sp, e->cell);
        sp->x0 = L.b[0];
        sp->y0 = L.b[1];
        if (D_800B84E0 & 4) {
            addPrim(q, sp);
        }
        j++;
        if (j >= 4)
            break;
    }

    addPrim(q, brief_sprite_modes[disp_buf]);
}

/* Empty. */
// name?: none (empty, no callers; between brief_draw_sprites and menu_bg_init)
void func_8009815C(void) {
}

/* Allocates the menu backdrop: two full-screen tiles of grey 8 and, for each,
   a DR_MODE that selects subtractive blending before it and one after it. */
void menu_bg_init(void) {
    int i;
    TILE *t;
    menu_bg_tiles = (TILE *)sys_heap_alloc(0x20);
    menu_bg_mode = (int)sys_heap_alloc(0x18);
    menu_bg_end = (int)sys_heap_alloc(0x18);
    for (i = 0; i < 2; i++) {
        t = menu_bg_tiles + i;
        SetTile(t);
        SetSemiTrans(t, 1);
        t->tag.r0 = 8;
        t->tag.g0 = 8;
        t->tag.b0 = 8;
        t->w = 0x140;
        t->x0 = 0;
        t->y0 = 0;
        t->h = 0x1E0;
        SetDrawMode((DR_MODE *)(menu_bg_mode + i * 0xC), 0, 0, 0x40, 0);
        SetDrawMode((DR_MODE *)(menu_bg_end + i * 0xC), 0, 1, 0, 0);
    }
}

/* Draws the menu backdrop at the back of the ordering table: this frame's
   tile of menu_bg_tiles between the menu_bg_mode and menu_bg_end packets,
   opaque when a is 0, otherwise semi-transparent (subtracting 8 from the
   previous picture); nothing when a is negative. */
void menu_draw_bg(int a)
{
    int p, q;
    TILE *t;

    if (a >= 0) {
        p = menu_bg_mode + disp_buf * 12;
        t = &menu_bg_tiles[disp_buf];
        q = menu_bg_end + disp_buf * 12;
        if (a == 0) {
            SetSemiTrans(t, 0);
        } else {
            SetSemiTrans(t, 1);
        }
        t->tag.r0 = a;
        t->tag.g0 = a;
        t->tag.b0 = a;
        CatPrim((int *)p, (int)t);
        CatPrim((int *)t, q);
        AddPrims((P_TAG *)(*(int *)(disp_buf * 4 + D_800B8008 + 0x178) + 0x1FFC), (P_TAG *)p, (P_TAG *)q);
    }
}

/* Empty. */
// name?: none (empty, no callers; between menu_draw_bg and menu_wipe_init)
void func_8009832C(void) {
}

/* Allocates two banks of 30 TILE strips (8x16 semi-transparent grey and
   16x16 blue) for each of two buffers, then two DR_MODE packets. The colour
   variable set twice and the counter set inside do { } while (0) give the
   register choices of the original. */
void menu_wipe_init(void)
{
    int c8;
    int c16;
    int i;
    int j;
    int y;
    TILE *t;
    int k;
    int c;
    unsigned char **p1;
    unsigned char **p2;
    unsigned char **q1;
    unsigned char **q2;

    c8 = 8;
    c16 = 0x10;
    p2 = menu_wipe_bars;
    p1 = menu_wipe_strips;

    for (i = 0; i < 8; i += 4) {
        *p1 = sys_heap_alloc(0x1E0);
        *p2 = sys_heap_alloc(0x1E0);

        j = 0;
        q1 = p1;
        q2 = p2;

        for (; j < 30; j++) {
            y = j << 4;

            t = (TILE *)(*q1 + y);
            SetTile(t);
            SetSemiTrans(t, 1);
            t->tag.r0 = c8;
            t->tag.g0 = c8;
            t->tag.b0 = c8;
            t->x0 = 0;
            t->y0 = y;
            t->w = c8;
            t->h = c16;

            t = (TILE *)(*q2 + y);
            SetTile(t);
            SetSemiTrans(t, 0);
            c = 0xA0;
            t->tag.r0 = c;
            t->tag.g0 = c;
            c = 0xFF;
            t->tag.b0 = c;
            t->x0 = 0;
            t->y0 = y;
            t->w = c16;
            t->h = c16;
        }

        p2++;
        p1++;
    }

    menu_wipe_mode = (int)sys_heap_alloc(0x18);

    do { k = 0; } while (0); /* FAKE(block): the counter set inside do { } while (0) gives the register choices of the original */
    for (; k < 2; k++) {
        SetDrawMode((DR_MODE *)(menu_wipe_mode + k * 0xC), 0, 0, 0x48, 0);
    }
}

/* Steps a screen wipe: 30 strips of 16 bytes per buffer in menu_wipe_strips (and
   menu_wipe_bars when arg0 is 0) are widened with the counter menu_wipe_tick, tinted
   with arg1 and linked into the ordering table. Returns nonzero once the
   counter has passed 0x200 / arg1 + 0x28. */
int menu_wipe_step(int arg0, int arg1)
{
    int v10, v18;
    int size;
    int i, off, off2, s7, s72, t;
    unsigned char **base;
    unsigned char **base2;
    TILE *p;

    if (arg1 < 0)
        return;
    if (menu_wipe_tick < 0)
        return;

    size = 0x150;
    t = disp_buf * 12;
    v10 = menu_wipe_mode + t;
    v18 = menu_bg_end + t;
    if (menu_wipe_tick < 0x29) {
        size = menu_wipe_tick;
        size *= 8;
    }

    i = 0;
    if (arg0 == 0) {
        base = menu_wipe_bars;
        s7 = 0x140 - size;
        off2 = -0x10;
        off = 0;
        do {
            p = (TILE *)(base[disp_buf] + off);
            if (i & 1)
                p->x0 = s7;
            else
                p->x0 = size;
            if (i > 0)
                CatPrim((int *)(base[disp_buf] + off2), (int)p);
            off2 += 0x10;
            i++;
            off += 0x10;
        } while (i < 0x1E);
        if (i > 0) {
            CatPrim((int *)p, (int)menu_wipe_strips[disp_buf]);
        }
        i = 0;
    }

    base2 = menu_wipe_strips;
    s72 = 0x140 - size;
    off2 = -0x10;
    off = 0;
    do {
        p = (TILE *)(base2[disp_buf] + off);
        if (i & 1)
            p->x0 = s72;
        else
            p->x0 = 0;
        p->w = size;
        if (arg1 == 0)
            SetSemiTrans(p, 0);
        else
            SetSemiTrans(p, 1);
        p->tag.r0 = arg1;
        p->tag.g0 = arg1;
        p->tag.b0 = arg1;
        if (i > 0)
            CatPrim((int *)(base2[disp_buf] + off2), (int)p);
        off2 += 0x10;
        i++;
        off += 0x10;
    } while (i < 0x1E);

    if (arg0 == 0) {
        CatPrim((int *)v10, (int)menu_wipe_bars[disp_buf]);
    } else if (arg0 == 1) {
        CatPrim((int *)v10, (int)menu_wipe_strips[disp_buf]);
    }

    CatPrim((int *)(menu_wipe_strips[disp_buf] + 0x1D0), (int)v18);

    AddPrims((P_TAG *)(*(int *)(D_800B8008 + disp_buf * 4 + 0x178) + 0x1FFC),
                  (P_TAG *)v10, (P_TAG *)v18);

    menu_wipe_tick = menu_wipe_tick + 1;
    return (0x200 / arg1 + 0x28) < menu_wipe_tick;
}

/* Sets up the four semi-transparent Gouraud triangles of each buffer in
   menu_arrows (the blinking arrows drawn by menu_draw_arrow). */
void menu_arrows_init(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        menu_arrows[i] = (POLY_G3 *)sys_heap_alloc(0x70);
        for (j = 0; j < 4; j++) {
            POLY_G3 *p = menu_arrows[i] + j;
            SetPolyG3(p);
            SetSemiTrans(p, 1);
        }
    }
}

/* Fills the Gouraud triangle i (28 bytes) of the current buffer's list at
   menu_arrows with a point at x offset by i and two at (x, y -/+ d), d from
   mat_sin of menu_tick; colours it by i and the sign of d and links
   it into the ordering table. */
void menu_draw_arrow(int i, int x, int y)
{
    POLY_G3 *p;
    int d;

    p = menu_arrows[disp_buf] + i;
    d = mat_sin((menu_tick & 0x1F) << 7) >> 11;

    if (i == 0) {
        p->x0 = x + 9, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    } else if (i == 1) {
        p->x0 = x - 9, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    } else if (i == 2) {
        p->x0 = x + 10, p->y0 = y,
        p->x1 = x, p->y1 = y - d,
        p->x2 = x, p->y2 = y + d;
    }

    if (i < 2) {
        if (d > 0) {
            p->tag.r0 = 0x20, p->tag.g0 = 0xFF, p->tag.b0 = 0x20;
            p->r1 = 0x20, p->g1 = 0xFF, p->b1 = 0x20;
            p->r2 = 0, p->g2 = 0xFF, p->b2 = 0;
        } else {
            p->tag.r0 = 0xA0, p->tag.g0 = 0xFF, p->tag.b0 = 0xA0;
            p->r1 = 0xA0, p->g1 = 0xFF, p->b1 = 0xA0;
            p->r2 = 0x80, p->g2 = 0xFF, p->b2 = 0x80;
        }

        addPrim((u32 *)*(int *)(disp_buf * 4 + D_800B8008 + 0x178) + 1, p);
    } else {
        if (d > 0) {
            p->tag.r0 = 0x20, p->tag.g0 = 0x80, p->tag.b0 = 0x20;
            p->r1 = 0x20, p->g1 = 0x80, p->b1 = 0x20;
            p->r2 = 0, p->g2 = 0x80, p->b2 = 0;
        } else {
            p->tag.r0 = 0, p->tag.g0 = 0, p->tag.b0 = 0;
            p->r1 = 0, p->g1 = 0, p->b1 = 0;
            p->r2 = 0, p->g2 = 0x10, p->b2 = 0;
        }

        addPrim((u32 *)*(int *)(disp_buf * 4 + D_800B8008 + 0x178) + 0, p);
    }
}

#ifdef REGION_JAPAN
/* Empties the caption glyph cache: the 256 character codes whose glyphs
   are in VRAM. */
void caption_glyphs_clear(void)
{
    int i;

    for (i = 0xFF; i >= 0; i--)
        D_800BE668[i] = 0;
}

/* Loads into the caption glyph cache the glyphs of a string's two-byte
   characters (first byte 0x80 to 0x9F). */
/* PROTO: typed int although it returns no value; retail keeps $v0 live to the end */
int caption_glyphs_load(unsigned char *s)
{
    int c;

    while ((c = *s) != 0) {
        if (((c + 0x80) & 0xFF) < 0x20U) {
            c = (c << 8) | s[1];
            s++;
            caption_glyph_load(c);
        }
        s++;
    }
}

/* Loads the glyph of two-byte character c into the caption glyph cache,
   unless it is there already: the first free cell takes it, its Kanji ROM
   glyph outlined and copied to VRAM (4 x 16 at 0x2C0, 0x100 on, 16 cells a
   row). Nothing when all 256 are taken. */
/* PROTO: typed int although it returns no value; retail keeps $v0 live to the end */
int caption_glyph_load(int c)
{
    u8 buf[0x80];
    RECT rect;
    int i;
    int found = 0;

    for (i = 0; i < 0x100; i++) {
        if (c == D_800BE668[i])
            return;
        if ((D_800BE668[i] & 0xFFFF) == 0) {
            found = 1;
            break;
        }
    }
    if (found) {
        font_kanji_glyph16(buf, c);
        D_800BE668[i] = c & 0xFFFF;
        caption_glyph_outline(buf);
        rect.x = (i & 0xF) * 4 + 0x2C0;
        rect.y = (i & 0xF0) + 0x100;
        rect.w = 4;
        rect.h = 16;
        LoadImage(&rect, (u32 *)buf);
        DrawSync(0);
    }
}

/* Outlines a 16 x 15 glyph of two pixels a byte (0x80 bytes, the last 8
   cleared): each blank pixel beside an inked one (7) becomes 0xF. */
void caption_glyph_outline(u8 *buf)
{
    int i;
    int x, y;

    for (i = 0x78; i < 0x80; i++)
        buf[i] = 0;
    for (y = 0; y < 15; y++) {
        for (x = 0; x < 8; buf++, x++) {
            if ((*buf & 0xF) == 7) {
                if ((*buf & 0xF0) == 0)
                    *buf |= 0xF0;
                if (x > 0 && (buf[-1] & 0xF0) == 0)
                    buf[-1] |= 0xF0;
                if (y > 0 && (buf[-8] & 0xF) == 0)
                    buf[-8] |= 0xF;
                if ((buf[8] & 0xF) == 0)
                    buf[8] |= 0xF;
            }
            if ((*buf & 0xF0) == 0x70) {
                if ((*buf & 0xF) == 0)
                    *buf |= 0xF;
                if (x > 0 && (buf[1] & 0xF) == 0)
                    buf[1] |= 0xF;
                if (y > 0 && (buf[-8] & 0xF0) == 0)
                    buf[-8] |= 0xF0;
                if ((buf[8] & 0xF0) == 0)
                    buf[8] |= 0xF0;
            }
        }
    }
}

/* Allocates the caption's glyph sprites, 80 textured quads per display
   buffer, and sets their code, colour and texture page. */
void caption_init_sprts(void)
{
    int i, j;
    POLY_FT4 *p;

    for (i = 0; i < 2; i++)
        caption_glyph_sprts[i] = (POLY_FT4 *)sys_heap_alloc(0xC80);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x50; j++) {
            p = caption_glyph_sprts[i] + j;
            *(u32 *)&p->tag = 0x09000000;
            *(u32 *)&p->tag.r0 = 0x2C808080;
            p->tpage = 0x1B;
        }
    }
}

/* Queues the glyphs of string s from (x, y): 16 pixels a two-byte
   character, 8 a space; other one-byte characters are skipped. */
/* PROTO: typed int although it returns no value; retail keeps $v0 live to the end */
int caption_draw_str(unsigned char *s, int x, int y)
{
    int c;

    while ((c = *s) != 0) {
        if (((c + 0x80) & 0xFF) < 0x20U) {
            c = (c << 8) | s[1];
            s++;
            caption_draw_glyph(c, x, y);
            x += 16;
        } else if (c == ' ') {
            x += 8;
        }
        s++;
    }
}

/* Queues the glyph of two-byte character c at (x, y) as the next of the
   80 caption sprites, textured from its cell of the caption glyph cache. */
void caption_draw_glyph(int c, int x, int y)
{
    POLY_FT4 *p;
    int i;

    if (D_800B8170 >= 0x50)
        return;
    p = caption_glyph_sprts[disp_buf] + D_800B8170;
    for (i = 0; i < 0x100; i++) {
        if (c == D_800BE668[i]) {
            p->u0 = i << 4;
            p->v0 = i & ~0xF;
            p->u1 = i * 16 + 15;
            p->v1 = i & ~0xF;
            p->u2 = i << 4;
            p->v2 = (i & ~0xF) + 15;
            p->u3 = i * 16 + 15;
            p->v3 = (i & ~0xF) + 15;
            break;
        }
        if ((D_800BE668[i] & 0xFFFF) == 0)
            return;
    }
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 15;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 0x1F;
    p->x3 = x + 15;
    p->y3 = y + 0x1F;
    p->clut = 0x791B;
    addPrim(OTP, p);
    D_800B8170++;
}

#endif

/* Points the menu's table globals at their data: the object names
   (menu_obj_names, "A-4", "F-4", ...), the aircraft order menu_ac_types
   (one of two by word 0x24 of game_state) and further per-type and
   per-mission tables. */
void menu_init_tables(void) {
    menu_obj_names = (char *)menu_obj_name_tbl;
    menu_target_names = (char *)menu_target_name_tbl;
    if (game_state->ac_set == 1) {
        menu_ac_types = menu_ac_order_1;
    } else {
        menu_ac_types = menu_ac_order_0;
    }
    D_800B8650 = acsel_stat_tbl;
    D_800B822C = debrief_points_tbl;
    menu_obj_values = menu_obj_value_tbl;
    D_800B8560 = debrief_mission_points_tbl;
    D_800B82CC = menu_mission_reward_tbl;
    D_800B8410 = (char *)msel_mission_caption_tbl;
    D_800B8404 = (char *)msel_choice_name_tbl;
    D_800B8288 = (char *)msel_mission_name_tbl;
    menu_bonus_ac_names = (char *)bonus_ac_name_tbl;
    rank_names = (char *)rank_name_tbl;
}

/* Selects the aircraft order menu_ac_types: the second table (with the
   types from 0x10 up) when a is 1, else types 0-15 in order. */
void menu_set_ac_types(int a) { menu_ac_types = (a == 1) ? menu_ac_order_1 : menu_ac_order_0; }

/* The 16-byte target-type list of mission a (0x60 marks an unused entry). */
char *menu_mission_targets(int a) { return menu_mission_target_tbl + a*16; }

/* Allocates the two textured quads of the debriefing map (debrief_map_quads). */
void debrief_init_prims(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)sys_heap_alloc(0x50);
    debrief_map_quads = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        *(u32 *)&p->tag = 0x09000000;
        *(u32 *)&p->tag.r0 = 0x2C808080;
        p->tpage = 5;
        p->clut = 0x7B40;
        p->x0 = 0x10;
        p->y0 = 0xB0;
        p->x1 = 0x90;
        p->y1 = 0xB0;
        p->x2 = 0x10;
        p->y2 = 0x1B0;
        p->x3 = 0x90;
        p->y3 = 0x1B0;
    }
}

/* Debriefing setup. Clears three tables, points eight globals at the words
   of debrief_terms, then scans the flight log debrief_log (game_state +
   0x64; x, y bytes, a 7-bit type at bit 18, bit 16 ends the list) for its
   bounding box and type
   counts, sets debrief_zoom to 2, 1 or 0 from the box size and centres the
   map on the first point.
   The scan is closed by a goto from outside the do { } while (0) that holds
   its body: the body's references weigh as in a loop (w ahead of p) while
   0x5F, 0x5B and 1 stay in the body. */
void debrief_init(void)
{
    int i;
    int m1;
    int v1max, a0max, v1min, a0min;
    int limit, mask;
    u32 w;
    int b0, b1;
    unsigned char t;
    int u;
    int base;
    SaveSlot *p863;
    char *str;
    u32 *p;
    int sh;
    int k;

    menu_title = 0xE;
    D_800B7EB0 = 0xA8;
    D_800B8620 = 0;
    debrief_state = 0;
    debrief_tick = 0;
    D_800B8384 = 0;
    win_count = 0;
    D_800B7EB4 = 0x38;

    for (i = 0xF; i >= 0; i--)
        debrief_kills[i] = 0;
    m1 = -1;
    for (i = 7; i >= 0; i--)
        debrief_rows[i] = m1;
    for (i = 3; i >= 0; i--)
        D_800BC0E0[i] = 0;

    for (i = 0; i < 0x10; i++)
        hud_msg_queue_id[0].tag = 0;

    v1max = 0;
    a0max = 0;
    v1min = 0xFF;
    a0min = 0xFF;
    limit = 0x60;

    base = (int)debrief_terms;
    D_800B7D9C = (int *)(base + 4);
    D_800B7D80 = (int *)(base + 8);
    D_800B7D7C = (int *)(base + 0xC);
    D_800B7E0C = (int *)(base + 0x10);
    debrief_wingman_pay = (int *)(base + 0x14);
    debrief_damage_cost = (int *)(base + 0x18);

    str = (char *)game_state;
    p863 = save_slot_rec;
    mask = 0x10000;

    debrief_reward = (int *)base;
    debrief_total = (int *)(base + 0x1C);
    D_800B83CC = 0;
    D_800B82F8 = 0;
    debrief_ace_down = 0;
    debrief_wingman_down = 0;

    debrief_log = (int)((GameState *)str)->log;
    debrief_killers = (unsigned char *)(str + 0x864);
    rank_gauge_value = p863->points;
    p = (u32 *)debrief_log;

    do { /* FAKE(block): holds the scan body; the goto below re-enters it, so its references weigh as in a loop */
    top:
        w = *p;
        b0 = *(u8 *)p;
        b1 = *((u8 *)p + 1);
        t = (w >> 18) & 0x7F;
        u = t;
        if (u == limit) {
            k = w & mask;
        } else {
            if (v1max < b0) v1max = b0;
            if (a0max < b1) a0max = b1;
            if (b0 < v1min) v1min = b0;
            if (b1 < a0min) a0min = b1;
            if (t == 0x48 || t == 0x49) D_800B83CC++;
            if (u == 0x5F) D_800B82F8++;
            if (u == 0x5B) debrief_ace_down = 1;
            k = *p & mask;
        }
        p++;
    } while (0);
    if (k == 0) goto top; /* FAKE(goto): jumps into the do-while (0) body above, which closes the scan (pass 2: kept; documented phony-loop wrapper (loop.md goto-loop), not tried) */

    if (v1max - v1min < 0x20 && a0max - a0min < 0x20) {
        debrief_zoom = 2;
    } else if (v1max - v1min < 0x40 && a0max - a0min < 0x40) {
        debrief_zoom = 1;
    } else {
        debrief_zoom = 0;
    }

    sh = 0x40 >> debrief_zoom;
    debrief_map_x = ((u8 *)debrief_log)[0] - sh;
    debrief_map_y = ((u8 *)debrief_log)[1] - sh;

    debrief_window_map();
    debrief_rows_init();
    snd_play(0x69, 0x50, 0x50);
}

/* Fills in the 15 entries of the table at win_recs (positions, sizes and, from entry 7 on, a pointer from debrief_row_labels), sets a few fields of later entries and sets win_active to -1 and win_count to 0xF. */
void debrief_rows_init(void)
{
    int i;
    char *p;
    char *r;
    char *q;

    for (i = 0; i < 15; i++) {
        win_recs[i].style = 1;
        *(char *)((int)win_recs + i * 0x2C + 0x2) = 0;
        *(char *)((int)win_recs + i * 0x2C + 0x1) = 0;

        if (i < 12 && i != 7) {
            win_recs[i].from_x = 0xA0;
            win_recs[i].x = 0xA0;
            win_recs[i].to_x = 0x10;
        } else {
            win_recs[i].to_x = 0x10;
            win_recs[i].from_x = 0x10;
            win_recs[i].x = 0x10;
        }

        win_recs[i].y = win_recs[i].from_y = win_recs[i].to_y = 0x1E + i * 0x1C;
        win_recs[i].from_w = 0x6C;
        win_recs[i].w = 0x6C;
        win_recs[i].to_w = 0x6C;
        win_recs[i].from_h = 0x18;
        win_recs[i].h = 0x18;
        win_recs[i].to_h = 0x18;
        win_recs[i].step = 0;
        if ((unsigned)(i - 11) < 3)
            win_recs[i].clut = 5;
        else
            win_recs[i].clut = 0;

        win_recs[i].text_dx = 4;
        win_recs[i].text_dy = 6;
        p = (char *)(i * 0x2C + (int)win_recs);
        p[0x13] = 0;
        ((Win *)p)->text_mode = -1;
        win_recs[i].text_pos = 0;
        if (i >= 7)
            win_recs[i].text = debrief_row_labels[i];
    }

    r = (char *)win_recs;
    r[0x269] = 1;
    r[0x135] = 1;
    q = (char *)win_recs;
    *(short *)(q + 0x28C) = 0xC8;
    *(short *)(q + 0x270) = 0xC8;
    *(short *)(q + 0x284) = 0xC8;
    q[0x294] = 1;
    win_active = -1;
    win_count = 0xF;
}

/* Sets the debriefing window record (menu_boxes) to its first layout, used
   while the flight is replayed on the map. */
void debrief_window_map(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->state = 1;
    q = menu_boxes;
    p->flags = 0;
    q->kind = 1;
    q->tx = 0x50;
    q->ty = 0x130;
    q->tw = 0x84;
    q->timer = 0;
    q->sh = 0;
    q->sw = 0;
    q->sy = 0;
    q->sx = 0;
    q->h = 0;
    q->w = 0;
    q->y = 0;
    q->x = 0;
    q->th = 0x108;
}

/* Sets the debriefing window record (menu_boxes) to its second layout, used
   for the credit tally. */
void debrief_window_tally(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->state = 1;
    q = menu_boxes;
    p->flags = 0;
    q->kind = 1;
    q->tx = 0x108;
    q->ty = 0x70;
    q->tw = 0x54;
    q->timer = 0;
    q->th = 0xA8;
    q->sx = (unsigned short)q->x;
    q->sy = (unsigned short)q->y;
    q->sw = (unsigned short)q->w;
    q->sh = (unsigned short)q->h;
}

/* Debriefing screen (menu screen 1): replays the flight log on the map
   (debrief_replay), and on a button press tallies and commits the result
   (credits, points, route branch, unlocks), shows the credit table and leaves
   for the rank screen (menu screen 2), or in the 0x400 mode sets sys_mode_done
   and sys_next_mode instead. */
void debrief_frame(void)
{
    int x;
    int mode;
    int i;

    x = 1;
    if ((u8)D_800B8620 == x) {
        debrief_init();
    }
    menu_box_step(menu_boxes);

    if (debrief_state == 0) {
        if (menu_boxes->state == 0) {
            x = debrief_replay();
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
            if (pad_pressed & 0x0E000000) {
#else
            if (pad_raw_pressed & 0x8F0) {
#endif
                debrief_tick = 0xE10;
            }
        }
        if (x == 0) {
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
            if (pad_pressed & 0x0E000000) {
#else
            if (pad_raw_pressed & 0x8F0) {
#endif
                debrief_state = 1;
                menu_snd_queue |= 2;
            }
        }
        mode = -(x != 0);
    } else {
        if (debrief_state == x) {
            if (D_800B7EB0 >= 0x19) {
                D_800B7EB0 = D_800B7EB0 - 8;
                if (D_800B7EB0 == 0x18) {
                    debrief_window_tally();
                    menu_title = 0xE;
                    debrief_state = 2;
                    debrief_sum_credit();
                    debrief_add_points();
                    debrief_check_branch();
                    debrief_check_unlocks();
                    debrief_commit();
                    for (i = 0; i < 12; i++) {
                        if (i != 7) {
                            win_recs[i].state = 2;
                        }
                    }
                }
                mode = 0;
            }
        }
    }

    if (mode > 0) {
        if (menu_boxes->state == 0) {
            debrief_draw_marks();
        }
    }

    if (debrief_state == 2) {
        /* FAKE(expr): volatile access keeps the load out of the preceding delay slot */
        if (*(volatile int *)&menu_load_done == 1) {
            debrief_state = 3;
        }
    }
    if (debrief_state == 2) {
        mode = 1;
    } else if (debrief_state >= 3) {
        mode = 2;
    }
    debrief_draw_table(mode);
    menu_draw_bg(8);
    debrief_tick = debrief_tick + 1;

    x = 3;
    if (debrief_state == 5) {
        if (game_state->flags & 0x400) {
            sys_mode_done = 1;
            sys_next_mode = 2;
        } else {
            menu_page_step = 1;
            D_800B8620 = 1;
            menu_page = 2;
            menu_async_done();
        }
    } else {
        if (debrief_state == 4) {
            debrief_state = 5;
        }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
        if (pad_pressed & 0x0E000000) {
#else
        if (pad_raw_pressed & 0x8F0) {
#endif
            if (debrief_state == x) {
                debrief_state = 4;
                menu_snd_queue |= 2;
            }
        }
    }
}

/* Draws the map and replays the flight log up to debrief_tick: the elapsed
   time, the last 20 track segments (the newest growing in tenths), a cross
   for each kill reached (tallied by debrief_add_kill) and "WINGMAN IS DOWN !"
   when a wingman loss is logged. Returns 0 once the end of the log is reached. */
int debrief_replay(void)
{
    u8 buf[16];
    int q, r, cnt;
    int px, py, half, x0, y0;
    int mask, lim;
    int i, idx;
    int c, s7, sx, sy, g;
    unsigned char k;
    POLY_FT4 *p;
    u32 *ot;
    int n, m;
    int one;

    cnt = 0;
    x0 = debrief_map_x;
    y0 = debrief_map_y;
    q = debrief_tick / 10;
    r = debrief_tick % 10;
    mask = (0x80 >> debrief_zoom) - 1;
    half = 0x40 >> debrief_zoom;
    if (x0 < 0)
        x0 = 0;
    lim = 0xFF - mask;
    if (x0 > lim)
        x0 = lim;
    if (y0 < 0)
        y0 = 0;
    if (y0 > lim)
        y0 = lim;
    p = &debrief_map_quads[disp_buf];
    setUVWH(p, x0, y0, mask, mask);
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);
    idx = 1;
    px = ((((u8 *)debrief_log)[0] - x0) << debrief_zoom) + 0x10;
    py = (((((u8 *)debrief_log)[1] - y0) * 2) << debrief_zoom) + 0xB0;
    for (i = 15; i >= 0; i--)
        debrief_kills[i] = 0;
    for (i = 0; i < 16; i++) {
        debrief_slot_credit[i] = 0;
        debrief_row_credit[i] = 0;
    }
    for (i = 3; i >= 0; i--)
        D_800BC0EC[i - 3] = 0;
    debrief_points = 0;
    menu_font_prop = 1;
    if (debrief_wingman_down == 1) {
        i = 4; /* FAKE(var): the constant goes through i; a direct store differs by 2 words */
        menu_font_clut = i;
        if (frame_counter & 8)
            menu_print((int)str_wingman_down, 0x20, 0x6C);
        menu_font_clut = 0;
    }
    menu_font_prop = 0;
    n = (debrief_tick - 1) * NTSC_PAL(24, 20);
    m = game_state->end_time * 2;
    if (m < n)
        n = m;
    fmt_mission_time(n, buf);
    menu_print((int)buf, 0x55, 0x9C);
    one = 1; /* FAKE(var): the constant 1 of the record test and the debrief_wingman_down store in one local; written as literals the function is 4 bytes short */
    for (i = 0;; i++) {
        debrief_map_x = ((px - 0x10) >> debrief_zoom) - half + x0;
        debrief_map_y = (((py - 0xB0) / 2) >> debrief_zoom) - half + y0;
        while ((((u32 *)debrief_log)[idx] >> 17 & 1) == one) {
            c = (((u32 *)debrief_log)[idx] >> 18) & 0x7F;
            k = c;
            if (k == 0x5B)
                k = debrief_ace_types[save_slot_rec->aces_down];
            else if (k == 0x60) {
                if (debrief_log_more(idx) == 0)
                    return 0;
                cnt++;
                idx++;
                continue;
            } else if (k == 0x61 || k == 0x62) {
                debrief_wingman_down = one;
                if (debrief_log_more(idx) == 0)
                    return 0;
                cnt++;
                idx++;
                continue;
            }
            s7 = debrief_killers[cnt];
            if ((u8)(k - 0x47) < 3)
                s7 = 1;
            sx = ((((u8 *)debrief_log)[idx * 4] - x0) << debrief_zoom) + 0x10;
            sy = (((((u8 *)debrief_log)[idx * 4 + 1] - y0) * 2) << debrief_zoom) + 0xB0;
            g = debrief_target_slot((((u32 *)debrief_log)[idx] >> 18) & 0x1FF);
            debrief_points += debrief_kill_points((((u32 *)debrief_log)[idx] >> 18) & 0x1FF);
            debrief_add_kill(((int *)menu_obj_values)[k], k, g);
            debrief_draw_mark(sx, sy, s7);
            if (i == q && r == 0)
                snd_play(0x25, 0x3F, 0x3F);
            if (debrief_log_more(idx) == 0)
                return 0;
            cnt++;
            idx++;
        }
        if (i > q)
            break;
        sx = ((((u8 *)debrief_log)[idx * 4] - x0) << debrief_zoom) + 0x10;
        sy = (((((u8 *)debrief_log)[idx * 4 + 1] - y0) * 2) << debrief_zoom) + 0xB0;
        if (i == q) {
            sx = (sx - px) * r / 10 + px;
            sy = (sy - py) * r / 10 + py;
        }
        if (i == q - 19) {
            px = (px - sx) * (10 - r) / 10 + sx;
            py = (py - sy) * (10 - r) / 10 + sy;
        }
        if (q - i < 20)
            debrief_draw_track(px, py, sx, sy);
        px = sx;
        py = sy;
        if (debrief_log_more(idx) == 0)
            return 0;
        idx++;
    }
    return 1;
}

/* Returns 1 unless log word a carries the end bit (bit 16); at the end plays
   sound 0x69, lists the targets hit and returns 0. */
int debrief_log_more(int a) { int v; a = a * 4 + debrief_log; v = *(unsigned short *)(a + 2) & 1; if (v == 1) { snd_stop(0x69); debrief_list_targets(); return 0; } return 1; }

/* Walks the command words at debrief_log: resets the list state, then for
   each run marked by bit 17 dispatches every entry by its type (0x5B, 0x60
   and 0x61-0x62 handled specially) until bit 16 ends it, then runs the
   finishing passes and sets the flags in save_sys_rec. */
void debrief_tally_log(void)
{
    int i;
    int j;
    int *p;
    int *q;
    int base;
    unsigned w;
    int type;
    unsigned char idx;
    int stop;
    int s0;
    int t;
    unsigned *bp;

    i = 0;
    j = 15;
    debrief_reward = &debrief_terms[0];
    D_800B7D9C = &debrief_terms[1];
    D_800B7D80 = &debrief_terms[2];
    D_800B7D7C = &debrief_terms[3];
    D_800B7E0C = &debrief_terms[4];
    debrief_wingman_pay = &debrief_terms[5];
    debrief_damage_cost = &debrief_terms[6];
    debrief_total = &debrief_terms[7];
    D_800B83CC = 0;
    D_800B82F8 = 0;
    debrief_ace_down = 0;
    debrief_wingman_down = 0;
    debrief_log = (int)game_state->log;
    debrief_killers = game_state->killers;
    rank_gauge_value = save_slot_rec->points;

    p = (int *)D_800BD2CC;
    for (; j >= 0; j--)
        *p-- = 0;

    for (j = 0; j < 16; j++) {
        debrief_slot_credit[j] = 0;
        debrief_row_credit[j] = 0;
    }

    j = 3;
    q = (int *)D_800BC0EC;
    for (; j >= 0; j--)
        *q-- = 0;

    debrief_points = 0;

    for (;;) {
        bp = (unsigned *)debrief_log;
        t = bp[i] >> 17 & 1;
        if (t == 1) {
            do {
                w = bp[i];
                type = (w >> 18) & 0x7F;
                idx = type;
                if ((idx & 0xFF) == 0x5B) {
                    idx = (unsigned char)debrief_ace_types[save_slot_rec->aces_down];
                    goto call; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; a copy of the call block in the 0x5B arm is not cross-jumped (52 bytes more)) */
                } else if ((idx & 0xFF) == 0x60) {
                    stop = (w >> 16) & 1;
                } else if ((unsigned)(type - 0x61) < 2) {
                    debrief_wingman_down = 1;
                    stop = ((unsigned short *)&bp[i])[1] & 1;
                } else {
                call:
                    s0 = debrief_target_slot((((unsigned *)debrief_log)[i] >> 18) & 0x1FF);
                    debrief_points = debrief_points + debrief_kill_points((((unsigned *)debrief_log)[i] >> 18) & 0x1FF);
                    debrief_add_kill(((int *)menu_obj_values)[idx & 0xFF], idx & 0xFF, s0);
                    stop = ((unsigned short *)&((unsigned *)debrief_log)[i])[1] & 1;
                }
                if (stop == 1)
                    goto done;
                do { i++; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown */
                bp = (unsigned *)debrief_log;
                t = bp[i] >> 17 & 1;
            } while (t == 1);
        }
        t = ((unsigned short *)&((unsigned *)debrief_log)[i])[1] & 1;
        if (t == 1)
            goto done;
        i++;
    }
done:
    debrief_list_targets();
    debrief_sum_credit();
    debrief_add_points();
    debrief_check_branch();
    debrief_check_unlocks();
    debrief_commit();

    if (save_slot_rec->ac_set == 0) {
        save_sys_rec->unlocks |= 1;
    }
    if (save_slot_rec->ac_set == 1) {
        save_sys_rec->unlocks |= 2;
    }
    if (rank_from_points(save_slot_rec->points) >= 0xB) {
        save_sys_rec->unlocks |= 4;
    }
    game_state->rank = rank_from_points(save_slot_rec->points);
}

/* Tallies one kill worth a0 credits of target type a1: types 0x37-0x47 by
   category into four counts and sums (0x48 and 0x49 not at all), types
   outside 0x37-0x49 into slot a2 of debrief_kills and debrief_slot_credit
   (a type 0x5B slot worth 25000 more). */
void debrief_add_kill(int a0, int a1, int a2)
{
    int v;
    int s;
    int *p;
    unsigned char *q;
    unsigned char c;

    if ((unsigned char)(a1 - 0x37) < 0x13) {
        c = a1;
        if (c < 0x3C) {
            D_800BC0E4[0]++;
            *D_800B7D80 += a0;
        } else if (c < 0x41) {
            D_800BC0E8[0]++;
            *D_800B7D7C += a0;
        } else if (c < 0x47) {
            D_800BC0E0[0]++;
            *D_800B7D9C += a0;
        } else if (c == 0x47) {
            D_800BC0EC[0]++;
            *D_800B7E0C += a0;
        } else {
            return;
        }
    } else {
        debrief_kills[a2]++;
        p = &debrief_slot_credit[a2];
        v = *p;
        q = menu_targets;
        s = v + a0;
        *p = s;
        if (q[a2] == 0x5B)
            *p = s + 0x61A8;
    }
}

/* Maps a character code (0x5E and 0x5F as 0x5D) to its index in the
   12-entry table at menu_targets; 0 when absent. */
int debrief_target_slot(int c)
{
    int k;
    int i;

    c &= 0x7F;
    k = c;
    c = (unsigned)(c - 0x5E) < 2;
    if (c) {
        k = 0x5D;
    }
    i = 0;
    c = k;
    for (; i < 12; i++) {
        if (c == menu_targets[i]) {
            return i;
        }
    }
    return 0;
}

/* Draws a kill mark at (x, y): a cross of two lines, red for mode 0 or 0x7F,
   blue for 0x80, yellow otherwise; nothing outside the map panel. */
void debrief_draw_mark(int x, int y, int mode)
{
    struct LineF2Raw *p;
    int i;

    if ((unsigned)(x - 0x10) >= 0x81)
        return;
    if ((unsigned)(y - 0xB0) >= 0x101)
        return;

    i = 0;
    while (i < 2) {
        p = (struct LineF2Raw *)menu_line_prims[disp_buf] + menu_line_count;

        if (i == 0) {
            p->x0 = x - 4;
            p->y0 = y - 8;
            p->x1 = x + 4;
            p->y1 = y + 8;
        } else {
            p->x0 = x - 4;
            p->y0 = y + 8;
            p->x1 = x + 4;
            p->y1 = y - 8;
        }

        if (mode == 0 || mode == 0x7F) {
            p->r0 = 0xFF;
            p->g0 = 0;
            p->b0 = 0;
        } else if (mode == 0x80) {
            p->r0 = 0;
            p->g0 = 0;
            p->b0 = 0xFF;
        } else {
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0;
        }

        i++;
        addPrim(*(u32 **)(D_800B8008 + disp_buf * 4 + 0x178), (LINE_F2 *)p);
        menu_line_count++;
    }
}

/* Draws a 2x4 marker tile for every drawable command word at debrief_log:
   words with bit 17 set form a run; types 0x60-0x62 draw nothing, any other
   type places a tile from the word's two position bytes (relative to the
   panel origin in menu_boxes) coloured by debrief_killers[n] (types 0x47-0x49
   always 1). Bit 16 ends the list. */
int debrief_draw_marks(void)
{
    int cnt;
    int idx;
    int base_x;
    int base_y;
    unsigned w;
    int op;
    int c;
    int t;
    int stop;
    int x;
    int y;
    unsigned char *p;
    TILE *tile;
    int bp;

    cnt = 0;
    idx = 0;
    base_x = menu_boxes->x - 0x28;
    base_y = menu_boxes->y - 0x50;

    for (;;) {
        while (bp = debrief_log, t = *(unsigned *)(idx * 4 + bp) >> 17 & 1, t == 1) {
            p = (unsigned char *)(idx * 4 + bp);
            w = *(unsigned *)p;
            op = (w >> 18) & 0x7F;

            if (op == 0x60) {
                t = (w >> 16) & 1;
                if (t == 1)
                    return 0;
                idx++;
                cnt++;
                continue;
            }
            if ((unsigned)(op - 0x61) < 2) {
                t = (w >> 16) & 1;
                if (t == 1)
                    return 0;
                idx++;
                cnt++;
                continue;
            }
            x = (p[0] * 5 >> 4) + base_x;
            tile = menu_tile_prims[disp_buf] + menu_tile_count;
            y = ((unsigned)p[1] * 5 >> 3) + base_y;
            tile->x0 = x - 1;
            tile->y0 = y - 2;
            tile->w = 2;
            tile->h = 4;
            tile->tag.code &= 0xFD;

            c = debrief_killers[cnt];
            if ((unsigned)(op - 0x47) < 3)
                c = 1;

            if (c == 0 || c == 0x7F) {
                tile->tag.r0 = 0xFF;
                tile->tag.g0 = 0;
                tile->tag.b0 = 0;
            } else if (c == 0x80) {
                tile->tag.r0 = 0;
                tile->tag.g0 = 0;
                tile->tag.b0 = 0xFF;
            } else {
                tile->tag.r0 = 0xFF;
                tile->tag.g0 = 0xFF;
                tile->tag.b0 = 0;
            }

            addPrim(*(u32 **)(D_800B8008 + disp_buf * 4 + 0x178), tile);
            stop = *(unsigned short *)(idx * 4 + debrief_log + 2) & 1;
            menu_tile_count = menu_tile_count + 1;
            if (stop == 1)
                return 0;
            idx++;
            cnt++;
        }
        t = *(unsigned short *)(idx * 4 + debrief_log + 2) & 1;
        if (t == 1)
            return 0;
        idx++;
    }
}

/* Adds a green-cyan line to the ordering table if both endpoints are inside the screen window. */
void debrief_draw_track(int x0, int y0, int x1, int y1) {
    LINE_F2 *p;
    if ((unsigned)(x0 - 0x10) <= 0x80 && (unsigned)(y0 - 0xB0) <= 0x100 &&
        (unsigned)(x1 - 0x10) <= 0x80 && (unsigned)(y1 - 0xB0) <= 0x100) {
        p = menu_line_prims[disp_buf] + menu_line_count;
        p->tag.r0 = 0;
        p->tag.g0 = 0xFF;
        p->tag.b0 = 0xFF;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y1;
        addPrim(*(P_TAG **)(disp_buf * 4 + D_800B8008 + 0x178), p);
        menu_line_count++;
    }
}

/* Adds each target slot with kills (other than types 0x37-0x49 and from 0x60)
   to the free entries of debrief_rows, up to seven. */
void debrief_list_targets(void) {
    int i, j;

    for (i = 0; i < 16; i++) {
        if (debrief_kills[i] > 0) {
            unsigned c = menu_targets[i];
            if (c - 0x37 >= 0x13 && c < 0x60) {
                for (j = 0; j < 7; j++) {
                    int v = debrief_rows[j];
                    if (v == i) break;
                    if (v < 0) {
                        debrief_rows[j] = i;
                        break;
                    }
                }
            }
        }
    }
}

/* Marks the menu entries at win_recs visible and draws them with
   debrief_draw_count (mode <= 0) or debrief_draw_amount (mode > 0), then shows the
   help text for the mode. */
void debrief_draw_table(int mode)
{
    int i;
    int id;
    unsigned idx;
    int x, y;

    if (mode < 0)
        debrief_list_targets();

    if (mode == 0) {
        for (i = 8; i < 12; i++) {
            if (win_recs[i].state == 0) {
                win_recs[i].state = 1;
                win_recs[i].text_mode = 1;
            }
        }
    }

    for (i = 0; i < 7; i++) {
        id = debrief_rows[i];
        if (id < 0)
            break;
        if (win_recs[i].state == 0) {
            win_recs[i].state = 1;
            win_recs[i].text_mode = 1;
            idx = *(unsigned char *)(menu_targets + id);
            if (idx >= 0x4B)
                win_recs[i].text = ((int *)menu_target_names)[idx - 0x4B];
            else
                win_recs[i].text = ((int *)menu_obj_names)[idx];
        }
        y = win_recs[i].x;
        x = win_recs[i].y + 4;
        if (mode <= 0)
            debrief_draw_count(i, id, y, x);
        else
            debrief_draw_amount(i, y, x);
    }

    if (mode <= 0) {
        for (i = 8; i < 12; i++) {
            if (D_800BC0E0[i - 8] > 0 || mode == 0) {
                if (win_recs[i].state == 0) {
                    win_recs[i].state = 1;
                    win_recs[i].text_mode = 1;
                }
                debrief_draw_count(i, i, win_recs[i].x, win_recs[i].y + 4);
            }
        }
    } else {
        for (i = 7; i < 15; i++)
            debrief_draw_amount(i, win_recs[i].x, win_recs[i].y + 6);
    }

    if (mode > 0) {
        win_recs[7].state = 1;
        win_recs[12].state = 1;
        win_recs[13].state = 1;
        win_recs[14].state = 1;
        win_recs[7].text_mode = 1;
        win_recs[12].text_mode = 1;
        win_recs[13].text_mode = 1;
        win_recs[14].text_mode = 1;
    }

    menu_font_clut = 0;
    menu_font_prop = 1;

    if (mode == 0) {
        if (frame_counter & 0x20)
            menu_print((int)D_8001B178, 0xC8, 0x188);
    } else if (mode == 1) {
        menu_print((int)D_8001B18C, 0xE0, 0x188);
    } else if (mode == 2) {
        if (frame_counter & 0x20)
            menu_print((int)D_8001B178, 0xC8, 0x188);
    }
}

/* Draws a two-digit count after an 'x' at (x + 0x70, y): from debrief_kills[idx]
   for type < 7, else from D_800BC0E0[type - 8] (types 8..11), first setting
   that entry's shown flag. Declared int: it returns nothing. */
/* PROTO: declared int although it returns nothing */
int debrief_draw_count(int type, int idx, int x, int y)
{
    char *out;

    debrief_count_buf = 0x78;
    D_800B7BF9 = 0x20;
    out = &debrief_count_buf;
    D_800B7BFA = 0x30;
    D_800B7BFB = 0x30;
    debrief_count_buf_term = 0;
    if (type < 7) {
        PUT_NUM2(debrief_kills, idx);
    } else {
        int i = type - 8;

        if ((unsigned)i >= 4)
            return;
        if (win_recs[i + 8].state == 0) {
            win_recs[i + 8].state = 1;
            win_recs[i + 8].text_mode = 1;
        }
        PUT_NUM2(D_800BC0E0, i);
    }
}

/* Draws the label for entry i at (x + 0x78, y). Returns nothing but is not
   void: with void a delay slot before the exit is filled. */
int debrief_draw_amount(int i, int x, int y) {
    char buf[8];

    if (i < 7) {
        if (debrief_rows[i] >= 0) {
            fmt_int_right(debrief_slot_credit[debrief_rows[i]], buf, 8);
            menu_font_prop = 0;
            menu_print((int)buf, x + 0x78, y);
        }
    } else if (i < 15) {
        if (i == 14) {
            menu_font_clut = 3;
        } else if ((unsigned)(i - 11) < 3) {
            menu_font_clut = 5;
        } else {
            menu_font_clut = 0;
        }
        menu_font_prop = 0;
        fmt_int_right(debrief_row_credit[i], buf, 8);
        menu_print((int)buf, x + 0x78, y);
    }
}

#ifdef REGION_JAPAN
/* Japan links fmt_int_right here, not in 6991C.c: the same C as there. */
void fmt_int_right(int n, char *buf, int width) {
    int start;

    if (n < 0) {
        n = -n;
        buf[0] = '-';
    } else {
        buf[0] = ' ';
    }
    buf[width - 1] = 0;
    width -= 2;
    for (start = width; width > 0; width--) {
        if (n == 0) {
            if (width == start) {
                buf[width] = '0';
            } else {
                buf[width] = ' ';
            }
        } else {
            buf[width] = n % 10 + '0';
            n /= 10;
        }
    }
}
#endif

/* Compacts the positive entries of debrief_slot_credit into debrief_row_credit, then adds
   selected entries and three computed terms to the total at *debrief_total. */
void debrief_sum_credit(void)
{
    int i;
    int v;
    int *src;
    int *dst;
    int x;
    int b;
    int q1;
    int q;
    int scale;
    int prod;
    GameState *p;

    i = 0;
    src = debrief_slot_credit;
    dst = debrief_row_credit;
    for (; i < 16; i++, src++) {
        v = *src;
        if (v > 0) {
            *dst = v;
            dst++;
        }
    }

    for (i = 0; i < 7; i++)
        *debrief_total += debrief_row_credit[i];

    for (i = 8; i < 12; i++)
        *debrief_total += debrief_row_credit[i];

    *debrief_reward =
        ((unsigned char *)D_800B82CC)[game_state->mission] * 1000;

    if (game_state->wingman != -1)
        *debrief_wingman_pay = -(*debrief_reward >> 2);
    else
        *debrief_wingman_pay = 0;

    p = game_state;
    x = p->end_hp;
    b = p->aircraft;

    if (x < 0)
        x = 0x1000;
    else
        x = 0x1000 - x;

    x = x * 100 / 4096;
    q1 = x * ((int *)menu_obj_values)[b];
    q = (q1 + 999) / 1000;
    scale = (game_state->level + 1) * 10;
    prod = q * scale;
    *debrief_damage_cost = -prod;

    *debrief_total += *debrief_reward + *debrief_wingman_pay + *debrief_damage_cost;
}

/* Points for a logged kill word: the type's points from D_800B822C, times
   1.5, 2 or 2.5 by bits 7-8 (type 0x5B: the type from debrief_ace_types, times
   2.5, plus 300). */
int debrief_kill_points(unsigned a) {
    int extra = 0;
    unsigned mode = (a & 0x180) >> 7;
    int v = a & 0x7F;
    int r;
    if (v == 0x5B) {
        mode = 3;
        extra = 0x12C;
        v = debrief_ace_types[save_slot_rec->aces_down];
    }
    r = D_800B822C[v];
    if (mode == 1) {
        r = r * 3 / 2;
    } else if (mode == 2) {
        r = r * 2;
    } else if (mode == 3) {
        r = r * 5 / 2;
    }
    return r + extra;
}

/* Adds the kill points and the mission's points (D_800B8560) to word 3 of the
   campaign record save_slot_rec, the points that set the rank. */
void debrief_add_points(void) { SaveSlot *p = save_slot_rec; p->points += debrief_points; p->points += D_800B8560[game_state->mission]; }

/* Sets msel_branch when the mission's branch condition is met (missions 2,
   5, 8, 21 and 23: a count of kills or of logged events equal to the wanted
   number). */
void debrief_check_branch(void) {
    int want;
    int mode = game_state->mission;

    msel_branch = 0;
    switch (mode) {
    case 5:
        D_800B82F8 = debrief_kills[0];
        want = 1;
        break;
    case 2:
    case 8:
        want = 2;
        break;
    case 21:
        D_800B82F8 = D_800B83CC;
        want = 0;
        break;
    case 23:
        D_800B82F8 = D_800BD2A0[0];
        want = 2;
        break;
    default:
        return;
    }
    if (D_800B82F8 == want) {
        msel_branch = 1;
    }
}

/* Over the twelve slots of debrief_kills with types 0x4B-0x5C: sums the counts
   (type 0x5B excepted) and sets debrief_bonus_ac[0] from debrief_bonus_ac_tbl when the sum
   matches debrief_bonus_kill_counts; a type 0x5B slot with count 1 sets debrief_ace_ac[0] from
   debrief_ace_ac_tbl. */
void debrief_check_unlocks(void)
{
    unsigned char found = 0;
    int sum = 0;
    int i;
    int k;
    int idx;
    unsigned c;

    debrief_bonus_ac[0] = -1;
    debrief_ace_ac[0] = -1;
    for (i = 0; i < 12; i++) {
        if (debrief_kills[i] > 0) {
            c = menu_targets[i];
            if (c - 0x4B < 0x12) {
                if (c == 0x5B) {
                    if (debrief_kills[i] == 1)
                        found = 1;
                } else {
                    sum += debrief_kills[i];
                }
            }
        }
    }
    k = game_state->mission;
    c = debrief_bonus_ac_tbl[k];
    if (c < 0x10 && sum == debrief_bonus_kill_counts[k])
        debrief_bonus_ac[0] = c;
    idx = save_slot_rec->aces_down;
    if (found == 1)
        debrief_ace_ac[0] = debrief_ace_ac_tbl[idx];
}

/* Commits the mission result: to the campaign record unless bit 0x400 of word
   0x4C of game_state is set, then to the records. */
void debrief_commit(void) { if (!(game_state->flags & 0x400)) debrief_commit_campaign(); debrief_commit_records(); }

/* Writes the mission result into the campaign record save_slot_rec: the mission,
   msel_branch, kill counts, credits (capped at 9999990), the mission time,
   the aircraft made available or given (debrief_new_ac, debrief_bonus_ac,
   debrief_ace_ac) and the next stage (at most 0x14). */
void debrief_commit_campaign(void)
{
    int a3 = 0;
    int i = 0;
    int c;
    char *d;
    int k;

    debrief_new_ac = -1;
    c = save_slot_rec->stage;
    save_slot_rec->stage_mission[c] = game_state->mission;
    save_slot_rec->branch = msel_branch;
    d = save_slot_rec->stage_kills[c];
    for (; i < 12; i++)
        d[i] = debrief_kills[i];
    save_slot_rec->f72[c] = D_800BC0E4[0];
    save_slot_rec->f88[c] = D_800BC0E8[0];
    save_slot_rec->f9E[c] = D_800BC0E0[0];
    save_slot_rec->money = save_slot_rec->money + D_800BD348[0];
    if (save_slot_rec->money > 0x989676)
        save_slot_rec->money = 0x989676;
    save_slot_rec->stage_time[c] = game_state->end_time * 2;
    save_slot_rec->play_time += game_state->end_time * 2;
    if (debrief_wingman_down == 1)
        save_slot_rec->wingman_down[save_slot_rec->wingman] = c;
    switch (c) {
    case 0: a3 = 2; break;
    case 2: a3 = 4; break;
    case 4: a3 = 6; break;
    case 7: a3 = 8; break;
    case 11: a3 = 0xC; break;
    case 12: a3 = 0xD; break;
    }
    if (a3 > 0) {
        save_slot_rec->ac_owned[a3] = 1;
        debrief_new_ac = a3;
    }
    if (debrief_bonus_ac[0] >= 0) {
        int b;
        save_slot_rec->bonus_ac[debrief_bonus_ac[0]] = 1;
        k = debrief_bonus_ac[0];
        b = (debrief_ace_ac_tbl + 3)[k];
        save_slot_rec->ac_owned[b] = 1;
        debrief_new_ac = b;
    }
    if (debrief_ace_down == 1)
        save_slot_rec->aces_down++;
    k = debrief_ace_ac[0];
    if (k >= 0)
        save_slot_rec->bonus_ac[k] = 1;
    save_slot_rec->stage = save_slot_rec->stage + 1;
    if (save_slot_rec->stage == 0x15)
        save_slot_rec->stage = 0x14;
    game_state->stage = save_slot_rec->stage;
}

/* Updates the records at save_sys_rec: the mission's cleared flag and best time,
   total time and kills and, outside the 0x400 mode, the highest rank, the
   aircraft owned and bit 3 of byte 0x201 once all 16 are owned. */
void debrief_commit_records(void)
{
    int idx;
    int i;
    int t;
    int x;
    int *q;
    int *p;
    u8 *pa;
    u8 *pb;
    u8 *pc;
    short *ps;

    idx = game_state->mission;
    save_sys_rec->missions[idx] |= 2;

    q = &save_sys_rec->best_time[save_slot_rec->level][idx];

    t = game_state->end_time * 2;
    if (t < *q || *q == 0)
        *q = t;

    i = 0;
    save_sys_rec->play_time += t;
    p = debrief_kills;
    q = &save_sys_rec->kills;
    for (; i < 12; i++)
        *q += *p++;

    i = 0;
    p = D_800BC0E0;
    for (; i < 4; i++)
        *q += *p++;

    if ((game_state->flags & 0x400) == 0) {
        x = rank_from_points(save_slot_rec->points);
        if (save_sys_rec->best_rank < x)
            save_sys_rec->best_rank = x;

        i = 0;
        for (; i < 16; i++) {
            ps = &save_sys_rec->ac_flown[((u8 *)menu_ac_types)[i]];
            if (save_slot_rec->ac_owned[i] == 1 && *ps < -1)
                *ps = -1;
        }

        i = 0;
        pa = save_sys_rec->bonus_ac;
        pb = save_slot_rec->bonus_ac;
        for (; i < 16; i++, pa++, pb++) {
            if (*pa == 1 || *pb == 1)
                *pa = 1;
        }

        i = 0;
        pc = save_sys_rec->bonus_ac;
        for (; i < 16; i++, pc++) {
            if (*pc != 1)
                break;
        }
        if (i == 16)
            save_sys_rec->unlocks |= 8;
    }
}

/* Adds the mission time (word 0x50 of game_state, times 2) to the play-time
   totals and, when the aircraft was lost (word 0x54 negative), counts the loss. */
void debrief_add_time(void) {
    int n;
    if (game_state->end_hp < 0) {
        short *s = &save_slot_rec->losses;
        if (*s < 0x7FFF) *s = *s + 1;
        save_sys_rec->losses = save_sys_rec->losses + 1;
    }
    n = game_state->end_time * 2;
    if (!(game_state->flags & 0x400)) save_slot_rec->play_time += n;
    save_sys_rec->play_time += n;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches rank_gauge_init untouched, in the same register. */
void rank_init_prims(int pad) {
    rank_gauge_init(pad);
}

/* Rank screen setup: resets rank_state and the loaded-aircraft id, then sets
   up the rows and the window. */
void rank_init(void) { menu_title = 0xC; D_800B7EB0 = 0x18; D_800B7EB4 = 0x38; D_800B8620 = 0; rank_state = 0; win_count = 0; D_800B86E8 = -1; rank_rows_init(); rank_window_init(); }

/* Initialises the 16 entries of the list at win_recs: copies each entry's start
 * rectangle to its second set, places the rows' vertical positions (or marks the ones
 * to drop), and fills in the last entry. */
void rank_rows_init(void)
{
    int i, v, n, c, off;
    int *q;
    Win *p;

    i = 0;
    c = 3;
    off = 0;
    q = (int *)shop_offered;
    n = 0x1E;
    for (; i < 0xF; off += 0x2C, i++, q++) {
        {
            Win *p0 = (Win *)(off + (int)win_recs);
            unsigned short a = p0->x, b = p0->y, d = p0->w, e = p0->h;
            p0->font_on = 0;
            p0->from_x = a;
            p0->from_y = b;
            p0->from_w = d;
            p0->from_h = e;
        }
        if (i == 7) {
            Win *p7 = &win_recs[7];
            v = (unsigned short)p7->w;
            p7->state = c;
            p7->to_x = -v - 0x12;
        } else if (i < 7 && (p = (Win *)(off + (int)win_recs))->text_mode == -1) {
            v = (unsigned short)p->w;
            p->state = c;
            p->to_x = -v - 0x12;
        } else if (i >= 11 || ((unsigned)(i - 8) < 4 && *q == 0)) {
            Win *p3 = (Win *)(off + (int)win_recs);
            v = (unsigned short)p3->w;
            p3->state = c;
            p3->to_x = -v - 0x12;
        } else {
            ((Win *)(off + (int)win_recs))->to_y = n;
            n += 0x1C;
        }
    }

    win_recs[15].state = 0;
    win_recs[15].mode = 1;
    p = &win_recs[15];
    p->to_x = 0x10;
    p->x = 0x10;
    p->from_x = 0x10;
    p->to_y = 0x118;
    p->y = 0x118;
    p->from_y = 0x118;
    p->to_w = 0xA0;
    p->w = 0xA0;
    p->from_w = 0xA0;
    p->to_h = 0x18;
    p->h = 0x18;
    p->from_h = 0x18;
    p->font_on = 0;
    p->step = 0;
    p->clut = 0;
    win_recs[15].text_dx = 4;
    win_recs[15].text_dy = 6;
    p = &win_recs[15];
    p->text_mode = 1;
    p->text_pos = 0;
    off = save_slot_rec->points;
    v = rank_from_points(off);
    win_recs[15].text = ((int *)rank_names)[v];
}

/* Initialises entries 0-15 of the win_recs table: the first 14 get their
   rectangle copied to the second set, the last two are filled with constants. */
void rank_rows_leave(void)
{
    int i;
    Win *e;
    int x;

    for (i = 0; i < 14; i++) {
        win_recs[i].state = 3;
        e = EN(i);
        e->from_x = e->x;
        e->from_y = e->y;
        e->from_w = e->w;
        e->from_h = e->h;
        e->font_on = 0;
        e->to_x = -e->w - 0x12;
    }
    win_recs[14].state = 3;
    win_recs[14].mode = 1;
    e = &win_recs[14];
    e->x = 0x140;
    e->from_x = 0x140;
    e->to_x = 0x1E;
    e->to_y = 0x1E;
    e->y = 0x1E;
    e->from_y = 0x1E;
    e->to_w = 0xA0;
    e->w = 0xA0;
    e->from_w = 0xA0;
    e->to_h = 0x18;
    e->h = 0x18;
    e->from_h = 0x18;
    e->clut = 3;
    e->text_dx = 4;
    e->step = 0;
    win_recs[14].text_dy = 6;
    e = &win_recs[14];
    e->text_mode = 1;
    e->text_pos = 0;
    e->font_on = 0;
    x = ((int *)menu_bonus_ac_names)[debrief_bonus_ac[0]];
    e = &win_recs[14];
    e[1].mode = 0;
    e->text = x;
    win_recs[15].clut = 0;
    win_recs[15].font_on = 0;
}

/* Sets the rank screen's window record (menu_boxes) to its layout. */
void rank_window_init(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->flags = 7;
    p->state = 3;
    q = menu_boxes;
    q->kind = 1;
    q->tx = 0xF4;
    q->ty = 0xDC;
    q->tw = 0x78;
    q->timer = 0;
    q->th = 0xF0;
    q->sx = (u16)q->x; /* FAKE(expr): the u16 casts keep the lhu loads of this copy (the fields are signed) */
    q->sy = (u16)q->y;
    q->sw = (u16)q->w;
    q->sh = (u16)q->h;
}

/* Sets up the two 0x24-byte records at menu_boxes (type 7, state 3, the
   halfwords at 8..0xE copied from the first record) and their positions. */
void rank_windows_new_ac(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        {
            MenuBox *r = (MenuBox *)(i * 0x24 + (int)menu_boxes); /* FAKE(expr): integer address arithmetic keeps the operand order of the addu */
            r->flags = 7;
            r->state = 3;
        }
        {
            MenuBox *r = (MenuBox *)(i * 0x24 + (int)menu_boxes); /* FAKE(expr): integer address arithmetic keeps the operand order of the addu */
            r->kind = 1;
            r->timer = 0;
            r->sx = (u16)menu_boxes->x; /* FAKE(expr): the u16 casts keep the lhu loads of this copy (the fields are signed) */
            r->sy = (u16)menu_boxes->y;
            r->sw = (u16)menu_boxes->w;
            r->sh = (u16)menu_boxes->h;
        }
    }
    menu_boxes->tx = 0xFA;
    menu_boxes->ty = 0x112;
    menu_boxes->tw = 0x64;
    menu_boxes->th = 0xC4;
    menu_boxes[1].tx = 0x44;
    menu_boxes[1].ty = 0xA8;
    menu_boxes[1].tw = 0x64;
    menu_boxes[1].th = 0xC8;
}

/* Rank screen (menu screen 2), by rank_state: 0 fills the points gauge and
 * shows the rank badge, 1 moves the credit rows away, 2 and 3 show the aircraft
 * gained ("New Aircraft Available!"), 4 and 5 the grid of owned aircraft, 6
 * leaves; a pad press in pad_raw_pressed & 0x8F0 advances the state. */
void rank_frame(void)
{
    unsigned char found;
    int s1;
    int s0;
    int id;
    int n;
    int i;
    TILE *t;

    found = 0;
    if (D_800B8620 == 1)
        rank_init();
    if (rank_state == 0) {
        win_count = 0x10;
        id = rank_gauge_draw(save_slot_rec->points);
        menu_draw_frame(0, 0x140, 0xB4, 0x78);
        if (menu_boxes->state == 0) {
            n = rank_from_points(id);
            rank_draw_badge(0xF4, 0xF0, n, 0x640);
            win_recs[15].text = ((int *)rank_names)[n];
        }
        for (i = 0; i < 15; i++) {
            if (win_recs[i].state != 1) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            for (i = 0; i < 16; i++)
                win_recs[i].state = 3;
        }
        menu_box_step(menu_boxes);
    }
    if (rank_state == 1) {
        menu_title = 0xD;
        rank_rows_leave();
        rank_windows_new_ac();
        if (debrief_bonus_ac[0] >= 0) {
            rank_state = 2;
        } else if (debrief_new_ac > 0) {
            menu_title = 0xF;
            rank_state = 2;
        } else if (debrief_ace_ac[0] < 0) {
            rank_state = 6;
        } else {
            rank_state = 3;
        }
    }
    if (rank_state == 2 || rank_state == 3) {
        if (rank_state == 2) {
            s1 = debrief_bonus_ac[0];
            win_recs[14].text = ((int *)menu_bonus_ac_names)[s1];
        }
        if (rank_state == 3) {
            s1 = debrief_ace_ac[0];
            menu_title = 0xD;
            if (s1 < 0)
                rank_state = 4;
            win_recs[14].text = ((int *)menu_bonus_ac_names)[s1];
        }
        win_count = 0x10;
        if (s1 >= 0) {
            if (menu_boxes[1].state == 0)
                rank_draw_ac_model(s1, 0x44, 0xAC, 0x3E80);
            menu_box_step(menu_boxes + 1);
            win_recs[14].state = 3;
        } else {
            win_recs[14].state = 0;
        }
        if (rank_state == 2) {
            if (menu_boxes->state == 0)
                rank_draw_new_ac();
            menu_box_step(menu_boxes);
            menu_font_clut = 5;
            menu_font_prop = 1;
            menu_print((int)str_new_aircraft, 0x90, 0x50);
            menu_print(((int *)menu_obj_names)[(unsigned char)menu_ac_types[debrief_new_ac]], 0xA0, 0x68);
            menu_font_clut = 0;
        }
        rank_gauge_draw(save_slot_rec->points);
        menu_draw_frame(0, 0x140, 0xB4, 0x78);
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->x0 = (unsigned char)frame_counter + 0x60;
        t->y0 = 0x64;
        t->w = 2;
        t->h = 2;
        t->tag.r0 = 0xC4;
        t->tag.g0 = 0xC4;
        t->tag.b0 = 0xFF;
        t->tag.code &= ~2;
        addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 0x7FF, t);
        menu_tile_count++;
    }
    if (rank_state == 4) {
        if (debrief_bonus_ac[0] < 0 && debrief_ace_ac[0] < 0) {
            rank_state = 6;
        } else {
            rank_grid_init();
            rank_state = 5;
        }
    }
    s0 = 5;
    if (rank_state == s0)
        rank_grid_frame();
    menu_font_clut = 0;
    menu_font_prop = 1;
    if (frame_counter & 0x20)
        menu_print((int)D_8001B178, 0xC8, 0x188);
    if (rank_state == s0)
        menu_draw_bg(0);
    else
        menu_draw_bg(8);
    if (rank_state == 6) {
        menu_page_step = 1;
        win_count = 0;
        D_800B8620 = 1;
    }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if (pad_pressed & 0x0E000000) {
#else
    if (pad_raw_pressed & 0x8F0) {
#endif
        rank_state++;
        menu_snd_queue |= 2;
    }
}

/* Allocates two buffers of 32 textured quads (rank_grid_quads) and fills in both:
   quad j takes a 32-pixel-wide cell of texture page 9 (64 high for the first
   16, 32 high for the rest, with the CLUT at x = 0x100 + 16 * n in row 483 or
   486) and a screen position in rows of five, five, six, then five, five,
   six. */
void rank_grid_init_prims(void)
{
    int i;
    int j;
    POLY_FT4 *p;
    int x0, y0;
    int k;

    for (i = 0; i < 2; i++)
        rank_grid_quads[i] = (POLY_FT4 *)sys_heap_alloc(0x500);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            p = &rank_grid_quads[i][j];
            *(u32 *)p = 0x09000000;
            p->tpage = 9;
            *(u32 *)&p->tag.r0 = 0x2C808080;
            if (j < 16)
                p->clut = ((j * 16 + 0x100) >> 4) + 0x78C0;
            else
                p->clut = (((j - 16) * 16 + 0x100) >> 4) + 0x7980;
            x0 = (j << 5) & 0xFF;
            if (j < 16)
                y0 = (j >> 3) << 6;
            else
                y0 = ((j >> 3) + 2) << 5;
            if (j < 16) {
                SETUV(p, x0, y0, 0x1F, 0x3F);
            } else {
                SETUV(p, x0, y0, 0x1F, 0x1F);
            }
            if (j < 10) {
                SETBOX(p, (j % 5) * 40 + 0x74, (j / 5) * 112 + 0x78, 0x20, 0x40);
            } else if (j < 16) {
                SETBOX(p, (j - 11) * 40 + 0x74, 0x158, 0x20, 0x40);
            } else if (j < 26) {
                k = j - 16;
                SETBOX(p, (k % 5) * 40 + 0x74, (k / 5) * 112 + 0x58, 0x20, 0x20);
            } else {
                SETBOX(p, (j - 27) * 40 + 0x74, 0x138, 0x20, 0x20);
            }
        }
    }
}

/* Starts the aircraft grid: takes the owned-aircraft flags (of the second
   record when D_800B8204 is 1 on menu screen 3, else of the campaign record)
   and puts the cursor on the new aircraft, else on the first owned one. */
void rank_grid_init(void) {
    int i;
    unsigned char *p;
    win_count = 1;
    if (menu_page == 3 && D_800B8204 == 1) {
        rank_owned = save_sys_rec->bonus_ac;
    } else {
        rank_owned = save_slot_rec->bonus_ac;
    }
    rank_cursor = debrief_bonus_ac[0];
    if (rank_cursor < 0) {
        rank_cursor = debrief_bonus_ac[1];
        if (rank_cursor < 0) {
            rank_cursor = 0;
            p = rank_owned;
            for (i = 0; i < 16; i++, p++) {
                if (*p != 0) {
                    rank_cursor = i;
                    break;
                }
            }
        }
    }
    rank_grid_layout();
    rank_grid_label();
}

/* Sets up menu entry 0 of the 0x2C-byte records at win_recs; when the
   current rank_owned slot is 1 it also takes its word from menu_bonus_ac_names. */
void rank_grid_label(void)
{
    win_recs[0].state = 3;
    win_recs[0].mode = 2;
    {
        Win *e = win_recs;
        e->from_x = e->x = -0xA2;
        e->to_x = 0x10;
        e->from_y = e->y = e->to_y = 0x1E;
        e->from_w = e->w = e->to_w = 0xA0;
        e->from_h = e->h = e->to_h = 0x18;
        e->clut = 3;
        e->text_dx = 4;
        e->step = 0;
    }
    win_recs[0].text_dy = 6;
    win_recs[0].font_on = 0;
    if (rank_owned[rank_cursor] == 1) {
        int *q = (int *)(rank_cursor * 4 + (int)menu_bonus_ac_names);
        Win *e = win_recs;
        int w = *q;

        e->text_mode = 1;
        e->text_pos = 0;
        e->text = w;
    } else {
        win_recs->text_mode = -1;
    }
    win_count = 1;
}

/* Fills the 0x24-byte records at menu_boxes: the first gets a fixed rectangle
   and keeps its old one in two copies, then 16 records of 34x80 are placed on a
   grid (ten in two rows of five, the rest in one row below). */
void rank_grid_layout(void)
{
    int i;
    int type;
    int w;
    int h;
    int xb;
    int off;
    int a3, a2, a1, a0;
    int x, y;
    MenuBox *p;
    MenuBox *q;

    i = 0;
    type = 3;
    w = 0x22;
    h = 0x50;
    xb = -0x1B8;

    p = menu_boxes;
    p->flags = 7;
    p->state = 3;

    q = menu_boxes;
    off = 0x48;
    a3 = (u16)q->tx;
    a2 = (u16)q->ty;
    a1 = (u16)q->tw;
    a0 = (u16)q->th;

    q->kind = 1;
    q->tx = 0x3C;
    q->ty = 0xB0;
    q->tw = 0x5C;
    q->timer = 0;
    q->th = 0xC8;
    q->x = a3;
    q->sx = a3;
    q->y = a2;
    q->sy = a2;
    q->w = a1;
    q->sw = a1;
    q->h = a0;
    q->sh = a0;

top:
    {
        {
            MenuBox *r = (MenuBox *)(off + (int)menu_boxes);
            r->state = type;
            r->flags = type;
        }
        ((MenuBox *)(off + (int)menu_boxes))->kind = 0;
        ((MenuBox *)(off + (int)menu_boxes))->timer = 0;

        if (i < 10) {
            int t;
            t = i / 5;
            x = 0x84 + (i - t * 5) * 40;
            y = 0x78 + t * 112;
        } else {
            x = xb + 0x84;
            y = 0x158;
        }

        xb += 0x28;
        i++;

        {
        MenuBox *s = (MenuBox *)(off + (int)menu_boxes);
        off += 0x24;

        s->sx = s->x = s->tx = x;
        s->sy = s->y = s->ty = y;
        s->tw = w;
        s->w = w;
        s->sw = w;
        s->th = h;
        s->h = h;
        s->sh = h;
        if (i < 16)
            goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while gives 47 differing words) */
        }
    }
}

/* Selection screen step: the direction bits of pad_repeat move the cursor
   rank_cursor within and between the rows 0-4, 5-9 and 10-15, then the
   entries are dimmed and the available ones queued for drawing. */
void rank_grid_frame(void)
{
    int changed;
    int i;
    POLY_FT4 *p;

    changed = 0;

    if (pad_repeat & 0x01000000) {
        menu_snd_queue |= 1;
        if (rank_cursor == 4) {
            rank_cursor = 0;
        } else if (rank_cursor == 9) {
            rank_cursor = 5;
        } else if (rank_cursor == 15) {
            rank_cursor = 10;
        } else {
            rank_cursor = rank_cursor + 1;
        }
        changed = 1;
    } else if (pad_repeat & 0x00800000) {
        menu_snd_queue |= 1;
        if (rank_cursor == 0) {
            rank_cursor = 4;
        } else if (rank_cursor == 5) {
            rank_cursor = 9;
        } else if (rank_cursor == 10) {
            rank_cursor = 15;
        } else {
            rank_cursor = rank_cursor - 1;
        }
        changed = 1;
    }

    if (pad_repeat & 0x00200000) {
        menu_snd_queue |= 1;
        if (rank_cursor < 5) {
            rank_cursor = rank_cursor + 11;
        } else if (rank_cursor < 10) {
            rank_cursor = rank_cursor - 5;
        } else if (rank_cursor == 10) {
            rank_cursor = 5;
        } else {
            rank_cursor = rank_cursor - 6;
        }
        changed = 1;
    } else if (pad_repeat & 0x00400000) {
        menu_snd_queue |= 1;
        if (rank_cursor < 5) {
            rank_cursor = rank_cursor + 5;
        } else if (rank_cursor < 10) {
            rank_cursor = rank_cursor + 6;
        } else if (rank_cursor == 10) {
            rank_cursor = 0;
        } else {
            rank_cursor = rank_cursor - 11;
        }
        changed = 1;
    }

    if (changed == 1) {
        if (rank_owned[rank_cursor] == 1) {
            win_recs[0].text = *(int *)(menu_bonus_ac_names + rank_cursor * 4);
            win_recs[0].text_mode = 1;
            win_recs[0].text_pos = 0;
        } else {
            win_recs[0].text_mode = -1;
        }
    }

    {
        int k = rank_cursor + 2;
        if (menu_boxes[k].state == 0) {
            menu_boxes[k].g = 0xFF;
        }
    }

    if (menu_boxes->state == 0) {
        if (rank_owned[rank_cursor] == 1) {
            rank_draw_ac_model(rank_cursor, 0x3C, 0xB0, 0x3E80);
        }

        for (i = 0; i < 16; i++) {
            int k = i + 2;
            menu_boxes[k].r >>= 1;
            menu_boxes[k].g >>= 1;
            menu_boxes[k].b >>= 1;

            if (rank_owned[i] == 1) {
                menu_boxes[k].r >>= 1;
                menu_boxes[k].g >>= 1;
                menu_boxes[k].b >>= 1;

                p = rank_grid_quads[disp_buf] + i;
                if (i == rank_cursor) {
                    *(u32 *)((u8 *)p + 4) = 0x2C808080;
                } else {
                    *(u32 *)((u8 *)p + 4) = 0x2C303030;
                }
                addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);

                p = rank_grid_quads[disp_buf] + (i + 16);
                if (i == rank_cursor) {
                    *(u32 *)((u8 *)p + 4) = 0x2C808080;
                } else {
                    *(u32 *)((u8 *)p + 4) = 0x2C303030;
                }
                addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);
            }
        }
    }

    for (i = 0; i < 0x12; i++) {
        if (i != 1) {
            menu_box_step(menu_boxes + i);
        }
    }

    menu_boxes_init();
}

/* Loads the GTE with a view from distance d along z, turned about y by an
   angle from menu_tick, and the screen offset (x, y); calls mmdl_render_ft
   with mmdl_bonus_ac_models[idx], then puts the offset back to (0xA0, 0xF0). */
void rank_draw_ac_model(int idx, int x, int y, int d)
{
    short r[4];
    int m[8];
    CamView u;

    u.eye.vx = 0;
    u.eye.vy = 0;
    u.eye.vz = -d;
    u.at.vx = 0;
    u.at.vy = 0;
    u.at.vz = 0;
    u.roll = 0;
    ((void (*)(S32 *))cam_look_at)((S32 *)&u);
    cam_set_eye((int *)&u, &u.eye.vx);
    SetTransMatrix(&u);
    r[1] = mat_sin(0x400 - ((menu_tick << 4) & 0xFFF)) >> 6;
    r[2] = 0;
    r[0] = 0;
    RotMatrix(r, m);
    SetRotMatrix(&u);
    SetMulRotMatrix(m);
    SetGeomOffset(x, y);
    SetGeomScreen(0x180);
    mmdl_render_ft(mmdl_bonus_ac_models[idx]);
    SetGeomOffset(0xA0, 0xF0);
}

/* Renders the aircraft debrief_new_ac (loading it first when it changed) with
   mmdl_render_aircraft at screen offset (0xFA, 0x140). */
void rank_draw_new_ac(void)
{
    int s2;
    int *p;
    int *q;
    S32 m;
    short rot[3];

    s2 = debrief_new_ac;
    if (D_800B86E8 != s2) {
        hgr_load_aircraft(s2, s2);
        D_800B86E8 = s2;
    }

    p = &cam_view.eye.vx;
    q = p - 8;

    p[0] = 0;
    cam_view.eye.vy = -0xBB8;
    cam_view.eye.vz = 0x1B58;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;

    ((void (*)(S32 *))cam_look_at)((S32 *)q);
    cam_set_eye(q, p);
    SetTransMatrix(q);

    rot[1] = (menu_tick << 3) & 0xFFF;
    rot[2] = 0;
    rot[0] = 0;
    RotMatrix(rot, &m);

    SetRotMatrix(q);
    SetMulRotMatrix(&m);

    SetGeomOffset(0xFA, 0x140);
    SetGeomScreen(0x180);

    mmdl_render_aircraft(s2, s2, 0);
    mmdl_render_aircraft(s2 + 0x10, s2, 0);

    SetGeomOffset(0xA0, 0xF0);
}

/* Like rank_draw_ac_model: sets the GTE matrices for a model at depth d, rotated
   by frame_counter, with the screen offset (x, y), passes entry idx of
   mmdl_badge_models to mmdl_render_f (and entry 21 after entry 20), then restores
   the offset. */
void rank_draw_badge(int x, int y, int idx, int d)
{
    short r[4];
    int m[8];
    CamView u;

    u.eye.vx = 0;
    u.eye.vy = 0;
    u.eye.vz = -d;
    u.at.vx = 0;
    u.at.vy = 0;
    u.at.vz = 0;
    u.roll = 0;
    ((void (*)(S32 *))cam_look_at)((S32 *)&u);
    cam_set_eye((int *)&u, &u.eye.vx);
    SetTransMatrix(&u);
    r[1] = mat_sin(0x400 - ((frame_counter << 4) & 0xFFF)) >> 5;
    r[2] = 0;
    r[0] = 0;
    RotMatrix(r, m);
    SetRotMatrix(&u);
    SetMulRotMatrix(m);
    SetGeomOffset(x, y);
    SetGeomScreen(0x180);
    mmdl_render_f(mmdl_badge_models[idx]);
    if (idx == 0x14)
        mmdl_render_f(mmdl_badge_models[21]);
    SetGeomOffset(0xA0, 0xF0);
}

/* Sets up the four flat quads of each buffer of the rank gauge. */
void rank_gauge_init(int pad) {
    int i, j;
    for (i = 0; i < 2; i++) {
        rank_gauge_polys[i] = (POLY_F4 *)sys_heap_alloc(0x60);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            SetPolyF4(rank_gauge_polys[i] + j);
        }
    }
}

/* Draws the two gauge bars (blue at y 400, green at y 360), each a quad plus a
   4-pixel bevel quad, from the value v; rank_gauge_value steps toward v by v/128 per
   call. Returns rank_gauge_value. */
int rank_gauge_draw(int v)
{
    int h;
    int k;
    int y;
    int ya, yb;
    POLY_F4 *p;

    if (rank_gauge_value < v) {
        h = v / 128;
        if (h == 0)
            h = 1;
        v = rank_gauge_value;
        rank_gauge_value = v + h;
    } else {
        rank_gauge_value = v;
    }
    if (v > 40000)
        v = 40000;

    p = rank_gauge_polys[disp_buf];
    h = v * 172 / 40000 + 8;
    y = 400;
    setXY4(p, 0, y, h, y, 0, y + 8, h, y + 8);
    p->tag.r0 = 0; p->tag.g0 = 0; p->tag.b0 = 0x60;
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);

    p = rank_gauge_polys[disp_buf] + 1;
    ya = 400;
    if (h < 4)
        h = 4;
    setXY4(p, 0, ya, h, ya, 0, ya - 4, h - 4, ya - 4);
    p->tag.r0 = 0; p->tag.g0 = 0; p->tag.b0 = 0xA0;
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);

    k = rank_from_points(v);
    if (k != 0)
        v -= rank_thresholds[k - 1];
    h = v * 172 / (rank_thresholds[k] - rank_thresholds[k - 1]) + 8;

    y = 360;
    p = rank_gauge_polys[disp_buf] + 2;
    setXY4(p, 0, y, h, y, 0, y + 8, h, y + 8);
    p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);

    p = rank_gauge_polys[disp_buf] + 3;
    yb = 360;
    if (h < 4)
        h = 4;
    setXY4(p, 0, yb, h, yb, 0, yb - 4, h - 4, yb - 4);
    p->tag.r0 = 0; p->tag.g0 = 0x80; p->tag.b0 = 0;
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 2, p);
    return rank_gauge_value;
}

/* Rank for a points total: the index of the first of the 20 thresholds in
   rank_thresholds above it (20 past the last, 0 for no points). */
int rank_from_points(int a) { int i; if (a == 0) return 0; for (i = 0; i < 20; i++) { if (a < rank_thresholds[i]) return i; } return i; }

/* Fills out[0..2] for the stage after stage a0: the number of missions to
   choose from (2 for stages 4, 6, 8 and 16 when msel_branch is set, always
   for 14) and the first and second mission, from msel_stage_first_mission. */
void msel_stage_missions(int a0, int *a1) {
    int a2;

    a0 += 1;
    if (a0 == 4 || a0 == 6 || a0 == 8 || a0 == 0x10) {
        if (msel_branch == 1)
            a1[0] = 2;
        else
            a1[0] = 1;
    } else {
        a1[0] = 1;
    }
    if (a0 == 0xE)
        a1[0] = 2;

    a2 = msel_stage_first_mission[a0];

    if ((unsigned)(a0 - 0xF) < 3 && game_state->alt_route == 1) {
        if (a0 == 0xF) a2 = 0x18;
        if (a0 == 0x10) a2 = 0x1B;
        if (a0 == 0x11) a2 = 0x1D;
    }

    a1[1] = a2;
    if (a0 == 0xE) {
        a1[2] = 0x17;
    } else if (a0 == 0x10 && a2 == 0x1B) {
        a1[2] = 0x15;
    } else if (a1[0] == 2) {
        a1[2] = a2 + 1;
    } else {
        a1[2] = a2;
    }

    a1[1] = a1[1] - 1;
    a1[2] = a1[2] - 1;
}

/* Damage-cost screen setup: loads a 16-colour CLUT to (0x1B0, 0x1E4) and
   resets the screen's counters; Japan also loads its captions' glyphs
   anew. */
void dmgcost_init(void) {
    RECT r;
    r.x = 0x1B0;
    r.y = 0x1E4;
    r.w = 0x10;
    r.h = 1;
    LoadImage(&r, dmgcost_clut);
    DrawSync(0);
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    dmgcost_load_captions();
#endif
    dmgcost_tick = 0;
    dmgcost_text_len = 0;
    dmgcost_text_done = 0;
    menu_title = -1;
    win_count = 0;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the damage costs screen's four captions. */
void dmgcost_load_captions(void)
{
    int i;

    for (i = 0; i < 4; i++)
        caption_glyphs_load(D_800B1A48[i]);
}
#endif

/* Damage-cost screen (menu screen 0): on the first frame works out the
   damage in percent (100 when the aircraft was lost) and its cost from the
   aircraft's value and word 0x20 of game_state, taken off the credits when
   word 0x5C is 0; types out the replacement text, then prints the aircraft
   name, "DAMAGE COSTS:" and the percentage, and after a button press moves
   on to menu screen 3 or 1. Japan also prints a caption, one per 64 ticks
   (D_800B1A48), and reads the buttons as Europe does. */
void dmgcost_frame(void)
{
    char buf[8];
    int a54;
    int s;
    int neg;
    int idx;
    int q;
    int m;

    if (D_800B8620 == 1) {
        D_800B8620 = 0;
        dmgcost_init();
        a54 = game_state->end_hp;
        idx = game_state->aircraft;
        if (a54 < 0)
            dmgcost_percent = 0x1000;
        else
            dmgcost_percent = 0x1000 - a54;
        s = dmgcost_percent * 100;
        if (s < 0)
            s += 0xFFF;
        s >>= 12;
        q = (s * ((int *)menu_obj_values)[idx] + 999) / 1000;
        m = (game_state->level + 1) * 10;
        dmgcost_percent = s;
        neg = -(q * m);
        dmgcost_amount = neg;
        if (game_state->ok == 0)
            save_slot_rec->money += neg;
        if (save_slot_rec->money < 0)
            save_slot_rec->money = 0;
    }

    menu_draw_bg(0);
    menu_font_prop = 1;
    if (dmgcost_tick < 0x100) {
        if (dmgcost_text_done == 0) {
            dmgcost_text_done = menu_print_typed((int)dmgcost_texts[0], USA_FRG(0x20, 0x28), 0x50, dmgcost_text_len);
            if (frame_counter & 1)
                dmgcost_text_len++;
        } else {
            menu_print((int)dmgcost_texts[0], USA_FRG(0x20, 0x28), 0x50);
        }
#ifdef REGION_JAPAN
        MENU_CAPTION(D_800B1A48[dmgcost_tick >> 6]);
#endif
        menu_print(((int *)menu_obj_names)[game_state->aircraft], 0x78, 0x120);
        menu_font_clut = 5;
        menu_print((int)str_damage_costs, USA_FRA_GER(0x78, 0x58, 0x78), 0x140);
        menu_font_prop = 0;
        fmt_int_right(dmgcost_amount, buf, 7);
        menu_print((int)buf, 0xDC, 0x140);
        menu_font_clut = 0;
        if (game_state->end_hp >= 0) {
            fmt_int_right(dmgcost_percent, buf, 7);
            menu_print((int)buf, 0xDC, 0x160);
            menu_print((int)str_percent, 0x114, 0x160);
        }
        {
        int k = dmgcost_tick;
        menu_font_prop = 1;
        if (k == 0xFF) {
            if (menu_load_done == 0)
                menu_print((int)D_8001B2F8, 0xC8, 0x180);
            else if (frame_counter & 0x10)
                menu_print((int)D_8001B304, 0xC8, 0x180);
        }
        }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
        if ((pad_pressed & 0x0E000000) && *(volatile int *)&menu_load_done == 1) { /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
#else
        if ((pad_raw_pressed & 0x8F0) && *(volatile int *)&menu_load_done == 1) { /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
#endif
            snd_play(1, 0x54, 0x54);
            dmgcost_tick = 0x100;
        }
    }

    if (dmgcost_tick != 0xFF)
        dmgcost_tick++;
    if (dmgcost_tick == 0x104) {
        if (game_state->ok == 0) {
            debrief_add_time();
            menu_async_done();
            menu_page_step = 3;
            D_800B8620 = 1;
        } else if (game_state->end_hp < 0) {
            short *h = &save_slot_rec->losses;
            if (*h < 0x7FFF)
                *h = *h + 1;
            menu_page_step = 1;
            D_800B8620 = 1;
            save_sys_rec->losses++;
        }
    }
}
