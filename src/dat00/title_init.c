#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/opt.h"
#include "dat00/pad.h"
#include "dat00/save.h"
#include "dat00/snd.h"
#include "dat00/sys.h"
#include "dat00/title.h"
#include "dat00/functions.h"

#define OTP (((DispSlot *)disp_cur_slot)->ot[disp_buf] + 2)

/* title_init's uninitialised data: commons, which the linker places. */
POLY_FT4 *title_mission_pic;

/* Switches the title to screen 0, the top menu, as a new screen. */
#ifndef REGION_JAPAN
void title_goto_top(void) { title_screen_new = 1; title_screen = 0; }
#endif

/* Clears the frame buffer area (0, 0, disp_w x 480) to black and waits. Not called. */
void disp_clear_frame(void) { RECT r; r.y = 0; r.x = 0; r.h = 0x1E0; r.w = disp_w; ClearImage(&r, 0, 0, 0); DrawSync(0); }

/* title_init's .data, 0x800AD93C-0x800AD9E8. */
char game_state_sig[36] = "ACECOMBAT2 PHOENIX TEAM SCARFACE";
int mission_stage_tbl[34] = {
    0, 1, 2, 3, 4, 4, 5, 6,
    6, 7, 8, 8, 9, 0xA, 0, 0xB,
    0xC, 0xD, 0, 0xE, 0, 0x10, 0xF, 0xE,
    0xF, 0x10, 0x10, 0x10, 0x11, 0x11, 0x12, 0x13,
    0x14, 0x15,
};

/* Resets the title wipe (title_wipe 0, ten steps) and its 320x480 draw area. */
void title_wipe_init(void) {
    title_wipe_count = 10;
    title_wipe_rect.w = 0x140;
    title_wipe = 0;
    title_wipe_rect.x = 0;
    title_wipe_rect.y = 0;
    title_wipe_rect.h = 0x1E0;
    SetDrawArea((DR_AREA *)title_wipe_area, &title_wipe_rect);
}

/* Boot-time check of the game-state block game_state, which keeps its
   contents while its 32-byte signature is intact: checks the header against game_state_sig. On a
   match only save_sys_rec and save_slot_rec are set and save_apply_settings is called
   (returns 0); otherwise the header is rewritten, the block's fields are reset
   and the setup calls run. */
int sys_init_state_block(void)
{
    char *p;
    SaveSys *q;
    GameState *s, *h, *t;
    int i;

    h = game_state;
    p = (char *)h;
    for (i = 0; i < 0x20; i++, p++) {
        if (*p != game_state_sig[i])
            break;
    }
    if (i == 0x20) {
        save_sys_rec = &h->sys;
        save_slot_rec = &h->slot;
        save_apply_settings();
        return 0;
    }
    for (i = 0; i < 0x20; i++)
        game_state->sig[i] = game_state_sig[i];

    s = game_state;
    s->level = 1;
    s->aces_down = -1;
    s->wingman_order = -1;
    s->wingman_ac = -1;
    s->wingman = -1;
    s->aircraft = 0;
    s->mission = 0;
    s->alt_route = 0;
    s->stage = 0;
    s->ac_set = 0;
    s->demo_count = 0;
    if (s->sys_merged == 2)
        s->sys_merged = 1;
    else
        s->sys_merged = 0;
    gamecfg_set_defaults();

    t = game_state;
    q = &t->sys;
    save_sys_rec = q;
    save_slot_rec = &t->slot;
    if (t->sys_merged == 0)
        save_sys_init(q);
    save_slot_init(save_slot_rec);
    save_apply_settings();
    FELL_OFF(0);
}

/* Copies the progress fields of the save slot record save_slot_rec into the
   game_state block and msel_branch. */
void save_slot_apply(void) { SaveSlot *p = save_slot_rec; GameState *q = game_state; int w; q->level = p->level; q->ac_set = p->ac_set; q->stage = p->stage; w = p->alt_route; msel_branch = p->branch; q->alt_route = w; }

/* Applies the saved settings: loads the key configuration, then copies the first bytes of save_slot_rec and fields of save_sys_rec into the
   game_state block and into msel_branch, snd_se_volume, snd_cd_volume and
   snd_mono, calling opt_apply_screen_offset, snd_set_cd_volume(1) and cdvol_set_mono on
   the way. */
void save_apply_settings(void)
{
    SaveSlot *p;
    GameState *q;
    int w;
    int v;
    int a;
    int b;
    unsigned char c;
    SaveSys *o;
    SaveSys *r;

    keycfg_load_record();
    p = save_slot_rec;
    q = game_state;
    q->level = p->level;
    q->ac_set = p->ac_set;
    q->stage = p->stage;
    w = p->alt_route;
    c = p->branch;
    q->alt_route = w;
    o = save_sys_rec;
    v = o->flags;
    msel_branch = c;
    q->flags = v;
    q->hud_dir = o->opt_hud_dir;
    game_state->units = save_sys_rec->opt_units;
    opt_apply_screen_offset();
    r = save_sys_rec;
    a = r->se_volume;
    b = r->cd_volume;
    snd_se_volume = a;
    snd_cd_volume = b;
    snd_set_cd_volume(1);
    snd_mono = save_sys_rec->opt_mono;
    cdvol_set_mono(snd_mono);
}

/* FREE MISSION list (title_game_update): moves the selected mission
   (game_state + 0x30) up or down through the 33 missions, skipping three
   numbers and those not yet flagged in save_sys_rec, and sets the mission
   words at 0x28 and 0x2C of the block from it. */
void title_free_mission_step(void)
{
    int i;

    i = game_state->mission + 1;

    if (pad_repeat & 0x1000000) {
        snd_play(0xB, 0x54, 0x54);
        if (i < 0x22) {
            do {
                i++;
                if (i == 0xE || i == 0x12 || i == 0x14)
                    i++;
                if (save_sys_rec->missions[i - 1] & 3)
                    break;
            } while (i < 0x22);
        }
    } else if (pad_repeat & 0x800000) {
        snd_play(0xB, 0x54, 0x54);
        if (i > 0) {
            do {
                i--;
                if (i == 0xE || i == 0x12 || i == 0x14)
                    i--;
                if (save_sys_rec->missions[i - 1] & 3)
                    break;
            } while (i > 0);
        }
    }

    if (i >= 0x22)
        i = 1;
    if (i <= 0)
        i = 0x21;

    if (i == 0x18 || i == 0x1B || i == 0x15 || i == 0x1D)
        game_state->alt_route = 1;
    else
        game_state->alt_route = 0;

    game_state->mission = i - 1;
    game_state->stage = mission_stage_tbl[i] - 1;
}

/* Allocates the two 64x96 POLY_FT4 of the FREE MISSION picture
   (title_mission_pic) at (0x38, 0xD0). */
void title_init_mission_pic(void) {
    int i;
    POLY_FT4 *b = (POLY_FT4 *)sys_heap_alloc(0x50);
    title_mission_pic = b;
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = b + i;
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C808080;
        p->x0 = 0x38;
        p->y0 = 0xD0;
        p->x1 = 0x78;
        p->y1 = 0xD0;
        p->x2 = 0x38;
        p->y2 = 0x130;
        p->x3 = 0x78;
        p->y3 = 0x130;
    }
}

/* Draws the FREE MISSION picture of mission a1: sets the texture page and
   UVs of the current POLY_FT4 of title_mission_pic for entry a1 and links
   it, then fills and links two TILEs (its frame). */
void title_draw_mission_pic(int a1)
{
    int a0;
    int t0;
    int k;
    int x;
    int y;
    int th;
    int v;
    int i;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    TILE *tp;

    if (a1 >= 0xE)
        a1 -= 1;
    if (a1 >= 0x11)
        a1 -= 1;
    if (a1 >= 0x12)
        a1 -= 1;

    y = (a1 % 15) + 0x1F0;
    a0 = y << 6;
    t0 = ((a1 & 3) << 5) + 0x300;
    y = (a1 >> 2) * 48;
    prim = title_mission_pic + disp_buf;
    k = a1 >= 0xF;
    x = a0 + (k << 4);

    p = prim;
    p->clut = x;
    if (y >= 0xF0) {
        y += 0x10;
    }

    th = t0 >> 6;
    t0 = (t0 & 0x3F) << 1;
    v = ((y >> 8) << 4) | (th | 0x80);
    y &= 0xFF;

    p->tpage = v;
    p->v0 = y;
    p->v1 = y;
    p->u0 = t0;
    p->u1 = t0 + 0x3F;
    p->u2 = t0;
    p->v2 = y + 0x2F;
    p->u3 = t0 + 0x3F;
    p->v3 = y + 0x2F;

    addPrim(OTP, prim);

    i = 0;
    while (i < 2) {
        tp = menu_tile_prims[disp_buf] + menu_tile_count;

        tp->code = tp->code & 0xFD;

        if (i == 1) {
            tp->x0 = 0x34;
            tp->y0 = 0xC8;
            tp->w = 0x48;
            tp->h = 0x70;
            tp->r0 = 0;
            tp->g0 = 0x40;
            tp->b0 = 0;
        } else {
            tp->x0 = 0x36;
            tp->y0 = 0xCA;
            tp->w = 0x44;
            tp->h = 0x6C;
            tp->r0 = 0;
            tp->g0 = 0;
            tp->b0 = 0;
        }
        i++;

        {
            /* FAKE(expr): DispSlot.ot[disp_buf] as a word of the slot moved by
               disp_buf pointers; the member form (ot[disp_buf]) does not match */
            intptr_t *b = (intptr_t *)(disp_buf * sizeof(u32 *) + (intptr_t)disp_cur_slot);
            setaddr(tp, getaddr((u32 *)(b[OFFSET_OF(DispSlot, ot) / sizeof(intptr_t)] + 8)));
            menu_tile_count = menu_tile_count + 1;
            setaddr((u32 *)(b[OFFSET_OF(DispSlot, ot) / sizeof(intptr_t)] + 8), tp);
        }
    }
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the key configuration's captions: its rows'
   values (keycfg_captions, 17, and keycfg_calib_captions, 9) and the 24 button
   actions. */
void keycfg_load_captions(void)
{
    int i;

    for (i = 0; i < 0x11; i++)
        caption_glyphs_load(keycfg_captions[i]);
    for (i = 0; i < 9; i++)
        caption_glyphs_load(keycfg_calib_captions[i]);
    for (i = 0; i < 0x18; i++)
        caption_glyphs_load(keycfg_action_captions[i]);
}
#endif

/* Allocates the title's pointer tables and fills them with the offsets of
   the data pack at sys_parts[0] (keycfg_pad1_models, keycfg_pad2_models, keycfg_pad3_models,
   keycfg_pad4_models, title_story_models, title_shapes, then mmdl_badge_models from the last
   entry's own table). */
void title_link_data(void)
{
    int i;
    int n;
    int *src;
    int *s0 UNSET_INIT(0);

    keycfg_pad1_models = (char **)sys_heap_alloc(2 * sizeof(char *));
    keycfg_pad2_models = (char **)sys_heap_alloc(4 * sizeof(char *));
    keycfg_pad3_models = (char **)sys_heap_alloc(4 * sizeof(char *));
    keycfg_pad4_models = (char **)sys_heap_alloc(5 * sizeof(char *));
    title_story_models = (unsigned char **)sys_heap_alloc(11 * sizeof(unsigned char *));
    *(int ***)&title_shapes = (int **)sys_heap_alloc(2 * sizeof(int *));
    mmdl_badge_models = (char **)sys_heap_alloc(22 * sizeof(char *));

    src = (int *)sys_parts[0];
    n = src[0];
    for (i = 0; i < n; i++) {
        if (i < 2)
            keycfg_pad1_models[i] = (char *)sys_parts[0] + src[i + 1];
        else if (i < 6)
            keycfg_pad2_models[i - 2] = (char *)sys_parts[0] + src[i + 1];
        else if (i < 10)
            keycfg_pad3_models[i - 6] = (char *)sys_parts[0] + src[i + 1];
        else if (i < 15)
            keycfg_pad4_models[i - 10] = (char *)sys_parts[0] + src[i + 1];
        else if (i < 26)
            title_story_models[i - 15] = (unsigned char *)sys_parts[0] + src[i + 1];
        else if (i < 28)
            title_shapes[i - 26] = (int *)((char *)sys_parts[0] + src[i + 1]);
        else
            s0 = (int *)((intptr_t)sys_parts[0] + src[i + 1]);
    }

    n = s0[0];
    for (i = 0; i < n; i++)
        mmdl_badge_models[i] = (char *)s0 + s0[i + 1];
}

/* Writes a primitive's first two words whole: length with a null link, then
   grey 0x80 with the GP0 code. */
#define INIT_PRIM(p, len, rgbc) (*(u32 *)(p) = (len) << 24, *(u32 *)((char *)(p) + 4) = (rgbc))

/* Options screen prims: calls gamecfg_init_bars, then allocates with sys_heap_alloc, for each of the
   two frame buffers, the screen's primitive pools (4 POLY_F3 in opt_arrow_tris,
   2 POLY_F4 in opt_bg_quads, 4 POLY_G4 in opt_color_bars, 8 POLY_G3 each in
   opt_stick_fan_red and opt_stick_fan_green) and fills in their fixed parts: four vertical
   gradient bars 16 wide from x 0xF0 (red, green, blue, white at the top,
   black at the bottom), a full-screen and an inset flat quad, and two sets
   of eight triangles around (0xC8, 0x78) and (0x78, 0x78). */
void opt_init_prims(void)
{
    int i, j;
    int x;
    POLY_G4 *g4;
    POLY_F4 *f4;
    POLY_F3 *f3;
    POLY_G3 *g3;

    gamecfg_init_bars();

    for (i = 0; i < 2; i++) {
        opt_arrow_tris[i] = (POLY_F3 *)sys_heap_alloc(0x50);
        opt_bg_quads[i] = sys_heap_alloc(0x30);
        opt_color_bars[i] = (POLY_G4 *)sys_heap_alloc(0x90);
        opt_stick_fan_red[i] = (POLY_G3 *)sys_heap_alloc(0xE0);
        opt_stick_fan_green[i] = (POLY_G3 *)sys_heap_alloc(0xE0);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            g4 = &opt_color_bars[i][j];
            INIT_PRIM(g4, 8, 0x38808080);
            g4->x0 = 0xF0 + j * 16;
            g4->y0 = 0x20;
            g4->x1 = 0x100 + j * 16;
            g4->y1 = 0x20;
            g4->x2 = 0xF0 + j * 16;
            g4->y2 = 0x1C0;
            g4->x3 = 0x100 + j * 16;
            g4->y3 = 0x1C0;
            if (j == 0) {
                g4->r0 = 0xFF; g4->g0 = 0; g4->b0 = 0;
                g4->r1 = 0xFF; g4->g1 = 0; g4->b1 = 0;
            } else if (j == 1) {
                g4->r0 = 0; g4->g0 = 0xFF; g4->b0 = 0;
                g4->r1 = 0; g4->g1 = 0xFF; g4->b1 = 0;
            } else if (j == 2) {
                g4->r0 = 0; g4->g0 = 0; g4->b0 = 0xFF;
                g4->r1 = 0; g4->g1 = 0; g4->b1 = 0xFF;
            } else if (j == 3) {
                g4->r0 = 0xFF; g4->g0 = 0xFF; g4->b0 = 0xFF;
                g4->r1 = 0xFF; g4->g1 = 0xFF; g4->b1 = 0xFF;
            }
            g4->r2 = 0; g4->g2 = 0; g4->b2 = 0;
            g4->r3 = 0; g4->g3 = 0; g4->b3 = 0;
        }

        for (j = 0; j < 2; j++) {
            f4 = &((POLY_F4 *)opt_bg_quads[i])[j];
            INIT_PRIM(f4, 5, 0x28808080);
            if (j == 0) {
                setXYWH(f4, 0, 2, 0x140, 0x1DE);
                f4->r0 = 0x20;
                f4->g0 = 0x40;
                f4->b0 = 0x20;
            } else {
                setXYWH(f4, 8, 0x20, 0x130, 0x1A0);
                f4->r0 = 0;
                f4->g0 = 0;
                f4->b0 = 0;
            }
        }

        for (j = 0; j < 4; j++) {
            f3 = &opt_arrow_tris[i][j];
            INIT_PRIM(f3, 4, 0x20808080);
        }

        for (j = 0; j < 8; j++) {
            g3 = &opt_stick_fan_red[i][j];
            INIT_PRIM(g3, 6, 0x30808080);
            g3->r0 = 0; g3->g0 = 0; g3->b0 = 0;
            g3->r1 = 0xFF; g3->g1 = 0; g3->b1 = 0;
            g3->r2 = 0xFF; g3->g2 = 0; g3->b2 = 0;
            if (j < 4) {
                x = 0xC8;
                g3->x0 = 0xC8;
            } else {
                x = 0x78;
                g3->x0 = 0x78;
            }
            g3->y0 = 0x78;
            switch (j & 3) {
            case 0:
                g3->x1 = x;
                g3->y1 = 0x40;
                g3->x2 = x + 0x1C;
                g3->y2 = 0x78;
                break;
            case 1:
                g3->x1 = x + 0x1C;
                g3->y1 = 0x78;
                g3->x2 = x;
                g3->y2 = 0xB0;
                break;
            case 2:
                g3->x1 = x;
                g3->y1 = 0xB0;
                g3->x2 = x - 0x1C;
                g3->y2 = 0x78;
                break;
            case 3:
                g3->x1 = x - 0x1C;
                g3->y1 = 0x78;
                g3->x2 = x;
                g3->y2 = 0x40;
                break;
            }
            g3 = &opt_stick_fan_green[i][j];
            INIT_PRIM(g3, 6, 0x30808080);
            g3->r0 = 0; g3->g0 = 0xFF; g3->b0 = 0;
            g3->r1 = 0; g3->g1 = 0; g3->b1 = 0;
            g3->r2 = 0; g3->g2 = 0; g3->b2 = 0;
            if (j < 4)
                g3->x0 = 0x78;
            else
                g3->x0 = 0xC8;
            g3->y0 = 0x78;
        }
    }
}

/* Entry of the options screen (opt_update, on a new screen): back to the
   options list with the cursor on its first row; stops the CD stream. */
void opt_enter(void) {
    D_800B8178 = 0x50;
    opt_screen = 0;
    opt_cursor = 0;
    D_800B8180 = 0x140;
    cdq_stream_ctl(2, 0, 0);
}
