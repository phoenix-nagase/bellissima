#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/cam.h"
#include "dat00/dbg.h"
#include "dat00/demo.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Click handler of the debug info window: toggles the number formats
   (dbg_info_format bits 1-3: hex, KB, raw frames). */
void dbg_info_toggle_format(void) { dbg_info_format ^= 0xE; }

/* The debug info window (slot 4): prints the WORK and draw-end timings and
   then page dbg_info_page (0 statistics, 1 camera readout); a click on it
   flips the page. */
void dbg_info_draw(void)
{
    FontState *save;
    FontState *src;
    DispSlot *base;
    int v2, v3, v7, v8, v13, v18;

    save = (FontState *)scratch_save_buf;

    save->x = FONT_VAL(x);
    save->y = FONT_VAL(y);
    save->home_x = FONT_VAL(home_x);
    save->home_y = FONT_VAL(home_y);
    save->color = FONT_VAL(color);
    save->src = FONT_VAL(src);
    save->font_no = FONT_VAL(font_no);
    save->cell_h = FONT_VAL(cell_h);
    save->glyph_set = FONT_VAL(glyph_set);
    save->row_w = FONT_VAL(row_w);
    save->u = FONT_VAL(u);
    save->v = FONT_VAL(v);
    save->cell_w = FONT_VAL(cell_w);
    save->alt_glyph_set = FONT_VAL(alt_glyph_set);
    save->alt_row_w = FONT_VAL(alt_row_w);
    save->alt_u = FONT_VAL(alt_u);
    save->alt_v = FONT_VAL(alt_v);
    save->wide_w = FONT_VAL(wide_w);

    base = disp_slots;
    src = (FontState *)base[4].rec;

    FONT_CUR->x = src->x;
    FONT_CUR->y = src->y;
    v2 = src->home_x;
    FONT_CUR->home_x = v2;
    v3 = src->home_y;
    FONT_CUR->home_y = v3;
    FONT_CUR->color = src->color;
    FONT_CUR->src = src->src;
    FONT_CUR->font_no = src->font_no;
    v8 = src->cell_h;
    v7 = src->clut;
    FONT_VAL(cell_h) = v8;
    FONT_VAL(glyph_set) = src->glyph_set;
    FONT_VAL(row_w) = src->row_w;
    FONT_VAL(u) = src->u;
    FONT_VAL(v) = src->v;
    v13 = src->cell_w;
    disp_cur_slot = (char *)&base[4];
    scratch_save_buf = (char *)src;
    FONT_CUR->clut = v7;
    FONT_CUR->cell_w = v13;
    FONT_CUR->alt_glyph_set = src->alt_glyph_set;
    FONT_CUR->alt_row_w = src->alt_row_w;
    FONT_CUR->alt_u = src->alt_u;
    FONT_CUR->alt_v = src->alt_v;
    v18 = src->wide_w;
    FONT_CUR->x = v2;
    FONT_CUR->y = v3;
    FONT_VAL(wide_w) = v18;

    if (dbg_win_hover == base[4].id) {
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
    limit = ((DispSlot *)disp_cur_slot)->h;
    if (FONT_CUR->y >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf("%4d.%03dKB Pbuf\n", (u32)sys_prim_ofs >> 10, (((u32)sys_prim_ofs & 0x3FF) * 1000) >> 10);
    else
        font_printf("%9Xh Pbuf\n", sys_prim_ofs);
    if (FONT_CUR->y >= limit)
        return;
    if (dbg_info_format & 4)
        font_printf("%4d.%03dKB YM\n", (u32)sys_heap_used >> 10, (((u32)sys_heap_used & 0x3FF) * 1000) >> 10);
    else
        font_printf("%9Xh YM\n", sys_heap_used);
    if (FONT_CUR->y >= limit)
        return;
    for (i = 0, sum = 0; i < 25; i++)
        sum += sys_fps_samples[i];
    sum *= 4;
    font_printf("%2d.%d Frame/sec\n", sum / 10, sum % 10);
    if (FONT_CUR->y >= limit)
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
        if (FONT_CUR->y < ((DispSlot *)disp_cur_slot)->h) {
            font_printf("STAGE%d\n", flt_mission);

            font_printf("ALT(%d)=%d %2d\n", plr_debug_cell, abs(plr_debug_ground_y / 10) >> 11, plr_debug_ground_hits);

            if (dbg_info_format & 8) {
                font_printf("%C6REPLAY%C7(%d)\n%d(%d)\n", replay_capacity, demo_replay_frame,
                              replay_frames);
            } else {
                font_printf("%C6REPLAY%C7(%d)\n%d(%d)\n", replay_capacity / 30,
                              demo_replay_frame / 30, replay_frames / 30);
            }

            font_printf("PIT %d\n", pad_axes[1]);
            font_printf("ROL %d\n", pad_axes[2]);
            font_printf("YAW %d\n", pad_axes[3]);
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
