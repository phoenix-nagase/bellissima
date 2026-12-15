/* Debriefing (debrief_*); also the ranking screen (rank_*). */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/debrief.h"
#include "dat00/disp.h"
#include "dat00/hud.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/pad.h"
#include "dat00/save.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern POLY_F4 *rank_gauge_polys[];
extern int debrief_rows[];
/* Kills of the four classes the debriefing lists after the aircraft types
   (rows 8 to 11): ground targets, gun emplacements, launchers, non-targets. */
extern int debrief_class_kills[4];
enum { KILLS_GROUND, KILLS_GUN, KILLS_LAUNCHER, KILLS_NONTGT };
extern int debrief_slot_credit[];
extern int debrief_kills[16];
extern int debrief_row_credit[16]; /* seven row credits, then the eight terms of the total, the total last */

/* Only this file reaches these. */
extern POLY_FT4 *rank_grid_quads[];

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
#define PUT_NUM2(base, k) do { int *b = (base); int *q = b + (k); debrief_count_buf[2] = *q / 10 + 0x30; debrief_count_buf[3] = *q % 10 + 0x30; menu_print((char *)out, x + 0x70, y); } while (0)

/* debrief's .sbss, 0x800B7BF8-0x800B7BFD: the text of a count ("x" and
   digits). */
static char debrief_count_buf[5];

/* debrief's uninitialised data: commons, which the linker places. */
POLY_FT4 *debrief_map_quads;
int *debrief_launcher_credit;
int *debrief_gun_credit;
int rank_state;
int *debrief_ground_credit;
int debrief_wingman_down;
unsigned char *debrief_killers;
unsigned char *rank_owned;
int debrief_state;
int *debrief_nontgt_credit;
int debrief_points;
/* ? */ /* debrief_frame steps it from 0xA8 down to 0x18 before the tally; only stepped, never drawn with here. */
int debrief_slide_pos;
// name?: debrief_slide_pos2 (set to 0x38 beside debrief_slide_pos; nothing reads it here)
// name?: (set to 0x38 by rank_init and once more; nothing reads it)
int D_800B7EB4;
int *debrief_damage_cost;
int *debrief_reward;
int *debrief_wingman_pay;
int debrief_tick;
int debrief_map_x;
int debrief_map_y;
int rank_gauge_value;
int debrief_branch_count;
// name?: (cleared once; nothing reads it)
int D_800B8384;
int debrief_type48_count;
int debrief_bonus_ac[2];
int debrief_ace_down;
int *debrief_total;
int debrief_new_ac;
int debrief_zoom;
int rank_cursor;
char *debrief_log;

/* The debriefing and the rank screen. Their strings and data follow
   brief_main.c's, and the jump tables after them are 8-aligned from this file's
   first string, not from brief_main.c's in every release. */

/* Two words before debrief_ace_types that no code reads by this name. */
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *debrief_row_labels[2] __attribute__((section(".data"))) = { (char *)0x60606060, (char *)0x60606060 };
int debrief_ace_types[5] = {
    8,
    0xC,
    0xF,
    0x16,
    0x24,
};
/* The labels of rows 7 to 14 of the debriefing. */
char *debrief_term_labels[8] = {
    "MISSION REWARD",
    "GROUND_TGT",
    "MACHINE GUN",
    "MSSL_LAUNCHER",
    "NON_TGT",
    "WINGMAN'S PAY",
    "DAMAGE",
    "TOTAL CREDIT",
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

/* Allocates the two textured quads of the debriefing map (debrief_map_quads). */
void debrief_init_prims(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)sys_heap_alloc(0x50);
    debrief_map_quads = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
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
   of the terms in debrief_row_credit, then scans the flight log debrief_log (game_state +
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
    intptr_t base;
    SaveSlot *p863;
    char *str;
    u32 *p;
    int sh;
    int k;

    menu_title = 0xE;
    debrief_slide_pos = 0xA8;
    menu_page_new = 0;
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
        debrief_class_kills[i] = 0;

    for (i = 0; i < 0x10; i++)
        hud_msg_queue_id[0].tag = 0;

    v1max = 0;
    a0max = 0;
    v1min = 0xFF;
    a0min = 0xFF;
    limit = 0x60;

    base = (intptr_t)&debrief_row_credit[7];
    debrief_ground_credit = (int *)(base + 4);
    debrief_gun_credit = (int *)(base + 8);
    debrief_launcher_credit = (int *)(base + 0xC);
    debrief_nontgt_credit = (int *)(base + 0x10);
    debrief_wingman_pay = (int *)(base + 0x14);
    debrief_damage_cost = (int *)(base + 0x18);

    str = (char *)game_state;
    p863 = save_slot_rec;
    mask = 0x10000;

    debrief_reward = (int *)base;
    debrief_total = (int *)(base + 0x1C);
    debrief_type48_count = 0;
    debrief_branch_count = 0;
    debrief_ace_down = 0;
    debrief_wingman_down = 0;

    debrief_log = (char *)((GameState *)str)->log;
    debrief_killers = (unsigned char *)(str + 0x864);
    rank_gauge_value = p863->points;
    p = (u32 *)debrief_log;

    do { /* FAKE(block): holds the scan body; the goto below re-enters it, so its references weigh as in a loop (without it w and p swap a1/a2) */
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
            if (t == 0x48 || t == 0x49) debrief_type48_count++;
            if (u == 0x5F) debrief_branch_count++;
            if (u == 0x5B) debrief_ace_down = 1;
            k = *p & mask;
        }
        p++;
    } while (0);
    if (k == 0) goto top; /* FAKE(goto): jumps into the do-while (0) body above, which closes the scan (a real do-while hoists the 95, 91 and 1 compare constants, which retail loads in the body) */

    if (v1max - v1min < 0x20 && a0max - a0min < 0x20) {
        debrief_zoom = 2;
    } else if (v1max - v1min < 0x40 && a0max - a0min < 0x40) {
        debrief_zoom = 1;
    } else {
        debrief_zoom = 0;
    }

    sh = 0x40 >> debrief_zoom;
    debrief_map_x = ((DebriefLogEntry *)debrief_log)->x - sh;
    debrief_map_y = ((DebriefLogEntry *)debrief_log)->z - sh;

    debrief_window_map();
    debrief_rows_init();
    snd_play(0x69, 0x50, 0x50);
}

/* Fills in the 15 entries of the table at win_recs (positions, sizes and, from entry 7 on, a pointer from debrief_term_labels), sets a few fields of later entries and sets win_active to -1 and win_count to 0xF. */
void debrief_rows_init(void)
{
    int i;
    char *p;
    char *r;
    char *q;

    for (i = 0; i < 15; i++) {
        win_recs[i].style = 1;
        *(char *)((intptr_t)win_recs + i * sizeof(Win) + OFFSET_OF(Win, state)) = 0;
        *(char *)((intptr_t)win_recs + i * sizeof(Win) + OFFSET_OF(Win, mode)) = 0;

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
        p = (char *)(i * sizeof(Win) + (intptr_t)win_recs);
        ((Win *)p)->font_on = 0;
        ((Win *)p)->text_mode = -1;
        win_recs[i].text_pos = 0;
        if (i >= 7)
            win_recs[i].text = debrief_term_labels[i - 7];
    }

    r = (char *)win_recs;
    ((Win *)r)[14].mode = 1;
    ((Win *)r)[7].mode = 1;
    q = (char *)win_recs;
    ((Win *)q)[14].from_w = 0xC8;
    ((Win *)q)[14].w = 0xC8;
    ((Win *)q)[14].to_w = 0xC8;
    ((Win *)q)[15].style = 1;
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
    int mode UNSET_INIT(0);
    int i;

    x = 1;
    if ((u8)menu_page_new == x) {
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
            if (debrief_slide_pos >= 0x19) {
                debrief_slide_pos = debrief_slide_pos - 8;
                if (debrief_slide_pos == 0x18) {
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
        if (menu_load_done == 1) {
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
            menu_page_new = 1;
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
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);
    idx = 1;
    px = ((((DebriefLogEntry *)debrief_log)->x - x0) << debrief_zoom) + 0x10;
    py = (((((DebriefLogEntry *)debrief_log)->z - y0) * 2) << debrief_zoom) + 0xB0;
    for (i = 15; i >= 0; i--)
        debrief_kills[i] = 0;
    for (i = 0; i < 16; i++) {
        debrief_slot_credit[i] = 0;
        debrief_row_credit[i] = 0;
    }
    for (i = 3; i >= 0; i--)
        debrief_class_kills[i] = 0;
    debrief_points = 0;
    menu_font_prop = 1;
    if (debrief_wingman_down == 1) {
        i = 4; /* FAKE(var): the constant goes through i; a direct store differs by 2 words */
        menu_font_clut = i;
        if (frame_counter & 8)
            menu_print("WINGMAN IS DOWN !", 0x20, 0x6C);
        menu_font_clut = 0;
    }
    menu_font_prop = 0;
    n = (debrief_tick - 1) * NTSC_PAL(24, 20);
    m = game_state->end_time * 2;
    if (m < n)
        n = m;
    fmt_mission_time(n, buf);
    menu_print((char *)buf, 0x55, 0x9C);
    one = 1; /* FAKE(var): the constant 1 of the record test and the debrief_wingman_down store in one local; written as literals the function is 4 bytes short */
    for (i = 0;; i++) {
        debrief_map_x = ((px - 0x10) >> debrief_zoom) - half + x0;
        debrief_map_y = (((py - 0xB0) / 2) >> debrief_zoom) - half + y0;
        while (((DebriefLogEntry *)debrief_log)[idx].kill == one) {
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
            sx = ((((DebriefLogEntry *)debrief_log)[idx].x - x0) << debrief_zoom) + 0x10;
            sy = (((((DebriefLogEntry *)debrief_log)[idx].z - y0) * 2) << debrief_zoom) + 0xB0;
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
        sx = ((((DebriefLogEntry *)debrief_log)[idx].x - x0) << debrief_zoom) + 0x10;
        sy = (((((DebriefLogEntry *)debrief_log)[idx].z - y0) * 2) << debrief_zoom) + 0xB0;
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
int debrief_log_more(intptr_t a) { int v; a = a * 4 + (intptr_t)debrief_log; v = ((DebriefLogEntry *)a)->last; if (v == 1) { snd_stop(0x69); debrief_list_targets(); return 0; } return 1; }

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
    debrief_reward = &debrief_row_credit[7];
    debrief_ground_credit = &debrief_row_credit[8];
    debrief_gun_credit = &debrief_row_credit[9];
    debrief_launcher_credit = &debrief_row_credit[10];
    debrief_nontgt_credit = &debrief_row_credit[11];
    debrief_wingman_pay = &debrief_row_credit[12];
    debrief_damage_cost = &debrief_row_credit[13];
    debrief_total = &debrief_row_credit[14];
    debrief_type48_count = 0;
    debrief_branch_count = 0;
    debrief_ace_down = 0;
    debrief_wingman_down = 0;
    debrief_log = (char *)game_state->log;
    debrief_killers = game_state->killers;
    rank_gauge_value = save_slot_rec->points;

    p = &debrief_kills[15];
    for (; j >= 0; j--)
        *p-- = 0;

    for (j = 0; j < 16; j++) {
        debrief_slot_credit[j] = 0;
        debrief_row_credit[j] = 0;
    }

    j = 3;
    q = &debrief_class_kills[KILLS_NONTGT];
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
                    stop = ((DebriefLogEntry *)debrief_log)[i].last;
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
            debrief_class_kills[KILLS_GUN]++;
            *debrief_gun_credit += a0;
        } else if (c < 0x41) {
            debrief_class_kills[KILLS_LAUNCHER]++;
            *debrief_launcher_credit += a0;
        } else if (c < 0x47) {
            debrief_class_kills[KILLS_GROUND]++;
            *debrief_ground_credit += a0;
        } else if (c == 0x47) {
            debrief_class_kills[KILLS_NONTGT]++;
            *debrief_nontgt_credit += a0;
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
    LINE_F2 *p;
    int i;

    if ((unsigned)(x - 0x10) >= 0x81)
        return;
    if ((unsigned)(y - 0xB0) >= 0x101)
        return;

    i = 0;
    while (i < 2) {
        p = menu_line_prims[disp_buf] + menu_line_count;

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
        addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], p);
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
    intptr_t bp;

    cnt = 0;
    idx = 0;
    base_x = menu_boxes->x - 0x28;
    base_y = menu_boxes->y - 0x50;

    for (;;) {
        while (bp = (intptr_t)debrief_log, t = *(unsigned *)(idx * 4 + bp) >> 17 & 1, t == 1) {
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
            tile->code &= 0xFD;

            c = debrief_killers[cnt];
            if ((unsigned)(op - 0x47) < 3)
                c = 1;

            if (c == 0 || c == 0x7F) {
                tile->r0 = 0xFF;
                tile->g0 = 0;
                tile->b0 = 0;
            } else if (c == 0x80) {
                tile->r0 = 0;
                tile->g0 = 0;
                tile->b0 = 0xFF;
            } else {
                tile->r0 = 0xFF;
                tile->g0 = 0xFF;
                tile->b0 = 0;
            }

            addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], tile);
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
        p->r0 = 0;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y1;
        addPrim((P_TAG *)((DispSlot *)disp_cur_slot)->ot[disp_buf], p);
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
                win_recs[i].text = menu_target_names[idx - 0x4B];
            else
                win_recs[i].text = menu_obj_names[idx];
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
            if (debrief_class_kills[i - 8] > 0 || mode == 0) {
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
            menu_print("PRESS ANY BUTTON", 0xC8, 0x188);
    } else if (mode == 1) {
        menu_print("NOW LOADING", 0xE0, 0x188);
    } else if (mode == 2) {
        if (frame_counter & 0x20)
            menu_print("PRESS ANY BUTTON", 0xC8, 0x188);
    }
}

/* Draws a two-digit count after an 'x' at (x + 0x70, y): from debrief_kills[idx]
   for type < 7, else from debrief_class_kills[type - 8] (types 8..11), first setting
   that entry's shown flag. Declared int: it returns nothing. */
int debrief_draw_count(int type, int idx, int x, int y)
{
    char *out;

    debrief_count_buf[0] = 0x78;
    debrief_count_buf[1] = 0x20;
    out = debrief_count_buf;
    debrief_count_buf[2] = 0x30;
    debrief_count_buf[3] = 0x30;
    debrief_count_buf[4] = 0;
    if (type < 7) {
        PUT_NUM2(debrief_kills, idx);
    } else {
        int i = type - 8;

        if ((unsigned)i >= 4)
            RETURN_UNSET;
        if (win_recs[i + 8].state == 0) {
            win_recs[i + 8].state = 1;
            win_recs[i + 8].text_mode = 1;
        }
        PUT_NUM2(debrief_class_kills, i);
    }
    FELL_OFF(0);
}

/* Draws the label for entry i at (x + 0x78, y). Returns nothing but is not
   void: with void a delay slot before the exit is filled. */
int debrief_draw_amount(int i, int x, int y) {
    char buf[8];

    if (i < 7) {
        if (debrief_rows[i] >= 0) {
            fmt_int_right(debrief_slot_credit[debrief_rows[i]], buf, 8);
            menu_font_prop = 0;
            menu_print((char *)buf, x + 0x78, y);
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
        menu_print((char *)buf, x + 0x78, y);
    }
    FELL_OFF(0);
}

#ifdef REGION_JAPAN
/* Japan links fmt_int_right here, not in win_anim.c: the same C as there. */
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
        ((unsigned char *)msel_mission_rewards)[game_state->mission] * 1000;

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

/* Points for a logged kill word: the type's points from debrief_type_points, times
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
    r = debrief_type_points[v];
    if (mode == 1) {
        r = r * 3 / 2;
    } else if (mode == 2) {
        r = r * 2;
    } else if (mode == 3) {
        r = r * 5 / 2;
    }
    return r + extra;
}

/* Adds the kill points and the mission's points (debrief_mission_points) to word 3 of the
   campaign record save_slot_rec, the points that set the rank. */
void debrief_add_points(void) { SaveSlot *p = save_slot_rec; p->points += debrief_points; p->points += debrief_mission_points[game_state->mission]; }

/* Sets msel_branch when the mission's branch condition is met (missions 2,
   5, 8, 21 and 23: a count of kills or of logged events equal to the wanted
   number). */
void debrief_check_branch(void) {
    int want;
    int mode = game_state->mission;

    msel_branch = 0;
    switch (mode) {
    case 5:
        debrief_branch_count = debrief_kills[0];
        want = 1;
        break;
    case 2:
    case 8:
        want = 2;
        break;
    case 21:
        debrief_branch_count = debrief_type48_count;
        want = 0;
        break;
    case 23:
        debrief_branch_count = debrief_kills[4];
        want = 2;
        break;
    default:
        return;
    }
    if (debrief_branch_count == want) {
        msel_branch = 1;
    }
}

/* Over the twelve slots of debrief_kills with types 0x4B-0x5C: sums the counts
   (type 0x5B excepted) and sets debrief_bonus_ac[0] from debrief_bonus_ac_tbl when the sum
   matches debrief_bonus_kill_counts; a type 0x5B slot with count 1 sets debrief_bonus_ac[1] from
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
    debrief_bonus_ac[1] = -1;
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
        debrief_bonus_ac[1] = debrief_ace_ac_tbl[idx];
}

/* Commits the mission result: to the campaign record unless bit 0x400 of word
   0x4C of game_state is set, then to the records. */
void debrief_commit(void) { if (!(game_state->flags & 0x400)) debrief_commit_campaign(); debrief_commit_records(); }

/* Writes the mission result into the campaign record save_slot_rec: the mission,
   msel_branch, kill counts, credits (capped at 9999990), the mission time,
   the aircraft made available or given (debrief_new_ac, debrief_bonus_ac,
   debrief_bonus_ac[1]) and the next stage (at most 0x14). */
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
    save_slot_rec->f72[c] = debrief_class_kills[KILLS_GUN];
    save_slot_rec->f88[c] = debrief_class_kills[KILLS_LAUNCHER];
    save_slot_rec->f9E[c] = debrief_class_kills[KILLS_GROUND];
    save_slot_rec->money = save_slot_rec->money + debrief_row_credit[14];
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
    k = debrief_bonus_ac[1];
    if (k >= 0)
        save_slot_rec->bonus_ac[k] = 1;
    save_slot_rec->stage = save_slot_rec->stage + 1;
    if (save_slot_rec->stage == 0x15)
        save_slot_rec->stage = 0x14;
    game_state->stage = save_slot_rec->stage;
}

/* Updates the records at save_sys_rec: the mission's cleared flag and best time,
   total time and kills (in a free mission, the 0x400 mode, too) and, outside
   the 0x400 mode, the highest rank, the aircraft owned and bit 3 of byte
   0x201 (unlocks 8, MODEL DISPLAY) once all 16 are owned. */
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

    /* PERFRAME(timer): the best time and the play time are end_time * 2. */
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
    p = debrief_class_kills;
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
    /* PERFRAME(timer): the play time adds end_time * 2. */
    n = game_state->end_time * 2;
    if (!(game_state->flags & 0x400)) save_slot_rec->play_time += n;
    save_sys_rec->play_time += n;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void rank_init_prims(void) {
    rank_gauge_init();
}

/* Rank screen setup: resets rank_state and the loaded-aircraft id, then sets
   up the rows and the window. */
void rank_init(void) { menu_title = 0xC; debrief_slide_pos = 0x18; D_800B7EB4 = 0x38; menu_page_new = 0; rank_state = 0; win_count = 0; menu_ac_loaded = -1; rank_rows_init(); rank_window_init(); }

/* Initialises the 16 entries of the list at win_recs: copies each entry's start
 * rectangle to its second set, places the rows' vertical positions (or marks the ones
 * to drop), and fills in the last entry. */
void rank_rows_init(void)
{
    int i, v, n, c;

    intptr_t off;
    int *q;
    Win *p;

    i = 0;
    c = 3;
    off = 0;
    q = (int *)shop_offered;
    n = 0x1E;
    for (; i < 0xF; off += sizeof(Win), i++, q++) {
        {
            Win *p0 = (Win *)(off + (intptr_t)win_recs);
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
        } else if (i < 7 && (p = (Win *)(off + (intptr_t)win_recs))->text_mode == -1) {
            v = (unsigned short)p->w;
            p->state = c;
            p->to_x = -v - 0x12;
        } else if (i >= 11 || ((unsigned)(i - 8) < 4 && *q == 0)) {
            Win *p3 = (Win *)(off + (intptr_t)win_recs);
            v = (unsigned short)p3->w;
            p3->state = c;
            p3->to_x = -v - 0x12;
        } else {
            ((Win *)(off + (intptr_t)win_recs))->to_y = n;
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
    win_recs[15].text = rank_names[v];
}

/* A bonus aircraft's name. With no bonus aircraft the index is -1, and the
   console reads the word before bonus_ac_name_tbl: the last of rank_name_tbl
   (21 words, just before it in every region). A host reads the same word
   without reading outside the table. */
#ifdef PSX_BUILD
#define BONUS_AC_NAME(k) ((char **)menu_bonus_ac_names)[k]
#else
#define BONUS_AC_NAME(k) ((k) >= 0 ? ((char **)menu_bonus_ac_names)[k] \
    : rank_names[20])
#endif

/* Initialises entries 0-15 of the win_recs table: the first 14 get their
   rectangle copied to the second set, the last two are filled with constants. */
void rank_rows_leave(void)
{
    int i;
    Win *e;
    char *x;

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
    x = BONUS_AC_NAME(debrief_bonus_ac[0]);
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
    q->sx = q->x;
    q->sy = q->y;
    q->sw = q->w;
    q->sh = q->h;
}

/* Sets up the two 0x24-byte records at menu_boxes (type 7, state 3, the
   halfwords at 8..0xE copied from the first record) and their positions. */
void rank_windows_new_ac(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        menu_boxes[i].flags = 7;
        menu_boxes[i].state = 3;
        menu_boxes[i].kind = 1;
        menu_boxes[i].timer = 0;
        menu_boxes[i].sx = menu_boxes->x;
        menu_boxes[i].sy = menu_boxes->y;
        menu_boxes[i].sw = menu_boxes->w;
        menu_boxes[i].sh = menu_boxes->h;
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
    int s1 UNSET_INIT(0);
    int s0;
    int id;
    int n;
    int i;
    TILE *t;

    found = 0;
    if (menu_page_new == 1)
        rank_init();
    if (rank_state == 0) {
        win_count = 0x10;
        id = rank_gauge_draw(save_slot_rec->points);
        menu_draw_frame(0, 0x140, 0xB4, 0x78);
        if (menu_boxes->state == 0) {
            n = rank_from_points(id);
            rank_draw_badge(0xF4, 0xF0, n, 0x640);
            win_recs[15].text = rank_names[n];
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
        } else if (debrief_bonus_ac[1] < 0) {
            rank_state = 6;
        } else {
            rank_state = 3;
        }
    }
    if (rank_state == 2 || rank_state == 3) {
        if (rank_state == 2) {
            s1 = debrief_bonus_ac[0];
            win_recs[14].text = BONUS_AC_NAME(s1);
        }
        if (rank_state == 3) {
            s1 = debrief_bonus_ac[1];
            menu_title = 0xD;
            if (s1 < 0)
                rank_state = 4;
            win_recs[14].text = BONUS_AC_NAME(s1);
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
            menu_print("New Aircraft Available!", 0x90, 0x50);
            menu_print(menu_obj_names[(unsigned char)menu_ac_types[debrief_new_ac]], 0xA0, 0x68);
            menu_font_clut = 0;
        }
        rank_gauge_draw(save_slot_rec->points);
        menu_draw_frame(0, 0x140, 0xB4, 0x78);
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->x0 = (unsigned char)frame_counter + 0x60;
        t->y0 = 0x64;
        t->w = 2;
        t->h = 2;
        t->r0 = 0xC4;
        t->g0 = 0xC4;
        t->b0 = 0xFF;
        t->code &= ~2;
        addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x7FF, t);
        menu_tile_count++;
    }
    if (rank_state == 4) {
        if (debrief_bonus_ac[0] < 0 && debrief_bonus_ac[1] < 0) {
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
        menu_print("PRESS ANY BUTTON", 0xC8, 0x188);
    if (rank_state == s0)
        menu_draw_bg(0);
    else
        menu_draw_bg(8);
    if (rank_state == 6) {
        menu_page_step = 1;
        win_count = 0;
        menu_page_new = 1;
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
            setTagLen(p, 9);
            p->tpage = 9;
            *(u_long *)&p->r0 = 0x2C808080;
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
   record when rec_kind is 1 on menu screen 3, else of the campaign record)
   and puts the cursor on the new aircraft, else on the first owned one. */
void rank_grid_init(void) {
    int i;
    unsigned char *p;
    win_count = 1;
    if (menu_page == 3 && rec_kind == 1) {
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
        char **q = (char **)(rank_cursor * sizeof(char *) + (intptr_t)menu_bonus_ac_names);
        Win *e = win_recs;
        char *w = *q;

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
    intptr_t off;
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
            MenuBox *r = (MenuBox *)(off + (intptr_t)menu_boxes);
            r->state = type;
            r->flags = type;
        }
        ((MenuBox *)(off + (intptr_t)menu_boxes))->kind = 0;
        ((MenuBox *)(off + (intptr_t)menu_boxes))->timer = 0;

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
        MenuBox *s = (MenuBox *)(off + (intptr_t)menu_boxes);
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
            win_recs[0].text = ((char **)menu_bonus_ac_names)[rank_cursor];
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
                    *(u_long *)&p->r0 = 0x2C808080;
                } else {
                    *(u_long *)&p->r0 = 0x2C303030;
                }
                addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);

                p = rank_grid_quads[disp_buf] + (i + 16);
                if (i == rank_cursor) {
                    *(u_long *)&p->r0 = 0x2C808080;
                } else {
                    *(u_long *)&p->r0 = 0x2C303030;
                }
                addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);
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
    CAM_LOOK_AT1(&u);
    cam_set_eye((int *)&u, &u.eye.vx);
    SetTransMatrix((MATRIX *)&u);
    r[1] = mat_sin(0x400 - ((menu_tick << 4) & 0xFFF)) >> 6;
    r[2] = 0;
    r[0] = 0;
    RotMatrix((SVECTOR *)r, (MATRIX *)m);
    SetRotMatrix((MATRIX *)&u);
    SetMulRotMatrix((MATRIX *)m);
    SetGeomOffset(x, y);
    SetGeomScreen(0x180);
    mmdl_render_ft((unsigned char *)mmdl_bonus_ac_models[idx]);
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
    short rot[4];

    s2 = debrief_new_ac;
    if (menu_ac_loaded != s2) {
        hgr_load_aircraft(s2, s2);
        menu_ac_loaded = s2;
    }

    p = &cam_view.eye.vx;
    q = p - 8;

    p[0] = 0;
    cam_view.eye.vy = -0xBB8;
    cam_view.eye.vz = 0x1B58;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;

    CAM_LOOK_AT1(q);
    cam_set_eye(q, p);
    SetTransMatrix((MATRIX *)q);

    rot[1] = (menu_tick << 3) & 0xFFF;
    rot[2] = 0;
    rot[0] = 0;
    RotMatrix((SVECTOR *)rot, (MATRIX *)&m);

    SetRotMatrix((MATRIX *)q);
    SetMulRotMatrix((MATRIX *)&m);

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
    CAM_LOOK_AT1(&u);
    cam_set_eye((int *)&u, &u.eye.vx);
    SetTransMatrix((MATRIX *)&u);
    r[1] = mat_sin(0x400 - ((frame_counter << 4) & 0xFFF)) >> 5;
    r[2] = 0;
    r[0] = 0;
    RotMatrix((SVECTOR *)r, (MATRIX *)m);
    SetRotMatrix((MATRIX *)&u);
    SetMulRotMatrix((MATRIX *)m);
    SetGeomOffset(x, y);
    SetGeomScreen(0x180);
    mmdl_render_f((unsigned char *)mmdl_badge_models[idx]);
    if (idx == 0x14)
        mmdl_render_f((unsigned char *)mmdl_badge_models[21]);
    SetGeomOffset(0xA0, 0xF0);
}

/* Sets up the four flat quads of each buffer of the rank gauge. */
void rank_gauge_init(void) {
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

/* The threshold below rank k. For rank 0 the console reads the word before
   rank_thresholds, the last four bytes of debrief_ace_ac_tbl (0x000F0F0E), so
   the gauge's divisor is negative and its bar stays at the start. A host reads
   the same bytes without reading outside the array. */
#ifdef PSX_BUILD
#define RANK_THRESHOLD_BELOW(k) rank_thresholds[(k) - 1]
#else
#define RANK_THRESHOLD_BELOW(k) ((k) != 0 ? rank_thresholds[(k) - 1] \
    : (int)(debrief_ace_ac_tbl[16] | debrief_ace_ac_tbl[17] << 8 \
            | debrief_ace_ac_tbl[18] << 16 | (unsigned)debrief_ace_ac_tbl[19] << 24))
#endif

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
    p->r0 = 0; p->g0 = 0; p->b0 = 0x60;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);

    p = rank_gauge_polys[disp_buf] + 1;
    ya = 400;
    if (h < 4)
        h = 4;
    setXY4(p, 0, ya, h, ya, 0, ya - 4, h - 4, ya - 4);
    p->r0 = 0; p->g0 = 0; p->b0 = 0xA0;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);

    k = rank_from_points(v);
    if (k != 0)
        v -= rank_thresholds[k - 1];
    h = v * 172 / (rank_thresholds[k] - RANK_THRESHOLD_BELOW(k)) + 8;

    y = 360;
    p = rank_gauge_polys[disp_buf] + 2;
    setXY4(p, 0, y, h, y, 0, y + 8, h, y + 8);
    p->r0 = 0; p->g0 = 0x40; p->b0 = 0;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);

    p = rank_gauge_polys[disp_buf] + 3;
    yb = 360;
    if (h < 4)
        h = 4;
    setXY4(p, 0, yb, h, yb, 0, yb - 4, h - 4, yb - 4);
    p->r0 = 0; p->g0 = 0x80; p->b0 = 0;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, p);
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
