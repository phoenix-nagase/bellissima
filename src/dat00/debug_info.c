#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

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

    save[0] = *(int *)SCRATCHPAD(0);
    save[1] = *(int *)SCRATCHPAD(0x4);
    save[2] = *(int *)SCRATCHPAD(0x8);
    save[3] = *(int *)SCRATCHPAD(0xC);
    save[4] = *(int *)SCRATCHPAD(0x10);
    save[5] = *(int *)SCRATCHPAD(0x14);
    save[6] = *(int *)SCRATCHPAD(0x18);
    save[8] = *(int *)SCRATCHPAD(0x20);
    save[9] = *(int *)SCRATCHPAD(0x24);
    save[10] = *(int *)SCRATCHPAD(0x28);
    save[11] = *(int *)SCRATCHPAD(0x2C);
    save[12] = *(int *)SCRATCHPAD(0x30);
    save[13] = *(int *)SCRATCHPAD(0x34);
    save[14] = *(int *)SCRATCHPAD(0x38);
    save[15] = *(int *)SCRATCHPAD(0x3C);
    save[16] = *(int *)SCRATCHPAD(0x40);
    save[17] = *(int *)SCRATCHPAD(0x44);
    save[18] = *(int *)SCRATCHPAD(0x48);

    base = (u8 *)disp_slots;
    src = *(int **)(base + 0x1ADC);

    *(int *)SCRATCHPAD(0) = src[0];
    *(int *)SCRATCHPAD(0x4) = src[1];
    v2 = src[2];
    *(int *)SCRATCHPAD(0x8) = v2;
    v3 = src[3];
    *(int *)SCRATCHPAD(0xC) = v3;
    *(int *)SCRATCHPAD(0x10) = src[4];
    *(int *)SCRATCHPAD(0x14) = src[5];
    *(int *)SCRATCHPAD(0x18) = src[6];
    v8 = src[8];
    v7 = src[7];
    *(int *)SCRATCHPAD(0x20) = v8;
    *(int *)SCRATCHPAD(0x24) = src[9];
    *(int *)SCRATCHPAD(0x28) = src[10];
    *(int *)SCRATCHPAD(0x2C) = src[11];
    *(int *)SCRATCHPAD(0x30) = src[12];
    v13 = src[13];
    disp_cur_slot = (char *)(base + 0x1AA0);
    scratch_save_buf = (char *)src;
    *(int *)SCRATCHPAD(0x1C) = v7;
    *(int *)SCRATCHPAD(0x34) = v13;
    *(int *)SCRATCHPAD(0x38) = src[14];
    *(int *)SCRATCHPAD(0x3C) = src[15];
    *(int *)SCRATCHPAD(0x40) = src[16];
    *(int *)SCRATCHPAD(0x44) = src[17];
    v18 = src[18];
    *(int *)SCRATCHPAD(0) = v2;
    *(int *)SCRATCHPAD(0x4) = v3;
    *(int *)SCRATCHPAD(0x48) = v18;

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

    font_printf("WORK=%d-%03d\n", sys_work_vblanks, sys_work_rcnt);
    font_printf("     %d-%03d\n", sys_draw_vblanks, sys_draw_rcnt);

    if (dbg_error != 0) {
        font_printf("%C2%10X%C7\n", dbg_error);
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
        font_printf("%10X\n", dbg_count_0);
        font_printf("%10X\n", dbg_count_1);
        font_printf("%10X\n", dbg_count_2);
        font_printf("%10X\n", dbg_count_3);
        font_printf("%10X\n", dbg_count_4);
        font_printf("%10X\n", dbg_count_5);
    } else {
        font_printf("%10d\n", dbg_count_0);
        font_printf("%10d\n", dbg_count_1);
        font_printf("%10d\n", dbg_count_2);
        font_printf("%10d\n", dbg_count_3);
        font_printf("%10d\n", dbg_count_4);
        font_printf("%10d\n", dbg_count_5);
    }
    font_printf("%5d.%02d.%01d\n", frame_counter / 3600, frame_counter / 60 - frame_counter / 3600 * 60, frame_counter / 6 - frame_counter / 60 * 10);
    font_printf("%5d.%02d.%01d\n", sys_frame_count / 1800, sys_frame_count / 30 - sys_frame_count / 1800 * 60, sys_frame_count / 3 - sys_frame_count / 30 * 10);
    limit = *(int *)(disp_cur_slot + 0x1C);
    if (*(int *)SCRATCHPAD(0x4) >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf("%4d.%03dKB Pbuf\n", (u32)sys_prim_ofs >> 10, (((u32)sys_prim_ofs & 0x3FF) * 1000) >> 10);
    else
        font_printf("%9Xh Pbuf\n", sys_prim_ofs);
    if (*(int *)SCRATCHPAD(0x4) >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf("%4d.%03dKB YM\n", (u32)sys_heap_used >> 10, (((u32)sys_heap_used & 0x3FF) * 1000) >> 10);
    else
        font_printf("%9Xh YM\n", sys_heap_used);
    if (*(int *)SCRATCHPAD(0x4) >= limit)
        return;
    for (i = 0, sum = 0; i < 25; i++)
        sum += ((int *)sys_fps_samples)[i];
    sum *= 4;
    font_printf("%2d.%d Frame/sec\n", sum / 10, sum % 10);
    if (*(int *)SCRATCHPAD(0x4) >= limit)
        return;
    font_printf("FT3%5d\n", ((uintptr_t)prim_ft3_next[0] - (uintptr_t)prim_ft3_buf[disp_buf]) >> 5);
    font_printf("FT4%5d\n", ((uintptr_t)prim_ft4_next - (uintptr_t)prim_ft4_buf[disp_buf]) / 40);
    font_printf("GT3%5d\n", ((uintptr_t)prim_gt3_next - (uintptr_t)prim_gt3_buf[disp_buf]) / 40);
    font_printf("GT4%5d\n", ((uintptr_t)prim_gt4_next - (uintptr_t)prim_gt4_buf[disp_buf]) / 52);
    font_printf("F3%5d\n", ((uintptr_t)prim_f3_next - (uintptr_t)prim_f3_buf[disp_buf]) / 20);
    font_printf("F4%5d\n", ((uintptr_t)prim_f4_next - (uintptr_t)prim_f4_buf[disp_buf]) / 24);
    font_printf("SP%5d\n", dbg_sp_count);
}

/* Debug info page 1: the camera (No=Camera, HUD, COCKPIT or object), the
   position of the current obj_table entry, and stage and stick figures. */
void dbg_info_camera(void)
{
    int *s0;
    char *fmt;
    int s1;

    if (cam_mode == 0) {
        int *q = (int *)obj_table[0];
        s0 = &cam_obj.m.pos.vx;
        s1 = q[6];
    } else {
        int *q = (int *)obj_table[cam_target];
        s0 = q + 9;
        s1 = q[6];
    }

    switch (cam_mode) {
    case 0:
        font_printf("No=Camera");
        break;
    case 1:
        font_printf("No=HUD");
        break;
    case 5:
        font_printf("No=COCKPIT");
        break;
    default:
        font_printf("No=%d", cam_target);
        break;
    }

    font_printf("(%d)\n", s1);
    font_printf("PX=%d\nPY=%d\nPZ=%d\n", s0[0] >> 11, s0[1] >> 11, s0[2] >> 11);
    font_printf("AX=%d\nAY=%d\nAZ=%d\n", s0[4], s0[5], s0[6]);

    fmt = "%d %d\n";
    font_printf(fmt, dbg_count_0, dbg_count_1);
    font_printf(fmt, dbg_count_2, dbg_count_3);
    font_printf(fmt, dbg_count_4, dbg_count_5);

    if ((unsigned)(sys_mode - 4) < 2) {
        if (*(int *)SCRATCHPAD(0x4) < *(int *)(disp_cur_slot + 0x1C)) {
            font_printf("STAGE%d\n", flt_mission);

            font_printf("ALT(%d)=%d %2d\n", plr_debug_cell, abs(plr_debug_ground_y / 10) >> 11, plr_debug_ground_hits);

            if (dbg_info_format & 8) {
                font_printf("%C6REPLAY%C7(%d)\n%d(%d)\n", replay_capacity, demo_replay_frame,
                              replay_frames);
            } else {
                font_printf("%C6REPLAY%C7(%d)\n%d(%d)\n", replay_capacity / 30,
                              demo_replay_frame / 30, replay_frames / 30);
            }

            font_printf("PIT %d\n", pad_axis_pitch);
            font_printf("ROL %d\n", pad_axis_roll);
            font_printf("YAW %d\n", pad_axis_yaw[0]);
            font_printf("THR %d\n", pad_axes[0]);
        }
    }
}

// name?: dbg_frame_hook (empty; called before dbg_menu_update each frame, purpose unknown)
void func_80067D98(void) {
}

// name?: dbg_input_hook (empty; called after the pad is read each frame, purpose unknown)
void func_80067DA0(void) {
}

/* The game state record. Its word follows this unit's literals in .sdata,
   before cd_loader's; no unit reaches it through $gp, so where it was
   defined is known only from that position. */
GameState *game_state = (GameState *)FIXED_RAM(0x80010000);
