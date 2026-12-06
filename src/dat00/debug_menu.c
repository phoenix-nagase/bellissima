#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Scratchpad word i, and the record scratch_save_buf points to. */
#define SPW(i) (*(int *)(SCRATCHPAD(0) + (i) * 4))
#define REC66A4 ((DbgScratchSave *)scratch_save_buf)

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
    u8 *b = (u8 *)disp_slots;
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
        disp_cur_slot = (char *)rec;
        scratch_save_buf = (char *)src;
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
                    u8 *e = (u8 *)disp_slots;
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
                    s = (int *)disp_slots[4].rec;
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
                    disp_cur_slot = (char *)&disp_slots[4];
                    scratch_save_buf = (char *)s;
                    SPW(13) = s[13];
                    SPW(14) = s[14];
                    SPW(15) = s[15];
                    SPW(16) = s[16];
                    SPW(17) = s[17];
                    SPW(18) = s[18];
                    if (++s[6] >= 4)
                        s[6] = 0;

                    REC66A4->font_entry = (FontEntry *)((char *)font_table + REC66A4->font_idx * 0x18);
                    REC66A4->font_idx = REC66A4->font_idx;
                    REC66A4->f1C = REC66A4->font_entry->set->clut;
                    REC66A4->f20 = REC66A4->font_entry->cell_h;
                    REC66A4->f24 = REC66A4->font_entry->set->page;
                    REC66A4->f38 = REC66A4->font_entry->alt_set->page;
                    REC66A4->f28 = REC66A4->font_entry->set->row_w;
                    REC66A4->f3C = REC66A4->font_entry->alt_set->row_w;
                    REC66A4->f2C = REC66A4->font_entry->set->u;
                    REC66A4->f30 = REC66A4->font_entry->set->v;
                    REC66A4->f34 = REC66A4->font_entry->cell_w;
                    REC66A4->f40 = REC66A4->font_entry->alt_set->u;
                    REC66A4->f44 = REC66A4->font_entry->alt_set->v;
                    REC66A4->f48 = REC66A4->font_entry->wide_w;

                    {
                        DbgScratchSave *r = REC66A4;
                        SPW(5) = (intptr_t)r->font_entry;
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
                        r->font_entry = (FontEntry *)SPW(5);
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
                    int *t = (int *)disp_slots[5].rec;
                    disp_cur_slot = (char *)&disp_slots[5];
                    scratch_save_buf = (char *)t;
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
                    u8 *e = (u8 *)(dbg_map_win * 0x6A8 + (intptr_t)disp_slots);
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
                    RETURN_UNSET;
                case 1:
                    disp_slot_close((char *)rec);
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
        ((DbgBlock *)b)->win_flags = fl | 0x200;
        ((DbgBlock *)b)->win_x = dbg_cursor_x / 256 - 3;
        ((DbgBlock *)b)->win_y = dbg_cursor_y / 256 - 3;
        disp_slot_set_envs(rec);
    }
}
