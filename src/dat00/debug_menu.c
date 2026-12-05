#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Scratchpad word i, and the record scratch_save_buf points to. */
#define SPW(i) (*(int *)(0x1F800000 + (i) * 4))
#define REC66A4 ((DbgScratchSave *)scratch_save_buf)

/* debug_menu's .data, 0x800ACED8-0x800ACF48. */
extern char D_800B710C[];
extern char str_dbg_attract[];
extern char str_dbg_briefing[];
extern char str_dbg_font[];
extern char str_dbg_free_camera[];
extern char str_dbg_game[];
extern char str_dbg_ground_map[];
extern char str_dbg_rapid_fire[];
extern char str_dbg_root_menu[];
extern char str_dbg_title[];
extern char str_dbg_window_contents[];
extern char str_dbg_window_toggle[];
char *dbg_menu_labels[12] = {
    str_dbg_root_menu, D_800B710C, str_dbg_window_toggle, str_dbg_window_contents,
    str_dbg_font, str_dbg_title, str_dbg_briefing, str_dbg_game,
    str_dbg_ground_map, str_dbg_rapid_fire, str_dbg_attract, str_dbg_free_camera,
};
unsigned char map_high_cells[64] = {
    0, 1, 2, 3, 4, 5, 0, 1,
    6, 7, 8, 9, 0, 1, 2, 3,
    0x0A, 0x0B, 0x0C, 0x0D, 6, 7, 8, 9,
    0x0E, 0x0F, 4, 5, 0x0A, 0x0B, 0x0C, 0x0D,
    4, 5, 2, 3, 0x0E, 0x0F, 2, 3,
    6, 7, 8, 9, 6, 7, 8, 9,
    0x0A, 0x0B, 0x0C, 0x0D, 0x0A, 0x0B, 0x0C, 0x0D,
    0x0E, 0x0F, 0, 1, 0x0E, 0x0F, 4, 5,
};

/* Builds the debug ROOT MENU (labels in dbg_menu_labels: 0 the title, 2 debug
   window on/off, 4 font, 5-7 and 10 start the title, briefing, game or
   attract mode, 8 ground map, 11 free camera).
   Fills dbg_menu_items with seven fixed entries and one or three more chosen by
   sys_mode, and stores the count in dbg_menu_count. */
void dbg_menu_build(void) {
    int n = 0;
    dbg_menu_items[n++] = 0;
    dbg_menu_items[n++] = 2;
    dbg_menu_items[n++] = 4;
    dbg_menu_items[n++] = 5;
    dbg_menu_items[n++] = 6;
    dbg_menu_items[n++] = 7;
    dbg_menu_items[n++] = 10;
    switch (sys_mode) {
    case 2:
        dbg_menu_items[n++] = 1;
        break;
    case 4:
        dbg_menu_items[n++] = 8;
        dbg_menu_items[n++] = 11;
        dbg_menu_items[n++] = 1;
        break;
    default:
        dbg_menu_items[n++] = 1;
        break;
    }
    dbg_menu_count = n;
}

/* The debug ROOT MENU window (slot 5).
   Handles the list of entries in dbg_menu_items when the flags at
   disp_slots + 0x214C have bit 1 set: loads the scratchpad words from the
   record at 0x2184, picks the entry whose band (height word 8 from word 3)
   holds dbg_cursor_rel_y, acts on it when the input bit 0x200000 is set, and
   prints the entries with markers around the picked one. Otherwise, on
   input 0x400000 while dbg_win_hover is negative, sets bit 0x200, positions
   the block from dbg_cursor_x and dbg_cursor_y and calls disp_slot_set_envs. */
int dbg_menu_update(void)
{
    u8 *b = disp_slots;
    int fl = *(int *)(b + 0x214C);
    u8 *rec = b + 0x2148;
    int sel;
    int i;

    if (fl & 2) {
        int *save = (int *)scratch_save_buf;
        int *src;
        int v2, v3, v7, v8, v14, v18;

        save[0] = SPW(0);
        save[1] = SPW(1);
        save[2] = SPW(2);
        save[3] = SPW(3);
        save[4] = SPW(4);
        save[5] = SPW(5);
        save[6] = SPW(6);
        save[8] = SPW(8);
        save[9] = SPW(9);
        save[10] = SPW(10);
        save[11] = SPW(11);
        save[12] = SPW(12);
        save[13] = SPW(13);
        save[14] = SPW(14);
        save[15] = SPW(15);
        save[16] = SPW(16);
        save[17] = SPW(17);
        save[18] = SPW(18);

        src = *(int **)(b + 0x2184);
        SPW(0) = src[0];
        SPW(1) = src[1];
        v2 = src[2];
        SPW(2) = v2;
        v3 = src[3];
        SPW(3) = v3;
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        v8 = src[8];
        v7 = src[7];
        SPW(8) = v8;
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        SPW(13) = src[13];
        v14 = src[14];
        D_800B8008 = (int)rec;
        scratch_save_buf = (int)src;
        SPW(7) = v7;
        SPW(14) = v14;
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        v18 = src[18];
        SPW(0) = v2;
        SPW(1) = v3;
        SPW(18) = v18;

        sel = -1;
        if (dbg_win_hover == *(int *)(b + 0x2148) && dbg_win_hit_part == 0) {
            int j;
            for (j = 0; j < dbg_menu_count; j++) {
                if (dbg_cursor_rel_y >= SPW(3) + j * SPW(8) && dbg_cursor_rel_y < SPW(3) + j * SPW(8) + SPW(8)) {
                    sel = j;
                    break;
                }
            }
            if ((dbg_cursor_buttons & 0x200000) && sel >= 0) {
                switch (dbg_menu_items[sel]) {
                case 2: {
                    u8 *e = disp_slots;
                    int f = *(int *)(e + 0x1AA4);
                    if (f & 2)
                        disp_slot_close((char *)(e + 0x1AA0));
                    else
                        *(int *)(e + 0x1AA4) = f | 0x200;
                    break;
                }
                case 3:
                    if (++dbg_info_page >= 2)
                        dbg_info_page = 0;
                    break;
                case 4: {
                    int *s;

                    {
                        int *save = (int *)scratch_save_buf;
                        save[0] = SPW(0);
                        save[1] = SPW(1);
                        save[2] = SPW(2);
                        save[3] = SPW(3);
                        save[4] = SPW(4);
                        save[5] = SPW(5);
                        save[6] = SPW(6);
                        save[8] = SPW(8);
                        save[9] = SPW(9);
                        save[10] = SPW(10);
                        save[11] = SPW(11);
                        save[12] = SPW(12);
                        save[13] = SPW(13);
                        save[14] = SPW(14);
                        save[15] = SPW(15);
                        save[16] = SPW(16);
                        save[17] = SPW(17);
                        save[18] = SPW(18);
                    }
                    s = *(int **)(disp_slots + 0x1ADC);
                    SPW(0) = s[0];
                    SPW(1) = s[1];
                    SPW(2) = s[2];
                    SPW(3) = s[3];
                    SPW(4) = s[4];
                    SPW(5) = s[5];
                    SPW(6) = s[6];
                    SPW(7) = s[7];
                    SPW(8) = s[8];
                    SPW(9) = s[9];
                    SPW(10) = s[10];
                    SPW(11) = s[11];
                    SPW(12) = s[12];
                    D_800B8008 = (int)(disp_slots + 0x1AA0);
                    scratch_save_buf = (int)s;
                    SPW(13) = s[13];
                    SPW(14) = s[14];
                    SPW(15) = s[15];
                    SPW(16) = s[16];
                    SPW(17) = s[17];
                    SPW(18) = s[18];
                    if (++s[6] >= 4)
                        s[6] = 0;

                    REC66A4->font_entry = (Ent66A4 *)((char *)font_table + REC66A4->font_idx * 0x18);
                    REC66A4->font_idx = REC66A4->font_idx;
                    REC66A4->f1C = REC66A4->font_entry->fC->w[6];
                    REC66A4->f20 = REC66A4->font_entry->f8;
                    REC66A4->f24 = REC66A4->font_entry->fC->w[5];
                    REC66A4->f38 = REC66A4->font_entry->f10->w[5];
                    REC66A4->f28 = REC66A4->font_entry->fC->w[2];
                    REC66A4->f3C = REC66A4->font_entry->f10->w[2];
                    REC66A4->f2C = REC66A4->font_entry->fC->w[3];
                    REC66A4->f30 = REC66A4->font_entry->fC->w[4];
                    REC66A4->f34 = REC66A4->font_entry->f0;
                    REC66A4->f40 = REC66A4->font_entry->f10->w[3];
                    REC66A4->f44 = REC66A4->font_entry->f10->w[4];
                    REC66A4->f48 = REC66A4->font_entry->f4;

                    {
                        DbgScratchSave *r = REC66A4;
                        SPW(5) = (int)r->font_entry;
                        SPW(6) = r->font_idx;
                        SPW(7) = r->f1C;
                        SPW(9) = r->f24;
                        SPW(10) = r->f28;
                        SPW(8) = r->f20;
                        SPW(11) = r->f2C;
                        SPW(12) = r->f30;
                        SPW(13) = r->f34;
                        SPW(14) = r->f38;
                        SPW(15) = r->f3C;
                        SPW(16) = r->f40;
                        SPW(17) = r->f44;
                        SPW(18) = r->f48;
                        r->w[0] = SPW(0);
                        r->w[1] = SPW(1);
                        r->w[2] = SPW(2);
                        r->w[3] = SPW(3);
                        r->w[4] = SPW(4);
                        r->font_entry = (Ent66A4 *)SPW(5);
                        r->font_idx = SPW(6);
                        r->f20 = SPW(8);
                        r->f24 = SPW(9);
                        r->f28 = SPW(10);
                        r->f2C = SPW(11);
                        r->f30 = SPW(12);
                        r->f34 = SPW(13);
                        r->f38 = SPW(14);
                        r->f3C = SPW(15);
                        r->f40 = SPW(16);
                        r->f44 = SPW(17);
                        r->f48 = SPW(18);
                    }
{
                    int *t = *(int **)(disp_slots + 0x2184);
                    D_800B8008 = (int)(disp_slots + 0x2148);
                    scratch_save_buf = (int)t;
                    SPW(0) = t[0];
                    SPW(1) = t[1];
                    SPW(2) = t[2];
                    SPW(3) = t[3];
                    SPW(4) = t[4];
                    SPW(5) = t[5];
                    SPW(6) = t[6];
                    SPW(7) = t[7];
                    SPW(8) = t[8];
                    SPW(9) = t[9];
                    SPW(10) = t[10];
                    SPW(11) = t[11];
                    SPW(12) = t[12];
                    SPW(13) = t[13];
                    SPW(14) = t[14];
                    SPW(15) = t[15];
                    SPW(16) = t[16];
                    SPW(17) = t[17];
                    SPW(18) = t[18];
                    }
                    break;
                }
                case 5:
                    sys_mode_done = 1;
                    sys_next_mode = 2;
                    break;
                case 6:
                    sys_mode_done = 1;
                    sys_next_mode = 3;
                    break;
                case 7:
                    sys_mode_done = 1;
                    sys_next_mode = 4;
                    break;
                case 10:
                    sys_mode_done = 1;
                    sys_next_mode = 5;
                    break;
                case 8: {
                    u8 *e = (u8 *)(dbg_map_win * 0x6A8 + (int)disp_slots);
                    int f = *(int *)(e + 4);
                    if (f & 2)
                        disp_slot_close((char *)e);
                    else
                        *(int *)(e + 4) = f | 0x200;
                    break;
                }
                case 11:
                    cam_mode = 0;
                    cam_target = 0;
                    return;
                case 1:
                    disp_slot_close((char *)rec);
                    return;
                }
            }
        }
        for (i = 0; i < dbg_menu_count; i++) {
            if (sel > 0 && i == sel)
                font_printf(str_dbg_menu_sel_open);
            font_printf(dbg_menu_labels[dbg_menu_items[i]]);
            if (sel > 0 && i == sel)
                font_printf(str_dbg_menu_sel_close);
        }
    } else if (dbg_win_hover < 0 && (dbg_cursor_buttons & 0x400000)) {
        ((DbgBlock *)b)->win_flags = fl | 0x200;
        ((DbgBlock *)b)->win_x = dbg_cursor_x / 256 - 3;
        ((DbgBlock *)b)->win_y = dbg_cursor_y / 256 - 3;
        disp_slot_set_envs(rec);
    }
}

/* Click handler of the debug info window: toggles the number formats
   (dbg_info_format bits 1-3: hex, KB, raw frames). */
void dbg_info_toggle_format(void) { dbg_info_format ^= 0xE; }

/* The debug info window (slot 4): prints the WORK and draw-end timings and
   then page dbg_info_page (0 statistics, 1 camera readout); a click on it
   flips the page. */
void dbg_info_draw(void)
{
    int *save;
    int *src;
    u8 *base;
    int v2, v3, v7, v8, v13, v18;

    save = (int *)scratch_save_buf;

    save[0] = *(int *)0x1F800000;
    save[1] = *(int *)0x1F800004;
    save[2] = *(int *)0x1F800008;
    save[3] = *(int *)0x1F80000C;
    save[4] = *(int *)0x1F800010;
    save[5] = *(int *)0x1F800014;
    save[6] = *(int *)0x1F800018;
    save[8] = *(int *)0x1F800020;
    save[9] = *(int *)0x1F800024;
    save[10] = *(int *)0x1F800028;
    save[11] = *(int *)0x1F80002C;
    save[12] = *(int *)0x1F800030;
    save[13] = *(int *)0x1F800034;
    save[14] = *(int *)0x1F800038;
    save[15] = *(int *)0x1F80003C;
    save[16] = *(int *)0x1F800040;
    save[17] = *(int *)0x1F800044;
    save[18] = *(int *)0x1F800048;

    base = disp_slots;
    src = *(int **)(base + 0x1ADC);

    *(int *)0x1F800000 = src[0];
    *(int *)0x1F800004 = src[1];
    v2 = src[2];
    *(int *)0x1F800008 = v2;
    v3 = src[3];
    *(int *)0x1F80000C = v3;
    *(int *)0x1F800010 = src[4];
    *(int *)0x1F800014 = src[5];
    *(int *)0x1F800018 = src[6];
    v8 = src[8];
    v7 = src[7];
    *(int *)0x1F800020 = v8;
    *(int *)0x1F800024 = src[9];
    *(int *)0x1F800028 = src[10];
    *(int *)0x1F80002C = src[11];
    *(int *)0x1F800030 = src[12];
    v13 = src[13];
    D_800B8008 = (int)(base + 0x1AA0);
    scratch_save_buf = (int)src;
    *(int *)0x1F80001C = v7;
    *(int *)0x1F800034 = v13;
    *(int *)0x1F800038 = src[14];
    *(int *)0x1F80003C = src[15];
    *(int *)0x1F800040 = src[16];
    *(int *)0x1F800044 = src[17];
    v18 = src[18];
    *(int *)0x1F800000 = v2;
    *(int *)0x1F800004 = v3;
    *(int *)0x1F800048 = v18;

    if (dbg_win_hover == *(int *)(base + 0x1AA0)) {
        if (dbg_win_hit_part == 0) {
            if ((dbg_cursor_buttons & 0x200000) != 0) {
                dbg_info_page = dbg_info_page + 1;
                if (dbg_info_page >= 2) {
                    dbg_info_page = 0;
                }
            }
        }
    }

    font_printf(fmt_dbg_work_time, sys_work_vblanks, sys_work_rcnt);
    font_printf(fmt_dbg_draw_time, sys_draw_vblanks, sys_draw_rcnt);

    if (D_800B81C0 != 0) {
        font_printf(D_80018D70, D_800B81C0);
    }

    switch (dbg_info_page) {
    case 0:
        dbg_info_stats();
        break;
    case 1:
        dbg_info_camera();
        break;
    }
}

/* Debug statistics page: six counters (format chosen by bit 1 of
 * dbg_info_format), two frame counts as m:ss.t, then, while the line limit of the
 * current view allows, memory figures and per-buffer primitive usage. */
void dbg_info_stats(void)
{
    int limit;
    int i;
    int sum;

    if (dbg_info_format & 2) {
        font_printf(fmt_dbg_counter_hex, D_800B82C4);
        font_printf(fmt_dbg_counter_hex, D_800B82D0);
        font_printf(fmt_dbg_counter_hex, D_800B82DC);
        font_printf(fmt_dbg_counter_hex, D_800B82E4);
        font_printf(fmt_dbg_counter_hex, D_800B82F0);
        font_printf(fmt_dbg_counter_hex, D_800B82F4);
    } else {
        font_printf(fmt_dbg_counter_dec, D_800B82C4);
        font_printf(fmt_dbg_counter_dec, D_800B82D0);
        font_printf(fmt_dbg_counter_dec, D_800B82DC);
        font_printf(fmt_dbg_counter_dec, D_800B82E4);
        font_printf(fmt_dbg_counter_dec, D_800B82F0);
        font_printf(fmt_dbg_counter_dec, D_800B82F4);
    }
    font_printf(fmt_dbg_clock, frame_counter / 3600, frame_counter / 60 - frame_counter / 3600 * 60, frame_counter / 6 - frame_counter / 60 * 10);
    font_printf(fmt_dbg_clock, D_800B84E0 / 1800, D_800B84E0 / 30 - D_800B84E0 / 1800 * 60, D_800B84E0 / 3 - D_800B84E0 / 30 * 10);
    limit = *(int *)(D_800B8008 + 0x1C);
    if (*(int *)0x1F800004 >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf(fmt_dbg_mem_kb, (u32)D_800B85A8 >> 10, (((u32)D_800B85A8 & 0x3FF) * 1000) >> 10);
    else
        font_printf(fmt_dbg_mem_raw, D_800B85A8);
    if (*(int *)0x1F800004 >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf(fmt_dbg_heap_kb, (u32)sys_heap_used >> 10, (((u32)sys_heap_used & 0x3FF) * 1000) >> 10);
    else
        font_printf(fmt_dbg_heap_raw, sys_heap_used);
    if (*(int *)0x1F800004 >= limit)
        return;
    for (i = 0, sum = 0; i < 25; i++)
        sum += ((int *)D_800B82C0)[i];
    sum *= 4;
    font_printf(D_80018DC8, sum / 10, sum % 10);
    if (*(int *)0x1F800004 >= limit)
        return;
    font_printf(fmt_dbg_prim_ft3, ((u32)prim_ft3_next[0] - (u32)prim_ft3_buf[disp_buf]) >> 5);
    font_printf(fmt_dbg_prim_ft4, ((u32)prim_ft4_next - (u32)prim_ft4_buf[disp_buf]) / 40);
    font_printf(fmt_dbg_prim_gt3, ((u32)prim_gt3_next - (u32)prim_gt3_buf[disp_buf]) / 40);
    font_printf(fmt_dbg_prim_gt4, ((u32)prim_gt4_next - (u32)prim_gt4_buf[disp_buf]) / 52);
    font_printf(fmt_dbg_prim_f3, ((u32)prim_f3_next - (u32)prim_f3_buf[disp_buf]) / 20);
    font_printf(fmt_dbg_prim_f4, ((u32)prim_f4_next - (u32)prim_f4_buf[disp_buf]) / 24);
    font_printf(D_800B7160, D_800B8624);
}

/* Debug info page 1: the camera (No=Camera, HUD, COCKPIT or object), the
   position of the current D_800BC790 entry, and stage and stick figures. */
void dbg_info_camera(void)
{
    int *s0;
    char *fmt;
    int s1;

    if (cam_mode == 0) {
        int *q = D_800BC790[0];
        s0 = &cam_obj.m.pos.vx;
        s1 = q[6];
    } else {
        int *q = D_800BC790[cam_target];
        s0 = q + 9;
        s1 = q[6];
    }

    switch (cam_mode) {
    case 0:
        font_printf(str_dbg_cam_free);
        break;
    case 1:
        font_printf(str_dbg_cam_hud);
        break;
    case 5:
        font_printf(str_dbg_cam_cockpit);
        break;
    default:
        font_printf(fmt_dbg_cam_obj, cam_target);
        break;
    }

    font_printf(D_800B7178, s1);
    font_printf(fmt_dbg_cam_pos, s0[0] >> 11, s0[1] >> 11, s0[2] >> 11);
    font_printf(D_80018E08, s0[4], s0[5], s0[6]);

    fmt = fmt_dbg_counter_pair;
    font_printf(fmt, D_800B82C4, D_800B82D0);
    font_printf(fmt, D_800B82DC, D_800B82E4);
    font_printf(fmt, D_800B82F0, D_800B82F4);

    if ((unsigned)(sys_mode - 4) < 2) {
        if (*(int *)0x1F800004 < *(int *)(D_800B8008 + 0x1C)) {
            font_printf(D_80018E1C, D_800B8690);

            font_printf(D_80018E28, plr_debug_cell, abs(plr_debug_ground_y / 10) >> 11, D_800B82E8);

            if (dbg_info_format & 8) {
                font_printf(fmt_dbg_timers, replay_capacity, demo_replay_frame,
                              D_800B835C);
            } else {
                font_printf(fmt_dbg_timers, replay_capacity / 30,
                              demo_replay_frame / 30, D_800B835C / 30);
            }

            font_printf(fmt_dbg_axis_pitch, pad_axis_pitch);
            font_printf(fmt_dbg_axis_roll, pad_axis_roll);
            font_printf(fmt_dbg_axis_yaw, pad_axis_yaw[0]);
            font_printf(D_800B71A0, pad_axes[0]);
        }
    }
}

// name?: dbg_frame_hook (empty; called before dbg_menu_update each frame, purpose unknown)
void func_80067D98(void) {
}

// name?: dbg_input_hook (empty; called after the pad is read each frame, purpose unknown)
void func_80067DA0(void) {
}
