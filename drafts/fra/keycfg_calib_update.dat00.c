/* France and Germany's keycfg_calib_update (menu_widgets.c), 4 of 421 words off:
   the prompt row is fixed at y 0x180 and the button is 9 or 4. Retail
   loads the constant 2 into v1 before pad_type into v0 for the button's
   compare; this loads pad_type first and swaps the two registers.
   Also tried: pad_type != 2, a switch, a ternary argument (19 off, y
   constant-folded), the button number in a local (size differs).
   Tried (2026-12-05): 2 == pad_type, y = 0x180 set again under
   pad_type == 2, y set after the CANCEL print, y set in each arm (8 bytes
   more), the Japanese body without the FAKE(var) locals plus the tile
   (14 off). sched1 ties the three insns before the branch (y's constant,
   the load, the 2) and keeps the later insn nearer the branch, so retail
   needs the 2 first, then the load, then y's constant in insn order. */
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
    y = 0x180;
    menu_print((int)D_80019CF4, 200, y);
    if (2 == pad_type)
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

