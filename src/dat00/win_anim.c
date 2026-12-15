/* Window animation and drawing (win_*); also the menu title, time formatting and the mission-select panels (msel_*). */
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern char *menu_title_mode[];

/* FAKE(expr): the current slot's ordering table (DispSlot.ot[disp_buf]) by raw offset; the field form allocates win_draw_solid's registers differently */
#define OT (*(u32 **)(disp_buf * sizeof(u32 *) + disp_cur_slot + OFFSET_OF(DispSlot, ot)))

/* win_anim's .data, 0x800AEECC-0x800AEFC4 in USA. */
char menu_title_tab_y[224] = {
    0x70, 1, 8, 0, 0, 0, 0x80, 0,
    0x70, 1, 8, 0, 0x40, 0, 0x80, 0,
    0x70, 1, 8, 0, 0x80, 0, 0x80, 0,
    0x70, 1, 8, 0, 0xC0, 0, 0x80, 0,
    0x70, 1, 8, 0, 0, 0, 0xA0, 0,
    0x70, 1, 8, 0, 0x40, 0, 0xA0, 0,
    0x70, 1, 8, 0, 0x80, 0, 0xA0, 0,
    0x70, 1, 8, 0, 0xC0, 0, 0xA0, 0,
    0xA4, 1, 8, 0, 0xC0, 0, 0xA0, 0,
    0x70, 1, 8, 0, 0, 0, 0xC0, 0,
    0xA4, 1, 8, 0, 0, 0, 0xC0, 0,
    0x70, 1, 8, 0, 0x40, 0, 0xC0, 0,
    0xA4, 1, 8, 0, 0x80, 0, 0xC0, 0,
    0xA4, 1, 8, 0, 0xC0, 0, 0xC0, 0,
    0xA4, 1, 0x16, 0, 0xC0, 0, 0xC0, 0,
    0xA4, 1, 8, 0, 0, 0, 0xA0, 0,
    0x70, 1, 9, 0, 0, 0, 0xC0, 0,
    0xA4, 1, 9, 0, 0x40, 0, 0xC0, 0,
    0x70, 1, 9, 0, 0x80, 0, 0xC0, 0,
    0x20, 0, 9, 0, 0xC0, 0, 0xC0, 0,
    0x20, 0, 9, 0, 0, 0, 0xE0, 0,
    0xA4, 1, 9, 0, 0x40, 0, 0xE0, 0,
    0x70, 1, 9, 0, 0x80, 0, 0xE0, 0,
    0xA4, 1, 9, 0, 0xC0, 0, 0xE0, 0,
    0x70, 1, 0x0A, 0, 0, 0, 0xC0, 0,
    0x70, 1, 0x0A, 0, 0x40, 0, 0xC0, 0,
    0x70, 1, 0x0A, 0, 0x80, 0, 0xC0, 0,
    0x20, 0, 0x0A, 0, 0xC0, 0, 0xC0,
};
char msel_str_mission[12] = "Mission";
char msel_str_arsenal[12] = "Arsenal";

/* win_anim's .sbss, 0x800B7BC0-0x800B7BC4. */
static int menu_title_fade;

/* win_anim's uninitialised data: commons, which the linker places. */
SPRT *menu_title_sprt;
// name?: (cleared once; nothing reads it)
int D_800B82AC;
int menu_title_shown;
POLY_FT4 *msel_choice_pics;
int menu_title_slide;

/* Window state 2: per frame, steps the width, height, x and y toward the target in that
   order, one at a time (each step draws the window); once all four have
   arrived the window becomes state 1 and is drawn. */
int win_anim_whxy(char *p) {
    if (win_step_w(p) != 0) {
        return 0;
    }
    if (win_step_h(p) != 0) {
        return 0;
    }
    if (win_step_x(p) != 0) {
        return 0;
    }
    if (win_step_y(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return win_draw(p);
}

/* Window state 3: per frame, steps x, y, the width and height toward the target in that
   order, one at a time (each step draws the window); once all four have
   arrived the window becomes state 1 and is drawn. */
int win_anim_xywh(char *p) {
    if (win_step_x(p) != 0) {
        return 0;
    }
    if (win_step_y(p) != 0) {
        return 0;
    }
    if (win_step_w(p) != 0) {
        return 0;
    }
    if (win_step_h(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return win_draw(p);
}

/* Window state 4: per frame, steps the width, height, y and x toward the target in that
   order, one at a time (each step draws the window); once all four have
   arrived the window becomes state 1 and is drawn. */
int win_anim_whyx(char *p) {
    if (win_step_w(p) != 0) {
        return 0;
    }
    if (win_step_h(p) != 0) {
        return 0;
    }
    if (win_step_y(p) != 0) {
        return 0;
    }
    if (win_step_x(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return win_draw(p);
}

/* Window state 5: per frame, steps y, x, the width and height toward the target in that
   order, one at a time (each step draws the window); once all four have
   arrived the window becomes state 1 and is drawn. */
int win_anim_yxwh(char *p) {
    if (win_step_y(p) != 0) {
        return 0;
    }
    if (win_step_x(p) != 0) {
        return 0;
    }
    if (win_step_w(p) != 0) {
        return 0;
    }
    if (win_step_h(p) != 0) {
        return 0;
    }
    p[2] = 1;
    return win_draw(p);
}

#define OTS(i) (((Disp8008 *)disp_cur_slot)->ot[disp_buf] + (i))

/* Window style 0: a border of four TILEs (green p[3] * 16), then the
   inside as two semi-transparent TILEs, the first green when p[1] is set. */
void win_draw_outlined(void *p)
{
    Win *s = (Win *)p;
    TILE *t;

    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = s->x;
    t->y0 = s->y;
    t->w = s->w;
    t->h = 2;
    t->g0 = s->bright << 4;
    t->b0 = 0;
    t->r0 = 0;
    t->code &= ~2;
    menu_tile_count++;

    t++;
    t->x0 = s->x;
    t->y0 = s->y;
    t->w = 1;
    t->h = s->h;
    t->g0 = s->bright << 4;
    t->b0 = 0;
    t->r0 = 0;
    t->code &= ~2;
    CatPrim((int *)(menu_tile_prims[disp_buf] + (menu_tile_count - 1)), (void *)t);
    menu_tile_count++;

    t++;
    t->x0 = s->x + s->w;
    t->y0 = s->y;
    t->w = 1;
    t->h = s->h;
    t->g0 = s->bright << 4;
    t->b0 = 0;
    t->r0 = 0;
    t->code &= ~2;
    CatPrim((int *)(menu_tile_prims[disp_buf] + (menu_tile_count - 1)), (void *)t);
    menu_tile_count++;

    t++;
    t->x0 = s->x;
    t->y0 = s->y + s->h;
    t->w = s->w + 1;
    t->h = 2;
    t->g0 = s->bright << 4;
    t->b0 = 0;
    t->r0 = 0;
    t->code &= ~2;
    CatPrim((int *)(menu_tile_prims[disp_buf] + (menu_tile_count - 1)), (void *)t);
    AddPrims((P_TAG *)((Disp8008 *)disp_cur_slot)->ot[disp_buf], (P_TAG *)(menu_tile_prims[disp_buf] + (++menu_tile_count - 4)), (P_TAG *)t);

    t++;
    t->code |= 2;
    if (s->mode == 0) {
        t->r0 = 0;
        t->g0 = 0;
        t->b0 = 0;
    } else {
        t->r0 = 0;
        t->g0 = (15 - (s->bright >> 2)) << 4;
        t->b0 = 0;
    }
    t->x0 = s->x;
    t->y0 = s->y;
    t->w = s->w;
    t->h = s->h;
    addPrim(OTS(1), t);
    menu_tile_count++;

    t++;
    t->r0 = 0;
    t->g0 = 0;
    t->b0 = 0;
    t->code |= 2;
    t->x0 = s->x;
    t->y0 = s->y;
    t->w = s->w;
    t->h = s->h;
    addPrim(OTS(1), t);
    menu_tile_count++;
}

/* Adds two TILEs for the rectangle at arg + 4 (x, y, w, h): an inset one
   whose green is (15 - arg[3] / 4) * 16 when arg[1] is set (black
   otherwise), then the full rectangle with green arg[3] * 16. The second
   word of the ordering-table entry is updated in place, the second time
   through the tag view. */
void win_draw_solid(void *arg)
{
    TILE *prim;
    Win *tp;

    prim = menu_tile_prims[disp_buf] + menu_tile_count;
    prim->code &= 0xFD;
    tp = arg;
    if ((u8)tp->mode == 0) {
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
    } else {
        prim->r0 = 0;
        prim->g0 = (0xF - ((u8)tp->bright >> 2)) << 4;
        prim->b0 = 0;
    }
    prim->x0 = (u16)tp->x + 1;
    prim->y0 = (u16)tp->y + 2;
    prim->w = (u16)tp->w - 2;
    prim->h = (u16)tp->h - 4;
    setaddr(prim, getaddr(OT + 1));
    {
        u32 *ot = OT;
        menu_tile_count++;
        *(u32 *)((char *)ot + 4) = (*(u32 *)((char *)ot + 4) & 0xFF000000) | ((uintptr_t)prim & 0xFFFFFF);
    }

    prim++;
    prim->code &= 0xFD;
    prim->r0 = 0;
    prim->g0 = (u8)tp->bright << 4;
    prim->b0 = 0;
    prim->x0 = (u16)tp->x;
    prim->y0 = (u16)tp->y;
    prim->w = (u16)tp->w;
    prim->h = (u16)tp->h;
    setaddr(prim, getaddr(OT + 1));
    {
        u32 *ot = OT;
        menu_tile_count++;
        setaddr(ot + 1, prim);
    }
}

/* Draws window p when it is on screen: its text (typed out a character a
   frame with a click when field 0x14 is 0 or 2, whole when 1), then its
   brightness from mode p[1] (fading, full or pulsing on win_frame) and the
   box in style p[0] (win_draw_outlined or win_draw_solid). */
int win_draw(char *p)
{
    Win *s = (Win *)p;
    int old UNSET_INIT(0);

    if (s->x >= 0x141) RETURN_UNSET;
    if (s->x + s->w < 0) RETURN_UNSET;
    if (s->y >= 0x1E1) RETURN_UNSET;
    if (s->y + s->h < 0) RETURN_UNSET;

    if (s->text_mode >= 0) {
        if (s->font_on == 1) {
            old = menu_font;
            menu_font = s->font;
        }

        menu_font_clut = 0;
        menu_font_prop = 1;

        if (s->text_mode == 0 && s->state == 1) {
            if (s->mode != 0)
                menu_font_clut = 3;
            s->text_mode = menu_print_typed(s->text, s->x + s->text_dx,
                                   s->y + s->text_dy, s->text_pos);
            if (frame_counter & 1) {
                if (*(u8 *)(s->text + s->text_pos) != 0x20)
                    snd_play(6, 0x54, 0x54);
                s->text_pos = (s16)(*(u16 *)&s->text_pos + 1);
            }
        } else if (s->text_mode == 2 && s->state == 1) {
            if (s->mode != 0)
                menu_font_clut = 3;
            s->text_mode = menu_print_nth_char(s->text, s->x + s->text_dx,
                                   s->y + s->text_dy, s->text_pos);
            if (frame_counter & 1) {
                if (*(u8 *)(s->text + s->text_pos) != 0x20)
                    snd_play(6, 0x54, 0x54);
                s->text_pos = (s16)(*(u16 *)&s->text_pos + 1);
            }
        } else if (s->text_mode == 1) {
            if (s->mode != 0)
                menu_font_clut = 3;
            else
                menu_font_clut = s->clut;
            menu_print(s->text, s->x + s->text_dx, s->y + s->text_dy);
        }

        if (s->font_on == 1)
            menu_font = old;
    }

    if (s->mode >= 3) RETURN_UNSET;

    if (s->mode == 0) {
        if (s->bright < 8)
            s->bright = 7;
        else if (win_frame & 1)
            s->bright = s->bright - 1;
        else
            s->bright = 7;
    } else if (s->mode == 1) {
        s->bright = 0xF;
    } else if (s->mode == 2) {
        int flags = win_frame;
        if (flags & 0x20)
            s->bright = 0xF - ((flags & 0x1F) >> 1);
        else
            s->bright = (flags & 0x1F) >> 1;
    }

    if (s->style == 0)
        win_draw_outlined(s);
    else
        win_draw_solid(s);
    FELL_OFF(0);
}

/* Moves the window's width one of twelve steps from its start toward its
   target and draws it; returns 0 when it is already there. */
int win_step_w(char *p) {
    short *q = (short *)p;
    if (q[4] == q[14]) return 0;
    q[4] = q[18] + (q[14] - q[18]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    win_draw(p);
    return 1;
}

/* Moves the window's height one of twelve steps from its start toward its
   target and draws it; returns 0 when it is already there. */
int win_step_h(char *p) {
    short *q = (short *)p;
    if (q[5] == q[15]) return 0;
    q[5] = q[19] + (q[15] - q[19]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    win_draw(p);
    return 1;
}

/* Moves the window's x one of twelve steps from its start toward its
   target and draws it; returns 0 when it is already there. */
int win_step_x(char *p) {
    short *q = (short *)p;
    if (q[2] == q[12]) return 0;
    q[2] = q[16] + (q[12] - q[16]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    win_draw(p);
    return 1;
}

/* Moves the window's y one of twelve steps from its start toward its
   target and draws it; returns 0 when it is already there. */
int win_step_y(char *p) {
    short *q = (short *)p;
    if (q[3] == q[13]) return 0;
    q[3] = q[17] + (q[13] - q[17]) * q[6] / 12;
    if (q[6] == 12) q[6] = 0; else q[6] = q[6] + 1;
    win_draw(p);
    return 1;
}

/* Steps a menu line's slide (16 frames from its start to its end points,
   eased) and, unless it is off screen, adds it to ordering-table entry
   0x7FF (field 4 = 0) or entry 2 (field 4 = 1). The end points are u16, so
   the off-screen test (an end at or past 0x141 across or 0x1E1 down) also
   rejects a negative one. The grids of msel_lines_reset run past the screen
   on every side, and the line buffers hold 128 lines (menu_line_prims_init),
   so the culled lines are not drawn. */
void menu_line_update(char *arg)
{
    MenuLine *p = (MenuLine *)arg;
    LINE_F2 *prim;

    if (p->step != 0) {
        if (p->step == 16) {
            p->step = 0;
            p->x0 = p->to_x0;
            p->x1 = p->to_x1;
            p->y0 = p->to_y0;
            p->y1 = p->to_y1;
        } else {
            p->x0 = p->from_x0 + (p->to_x0 - p->from_x0) * p->step / 16 + (p->to_x0 - p->from_x0) * (16 - p->step) / 32;
            p->x1 = p->from_x1 + (p->to_x1 - p->from_x1) * p->step / 16 + (p->to_x1 - p->from_x1) * (16 - p->step) / 32;
            p->y0 = p->from_y0 + (p->to_y0 - p->from_y0) * p->step / 16 + (p->to_y0 - p->from_y0) * (16 - p->step) / 32;
            p->y1 = p->from_y1 + (p->to_y1 - p->from_y1) * p->step / 16 + (p->to_y1 - p->from_y1) * (16 - p->step) / 32;
            p->step = p->step + 1;
        }
    }

    if (p->y0 >= 0x1E1) return;
    if (p->y1 >= 0x1E1) return;
    if (p->x0 >= 0x141) return;
    if (p->x1 >= 0x141) return;

    prim = (LINE_F2 *)(menu_line_prims[disp_buf] + menu_line_count);

    prim->x0 = p->x0;
    prim->y0 = p->y0;
    prim->x1 = p->x1;
    prim->y1 = p->y1;
    prim->r0 = p->r << 4;
    prim->g0 = p->g << 4;
    prim->b0 = p->b << 4;

    if (p->layer == 0) {
        addPrim((u32 *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x1FFC), (u32 *)prim);
    }
    if (p->layer == 1) {
        addPrim((u32 *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x8), (u32 *)prim);
    }

    menu_line_count = menu_line_count + 1;
}

/* Sets up the page title plate: no title shown, two draw-mode pairs and
   two 64x32 grey sprites, one per frame buffer. */
void menu_title_init(void) {
    int i;
    SPRT *s;
    menu_title_shown = 0;
    menu_title_slide = 9;
    menu_title_sprt = (SPRT *)sys_heap_alloc(0x28);
    for (i = 0; i < 2; i++) {
        menu_title_mode[i] = (char *)sys_heap_alloc(0x18);
    }
    for (i = 0; i < 2; i++) {
        SetDrawMode((DR_MODE *)menu_title_mode[i], 0, 0, 8, 0);
        SetDrawMode((DR_MODE *)(menu_title_mode[i] + 0xC), 0, 0, 8, 0);
        s = menu_title_sprt + i;
        SetSprt(s);
        s->w = 0x40;
        s->h = 0x20;
        s->r0 = 0x80;
        s->g0 = 0x80;
        s->b0 = 0x80;
    }
}

/* Draws title plate idx (menu_title; negative hides it) at the right of the
   screen: on a change the old plate slides out and the new one slides in,
   8 pixels a frame, starting bright and settling to normal colour;
   position and texture come from the menu_title_tab_* table. */
void menu_title_draw(int idx)
{
    int off;
    int val;
    SPRT *spr;

    if (idx < 0) {
        menu_title_shown = idx;
        return;
    }

    if (idx != menu_title_shown) {
        val = menu_title_slide * 8 + 0xF8;
        if (sys_mode == 2)
            menu_title_slide = 9;
        if (menu_title_slide < 9)
            menu_title_slide = menu_title_slide + 1;
        else
            menu_title_shown = idx;
        idx = menu_title_shown;
        off = idx * 8;
    } else {
        int x;
        x = menu_title_slide;
        menu_title_shown = idx;
        val = x * 8 + 0xF8;
        if (x > 0)
            menu_title_slide = x - 1;
        off = idx * 8;
    }

    SetDrawMode((DR_MODE *)menu_title_mode[disp_buf], 0, 1,
                  *(short *)(menu_title_tab_y + 2 + off), 0);
    SetDrawMode((DR_MODE *)(menu_title_mode[disp_buf] + 0xC), 0, 0,
                  *(short *)(menu_title_tab_y + 2 + off), 0);

    spr = menu_title_sprt + disp_buf;

    if (menu_title_slide != 0)
        menu_title_fade = 0x7C;

    if (menu_title_fade != 0)
        menu_title_fade = menu_title_fade - 4;

    spr->r0 = menu_title_fade - 0x80;
    spr->g0 = menu_title_fade - 0x80;
    spr->b0 = menu_title_fade - 0x80;
    spr->x0 = val;
    spr->y0 = *(u16 *)(menu_title_tab_y + off);
    spr->u0 = *(u16 *)(menu_title_tab_y + 4 + off);
    spr->v0 = *(u16 *)(menu_title_tab_y + 6 + off);
    spr->clut = (idx == 0xE) ? 0x798A : 0x7950;

    setaddr(menu_title_mode[disp_buf] + 0xC, spr);
    setaddr(spr, menu_title_mode[disp_buf]);
    setaddr(menu_title_mode[disp_buf],
            getaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf]));
    setaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf],
            menu_title_mode[disp_buf] + 0xC);
}

// name?: menu_stub0 (empty; no caller found)
void func_80082C00(void) {
}

// name?: menu_stub1 (empty; no caller found)
void func_80082C08(void) {
}

// name?: menu_stub2 (empty; no caller found)
void func_80082C10(void) {
}

// name?: menu_stub3 (empty; no caller found)
void func_80082C18(void) {
}

/* Formats a frame count (clamped, 60 per second, 50 in Europe) as a 10-byte
 * string "HHH:MM'SS\"" (hours, minutes, seconds), blank-padding the first two
 * digits. */
void fmt_play_time(int a0, void *out)
{
    char *a1 = out;
    int v = a0;
    int h, m, s, c;

    if (v > NTSC_PAL(0xCDFE5FF, 0xABA94FF))
        v = NTSC_PAL(0xCDFE5FF, 0xABA94FF);
    if (v < 0)
        v = 0;

    v /= NTSC_PAL(60, 50);
    h = v / 3600;
    m = v / 60 % 60;
    s = v % 60;

    if (h < 100)
        c = ' ';
    else
        c = h / 100 + '0';
    a1[0] = c;
    if (h < 10)
        a1[1] = ' ';
    else
        a1[1] = (h / 10) % 10 + '0';
    a1[2] = h % 10 + '0';
    a1[3] = ':';
    a1[4] = m / 10 + '0';
    a1[5] = m % 10 + '0';
    a1[6] = '\'';
    a1[7] = s / 10 + '0';
    a1[8] = s % 10 + '0';
    a1[9] = '"';
    a1[10] = '\0';
}

/* Formats a frame count (60 per second, 50 in Europe, clamped below 60
   minutes) as the 9-byte string MM'SS"CC (hundredths); 0 or less gives
   --'--"--. */
void fmt_mission_time(int frames, u8 *out) {
    int q;
    int r;
    int seconds;
    int minutes;
    int centis;

    if (frames > NTSC_PAL(0x34BBF, 0x2BF1F)) {
        frames = NTSC_PAL(0x34BBF, 0x2BF1F);
    }
    out[2] = 0x27;
    out[5] = 0x22;
    out[8] = 0;
    if (frames <= 0) {
        out[7] = 0x2D;
        out[6] = 0x2D;
        out[4] = 0x2D;
        out[3] = 0x2D;
        out[1] = 0x2D;
        out[0] = 0x2D;
        return;
    }

    q = frames / NTSC_PAL(60, 50);
    r = frames - q * NTSC_PAL(60, 50);
    frames = q;

    seconds = frames / 60;
    minutes = seconds;
    seconds = frames - minutes * 60;
    centis = r * 100 / NTSC_PAL(60, 50);

    if (minutes < 10) {
        out[0] = 0x20;
    } else {
        out[0] = (minutes / 10) % 10 + 0x30;
    }
    out[1] = minutes % 10 + 0x30;
    out[3] = seconds / 10 + 0x30;
    out[4] = seconds % 10 + 0x30;
    out[6] = centis / 10 + 0x30;
    out[7] = centis % 10 + 0x30;
}

/* Write n right-aligned in width - 1 characters: the sign (space or minus) in
   buf[0], digits ending at buf[width - 2], spaces before them, a terminating
   zero; 0 shows as a single 0. Japan links it in brief_main.c. */
#ifndef REGION_JAPAN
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

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the mission select's six choice captions
   (msel_captions) into the caption glyph cache. */
void msel_load_captions(void)
{
    int i;

    for (i = 0; i < 6; i++)
        caption_glyphs_load(msel_captions[i]);
}
#endif

/* Mission select start: resets its state and the heap to the menu's level,
   sets up the tab windows, lines, map and panel and calls
   cdq_stream_ctl(1, 1, 0); with bit 0x400 of word 0x4C of game_state set,
   it selects the offered mission equal to word 0x30 and asks to be run
   again. */
void msel_init(void) {
    menu_page_new = 0;
    D_800B82AC = 0;
    msel_tab_new = 1;
    msel_state = 1;
    menu_title = 0;
    msel_tab = 0;
    win_count = 0;
    win_active = 0;
    sys_heap_used = menu_screen_heap_mark;
    msel_tabs_init();
    menu_lines_init();
    msel_map_init();
    msel_panel_init(0);
    msel_choice = msel_choice & 1;
    if (msel_choice_count == 1) {
        msel_choice = 0;
    }
    cdq_stream_ctl(1, 1, 0);
    if (game_state->flags & 0x400) {
        menu_page_new = 1;
        menu_page_step = 1;
        if (msel_choice_count == 2 && game_state->mission == msel_choice_missions[1]) {
            msel_choice = 1;
        } else {
            msel_choice = 0;
        }
        menu_mission = msel_choice_missions_v[msel_choice];
    }
}

/* Clears the sixteen windows, then sets up windows 0-3 as the tab bar:
   Mission, Arsenal, Data and System, 70 pixels apart. */
void msel_tabs_init(void)
{
    int i;
    Win *e, *p1, *p2, *p3;

    for (i = 0; i < 16; i++)
        win_recs[i].style = 0;

    for (i = 0; i < 4; i++) {
        win_recs[i].state = 4;
        win_recs[i].bright = 0xB;
        p1 = EN(i);
        p1->to_x = i * 0x46 + 0x14;
        p1->x = p1->from_x = 0x14;
        p1->y = p1->from_y = 0x28;
        p1->to_w = p1->w = p1->from_w = 0x3C;
        p1->to_y = p1->to_h = p1->h = p1->from_h = 0x28;
        p1->step = 0;
        p1->text_dy = 0xC;
        p2 = EN(i);
        p2->font_on = 0;
        p2->text_mode = -1;
        p3 = EN(i);
        p3->clut = 7;
        p3->text_pos = 0;
    }
    e = &win_recs[0];
    e->text_dx = 8;
    e->y = e->from_y = -0x29;
    e->text = (char *)msel_str_mission;
    win_recs[1].text = (char *)msel_str_arsenal;
    win_recs[1].text_dx = 8;
    win_recs[2].text = (char *)"Data";
    win_recs[2].text_dx = 0xC;
    win_recs[3].text = (char *)"System";
    win_recs[3].text_dx = 8;
}

/* Starts panel 0 at menu_boxes moving to the mission select's box
   (0x104, 0x118, 0x44, 0x68); a = 0 starts it from the full screen. */
void msel_panel_init(int a) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    MenuBox *r;
    p->state = 3;
    q = menu_boxes;
    p->flags = 0;
    q->kind = 1;
    q->timer = 0;
    if (a == 0) {
        q->x = 0x140;
        q->y = 0x1E0;
        q->w = 0;
        q->h = 0;
    }
    r = menu_boxes;
    r->tx = 0x104;
    r->ty = 0x118;
    r->tw = 0x44;
    r->th = 0x68;
    r->sx = (unsigned short)r->x;
    r->sy = (unsigned short)r->y;
    r->sw = (unsigned short)r->w;
    r->sh = (unsigned short)r->h;
}

/* Starts panel 0 at menu_boxes moving to the shop's box (0x104, 0xA0,
   0x44, 0x68). */
void shop_panel_init(void) {
    MenuBox *p = menu_boxes;
    MenuBox *q;
    p->flags = 6;
    p->state = 3;
    q = menu_boxes;
    q->kind = 1;
    q->tx = 0x104;
    q->ty = 0xA0;
    q->tw = 0x44;
    q->timer = 0;
    q->th = 0x68;
    q->sx = q->x;
    q->sy = q->y;
    q->sw = q->w;
    q->sh = q->h;
}

/* Allocates the two POLY_FT4s (one per frame buffer) msel_choice_pic_draw
   fills. */
void msel_choice_pic_init(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)sys_heap_alloc(0x50);
    msel_choice_pics = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
        p->tpage = 0x8B;
    }
}

/* Fills this frame's POLY_FT4 at msel_choice_pics (texture half chosen by
   msel_choice) and links it into the ordering table. */
void msel_choice_pic_draw(void)
{
    POLY_FT4 *p = &msel_choice_pics[disp_buf];

    if (msel_choice == 0) {
        p->clut = 0x7850;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0x40;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0x60;
        p->u3 = 0x40;
        p->v3 = 0x60;
    } else {
        p->clut = 0x7890;
        p->u0 = 0x40;
        p->v0 = 0;
        p->u1 = 0x80;
        p->v1 = 0;
        p->u2 = 0x40;
        p->v2 = 0x60;
        p->u3 = 0x80;
        p->v3 = 0x60;
    }
    p->x0 = 0xE4;
    p->y0 = 0xE8;
    p->x1 = 0x124;
    p->y1 = 0xE8;
    p->x2 = 0xE4;
    p->y2 = 0x148;
    p->x3 = 0x124;
    p->y3 = 0x148;
    addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], p);
}
