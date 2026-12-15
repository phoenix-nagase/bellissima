#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern POLY_FT4 *menu_button_quads[];

/* menu_widgets's .data, 0x800AECA4-0x800AEECC. */
unsigned char menu_font0_widths[92] = {
    3, 4, 7, 6, 7, 7, 3, 4,
    4, 4, 6, 3, 4, 2, 5, 7,
    3, 6, 6, 6, 6, 7, 6, 7,
    7, 3, 2, 6, 6, 5, 7, 7,
    8, 6, 6, 6, 6, 6, 7, 6,
    4, 5, 6, 5, 8, 6, 8, 6,
    8, 7, 7, 6, 8, 6, 9, 6,
    6, 6, 3, 4, 3, 6, 6, 3,
    6, 5, 5, 5, 5, 4, 5, 6,
    4, 4, 5, 4, 6, 5, 5, 5,
    5, 4, 5, 5, 5, 6, 7, 5,
    5, 5, 4,
};
unsigned char menu_font1_widths[184] = {
    3, 4, 9, 8, 9, 9, 3, 4,
    4, 5, 7, 2, 5, 2, 6, 9,
    6, 8, 8, 9, 9, 9, 8, 8,
    9, 3, 3, 7, 8, 7, 8, 9,
    8, 7, 8, 8, 8, 7, 8, 8,
    5, 7, 8, 7, 9, 8, 9, 8,
    8, 8, 8, 8, 8, 9, 9, 8,
    8, 8, 4, 6, 4, 7, 7, 3,
    6, 7, 6, 7, 6, 6, 7, 7,
    4, 5, 7, 4, 9, 6, 7, 7,
    7, 6, 7, 5, 7, 7, 9, 6,
    6, 7, 4, 0, 3, 6, 9, 7,
    9, 8, 4, 5, 5, 8, 8, 4,
    8, 3, 6, 6, 4, 6, 7, 7,
    7, 6, 7, 6, 7, 3, 4, 5,
    8, 6, 6, 9, 8, 6, 6, 7,
    6, 6, 7, 6, 4, 6, 6, 7,
    9, 7, 7, 6, 6, 6, 6, 7,
    6, 6, 9, 6, 6, 7, 5, 7,
    5, 6, 9, 5, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 4,
};
unsigned char menu_font3_widths[92] = {
    3, 6, 9, 9, 9, 9, 4, 6,
    6, 9, 9, 6, 8, 3, 8, 7,
    6, 8, 8, 9, 8, 8, 9, 8,
    8, 4, 5, 7, 9, 6, 7, 9,
    9, 8, 8, 8, 8, 8, 8, 8,
    4, 8, 7, 7, 9, 9, 8, 8,
    8, 8, 8, 8, 7, 8, 9, 9,
    8, 9, 6, 9, 6, 7, 9, 7,
    8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 4,
};
unsigned char menu_font4_widths[92] = {
    2, 4, 6, 6, 6, 6, 2, 4,
    4, 6, 6, 3, 6, 3, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6,
    6, 2, 3, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 7,
    2, 4, 7, 6, 7, 7, 6, 6,
    6, 6, 6, 6, 6, 7, 7, 7,
    7, 7, 4, 6, 4, 6, 6, 3,
    5, 5, 5, 5, 5, 5, 5, 5,
    2, 4, 5, 3, 6, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 6, 6,
    5, 6, 3,
};
unsigned char menu_font2_widths[92] = {
    3, 4, 8, 6, 7, 7, 3, 4,
    4, 6, 6, 4, 5, 4, 5, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 3, 3, 6, 5, 6, 6, 8,
    7, 6, 7, 6, 6, 6, 6, 6,
    4, 6, 7, 6, 7, 6, 7, 6,
    7, 7, 6, 6, 6, 7, 8, 7,
    6, 6, 5, 6, 5, 6, 5, 4,
    6, 6, 7, 7, 6, 7, 6, 6,
    4, 6, 6, 5, 7, 6, 7, 6,
    6, 6, 6, 6, 6, 6, 8, 8,
    7, 6, 3,
};
/* France and Germany only: the glyph widths of the caption font. */
#if defined(REGION_FRA)
unsigned char D_800B1234[128] = {
    4, 5, 8, 8, 8, 8, 3, 5, 5, 6, 8, 4, 7, 3, 7, 8,
    3, 8, 8, 8, 8, 8, 8, 8, 8, 3, 4, 8, 8, 8, 8, 8,
    8, 7, 6, 7, 6, 6, 7, 7, 3, 6, 7, 6, 8, 7, 8, 7,
    8, 7, 7, 7, 7, 8, 8, 7, 8, 7, 5, 8, 5, 8, 8, 5,
    6, 6, 5, 6, 5, 5, 6, 6, 3, 4, 6, 3, 8, 6, 6, 6,
    6, 4, 6, 5, 6, 6, 8, 6, 6, 6, 4, 0, 5, 5, 7, 7,
    6, 6, 5, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 3, 8, 8,
    7, 8, 8, 6, 6, 6, 6, 6, 6, 8, 7, 6, 3, 6, 6, 6,
};
#elif defined(REGION_GER)
unsigned char D_800B1234[128] = {
    4, 5, 8, 8, 8, 8, 3, 5, 5, 6, 8, 4, 7, 3, 7, 8,
    3, 8, 8, 8, 8, 8, 8, 8, 8, 3, 4, 8, 8, 8, 8, 8,
    8, 7, 6, 7, 6, 6, 7, 7, 3, 6, 7, 6, 8, 7, 8, 7,
    8, 7, 7, 7, 7, 8, 8, 7, 8, 7, 5, 8, 5, 8, 8, 5,
    6, 6, 5, 6, 5, 5, 6, 6, 3, 4, 6, 3, 8, 6, 6, 6,
    6, 4, 6, 5, 6, 6, 8, 6, 6, 6, 4, 0, 0, 0, 7, 7,
    6, 6, 5, 6, 6, 6, 6, 5, 5, 5, 5, 4, 4, 4, 8, 8,
    7, 8, 8, 6, 6, 6, 6, 6, 6, 8, 7, 6, 3, 6, 6, 6,
};
#endif

/* A glyph's width. menu_print lets in 0x7D and 0x7E, one and two past a
   table's 92 widths, and the console then reads the next table's first bytes:
   in every region the tables lie one after another (font0, font1, font3,
   font4, font2), then menu_title_tab_y, or the caption font's widths
   (D_800B1234) in France and Germany. A host reads the same bytes without
   reading outside the table. */
#ifdef PSX_BUILD
#define FONT_WIDTH(font, i) (font)[i]
#else
extern char menu_title_tab_y[];
static unsigned char font_width(unsigned char *font, int i)
{
    if (i < 92 || font == menu_font1_widths)
        return font[i];
    i -= 92;
    if (font == menu_font0_widths)
        return menu_font1_widths[i];
    if (font == menu_font3_widths)
        return menu_font4_widths[i];
    if (font == menu_font4_widths)
        return menu_font2_widths[i];
#ifdef REGION_FRA_GER
    return D_800B1234[i];
#else
    return (unsigned char)menu_title_tab_y[i];
#endif
}
#define FONT_WIDTH(font, i) font_width(font, i)
#endif

/* Menu text: queues string a0 as sprites of menu_text_sprts at (x, y) in
   the font chosen by menu_font (clut offset menu_font_clut, proportional
   widths when menu_font_prop is 1)
   ('@' tabs to 8 pixels, '\n' starts a new line); returns the width of the
   widest line. */
int menu_print(char *a0, int x, int y)
{
    unsigned char *font UNSET_INIT(0);
    unsigned char *str = (unsigned char *)a0;
    int c, i, x0, maxx, clut, w;
    SPRT *p;

    maxx = 0;
    FONT_CUR->u = 0;
    clut = 0x7A88;
    switch (menu_font) {
    case 0:
        font = menu_font0_widths;
        FONT_CUR->cell_w = 8;
        FONT_CUR->v = 0;
        FONT_CUR->cell_h = 0xE;
        break;
    case 1:
        font = menu_font1_widths;
        FONT_CUR->v = 0x2A;
        FONT_CUR->cell_w = 8;
        FONT_CUR->cell_h = 0x14;
        break;
    case 2:
        font = menu_font2_widths;
        FONT_CUR->v = 0xC0;
        FONT_CUR->cell_w = 8;
        FONT_CUR->cell_h = 0x10;
        break;
    case 3:
        font = menu_font3_widths;
        FONT_CUR->v = 0x66;
        FONT_CUR->cell_w = 8;
        FONT_CUR->cell_h = 0x10;
        break;
    case 4:
        font = menu_font4_widths;
        FONT_CUR->v = 0x86;
        FONT_CUR->cell_w = 6;
#ifndef REGION_FRA_GER
        FONT_CUR->u = 0; /* again; not in France and Germany */
#endif
        FONT_CUR->cell_h = 0xC;
        break;
    case 5:
        font = menu_font2_widths;
        FONT_CUR->v = 0x50;
        FONT_CUR->cell_w = 8;
#ifndef REGION_FRA_GER
        FONT_CUR->u = 0; /* again; not in France and Germany */
#endif
        FONT_CUR->cell_h = 0x10;
        break;
    case 6:
        font = menu_font2_widths;
        FONT_CUR->v = 0x30;
        FONT_CUR->cell_w = 8;
        FONT_CUR->cell_h = 8;
        break;
    }
    i = 0;
    x0 = x;
    clut += menu_font_clut;
    for (; (c = str[i]) != 0; i++) {
        if ((unsigned)(c - 0x21) < 0x5E) {
            if (c == 0x40) {
                x = (x / 8 + 1) * 8;
                continue;
            }
            w = FONT_WIDTH(font, c - 0x21);
            c = (c - 0x21) * 8;
            p = (SPRT *)(menu_text_sprts[disp_buf] + menu_text_count * 20);
            p->u0 = FONT_VAL(u) + c;
            /* FAKE(expr): FONT_VAL(cell_h) and cell_w by raw offset in these three lines; the field form allocates the registers differently */
            p->v0 = FONT_VAL(v) + (c >> 8) * FONT_VAL(cell_h);
            p->x0 = x;
            p->y0 = y;
            p->w = FONT_VAL(cell_w);
            p->h = FONT_VAL(cell_h);
            if (menu_print_reveal > 0) {
                if (str[i + 1] == 0) {
                    y -= FONT_VAL(cell_h) / 2;
                    p->clut = 0x7A8A;
                } else if (str[i + 2] == 0) {
                    p->clut = 0x7A89;
                } else {
                    p->clut = clut;
                }
            } else {
                p->clut = clut;
            }
            if (menu_font_prop == 1)
                x += w;
            else
                x += FONT_CUR->cell_w;
            if (menu_print_only > 0) {
                if (menu_text_count != 0 && i == menu_print_only - 1)
                    CatPrim((int *)(p - 1), (void *)p);
                if (i == menu_print_only - 1)
                    menu_text_count++;
            } else {
                if (menu_text_count != 0)
                    CatPrim((int *)(p - 1), (void *)p);
                menu_text_count++;
            }
        } else if (c == '\n') {
            y += FONT_CUR->cell_h + FONT_CUR->cell_h / 3;
            if (maxx < x)
                maxx = x;
            x = x0;
        } else if (c == ' ') {
            if (menu_font_prop == 1)
                x += font[0x5A];
            else
                x += FONT_CUR->cell_w;
        }
    }
    if (maxx < x)
        maxx = x;
    return maxx - x0;
}

/* France and Germany: two functions of their own (the second calls the
   first). */
#ifdef REGION_FRA_GER
/* Glyph number for an accented Latin-1 character (French or German
   letters, each release its own), -1 for any other code. */
int caption_accent_glyph(int c)
{
    switch (c) {
#ifdef REGION_FRA
    case 0xAB: return 0x5C;
    case 0xBB: return 0x5D;
    case 0xC9: return 0x70;
    case 0xE0: return 0x65;
    case 0xE2: return 0x63;
    case 0xE7: return 0x67;
    case 0xE8: return 0x6A;
    case 0xE9: return 0x62;
    case 0xEA: return 0x68;
    case 0xEE: return 0x6C;
    case 0xF4: return 0x73;
    case 0xF9: return 0x77;
    case 0xFB: return 0x76;
#else
    case 0xC4: return 0x6E;
    case 0xD6: return 0x79;
    case 0xDC: return 0x7A;
    case 0xDF: return 0x5F;
    case 0xE4: return 0x64;
    case 0xF6: return 0x74;
    case 0xFC: return 0x61;
#endif
    }
    return -1;
}

/* Queues string a0 at (x, y) as caption sprites in the caption font,
   accented letters through caption_accent_glyph; returns the widest line's
   width. */
int caption_queue_text(char *a0, int x, int y)
{
    unsigned char *font;
    unsigned char *str = (unsigned char *)a0;
    int c, i, x0, maxx, clut, g, w;
    SPRT *p;

    maxx = 0;
    FONT_CUR->cell_w = 7;
    FONT_CUR->u = 0;
    FONT_CUR->v = 0;
    FONT_CUR->cell_h = 0xE;
    clut = 0x7A8E;
    font = D_800B1234;
    i = 0;
    x0 = x;
    for (; (c = str[i]) != 0; i++) {
        if (c == 0x40) {
            x = (x / 8 + 1) * 8;
            continue;
        }
        g = caption_accent_glyph(c);
        if ((unsigned)(c - 0x21) < 0x5E || g > 0) {
            if (g > 0)
                c = g + 0x21;
            w = font[c - 0x21];
            c = (c - 0x21) * 8;
            p = (SPRT *)(caption_sprts[disp_buf] + caption_count * 20);
            p->u0 = FONT_VAL(u) + c;
            /* FAKE(expr): FONT_VAL(cell_h) and cell_w by raw offset in two of these lines; the field form allocates the registers differently in the French and German releases */
            p->v0 = FONT_VAL(v) + (c >> 8) * FONT_VAL(cell_h);
            p->x0 = x;
            p->y0 = y;
            p->w = FONT_VAL(cell_w);
            p->h = FONT_VAL(cell_h);
            p->clut = clut;
            x += w;
            if (caption_count != 0)
                CatPrim((int *)(p - 1), (void *)p);
            caption_count++;
        } else if (c == '\n') {
            y += FONT_CUR->cell_h + FONT_CUR->cell_h / 3;
            if (maxx < x)
                maxx = x;
            x = x0;
        } else if (c == ' ') {
            x += font[0x5A];
        }
    }
    if (maxx < x)
        maxx = x;
    return maxx - x0;
}
#endif

/* Typewriter text: draws the first d characters of string a at (b, c), the
   last two in brighter cluts (menu_print_reveal); returns 1 once the whole
   string is shown. */
int menu_print_typed(char *a, int b, int c, int d) { unsigned char *p = (unsigned char *)(a + d); unsigned char s = *p; *p = 0; menu_print_reveal = d; menu_print(a, b, c); menu_print_reveal = 0; *p = s; return s == 0; }

/* Draws only character d - 1 of string a, at its place in the string drawn
   at (b, c) (menu_print_only set to d during the call); returns
   1 when the string ends at a[d], 2 otherwise (also when d is 0). */
int menu_print_nth_char(char *a, int b, int c, int d) {
    if (d == 0)
        return 2;
    menu_print_only = d;
    menu_print(a, b, c);
    menu_print_only = 0;
    if (*(unsigned char *)(a + d) == 0)
        return 1;
    return 2;
}

/* Pad button icons: allocate the two buffers of ten textured quads at menu_button_quads and set them up
   as a row of 14-pixel cells (u 0..140, v 0xAA to 0xC0, tpage 7). */
void menu_buttons_init(void) {
    int i, j;

    for (i = 0; i < 2; i++) {
        menu_button_quads[i] = (POLY_FT4 *)sys_heap_alloc(0x190);
        for (j = 0; j < 10; j++) {
            POLY_FT4 *p = menu_button_quads[i] + j;
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 7;
            p->u0 = j * 14;
            p->v0 = 0xAA;
            p->u1 = j * 14 + 14;
            p->v1 = 0xAA;
            p->u2 = j * 14;
            p->v2 = 0xC0;
            p->u3 = j * 14 + 14;
            p->v3 = 0xC0;
        }
    }
}

/* Draws pad button icon idx (shown inside texts such as "YES : START
   Button"; the key-config screen draws 0 to 5): places quad idx of the current buffer at (x, y) with clut 0x7918 for idx < 6,
   else 0x7916 (one higher when bright) and link it into the ordering table. */
void menu_draw_button(int idx, int bright, short x, short y) {
    POLY_FT4 *p = menu_button_quads[disp_buf] + idx;

    if (idx < 6) {
        p->clut = 0x7918;
    } else {
        p->clut = 0x7916;
    }
    if (bright) {
        p->clut++;
    }
    p->x1 = x + 14;
    p->y2 = y + 0x16;
    p->x3 = x + 14;
    p->y3 = y + 0x16;
    p->x0 = x;
    p->x2 = x;
    p->y0 = y;
    p->y1 = y;
    addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf], p);
}

/* Allocates the window records win_recs, the menu line records and the
   menu boxes, and sets up the boxes, the line and tile prims and the page
   title. */
void win_init(void) {
    win_recs = (Win *)sys_heap_alloc(0x18 * sizeof(Win));
    menu_line_recs = (char *)sys_heap_alloc(0x900);
    menu_boxes = (MenuBox *)sys_heap_alloc(0x2D0);
    menu_boxes_init();
    menu_line_prims_init();
    menu_tile_prims_init();
    menu_title_init();
}

/* Allocates and sets up the two buffers of 128 green LINE_F2 prims of the
   menu lines (menu_line_prims). */
void menu_line_prims_init(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        menu_line_prims[i] = (LINE_F2 *)sys_heap_alloc(0x800);
        for (j = 0; j < 0x80; j++) {
            LINE_F2 *p = menu_line_prims[i] + j;
            setTagLen(p, 3);
            *(u_long *)&p->r0 = 0x40000000;
            SetSemiTrans(p, 0);
            p->g0 = 0xFF;
            p->r0 = 0;
            p->b0 = 0;
        }
    }
}

/* Allocates and sets up the two buffers of 192 TILE prims (menu_tile_prims)
   used by the menu boxes. */
void menu_tile_prims_init(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        menu_tile_prims[j] = (TILE *)sys_heap_alloc(0xC00);
        for (i = 0; i < 0xC0; i++) {
            SetTile(menu_tile_prims[j] + i);
        }
    }
}

/* Steps a menu box (one of menu_boxes) and draws it: steps the animation of the record at arg by its state byte (+7) and timer
   (+0x10): states 1 and 5 interpolate the position toward +0x14..+0x1A over
   16 steps, state 2 grows the size, states 3 and 4 shrink it; then calls
   menu_box_draw_frame or menu_box_draw_crosshair by flag 4. State 9 does nothing. Returns
   no value although declared int. */
/* PROTO: declared int although it returns no value */
int menu_box_step(MenuBox *arg)
{
    MenuBox *p = arg;
    unsigned char type;
    int t;

    type = p->state;
    t = p->timer;

    if (type == 9)
        RETURN_UNSET;

    if (type == 1 || type == 5) {
        p->x = p->sx + ((p->tx - p->sx) * t >> 4);
        p->y = p->sy + ((p->ty - p->sy) * t >> 4);
        if (p->w != 0) {
            p->w = p->sw + ((p->tw - p->sw) * t >> 4);
            p->h = p->sh + ((p->th - p->sh) * t >> 4);
        }
        if (t == 0x10) {
            if (p->state != 5 && p->w == 0)
                p->state = 2;
            else
                p->state = 0;
            p->timer = 0;
        } else {
            p->timer = p->timer + 1;
        }
    } else if (type == 2) {
        if (t < 0x18) {
            if (t < 8) {
                p->w = 8 - t;
                p->h = (p->th * t) >> 3;
            } else if (t < 0x10) {
                p->h = 0x10 - ((t - 8) << 1);
                p->w = (p->tw * (t - 8)) >> 3;
            } else if (t < 0x18) {
                p->w = (p->tw * (t - 0x10)) >> 3;
                p->h = (p->th * (t - 0x10)) >> 3;
            }
        }
        if (t == 0x18) {
            p->timer = -1;
            p->state = 0;
            p->w = p->tw;
            p->h = p->th;
        }
        p->timer = p->timer + 1;
    } else if (type == 3 || type == 4) {
        if (t < 0x10) {
            p->w = (p->w * 3) >> 2;
            p->h = (p->h * 3) >> 2;
        }
        if (t == 0x10) {
            p->timer = -1;
            p->w = 0;
            p->h = 0;
            if (p->state == 3) {
                p->state = 1;
            } else if (p->state == 4) {
                p->state = 0;
            }
        }
        p->timer = p->timer + 1;
    }

    if (p->flags & 4)
        menu_box_draw_frame(p);
    else
        menu_box_draw_crosshair(p);
    FELL_OFF(0);
}

/* Draws the record's box as an outline with cross-hair lines: six TILEs
   taken from the current prim buffer at menu_tile_count (top, left, right and
   bottom edges, then a vertical and a horizontal line through the centre,
   which span the whole screen when the record's kind is 1), coloured from
   the record, chained and added to the back or front ordering-table entry
   by flag bit 0. */
void menu_box_draw_crosshair(MenuBox *src)
{
    int x0, y0;
    int w, h;
    int i;
    TILE *p;

    x0 = src->x - (s16)src->w / 2;
    y0 = src->y - (s16)src->h / 2;
    w = (s16)src->w;
    h = (s16)src->h;
    p = (TILE *)((u8 *)menu_tile_prims[disp_buf] + menu_tile_count * 0x10);

    for (i = 0; i < 6; i++) {
        p[i].code &= 0xFD;
        p[i].r0 = src->r;
        p[i].g0 = src->g;
        p[i].b0 = src->b;
    }

    p->x0 = x0;
    p->y0 = y0;
    p->w = w;
    p->h = 2;
    p++;
    menu_tile_count++;

    p->x0 = x0;
    p->y0 = y0;
    p->w = 1;
    p->h = h;
    p++;
    menu_tile_count++;

    p->x0 = x0 + w;
    p->y0 = y0;
    p->w = 1;
    p->h = h;
    p++;
    menu_tile_count++;

    p->x0 = x0;
    p->y0 = y0 + h;
    p->w = w + 1;
    p->h = 2;
    p++;
    menu_tile_count++;

    if (src->kind == 1) {
        p->x0 = src->x;
        p->y0 = 0;
        p->w = 1;
        p->h = 0x1E0;
    } else {
        p->x0 = src->x;
        p->y0 = y0;
        p->w = 1;
        p->h = h;
    }

    menu_tile_count++;
    p++;

    if (src->kind == 1) {
        p->x0 = 0;
        p->y0 = src->y;
        p->w = 0x140;
        p->h = 2;
    } else {
        p->x0 = x0;
        p->y0 = src->y;
        p->w = w;
        p->h = 2;
    }

    setaddr(p - 5, p - 4);
    setaddr(p - 4, p - 3);
    setaddr(p - 3, p - 2);
    setaddr(p - 2, p - 1);
    setaddr(p - 1, p);

    menu_tile_count++;

    if (src->flags & 1) {
        AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x1FFC),
                      (P_TAG *)(p - 5), (P_TAG *)p);
    } else {
        AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 8),
                      (P_TAG *)(p - 5), (P_TAG *)p);
    }
}

/* Builds a four-TILE frame around the record's box (fill, inner shade and
 * two edge lines) and links the four prims with CatPrim/AddPrims, into the
 * front or back ordering-table entry by flag bits 1 and 0. */
void menu_box_draw_frame(MenuBox *s)
{
    TILE *p;
    short sw, h;
    int wv, t0, yy, t1, w2, hv;
    u16 ux, uy;

    sw = s->w;
    p = (TILE *)menu_tile_prims[disp_buf] + menu_tile_count;
    h = s->h;
    t0 = s->x - sw / 2;
    wv = sw;
    yy = s->y - h / 2;

    p->x0 = t0;
    p->y0 = yy;
    w2 = wv;
    if (wv <= 0) w2 = 1;
    {
        int h1 = h > 0 ? h : 1;
        p->w = w2;
        p->h = h1;
    }
    p->code &= 0xFD;
    p->r0 = s->r;
    p->g0 = s->g;
    p->b0 = s->b;

    p++;
    p->x0 = t0 + 1;
    p->y0 = yy + 2;
    menu_tile_count = menu_tile_count + 1;
    t1 = yy;
    w2 = wv - 2;
    if (w2 <= 0) w2 = 1;
    hv = h - 4;
    if (hv <= 0) hv = 1;
    p->w = w2;
    p->h = hv;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code &= 0xFD;

    menu_tile_count = menu_tile_count + 1;
    p++;

    if (s->kind == 1) {
        ux = s->x;
        hv = 1;
        p->w = hv;
        hv = 0x1E0;
        p->y0 = 0;
        p->h = hv;
        p->x0 = ux;
    } else {
        ux = s->x;
        hv = 1;
        p->w = hv;
        hv = yy + h;
        p->y0 = t1;
        p->h = hv;
        p->x0 = ux;
    }
    p->code &= 0xFD;
    p->r0 = s->r;
    p->g0 = s->g;
    p->b0 = s->b;
    menu_tile_count = menu_tile_count + 1;
    p++;

    if (s->kind == 1) {
        p->x0 = 0;
        uy = s->y;
        hv = 0x140;
        p->w = hv;
        hv = 2;
        p->h = hv;
        p->y0 = uy;
    } else {
        p->x0 = t0;
        uy = s->y;
        hv = t0 + wv;
        p->w = hv;
        hv = 2;
        p->h = hv;
        p->y0 = uy;
    }
    p->code &= 0xFD;
    p->r0 = s->r;
    p->g0 = s->g;
    p->b0 = s->b;
    menu_tile_count = menu_tile_count + 1;

    if (s->flags & 2) {
        TILE *a, *b, *d;
        d = p - 1;
        CatPrim((int *)d, (void *)p);
        a = p - 3;
        b = p - 2;
        CatPrim((int *)a, (void *)b);
        if (s->flags & 1) {
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x1FF8), (P_TAG *)a, (P_TAG *)b);
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x1FFC), (P_TAG *)d, (P_TAG *)p);
        } else {
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 8), (P_TAG *)a, (P_TAG *)b);
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 8), (P_TAG *)d, (P_TAG *)p);
        }
    } else {
        TILE *a, *b, *c;
        a = p - 3;
        b = p - 2;
        CatPrim((int *)a, (void *)b);
        c = p - 1;
        CatPrim((int *)b, (void *)c);
        CatPrim((int *)c, (void *)p);
        if (s->flags & 1) {
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 0x1FFC), (P_TAG *)a, (P_TAG *)p);
        } else {
            AddPrims((P_TAG *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 8), (P_TAG *)a, (P_TAG *)p);
        }
    }
}

/* Set bytes 4 to 6 of the twenty 0x24-byte records at menu_boxes to 0, 0x80, 0x40. */
void menu_boxes_init(void) {
    int i;

    for (i = 0; i < 20; i++) {
        menu_boxes[i].r = 0;
        menu_boxes[i].g = 0x80;
        menu_boxes[i].b = 0x40;
    }
}

/* Draws a coloured band across menu box src (centred, at its top or a
   quarter down by a1; colour by a2) behind the label printed on it, and
   sets the menu font for that label. */
void menu_box_band(MenuBox *src, int a1, int a2)
{
    TILE *dst;
    int idx;
    int pos;
    int vx;
    int y;
    int ytop;

    if (src->state != 0) {
        return;
    }

    menu_font_clut = -0x174;
    idx = disp_buf;
    pos = menu_tile_count;
    menu_font = 0;
    menu_font_prop = 1;
    dst = (TILE *)menu_tile_prims[idx] + pos;

    vx = src->x - (s16)src->w / 2 + 1;

    if (a1 == 0) {
        y = src->y - (s16)src->h / 2 + 2;
    } else if (a1 == 1) {
        y = src->y;
    } else {
        ytop = src->y + 4;
        y = ytop - src->h / 4;
    }
    dst->x0 = vx;
    dst->y0 = y;

    dst->w = src->w - 2;
    dst->h = src->h / 4 - 4;
    dst->code &= 0xFD;

    if (a2 == 5) {
        dst->r0 = 0xFF;
        dst->g0 = 0x9F;
        dst->b0 = 0x3F;
    } else if (a2 == 4) {
        dst->r0 = 0xFF;
        dst->g0 = 0x67;
        dst->b0 = 0x3F;
    } else if (a2 == 8) {
        dst->r0 = 0xE7;
        dst->g0 = 0xD7;
        dst->b0 = 0x3F;
    } else if (a2 == 0) {
        dst->r0 = 0;
        dst->g0 = 0xFF;
        dst->b0 = 0;
    } else if (a2 == 6) {
        dst->r0 = 0xFF;
        dst->g0 = 0xFF;
        dst->b0 = 0xFF;
    } else if (a2 == -0x16E) {
        dst->r0 = 0;
        dst->g0 = 0xEF;
        dst->b0 = 0xEF;
    }

    addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 1, dst);
    menu_tile_count = menu_tile_count + 1;
}

/* Steps and draws the windows: only the active one while it is opening or
   closing, else all win_count of them; counts win_frame. */
void win_update_all(void) {
    int i;
    if (win_count == 0) {
        win_frame = 0;
        return;
    }
    if (win_active >= 0 && win_recs[win_active].state != 1) {
        win_update((intptr_t)&win_recs[win_active]);
    } else {
        win_active = -1;
        for (i = 0; i < win_count; i++) {
            win_update((intptr_t)&win_recs[i]);
        }
    }
    win_frame++;
}

/* Steps window record p by its state (byte 2): draws it (1) or runs one of
   the four open/close animations. */
int win_update(intptr_t p) {
    switch (((Win *)p)->state) {
    case 1:
        win_draw((char *)p);
        break;
    case 3:
        win_anim_xywh((char *)p);
        break;
    case 2:
        win_anim_whxy((char *)p);
        break;
    case 5:
        win_anim_yxwh((char *)p);
        break;
    case 4:
        win_anim_whyx((char *)p);
        break;
    case 0:
        break;
    }
    FELL_OFF(0);
}
