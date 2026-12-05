#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#ifdef REGION_USA /* REGION(data): defined for USA only; the other releases differ here and keep the range as assembly */
/* 616E4's .data, 0x800AE958-0x800AE97C. */
extern char D_800B72CC[];
extern char D_800B7478[];
extern char D_800B7480[];
extern char D_800B7488[];
extern char gamecfg_str_hud_unit[];
extern char gamecfg_str_music_level[];
extern char gamecfg_str_se_level[];
extern char gamecfg_str_sound_mode[];
extern char gamecfg_str_target_view[];
int gamecfg_labels[9] = {
    (int)D_800B72CC,
    (int)D_800B7488,
    (int)gamecfg_str_hud_unit,
    (int)D_800B7480,
    (int)D_800B7478,
    (int)gamecfg_str_target_view,
    (int)gamecfg_str_sound_mode,
    (int)gamecfg_str_se_level,
    (int)gamecfg_str_music_level,
};
#else
extern int gamecfg_labels[];
#endif

/* GAME CONFIG row a at y d: prints its label from gamecfg_labels (highlighted
   when gamecfg_cursor is a) and the two choices e and f, lighting e when
   the setting b equals c, else f. */
void gamecfg_draw_choice(int a, int b, int c, int d, int e, int f) {
    menu_font_clut = 7;
    if (gamecfg_cursor == a) menu_font_clut = 0;
    menu_print(gamecfg_labels[a], 0x20, d);
    if (b == c) {
        menu_font_clut = 0;
        menu_print(e, 0x80, d);
        menu_font_clut = 7;
        menu_print(f, 0xDC, d);
    } else {
        menu_font_clut = 7;
        menu_print(e, 0x80, d);
        menu_font_clut = 0;
        menu_print(f, 0xDC, d);
    }
}

/* Allocates the two buffers of ten POLY_F4 (gamecfg_bar_quads) that
   gamecfg_draw_volume draws the volume bars with. */
void gamecfg_init_bars(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        gamecfg_bar_quads[j] = (POLY_F4 *)sys_heap_alloc(0xF0);
        for (i = 0; i < 10; i++) {
            SetPolyF4(gamecfg_bar_quads[j] + i);
        }
    }
}

#define OT(i) (*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + (i))

/* GAME CONFIG volume row (7: sound effects, 8: CD music, from the callers):
   passes row a0's entry of gamecfg_labels to menu_print at (0x20, a2) and
   adds five flat quads to this frame's list: a box a1 wide from x 0x80 with
   a slanted top face, a second box from there to x 0xFF with its top face,
   and an end face. The greens are brighter when a0 is gamecfg_cursor, which
   also clears menu_font_clut. Row 7 uses the second five quads of the pool. */
void gamecfg_draw_volume(int a0, int a1, int a2)
{
    int idx, x, y, x2, y2, w2, w;
    POLY_F4 *p;

    menu_font_clut = 7;
    idx = (a0 == 7) ? 5 : 0;
    x = 0x80;
    y = a2 + 8;
    w = a1;
    x2 = x + w;
    y2 = y;
    w2 = 0x7F - w;
    if (gamecfg_cursor == a0)
        menu_font_clut = 0;
    menu_print(gamecfg_labels[a0], 0x20, a2);
    p = gamecfg_bar_quads[disp_buf] + idx;

    setXYWH(p, x, y2, w, 8);
    p->tag.r0 = 0;
    if (gamecfg_cursor == a0)
        p->tag.g0 = 0xA0;
    else
        p->tag.g0 = 0x60;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x;
    p->y0 = y;
    p->x1 = x + w;
    p->y1 = y;
    p->x2 = x + 4;
    p->y2 = y - 4;
    p->x3 = x + w + 4;
    p->y3 = y - 4;
    p->tag.r0 = 0;
    if (gamecfg_cursor == a0)
        p->tag.g0 = 0xE0;
    else
        p->tag.g0 = 0xA0;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    setXYWH(p, x2, y2, w2, 8);
    p->tag.r0 = 0;
    if (gamecfg_cursor == a0)
        p->tag.g0 = 0x30;
    else
        p->tag.g0 = 0x20;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x2;
    p->y0 = y2;
    p->x1 = x2 + w2;
    p->y1 = y2;
    p->x2 = x2 + 4;
    p->y2 = y2 - 4;
    p->x3 = x2 + w2 + 4;
    p->y3 = y2 - 4;
    p->tag.r0 = 0;
    if (gamecfg_cursor == a0)
        p->tag.g0 = 0x50;
    else
        p->tag.g0 = 0x40;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x2 + w2;
    p->y0 = y2;
    p->x1 = x2 + w2 + 4;
    p->y1 = y2 - 4;
    p->x2 = x2 + w2;
    p->y2 = y2 + 8;
    p->x3 = x2 + w2 + 4;
    p->y3 = y2 + 4;
    if (w2 == 0) {
        p->tag.r0 = 0;
        if (gamecfg_cursor == a0)
            p->tag.g0 = 0xA0;
        else
            p->tag.g0 = 0x80;
        p->tag.b0 = 0;
    } else {
        p->tag.r0 = 0;
        if (gamecfg_cursor == a0)
            p->tag.g0 = 0x40;
        else
            p->tag.g0 = 0x30;
        p->tag.b0 = 0;
    }
    addPrim(OT(0), p);
}

/* Hides the page title (menu_title -1, as menu_title_init leaves it). Not called. */
void menu_title_hide(void) { menu_title = -1; }

/* ADJUST SCREEN page of the options: reads the four direction bits of pad_repeat into the two shorts at
   0x204 and 0x206 of save_sys_rec (each held in a range), then adds to this
   frame's lists the four arrow triangles around (160, 240), lit for the
   directions moved and dimmed at a limit, and a grid of tiles every 32
   pixels across and 64 down. */
void opt_adjust_screen(void)
{
    unsigned char m = 0;
    int i;
    POLY_F3 *p;
    int cx, cy;
    POLY_G4 *g;
    TILE *t;

    if (D_800B854C == 1) {
        D_800B854C = 0;
        menu_title_hide();
    }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if (pad_pressed & 0x0E000000) {
#else
    if (pad_raw_pressed & 0x8F0) {
#endif
        if (cdq_get_stream_index() != -1)
            cdq_stream_ctl(2, 0, 0);
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
    }
    if ((unsigned char)title_wipe == 3)
        opt_screen = 0;
    if ((pad_repeat & 0x1000000) && save_sys_rec->scr_x < 0x20) {
        save_sys_rec->scr_x += 1;
        m |= 1;
    } else if ((pad_repeat & 0x800000) && save_sys_rec->scr_x >= -0xB) {
        save_sys_rec->scr_x -= 1;
        m |= 2;
    }
    if ((pad_repeat & 0x400000) && save_sys_rec->scr_y < 0x20) {
        save_sys_rec->scr_y += 1;
        m |= 4;
    } else if ((pad_repeat & 0x200000) && save_sys_rec->scr_y > 0) {
        save_sys_rec->scr_y -= 1;
        m |= 8;
    }
    if (m)
        snd_play(0, 0x54, 0x54);

    addPrim(OT(2), opt_bg_quads[disp_buf] + 0x18);
    addPrim(OT(2), opt_bg_quads[disp_buf]);
    for (i = 0; i < 4; i++) {
        cx = 0xA0;
        cy = 0xF0;
        p = D_800B85D8[disp_buf] + i;
        if ((m >> i) & 1) {
            p->tag.r0 = 0xC4;
            p->tag.g0 = 0;
        } else {
            p->tag.r0 = 0;
            p->tag.g0 = 0xC4;
        }
        p->tag.b0 = 0;
        if (i == 0) {
            p->x0 = cx + 24; p->y0 = cy;
            p->x1 = cx + 10; p->y1 = cy + 16;
            p->x2 = cx + 10; p->y2 = cy - 16;
            if (save_sys_rec->scr_x == 0x20) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 1) {
            p->x0 = cx - 24; p->y0 = cy;
            p->x1 = cx - 10; p->y1 = cy - 16;
            p->x2 = cx - 10; p->y2 = cy + 16;
            if (save_sys_rec->scr_x == -0xC) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 2) {
            p->x0 = cx; p->y0 = cy + 48;
            p->x1 = cx - 8; p->y1 = cy + 20;
            p->x2 = cx + 8; p->y2 = cy + 20;
            if (save_sys_rec->scr_y == 0x20) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 3) {
            p->x0 = cx; p->y0 = cy - 48;
            p->x1 = cx + 8; p->y1 = cy - 20;
            p->x2 = cx - 8; p->y2 = cy - 20;
            if (save_sys_rec->scr_y == 0) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        }
        addPrim(OT(0), p);
        g = D_800B80F8[disp_buf] + i;
        addPrim(OT(1), g);
    }
    for (i = 0x1F; i < 0x140; i += 0x20) {
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->x0 = i;
        t->y0 = 2;
        t->w = 2;
        t->h = 0x1DE;
        t->tag.r0 = 0; t->tag.g0 = 0x60; t->tag.b0 = 0;
        t->tag.code &= ~2;
        addPrim(OT(1), t);
        menu_tile_count++;
    }
    for (i = 0x2E; i < 0x1E0; i += 0x40) {
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->y0 = i;
        t->x0 = 0;
        t->w = 0x140;
        t->h = 4;
        t->tag.r0 = 0; t->tag.g0 = 0x60; t->tag.b0 = 0;
        t->tag.code &= ~2;
        addPrim(OT(1), t);
        menu_tile_count++;
    }
    menu_font = 1;
    menu_font_clut = 0;
    menu_font_prop = 1;
    opt_apply_screen_offset();
}

/* Copies the screen offset kept at save_sys_rec + 0x204/0x206 (set on the
   ADJUST SCREEN page) into the screen position of both display
   environments. */
void opt_apply_screen_offset(void) { SaveSys *p = save_sys_rec; D_800BC258[0] = p->scr_x; D_800BC25A[0] = p->scr_y; D_800BC270[0] = p->scr_x; D_800BC272[0] = p->scr_y; }

/* Starts card handling: InitCARD, StartCARD and _bu_init, then opens and
   enables the four software (0xF4000001) and four hardware (0xF0000011)
   card events: done, error, timeout and new card. */
void card_init(int pad) {
    InitCARD(pad);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    EnterCriticalSection();
    card_ev_sw_ioe = OpenEvent(0xF4000001, 0x0004, 0x2000, 0);
    card_ev_sw_error = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    card_ev_sw_timeout = OpenEvent(0xF4000001, 0x0100, 0x2000, 0);
    card_ev_sw_new = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    card_ev_hw_ioe = OpenEvent(0xF0000011, 0x0004, 0x2000, 0);
    card_ev_hw_error = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    card_ev_hw_timeout = OpenEvent(0xF0000011, 0x0100, 0x2000, 0);
    card_ev_hw_new = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    ExitCriticalSection();
    EnableEvent(card_ev_sw_ioe);
    EnableEvent(card_ev_sw_error);
    EnableEvent(card_ev_sw_timeout);
    EnableEvent(card_ev_sw_new);
    EnableEvent(card_ev_hw_ioe);
    EnableEvent(card_ev_hw_error);
    EnableEvent(card_ev_hw_timeout);
    EnableEvent(card_ev_hw_new);
}

/* Closes the eight card events and stops the card driver. */
void card_stop(void) {
    EnterCriticalSection();
    CloseEvent(card_ev_sw_ioe);
    CloseEvent(card_ev_sw_error);
    CloseEvent(card_ev_sw_timeout);
    CloseEvent(card_ev_sw_new);
    CloseEvent(card_ev_hw_ioe);
    CloseEvent(card_ev_hw_error);
    CloseEvent(card_ev_hw_timeout);
    CloseEvent(card_ev_hw_new);
    ExitCriticalSection();
    StopCARD();
}

/* Waits for a software card event: 1 done, 2 error, 3 timeout, 4 new card. */
int card_wait_sw_event(void) {
    for (;;) {
        if (TestEvent(card_ev_sw_ioe) == 1) {
            return 1;
        }
        if (TestEvent(card_ev_sw_error) == 1) {
            return 2;
        }
        if (TestEvent(card_ev_sw_timeout) == 1) {
            return 3;
        }
        if (TestEvent(card_ev_sw_new) == 1) {
            return 4;
        }
    }
}

/* card_wait_sw_event without waiting: 0 while none has fired. */
int card_test_sw_event(void) {
    if (TestEvent(card_ev_sw_ioe) == 1) {
        return 1;
    }
    if (TestEvent(card_ev_sw_error) == 1) {
        return 2;
    }
    if (TestEvent(card_ev_sw_timeout) == 1) {
        return 3;
    }
    return TestEvent(card_ev_sw_new) == 1 ? 4 : 0;
}

/* Clears the software card events by testing each once. */
void card_clear_sw_events(void) { TestEvent(card_ev_sw_ioe); TestEvent(card_ev_sw_error); TestEvent(card_ev_sw_timeout); TestEvent(card_ev_sw_new); }

/* Waits for a hardware card event: 1 done, 2 error, 3 timeout, 4 new card. */
int card_wait_hw_event(void) {
    for (;;) {
        if (TestEvent(card_ev_hw_ioe) == 1) {
            return 1;
        }
        if (TestEvent(card_ev_hw_error) == 1) {
            return 2;
        }
        if (TestEvent(card_ev_hw_timeout) == 1) {
            return 3;
        }
        if (TestEvent(card_ev_hw_new) == 1) {
            return 4;
        }
    }
}

/* Clears the hardware card events by testing each once. */
void card_clear_hw_events(void) { TestEvent(card_ev_hw_ioe); TestEvent(card_ev_hw_error); TestEvent(card_ev_hw_timeout); TestEvent(card_ev_hw_new); }
