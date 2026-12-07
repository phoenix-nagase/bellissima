#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/cam.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

#define REC66A4 ((FontState *)scratch_save_buf)

/* debug_menu's .bss, 0x800B8C48-0x800B8C88: the menu's entries, by index
   into dbg_menu_labels. */
static int dbg_menu_items[16];

/* debug_menu's .data, 0x800ACED8-0x800ACF48. */
char *dbg_menu_labels[12] = {
    "%F1%C7ROOT MENU\n",
    "\225\302\202\266\202\351\n",
    "\203f\203o\203b\203O\212J\225\302\n",
    "\203f\203o\203b\203O\223\340\227e\n",
    "FONT\221\326\202\246\n",
    "TITLE\216\300\215s\n",
    "BRIEFING\216\300\215s\n",
    "GAME\216\300\215s\n",
    "\221\316\222n\202l\202`\202o\n",
    "\230A\216\313\223\271\217\352\n",
    "\203A\203g\203\211\203N\203g\n",
    "\216\251\227R\203J\203\201\203\211\n",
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

/* debug_menu's uninitialised data: commons, which the linker places. */
int dbg_map_win;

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
    DispSlot *b = disp_slots;
    int fl = b[5].flags;
    u8 *rec = (u8 *)&b[5];
    int sel;
    int i;

    if (fl & 2) {
        FontState *save = (FontState *)scratch_save_buf;
        FontState *src;
        int v2, v3, v7, v8, v14, v18;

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

        src = (FontState *)b[5].rec;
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
        FONT_CUR->cell_h = v8;
        FONT_CUR->glyph_set = src->glyph_set;
        FONT_CUR->row_w = src->row_w;
        FONT_CUR->u = src->u;
        FONT_CUR->v = src->v;
        FONT_CUR->cell_w = src->cell_w;
        v14 = src->alt_glyph_set;
        disp_cur_slot = (char *)rec;
        scratch_save_buf = (char *)src;
        FONT_CUR->clut = v7;
        FONT_CUR->alt_glyph_set = v14;
        FONT_CUR->alt_row_w = src->alt_row_w;
        FONT_CUR->alt_u = src->alt_u;
        FONT_CUR->alt_v = src->alt_v;
        v18 = src->wide_w;
        FONT_CUR->x = v2;
        FONT_CUR->y = v3;
        FONT_VAL(wide_w) = v18;

        sel = -1;
        if (dbg_win_hover == b[5].id && dbg_win_hit_part == 0) {
            int j;
            for (j = 0; j < dbg_menu_count; j++) {
                if (dbg_cursor_rel_y >= FONT_VAL(home_y) + j * FONT_VAL(cell_h) && dbg_cursor_rel_y < FONT_VAL(home_y) + j * FONT_VAL(cell_h) + FONT_VAL(cell_h)) {
                    sel = j;
                    break;
                }
            }
            if ((dbg_cursor_buttons & 0x200000) && sel >= 0) {
                switch (dbg_menu_items[sel]) {
                case 2: {
                    DispSlot *e = disp_slots;
                    int f = e[4].flags;
                    if (f & 2)
                        disp_slot_close(&e[4]);
                    else
                        e[4].flags = f | 0x200;
                    break;
                }
                case 3:
                    if (++dbg_info_page >= 2)
                        dbg_info_page = 0;
                    break;
                case 4: {
                    FontState *s;

                    {
                        FontState *save = (FontState *)scratch_save_buf;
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
                    }
                    s = (FontState *)disp_slots[4].rec;
                    FONT_VAL(x) = s->x;
                    FONT_VAL(y) = s->y;
                    FONT_VAL(home_x) = s->home_x;
                    FONT_VAL(home_y) = s->home_y;
                    FONT_VAL(color) = s->color;
                    FONT_VAL(src) = s->src;
                    FONT_VAL(font_no) = s->font_no;
                    FONT_VAL(clut) = s->clut;
                    FONT_VAL(cell_h) = s->cell_h;
                    FONT_VAL(glyph_set) = s->glyph_set;
                    FONT_VAL(row_w) = s->row_w;
                    FONT_VAL(u) = s->u;
                    FONT_VAL(v) = s->v;
                    disp_cur_slot = (char *)&disp_slots[4];
                    scratch_save_buf = (char *)s;
                    FONT_CUR->cell_w = s->cell_w;
                    FONT_CUR->alt_glyph_set = s->alt_glyph_set;
                    FONT_CUR->alt_row_w = s->alt_row_w;
                    FONT_CUR->alt_u = s->alt_u;
                    FONT_CUR->alt_v = s->alt_v;
                    FONT_CUR->wide_w = s->wide_w;
                    if (++s->font_no >= 4)
                        s->font_no = 0;

                    REC66A4->src = (FontEntry *)((char *)font_table + REC66A4->font_no * 0x18);
                    REC66A4->font_no = REC66A4->font_no;
                    REC66A4->clut = REC66A4->src->set->clut;
                    REC66A4->cell_h = REC66A4->src->cell_h;
                    REC66A4->glyph_set = REC66A4->src->set->page;
                    REC66A4->alt_glyph_set = FONT_ALT(REC66A4->src, page);
                    REC66A4->row_w = REC66A4->src->set->row_w;
                    REC66A4->alt_row_w = FONT_ALT(REC66A4->src, row_w);
                    REC66A4->u = REC66A4->src->set->u;
                    REC66A4->v = REC66A4->src->set->v;
                    REC66A4->cell_w = REC66A4->src->cell_w;
                    REC66A4->alt_u = FONT_ALT(REC66A4->src, u);
                    REC66A4->alt_v = FONT_ALT(REC66A4->src, v);
                    REC66A4->wide_w = REC66A4->src->wide_w;

                    {
                        FontState *r = REC66A4;
                        FONT_VAL(src) = r->src;
                        FONT_VAL(font_no) = r->font_no;
                        FONT_VAL(clut) = r->clut;
                        FONT_VAL(glyph_set) = r->glyph_set;
                        FONT_VAL(row_w) = r->row_w;
                        FONT_VAL(cell_h) = r->cell_h;
                        FONT_VAL(u) = r->u;
                        FONT_VAL(v) = r->v;
                        FONT_VAL(cell_w) = r->cell_w;
                        FONT_VAL(alt_glyph_set) = r->alt_glyph_set;
                        FONT_VAL(alt_row_w) = r->alt_row_w;
                        FONT_VAL(alt_u) = r->alt_u;
                        FONT_VAL(alt_v) = r->alt_v;
                        FONT_VAL(wide_w) = r->wide_w;
                        r->x = FONT_VAL(x);
                        r->y = FONT_VAL(y);
                        r->home_x = FONT_VAL(home_x);
                        r->home_y = FONT_VAL(home_y);
                        r->color = FONT_VAL(color);
                        r->src = (FontEntry *)FONT_VAL(src);
                        r->font_no = FONT_VAL(font_no);
                        r->cell_h = FONT_VAL(cell_h);
                        r->glyph_set = FONT_VAL(glyph_set);
                        r->row_w = FONT_VAL(row_w);
                        r->u = FONT_VAL(u);
                        r->v = FONT_VAL(v);
                        r->cell_w = FONT_VAL(cell_w);
                        r->alt_glyph_set = FONT_VAL(alt_glyph_set);
                        r->alt_row_w = FONT_VAL(alt_row_w);
                        r->alt_u = FONT_VAL(alt_u);
                        r->alt_v = FONT_VAL(alt_v);
                        r->wide_w = FONT_VAL(wide_w);
                    }
{
                    FontState *t = (FontState *)disp_slots[5].rec;
                    disp_cur_slot = (char *)&disp_slots[5];
                    scratch_save_buf = (char *)t;
                    FONT_CUR->x = FONT_AT(t, x);
                    FONT_CUR->y = FONT_AT(t, y);
                    FONT_CUR->home_x = FONT_AT(t, home_x);
                    FONT_CUR->home_y = FONT_AT(t, home_y);
                    FONT_CUR->color = FONT_AT(t, color);
                    FONT_CUR->src = FONT_AT(t, src);
                    FONT_CUR->font_no = FONT_AT(t, font_no);
                    FONT_CUR->clut = FONT_AT(t, clut);
                    FONT_CUR->cell_h = FONT_AT(t, cell_h);
                    FONT_CUR->glyph_set = FONT_AT(t, glyph_set);
                    FONT_CUR->row_w = FONT_AT(t, row_w);
                    FONT_CUR->u = FONT_AT(t, u);
                    FONT_CUR->v = FONT_AT(t, v);
                    FONT_CUR->cell_w = FONT_AT(t, cell_w);
                    FONT_CUR->alt_glyph_set = FONT_AT(t, alt_glyph_set);
                    FONT_CUR->alt_row_w = FONT_AT(t, alt_row_w);
                    FONT_CUR->alt_u = FONT_AT(t, alt_u);
                    FONT_CUR->alt_v = FONT_AT(t, alt_v);
                    FONT_CUR->wide_w = FONT_AT(t, wide_w);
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
                    DispSlot *e = (DispSlot *)(dbg_map_win * 0x6A8 + (intptr_t)disp_slots);
                    int f = e->flags;
                    if (f & 2)
                        disp_slot_close(e);
                    else
                        e->flags = f | 0x200;
                    break;
                }
                case 11:
                    cam_mode = 0;
                    cam_target = 0;
                    RETURN_UNSET;
                case 1:
                    disp_slot_close((DispSlot *)rec);
                    RETURN_UNSET;
                }
            }
        }
        for (i = 0; i < dbg_menu_count; i++) {
            if (sel > 0 && i == sel)
                font_printf("%C15");
            font_printf(dbg_menu_labels[dbg_menu_items[i]]);
            if (sel > 0 && i == sel)
                font_printf("%C7");
        }
    } else if (dbg_win_hover < 0 && (dbg_cursor_buttons & 0x400000)) {
        b[5].flags = fl | 0x200;
        b[5].x = dbg_cursor_x / 256 - 3;
        b[5].y = dbg_cursor_y / 256 - 3;
        disp_slot_set_envs(rec);
    }
}
