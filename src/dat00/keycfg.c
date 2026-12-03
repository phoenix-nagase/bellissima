#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Options screen (title menu entry 3): runs the sub-screen chosen by
   opt_screen (1 KEY CONFIG, 2 GAME CONFIG, 3 ADJUST SCREEN, 4 MODEL DISPLAY,
   5 MUSIC PLAYER), or the options list itself for 0. */
void opt_update(void)
{
    if (title_screen_new == 1) {
        title_screen_new = 0;
        opt_enter();
    }

    switch (opt_screen) {
    case 0:
        menu_title = 0x17;
        break;
    case 1:
        keycfg_update();
        return;
    case 2:
        gamecfg_update();
        return;
    case 3:
        opt_adjust_screen();
        return;
    case 4:
        viewer_update();
        return;
    case 5:
        sndtest_update();
        return;
    }

    opt_menu_update();
}

/* Options list: draws EXIT, KEY CONFIG, GAME CONFIG, ADJUST SCREEN and,
   when unlocked (bits 3 and 2 of byte 0x201 of save_sys_rec), MODEL DISPLAY and
   MUSIC PLAYER; moves opt_cursor and on confirm sets opt_screen to it. */
int opt_menu_update(void)
{
    D_800B8178 = 0x10;
    menu_font = 1;
    menu_font_prop = 1;

    if (opt_cursor == 0)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print((int)D_800B73E0, 0x20, 0x20);

    if (opt_cursor == 1)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print((int)str_key_config, 0x20, 0x40);

    if (opt_cursor == 2)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print((int)str_game_config, 0x20, 0x60);

    if (opt_cursor == 3)
        menu_font_clut = 0;
    else
        menu_font_clut = 7;
    menu_print((int)str_adjust_screen, 0x20, 0x80);

    if (save_sys_rec->unlocks & 8) {
        if (opt_cursor == 4)
            menu_font_clut = 0;
        else
            menu_font_clut = 7;
        menu_print((int)str_model_display, 0x20, 0xA0);
    }
    if (save_sys_rec->unlocks & 4) {
        if (opt_cursor == 5)
            menu_font_clut = 0;
        else
            menu_font_clut = 7;
        menu_print((int)str_music_player, 0x20, 0xC0);
    }

    if (title_wipe == 0) {
        int keys = pad_pressed;
        if (keys & 0x400000) {
            int st;
            int ns;
            snd_play(0, 0x54, 0x54);
            st = opt_cursor;
            ns = st + 1;
            opt_cursor = ns;
            if (!(save_sys_rec->unlocks & 8) && ns == 4)
                opt_cursor = st + 2;
            if (!(save_sys_rec->unlocks & 4) && opt_cursor == 5)
                opt_cursor = 6;
            if (opt_cursor >= 6)
                opt_cursor = 0;
        } else if (keys & 0x200000) {
            int ns;
            snd_play(0, 0x54, 0x54);
            ns = opt_cursor - 1;
            opt_cursor = ns;
            if (ns < 0)
                opt_cursor = 5;
            if (!(save_sys_rec->unlocks & 4) && opt_cursor == 5)
                opt_cursor = 4;
            if (!(save_sys_rec->unlocks & 8) && opt_cursor == 4)
                opt_cursor = 3;
        }
    }

    {
        int k2 = pad_pressed;
        if (k2 & 0x6000000) {
            int st;
            int a;
            st = opt_cursor;
            title_wipe = 2;
            a = 1;
            if (st == 0) {
                opt_cursor = 0xF;
                a = 2;
            }
            snd_play(a, 0x54, 0x54);
        } else if (k2 & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            title_wipe = 2;
            opt_cursor = 0xF;
        }
    }

    if (title_wipe == 3) {
        int st = opt_cursor;
        D_800B854C = 1;
        opt_screen = st;
        if (st == 0xF) {
            title_screen = 0;
            title_screen_new = 1;
        }
    }
}

/* KEY CONFIG entry: clears the cursor state and reads MODE, TYPE,
   RESPONSE, VIBRATION and YAW TYPE back from the pad flags (pad_mode_flags,
   pad_opt_flags) and the current bindings, for the connected pad_type. */
void keycfg_init(void)
{
    keycfg_custom_btn = 0;
    keycfg_custom_row = 0;
    keycfg_custom_edit = 0;
    keycfg_custom_sel = 0;
    keycfg_calib_stage = 0;
    keycfg_val_moved = 0;
    keycfg_row = 0;
    keycfg_item = 0;
    keycfg_val = 0;
    keycfg_val_count = 0;
    keycfg_yaw_type = 0;
    if (pad_mode_flags & 1)
    {
        keycfg_mode = 0;
    }
    else
    {
        keycfg_mode = 1;
    }
    keycfg_select_pad();
    keycfg_type = 0;
    if (pad_type == 3 || pad_type == 4 || pad_type == 5)
    {
        if (pad_mode_flags & 4)
        {
            keycfg_type = 1;
        }
    }
    else
    {
        if (*keycfg_binds & 0x10)
        {
            keycfg_type = 1;
        }
    }
    if (pad_type == 2)
    {
        if (*(keycfg_binds + 2) & 0x80)
        {
            keycfg_type += 2;
        }
    }
    if (pad_type == 3 || pad_type == 5)
    {
        if (keycfg_axes[2] == 1)
        {
            keycfg_type += 2;
        }
        if (pad_mode_flags & 8)
        {
            keycfg_type = 4;
            keycfg_rows = &keycfg_rows_joystick_e;
            keycfg_row_count = 4;
        }
        if (pad_opt_flags & 1)
        {
            keycfg_yaw_type = 1;
        }
    }
    if (pad_type != 0)
    {
        if (pad_type == 5)
        {
            keycfg_pad_type = 3;
        }
        else
        {
            keycfg_pad_type = pad_type;
        }
    }
    keycfg_response = 1;
    if (pad_opt_flags & 2)
    {
        keycfg_response = 0;
    }
    else if (pad_opt_flags & 4)
    {
        keycfg_response = 2;
    }
    if (pad_opt_flags & 8)
    {
        GameState *p = game_state;
        keycfg_vibration = 1;
        p->flags &= ~8;
    }
    else
    {
        GameState *p = game_state;
        int v = p->flags;
        keycfg_vibration = 0;
        p->flags = v | 8;
    }
    keycfg_apply_type();
}

/* Points keycfg_binds to keycfg_rows at the tables of the connected
   pad_type (1 to 5) after zeroing the eye and target of cam_view and
   setting the eye's z to -0xAF0. */
void keycfg_select_pad(void)
{
    int state;
    char *base;
    unsigned char *b40;

    state = pad_type;
    cam_view.eye.vz = -0xAF0;
    cam_view.eye.vx = 0;
    cam_view.eye.vy = 0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;

    if (state == 1) {
        keycfg_binds = (unsigned short *)pad_cfg_digital;
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_digital;
        keycfg_btn_count = 0xE;
        keycfg_type_count = 2;
        keycfg_label_pos = keycfg_label_pos_digital;
        keycfg_label_pos_edit = keycfg_label_pos_digital;
        keycfg_btn_points = keycfg_btn_points_digital;
        keycfg_row_count = 4;
        {
            void *ptr = keycfg_rows_digital;
            keycfg_calib_needed = 0;
            keycfg_rows = ptr;
        }
    } else if (state == 2) {
        unsigned char t;

        base = (char *)pad_cfg_negcon;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_axes = b40;
        t = keycfg_mode;
        keycfg_binds = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_negcon;
        keycfg_btn_count = 0xC;
        keycfg_calib_needed = 1;
        if (!t) {
            keycfg_type_count = 2;
        } else {
            keycfg_type_count = 4;
        }
        keycfg_label_pos = keycfg_label_pos_negcon;
        keycfg_label_pos_edit = keycfg_label_pos_negcon;
        keycfg_btn_points = keycfg_btn_points_negcon;
        keycfg_row_count = 5;
        keycfg_rows = keycfg_rows_negcon;
    } else if (state == 3 || state == 5) {
        int t;

        base = (char *)pad_cfg_joystick;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_binds = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_joystick;
        keycfg_btn_count = 0x16;
        keycfg_calib_needed = 1;
        keycfg_type_count = 5;
        keycfg_label_pos = keycfg_label_pos_joystick;
        keycfg_label_pos_edit = keycfg_label_pos_edit_joystick;
        t = pad_mode_flags;
        keycfg_axes = b40;
        keycfg_btn_points = keycfg_btn_points_joystick;
        if (t & 8) {
            keycfg_row_count = 4;
            keycfg_rows = (void *)keycfg_rows_joystick_e;
        } else {
            if (!keycfg_mode) {
                keycfg_row_count = 5;
                keycfg_rows = (void *)keycfg_rows_joystick;
            } else {
                keycfg_row_count = 6;
                keycfg_rows = (void *)keycfg_rows_joystick_m1;
            }

        }
    } else if (state == 4) {
        base = (char *)pad_cfg_analog;
        b40 = (unsigned char *)(base + 0x40);
        keycfg_binds = (unsigned short *)base;
        D_800B7B54 = (unsigned char *)(base + 0x44);
        keycfg_btn_bit = (unsigned char *)keycfg_btn_bits_analog;
        keycfg_btn_count = 0x16;
        keycfg_calib_needed = 1;
        keycfg_label_pos = keycfg_label_pos_analog;
        keycfg_label_pos_edit = keycfg_label_pos_analog;
        keycfg_btn_points = keycfg_btn_points_analog;
        keycfg_row_count = USA_JPN(5, 6);
        {
            void *ptr = keycfg_rows_analog;
            keycfg_axes = b40;
            keycfg_type_count = 2;
            keycfg_rows = ptr;
        }
    } else {
        return;
    }
}

/* KEY CONFIG screen (opt_screen 1): re-enters on a pad change, runs the
   stick calibration (keycfg_item 8), otherwise moves the cursor, runs the
   current row's handler, draws the pad model and every row in keycfg_rows,
   then the button labels. */
void keycfg_update(void)
{
    int mode;
    int i;

    mode = pad_type;
    if (mode == 5)
        mode = 3;

    if (mode != keycfg_pad_type && pad_type != 0)
        D_800B854C = 1;

    if (D_800B854C == 1) {
        D_800B854C = 0;
        keycfg_init();
    }

    menu_title = 0x14;
    if (pad_type == 0) {
        if (frame_counter & 0x10)
            menu_print((int)str_no_pad, 0x60, 0xC8);
        return;
    }

    if (keycfg_item == 8) {
        menu_title = 0x1B;
        keycfg_calib_update();
        keycfg_save_record();
        return;
    }

    menu_font = 1;
    menu_font_prop = 1;
    keycfg_move_cursor();

    if ((pad_pressed & 0x8000000) && keycfg_item == 0)
        snd_play(2, 0x54, 0x54);

    switch (keycfg_item) {
    case 0:
        keycfg_exit_update();
        keycfg_exit_store();
        break;
    case 1:
        keycfg_mode_update();
        break;
    case 2:
        keycfg_type_update();
        break;
    case 5:
        keycfg_yaw_update();
        break;
    case 3:
        keycfg_response_update();
        break;
    case 4:
        keycfg_vibration_update();
        break;
    case 6:
        keycfg_custom_update();
        break;
    case 7:
        keycfg_item = 0;
        break;
    }

    keycfg_draw_pad();
    i = 0;
    menu_font = 0;
    keycfg_line_y = 0x20;

    for (; i < keycfg_row_count; i++) {
        switch (((unsigned char *)keycfg_rows)[i]) {
        case 0:
            keycfg_exit_draw();
            break;
        case 1:
            keycfg_mode_draw();
            break;
        case 2:
            keycfg_type_draw();
            break;
        case 3:
            keycfg_response_draw();
            break;
        case 4:
            keycfg_vibration_draw();
            break;
        case 5:
            keycfg_yaw_draw();
            break;
        case 6:
            keycfg_custom_draw();
            break;
        }
    }

    menu_font = 0;
    menu_font_clut = 0;
    if (keycfg_item < 6)
        keycfg_draw_labels();
    menu_font = 1;
}

/* Up/down moves keycfg_row (keycfg_row_moved), left/right keycfg_val
   (keycfg_val_moved); confirm on CUSTOM BUTTON (row kind 6) starts editing,
   cancel while editing stops it. */
void keycfg_move_cursor(void)
{
    keycfg_val_moved = 0;
    if (keycfg_custom_edit == 0) {
        if (keycfg_val != 0 && (pad_pressed & 0x800000)) {
            snd_play(0xB, 0x54, 0x54);
            keycfg_val_moved = 1;
            keycfg_val = keycfg_val - 1;
        } else if (keycfg_val < keycfg_val_count - 1 && (pad_pressed & 0x1000000)) {
            snd_play(0xB, 0x54, 0x54);
            keycfg_val_moved = 1;
            keycfg_val = keycfg_val + 1;
        }

        if (keycfg_row < keycfg_row_count - 1 && (pad_pressed & 0x400000)) {
            snd_play(0, 0x54, 0x54);
            keycfg_row_moved = 1;
            keycfg_row = keycfg_row + 1;
        } else if (keycfg_row != 0 && (pad_pressed & 0x200000)) {
            snd_play(0, 0x54, 0x54);
            keycfg_row_moved = 1;
            keycfg_row = keycfg_row - 1;
        }

        {
            unsigned char v = ((unsigned char *)keycfg_rows)[keycfg_row];
            keycfg_item = v;
            if (v == 6 && (pad_pressed & 0x2000000)) {
                snd_play(1, 0x54, 0x54);
                keycfg_custom_edit = 1;
            }
        }
    } else {
        if (pad_pressed & 0x2000000) {
            unsigned char v;

            snd_play(2, 0x54, 0x54);
            keycfg_custom_edit = 0;
            keycfg_row = keycfg_row - 1;
            v = ((unsigned char *)keycfg_rows)[keycfg_row];
            keycfg_row_moved = 1;
            keycfg_item = v;
        }
    }
}

/* Returns the action bound to button entry idx: the index of the
   keycfg_binds mask holding the entry's bit, else the stick axis action from
   keycfg_axis_action, else 0x17 (none). */
int keycfg_button_action(int idx)
{
    int i;
    int b;
    u16 *p;
    u32 mask;
    int t;

    t = keycfg_btn_bit[idx];
    p = keycfg_binds;
    mask = keycfg_btn_masks[t];

    for (i = 0; i < 0x15; i++, p++) {
        if (mask & *p)
            return i;
    }

    if (t == 0x14) {
        if (keycfg_type < 2)
            return 0x15;
        return 0x16;
    } else if (t == 0x15) {
        i = 0;
        b = 0;
    } else if (t == 0x16) {
        i = 0;
        b = 1;
    } else if (t == 0x17) {
        i = 1;
        b = 0;
    } else if (t == 0x18) {
        i = 1;
        b = 1;
    } else if (t == 0x19) {
        i = 2;
        b = 0;
    } else if (t == 0x1A) {
        i = 2;
        b = 1;
    } else if (t == 0x1B) {
        i = 3;
        b = 0;
    } else if (t == 0x1C) {
        i = 3;
        b = 1;
    } else {
        return 0x17;
    }

    return keycfg_axis_action(i, b);
}

/* Returns b plus 4, 1 (0 while bit 2 of pad_mode_flags is set), 2 or 7 for
   kinds 0 to 3 of entry i of keycfg_axes (b of 1 becomes -1 for kinds 1 and
   3), or -1 for any other kind. The unused far case keeps the compare tree:
   five cases spread over more than 50 values are not a jump table. */
int keycfg_axis_action(int i, int b)
{
    int r;

    switch (keycfg_axes[i]) {
    case 2:
        r = 2;
        break;
    case 3:
        r = 7;
        if (b == 1)
            b = -1;
        break;
    case 1:
        if (pad_mode_flags & 4) {
            r = 0;
            break;
        }
        r = 1;
        if (b == 1)
            b = -1;
        break;
    case 0:
        r = 4;
        break;
    case 0xFF: /* FAKE(dead): unused far case; keeps the compare tree (five cases over more than 50 values are not a jump table) */
    default:
        return -1;
    }
    return r + b;
}

/* Draws the label of entry idx of the current screen (pad_type) and its
   pointer: looks up the entry's text number with keycfg_button_action (0x17 when
   there is none, for 13..16, and for 0x14 while keycfg_yaw_type is 0; then only some entries are drawn, others
   return -1), adds the entry's offset from keycfg_label_pos or keycfg_label_pos_edit to the
   screen's base position, draws the text with menu_print, adds a dark
   TILE behind it and two green line TILEs (red-green when menu_font_clut is 5)
   from the entry's screen point in D_800B97E8 to the label. Returns the
   text number. */
#ifdef REGION_JPN
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/keycfg", keycfg_draw_label);
#else
int keycfg_draw_label(int idx)
{
    int x;
    int y;
    int t;
    int w;
    int lx;
    int ly;
    int j;
    int k;
    int s;
    TILE *p;

    if (pad_type == 1) {
        x = 0xA0;
        y = 0x118;
    } else if (pad_type == 2) {
        x = 0xA0;
        y = 0x118;
    } else if (pad_type == 3 || pad_type == 5) {
        x = 0xA0;
        y = 0x17C;
    } else if (pad_type == 4) {
        x = 0xA0;
        y = 0x12C;
    }
    menu_font_prop = 1;
    t = keycfg_button_action(idx);
    if (t < 0)
        t = 0x17;
    if ((unsigned)(t - 0xD) < 2 || (unsigned)(t - 0xF) < 2)
        t = 0x17;
    if (keycfg_yaw_type == 0 && t == 0x14)
        t = 0x17;
    if (t == 0x17 && keycfg_custom_edit == 0) {
        if (pad_type == 4) {
            if ((unsigned)(idx - 0xE) >= 4)
                return -1;
        } else if (pad_type == 1 || idx < 10) {
            return -1;
        }
    }
    s = 0; /* FAKE(dead): dead store: keeps the two keycfg_custom_edit tests apart */
    if (keycfg_custom_edit == 0) {
        x += ((Pair2 *)keycfg_label_pos)[idx].x;
        y += ((Pair2 *)keycfg_label_pos)[idx].y;
    } else {
        x += ((Pair2 *)keycfg_label_pos_edit)[idx].x;
        y += ((Pair2 *)keycfg_label_pos_edit)[idx].y;
    }
    if (keycfg_mode == 0) {
        if (t == 3)
            s = (int)D_800B73E8;
        else if (t == 2)
            s = (int)D_800B73F0;
        else if (t == 0x15)
            s = (int)D_800B73F8;
        else
            goto def; /* FAKE(goto): reaches the final else arm from two branches; kept from the matched draft (pass 2: kept; three copies of the default arm swap two saved registers (jump-reorg cross-jump)) */
    } else if (keycfg_yaw_type == 1) {
        if (t == 2) {
            s = D_800ADA48[0];
            x -= 0x20;
        } else if (t == 3) {
            s = D_800ADA4C[0];
        } else if ((unsigned)(t - 6) < 2) {
            return t;
        } else {
            goto def;
        }
    } else {
    def:
        s = keycfg_action_names[t];
    }
    w = menu_print(s, x, y);

    p = menu_tile_prims[disp_buf] + menu_tile_count;
    lx = *(short *)(D_800B97E8 + idx * 4);
    ly = *(short *)(D_800B97EA + idx * 4);
    p->x0 = x - 2;
    p->y0 = y - 4;
    p->w = w + 4;
    p->tag.r0 = 0;
    p->tag.g0 = 0;
    p->tag.b0 = 0;
    p->h = 0x14;
    p->tag.code |= 2;
    addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + 1, p);
    menu_tile_count++;
    if (x + w < lx)
        x = x + w;
    y += 8;
    j = 0;
    k = 2;
    do {
        p = menu_tile_prims[disp_buf] + menu_tile_count;
        p->tag.code &= ~2;
        if (menu_font_clut == 5) {
            p->tag.r0 = 0x80;
            p->tag.g0 = 0x80;
            p->tag.b0 = 0;
        } else {
            p->tag.r0 = 0;
            p->tag.g0 = 0x80;
            p->tag.b0 = 0;
        }
        if (j == 0) {
            if (ly < y) {
                w = y - ly;
                p->x0 = lx;
                p->y0 = ly;
            } else {
                w = ly - y;
                p->x0 = lx;
                p->y0 = y;
            }
            p->w = 2;
            p->h = w;
        } else {
            if (lx < x) {
                w = x - lx;
                p->x0 = lx;
            } else {
                w = lx - x + 1;
                p->x0 = x;
            }
            p->y0 = y;
            p->w = w;
            p->h = 2;
        }
        j++;
        addPrim(((Disp8008 *)D_800B8008)->ot[disp_buf] + k, p);
        menu_tile_count++;
    } while (j < 2);
    return t;
}
#endif

/* Draws the label of every button entry of the current pad (keycfg_draw_label), or the TYPE E list. */
void keycfg_draw_labels(void) {
    int i, n, j;
    int a;
    if (pad_type == 3 || pad_type == 5) {
        a = keycfg_type;
        if (a == 4) { keycfg_draw_labels_e(); return; }
        a = keycfg_item;
        if (a == 1) { i = 0xA; n = 0x16; } else { i = 2; n = 0x16; }
    } else { i = 1; n = keycfg_btn_count; }
    j = i;
    for (; j < n; j++) keycfg_draw_label(j);
}

/* TYPE E layout of the analog pad: the action of every entry as a list,
   the button glyphs and the L1, R1, L2, R2, stick and direction captions. */
void keycfg_draw_labels_e(void)
{
    int i;
    int *pt;
    short *pb;
    short *ps1;
    short *ps2;
    int a0;
    int a1;
    int a2;

    i = 0;
    pt = keycfg_action_names;
    pb = keycfg_e_list_pos;
    ps2 = pb + 1;
    ps1 = pb;

    for (; i < 0x16; i++) {
        a0 = keycfg_button_action(i);
        if (a0 < 0)
            a0 = 0x17;
        a1 = *ps1 + 0xA0;
        a2 = *ps2 + 0x118;
        if (keycfg_mode != 0) {
            a0 = pt[a0];
        } else if (a0 == 3) {
            a0 = (int)D_800B73E8;
        } else if (a0 == 2) {
            a0 = (int)D_800B73F0;
        } else if ((unsigned)(a0 - 6) < 2) {
            a0 = (int)D_800B724C;
        } else {
            a0 = pt[a0];
        }
        menu_print(a0, a1, a2);
        ps2 += 2;
        ps1 += 2;
    }

    menu_draw_button(0, 1, 0x3C, 0x110);
    menu_draw_button(1, 1, 0xC8, 0x110);
    menu_draw_button(2, 1, 0xC8, 0x128);
    menu_draw_button(3, 1, 0xC8, 0x158);
    menu_draw_button(4, 1, 0xC8, 0x140);
    menu_draw_button(5, 1, 0xC8, 0x170);

    menu_font_clut = 6;
    menu_font = 1;
    menu_print((int)D_800B7400, 0xF0, 0xB8);
    menu_print((int)D_800B7400, 0x50, 0xB8);
    menu_print((int)D_800B7400, 0x9A, 0xE8);
    menu_font = 0;
    menu_print((int)D_800B7404, 0x3C, 0x130);
    menu_print((int)D_800B7408, 0x3C, 0x148);
    menu_print((int)D_800B740C, 0x3C, 0x160);
    menu_print((int)D_800B7410, 0x3C, 0x178);
    menu_print((int)D_80019C20, 0x14, 0xE8);
    menu_print((int)D_80019C2C, 0xF0, 0xE8);
    menu_print((int)D_80019C38, 0x8C, 0xA0);
    menu_font_clut = 0;
}

/* EXIT row: one value; stores the settings into the options record each frame. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_exit_store);
#else
void keycfg_exit_store(void) {
    keycfg_val_count = 1;
    keycfg_val = 0;
    keycfg_save_record();
    FRG_CAPTION(D_800B0A98);
}
#endif

/* Draws the EXIT row. */
void keycfg_exit_draw(void) { if (keycfg_item == 0) menu_font_clut = 0; else menu_font_clut = 7; menu_print((int)D_800B73E0, 0x20, keycfg_line_y); keycfg_line_y += 0x18; }

/* MODE row: two values, starting at keycfg_mode. */
void keycfg_mode_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_mode; }

/* MODE row: takes the value as keycfg_mode (bit 0 of pad_mode_flags set for 0) and reapplies the bindings. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_mode_update);
#else
void keycfg_mode_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_mode_enter();
        keycfg_row_moved = 0;
    }
    keycfg_mode = keycfg_val;
    if (pad_type == 2) {
        if (keycfg_val == 0) {
            keycfg_type_count = pad_type;
        } else {
            keycfg_type_count = 4;
        }
    }
    if (keycfg_mode == 0) {
        pad_mode_flags |= 1;
        FRG_CAPTION(D_800B0A9C);
    } else {
        pad_mode_flags &= ~1;
        FRG_CAPTION(D_800B0AA0);
    }
    keycfg_apply_mode();
    keycfg_apply_type();
}
#endif

/* Draws the MODE row with its two choices (keycfg_mode_names), the current one highlighted. */
void keycfg_mode_draw(void) {
    if (keycfg_item == 1) menu_font_clut = 0; else menu_font_clut = 7;
    menu_print((int)str_mode, 0x20, keycfg_line_y);
    if (pad_mode_flags & 1) {
        menu_font_clut = 0;
        menu_print(keycfg_mode_names[0], 0x78, keycfg_line_y);
        menu_font_clut = 7;
        menu_print(keycfg_mode_names[1], 0xB8, keycfg_line_y);
    } else {
        menu_font_clut = 7;
        menu_print(keycfg_mode_names[0], 0x78, keycfg_line_y);
        menu_font_clut = 0;
        menu_print(keycfg_mode_names[1], 0xB8, keycfg_line_y);
    }
    keycfg_line_y += 0x18;
}

/* TYPE row: keycfg_type_count values, starting at keycfg_type. */
void keycfg_type_enter(void) { unsigned a = keycfg_type_count; keycfg_val_count = a; if (keycfg_type >= (a & 0xFF)) keycfg_type = a - 1; keycfg_val = keycfg_type; }

/* TYPE row: takes the value as keycfg_type and applies its preset; on the
   analog pad, saves the bindings on moving to TYPE E and restores them on
   moving back, and on moving between B and C swaps button bits 6-13 with
   their mirrors (0x13 - bit) in every binding. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_type_update);
#else
void keycfg_type_update(void)
{
    int i;
    int j;
    unsigned short h;

    if (keycfg_row_moved == 1) {
        keycfg_type_enter();
        keycfg_row_moved = 0;
    }

    if ((pad_type == 3 || pad_type == 5) && keycfg_val_moved == 1) {
        if (keycfg_val == 4 && (pad_pressed & 0x1000000)) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds_saved[i] = keycfg_binds[i];
            for (i = 0; i < 4; i++)
                keycfg_axes_saved[i] = keycfg_axes[i];
        } else if (keycfg_val == 3 && (pad_pressed & 0x800000)) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds[i] = keycfg_binds_saved[i];
            for (i = 0; i < 4; i++)
                keycfg_axes[i] = keycfg_axes_saved[i];
        }

        if ((keycfg_val == 2 && (pad_pressed & 0x1000000)) ||
            (keycfg_val == 1 && (pad_pressed & 0x800000))) {
            for (i = 0; i < 0x15; i++)
                keycfg_binds_saved[i] = keycfg_binds[i];

            for (i = 0; i < 0x15; i++) {
                for (j = 6; j < 0xA; j++) {
                    h = keycfg_binds_saved[i];
                    if (h & keycfg_btn_masks[j]) {
                        if ((h & keycfg_btn_masks[0x13 - j]) == 0)
                            keycfg_binds[i] &= ~keycfg_btn_masks[j];
                        keycfg_binds[i] |= keycfg_btn_masks[0x13 - j];
                    }
                }
                for (j = 0xA; j < 0xE; j++) {
                    h = keycfg_binds_saved[i];
                    if (h & keycfg_btn_masks[j]) {
                        if ((h & keycfg_btn_masks[0x13 - j]) == 0)
                            keycfg_binds[i] &= ~keycfg_btn_masks[j];
                        keycfg_binds[i] |= keycfg_btn_masks[0x13 - j];
                    }
                }
            }
        }
    }

#ifdef REGION_FRA_GER
    if (pad_type == 3 && keycfg_type >= 2)
        func_8008BFE8(D_800B0AAC[keycfg_type]);
    else if (pad_type == 5)
        func_8008BFE8(D_800B0ABC);
    else
        func_8008BFE8(D_800B0AA4[keycfg_type]);
#endif

    keycfg_type = keycfg_val;
    if (pad_type == 3 || pad_type == 5) {
        if (keycfg_type == 4)
            pad_mode_flags |= 8;
        else
            pad_mode_flags &= ~8;
    }

    keycfg_apply_type();
}
#endif

/* Draws the list of entries, highlighting the current one. */
void keycfg_type_draw(void) {
    int i;
    if (keycfg_item == 2) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }
    menu_print((int)str_type, 0x20, keycfg_line_y);
    for (i = 0; i < keycfg_type_count; i++) {
        if (keycfg_type == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        if (pad_type == 3 || pad_type == 5) {
            menu_print(keycfg_type_names[i], 0x78 + i * 0x18, keycfg_line_y);
        } else {
            menu_print(keycfg_type_names[i], 0x78 + i * 0x30, keycfg_line_y);
        }
    }
    keycfg_line_y += 0x18;
}

/* RESPONSE row: three values, starting at keycfg_response. */
void keycfg_response_enter(void) { keycfg_val_count = 3; keycfg_val = keycfg_response; }

/* Latches keycfg_val into keycfg_response and sets bits 1 and 2 of pad_opt_flags
   from it. Returns nothing but is not void, as title_ending_update. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_response_update);
#else
int keycfg_response_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_response_enter();
        keycfg_row_moved = 0;
    }
    keycfg_response = keycfg_val;
    pad_opt_flags &= ~6;
    FRG_CAPTION(D_800B0AC4[keycfg_response]);
    if (keycfg_response == 0) {
        pad_opt_flags &= ~4;
        pad_opt_flags |= 2;
    } else if (keycfg_response == 1) {
        pad_opt_flags &= ~6;
    } else if (keycfg_response == 2) {
        pad_opt_flags &= ~2;
        pad_opt_flags |= 4;
    }
}
#endif

/* Draws the RESPONSE row (QUICK, NORMAL, SLOW), the current one highlighted. */
void keycfg_response_draw(void)
{
    int i;

    if (keycfg_item == 3) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print((int)str_response, 0x20, keycfg_line_y);

    for (i = 0; i < 3; i++) {
        if (keycfg_response == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_response_names[i], 0x78 + i * 0x40, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* VIBRATION row: two values, starting at keycfg_vibration. */
void keycfg_vibration_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_vibration; }

/* VIBRATION row: takes the value as keycfg_vibration (ON 0, OFF 1; OFF sets
   bit 3 of pad_opt_flags and clears bit 3 of game_state's flags), and pulses the
   motor when switched back on. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_vibration_update);
#else
void keycfg_vibration_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_vibration_enter();
        keycfg_row_moved = 0;
    }
    keycfg_vibration = keycfg_val;
    if ((pad_pressed & 0x800000) && (pad_opt_flags & 8)) {
        pad_vib_start(1, 0x10);
    }
    FRG_CAPTION(D_800B0AD0[keycfg_vibration]);
    if (keycfg_vibration == 0) {
        int *q = &game_state->flags;
        int t = *q;
        pad_opt_flags &= ~8;
        *q = t | 8;
    } else {
        pad_opt_flags |= 8;
        game_state->flags &= ~8;
    }
}
#endif

/* Draws the label str_vibration and the two strings of keycfg_vibration_names, the one
 * selected by keycfg_vibration in colour 0 and the other in colour 7, then
 * advances the line position keycfg_line_y. */
void keycfg_vibration_draw(void)
{
    int i;

    if (keycfg_item == 4) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print((int)str_vibration, 0x20, keycfg_line_y);

    for (i = 0; i < 2; i++) {
        if (keycfg_vibration == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_vibration_names[i], i * 0x40 + 0x78, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* YAW TYPE row: two values, starting at keycfg_yaw_type. */
void keycfg_yaw_enter(void) { keycfg_val_count = 2; keycfg_val = keycfg_yaw_type; }

/* YAW TYPE row: takes the value as keycfg_yaw_type (bit 0 of pad_opt_flags) and reapplies the preset. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_yaw_update);
#else
void keycfg_yaw_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_yaw_enter();
        keycfg_row_moved = 0;
    }
    keycfg_yaw_type = keycfg_val;
    if (keycfg_val == 0) {
        pad_opt_flags &= ~1;
        FRG_CAPTION(D_800B0ADC);
    } else {
        pad_opt_flags |= 1;
        FRG_CAPTION(D_800B0AC0);
    }
    keycfg_apply_type();
}
#endif

/* Draws the label str_yaw_type and the two strings of keycfg_yaw_names, the one
 * selected by keycfg_yaw_type in colour 0 and the other in colour 7, then
 * advances the line position keycfg_line_y. */
void keycfg_yaw_draw(void) {
    int i;

    if (keycfg_item == 5) {
        menu_font_clut = 0;
    } else {
        menu_font_clut = 7;
    }

    menu_print((int)str_yaw_type, 0x20, keycfg_line_y);
    for (i = 0; i < 2; i++) {
        if (keycfg_yaw_type == i) {
            menu_font_clut = 0;
        } else {
            menu_font_clut = 7;
        }
        menu_print(keycfg_yaw_names[i], i * 0x40 + 0x78, keycfg_line_y);
    }

    keycfg_line_y += 0x18;
}

/* Loads the preset bindings of keycfg_type (and keycfg_mode) for the
   current pad_type into keycfg_binds and the pad's stick tables. For pad
   type 2 in mode 0, Europe first takes 2 off a keycfg_type of 2 or more. */
void keycfg_apply_type(void)
{
    int i;

    if (pad_type == 1) {
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_digital_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_digital + 21 * keycfg_type;
        for (i = 0; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    else if (pad_type == 2) {
#ifdef REGION_EUROPE
        if (keycfg_mode == 0 && keycfg_type >= 2)
            keycfg_type -= 2;
#endif
        for (i = 0; i < 4; i++) {
            unsigned char *p = keycfg_axis_presets_negcon + 4 * keycfg_type;
            D_800BD278[i] = p[i];
        }
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_negcon_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_negcon + 21 * keycfg_type;
        for (i = 0; i < 4; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 6; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    else if (pad_type == 3 || pad_type == 5) {
        keycfg_preset = keycfg_presets_joystick + 21 * keycfg_type;
        if (keycfg_mode == 1)
            keycfg_axis_preset = keycfg_axis_presets_joystick_m1 + 4 * keycfg_type;
        else
            keycfg_axis_preset = keycfg_axis_presets_joystick + 4 * keycfg_type;
        for (i = 0; i < 4; i++)
            D_800BC748[i] = keycfg_axis_preset[i];
        if (keycfg_type == 1 || keycfg_type == 3)
            pad_mode_flags |= 4;
        else
            pad_mode_flags &= ~4;
        if (keycfg_type == 4) {
            for (i = 0; i < 21; i++)
                keycfg_binds[i] = keycfg_preset[i];
            keycfg_row_count = 4;
            keycfg_rows = keycfg_rows_joystick_e;
        }
        else if (keycfg_mode == 1) {
            unsigned short *src = keycfg_preset;
            unsigned short *dst = keycfg_binds;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            if (pad_opt_flags & 1)
                dst[20] = src[20];
            else
                dst[20] = 0;
            keycfg_row_count = 6;
            keycfg_rows = keycfg_rows_joystick_m1;
        }
        else {
            unsigned short *src = keycfg_preset;
            unsigned short *dst = keycfg_binds;
            dst[8] = src[8] | dst[8];
            dst[9] = src[9] | dst[9];
            dst[20] = 0;
            keycfg_row_count = 5;
            keycfg_rows = keycfg_rows_joystick;
        }
    }
    else if (pad_type == 4) {
        if (keycfg_mode == 1)
            keycfg_preset = keycfg_presets_analog_m1 + 21 * keycfg_type;
        else
            keycfg_preset = keycfg_presets_analog + 21 * keycfg_type;
        keycfg_axis_preset = keycfg_axis_presets_analog + 4 * keycfg_type;
        for (i = 0; i < 4; i++)
            D_800BC560[i] = keycfg_axis_preset[i];
        if (keycfg_type == 1 || keycfg_type == 3)
            pad_mode_flags |= 4;
        else
            pad_mode_flags &= ~4;
        for (i = 0; i < 8; i++)
            keycfg_binds[i] = keycfg_preset[i];
        for (i = 13; i < 17; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
}

/* Copies entries of the constant tables at keycfg_presets_digital..keycfg_presets_analog_m1 into the
 * work areas at pad_cfg_negcon, D_800BC714 and D_800BC52C, choosing the tables
 * by keycfg_mode and by flag bits (Europe tests the bit of D_800BD23C only in
 * mode 1). */
void keycfg_apply_mode(void)
{
    int i;
    int type;
    int f;
    int mask;
    u16 m, n;
    u8 *bp;

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_digital_m1;
    else
        keycfg_preset = keycfg_presets_digital;

    for (i = 6; i < 8; i++)
        D_800BD2DC[i - 6] = keycfg_preset[i];

    m = pad_cfg_negcon[0] & 0x10;
#ifdef REGION_EUROPE
    type = (m != 0);
    if (keycfg_mode == 1 && (D_800BD23C[0] & 0x80))
        type += 2;
#else
    n = D_800BD23C[0] & 0x80;
    type = (m != 0);
    if (n)
        type += 2;
#endif

    for (i = 0, bp = keycfg_axis_presets_negcon, bp += type * 4; i < 4; i++)
        D_800BD278[i] = bp[i];

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_negcon_m1 + type * 21;
    else
        keycfg_preset = keycfg_presets_negcon + type * 21;

    for (i = 0; i < 4; i++)
        pad_cfg_negcon[i] = keycfg_preset[i];

    for (i = 6; i < 8; i++)
        D_800BD244[i - 6] = keycfg_preset[i];

    f = pad_mode_flags;
    mask = f & 4;
    type = (mask != 0);
    if (D_800BC74A[0] == 1)
        type += 2;
    mask = f & 8;
    if (mask)
        type = 4;

    if (keycfg_mode == 1)
        keycfg_axis_preset = keycfg_axis_presets_joystick_m1 + type * 4;
    else
        keycfg_axis_preset = keycfg_axis_presets_joystick + type * 4;

    for (i = 0; i < 4; i++)
        D_800BC748[i] = keycfg_axis_preset[i];

    keycfg_preset = keycfg_presets_joystick + type * 21;

    for (i = 6; i < 8; i++)
        D_800BC714[i - 6] = keycfg_preset[i];

    if (keycfg_mode == 0 && (pad_opt_flags & 1))
        D_800BC730[0] = keycfg_preset[20];
    else
        D_800BC730[0] = 0;

    if (keycfg_mode == 1)
        keycfg_preset = keycfg_presets_analog_m1;
    else
        keycfg_preset = keycfg_presets_analog;

    for (i = 6; i < 8; i++)
        D_800BC52C[i - 6] = keycfg_preset[i];
}

/* CUSTOM BUTTON choices for pad_type 1. */
void keycfg_custom_set1(void) { keycfg_custom_nsel = 10; keycfg_custom_table = keycfg_custom_tbl_digital; keycfg_custom_btn = 1; }

/* CUSTOM BUTTON choices for pad_type 2. */
void keycfg_custom_set2(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_negcon; keycfg_custom_btn = 9; }

/* CUSTOM BUTTON choices for pad_type 3 and 5. */
void keycfg_custom_set3(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_joystick; keycfg_custom_btn = 6; }

/* CUSTOM BUTTON choices for pad_type 4. */
void keycfg_custom_set4(void) { keycfg_custom_nsel = 8; keycfg_custom_table = keycfg_custom_tbl_analog; keycfg_custom_btn = 1; }

/* CUSTOM BUTTON row: one value; picks the choice table for pad_type. Returns nothing but is not void. */
int keycfg_custom_enter(void) {
    keycfg_val_count = 1;
    keycfg_val = 0;
    keycfg_custom_row = 0;
    switch (pad_type) {
    case 1:
        keycfg_custom_set1();
        break;
    case 2:
        keycfg_custom_set2();
        break;
    case 3:
    case 5:
        keycfg_custom_set3();
        break;
    case 4:
        keycfg_custom_set4();
        break;
    case 0:
        break;
    }
}

/* List menu step: rows chosen by pad_type, up/down moves the row,
   left/right the row's setting, whose bit is moved between the keycfg_binds
   masks; then keycfg_draw_label runs for each row, flagged for the current one.
   France and Germany also print a caption: the chosen action's, or
   D_800B0AD8 outside editing. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_custom_update);
#else
void keycfg_custom_update(void)
{
    int i;
    int n;
    int v3;
    int *p;
    int r;
    int k;
    int m;
    int val;

    if (keycfg_row_moved == 1) {
        keycfg_custom_enter();
        keycfg_row_moved = 0;
    }
    if (keycfg_custom_edit == 0) {
        FRG_CAPTION(D_800B0AD8);
        return;
    }
    if (pad_type == 1) {
        p = keycfg_custom_btns_digital;
        n = 5;
    } else if (pad_type == 2) {
        p = keycfg_custom_btns_negcon;
        n = 6;
        if (pad_analog[0][0] > 0x50)
            pad_buttons[0] |= 0x4000;
        if ((short)D_800BCE2E[0] > 0x50)
            pad_buttons[0] |= 0x8000;
    } else if (pad_type == 3 || pad_type == 5) {
        if (keycfg_type < 2) {
            p = keycfg_custom_btns_joystick;
            n = 7;
        } else {
            p = keycfg_custom_btns_joystick2;
            n = 7;
        }
    } else if (pad_type == 4) {
        p = keycfg_custom_btns_analog;
        n = 5;
    }
    menu_font = 0;
    i = 0;
    if ((pad_pressed & 0x40000000) ||
        ((pad_held & 0x10000000) && (pad_pressed & 0x20000000) && pad_type == 2)) {
        for (; i < 0x15; i++)
            keycfg_binds[i] = keycfg_preset[i];
    }
    if (pad_repeat & 0x400000) {
        snd_play(0, 0x54, 0x54);
        keycfg_custom_row++;
    } else if (pad_repeat & 0x200000) {
        snd_play(0, 0x54, 0x54);
        keycfg_custom_row--;
    }
    if (keycfg_custom_row >= n)
        keycfg_custom_row = 0;
    if (keycfg_custom_row < 0)
        keycfg_custom_row = n - 1;
    keycfg_custom_btn = p[keycfg_custom_row];
    v3 = keycfg_btn_bit[keycfg_custom_btn];
    i = 0;
    m = keycfg_button_action(keycfg_custom_btn);
    for (; i < keycfg_custom_nsel; i++) {
        if (m == ((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + i]) {
            keycfg_custom_sel = i;
            break;
        }
    }
    for (i = 0; i < keycfg_custom_nsel; i++) {
        if (((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + i] == 0x17)
            break;
    }
    if (pad_repeat & 0x1000000) {
        snd_play(0xB, 0x54, 0x54);
        keycfg_custom_sel++;
    } else if (pad_repeat & 0x800000) {
        snd_play(0xB, 0x54, 0x54);
        keycfg_custom_sel--;
    }
    if (i < keycfg_custom_sel)
        keycfg_custom_sel = 0;
    if (keycfg_custom_sel < 0)
        keycfg_custom_sel = i;
    val = ((short *)keycfg_custom_table)[keycfg_custom_btn * keycfg_custom_nsel + keycfg_custom_sel];
    for (r = 0; r < 0x15; r++) {
        if (keycfg_binds[r] & keycfg_btn_masks[v3])
            keycfg_binds[r] &= ~keycfg_btn_masks[v3];
    }
    if (val != 0x17)
        keycfg_binds[val] |= keycfg_btn_masks[v3];
    for (i = 0; i < n; i++) {
        k = p[i];
        if (keycfg_custom_btn == k)
            menu_font_clut = 5;
        else
            menu_font = 0;
        keycfg_draw_label(k);
        menu_font = 0;
        menu_font_clut = 0;
    }
    FRG_CAPTION(D_800AFCF8[val]);
}
#endif

/* In mode 6, passes strings to menu_print (chosen by keycfg_custom_edit and
   pad_type) and adds a semi-transparent black tile; then one more
   string at keycfg_line_y, which advances by 0x18. */
void keycfg_custom_draw(void)
{
    TILE *t;
    if (keycfg_item == 6) {
        menu_font_clut = 0;
        menu_font = 0;
        if (keycfg_custom_edit == 0) {
            menu_print((int)D_80019C70, 0xA0, keycfg_line_y + 8);
        } else {
            menu_print((int)D_80019C8C, 0xA0, keycfg_line_y + 8);
            if (pad_type == 2)
                menu_print((int)D_80019CA8, 0xA0, 0x184);
            else
                menu_print((int)D_80019CC4, 0xA0, 0x184);
            t = menu_tile_prims[disp_buf] + menu_tile_count;
            t->x0 = 0xA0;
            t->y0 = 0x184;
            t->w = 0xA0;
            t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
            t->h = 0xC;
            t->tag.code |= 2;
            addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1, t);
            menu_tile_count++;
        }
    } else {
        menu_font_clut = 7;
    }
    menu_print((int)str_custom_button, 0x20, keycfg_line_y);
    keycfg_line_y += 0x18;
}

/* Flags the stick calibration as needed (keycfg_calib_needed). */
void keycfg_request_calib(void) { keycfg_calib_needed = 1; }

/* Writes the default bindings, stick tables and calibration of every pad
   type into options record p (offsets 0x218-0x350). */
void keycfg_record_defaults(u8 *p)
{
    int i;
    u16 *s1, *s2, *s3, *s4;
    u8 *sA, *sB, *sC;
    u8 *pA, *pB, *pC;
    u8 *row, *d1, *d2, *d3, *end;
    u8 c;

    i = 0;
    s1 = keycfg_presets_analog;
    s2 = keycfg_presets_joystick;
    s3 = keycfg_presets_negcon;
    s4 = keycfg_presets_digital;
    for (; i < 0x15; i++) {
        u8 *q = p + i * 2;
        *(u16 *)(q + 0x220) = *s4++;
        *(u16 *)(q + 0x260) = *s3++;
        *(u16 *)(q + 0x2B4) = *s2++;
        *(u16 *)(q + 0x308) = *s1++;
    }

    i = 0;
    for (; i < 4; i++) {
        u8 *q = p + i;
        q[0x2A0] = keycfg_axis_presets_negcon[i];
        q[0x2F4] = keycfg_axis_presets_joystick[i];
        q[0x348] = keycfg_axis_presets_analog[i];
    }

    i = 0;
    sA = keycfg_calib_defaults_analog;
    sB = keycfg_calib_defaults_joystick;
    sC = keycfg_calib_defaults_negcon;
    row = p;
    do {
        d3 = row + 0x34C;
        pA = sA;
        d2 = row + 0x2F8;
        pB = sB;
        d1 = row + 0x2A4;
        pC = sC;
        end = row + 0x350;
        do {
            c = *pC++;
            *d1 = c;
            c = *pB++;
            d1++;
            *d2 = c;
            c = *pA++;
            *d3 = c;
            d3++;
            d2++;
        } while ((int)d3 < (int)end);
        sA += 4;
        sB += 4;
        sC += 4;
        i++;
        row += 4;
    } while (i < 4);

    *(int *)(p + 0x218) = 1;
    *(int *)(p + 0x21C) = 0;
}

/* Copies the input tables (21 halfwords each, and 4-byte rows) into the
 * record at save_sys_rec, choosing between two sources by bit 3 of pad_mode_flags. */
void keycfg_save_record(void)
{
    SaveSys *r;
    int flag, i, j, k;
    u8 *q;
    u8 *src0, *src1, *src2;
    u8 *r0, *r1, *r2;

    r = save_sys_rec;
    flag = pad_mode_flags & 8;
    r->pad_mode = pad_mode_flags;
    r->pad_opts = pad_opt_flags;

    for (i = 0; i < 21; i++) {
        r->keys_digital[i] = pad_cfg_digital[i];
        r->keys_negcon[i] = pad_cfg_negcon[i];
        if (flag != 0) {
            r->keys_joystick[i] = keycfg_binds_saved[i];
        } else {
            r->keys_joystick[i] = pad_cfg_joystick[i];
        }
        r->keys_analog[i] = pad_cfg_analog[i];
    }

    for (i = 0; i < 4; i++) {
        save_sys_rec->a2A0[i] = D_800BD278[i];
        if (pad_mode_flags & 8) {
            save_sys_rec->a2F4[i] = keycfg_axes_saved[i];
        } else {
            save_sys_rec->a2F4[i] = D_800BC748[i];
        }
        save_sys_rec->a348[i] = D_800BC560[i];
    }

    i = 0;
    src0 = D_800BC564;
    src1 = D_800BC74C;
    src2 = D_800BD27C;
    for (; i < 4; i++) {
        j = 0;
        k = i * 4;
        r0 = src0;
        r1 = src1;
        r2 = src2;
        for (; j < 4; j++) {
            q = (u8 *)(k + (int)save_sys_rec + 0x2A4);
            q[j] = *r2++;
            q = (u8 *)(k + (int)save_sys_rec + 0x2F8);
            q[j] = *r1++;
            q = (u8 *)(k + (int)save_sys_rec + 0x34C);
            q[j] = *r0++;
        }
        src0 += 4;
        src1 += 4;
        src2 += 4;
    }
}

/* Reads the bindings, flags and calibration back from the options record
   at save_sys_rec into the per-pad tables; the reverse of keycfg_save_record. */
void keycfg_load_record(void)
{
    unsigned short *out;
    unsigned short *d1;
    unsigned short *d2;
    unsigned short *d3;
    unsigned short *d4;
    unsigned short *p;
    unsigned short *pend;
    SaveSys *base;
    int flags;
    int x;
    int mask;
    int k;
    unsigned char *q;
    int i;
    int j;
    int off;
    unsigned char *s1;
    unsigned char *s2;
    unsigned char *s3;
    unsigned char *a1;
    unsigned char *a2;
    unsigned char *a3;

    out = pad_cfg_analog;
    k = 0;
    d1 = pad_cfg_joystick;
    d2 = keycfg_binds_saved;
    d3 = pad_cfg_negcon;
    d4 = pad_cfg_digital;
    base = save_sys_rec;
    flags = base->pad_mode;
    x = base->pad_opts;
    p = (unsigned short *)base;
    pend = out + 21;

    mask = flags & 8;
    pad_mode_flags = flags;
    pad_opt_flags = x;

top:
    {
        *d4 = p[0x110];
        *d3 = p[0x130];
        if (mask) {
            *d2 = p[0x15A];
            *d1 = *(unsigned short *)(keycfg_presets_joystick_e + k);
        } else {
            *d1 = p[0x15A];
        }
        *out = p[0x184];
        p++;
        k += 2;
        d1++;
        d2++;
        d3++;
        out++;
        d4++;
    }
    if ((int)out < (int)pend) goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; documented goto loop with hand-written steps (loop.md goto-loop), not tried) */

    i = 0;
    q = D_800BC748;
    do {
        D_800BD278[i] = save_sys_rec->a2A0[i];
        if (pad_mode_flags & 8) {
            keycfg_axes_saved[i] = save_sys_rec->a2F4[i];
            if (pad_mode_flags & 1)
                *q = keycfg_axis_preset_joystick_e[i];
            else
                *q = keycfg_axis_preset_joystick_e_m1[i];
        } else {
            *q = save_sys_rec->a2F4[i];
        }
        D_800BC560[i] = save_sys_rec->a348[i];
        q++;
        i++;
    } while (i < 4);

    i = 0;
    s1 = D_800BC564;
    s2 = D_800BC74C;
    s3 = D_800BD27C;
    do {
        j = 0;
        off = i << 2;
        a3 = s1;
        a2 = s2;
        a1 = s3;
        do {
            *a1 = *((unsigned char *)(off + (int)save_sys_rec) + j + 0x2A4);
            a1++;
            *a2 = *((unsigned char *)(off + (int)save_sys_rec) + j + 0x2F8);
            a2++;
            *a3 = *((unsigned char *)(off + (int)save_sys_rec) + j + 0x34C);
            a3++;
            j++;
        } while (j < 4);
        s1 += 4;
        s2 += 4;
        s3 += 4;
        i++;
    } while (i < 4);
}

/* Runs the stick calibration and returns 1 while it is needed on a pad with sticks (pad_type 2 to 5), else 0. */
int keycfg_calib_if_needed(void) {
    if (keycfg_calib_needed == 1) {
        int v = pad_type;
        if ((unsigned)(v - 2) < 2 || (unsigned)(v - 4) < 2) {
            keycfg_calib_update();
            return 1;
        }
    }
    return 0;
}

/* EXIT row: no values. */
void keycfg_exit_enter(void) { keycfg_val_count = 0; }

/* EXIT row: confirm or cancel leaves, through the stick calibration first
   when it is needed and the pad has sticks; on leaving stores the settings
   and returns to the options list. */
void keycfg_exit_update(void) {
    if (keycfg_row_moved == 1) {
        keycfg_exit_enter();
        keycfg_row_moved = 0;
    }
    if (pad_pressed & 0xE000000) {
        snd_play(2, 0x54, 0x54);
        if (keycfg_calib_needed == 0) {
            title_wipe = 2;
            keycfg_row = 0;
            keycfg_item = 0;
        } else if (pad_type == 1) {
            title_wipe = 2;
            keycfg_row = 0;
            keycfg_item = 0;
        } else {
            keycfg_item = 8;
            keycfg_calib_reset();
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
}

/* Starts the stick calibration: every axis's max at 0x90 and min at 0x70. */
void keycfg_calib_reset(void) { int i; for (i = 0; i < 4; i++) { keycfg_calib_max[i] = 0x90; keycfg_calib_min[i] = 0x70; } }

#define OT(i) (*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + (i))

/* Tracks the lowest and highest value seen on each input axis (pad_analog),
   draws the prompt and, on confirm with every axis near 0x80 and its range
   wide enough, stores low, centre, high and dead zone per axis. */
#if defined(REGION_JAPAN)
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_calib_update);
#elif defined(REGION_FRA_GER)
INCLUDE_REGION_ASM("asm/fra/dat00/nonmatchings/keycfg", keycfg_calib_update);
#else
int keycfg_calib_update(void)
{
    unsigned char start, n, hi, lo, c;
    int i, y;
    int v; /* FAKE(var): holds the tile index, then the 1 stored to menu_font; the reuse keeps that store below the tile address */
    TILE *t;
    int w; /* FAKE(var): one variable for the tile table offset and the calibration table address */
    char pad[8]; /* FAKE(pad): frame size */

    cam_view.eye.vz = -0xAF0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    if (pad_type == 2) {
        start = 1; n = 2; hi = 0xC0; lo = 0x40; c = 0x10;
    } else if (pad_type == 3) {
        n = 4; hi = 0xD0; lo = 0x30; start = 0; c = 0x10;
    } else if (pad_type == 5) {
        n = 3; hi = 0xB0; start = 0; c = 0x10;
        keycfg_calib_max3[0] = 0xFF;
        keycfg_calib_min3[0] = 0;
        lo = 0x50;
    } else if (pad_type == 4) {
        start = 0; n = 4; hi = 0xD0; lo = 0x30; c = 0x20;
    }
    for (i = start; i < n; i++) {
        if (keycfg_calib_max[i] < pad_analog[0][i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_max[i] = pad_analog[0][i];
                    if (keycfg_calib_max[i] < hi) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (keycfg_calib_max[i] < hi && pad_analog[0][i] >= hi)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_max[i] = pad_analog[0][i];
            }
        }
        if (pad_analog[0][i] < keycfg_calib_min[i]) {
            if (pad_type == 2) {
                if (pad_pressed & 0x2000000) {
                    keycfg_calib_min[i] = pad_analog[0][i];
                    if (lo < keycfg_calib_min[i]) snd_play(4, 0x54, 0x54); else snd_play(7, 0x54, 0x54);
                }
            } else {
                if (lo < keycfg_calib_min[i] && pad_analog[0][i] <= lo)
                    snd_play(7, 0x54, 0x54);
                keycfg_calib_min[i] = pad_analog[0][i];
            }
        }
    }
    if (pad_type == 2)
        keycfg_calib_draw_twist(keycfg_calib_stage);
    else if (pad_type == 3 || pad_type == 5 || pad_type == 4)
        keycfg_calib_draw_sticks(keycfg_calib_stage);
    if (keycfg_calib_stage == 0) {
        for (i = start; i < n; i++) {
            if (lo < keycfg_calib_min[i] || keycfg_calib_max[i] < hi) {
                keycfg_calib_stage = 0;
                break;
            }
            keycfg_calib_stage = 1;
        }
    }
    menu_font = 0;
    y = 0x1B8;
    if (pad_type == 2)
        y = 0x1A4;
    menu_print((int)D_80019CF4, 200, y);
    if (pad_type == 2)
        menu_draw_button(9, 1, 0xFA, y - 4);
    else
        menu_draw_button(USA_EUR(5, 4), 1, 0xFA, y - 4);
    menu_print((int)D_800B7470, 0x10E, y);
    w = disp_buf;
    v = menu_tile_count;
    w <<= 2;
    v <<= 4;
    t = (TILE *)(*(int *)((int)menu_tile_prims + w) + v);
    v = 1;
    menu_font = v;
    t->x0 = 0xC4;
    t->y0 = y - 4;
    t->w = 0x78;
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->h = 0x18;
    t->tag.code |= 2;
    addPrim(OT(1), t);
    menu_tile_count++;
    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
        return;
    }
    if (title_wipe == 0 && (pad_pressed & 0x2000000)) {
        for (i = start; i < n; i++) {
            keycfg_calib_mid[i] = pad_analog[0][i];
            if (pad_type == 5 && i == 2)
                keycfg_calib_mid2[0] = (keycfg_calib_min2[0] + keycfg_calib_max2[0]) >> 1;
            if (keycfg_calib_mid[i] < 0x80 - c)
                return;
            if (0x80 + c < keycfg_calib_mid[i])
                return;
            if (keycfg_calib_min[i] > lo)
                return;
            if (keycfg_calib_max[i] < hi)
                return;
        }
        snd_play(1, 0x54, 0x54);
        title_wipe = 2;
        keycfg_calib_needed = 0;
        if (pad_type == 2)
            w = (int)D_800BD27C;
        else if (pad_type == 3 || pad_type == 5)
            w = (int)D_800BC74C;
        else if (pad_type == 4)
            w = (int)D_800BC564;
        else
            return;
        for (i = start; i < n; i++) {
            ((unsigned char *)w)[i * 4 + 0] = keycfg_calib_min[i];
            ((unsigned char *)w)[i * 4 + 1] = keycfg_calib_mid[i];
            ((unsigned char *)w)[i * 4 + 2] = keycfg_calib_max[i];
            ((unsigned char *)w)[i * 4 + 3] = c;
        }
    }
    if (title_wipe == 3) {
        keycfg_save_record();
        opt_screen = 0;
    }
}
#endif

/* NeGcon calibration prompts ("Twist the ... half fully upwards"), then the pad model. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_calib_draw_twist);
#else
void keycfg_calib_draw_twist(int a0) {
    if (a0 == 0) {
        if (keycfg_calib_max1[0] < 0xC0) {
            FRG_CAPTION(D_800B0AF8);
            menu_print((int)D_80019D00, 0x40, 0x78);
            menu_print((int)D_80019D24, 0x68, 0x96);
        } else if (keycfg_calib_min1[0] >= 0x41) {
            FRG_CAPTION(D_800B0AFC);
            menu_print((int)D_80019D3C, 0x40, 0x78);
            menu_print((int)D_80019D24, 0x68, 0x96);
        }
    } else {
        if (frame_counter & 0x30) {
            menu_print((int)D_80019D60, 0x50, 0x78);
            menu_print((int)D_80019D24, 0x78, 0x96);
        }
        FRG_CAPTION(D_800B0B00);
    }
    keycfg_draw_pad2();
}
#endif

/* Draw the analog stick calibration panel: in mode 0 a prompt ("Move both
   sticks to the top !" and the like) for the first direction not yet
   reached, otherwise the prompt to release them and press Start; a marker
   per stick and the triangles showing both sticks' range; then the scene's
   camera in modes 3 and 4. France and Germany add a caption to each
   prompt, and one per mode outside mode 0. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", keycfg_calib_draw_sticks);
#else
int keycfg_calib_draw_sticks(int mode)
{
    int lo, hi;
    int a[4];
    int b[4];
    int i;
    TILE *t;
    POLY_G3 *p;

    switch (pad_type) {
    case 3:
        hi = 0x30;
        lo = 0x30;
        break;
    case 5:
        hi = 0x50;
        lo = 0x50;
        break;
    default:
        hi = 0x30;
        lo = 0x30;
        break;
    }
    menu_font = 1;
    if (mode == 0) {
        if (lo < keycfg_calib_min[0] || lo < keycfg_calib_min2[0]) {
            FRG_CAPTION(D_800B0AE8);
            menu_print((int)D_80019D78, 0x48, 0xBC);
        } else if (keycfg_calib_max[0] < 0x100 - hi || keycfg_calib_max2[0] < 0x100 - hi) {
            FRG_CAPTION(D_800B0AEC);
            menu_print((int)D_80019D98, 0x48, 0xBC);
        } else if (lo < keycfg_calib_min1[0] || lo < keycfg_calib_min3[0]) {
            FRG_CAPTION(D_800B0AF0);
            menu_print((int)D_80019DBC, 0x48, 0xBC);
        } else if (keycfg_calib_max1[0] < 0x100 - hi || keycfg_calib_max3[0] < 0x100 - hi) {
            FRG_CAPTION(D_800B0AF4);
            menu_print((int)D_80019DDC, 0x48, 0xBC);
        }
    } else {
        if (frame_counter & 0x30)
            menu_print((int)D_80019DFC, 0x20, 0xBC);
        FRG_CAPTION(D_800B0AE0[mode]);
    }
    t = menu_tile_prims[disp_buf] + menu_tile_count;
    t->x0 = 0x1C;
    t->y0 = 0xB4;
    t->w = 0x108;
    t->tag.r0 = 0; t->tag.g0 = 0; t->tag.b0 = 0;
    t->h = 0x20;
    t->tag.code |= 2;
    addPrim(OT(1), t);
    menu_tile_count++;

    b[0] = (keycfg_calib_min[0] - 0x80) / 2;
    b[1] = (keycfg_calib_max[0] - 0x80) / 2;
    b[2] = (keycfg_calib_min2[0] - 0x80) / 2;
    b[3] = (keycfg_calib_max2[0] - 0x80) / 2;
    a[0] = (keycfg_calib_min1[0] - 0x80) / 4;
    a[1] = (keycfg_calib_max1[0] - 0x80) / 4;
    a[2] = (keycfg_calib_min3[0] - 0x80) / 4;
    a[3] = (keycfg_calib_max3[0] - 0x80) / 4;
    for (i = 0; i < 4; i += 2) {
        int x, q;
        x = (((short *)D_800BCE2A)[i] - 0x80) / 4 - (i - 5) * 40 - 2;
        q = (((short *)D_800BCE2A)[i - 1] - 0x80) / 2 + 0x74;
        t = menu_tile_prims[disp_buf] + menu_tile_count;
        t->tag.r0 = 0xFF; t->tag.g0 = 0xFF; t->tag.b0 = 0xFF;
        t->x0 = x;
        t->y0 = q;
        t->w = 4;
        t->h = 8;
        t->tag.code &= ~2;
        addPrim(OT(0x7FC), t);
        menu_tile_count++;
    }
    for (i = 0; i < 8; i++) {
        int x, q;
        p = D_800B7E50[disp_buf] + i;
        addPrim(OT(0x7FE), p);
        p = D_800B7E00[disp_buf] + i;
        if (i < 4) {
            x = 0xC8;
            p->x0 = 0xC8;
        } else {
            x = 0x78;
            p->x0 = 0x78;
        }
        p->y0 = 0x78;
        q = i / 4;
        switch (i & 3) {
        case 0:
            p->x1 = x;
            p->y1 = a[q*2+4] + 0x78;
            p->x2 = x + a[q*2+0];
            p->y2 = 0x78;
            break;
        case 1:
            p->x1 = x + a[q*2+0];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = b[q*2+1] + 0x78;
            break;
        case 2:
            p->x1 = x;
            p->y1 = b[q*2+1] + 0x78;
            p->x2 = x + a[q*2+1];
            p->y2 = 0x78;
            break;
        case 3:
            p->x1 = x + a[q*2+1];
            p->y1 = 0x78;
            p->x2 = x;
            p->y2 = a[q*2+4] + 0x78;
            break;
        }
        addPrim(OT(0x7FD), p);
    }
    if (pad_type == 3) {
        if (mode == 1) {
            cam_view.eye.vx = 0;
            if (cam_view.eye.vy < -600)
                cam_view.eye.vy += 100;
            if (cam_view.eye.vz >= -0xAEF)
                cam_view.eye.vz -= 100;
        } else {
            cam_view.eye.vy = -0xAF0;
            cam_view.eye.vx = 0;
            cam_view.eye.vz = -100;
        }
        keycfg_draw_pad3();
    } else if (pad_type == 5) {
    } else if (pad_type == 4) {
        keycfg_draw_pad4();
    }
}
#endif

/* Draws the model of the connected pad (pad_type), except on the analog pad's TYPE E. */
void keycfg_draw_pad(void)
{
    switch (pad_type) {
    case 1:
        keycfg_draw_pad1();
        break;
    case 2:
        keycfg_draw_pad2();
        break;
    case 3:
    case 5:
        if (keycfg_type != 4) {
            keycfg_draw_pad3();
        }
        break;
    case 4:
        keycfg_draw_pad4();
        break;
    }
}

/* Draws the pad_type 1 model, tilted while bit 28 or 29 of pad_held is set, and projects its button points. */
void keycfg_draw_pad1(void) {
    int buf[22];
    int i;

    SetGeomOffset(0xA0, 0x118);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (int)&cam_view.eye);

    buf[16] = buf[17] = buf[18] = 0;

    if (pad_held & 0x30000000) {
        if (keycfg_pad_rot < 0x1C0)
            keycfg_pad_rot += 0x40;
    } else {
        keycfg_pad_rot -= 0x40;
    }
    if (keycfg_pad_rot < 0)
        keycfg_pad_rot = 0;

    keycfg_pad_rot_y = 0;
    keycfg_pad_rot_z = 0;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_pad_rot);

    mmdl_render_gt(((DK2 *)D_800B8144)->f4);
    mmdl_render_gt(((DK2 *)D_800B8144)->f0);

    for (i = 0; i < keycfg_btn_count; i++) {
        RotTransPers((short *)(keycfg_btn_points + i * 8), (short *)((int *)D_800B97E8 + i), &buf[20], &buf[21]);
    }

    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the pad_type 2 (NeGcon) model, its two halves turned by the twist axis, and projects its button points. */
void keycfg_draw_pad2(void)
{
    int pad[15]; /* FAKE(pad): frame size */
    int local[3];
    int x;
    int y;
    int b;
    int i;

    SetGeomOffset(0xA0, 0x118);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (int)&cam_view.eye);
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    keycfg_pad_rot_y = 0;
    keycfg_pad_rot_z = 0;
    keycfg_pad_rot = (D_800BCE2A[0] - 0x80) * 8;
    cam_model_matrix(&cam_view, local, &keycfg_pad_rot);
    mmdl_render_gt(D_800B8150[2]);
    mmdl_render_gt(D_800B8150[0]);
    for (i = 0; i < 6; i++) {
        b = keycfg_negcon_btns_a[i];
        RotTransPers((short *)(keycfg_btn_points + b * 8), (short *)(D_800B97E8 + b * 4), &x, &y);
    }
    local[2] = 0;
    local[1] = 0;
    local[0] = 0;
    keycfg_pad_rot = (0x80 - D_800BCE2A[0]) * 8;
    cam_model_matrix(&cam_view, local, &keycfg_pad_rot);
    mmdl_render_gt(D_800B8150[3]);
    mmdl_render_gt(D_800B8150[1]);
    for (i = 0; i < 5; i++) {
        b = keycfg_negcon_btns_b[i];
        RotTransPers((short *)(keycfg_btn_points + b * 8), (short *)(D_800B97E8 + b * 4), &x, &y);
    }
    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the stick and trigger indicators: projects the model points with
   RotTransPers and eases keycfg_stick2_rot_y and keycfg_stick1_rot_y by 0x80 per frame. */
void keycfg_draw_pad3(void)
{
    int buf[24];
    int i;
    unsigned short a;
    unsigned short b;
    int s0;
    int s1;
    int v;
    int x, y;

    if (keycfg_item != 8) {
        cam_view.eye.vz = -0xE10;
        cam_view.at.vx = 0;
        cam_view.at.vy = 0;
        cam_view.at.vz = 0;
        keycfg_pan_view(0, -0x600);
    }

    SetGeomOffset(0xA0, 0x17C);
    SetGeomScreen(0x180);
    cam_apply(&cam_view, (int)&cam_view.eye);

    i = 0;
    do {
        unsigned char idx = keycfg_joystick_body_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 10);

    s0 = 0;
    s1 = 0;
    if (keycfg_item != 6) {
        mmdl_render_gt(D_800B8340[1]);
        mmdl_render_gt(D_800B8340[0]);
        if (pad_held & 0x20000) {
            s0 = 1;
            s1 = 1;
        }
    } else {
        v = keycfg_custom_btn;
        if ((unsigned)(v - 8) < 2) {
            s0 = 1;
        }
        if ((unsigned)(v - 4) < 2) {
            s1 = 1;
        }
    }

    a = D_800BCE2C[0];
    b = D_800BCE2E[0];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    keycfg_stick2_rot = x;
    keycfg_stick2_rot_z = y;

    if (s0 == 1) {
        if (keycfg_stick2_rot_y < 0x800)
            keycfg_stick2_rot_y = keycfg_stick2_rot_y + 0x80;
    } else {
        keycfg_stick2_rot_y = keycfg_stick2_rot_y - 0x80;
    }
    if (keycfg_stick2_rot_y < 0) {
        keycfg_stick2_rot_y = 0;
    }

    a = *(unsigned short *)pad_analog;
    b = D_800BCE2A[0];
    x = (a - 0x80) << 2;
    y = (b - 0x80) << 2;
    keycfg_stick1_rot = x;
    keycfg_stick1_rot_z = y;

    if (s1 == 1) {
        if (keycfg_stick1_rot_y >= -0x7FF)
            keycfg_stick1_rot_y = keycfg_stick1_rot_y - 0x80;
    } else {
        keycfg_stick1_rot_y = keycfg_stick1_rot_y + 0x80;
    }
    if (keycfg_stick1_rot_y > 0) {
        keycfg_stick1_rot_y = 0;
    }

    buf[16] = 0x264;
    buf[17] = 0x7E;
    buf[18] = -0x54;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_stick2_rot);

    mmdl_render_gt(D_800B8340[2]);
    i = 0;
    do {
        unsigned char idx = keycfg_joystick_stick2_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 4);

    buf[16] = -0x26D;
    buf[17] = 0x76;
    buf[18] = -0x54;
    cam_model_matrix(&cam_view, &buf[16], &keycfg_stick1_rot);

    mmdl_render_gt(D_800B8340[3]);
    i = 0;
    do {
        unsigned char idx = keycfg_joystick_stick1_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4),
                      &buf[22], &buf[23]);
    } while (++i < 8);

    SetGeomOffset(0xA0, 0xF0);
}

/* Draws the pad_type 4 model with its two sticks following the axes, and projects its button points. */
void keycfg_draw_pad4(void)
{
    struct {
        char pad0[0x40];
        int v[3];
        int pad2;
        short c[4];
        int o68;
        int o6c;
    } s;
    short t;
    int i;

    SetGeomOffset(0xA0, 0x12C);
    SetGeomScreen(0x180);
    keycfg_pan_view(0, 0);
    cam_apply(&cam_view, (int)&cam_view.eye);

    s.v[0] = s.v[1] = s.v[2] = 0;

    if (pad_held & 0x30000000) {
        t = keycfg_pad_rot;
        if (t < 0x1C0) {
            keycfg_pad_rot = t + 0x40;
        }
    } else {
        keycfg_pad_rot = *(unsigned short *)&keycfg_pad_rot - 0x40;
    }
    if (keycfg_pad_rot < 0) {
        keycfg_pad_rot = 0;
    }

    keycfg_pad_rot_y = 0;
    keycfg_pad_rot_z = 0;
    cam_model_matrix(&cam_view, s.v, (void *)&keycfg_pad_rot);

    mmdl_render_gt(D_800B8254[2]);
    mmdl_render_gt(D_800B8254[1]);
    mmdl_render_gt(D_800B8254[0]);

    for (i = 0; i < 14; i++) {
        int idx = keycfg_analog_body_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }

    s.v[0] = 0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&keycfg_pad_rot + (((unsigned short *)pad_analog)[2] - 0x80) * 2;
    s.c[1] = (0x80 - ((unsigned short *)pad_analog)[3]) * 2;
    s.c[2] = 0;
    cam_model_matrix(&cam_view, s.v, s.c);

    mmdl_render_gt(D_800B8254[3]);

    for (i = 0; i < 4; i++) {
        int idx = keycfg_analog_rstick_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }

    s.v[0] = -0x9F;
    s.v[1] = -0x9F;
    s.v[2] = 0x77;
    s.c[0] = *(unsigned short *)&keycfg_pad_rot + (((unsigned short *)pad_analog)[0] - 0x80) * 2;
    s.c[1] = (0x80 - D_800BCE2A[0]) * 2;
    s.c[2] = 0;
    cam_model_matrix(&cam_view, s.v, s.c);

    mmdl_render_gt(D_800B8254[4]);

    for (i = 0; i < 4; i++) {
        int idx = keycfg_analog_lstick_btns[i];
        RotTransPers((short *)(keycfg_btn_points + idx * 8),
                      (short *)(D_800B97E8 + idx * 4), &s.o68, &s.o6c);
    }
}

/* Pans the pad view's eye with the direction buttons, easing it back
   towards (x, y) and keeping it within a step of it. */
void keycfg_pan_view(int x, int y)
{
    int step;

    if (pad_type == 2)
        step = 0x200;
    else
        step = 0x400;

    if (pad_held & 0x1000000)
        cam_view.eye.vx -= 0x80;
    else if (pad_held & 0x800000)
        cam_view.eye.vx += 0x80;

    if (x < cam_view.eye.vx)
        cam_view.eye.vx -= 0x40;
    if (x + step < cam_view.eye.vx)
        cam_view.eye.vx = x + step;
    if (cam_view.eye.vx < x)
        cam_view.eye.vx += 0x40;
    if (cam_view.eye.vx < x - step)
        cam_view.eye.vx = x - step;

    if (pad_held & 0x400000)
        cam_view.eye.vy -= 0x80;
    else if (pad_held & 0x200000)
        cam_view.eye.vy += 0x80;

    if (y < cam_view.eye.vy)
        cam_view.eye.vy -= 0x40;
    if (y + step < cam_view.eye.vy)
        cam_view.eye.vy = y + step;
    if (cam_view.eye.vy < y)
        cam_view.eye.vy += 0x40;
    if (cam_view.eye.vy < y - step)
        cam_view.eye.vy = y - step;
}

/* Default GAME CONFIG settings in game_state: option flags 0xB0C at 0x4C,
   0 at 0x49 (HUD_DIR) and 1 at 0x48 (distance unit; 0 in France and
   Germany), the fields gamecfg_update copies from the options record. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", func_80079E58);
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", gamecfg_set_defaults);
#else
void gamecfg_set_defaults(void) {
    game_state->flags = 0xB0C;
    game_state->hud_dir = 0;
    game_state->units = USA_FRG(1, 0);
}
#endif

/* GAME CONFIG entry: sets menu_title and puts the cursor on EXIT. */
void gamecfg_enter(void) { menu_title = 0x18; gamecfg_cursor = 0; }

/* GAME CONFIG screen: moves the cursor (gamecfg_cursor, rows 0-8), toggles the byte
   options at 0x210-0x215 of save_sys_rec, steps the two levels at 0x208 and
   0x20A, copies them into game_state and draws the rows. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/keycfg", gamecfg_update);
#else
void gamecfg_update(void)
{
    int changed;
    int up, down;
    int pad[4]; /* FAKE(pad): frame size */

    if (D_800B854C == 1) {
        D_800B854C = 0;
        gamecfg_enter();
    }
    if (pad_pressed & 0x06000000) {
        if (gamecfg_cursor == 0) {
            title_wipe = 2;
            snd_play(2, 0x54, 0x54);
        }
    } else if (pad_pressed & 0x08000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
    }
    if ((unsigned char)title_wipe == 3) {
        opt_screen = 0;
        if (cdq_get_stream_index() != -1) {
            cdq_stream_ctl(2, 0, 0);
        }
    }
    if ((pad_pressed & 0x400000) && gamecfg_cursor < 8) {
        snd_play(0, 0x54, 0x54);
        gamecfg_cursor++;
    } else if ((pad_pressed & 0x200000) && gamecfg_cursor > 0) {
        snd_play(0, 0x54, 0x54);
        gamecfg_cursor--;
    }
    snd_se_volume = save_sys_rec->se_volume;
    changed = 0;
    up = pad_pressed & 0x1000000;
    down = pad_pressed & 0x800000;
    snd_cd_volume = save_sys_rec->cd_volume;
    switch (gamecfg_cursor) {
    case 1:
        if (up && save_sys_rec->f212 == 1) {
            save_sys_rec->f212 = 0;
            changed = 1;
        } else if (down && save_sys_rec->f212 == 0) {
            save_sys_rec->f212 = 1;
            changed = 1;
        }
        break;
    case 2:
        if (up && save_sys_rec->opt_units == 0) {
            save_sys_rec->opt_units = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_units == 1) {
            save_sys_rec->opt_units = 0;
            changed = 1;
        }
        break;
    case 3:
        if (up && save_sys_rec->opt_hud_dir == 0) {
            save_sys_rec->opt_hud_dir = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_hud_dir == 1) {
            save_sys_rec->opt_hud_dir = 0;
            changed = 1;
        }
        break;
    case 4:
        if (up && save_sys_rec->f211 == 1) {
            save_sys_rec->f211 = 0;
            changed = 1;
        } else if (down && save_sys_rec->f211 == 0) {
            save_sys_rec->f211 = 1;
            changed = 1;
        }
        break;
    case 5:
        if (up && save_sys_rec->f213 == 1) {
            save_sys_rec->f213 = 0;
            changed = 1;
        } else if (down && save_sys_rec->f213 == 0) {
            save_sys_rec->f213 = 1;
            changed = 1;
        }
        break;
    case 6:
        if (up && save_sys_rec->opt_mono == 0) {
            save_sys_rec->opt_mono = 1;
            changed = 1;
        } else if (down && save_sys_rec->opt_mono == 1) {
            save_sys_rec->opt_mono = 0;
            changed = 1;
        }
        break;
    }
    up = pad_repeat & 0x1000000;
    down = pad_repeat & 0x800000;
    switch (gamecfg_cursor) {
    case 7:
        if (up) {
            if (snd_se_volume < 0x3FFF) {
                snd_se_volume += 0x200;
                changed = 1;
            }
            if (snd_se_volume >= 0x4000) {
                snd_se_volume = 0x3FFF;
            }
        } else if (down) {
            if (snd_se_volume > 0) {
                snd_se_volume -= 0x200;
                changed = 1;
            }
            if (snd_se_volume < 0) {
                snd_se_volume = 0;
            }
        }
        break;
    case 8:
        if (up) {
            if (snd_cd_volume < 0x7FFF) {
                snd_cd_volume += 0x400;
            }
            if (snd_cd_volume > 0x7FFF) {
                snd_cd_volume = 0x7FFF;
            }
            snd_set_cd_volume(1);
        } else if (down) {
            if (snd_cd_volume > 0) {
                snd_cd_volume -= 0x400;
            }
            if (snd_cd_volume < 0) {
                snd_cd_volume = 0;
            }
            snd_set_cd_volume(1);
        }
        break;
    }
    if (changed == 1) {
        snd_play(0xB, 0x54, 0x54);
    }
    game_state->hud_dir = save_sys_rec->opt_hud_dir;
    game_state->units = save_sys_rec->opt_units;
    if (save_sys_rec->f212 == 1) {
        game_state->flags |= 0x100;
    } else {
        game_state->flags &= ~0x100;
    }
    if (save_sys_rec->f211 == 1) {
        game_state->flags |= 0x200;
    } else {
        game_state->flags &= ~0x200;
    }
    if (save_sys_rec->f213 == 1) {
        game_state->flags |= 0x800;
    } else {
        game_state->flags &= ~0x800;
    }
    snd_mono = save_sys_rec->opt_mono;
    cdvol_set_mono(snd_mono);
    menu_font = 1;
    menu_font_prop = 1;
    save_sys_rec->flags = game_state->flags;
    menu_font_clut = 7;
    save_sys_rec->se_volume = snd_se_volume;
    save_sys_rec->cd_volume = snd_cd_volume;
    if (gamecfg_cursor == 0) {
        menu_font_clut = 0;
    }
    menu_print((int)D_800B73E0, 0x20, 0x20);
    gamecfg_draw_choice(1, save_sys_rec->f212, 1, 0x40, (int)D_800B7464, (int)D_800B7460);
    gamecfg_draw_choice(3, save_sys_rec->opt_hud_dir, 0, 0x80, (int)D_800B7490, (int)D_800B7498);
    gamecfg_draw_choice(2, save_sys_rec->opt_units, 0, 0x60, (int)D_800B74A0, (int)D_800B74A8);
    gamecfg_draw_choice(4, save_sys_rec->f211, 1, 0xA0, (int)D_800B7464, (int)D_800B7460);
    gamecfg_draw_choice(5, save_sys_rec->f213, 1, 0xC0, (int)D_80019E68, (int)D_800B74B0);
    gamecfg_draw_choice(6, save_sys_rec->opt_mono, 0, 0x100, (int)D_800B74B4, (int)D_800B74BC);
    gamecfg_draw_volume(7, snd_se_volume >> 7, 0x128);
    gamecfg_draw_volume(8, snd_cd_volume >> 8, 0x150);
    if (gamecfg_cursor == 8 && cdq_get_stream_index() == -1) {
        cdq_stream_ctl(0, 0xB40, 0x400);
        cdq_stream_ctl(1, 0, 3);
    }
    FRG_CAPTION(D_800B0C90[gamecfg_cursor]);
}
#endif
