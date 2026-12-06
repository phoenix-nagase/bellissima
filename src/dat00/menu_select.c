#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern POLY_FT4 *rec_sorties_icons[];
extern POLY_F4 *rec_sorties_bars[];
extern RecSortie rec_sorties_list[];
extern int rec_log_values[12];
extern int D_800BF644[];
/* ALIAS: menu_cam.c[0].from, c[1].from and c[1].to under their own symbols,
   for shop_open, which addresses them apart from the rest of menu_cam */
extern V16 menu_cam_eye_from;
extern V16 menu_cam_at_from;
extern V16 menu_cam_at_to;
extern V16 menu_cam_eye_from;
extern V16 menu_cam_at_from;

/* ALIAS: the address of rec_log_values[13], the second word past its end (the second
   entry of snd_voices), for rec_log_layout's clearing loop */
extern int rec_log_values_13[];

/* Declared per unit: other units reach msel_choice_missions as a scalar with $gp; this
   one indexes it with lui and reads element 0 with $gp. */
/* ALIAS: the common msel_choice_missions, read through $gp as a scalar */
unsigned char b83e8 __asm__("msel_choice_missions");
/* ALIAS: msel_choice_missions indexed; as msel_choice_missions+0 maspsx does not take an indexed
   access of this file's small common for a $gp one and put a nop before it */
extern unsigned char msel_choice_missions[] __asm__("msel_choice_missions+0");

/* FAKE(block): state change for save_menu_run.  The do-while(0) doubles the weight of
 * arg's references, which orders the saved registers as in the original. */
#define NEXT_STATE(n) do { win_count = 0; save_menu_state = (n); arg = 0; } while (0)
#define OT(i) (((DispSlot *)disp_cur_slot)->ot[disp_buf] + (i))

/* menu_select's .data, 0x800AEFC4-0x800AF0A8 in USA. */
#if defined(REGION_FRA)
char *msel_captions[6] = {
    "Acheter avion",
    "Vendre avion",
    "Consulter donn\351es de campagne",
    "Consulter donn\351es personnelles",
    "Enregistrer donn\351es dans la carte m\351moire",
    "Retour au menu",
};
#elif defined(REGION_GER)
char *msel_captions[6] = {
    "Flugzeug kaufen",
    "Flugzeug verkaufen",
    "Einsatzdaten anzeigen",
    "Pers\366nliche Daten anzeigen",
    "Daten auf Memory Card speichern",
    "Zur\374ck zu Titelbildschirm",
};
#elif defined(REGION_JAPAN)
char *msel_captions[6] = {
    "\213@\221\314\202\360\215w\223\374\202\267\202\351",
    "\213@\221\314\202\360\224\204\213p\202\267\202\351",
    "\203L\203\203\203\223\203y\201[\203\223\203f\201[\203^\202\360\214\251\202\351",
    "\203p\201[\203\\\203i\203\213\203f\201[\203^\202\360\214\251\202\351",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203f\201[\203^\202\360\225\333\221\266\202\267\202\351",
    "\203^\203C\203g\203\213\211\346\226\312\202\311\226\337\202\351",
};
#endif
char str_campaign_data[16] = "Campaign Data";
char str_personal_data[16] = "Personal Data";
char str_rec_decoration[12] = "Decoration";
char str_rec_aircraft[12] = "Aircraft";
char str_rec_mission_log[12] = "Mission";
char str_rec_best_time[12] = "Best Time";

/* menu_select's .sbss, 0x800B7BC8-0x800B7BDC: its statics, in this order. */
static int rec_log_leave;
static int rec_times_bump;
static int rec_times_leave;
static int save_menu_status;
static int shop_confirm;

/* menu_select's .bss, 0x800B9870-0x800B98D0: the save slots' play times as
   text. */
static char save_menu_times[0x60];

/* menu_select's uninitialised data: commons, which the linker places. */
int rec_sorties_grow;
int D_800B7D50;
int rec_setup;
int rec_menu_sel;
int shop_pending;
int shop_sel;
int save_menu_state;
int rec_log_mission;
int shop_count;
int rec_page;
int save_menu_slot;
int save_menu_timer;
int rec_rank;
int rec_sorties_count;
char msel_option_count;
int rec_sorties_sel;
int shop_mode;
int save_menu_restart;
int rec_sorties_nbars;
int rec_times_top;
int shop_shown;
int shop_left;

/* menu_select's .sdata, 0x800B752C-0x800B753C. */
char str_sell[8] = "Sell";
char str_buy[8] = "Buy";

/* Menu page 3, the mission select map: runs the current tab (msel_state 1-4:
   Mission, Arsenal, Data, System) or its page (5 shop, 6 data, 7 save
   screen); the tab bar moves with bits 0x1000000/0x800000 of pad_pressed. */
void msel_frame(void)
{
    if (menu_page_new == 1) {
        msel_init();
    }

    switch (msel_state) {
    case 1:
        msel_mission_frame();
        break;
    case 2:
        msel_arsenal_frame();
        break;
    case 3:
        msel_data_frame();
        break;
    case 4:
        msel_system_frame();
        break;
    case 5:
        shop_frame();
        return;
    case 6:
        rec_frame();
        return;
    case 7:
        save_menu_save();
        return;
    }

    msel_map_frame();

    if (pad_pressed & 0x1000000) {
        if (msel_tab < 3 && msel_state < 5) {
            msel_tab = msel_tab + 1;
            msel_tab_new = 1;
            shop_mode = 0;
            msel_state = msel_tab + 1;
            menu_snd_queue |= 1;
        }
    } else if (pad_pressed & 0x800000) {
        if (msel_tab != 0 && msel_state < 5) {
            msel_tab = msel_tab - 1;
            msel_tab_new = 1;
            shop_mode = 0;
            msel_state = msel_tab + 1;
            menu_snd_queue |= 1;
        }
    }

    if (menu_boxes->state == 0) {
        msel_choice_pic_draw();
    }

    msel_tabs_mark();
    menu_box_step(menu_boxes);
}

/* Marks the selected tab (msel_tab) among entries 0-3 of win_recs. */
void msel_tabs_mark(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (i == msel_tab) {
            win_recs[i].mode = 1;
        } else {
            win_recs[i].mode = 0;
        }
        if (win_recs[3].state == 1 && win_recs[i].text_mode < 0) {
            win_recs[i].text_mode = 2;
        }
    }
}

/* Lays the 34 line records at menu_line_recs out as a screen grid: 17 horizontal
   lines 20 apart and 17 vertical lines 40 apart, the first of each started. */
void menu_lines_init(void)
{
    int i;
    int a1v;
    int w1;
    int y1;
    int v1;
    intptr_t p1;
    int a2v;
    int w2;
    int y2;
    int v2;
    intptr_t p2;
    int off;

    i = 0;
    a1v = 0xF;
    w1 = 0x1E0;
    y1 = 0xA;
    off = 0;

    for (; i < 17; i++) {
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->layer = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->r = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->g = a1v;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->b = 0;

        v1 = y1;
        y1 = y1 + 20;
        p1 = (intptr_t)menu_line_recs;

        ((MenuLine *)(off + p1))->from_x0 = v1;
        ((MenuLine *)(off + p1))->x0 = v1;
        ((MenuLine *)(off + p1))->to_x0 = v1;
        ((MenuLine *)(off + p1))->from_y0 = 0;
        ((MenuLine *)(off + p1))->y0 = 0;
        ((MenuLine *)(off + p1))->to_y0 = 0;
        ((MenuLine *)(off + p1))->from_x1 = v1;
        ((MenuLine *)(off + p1))->x1 = v1;
        ((MenuLine *)(off + p1))->to_x1 = v1;
        ((MenuLine *)(off + p1))->from_y1 = 0;
        ((MenuLine *)(off + p1))->y1 = 0;
        ((MenuLine *)(off + p1))->to_y1 = w1;
        ((MenuLine *)(off + p1))->step = 0;

        off += 0x24;
    }

    i = 0;
    a2v = 0xF;
    w2 = 0x140;
    off = 0x264;
    y2 = 0x14;

    for (; i < 17; i++) {
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->layer = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->r = 0;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->g = a2v;
        ((MenuLine *)(off + (intptr_t)menu_line_recs))->b = 0;

        v2 = y2;
        y2 = y2 + 40;
        p2 = (intptr_t)menu_line_recs;

        ((MenuLine *)(off + p2))->from_x0 = 0;
        ((MenuLine *)(off + p2))->x0 = 0;
        ((MenuLine *)(off + p2))->to_x0 = 0;
        ((MenuLine *)(off + p2))->from_y0 = v2;
        ((MenuLine *)(off + p2))->y0 = v2;
        ((MenuLine *)(off + p2))->to_y0 = v2;
        ((MenuLine *)(off + p2))->from_x1 = 0;
        ((MenuLine *)(off + p2))->x1 = 0;
        ((MenuLine *)(off + p2))->from_y1 = v2;
        ((MenuLine *)(off + p2))->y1 = v2;
        ((MenuLine *)(off + p2))->to_y1 = v2;
        ((MenuLine *)(off + p2))->to_x1 = w2;
        ((MenuLine *)(off + p2))->step = 0;

        off += 0x24;
    }

    ((MenuLine *)p2)->step = 1;
    ((MenuLine *)p2)[17].step = 1;
}

/* For each of the 0x22 records at menu_line_recs: when field 0x10 is 4 (except
   record 0x10) set field 0x10 of the next record to 1, count byte 6 down to 3,
   and update the record with menu_line_update. */
void menu_lines_step(void) {
    int i;

    for (i = 0; i < 0x22; i++) {
        if (((MenuLine *)(i * 0x24 + (intptr_t)menu_line_recs))->step == 4 && i != 0x10) {
            ((MenuLine *)(i * 0x24 + (intptr_t)menu_line_recs))[1].step = 1;
        }
        if (((MenuLine *)(i * 0x24 + (intptr_t)menu_line_recs))->g >= 4) {
            ((MenuLine *)(i * 0x24 + (intptr_t)menu_line_recs))->g--;
        }
        menu_line_update(menu_line_recs + i * 0x24);
    }
}

/* Mission tab setup: the selected offered mission into menu_mission, the
   choice boxes, and the camera towards its point. */
void msel_mission_init(void) {
    msel_tab_new = 0;
    menu_mission = msel_choice_missions[msel_choice];
    msel_choice_boxes_init();
    msel_cam_to_point(msel_choice_missions[msel_choice]);
    game_state->file.slot_bak = game_state->slot;
}

/* Mission tab: picks one of the two offered missions; confirming starts the
   briefing (brief_init) and the page change. */
void msel_mission_frame(void)
{
    int i;
    intptr_t off;
    int tmp;

    if (msel_tab_new == 1) {
        msel_mission_init();
    }

    for (i = 4; i < 6; i++) {
        off = i * 0x2C;
        if (i == msel_choice + 4) {
            *(char *)(off + (intptr_t)win_recs + 1) = 2;
        } else {
            *(char *)(off + (intptr_t)win_recs + 1) = 0;
        }
        if (win_recs[5].state == 1) {
            if (*(short *)(off + (intptr_t)win_recs + 0x14) < 0) {
                *(short *)(off + (intptr_t)win_recs + 0x14) = 0;
            }
        }
    }

    if (msel_cam_mode == 0) {
        msel_choice_input();
        brief_data = msel_choice_data[msel_choice];
        MENU_CAPTION(((char **)msel_mission_captions)[menu_mission]);
        if (pad_pressed & 0x4000000) {
            menu_page_new = 1;
            menu_page_step = 1;
            menu_snd_queue |= 2;
        } else if (pad_pressed & 0x2000000) {
            brief_init();
            tmp = *(int *)(brief_data + USA_FRG(0xC28, 0x1208));
            menu_page_new = 1;
            if (tmp == 0) {
                menu_page_step = 3;
            } else {
                if (save_slot_rec->wingman_down[0] == 0) {
                    menu_page_step = 2;
                } else if (save_slot_rec->wingman_down[1] != 0) {
                    menu_page_step = 3;
                } else {
                    menu_page_step = 2;
                }
            }
            menu_snd_queue |= 2;
        }
    }

    win_count = msel_choice_count + 4;
}

/* Moves the cursor of entries 4-5 on button bits and refreshes their state. */
void msel_option_input(void) {
    int i;
    if (msel_option_cursor != 0 && (pad_pressed & 0x200000)) {
        msel_option_cursor = msel_option_cursor - 1;
        menu_snd_queue |= 1;
    } else if (msel_option_cursor < msel_option_count - 1 && (pad_pressed & 0x400000)) {
        msel_option_cursor = msel_option_cursor + 1;
        menu_snd_queue |= 1;
    }
    for (i = 4; i < 6; i++) {
        if (i == msel_option_cursor + 4) {
            win_recs[i].mode = 2;
        } else {
            win_recs[i].mode = 0;
        }
        if (win_recs[5].state == 1 && win_recs[i].text_mode < 0) {
            win_recs[i].text_mode = 0;
        }
    }
}

/* Arsenal tab setup: two options, the cursor on the last mode used (shop_mode). */
void msel_arsenal_init(void) { msel_tab_new = 0; msel_option_count = 2; if (shop_mode == 0) msel_option_cursor = 0; else msel_option_cursor = 1; msel_arsenal_layout(); }

/* Set up records 4 and 5 of win_recs (state 3, positions, sizes and flags)
   and point them at str_buy and str_sell. */
void msel_arsenal_layout(void) {
    Win *p;
    Win *q;
    int i;

    for (i = 4; i < 6; i++) {
        win_recs[i].state = 3;
        p = EN(i);
        p->from_x = 0x5A;
        p->x = 0x5A;
        p->from_y = 0x28;
        p->y = 0x28;
        p->w = 0x3C;
        p->from_w = 0x3C;
        p->h = 0x28;
        p->from_h = 0x28;
        p->to_x = 0x5A;
        p->to_w = 0x3C;
        p->to_h = 0x28;
        p->step = 0;
        p->clut = 7;
        p->text_dy = 0xC;
        p->text_dx = 0xC;
        win_recs[i].font_on = 0;
        q = EN(i);
        q->bright = 10;
        q->text_mode = 0;
        q->text_pos = 0;
    }
    win_recs[4].to_y = 0x64;
    win_recs[5].to_y = 0xA0;
    win_recs[4].text = (char *)str_buy;
    win_recs[5].text = (char *)str_sell;
}

/* Arsenal tab: picks Buy or Sell; confirming opens the shop page (state 5). */
void msel_arsenal_frame(void) {
    if (msel_tab_new == 1) {
        msel_arsenal_init();
    }
    win_count = 6;
    msel_option_input();
    MENU_CAPTION(msel_captions[msel_option_cursor]);
    if (pad_pressed & 0x6000000) {
        shop_pending = 1;
        msel_state = 5;
        menu_snd_queue |= 2;
    }
}

/* Stores `mode` (5 or 6 into menu_title by whether it is zero), runs
   shop_list_init and shop_layout, then sets the two view vectors at
   cam_view_eye and their copies and step values at menu_cam.c[0].from. */
void shop_open(int mode)
{
    int v;
    int k;

    shop_mode = mode;
    v = 5;
    if (mode == 0)
        v = 6;
    menu_title = v;
    shop_confirm = 0;
    shop_sel = 0;
    shop_list_init();
    shop_layout();

    cam_view.eye.vx = 400;
    cam_view.eye.vy = -400;
    cam_view.eye.vz = 800;
    cam_view.at.vx = 0;
    cam_view.at.vy = -100;
    cam_view.at.vz = 100;

    /* FAKE(expr): the two starts and the look-at target of menu_cam through
       their own symbols; through menu_cam's fields the stores share an
       address register and the function is three instructions shorter */
    do { menu_cam_eye_from = *(V16 *)&cam_view.eye; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
    menu_cam_at_from = *(V16 *)cam_view_at;

    menu_ac_loaded = -1;
    D_800B8268 = -1;
    menu_cam.c[0].to.w[1] = -800;
    menu_cam.c[0].to.w[2] = 1600;

    k = 384;
    acsel_takeoff_tick = 0;
    menu_move_step = 0;
    menu_scene_time = 0;
    do { menu_cam.c[0].to.w[0] = 800; } while (0); /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
    menu_cam_at_to.w[0] = 0;
    menu_cam_at_to.w[1] = -100;
    menu_cam_at_to.w[2] = 100;
    menu_proj_from = k;
    menu_proj_to = k;
}

/* Lists the aircraft the shop offers into acsel_types: owned ones (byte 0x30
   of save_slot_rec) to sell, or available unowned ones (byte 0x20) to buy. */
void shop_list_init(void) {
    int i;
    int n;
    int count;

    i = 0;
    shop_count = 0;
    shop_shown = -1;
    for (; i < 0x10; i++) {
        shop_offered[i] = 0;
        acsel_types[i] = 0;
    }

    if (shop_mode == 1) {
        unsigned char *p;

        i = 0;
        n = 0;

        for (;;) {
            p = (unsigned char *)save_slot_rec + i;
            if (p[0x30] != 0) {
                shop_count = shop_count + 1;
                acsel_types[n] = i;
                shop_offered[n] = 1;
                n++;
            }
            i++;
            if (i >= 0x10)
                break;
        }
    } else {
        unsigned char *p;

        i = 0;
        n = 0;

        for (; i < 0x10; i++) {
            p = (unsigned char *)save_slot_rec + i;
            if (p[0x30] == 0 && p[0x20] != 0) {
                shop_count = shop_count + 1;
                acsel_types[n] = i;
                shop_offered[n] = 1;
                n++;
            }
        }
    }

    count = shop_count;
    shop_left = count;
    if (count == 0)
        shop_left = -1;

    shop_panel_init();
}

/* Shop page: the aircraft carousel, the credit, the price and the credit
 * after it, and on confirm (asked twice) buys or sells the aircraft.
 * Declared int: retail keeps v0 live at its end. */
int shop_frame(void)
{
    char buf[16];
    int score;
    int idx;
    unsigned char *e;

    if (shop_pending == 1) {
        shop_open((unsigned char)msel_option_cursor);
        shop_pending = 0;
    }
    shop_input();
    ((void (*)(int, int))shop_draw_aircraft)(shop_sel, 0);
    if (shop_left < 0) {
        score = 0;
    } else if (shop_mode == 1 && shop_left == shop_mode) {
        score = 0;
    } else if (shop_offered[shop_sel] == 1) {
        score = ((int *)menu_obj_values)[(unsigned char)menu_ac_types[acsel_types[shop_sel]]];
        if (shop_mode == shop_offered[shop_sel])
            score = score * 10;
        else
            score = -(score * 20);
    } else {
        score = 0;
    }
    if (shop_confirm == 1)
        menu_draw_confirm(3);
    menu_box_step(menu_boxes);
    menu_draw_bg(0);
    if (menu_boxes->state == 0) {
    menu_font_prop = 0;
    menu_font = 4;
    fmt_int_right(save_slot_rec->money, buf, 9);
    menu_print((char *)buf, 0xF0, 0x78);
    fmt_int_right(score, buf, 9);
    if (score < 0) {
        menu_font_clut = 5;
    } else {
        if (score > 0)
            buf[0] = '+';
        menu_font_clut = 0;
    }
    menu_print((char *)buf, 0xF0, 0x8C);
    score += save_slot_rec->money;
    if (score > 0x989676) {
        menu_font_clut = 4;
        score = 0x989676;
    } else if (score < 0) {
        menu_font_clut = 5;
    } else {
        menu_font_clut = 0;
    }
    fmt_int_right(score, buf, 9);
    menu_print((char *)buf, 0xF0, 0xC0);
    menu_font_clut = 0;
    menu_font = 0;
    menu_font_prop = 1;
    if (score <= 0 || shop_offered[shop_sel] == 0
        || (shop_mode == 1 && shop_left == shop_mode)
        || shop_left < 0) {
        menu_box_band(menu_boxes, 1, 4);
        menu_font_clut = -0x178;
        menu_print((char *)USA_FRA_GER("NO", "NON@", "NEIN@"), 0xFE, 0xA6);
        if (pad_pressed & 0x6000000)
            menu_snd_queue |= 0x10;
    } else {
        menu_box_band(menu_boxes, 1, 0);
        menu_font_clut = -0x175;
        menu_print((char *)USA_FRA_GER("YES", "OUI@", "JA@@"), 0xFC, 0xA6);
    }
    menu_font = 1;
    } else {
        menu_font = 1;
        RETURN_UNSET;
    }
    if (pad_pressed & 0x6000000) {
        idx = acsel_types[shop_sel];
        if (shop_mode == 1) {
            e = (unsigned char *)save_slot_rec + idx;
            if (e[0x30] == 1 && shop_offered[shop_sel] == 1 && shop_left >= 2) {
                menu_snd_queue |= 2;
                if (shop_confirm != 0) {
                    e[0x30] = 0;
                    save_slot_rec->money += ((int *)menu_obj_values)[(unsigned char)menu_ac_types[idx]] * 10;
                    if (save_slot_rec->money > 0x989676)
                        save_slot_rec->money = 0x989676;
                    shop_offered[shop_sel] = 0;
                    shop_confirm = 0;
                    shop_left--;
                } else {
                    shop_confirm = 1;
                }
            } else {
                menu_snd_queue |= 0x10;
            }
        } else {
            e = (unsigned char *)save_slot_rec + idx;
            if (e[0x30] == 0 && e[0x20] == 1 && shop_offered[shop_sel] == e[0x20]) {
                if (score >= 0) {
                    menu_snd_queue |= 2;
                    if (shop_confirm == 0) {
                        shop_confirm = 1;
                    } else {
                        e[0x30] = 1;
                        save_slot_rec->money -= ((int *)menu_obj_values)[(unsigned char)menu_ac_types[idx]] * 20;
                        {
                            unsigned char *e2 = (unsigned char *)save_slot_rec + idx;
                            if (e2[0x40] == 0xFF)
                                e2[0x40] = 0;
                        }
                        if (save_sys_rec->ac_flown[(unsigned char)menu_ac_types[idx]] < 0)
                            save_sys_rec->ac_flown[(unsigned char)menu_ac_types[idx]] = 0;
                        save_slot_rec->last_ac = idx;
                        shop_offered[shop_sel] = 0;
                        shop_confirm = 0;
                        shop_left--;
                    }
                }
            } else {
                menu_snd_queue |= 0x10;
            }
        }
    }
    if (pad_pressed & 0x1800000)
        shop_confirm = 0;
    if (pad_pressed & 0x8000000) {
        menu_snd_queue |= 4;
        if (shop_confirm == 1) {
            shop_confirm = 0;
        } else {
            msel_state = 2;
            msel_reenter();
        }
    }
}

/* Sets up the shop_count 0x2C-byte menu entries at win_recs: spaced 100
   apart around entry shop_sel, entry 4 taking its position from entry 0
   and the others from entry 0's x and their own fields, with the fixed
   fields and the table pointer of each. */
void shop_layout(void)
{
    int i;
    int j;

    win_active = 4;
    j = 0;
    for (i = 0; i < shop_count; i++) {
        win_recs[i].state = 4;
        {
            Win *d = EN(i);
            d->to_x = (i - shop_sel) * 100 + 120;
            d->to_y = 0x28;
            d->to_w = 0x50;
            d->to_h = 0x28;
            if (i == 4) {
                Win *s = EN(j);
                Win *e = win_recs + 4;
                e->from_x = e->x = s->x;
                e->from_y = e->y = s->y;
                e->from_w = e->w = s->w;
                e->from_h = e->h = s->h;
            } else {
                Win *s = win_recs;
                d->from_x = d->x = s->to_x;
                d->from_y = d->y = d->to_y;
                d->from_w = d->w = d->to_w;
                d->from_h = d->h = d->to_h;
            }
        }
        {
            Win *e = EN(i);
            e->text_dy = 0xC;
            e->text_dx = 0xC;
            e->step = 0;
            e->clut = 7;
        }
        win_recs[i].font_on = 0;
        {
            Win *e = EN(i);
            e->text_mode = 1;
            e->text_pos = 0;
            e->text = ((char **)menu_obj_names)[((unsigned char *)menu_ac_types)[acsel_types[i]]];
        }
    }
}

/* Moves the shop cursor shop_sel left and right, draws the arrows, and on a
   move slides the entries to their new positions. */
void shop_input(void)
{
    int moved;
    int i;

    moved = 0;
    if (shop_sel < shop_count - 1 && (pad_pressed & 0x1000000)) {
        shop_sel++;
        menu_snd_queue |= 1;
        moved = 1;
    } else if (shop_sel > 0 && (pad_pressed & 0x800000)) {
        shop_sel--;
        menu_snd_queue |= 1;
        moved = 1;
    }

    if (shop_sel > 0 && win_recs[shop_sel].state == 1)
        menu_draw_arrow(1, 0xC, 0x60);

    if (shop_sel < shop_count - 1 && win_recs[shop_sel].state == 1)
        menu_draw_arrow(0, 0x12C, 0x60);

    if (moved == 1) {
        for (i = 0; i < shop_count; i++) {
            win_recs[i].state = 3;
            win_recs[i].to_x = (i - shop_sel) * 100 + 120;
            win_recs[i].step = 0;
            win_recs[i].from_x = win_recs[i].x;
        }
    }

    for (i = 0; i < shop_count; i++) {
        if (i == shop_sel)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    win_count = shop_count;
}

/* Draws entry `id` of a row of models spaced 3000 units apart: on a change of entry sets up a 16-step move of the two view vectors towards it, advances that move, then draws the model nearest the view position with its own matrix. */
void shop_draw_aircraft(int id)
{
    int t;
    int step;
    int *p;
    int *base;
    CamView *s;
    S32 copy;
    int pad[12]; /* FAKE(pad): frame size */
    int pt[4];
    VECTOR out1;
    VECTOR out2;

    if (id != shop_shown) {
        menu_cam.c[0].from = *(V16 *)&cam_view.eye;
        menu_cam.c[1].from = *(V16 *)&cam_view.at;

        t = -id * 3000;
        menu_move_step = 0;
        menu_scene_time = 0;
        shop_shown = id;
        menu_cam.c[1].to.w[0] = t;
        menu_cam.c[1].to.w[1] = -100;
        menu_cam.c[1].to.w[2] = 100;
        menu_cam.c[0].to.w[0] = t + 800;
        menu_cam.c[0].to.w[1] = -800;
        menu_cam.c[0].to.w[2] = 1600;
        menu_proj_from = 0x180;
        menu_proj_to = 0x180;
    }

    if (menu_scene_time < 0x60)
        step = 0x10;

    if (step >= menu_move_step) {
        p = (int *)&menu_cam.c[1].from;
        out1 = vec_lerp((VECTOR *)p, (VECTOR *)(p + 4), menu_move_step, step);
        *(V16 *)&cam_view.at = *(V16 *)&out1;
        out2 = vec_lerp((VECTOR *)(p - 9), (VECTOR *)(p - 5), menu_move_step, step);
        menu_proj_dist = ((menu_proj_to - menu_proj_from) * menu_move_step) / step + menu_proj_from;
        menu_move_step = menu_move_step + 1;
        *(V16 *)&cam_view.eye = *(V16 *)&out2;
    }

    base = &cam_view.at.vx;
    id = (0x5DC - base[0]) / 3000;
    menu_scene_time = menu_scene_time + 1;
    SetGeomScreen(menu_proj_dist);
    SetGeomOffset(0xA0, 0x12C);
    s = (CamView *)(base - 12);
    cam_apply(s, (intptr_t)(base - 4));
    copy = *(S32 *)(base - 12);
    pt[0] = base[-4] + id * 3000;
    pt[1] = cam_view.eye.vy;
    pt[2] = cam_view.eye.vz;
    cam_set_eye((int *)s, pt);
    SetTransMatrix((MATRIX *)s);
    SetRotMatrix((MATRIX *)&copy);

    if (menu_ac_loaded != id) {
        hgr_load_aircraft(acsel_types[id], id);
        menu_ac_loaded = id;
    }

    if (shop_left < 0) {
        hgr_draw_floor();
        hgr_draw_props();
    } else {
        if (shop_offered[id] == 1) {
            hgr_draw_floor();
            hgr_draw_props();
            mmdl_render_aircraft(acsel_types[id], id, 0);
            mmdl_render_aircraft(acsel_types[id] + 0x10, id, 0);
            mmdl_render_aircraft(acsel_types[id] + 0x20, id, 0);
        } else {
            mmdl_render_ft((unsigned char *)mmdl_models[2]);
            mmdl_render_dark(acsel_types[id], id, 0);
        }
        acsel_draw_gauges(acsel_types[id]);
    }

    SetRotMatrix((MATRIX *)&cam_view);
    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0x180);
}

/* Data tab setup: two options, the cursor on the last one opened (rec_kind). */
void msel_data_init(void) { msel_tab_new = 0; if (rec_kind == 1) { msel_option_cursor = 1; rec_kind = 0; } else { msel_option_cursor = 0; } msel_option_count = 2; msel_data_layout(); }

/* Sets up menu entries 4 and 5 of the 0x2C-byte records at win_recs and
   the two table pointers of the record. */
void msel_data_layout(void)
{
    int i;

    for (i = 4; i < 6; i++) {
        win_recs[i].state = 3;
        {
            Win *d = EN(i);
            d->x = d->from_x = 0xA0;
            d->y = d->from_y = 0x28;
            d->from_w = d->w = 0x3C;
            d->from_h = d->h = 0x28;
            d->to_x = 0xA0;
            d->to_w = 0x6C;
            d->to_h = 0x28;
            d->text_dx = d->text_dy = 0xC;
            d->step = 0;
            d->clut = 7;
        }
        win_recs[i].font_on = 0;
        {
            Win *e = EN(i);
            e->bright = 0xA;
            e->text_mode = 0;
            e->text_pos = 0;
        }
    }
    win_recs[4].to_y = 0x64;
    win_recs[5].to_y = 0xA0;
    win_recs[4].text = (char *)str_campaign_data;
    win_recs[5].text = (char *)str_personal_data;
}

/* Data tab: picks Campaign Data or Personal Data; confirming opens it (state 6). */
void msel_data_frame(void) {
    if (msel_tab_new == 1) {
        msel_data_init();
    }
    msel_option_input();
    win_count = 6;
    MENU_CAPTION(msel_captions[2 + msel_option_cursor]);
    if (pad_pressed & 0x6000000) {
        rec_open(msel_option_cursor);
        msel_state = 6;
        menu_snd_queue |= 2;
    }
}

/* Enters state 7 or 9 by a, records the matching value in rec_rank and
   starts the screen. */
void rec_open(int a) {
    rec_kind = a;
    if (a == 0) {
        menu_title = 7;
        rec_rank = rank_from_points(save_slot_rec->points);
    } else {
        menu_title = 9;
        rec_rank = save_sys_rec->best_rank;
    }
    rec_menu_sel = 0;
    rec_page = 0;
    rec_setup = 1;
    rec_panels_init();
    rec_menu_layout(msel_option_cursor + 4);
}

/* Sets up the two 0x24-byte records at menu_boxes: type 7, the halfwords at
   8..0xE of the first copied to 0x1C..0x22 of each, then state and position
   of each (the second with 0x20 and 0x22 cleared). */
void rec_panels_init(void)
{
    int i;
    MenuBox *r, *q;

    for (i = 0; i < 2; i++) {
        menu_boxes[i].flags = 7;
        menu_boxes[i].kind = 1;
        menu_boxes[i].timer = 0;
        menu_boxes[i].sx = menu_boxes->x;
        menu_boxes[i].sy = menu_boxes->y;
        menu_boxes[i].sw = menu_boxes->w;
        menu_boxes[i].sh = menu_boxes->h;
    }
    menu_boxes->state = 3;
    r = menu_boxes;
    r->tx = 0x104;
    r->ty = 0x50;
    r->tw = 0x48;
    r[1].state = 1;
    q = menu_boxes;
    /* FAKE(expr): a plain halfword store, not a member: it has to stay below the reload of
       menu_boxes above it, which a member store does not */
    *(short *)((char *)r + 0x1A) = 0x6C;
    q[1].tx = 0xA0;
    q[1].ty = 0x118;
    q[1].tw = 0x64;
    q[1].sw = 0;
    q[1].sh = 0;
    q[1].th = 0xC8;
}

/* rec_panels_init for the return to the data menu. */
void rec_panels_reset(void) { rec_panels_init(); menu_boxes[1].state = 1; menu_boxes[1].sx = 0x140; menu_boxes[1].sy = 0x1E0; menu_boxes[1].sw = 0; menu_boxes[1].sh = 0; }

/* Sets up the four 0x2C-byte menu entries at win_recs (entry 0 takes its
   position from entry a0, the others from entry 0) and the fixed fields and
   tables of the rest of the record. */
void rec_menu_layout(int a0)
{
    int i;
    intptr_t off;
    intptr_t t;
    int y;

    win_active = 0;
    i = 0;
    t = a0 * 0x2C;
    y = 0x20;
    off = 0;

    for (; i < 4; i++, off += 0x2C, y += 0x40) {
        *(char *)(off + (intptr_t)win_recs + 2) = 3;
        if (i == 0) {
            Win *d = win_recs;
            Win *s = (Win *)(t + (intptr_t)win_recs);
            d->x = d->from_x = s->x;
            d->y = d->from_y = s->y;
            d->w = d->from_w = s->w;
            d->h = d->from_h = s->h;
        } else {
            Win *s = win_recs;
            Win *d = (Win *)(off + (intptr_t)win_recs);
            d->x = d->from_x = s->to_x;
            d->y = d->from_y = s->to_y;
            d->w = d->from_w = s->to_w;
            d->h = d->from_h = s->to_h;
        }
        {
            Win *e = (Win *)(off + (intptr_t)win_recs);
            *((char *)e + 0x13) = 0;
            e->to_x = 0x10;
            e->to_w = 0x48;
            e->to_h = 0x28;
            e->clut = 7;
            e->to_y = y;
            e->step = 0;
        }
        *(char *)(off + (intptr_t)win_recs + 0x10) = 6;
        *(char *)(off + (intptr_t)win_recs + 0x11) = 0xC;
        {
            Win *e = (Win *)(off + (intptr_t)win_recs);
            *((char *)e + 3) = 0xA;
            e->text_mode = 0;
            e->text_pos = 0;
        }
    }

    win_recs[4].state = 0;
    win_recs[4].mode = 1;
    {
        short *q = (short *)win_recs;
        q[0x68] = q[0x5A] = 0x140;
        q[0x64] = 0x70;
        q[0x69] = q[0x5B] = q[0x65] = 0x90;
        q[0x6A] = q[0x5C] = q[0x66] = 0xC0;
        *((char *)q + 0xC0) = 4;
        q[0x6B] = q[0x5D] = q[0x67] = 0x18;
        q[0x5E] = 0;
        q[0x5F] = 0;
        win_recs[4].text_dy = 6;
    }
    {
        short *q = (short *)win_recs;
        q[0x62] = 1;
        *((char *)q + 0xC3) = 1;
        q[0x63] = 0;
        win_recs[4].font = 2;
    }
    win_recs[4].text = ((char **)rank_names)[rec_rank];
    win_recs->text = (char *)"Exit";
    win_recs[1].text = (char *)str_rec_decoration;
    win_recs[2].text = (char *)str_rec_aircraft;
    if (rec_kind == 0)
        win_recs[3].text = (char *)str_rec_mission_log;
    else
        win_recs[3].text = (char *)str_rec_best_time;
}

/* Data page: runs the sub-page rec_page (0 menu, 1 Decoration, 2 Aircraft,
   3 Mission log for campaign data or Best Time for personal data). */
void rec_frame(void) {
    switch (rec_page) {
    case 0:
        rec_menu_frame();
        menu_draw_bg(0);
        break;
    case 1:
        rec_badges_frame();
        menu_draw_bg(0);
        break;
    case 2:
        rec_sorties_frame();
        menu_draw_bg(0);
        break;
    case 3:
        if (rec_kind == 0) {
            rec_log_frame();
        } else {
            rec_times_frame();
        }
        break;
    }
}

/* The two headings of the rank line, and labels of the record screens. */
char *rec_rank_labels[] = {
    "Rank",
    "Best Rank",
};
char str_ground_tgt[12] = "GROUND_TGT";
char str_machine_gun[16] = "MACHINE GUN";
char str_mssl_launcher[16] = "MSSL_LAUNCHER";
char str_title_screen[16] = "Title Screen";

/* Data menu: moves the index rec_menu_sel (0..3) by bits 0x400000 and
   0x200000 of pad_pressed and marks that record of win_recs, queues a TILE
   and the page texts (two layouts by rec_kind), then on bits 0x6000000 or
   0x8000000 sets flags and leaves through msel_reenter. */
void rec_menu_frame(void)
{
    char buf[16];
    int i;
    unsigned char s1;
    int sel;
    TILE *t;

    s1 = 0;
    menu_font = 1;
    win_count = 5;
    if ((pad_pressed & 0x400000) && rec_menu_sel < 3) {
        rec_menu_sel++;
        menu_snd_queue |= 1;
    } else if ((pad_pressed & 0x200000) && rec_menu_sel > 0) {
        rec_menu_sel--;
        menu_snd_queue |= 1;
    }
    for (i = 0; i < win_count - 1; i++) {
        if (i == rec_menu_sel)
            *((char *)&win_recs[i] + 1) = 2;
        else
            *((char *)&win_recs[i] + 1) = 0;
    }
    if (*((unsigned char *)&win_recs[3] + 2) == 1 && *((unsigned char *)&win_recs[3] + 0x2E) == 0)
        *((unsigned char *)&win_recs[3] + 0x2E) = 3;
    if (menu_boxes->state == 0) {
        menu_font = 0;
        menu_print(rec_rank_labels[rec_kind], 0xE0, 0xCC);
        menu_font = 1;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->x0 = 0xD8;
        t->y0 = 0xC4;
        t->w = 4;
        t->h = 0x16;
        t->b0 = 0;
        t->r0 = 0;
        t->g0 = 0x80;
        t->code &= 0xFD;
        addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], t);
        menu_tile_count++;
        menu_box_band(menu_boxes, 0, 5);
        menu_font = 0;
        menu_font_prop = 1;
        menu_font_clut = -0x174;
        if (rec_kind == 0) {
            menu_font = 0;
            menu_print("Level", 0xF6, 0x22);
            menu_box_band(menu_boxes, 1, 8);
            menu_font_clut = -0x177;
            menu_print("Credit", 0xF5, 0x56);
            menu_font = 0;
            menu_font_clut = 0;
            sel = save_slot_rec->level;
            if (sel == 0)
                menu_print("EASY", 0xF8, 0x3C);
            else if (sel == 1)
                menu_print("NORMAL", 0xF0, 0x3C);
            else if (sel == 2)
                menu_print("HARD", 0xF8, 0x3C);
            menu_font = 4;
            fmt_int_right(save_slot_rec->money, buf, 0xC);
            menu_font_prop = 0;
            menu_print((char *)buf, 0xDC, 0x72);
        } else {
            menu_font = 0;
            menu_print("Destroyed", 0xEE, 0x22);
            menu_box_band(menu_boxes, 1, 4);
            menu_font_clut = -0x178;
            menu_print("Hits Suffered", 0xE6, 0x56);
            menu_font_clut = 0;
            sel = save_sys_rec->kills;
            menu_font_prop = 0;
            menu_font = 4;
            fmt_int_right(sel, buf, 9);
            menu_print((char *)buf, 0xF4, 0x3C);
            fmt_int_right(save_sys_rec->losses, buf, 9);
            menu_print((char *)buf, 0xF4, 0x72);
        }
    }
    if (menu_boxes[1].state == 0)
        rank_draw_badge(0xA0, 0x118, rec_rank, 0x7D0);
    menu_box_step(menu_boxes);
    menu_box_step(menu_boxes + 1);
    if (pad_pressed & 0x6000000) {
        menu_snd_queue |= 2;
        if (rec_menu_sel == 0)
            s1 = 1;
        rec_page = rec_menu_sel;
        rec_setup = 1;
    }
    if ((pad_pressed & 0x8000000) || s1 == 1) {
        msel_state = 3;
        menu_snd_queue |= 4;
        msel_reenter();
    }
    menu_font = 1;
}

/* Decoration page setup: the rank grid and the screen id. */
void rec_badges_init(void) { rank_grid_init(); if (rec_kind) menu_title = 10; else menu_title = 8; }

/* Decoration page: the rank grid; a button returns to the data menu. */
void rec_badges_frame(void) {
    if (rec_setup == 1) {
        rec_badges_init();
        rec_setup = 0;
    }
    menu_font = 2;
    rank_grid_frame();
    if (pad_pressed & 0xA000000) {
        menu_snd_queue |= 4;
        rec_back_to_menu();
    }
}

/* Allocate the two buffers of 24 textured quads at rec_sorties_icons and set them up
   as 24x48 cells, eight to a row (tpage 0x18); the first sixteen take cluts
   0x7C50 up, the rest 0x7C90 up. */
void rec_sorties_init_icons(void)
{
    int i;
    int j;
    POLY_FT4 *p;
    short c;

    for (i = 0; i < 2; i++) {
        rec_sorties_icons[i] = (POLY_FT4 *)sys_heap_alloc(0x3C0);
        for (j = 0; j < 24; j++) {
            p = &rec_sorties_icons[i][j];
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x18;
            if (j < 16) {
                c = ((j * 16 + 0x100) >> 4) + 0x7C40;
                p->clut = c;
            } else {
                c = ((j * 16) >> 4) + 0x7C80;
                p->clut = c;
            }
            p->u0 = (j & 7) * 24;
            p->v0 = (j >> 3) * 48;
            p->u1 = (j & 7) * 24 + 24;
            p->v1 = (j >> 3) * 48;
            p->u2 = (j & 7) * 24;
            p->v2 = (j >> 3) * 48 + 48;
            p->u3 = (j & 7) * 24 + 24;
            p->v3 = (j >> 3) * 48 + 48;
        }
    }
}

/* Allocates the two buffers of 20 flat quads at rec_sorties_bars for the bars. */
void rec_sorties_init_bars(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        rec_sorties_bars[j] = (POLY_F4 *)sys_heap_alloc(0x1E0);
        for (i = 0; i < 20; i++) {
            SetPolyF4(rec_sorties_bars[j] + i);
        }
    }
}

/* Draws a bar of width a2 at (0x68, a1) as two flat quads from rec_sorties_bars:
   a 4-pixel strip above y, slanted at its right end, and a 6-pixel strip
   below at half brightness; the colour is computed from a2.
   The 0xFFFFFF mask is a variable set before the colour bytes: that is where
   retail loads it. */
void rec_sorties_draw_bar(int a0, int a1, int a2)
{
    POLY_F4 *p;
    int r, g, b;
    int x0, x1;
    short y;
    u32 m; /* FAKE(var): the 0xFFFFFF mask is a variable set before the colour bytes, where retail loads it */

    if (a2 == 0)
        return;
    r = 0xA0 - a2;
    x0 = 0x68;
    x1 = a2 + 0x68;
    y = a1;

    p = rec_sorties_bars[disp_buf] + rec_sorties_nbars;
    p->x0 = x0;
    p->y0 = a1 - 4;
    p->x1 = x1;
    p->y1 = a1 - 4;
    p->x2 = x0;
    p->y2 = y;
    p->x3 = x1;
    p->y3 = y;
    p->x1 -= 4;

    if (r < 0)
        r = 0;
    g = a2 * 2;
    if (g >= 0x100)
        g = 0xFF;
    b = 0xFF - a2;
    if (b < 0)
        b = 0;
    m = 0xFFFFFF;
    p->r0 = r;
    r >>= 1;
    p->g0 = g;
    g >>= 1;
    p->b0 = b;
    b >>= 1;
    setaddr(p, (getaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 2) & m));
    setaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 2, p);
    rec_sorties_nbars++;

    p = rec_sorties_bars[disp_buf] + rec_sorties_nbars;
    p->x0 = x0;
    p->y0 = y;
    p->x1 = x1;
    p->y1 = y;
    p->x2 = x0;
    p->y2 = a1 + 6;
    p->x3 = x1;
    p->y3 = a1 + 6;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 2, p);
    rec_sorties_nbars++;
}

/* Aircraft page setup: selection and bar growth reset, the ranked list, its
   entries and the panel. */
void rec_sorties_init(void) { rec_sorties_sel = 0; rec_sorties_grow = 0; rec_sorties_collect(); rec_sorties_layout(); rec_sorties_panel_init(); }

/* Collects the valid entries (index, value) of the table selected by
 * rec_kind, sorts them by value, largest first, and stores each value's
 * share of the total, scaled by 10000. */
void rec_sorties_collect(void)
{
    int sum;
    int count;
    int flag;
    int f2;
    int m;
    int n;
    int i;
    int j;
    int off;
    unsigned short u;
    short s;
    RecSortie tmp;
    int pad[2]; /* FAKE(pad): frame size */
    char *tab;
    char *rec;

    sum = 0;
    count = 0;
    flag = rec_kind;
    n = 0x18;
    if (flag == 0)
        n = 0x10;

    i = 0;
    if (n > 0) {
        f2 = flag;
        m = n;
        off = 0;
        tab = (char *)save_slot_rec;
        rec = (char *)save_sys_rec;
        do {
            if (f2 == 0) {
                u = *(unsigned char *)(tab + i + 0x40);
                if (u >= 0xFB)
                    continue;
            } else {
                s = *(short *)(rec + i * 2 + 0x1D0);
                u = *(unsigned short *)(rec + i * 2 + 0x1D0);
                if (s < 0)
                    continue;
            }
            sum += (short)u;
            *(short *)((char *)rec_sorties_list + off) = i;
            *(short *)((char *)rec_sorties_list + off + 2) = u;
            off += 8;
            count++;
        } while (++i < m);
    }

    if (sum == 0)
        sum = 1;

    rec_sorties_count = count;

    for (i = 0; i < rec_sorties_count; i++) {
        for (j = i + 1; j < rec_sorties_count; j++) {
            if (rec_sorties_list[i].val < rec_sorties_list[j].val) {
                tmp = rec_sorties_list[i];
                rec_sorties_list[i] = rec_sorties_list[j];
                rec_sorties_list[j] = tmp;
            }
        }
    }

    n = rec_sorties_count;
    for (i = 0; i < n; i++) {
        rec_sorties_list[i].w = rec_sorties_list[i].val * 10000 / sum;
    }
}

/* Sets up the first panel record at menu_boxes for the Aircraft page. */
void rec_sorties_panel_init(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->state = 3;
    q = menu_boxes;
    p->flags = 7;
    q->kind = 1;
    q->timer = 0;
    q->sx = q->x;
    q->sy = q->y;
    q->sw = q->w;
    q->sh = q->h;
}

/* Sets up the rec_sorties_count 0x2C-byte menu entries at win_recs: the first
   nine in a column at y = 0x30 + 52 * i taking their position from entry 0,
   the rest at the same spacing with fixed size, alternating colour 0x18 and
   0xC, and the table pointer of each picked by rec_sorties_list[i] (through
   menu_ac_types when rec_kind is 0). Entry 0 is selected. */
void rec_sorties_layout(void)
{
    int i;

    win_active = -1;
    for (i = 0; i < rec_sorties_count; i++) {
        win_recs[i].state = 5;
        win_recs[i].mode = 0;
        if (i < 9) {
            Win *base = win_recs;
            Win *p = (Win *)(i * 0x2C + (intptr_t)base);
            p->to_x = 0x20;
            p->to_y = (i * 52 + 0x30);
            p->to_w = 0x48;
            p->to_h = 0x18;
            p->x = p->from_x = base->to_x;
            p->y = p->from_y = base->to_y;
            p->w = p->from_w = base->to_w;
            p->h = p->from_h = base->to_h;
            p->text_mode = 0;
        } else {
            unsigned short t = (i * 52 + 0x30);
            Win *p = EN(i);
            p->to_y = t;
            p->from_y = t;
            p->y = t;
            p->to_x = 0x20;
            p->from_x = 0x20;
            p->x = 0x20;
            p->to_w = 0x48;
            p->from_w = 0x48;
            p->w = 0x48;
            p->to_h = 0x18;
            p->from_h = 0x18;
            p->h = 0x18;
            p->text_mode = 1;
        }
        {
            Win *p = EN(i);
            p->step = 0;
            p->clut = 7;
            p->font_on = 0;
        }
        if (i & 1)
            win_recs[i].text_dx = 0x18;
        else
            win_recs[i].text_dx = 0xC;
        win_recs[i].text_dy = 6;
        {
            Win *p = EN(i);
            p->bright = 0xA;
            p->text_pos = 0;
        }
        if (rec_kind == 0)
            win_recs[i].text = ((char **)menu_obj_names)[((unsigned char *)menu_ac_types)[rec_sorties_list[i].idx]];
        else
            win_recs[i].text = ((char **)menu_obj_names)[rec_sorties_list[i].idx];
    }
    win_recs[0].mode = 1;
    win_count = rec_sorties_count;
}

/* Lays the entries out as a scrolled list and marks entry a as selected. */
void rec_sorties_scroll(int a) {
    int i, n, k;
    Win *p;
    unsigned short x, y, z, w;
    if (rec_sorties_count < 9) {
        k = 0;
    } else {
        n = rec_sorties_count - 8;
        k = a;
        if (n < a) {
            k = n;
        }
    }
    win_active = -1;
    for (i = 0; i < rec_sorties_count; i++) {
        win_recs[i].state = 5;
        p = EN(i);
        x = p->to_x;
        y = p->to_y;
        z = p->to_w;
        w = p->to_h;
        p->to_y = (i - k) * 52 + 0x30;
        p->step = 0;
        p->text_mode = 1;
        p->from_x = x;
        p->x = x;
        p->from_y = y;
        p->y = y;
        p->from_w = z;
        p->w = z;
        p->from_h = w;
        p->h = w;
        if (i == a) {
            p->mode = 1;
        } else {
            p->mode = 0;
        }
    }
    win_count = rec_sorties_count;
}

/* Draws the ranked entries of rec_sorties_list (a bar and an icon each), prints
 * the selected entry's value and its share as a percentage, and steps the
 * selection (rec_sorties_sel) on bits 0x400000 and 0x200000 of pad_repeat. */
void rec_sorties_frame(void)
{
    char buf[16];
    int i;
    int y;
    int c;
    int t;
    int div;
    int k;
    int moved;
    POLY_FT4 *spr;

    if (rec_setup == 1) {
        rec_sorties_init();
        rec_setup = 0;
    }
    div = rec_sorties_list[0].w / 100;
    rec_sorties_nbars = 0;
    menu_font = 2;
    if (div == 0)
        div = 1;
    for (i = 0; i < rec_sorties_count; i++) {
        y = win_recs[i].y + (short)*(unsigned short *)&win_recs[i].h / 2;
        if ((unsigned)y < 0x1E0) {
            c = rec_sorties_list[i].w / div;
            if (rec_sorties_grow < c)
                c = rec_sorties_grow;
            rec_sorties_draw_bar(i, y, c);
            t = (i & 1) * 12 + 0x10;
            if (rec_kind == 0)
                spr = &rec_sorties_icons[disp_buf][(unsigned char)menu_ac_types[rec_sorties_list[i].idx]];
            else
                spr = &rec_sorties_icons[disp_buf][rec_sorties_list[i].idx];
            spr->x0 = t; spr->y0 = y - 0x18;
            spr->x1 = t + 0x18; spr->y1 = y - 0x18;
            spr->x2 = t; spr->y2 = y + 0x18;
            spr->x3 = t + 0x18; spr->y3 = y + 0x18;
            addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], spr);
        }
    }
    if (menu_boxes->state == 0) {
        menu_box_band(menu_boxes, 0, 5);
        menu_box_band(menu_boxes, 1, 8);
        menu_font_clut = -0x174;
        menu_font = 0;
        menu_font_prop = 1;
        menu_print("Sorties Flown", 0xE3, 0x22);
        menu_font_clut = -0x177;
        menu_print("[%]", 0xFC, 0x56);
        menu_font_clut = 0;
        menu_font_prop = 0;
        menu_font = 4;
        fmt_int_right(rec_sorties_list[rec_sorties_sel].val, buf, 8);
        menu_print((char *)buf, 0xE8, 0x3C);
        fmt_int_right(rec_sorties_list[rec_sorties_sel].w, buf, 8);
        for (k = 0; k < 5; k++)
            buf[k] = buf[k + 1];
        buf[4] = '.';
        buf[7] = '%';
        buf[8] = 0;
        for (k = 3; k < 7; k++)
            if (buf[k] == ' ')
                buf[k] = '0';
        menu_print((char *)buf, 0xE8, 0x72);
        menu_font = 2;
    }
    if (win_recs[rec_sorties_sel].state == 1) {
        moved = 0;
        if (pad_repeat & 0x400000) {
            if (rec_sorties_sel < rec_sorties_count - 1) {
                moved = 1;
                rec_sorties_sel = rec_sorties_sel + 1;
                menu_snd_queue |= 1;
            }
        } else if (pad_repeat & 0x200000) {
            if (rec_sorties_sel > 0) {
                moved = 1;
                rec_sorties_sel = rec_sorties_sel - 1;
                menu_snd_queue |= 1;
            }
        }
        if (moved == 1)
            rec_sorties_scroll(rec_sorties_sel);
    }
    if (win_recs[rec_sorties_count - 1].state == 1 || rec_sorties_grow > 0)
        rec_sorties_grow++;
    menu_box_step(menu_boxes);
    if (pad_pressed & 0xA000000) {
        menu_snd_queue |= 4;
        rec_back_to_menu();
    }
}

/* Mission log setup: the first mission in the flown list (save_slot_rec + 0x5C);
   returns -1 and goes back to the menu when there is none. Japan loads the
   mission captions' glyphs anew. */
int rec_log_start(void) {
    int i;
    rec_log_stage = 0;
    for (i = 0; i < 0x15; i++) {
        if (save_slot_rec->stage_mission[i] != 0xFF) {
            rec_log_stage = i;
            break;
        }
    }
    if (i == 0x15) {
        menu_snd_queue |= 0x10;
        rec_page = 0;
        return -1;
    }
    rec_log_mission = save_slot_rec->stage_mission[rec_log_stage];
    rec_log_panel_init();
    rec_log_layout();
    msel_cam_to_point(rec_log_mission);
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    msel_load_mission_captions();
#endif
    return 0;
}

/* Sets up the first record at menu_boxes: type 6, enabled, and copies the
   halfwords at 8..0xE (with 0xA and 0xC cleared) to 0x1C..0x22. */
void rec_log_panel_init(void)
{
    MenuBox *p;
    MenuBox *q;

    p = menu_boxes;
    *(u16 *)p = 6; /* FAKE(expr): a plain halfword store, not a member: it has to stay above the reload of menu_boxes below it, which a member store does not */
    p->state = 1;
    q = menu_boxes;
    q->y = 0;
    q->w = 0;
    q->kind = 1;
    q->tx = 0x30;
    q->ty = 0xC8;
    q->tw = 0x48;
    q->timer = 0;
    q->th = 0x6C;
    q->sx = q->x;
    q->sy = q->y;
    q->sw = q->w;
    q->sh = q->h;
}

/* Fills the twelve menu entries of the list at win_recs: a title, a text
 * entry, and rows whose labels come from the non-zero bytes of a 12-byte
 * record (their values go to rec_log_values), then three fixed strings. */
void rec_log_layout(void)
{
    int i;
    intptr_t k;
    intptr_t off;
    int y;
    int *tbl;
    int *out;
    int n;
    int c;
    char *str;
    char *s;
    unsigned char *dp;
    Win *r;
    Win *q;
    Win *z;

    k = 0;
    tbl = rec_log_values;
    str = menu_mission_targets(rec_log_mission);
    for (i = 11; i >= 0; i--) {
        /* FAKE(expr): rec_log_values[i + 2] through the symbol of entry 13, where the loop starts; through rec_log_values it shares tbl's register and is two instructions longer. The twelve words cleared from entry 2 run two past the end, into snd_voices. */
        rec_log_values_13[i - 11] = 0;
    }
    for (i = 0; i < 12; i++) {
        *((char *)&win_recs[i] + 2) = 3;
        win_recs[i].text_mode = 1;
        if (i == 0) {
            *((char *)&win_recs[0] + 1) = 2;
            *((char *)&win_recs[0] + 0x11) = 0xC;
            z = &win_recs[0];
            *((char *)z + 0x13) = 1;
            z->to_x = 0x15;
            z->from_x = 0x15;
            z->x = 0x15;
            z->from_y = -0x2A;
            z->y = -0x2A;
            z->to_w = 0x113;
            z->from_w = 0x113;
            z->w = 0x113;
            z->to_y = 0x20;
            z->to_h = 0x28;
            z->from_h = 0x28;
            z->h = 0x28;
            r = &win_recs[0];
            *((char *)r + 0x12) = 1;
            win_recs[0].text = ((char **)msel_choice_names)[rec_log_mission];
            win_recs[0].text_dx = 4;
        } else if (i == 1) {
            *((char *)&win_recs[1] + 1) = 1;
            r = &win_recs[1];
            *((char *)r + 0x13) = 0;
            r->from_x = -0x54;
            r->x = -0x54;
            r->to_y = 0x50;
            r->from_y = 0x50;
            r->y = 0x50;
            r->to_x = 0x20;
            r->to_w = 0x64;
            r->from_w = 0x64;
            r->w = 0x64;
            *((char *)&win_recs[1] + 0x10) = 6;
            win_recs[1].text = ((char **)msel_mission_names)[rec_log_mission];
            for (n = 0; ((char *)win_recs[i].text)[n] != 0; n++) {
                if (((char *)win_recs[i].text)[n] == 10) {
                    n = -1;
                    break;
                }
            }
            if (n < 0) {
                win_recs[i].to_h = 0x30;
                win_recs[i].from_h = 0x30;
                win_recs[i].h = 0x30;
                win_recs[i].text_dy = 8;
            } else {
                win_recs[i].to_h = 0x20;
                win_recs[i].from_h = 0x20;
                win_recs[i].h = 0x20;
                win_recs[i].text_dy = 10;
            }
            goto next; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: two backward gotos (full, top) besides the forward ones) */
        full:
            win_recs[i].text_mode = -1;
            goto next;
        } else {
            if (i >= 3) {
                *((char *)&win_recs[i] + 2) = 0;
            }
            *((char *)&win_recs[i] + 1) = 0;
            *((char *)&win_recs[i] + 0x13) = 0;
            *((char *)&win_recs[i] + 0x10) = 6;
            *((char *)&win_recs[i] + 0x11) = 6;
            q = EN(i);
            q->from_x = 0x140;
            q->x = 0x140;
            q->to_x = 0x90;
            q->y = q->from_y = q->to_y = i * 0x1C + 0x18;
            q->to_w = 0x78;
            q->from_w = 0x78;
            q->w = 0x78;
            q->to_h = 0x18;
            q->from_h = 0x18;
            q->h = 0x18;
            if (i < 9) {
                out = &tbl[i];
                r = q;
                s = (char *)(k + (intptr_t)str);
                off = rec_log_stage * 12 + (intptr_t)save_slot_rec + 0xB4;
                dp = (unsigned char *)(k + off);
            top:
                if (k == 12)
                    goto full;
                y = *dp++;
                if (y != 0) {
                    /* FAKE(block): weighted: out is allocated before i */
                    do { *out = y; } while (0);
                    c = *s;
                    if ((unsigned)(c - 0x4B) < 0x11) {
                        r->text = ((char **)menu_target_names)[c - 0x4B];
                    } else if (c < 0x37) {
                        r->text = ((char **)menu_obj_names)[c];
                    } else if ((unsigned)(c - 0x5D) < 3) {
                        r->text = ((char **)menu_target_names)[0x12];
                    } else {
                        r->text_mode = -1;
                    }
                    k++;
                    goto next;
                }
                s++;
                k++;
                goto top;
            }
        }
    next:
        win_recs[i].step = 0;
        win_recs[i].clut = 0;
        win_recs[i].text_pos = 0;
        win_recs[i].bright = 10;
    }
    EN(0)[9].text = (char *)str_ground_tgt;
    EN(0)[10].text = (char *)str_machine_gun;
    EN(0)[11].text = (char *)str_mssl_launcher;
    rec_log_values[9] = save_slot_rec->f9E[rec_log_stage];
    rec_log_values[10] = save_slot_rec->f72[rec_log_stage];
    rec_log_values[11] = save_slot_rec->f88[rec_log_stage];
    win_count = 0xC;
}

/* Mission log page (campaign data): steps through the missions flown with
   left and right, shows the map at the mission, the targets destroyed with
   their counts, the time and the best time. Japan loads the menus' captions'
   glyphs anew on leaving. */
void rec_log_frame(void)
{
    char buf[0x18];
    int flag;
    int i;
    int state;
    int tmp;
    char *buf8;

    flag = 0;
    if (rec_setup == 1) {
        if (rec_log_start() < 0)
            return;
        rec_setup = 0;
        rec_log_leave = 0;
    }

    menu_font = 2;
    if (rec_log_stage < 0x14) {
        if (save_slot_rec->stage_mission[rec_log_stage + 1] < 0x21) {
            menu_draw_arrow(0, 0x130, 0x3C);
            if ((pad_repeat & 0x1000000) && rec_log_leave == 0) {
                flag = 1;
                menu_snd_queue |= 1;
                rec_log_stage = rec_log_stage + 1;
            }
        }
    }

    if (rec_log_stage > 0) {
        if (save_slot_rec->stage_mission[rec_log_stage - 1] != 0xFF) {
            menu_draw_arrow(1, 0x10, 0x3C);
            if ((pad_repeat & 0x800000) &&
                (pad_held & 0x1000000) == 0 &&
                rec_log_leave == 0) {
                flag = 1;
                menu_snd_queue |= 1;
                rec_log_stage = rec_log_stage - 1;
            }
        }
    }

    rec_log_mission = save_slot_rec->stage_mission[rec_log_stage];

    i = 3;
    if (flag == 1)
        msel_cam_to_point(rec_log_mission);

    for (; i < 12; i++) {
        if (*(unsigned char *)(i * 0x2C + (char *)win_recs - 0x2A) == 3) {
            if (win_recs[i - 1].step == 4)
                win_recs[i].state = 3;
        }
    }

    i = 0;
    if (flag == 1) {
        rec_log_layout();
        rec_log_panel_init();
    }

    for (; i < 10; i++) {
        if (rec_log_values[i + 2] > 0) {
            if (win_recs[i + 2].state == 1) {
                fmt_int_right(rec_log_values[i + 2], buf, 4);
                buf[0] = 0x78;
                menu_print((char *)buf, 0x10C, win_recs[i + 2].to_y + 8);
            }
        }
    }

    if (menu_boxes->state == 0 && rec_log_leave == 0) {
        menu_box_band(menu_boxes, 0, 5);
        menu_box_band(menu_boxes, 1, 4);

        menu_font_prop = 1;
        menu_font = 0;
        menu_font_clut = -0x174;
        menu_print("Time", 0x25, 0x9A);

        menu_font_clut = -0x178;
        menu_print("BestTime", 0x1C, 0xCE);

        buf8 = buf + 8;
        menu_font_clut = 0;
        tmp = save_slot_rec->stage_time[rec_log_stage];
        menu_font = 4;
        fmt_mission_time(tmp, buf8);
        menu_print((char *)buf8, 0x1C, 0xB4);

        fmt_mission_time(save_sys_rec->best_time[save_slot_rec->level][rec_log_mission], buf8);
        menu_print((char *)buf8, 0x1C, 0xE8);
    }

    menu_box_step(menu_boxes);
    msel_grid_draw();

    state = rec_log_leave;
    menu_font = 2;

    if (state == 0) {
        if (pad_pressed & 0xA000000) {
            rec_log_leave = 1;
            for (i = 0; i < 12; i++)
                win_recs[i].state = 1;
            menu_boxes->state = 0;
        }
        MENU_CAPTION(((char **)msel_mission_captions)[rec_log_mission]);
    } else if (state == 3) {
        menu_snd_queue |= 4;
#ifdef REGION_JAPAN
        caption_glyphs_clear();
        menu_load_captions();
#endif
        rec_back_to_menu();
    } else {
        rec_log_leave = state + 1;
    }

    menu_draw_bg(0);
    menu_font_prop = 1;
}

/* Called where the Best Time page is set up: empty, but in Japan, which
   loads the mission captions' glyphs anew. */
void rec_times_init(void) {
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    msel_load_mission_captions();
#endif
}

/* Finds the first of 30 entries (in rec_times_order order) with a non-zero count
   in save_sys_rec, moves the first shown entry with the 0x400000/0x200000 bits
   of pad_repeat, then draws the headings, four marker tiles, up to four rows
   of a name and three counts, and two bar tiles offset by rec_times_bump.
   France, Germany and Japan also caption the first shown entry; Japan loads
   the menus' captions' glyphs anew on leaving. */
void rec_times_frame(void)
{
    char buf[20];
    Order30 order = { { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15, 16, 18, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 } };
    int i;
    int c;
    int j;
    int y;
    int w;
    TILE *t;

    i = 0;
    if (rec_setup == 1) {
        for (; i < 30; i++) {
            c = order.c[i];
            if (save_sys_rec->best_time[0][c] > 0 || save_sys_rec->best_time[1][c] > 0 || save_sys_rec->best_time[2][c] > 0) {
                rec_times_top = i;
                break;
            }
        }
        if (i == 30) {
            rec_page = 0;
            menu_snd_queue |= 0x10;
            return;
        }
        rec_times_init();
        rec_setup = 0;
        rec_times_leave = 0;
    }
    win_count = 0;
    if (pad_repeat & 0x400000) {
        for (i = rec_times_top + 1; i < 30; i++) {
            c = order.c[i];
            if (save_sys_rec->best_time[0][c] > 0 || save_sys_rec->best_time[1][c] > 0 || save_sys_rec->best_time[2][c] > 0) {
                rec_times_top = i;
                rec_times_bump += 6;
                menu_snd_queue |= 1;
                break;
            }
        }
    } else if (pad_repeat & 0x200000) {
        for (i = rec_times_top - 1; i >= 0; i--) {
            c = order.c[i];
            if (save_sys_rec->best_time[0][c] > 0 || save_sys_rec->best_time[1][c] > 0 || save_sys_rec->best_time[2][c] > 0) {
                rec_times_top = i;
                rec_times_bump -= 6;
                menu_snd_queue |= 1;
                break;
            }
        }
    }
    if (rec_times_bump > 6)
        rec_times_bump = 6;
    if (rec_times_bump < -6)
        rec_times_bump = -6;
    menu_font = 0;
    menu_font_clut = 0;
    menu_print("CODENAME", 0x16, 0x28);
    menu_print("EASY", 0x56, 0x40);
    menu_print("NORMAL", 0xA2, 0x40);
    menu_print("HARD", 0xEE, 0x40);
    menu_font = 1;
    for (i = 0; i < 4; i++) {
        Short4 xs = { { 0x10, 0x50, 0x9c, 0xe8 } };
        Short4 ys = { { 0x20, 0x38, 0x38, 0x38 } };

        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->x0 = xs.v[i];
        t->y0 = ys.v[i];
        t->w = 4;
        t->h = 0x14;
        t->b0 = 0;
        t->r0 = 0;
        t->g0 = 0x3F;
        t->code &= ~2;
        addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 1, t);
        menu_tile_count++;
    }
    for (j = 0, i = 0; i < 4; i++, j++) {
        int m;

        c = j + rec_times_top;
        if (c >= 30)
            break;
        c = order.c[c];
        if (save_sys_rec->best_time[0][c] <= 0 && save_sys_rec->best_time[1][c] <= 0 && save_sys_rec->best_time[2][c] <= 0) {
            i--;
            continue;
        }
        y = i * 72 + 0x60;
        for (m = 0; m < 20; m++) {
            buf[m] = ((char **)msel_mission_names)[c][m];
            if (buf[m] == '\n')
                buf[m] = ' ';
            if (buf[m] == 0)
                break;
        }
        if (i == 0) {
            menu_font_clut = 0;
            w = menu_print((char *)buf, 0x10, y);
        } else {
            menu_font_clut = 7;
            menu_print((char *)buf, 0x10, y);
        }
        fmt_mission_time(save_sys_rec->best_time[0][c], (u8 *)buf);
        menu_print((char *)buf, 0x50, y + 0x1C);
        fmt_mission_time(save_sys_rec->best_time[1][c], (u8 *)buf);
        menu_print((char *)buf, 0x9C, y + 0x1C);
        fmt_mission_time(save_sys_rec->best_time[2][c], (u8 *)buf);
        menu_print((char *)buf, 0xE8, y + 0x1C);
    }
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0;
    t->y0 = rec_times_bump + 0x74;
    if (rec_times_bump > 0)
        rec_times_bump--;
    else if (rec_times_bump < 0)
        rec_times_bump++;
    t->w = w + 0x14;
    t->h = 2;
    t->b0 = 0;
    t->r0 = 0;
    t->g0 = 0xC0;
    t->code &= ~2;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 1, t);
    menu_tile_count++;
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x50;
    t->y0 = rec_times_bump + 0x90;
    if (rec_times_bump > 0)
        rec_times_bump--;
    else if (rec_times_bump < 0)
        rec_times_bump++;
    t->w = 0xF0;
    t->h = 2;
    t->b0 = 0;
    t->r0 = 0;
    t->g0 = 0xC0;
    t->code &= ~2;
    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 1, t);
    menu_tile_count++;
    menu_font = 2;
    if (rec_times_leave == 0) {
        if (pad_pressed & 0x0A000000)
            rec_times_leave = 1;
#ifdef HAS_CAPTION
        c = order.c[rec_times_top];
        if (save_sys_rec->best_time[0][c] > 0 || save_sys_rec->best_time[1][c] > 0 || save_sys_rec->best_time[2][c] > 0)
            MENU_CAPTION(((char **)msel_mission_captions)[c]);
#endif
    } else if (rec_times_leave == 3) {
        menu_snd_queue |= 4;
#ifdef REGION_JAPAN
        caption_glyphs_clear();
        menu_load_captions();
#endif
        rec_back_to_menu();
    } else
        rec_times_leave++;
    menu_draw_bg(0);
}

/* Back from a data sub-page to the data menu. */
void rec_back_to_menu(void) { rec_panels_reset(); rec_menu_layout(0); rec_page = 0; if (rec_kind) menu_title = 9; else menu_title = 7; }

/* System tab setup: two options, the cursor on the first. */
void msel_system_init(void) {
    msel_tab_new = 0;
    msel_option_count = 2;
    msel_option_cursor = 0;
    msel_system_layout();
}

/* Sets up menu entries 4 and 5 of the 0x2C-byte records at win_recs and
   the two table pointers of the record (second layout). */
void msel_system_layout(void)
{
    int i;

    for (i = 4; i < 6; i++) {
        win_recs[i].state = 5;
        {
            Win *d = EN(i);
            d->font_on = 0;
            d->x = d->from_x = 0xE6;
            d->y = d->from_y = 0x28;
            d->from_w = d->w = 0x3C;
            d->from_h = d->h = 0x28;
            d->to_x = 0xC8;
            d->to_w = 0x5A;
            d->to_h = 0x28;
            d->step = 0;
            d->clut = 7;
        }
        {
            Win *e = EN(i);
            e->text_dx = e->text_dy = 0xC;
        }
        {
            Win *e = EN(i);
            e->bright = 0xA;
            e->text_mode = 0;
            e->text_pos = 0;
        }
    }
    win_recs[4].to_y = 0x64;
    win_recs[5].to_y = 0xA0;
    win_recs[4].text = (char *)"Save";
    win_recs[5].text = (char *)str_title_screen;
}

/* The save screen's captions (where the release has captions), its card check message and the difficulty names of its rows. */
#if defined(REGION_FRA)
char *save_captions[11] = {
    "Aucune donn\351e trouv\351e",
    "Enregistrer ce fichier ?",
    "Enregistrement en cours. \nNe retirez pas la carte m\351moire \net n'\351teignez pas !",
    "Charger ces donn\351es ?",
    "Acc\350s \340 la carte m\351moire en cours. \nNe retirez pas la carte m\351moire \net n'\351teignez pas !",
    "Continuer la partie ?",
    "S\351lectionnez le fichier \340 charger",
    "S\351lectionnez le fichier \340 enregistrer",
    "Remplacer l'ancien fichier ?",
    "Formater la carte m\351moire ?",
    "Formatage en cours. \nNe retirez pas la carte m\351moire \net n'\351teignez pas !",
}; /* captions of the save screen (France, Germany, Japan): 0 for a record with no play time, 1-5 its states, 8-10 overwrite and format */
#elif defined(REGION_GER)
char *save_captions[11] = {
    "Keine Daten gefunden",
    "Datei speichern?",
    "Speicherung. \nNicht ausschalten, \n@@und nicht die Memory Card entfernen !",
    "Daten laden?",
    "Zugriff auf Memory Card. \nNicht ausschalten, \n@@und nicht die Memory Card entfernen !",
    "Spiel fortsetzen?",
    "Zu ladende Datei ausw\344hlen",
    "Zu speichernde Datei ausw\344hlen",
    "Alte Datei \374berschreiben?",
    "Memory Card formatieren?",
    "Formatierung. \nNicht ausschalten, \n@@und nicht die Memory Card entfernen!",
}; /* captions of the save screen (France, Germany, Japan): 0 for a record with no play time, 1-5 its states, 8-10 overwrite and format */
#elif defined(REGION_JAPAN)
char *save_captions[11] = {
    "\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Z\201[\203u\202\265\202\334\202\267\202\251\201H",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Z\201[\203u\222\206\202\305\202\267\201B",
    "\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B",
    "\202\261\202\314\202\334\202\334\203Q\201[\203\200\202\360\221\261\202\257\202\334\202\267\202\251\201H",
    "\203\215\201[\203h\202\267\202\351\203f\201[\203^\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    "\203Z\201[\203u\202\267\202\351\203f\201[\203^\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\217\343\217\221\202\253\202\265\202\334\202\267\202\251\201H",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\217\211\212\372\211\273\202\265\202\334\202\267\202\251\201H",
    "\217\211\212\372\211\273\222\206\202\305\202\267\201B",
}; /* captions of the save screen (France, Germany, Japan): 0 for a record with no play time, 1-5 its states, 8-10 overwrite and format */
#endif
char str_card_checking[68] = "Now Checking.\nDo not turn power off,\n    or remove Memory card !";
char *save_menu_levels[3] = {
    "EASY",
    "NORMAL",
    "HARD",
};

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the save screen's captions, a status word's and
   the save statuses'. */
void save_load_captions(void)
{
    int i;

    for (i = 0; i < 0xB; i++)
        caption_glyphs_load(save_captions[i]);
    caption_glyphs_load("\201@\202\360\203N\203\212\203A");
    save_load_status_captions();
}
#endif

/* System tab: Save opens the save screen (state 7); Title Screen goes back
   to the title (sys_next_mode = 2). */
void msel_system_frame(void) {
    unsigned char c;
    int pad[22]; /* FAKE(pad): frame size */

    if (msel_tab_new == 1) {
        msel_system_init();
    }
    msel_option_input();
    win_count = 6;
    MENU_CAPTION(msel_captions[4 + msel_option_cursor]);
    if (pad_pressed & 0x6000000) {
        c = msel_option_cursor;
        if (c == 0) {
            msel_state = 7;
            save_menu_restart = 1;
            menu_snd_queue |= 2;
        } else if (c == 1) {
            snd_play(2, 0x54, 0x54);
            game_state->flags &= ~0x400;
            sys_mode_done = c;
            sys_next_mode = 2;
            save_sys_rec->flags &= ~0x400;
        }
    }
}

/* Save screen setup: the slot cursor from the last slot used (byte 0x216 of
   save_sys_rec), state and counter cleared. */
void save_menu_init(void) { SaveSys *p = save_sys_rec; menu_title = -1; save_menu_slot = p->menu_slot; if ((unsigned)save_menu_slot >= 8) save_menu_slot = 0; D_800B7D50 = 0; save_menu_state = 0; save_menu_timer = 0; }

/* Sets up the eight slot entries of the save screen; each shows its slot's
   time (fmt_play_time into save_menu_times) or "NONE". */
void save_menu_layout(void)
{
    int i;
    int x;
    intptr_t y;
    int z;
    int w;
    intptr_t b;
    intptr_t b2;
    intptr_t b3;
    intptr_t b4;
    short t;
    int v;
    char *p2;
    char *q;

    i = 0;
    x = 0x40;
    y = 0;
    z = 0;
    w = 0x1390;
    win_active = 0;

    for (; i < 8; i++) {
        p2 = (char *)game_state;

        ((Win *)(y + (intptr_t)win_recs))->state = 3;
        ((Win *)(y + (intptr_t)win_recs))->mode = 0;
        ((Win *)(y + (intptr_t)win_recs))->style = 0;

        b = (intptr_t)win_recs;
        ((Win *)(y + b))->to_x = 0x10;
        ((Win *)(y + b))->to_y = x;
        ((Win *)(y + b))->to_w = 0x48;
        ((Win *)(y + b))->to_h = 0x1C;

        t = ((Win *)b)->to_x;
        ((Win *)(y + b))->from_x = t;
        ((Win *)(y + b))->x = t;
        t = ((Win *)b)->to_y;
        ((Win *)(y + b))->from_y = t;
        ((Win *)(y + b))->y = t;
        t = ((Win *)b)->to_w;
        ((Win *)(y + b))->from_w = t;
        ((Win *)(y + b))->w = t;
        t = ((Win *)b)->to_h;
        ((Win *)(y + b))->from_h = t;
        ((Win *)(y + b))->h = t;

        ((Win *)(y + b))->font_on = 0;
        ((Win *)(y + b))->text_mode = 0;
        ((Win *)(y + b))->step = 0;

        b2 = (intptr_t)win_recs;
        ((Win *)(y + b2))->text_dx = 0xC;
        ((Win *)(y + b2))->clut = 7;

        b3 = (intptr_t)win_recs;
        ((Win *)(y + b3))->text_dy = 9;

        b4 = (intptr_t)win_recs;
        ((Win *)(y + b4))->text_pos = 0;
        ((Win *)(y + b4))->bright = 0xA;

        p2 += w;
        v = *(int *)(p2 + 0x1BC);
        if (v == 0) {
            ((Win *)(y + (intptr_t)win_recs))->text = (char *)"NONE";
        } else {
            q = save_menu_times + z;
            fmt_play_time(v, q);
            ((Win *)(y + (intptr_t)win_recs))->text = (char *)q;
        }

        x += 0x24;
        y += 0x2C;
        z += 0xC;
        w += 0x21C;
    }

    win_count = 8;
}

/* Save screen from the System tab. */
void save_menu_save(void) { save_menu_run(1); }

/* Load screen (from the title); a is 1 on the call that starts it. */
int save_menu_load(int a) {
    if (a == 1) {
        save_menu_restart = a;
    }
    save_menu_run(0);
}

/* Save or load screen (mode 1 or 0), stepped once per frame (state in
 * save_menu_state): reads the memory card, lists the slots, confirms, saves or
 * loads, offers to format; draws the bottom TILE bar and returns 0, 1 or 2.
 * Japan draws no bar and loads the screens' caption glyphs on entry and
 * on leaving. */
#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
int save_menu_run(int mode)
{
    int flag = 0;
    int ret = 0;
    int arg = 0;
    int v;
    TILE *t;

    if (save_menu_restart == 1) {
        save_menu_init();
        save_menu_restart = 0;
    }
    switch (save_menu_state) {
    case 0:
        if (save_menu_timer < 4) {
            win_count = 0;
            menu_draw_bg(arg);
            save_menu_timer++;
            return ret;
        }
        menu_print((char *)str_card_checking, 0x3C, 0xB4);
#ifdef REGION_JAPAN
        caption_glyphs_clear();
        save_load_captions();
        msel_load_mission_captions();
#endif
        save_menu_timer = 0;
        save_menu_state = 1;
        break;
    case 1:
        if (save_menu_timer < 4) {
            MENU_CAPTION(save_captions[4]);
            menu_print((char *)str_card_checking, 0x3C, 0xB4);
            menu_draw_bg(arg);
            save_menu_timer++;
            return ret;
        }
        flag = save_read_card();
        save_menu_status = flag;
        if (mode == 1 && flag == 7) {
            save_menu_status = save_check_space();
            if (save_menu_status == 4) {
                save_menu_state = flag;
                save_menu_timer = 0;
                break;
            }
            save_sys_init_both();
            save_slot_init_all();
            save_menu_status = 0;
        }
        if (save_menu_status == 0) {
            save_menu_state = 2;
            save_menu_layout();
            break;
        }
        save_menu_state = 7;
        save_menu_timer = 0;
        return ret;
    case 2:
        if (mode == 0) {
            menu_title = 0x10;
        } else if (mode == 1) {
            menu_title = 0xB;
        }
        menu_font = 2;
        if (win_recs[7].state != 1) {
            menu_draw_bg(arg);
            save_menu_timer = 0;
            return ret;
        }
        save_menu_state = 3;
        break;
    case 3:
        if (pad_repeat & 0x400000) {
            snd_play(0, 0x54, 0x54);
            flag = 1;
            save_menu_slot++;
        } else if (pad_repeat & 0x200000) {
            snd_play(0, 0x54, 0x54);
            flag = 1;
            save_menu_slot--;
        }
        if (save_menu_slot == 8) {
            save_menu_slot = 0;
        }
        if (save_menu_slot < 0) {
            save_menu_slot = 7;
        }
        save_menu_draw_list();
        if (save_menu_timer >= 4 && (frame_counter & 0x3F) == 0) {
            save_menu_status = save_check_card();
            if (save_menu_status != 0) {
                save_menu_state = 7;
                save_menu_timer = 0;
                return ret;
            }
        } else {
            save_menu_timer++;
        }
        if (pad_pressed & 0x8000000) {
            if (mode == 0) {
                snd_play(2, 0x54, 0x54);
            }
            ret = 2;
            save_menu_state = 0xA;
            save_menu_timer = 0;
        } else if (pad_pressed & 0x6000000) {
            if (mode == 0 && *(int *)((char *)game_state + (v = save_menu_slot * 0x21C) + 0x154C) == 0) {
                snd_play(4, 0x54, 0x54);
            } else {
                snd_play(1, 0x54, 0x54);
                save_menu_state = 4;
                save_menu_timer = 0;
            }
        }
        if (flag == 1) {
            save_menu_timer = 0;
        }
        break;
    case 4:
        if (save_menu_timer < 3) {
            save_menu_draw_list();
            save_menu_timer++;
            break;
        }
        menu_draw_confirm(mode);
        arg = -1;
        if (mode == 0) {
            MENU_CAPTION(save_captions[3]);
        } else if (*(int *)((char *)game_state + (v = save_menu_slot * 0x21C) + 0x154C) == 0) {
            MENU_CAPTION(save_captions[1]);
        } else {
            MENU_CAPTION(save_captions[8]);
        }
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            v = 3;
        } else if (pad_pressed & 0x2000000) {
            snd_play(1, 0x54, 0x54);
            v = 5;
        } else {
            break;
        }
        save_menu_state = v;
        save_menu_timer = 0;
        break;
    case 5:
        if (mode != 0)
            MENU_CAPTION(save_captions[2]);
        menu_draw_confirm(mode);
        arg = -1;
        if (save_menu_timer < 6) {
            save_menu_timer++;
            break;
        }
        if (mode == 0) {
            save_menu_status = save_load_slot(save_menu_slot);
            save_menu_timer = 0;
            if (save_menu_status != 0) {
                goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; NEXT_STATE(7); break and save_menu_draw_list(); break copied in place give retail's blocks but the extra arg = 0 copies lift arg above the constant in s1 (s1/s2 swapped)) */
            }
            save_apply_settings();
            ret = 2;
            game_state->flags &= ~0x3400;
            save_sys_rec->menu_slot = save_menu_slot;
            save_menu_state = 0xA;
        } else if (mode == 1) {
            save_menu_status = save_write_slot(save_menu_slot);
            save_menu_timer = 0;
            if (save_menu_status != 0) {
                goto fail;
            }
            save_menu_state = 6;
        }
        break;
    case 6:
        if (save_menu_timer < 4) {
            save_menu_timer++;
            goto idle;
        }
        menu_draw_confirm(mode);
        arg = -1;
        MENU_CAPTION(save_captions[5]);
        if (pad_pressed & 0x6000000) {
            ret = 1;
            snd_play(1, 0x54, 0x54);
        } else if (pad_pressed & 0x8000000) {
            /* FAKE(block): identical arms; the doubled branch moves the
               register allocation to retail's, no other form matched */
            if (mode) {
                snd_play(2, 0x54, 0x54);
                sys_mode_done = 1;
                sys_next_mode = 2;
            } else {
                snd_play(2, 0x54, 0x54);
                sys_mode_done = 1;
                sys_next_mode = 2;
            }
        }
        break;
    case 7:
        if (save_menu_timer >= 4) {
            flag = save_menu_status;
            if (flag == 1 && save_check_card() != flag) {
                save_menu_restart = flag;
            }
        }
        flag = 1;
        win_count = 0;
        menu_font_clut = 0;
        menu_font = flag;
        menu_font_prop = flag;
        save_menu_timer++;
        save_draw_status(save_menu_status);
        menu_font = 2;
        menu_print("PRESS ANY BUTTON", 0x50, 0x118);
        if (pad_pressed & 0x0E000000) {
            if (save_menu_status == 2 && mode == flag) {
                snd_play(1, 0x54, 0x54);
                save_menu_state = 8;
                break;
            }
            if (mode == 0) {
                snd_play(2, 0x54, 0x54);
            }
            save_menu_state = 0xA;
            ret = 2;
            break;
        }
        menu_draw_bg(arg);
        return ret;
    case 8:
        menu_draw_confirm(mode);
        arg = -1;
        MENU_CAPTION(save_captions[9]);
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            save_menu_state = 0xA;
            ret = 2;
        } else if (pad_pressed & 0x2000000) {
            save_menu_state = 9;
            save_menu_timer = 0;
            snd_play(1, 0x54, 0x54);
        }
        break;
    case 9:
        arg = -1;
        MENU_CAPTION(save_captions[10]);
        menu_draw_confirm(mode);
        if (save_menu_timer < 4) {
            save_menu_timer++;
            break;
        }
        save_menu_status = save_format_card();
        save_menu_timer = 0;
        if (save_menu_status == 0) {
            NEXT_STATE(0);
        } else {
        fail:
            NEXT_STATE(7);
        }
        break;
    case 10:
        arg = 0;
        if (save_menu_status == 0) {
        idle:
            save_menu_draw_list();
        }
        break;
    }
    menu_draw_bg(arg);
#ifndef REGION_JAPAN
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0;
    t->y0 = 0x198;
    t->w = 0x140;
    t->h = 0x47;
    t->b0 = 0; t->g0 = 0; t->r0 = 0;
    t->code &= ~2;
    addPrim(OT(2), t);
    menu_tile_count++;
#endif
    if (ret > 0) {
        if (mode == 1) {
            msel_state = 4;
#ifdef REGION_JAPAN
            caption_glyphs_clear();
            menu_load_captions();
#endif
            msel_reenter();
        } else if (mode == 0) {
#ifdef REGION_JAPAN
            caption_glyphs_clear();
            opt_load_captions();
#endif
            title_back_to_top();
        }
        if (ret == 2) {
            ret = 0;
        }
    }
    return ret;
}
#else
int save_menu_run(int mode)
{
    int flag = 0;
    int ret = 0;
    int arg = 0;
    int one;
    int v;
    TILE *t;

    if (save_menu_restart == 1) {
        save_menu_init();
        save_menu_restart = 0;
    }
    switch (save_menu_state) {
    case 0:
        if (save_menu_timer < 4) {
            win_count = 0;
            menu_draw_bg(arg);
            save_menu_timer++;
            return ret;
        }
        menu_print((char *)str_card_checking, 0x3C, 0xB4);
        save_menu_timer = 0;
        save_menu_state = 1;
        break;
    case 1:
        if (save_menu_timer < 4) {
            menu_print((char *)str_card_checking, 0x3C, 0xB4);
            menu_draw_bg(arg);
            save_menu_timer++;
            return ret;
        }
        flag = save_read_card();
        save_menu_status = flag;
        if (mode == 1 && flag == 7) {
            save_menu_status = save_check_space();
            if (save_menu_status == 4) {
                save_menu_state = flag;
                save_menu_timer = 0;
                break;
            }
            save_sys_init_both();
            save_slot_init_all();
            save_menu_status = 0;
        }
        if (save_menu_status == 0) {
            save_menu_state = 2;
            save_menu_layout();
            break;
        }
        save_menu_state = 7;
        save_menu_timer = 0;
        return ret;
    case 2:
        if (mode == 0) {
            menu_title = 0x10;
        } else if (mode == 1) {
            menu_title = 0xB;
        }
        menu_font = 2;
        if (win_recs[7].state != 1) {
            menu_draw_bg(arg);
            save_menu_timer = 0;
            return ret;
        }
        save_menu_state = 3;
        break;
    case 3:
        if (pad_repeat & 0x400000) {
            snd_play(0, 0x54, 0x54);
            flag = 1;
            save_menu_slot++;
        } else if (pad_repeat & 0x200000) {
            snd_play(0, 0x54, 0x54);
            flag = 1;
            save_menu_slot--;
        }
        if (save_menu_slot == 8) {
            save_menu_slot = 0;
        }
        if (save_menu_slot < 0) {
            save_menu_slot = 7;
        }
        save_menu_draw_list();
        if (save_menu_timer >= 4 && (frame_counter & 0x3F) == 0) {
            save_menu_status = save_check_card();
            if (save_menu_status != 0) {
                save_menu_state = 7;
                save_menu_timer = 0;
                return ret;
            }
        } else {
            save_menu_timer++;
        }
        if (pad_pressed & 0x8000000) {
            if (mode == 0) {
                snd_play(2, 0x54, 0x54);
            }
            ret = 2;
            save_menu_state = 0xA;
            save_menu_timer = 0;
        } else if (pad_pressed & 0x6000000) {
            if (mode == 0 && *(int *)((char *)game_state + (v = save_menu_slot * 0x21C) + 0x154C) == 0) {
                snd_play(4, 0x54, 0x54);
            } else {
                snd_play(1, 0x54, 0x54);
                save_menu_state = 4;
                save_menu_timer = 0;
            }
        }
        if (flag == 1) {
            save_menu_timer = 0;
        }
        break;
    case 4:
        if (save_menu_timer < 3) {
            save_menu_draw_list();
            save_menu_timer++;
            break;
        }
        menu_draw_confirm(mode);
        flag = 1;
        menu_font = 1;
        arg = -1;
        if (mode == 0) {
            menu_print("Load this file ?", 0x10, 0x1A0);
        } else if (*(int *)((char *)game_state + (v = save_menu_slot * 0x21C) + 0x154C) == 0) {
            menu_print("Save this file ?", 0x40, 0x1A0);
        } else if (frame_counter & 0x18) {
            menu_font_clut = 5;
            menu_print("Overwrite old file ?", 0x40, 0x1A0);
            menu_font_clut = flag;
        }
        menu_font = 2;
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            v = 3;
        } else if (pad_pressed & 0x2000000) {
            snd_play(1, 0x54, 0x54);
            v = 5;
        } else {
            break;
        }
        save_menu_state = v;
        save_menu_timer = 0;
        break;
    case 5:
        menu_font = one = 1;
        menu_print("Now accessing Memory card.", 0x40, 0x1A0);
        menu_print("Do not turn power off, or remove Memory card!", 0x20, 0x1B8);
        menu_draw_confirm(mode);
        arg = -1;
        if (save_menu_timer < 6) {
            save_menu_timer++;
            break;
        }
        if (mode == 0) {
            save_menu_status = save_load_slot(save_menu_slot);
            save_menu_timer = 0;
            if (save_menu_status != 0) {
                goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; NEXT_STATE(7); break and save_menu_draw_list(); break copied in place give retail's blocks but the extra arg = 0 copies lift arg above the constant in s1 (s1/s2 swapped)) */
            }
            save_apply_settings();
            ret = 2;
            game_state->flags &= ~0x3400;
            save_sys_rec->menu_slot = save_menu_slot;
            save_menu_state = 0xA;
        } else if (mode == one) {
            save_menu_status = save_write_slot(save_menu_slot);
            save_menu_timer = 0;
            if (save_menu_status != 0) {
                goto fail;
            }
            save_menu_state = 6;
        }
        break;
    case 6:
        if (save_menu_timer < 4) {
            save_menu_timer++;
            goto idle;
        }
        menu_draw_confirm(mode);
        arg = -1;
        if (pad_pressed & 0x6000000) {
            ret = 1;
            snd_play(1, 0x54, 0x54);
        } else if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            sys_mode_done = 1;
            sys_next_mode = 2;
        }
        break;
    case 7:
        if (save_menu_timer >= 4) {
            flag = save_menu_status;
            if (flag == 1 && save_check_card() != flag) {
                save_menu_restart = flag;
            }
        }
        flag = 1;
        win_count = 0;
        menu_font_clut = 0;
        menu_font = flag;
        menu_font_prop = flag;
        save_menu_timer++;
        save_draw_status(save_menu_status);
        menu_font = 2;
        menu_print("PRESS ANY BUTTON", 0x50, 0x118);
#ifdef REGION_EUROPE
        if (pad_pressed & 0x0E000000) {
#else
        if (pad_raw_pressed & 0x8F0) {
#endif
            if (save_menu_status == 2 && mode == flag) {
                snd_play(1, 0x54, 0x54);
                save_menu_state = 8;
                break;
            }
            if (mode == 0) {
                snd_play(2, 0x54, 0x54);
            }
            save_menu_state = 0xA;
            ret = 2;
            break;
        }
        menu_draw_bg(arg);
        return ret;
    case 8:
        menu_draw_confirm(mode);
        arg = -1;
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            save_menu_state = 0xA;
            ret = 2;
        } else if (pad_pressed & 0x2000000) {
            save_menu_state = 9;
            save_menu_timer = 0;
            snd_play(1, 0x54, 0x54);
        }
        break;
    case 9:
        menu_font = 1;
        menu_print("Now formatting.", 0x10, 0x1A0);
        menu_print("Do not turn power off, or remove Memory card !", 0x20, 0x1B8);
        menu_draw_confirm(mode);
        arg = -1;
        if (save_menu_timer < 4) {
            save_menu_timer++;
            break;
        }
        save_menu_status = save_format_card();
        save_menu_timer = 0;
        if (save_menu_status == 0) {
            NEXT_STATE(0);
        } else {
        fail:
            NEXT_STATE(7);
        }
        break;
    case 10:
        arg = 0;
        if (save_menu_status == 0) {
        idle:
            save_menu_draw_list();
        }
        break;
    }
    menu_draw_bg(arg);
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0;
    t->y0 = 0x198;
    t->w = 0x140;
    t->h = 0x47;
    t->b0 = 0; t->g0 = 0; t->r0 = 0;
    t->code &= ~2;
    addPrim(OT(2), t);
    menu_tile_count++;
    if (ret > 0) {
        if (mode == 1) {
            msel_state = 4;
            msel_reenter();
        } else if (mode == 0) {
            title_back_to_top();
        }
        if (ret == 2) {
            ret = 0;
        }
    }
    return ret;
}
#endif

/* Draws the eight-row menu screen: the header texts and four column tiles,
   the rows through save_menu_draw_row (the row save_menu_slot selected, its record's
   byte 1 set to 2), a footer tile and the footer texts (the second chosen by
   bit 0 of the word at game_state + 0x1248). */
void save_menu_draw_list(void)
{
    int pos[4] = { 0x20, 0x64, 0xb0, 0xe8 };
    int i;
    TILE *t;
    int j;

    menu_font = 0;
    menu_font_clut = 0;
    menu_font_prop = 1;

    menu_print("TIME", 0x20, 0x24);
    menu_print("CLEARED", 0x64, 0x18);
    menu_print("MISSION", 0x64, 0x28);
    menu_print("CREDIT", 0xB0, 0x24);
    menu_print("LEVEL", 0xE8, 0x24);

    i = 0;
    j = 0;
    do {
        i++;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->code &= 0xFD;
        t->x0 = pos[j] - 6;
        t->y0 = 0x14;
        t->w = 4;
        t->h = 0x20;
        t->r0 = 0;
        t->g0 = 0x3C;
        t->b0 = 0;
        addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, t);
        menu_tile_count++;
        j++;
    } while (i < 4);

    menu_font = 2;

    for (i = 0; i < 8; i++) {
        save_menu_draw_row(i, 0x48 + i * 0x24, i == save_menu_slot);
        if (i == save_menu_slot)
            win_recs[i].mode = 2;
        else
            win_recs[i].mode = 0;
    }

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x1A;
    t->y0 = 0x168;
    t->w = 4;
    t->h = 0x20;
    t->r0 = 0;
    t->g0 = 0x3C;
    t->b0 = 0;
    t->code &= 0xFD;

    menu_font_clut = 0;
    menu_font_prop = 1;
#ifndef REGION_JAPAN
    menu_font = 2;
#endif

    addPrim(((Disp8008 *)disp_cur_slot)->ot[disp_buf] + 2, t);
    menu_tile_count++;

    menu_print("KEY MODE : ", 0x20, 0x176);

    if (game_state->file.sys.pad_mode & 1)
        menu_print("NOVICE", 0x5A, 0x176);
    else
        menu_print("EXPERT", 0x5A, 0x176);
}

/* Prints two numbers and a table string for record arg0 at height arg1,
   and for the record save_menu_slot selects one or two more strings
   (France, Germany and Japan: one caption). An int function with no return
   value: retail keeps v0 live at the end. */
#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
int save_menu_draw_row(int arg0, int arg1, int arg2)
{
#ifdef REGION_JAPAN
    char buf[0x28];
#else
    char buf[0x60];
#endif
    SaveSlot *s;
    char *str;

    menu_font = 2;
    s = &game_state->file.slot[arg0];

    if (arg2 == 1)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;

    menu_font_prop = 0;
    fmt_int_right(s->stage, buf, 5);
    menu_print((char *)buf, 0x64, arg1);
    fmt_int_right(s->money, buf, 9);
    menu_print((char *)buf, 0x98, arg1);

    if (s->level >= 3)
        s->level = 2;
    menu_print(save_menu_levels[s->level], 0xE8, arg1);

#ifdef REGION_JAPAN
    if (arg0 == save_menu_slot) {
#else
    if (arg0 == save_menu_slot && save_menu_state != 10) {
#endif
        unsigned char idx = s->stage;
        if (idx != 0) {
            unsigned char c = s->stage_mission[idx - 1];
            if (c != 0xFF) {
                strcpy(buf, ((char **)msel_mission_captions)[c]);
                strcat(buf, USA_FRA_GER_JPN("", "\n@@termin\351e.", "\n@@erfolgreich abgeschlossen.",
                                            "\201@\202\360\203N\203\212\203A"));
                str = buf;
            } else {
                str = ((char **)msel_mission_captions)[b83e8];
            }
        } else {
            if (s->play_time == 0)
                str = save_captions[0];
            else
                str = ((char **)msel_mission_captions)[0];
        }
        MENU_CAPTION(str);
    }
}
#else
int save_menu_draw_row(int arg0, int arg1, int arg2)
{
    char buf[0x40];
    SaveSlot *s;

    menu_font = 2;
    s = &game_state->file.slot[arg0];

    if (arg2 == 1)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;

    menu_font_prop = 0;
    fmt_int_right(s->stage, buf, 5);
    menu_print((char *)buf, 0x64, arg1);
    fmt_int_right(s->money, buf, 9);
    menu_print((char *)buf, 0x98, arg1);

    if (s->level >= 3)
        s->level = 2;
    menu_print(save_menu_levels[s->level], 0xE8, arg1);

    menu_font_prop = 1;
    menu_font = 1;

    if (arg0 == save_menu_slot) {
        unsigned char idx = s->stage;
        if (idx != 0) {
            unsigned char c = s->stage_mission[idx - 1];
            if (c != 0xFF) {
                menu_print("CLEARED :", 0x10, 0x1A0);
                menu_print(((char **)msel_choice_names)[c], 0x20, 0x1B8);
            } else {
                menu_print(((char **)msel_choice_names)[b83e8], 0x10, 0x1A0);
            }
        } else {
            if (s->play_time == 0)
                menu_print("No Data", 0x10, 0x1A0);
            else
                menu_print(((char **)msel_choice_names)[0], 0x10, 0x1A0);
        }
    }

    menu_font_prop = 0;
}
#endif

/* The confirmation box's small strings: variables of the small data, in
   this order there. */
char str_confirm_buy[] = "BUY ?";
char str_confirm_sell[] = "SELL ?";
char str_confirm_yes[] = USA_FRA_GER("YES:", "OUI@:", "JA@@:");
char str_confirm_start[] = "START";
char str_confirm_button[] = "Button";
char str_confirm_no[] = USA_FRA_GER("NO  :", "NON@:", "NEIN@:");

/* Draws the confirmation box: the question (BUY ?/SELL ? for the shop, mode
   3, else by the save screen's state) over the two button lines. Europe
   shows button icons 2 and 4 where USA shows 4 and 5. */
void menu_draw_confirm(int arg0)
{
    int s0;
    char *sel;
    int i;
    int w;
    TILE *p;

    menu_font_clut = -0x176;
    menu_font = 2;
    menu_font_prop = 1;
    s0 = 0;

    if (arg0 == 3) {
        sel = str_confirm_sell;
        if (shop_mode == 0)
            sel = str_confirm_buy;
        menu_print(sel, 0x8C, 0xC8);
        s0 = 1;
    } else if (save_menu_state == 6) {
        menu_print("CONTINUE ?", 0x8C, 0xC8);
        s0 = 1;
    } else if ((unsigned)(save_menu_state - 8) < 2) {
        menu_print("Format Memory card ?", 0x70, 0xC8);
    } else if (arg0 == 1) {
        menu_print("SAVE OK ?", 0x8C, 0xC8);
    } else {
        menu_print("LOAD OK ?", 0x8C, 0xC8);
    }

    menu_print((char *)str_confirm_yes, 0x78, 0xF0);

    if (s0 == 0) {
        menu_print((char *)str_confirm_start, 0x98, 0xF0);
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    } else if (pad_type == 2) {
        menu_draw_button(8, 0, 0xA0, 0xEC);
    } else {
        menu_draw_button(2, 0, 0xA0, 0xEC);
    }
#else
    } else {
        menu_draw_button((pad_type == 2) ? 8 : 4, 0, 0xA0, 0xEC);
    }
#endif

    menu_print((char *)str_confirm_button, 0xC4, 0xF0);
    menu_print((char *)str_confirm_no, 0x78, 0x10C);
    menu_draw_button((pad_type == 2) ? 9 : USA_EUR_JPN(5, 4), 0, 0xA0, 0x108);
    menu_print((char *)str_confirm_button, 0xC4, 0x10C);

    for (i = 0; i < 2; i++) {
        p = menu_tile_prims[disp_buf] + menu_tile_count;
        p->x0 = 0x64 + i * 2;
        p->y0 = 0xB8 + i * 4;
        p->w = 0x8C - i * 4;
        p->h = 0x88 - i * 8;
        p->r0 = 0xA0;
        p->g0 = 0xC0;
        p->b0 = 0xA0;
        p->code |= 2;
        addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 1, p);
        menu_tile_count++;
    }

    menu_font_clut = 0;
}
