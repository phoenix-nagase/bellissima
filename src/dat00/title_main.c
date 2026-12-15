#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/menu.h"
#include "dat00/pad.h"
#include "dat00/prim.h"
#include "dat00/save.h"
#include "dat00/sys.h"
#include "dat00/title.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern POLY_FT4 *title_tile_prims[];
extern POLY_FT4 *title_pic_prims[];
extern POLY_FT4 *title_strip_prims[];
extern LINE_F2 *title_line_prims[];

/* title_main's uninitialised data: commons, which the linker places. */
int title_strip_scroll;
int title_line_count;
int title_intro_phase;
// name?: (set to 0x140 by title_reset; nothing reads it)
short D_800B810C;
int pad_repeat_count;
int title_phase;
int title_tile_scroll;
int title_intro_hold;
POLY_FT4 *title_upper_quad; /* ? */ /* one POLY_FT4 per buffer, 80x20 at y 0x198 of the title screen; what it shows is not pinned */
int title_intro_timer;
// name?: disp_prim_mode? (disp_init sizes the 0x20-byte list 0x600 when it equals 4, else 0x9E8; nothing writes it, so it stays 0)
int D_800B8558;
int title_fade;
POLY_FT4 *title_lower_quad; /* ? */ /* one POLY_FT4 per buffer, 16 high at y 0x1B8 of the title screen; what it shows is not pinned */

/* Clears the disp_w x 480 frame buffer area, waiting a frame after each of
   two passes. */
void disp_clear(void) {
    RECT r;
    int i;
    r.y = 0;
    r.x = 0;
    r.h = 0x1E0;
    r.w = disp_w;
    for (i = 0; i < 2; i++) {
        ClearImage(&r, 0, 0, 0);
        DrawSync(0);
        VSync(0);
    }
}

/* Runs frames until sys_mode_done becomes 1, then blanks and clears the display
   and returns the next state, sys_next_mode. */
int title_run(void)
{
    RECT r;
    title_init();
    pad_read();
    VSync(0);
    while (1) {
        if (sys_mode_done == 1) {
            break;
        }
        pad_read();
        pad_repeat_update();
        dbg_input_hook();
        snd_update();
        title_frame();
    }
    VSync(0);
    SetDispMask(0);
    r.x = r.y = 0;
    r.w = disp_w;
    r.h = 0x1E0;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(2);
    snd_stop_all_and_stream();
    return sys_next_mode;
}

/* End of frame: saves the scratchpad words 0x00-0x48 to scratch_save_buf and loads them from the buffer that slot 3 points to at +0x3C, flips the buffer index disp_buf, clears the order tables of the eight 0x6A8-byte slots, resets the per-frame counters and selects the next buffer's tables. Order within the frame: title_update, DrawSync, VSync(sys_vsync_mode), ResetRCnt, ResetGraph(1) (which cancels any drawing still running before the flip), PutDispEnv, then disp_slot_draw for slots 1, 3 and 2, the debug windows and slot 0. */
void title_frame(void) {
    FontState *save;
    FontState *src;
    int v7;
    DispSlot *base;
    u8 *s0;
    u8 *r;
    intptr_t d;
    int n;
    intptr_t off;
    int s2;
    int s3;
    int s4;
    int s5;
    int v0;
    intptr_t v1;
    int i;
    int j;
    u32 *p;
    intptr_t t;

    dbg_win_pick();
    dbg_win_drag();
    sys_paused = 0;
    title_frame_hook();
    save = (FontState *)scratch_save_buf;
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
    sys_frame_count = sys_frame_count + 1;
    save->alt_u = FONT_VAL(alt_u);
    save->alt_v = FONT_VAL(alt_v);
    save->wide_w = FONT_VAL(wide_w);
    base = disp_slots;
    src = (FontState *)base[3].rec;
    FONT_CUR->x = src->x;
    FONT_CUR->y = src->y;
    FONT_CUR->home_x = src->home_x;
    FONT_CUR->home_y = src->home_y;
    FONT_CUR->color = src->color;
    FONT_CUR->src = src->src;
    FONT_CUR->font_no = src->font_no;
    v7 = src->clut;
    FONT_CUR->cell_h = src->cell_h;
    FONT_CUR->glyph_set = src->glyph_set;
    FONT_CUR->row_w = src->row_w;
    FONT_CUR->u = src->u;
    disp_cur_slot = (char *)&base[3];
    scratch_save_buf = (char *)src;
    FONT_VAL(clut) = v7;
    FONT_VAL(v) = src->v;
    FONT_VAL(cell_w) = src->cell_w;
    FONT_VAL(alt_glyph_set) = src->alt_glyph_set;
    FONT_VAL(alt_row_w) = src->alt_row_w;
    FONT_VAL(alt_u) = src->alt_u;
    FONT_VAL(alt_v) = src->alt_v;
    FONT_VAL(wide_w) = src->wide_w;
    title_update();
    r = dbg_win_resized();

    if (disp_slots[4].flags & 2) {
        dbg_info_draw();
    }

    DrawSync(0);

    if (r) {
        disp_slot_set_envs(r);
    }

    sys_frame_total = sys_frame_total + 1;
    sys_work_rcnt = GetRCnt(0xF2000001);
    sys_work_vblanks = sys_frame_vblanks;
    VSync(sys_vsync_mode);
    sys_frame_vblanks = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);

    if (disp_ofs_on == 1) {
        d = (intptr_t)disp_ofs_env;
        SetDefDispEnv((DISPENV *)d, disp_ofs_x >> 8, disp_ofs_y >> 8, 0x140, 0xF0);
        PutDispEnv((DISPENV *)d);
    } else {
        PutDispEnv((DISPENV *)sys_draw_ctx);
    }

    if (disp_slots[1].flags & 2) {
        disp_slot_draw(&disp_slots[1]);
    }
    if (disp_slots[3].flags & 2) {
        disp_slot_draw(&disp_slots[3]);
    }
    if (disp_slots[2].flags & 2) {
        disp_slot_draw(&disp_slots[2]);
    }

    for (n = dbg_win_count - 1; n >= 0; n--) {
        if (((DispSlot *)dbg_win_list[n])->flags & 2) {
            disp_slot_draw((void *)dbg_win_list[n]);
        }
    }

    if (disp_slots[0].flags & 2) {
        disp_slot_draw(disp_slots);
    }

    s4 = 0;
    s5 = 1;
    v0 = disp_buf;
    v1 = sys_vblank_count;
    s3 = 0;
    sys_vblank_count = 0;
    v0 ^= 1;
    disp_buf = v0;
    sys_frame_ticks = v1;

    do {
        s0 = (u8 *)disp_slots + s3;

        if (((DispSlot *)s0)->flags & 0x102) {
            ClearOTagR((void *)((DispSlot *)s0)->ot[disp_buf],
                          ((DispSlot *)s0)->depth);

            if (((DispSlot *)s0)->flags & 4) {
                s2 = 0;
                off = 0;
                do {
                    p = (u32 *)(off + (intptr_t)((DispSlot *)s0)->mode[disp_buf]);
                    if (*p == s5) {
                        ClearOTagR((void *)((FontTextList *)p)->ot, 2);
                        *(int *)(off + (intptr_t)((DispSlot *)s0)->mode[disp_buf]) = 0;
                    }
                    s2++;
                    off += sizeof(FontTextList);
                } while (s2 <= 0);
            }

            if (((DispSlot *)s0)->flags & 8) {
                ClearOTagR((u_long *)&((DispSlot *)s0)->ot1[disp_buf], 1);
            }

            v1 = (intptr_t)((DispSlot *)s0)->rec;
            ((FontState *)v1)->x = ((FontState *)v1)->home_x;
            v1 = (intptr_t)((DispSlot *)s0)->rec;
            ((FontState *)v1)->y = ((FontState *)v1)->home_y;

            v1 = ((DispSlot *)s0)->flags;
            if (v1 & 0x100) {
                ((DispSlot *)s0)->flags = v1 & ~0x100;
            }
        }

        v1 = ((DispSlot *)s0)->flags;
        if (v1 & 0x200) {
            i = dbg_win_count;
            ((DispSlot *)s0)->flags = (v1 & ~0x200) | 3;
            if (i > 0) {
                do {
                    t = (intptr_t)dbg_win_list[i - 1];
                    dbg_win_list[i] = (char *)t;
                    i--;
                    ((DispSlot *)t)->order += 1;
                } while (i > 0);
            }
            dbg_win_list[0] = (char *)s0;
            v1 = (intptr_t)dbg_win_list[0];
            dbg_win_count = dbg_win_count + 1;
            ((DispSlot *)v1)->order = 0;
        }

        s4++;
        s3 += sizeof(DispSlot);
    } while (s4 < 8);

    sys_prim_ofs = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    dbg_sp_count = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;

    j = disp_buf;

    sys_draw_ctx = (char *)&sys_draw_ctxs[j];
    prim_f3_next = prim_f3_buf[j];
    prim_f4_next = prim_f4_buf[j];
    *(char **)prim_ft3_next = prim_ft3_buf[j];
    prim_ft4_next = prim_ft4_buf[j];
    prim_gt3_next = prim_gt3_buf[j];
    prim_gt4_next = prim_gt4_buf[j];

    ((void (*)(void *, void *))DrawSyncCallback)((void *)sys_drawsync_cb,
                                              (void *)sys_draw_ctxs);

}

/* Empty; called once per frame by title_frame. */
void title_frame_hook(void) {
}

/* Saves scratchpad words 0..0x48 (all but 0x1C) to the buffer scratch_save_buf
   points to, loads them from the one at 0x1434 of disp_slots, makes that
   buffer the current one with disp_cur_slot at 0x13F8, then calls
   title_screen_update and dbg_menu_update. The menus build their primitives and link them into the
   order tables here; there is no separate draw pass, and disp_slot_draw in title_frame only sends the tables to the GPU. */
void title_update(void)
{
    FontState *p;
    FontState *q;

    p = (FontState *)scratch_save_buf;

    p->x = FONT_VAL(x);
    p->y = FONT_VAL(y);
    p->home_x = FONT_VAL(home_x);
    p->home_y = FONT_VAL(home_y);
    p->color = FONT_VAL(color);
    p->src = FONT_VAL(src);
    p->font_no = FONT_VAL(font_no);
    p->cell_h = FONT_VAL(cell_h);
    p->glyph_set = FONT_VAL(glyph_set);
    p->row_w = FONT_VAL(row_w);
    p->u = FONT_VAL(u);
    p->v = FONT_VAL(v);
    p->cell_w = FONT_VAL(cell_w);
    p->alt_glyph_set = FONT_VAL(alt_glyph_set);
    p->alt_row_w = FONT_VAL(alt_row_w);
    p->alt_u = FONT_VAL(alt_u);
    p->alt_v = FONT_VAL(alt_v);
    p->wide_w = FONT_VAL(wide_w);

    q = (FontState *)disp_slots[3].rec;

    FONT_VAL(x) = q->x;
    FONT_VAL(y) = q->y;
    FONT_VAL(home_x) = q->home_x;
    FONT_VAL(home_y) = q->home_y;
    FONT_VAL(color) = q->color;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    disp_cur_slot = (char *)&disp_slots[3];
    scratch_save_buf = (char *)q;
    FONT_CUR->cell_w = q->cell_w;
    FONT_CUR->alt_glyph_set = q->alt_glyph_set;
    FONT_CUR->alt_row_w = q->alt_row_w;
    FONT_CUR->alt_u = q->alt_u;
    FONT_CUR->alt_v = q->alt_v;
    FONT_CUR->wide_w = q->wide_w;


    title_screen_update();
    dbg_menu_update();
}

/* Key repeat for the menus: pad_repeat is the new presses, or the held
   buttons on the tenth frame of holding and every fourth one after. */
void pad_repeat_update(void) {
    int a;
    int t;
    pad_repeat = 0;
    if (pad_pressed != 0) {
        pad_repeat = pad_pressed;
        pad_repeat_count = 0;
    } else {
        a = pad_held;
        if (a != 0) {
            t = pad_repeat_count;
            pad_repeat_count = t + 1;
            if (t + 1 >= 10 && ((t - 9) & 3) == 0) {
                pad_repeat = a;
            }
        }
    }
}

/* Initialises the display, sets up the packet buffers and installs the vertical-blank callback.
   The title has the same display as the menus (see menu_init_gfx). Nothing is
   cleared during a frame: slot 3, flagged 0x880 below, is the one whose draw
   environment has a background fill (flag 0x80), which is what clears
   the picture each frame. */
void title_init(void) {
    int v[8];
    int i;
    int k;
    title_init_vars();
    sys_load_mode();
    disp_init();
    sys_reset_state();
    title_init_hook();
    k = 3;
    for (i = 7; i >= 0; i--) {
        v[i] = k;
    }
    v[3] = 0x880;
    disp_init_slots(disp_w, disp_h, 8, (intptr_t)v);
    title_init_slots();
    disp_slots_setup();
    VSyncCallback((void (*)(void))sys_vsync_cb);
    title_start_stream();
    title_init_state();
    PutDrawEnv(&((DispSlot *)disp_cur_slot)->env[disp_buf]);
    PutDispEnv((DISPENV *)sys_draw_ctx);
    SetDispMask(1);
}

/* Sets the stream list to file entries 0x1C, 0x17, 0x1D and 0x20 and starts
   the stream (cdq_stream_ctl mode 0); called by title_init and from two
   places in save_card.c. */
void title_start_stream(void) { int v[4]; v[0] = 0x1C; v[1] = 0x17; v[2] = 0x1D; v[3] = 0x20; cdq_set_stream_list(v, 4); cdq_stream_ctl(0, 0x800, 0x100); }

/* Title scene defaults: 320x480 interlaced display, the per-frame counters
   cleared, the heap offset sys_heap_used back at sys_heap_mark. */
void title_init_vars(void) { disp_interlace = 1; disp_w = 0x140; dbg_count_5 = 0; dbg_count_4 = 0; dbg_count_3 = 0; dbg_count_2 = 0; dbg_count_1 = 0; dbg_count_0 = 0; disp_h = 0x1E0; sys_heap_used = sys_heap_mark; }

/* Claims the pack already loaded at the heap's free end: allocates its size
   (the first word at offset sys_heap_used of sys_heap, rounded down to a
   word), stores the two section pointers its header gives in sys_parts[0]
   and [1] and moves sys_heap_used back by the distance from the second
   section (offs[1]) to the end its size gives, so that section's memory is
   free again. No caller. */
void sys_claim_heap_pack(void)
{
    char *buf;
    int i;

    buf = sys_heap_alloc(*(unsigned int *)(sys_heap + sys_heap_used) >> 2 << 2);
    for (i = 0; i < 2; i++)
        sys_parts[i] = buf + ((PackHdr *)buf)->offs[i];
    sys_heap_used -= (buf + ((PackHdr *)buf)->size) - (buf + ((PackHdr *)buf)->offs[1]);
}

/* Sets up the two display environments, the geometry offset and the two
   0x4000-byte buffers of sys_draw_ctxs, then allocates the six per-buffer
   primitive lists (the 0x20-byte one sized by D_800B8558) and writes the
   length and code bytes of the 0x28- and 0x34-byte primitives. */
void disp_init(void)
{
    int i;
    int size;
    int mode;
    int idx;
    char *a, *b, *c, *d, *e, *f;
    char **p0, **p1, **p2, **p3, **p4, **p5, **base, **q;

    SetDefDispEnv(&sys_draw_ctxs[1].disp, 0, 0, disp_w, disp_h);

    if (disp_interlace == 0) {
        SetDefDispEnv(&sys_draw_ctxs[0].disp, 0,
                      disp_h, disp_w, disp_h);
    } else {
        SetDefDispEnv(&sys_draw_ctxs[0].disp, 0,
                      0, disp_w, disp_h);
        sys_draw_ctxs[1].disp.isinter = 1;
        sys_draw_ctxs[0].disp.isinter = 1;
    }

    opt_apply_screen_offset();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
    sys_prim_ofs = 0;

    for (i = 0; i < 2; i++)
        /* FAKE(expr): the cast makes the index pointer arithmetic; sys_draw_ctxs[i].buf is an indexed store, one instruction longer */
        ((DispBuf *)sys_draw_ctxs)[i].buf = sys_heap_alloc(0x4000);

    mode = 4;
    p5 = prim_gt4_buf;
    base = p5;
    p4 = prim_gt3_buf;
    p3 = prim_ft4_buf;
    p2 = prim_ft3_buf;
    p1 = prim_f4_buf;
    p0 = prim_f3_buf;

    do {
    if (D_800B8558 == mode)
        size = 0x600;
    else
        size = 0x9E8;

    *p0 = sys_heap_alloc(0);
    *p1 = sys_heap_alloc(0);
    *p2 = sys_heap_alloc(size << 5);
    *p3 = sys_heap_alloc(0);
    *p4 = sys_heap_alloc(0x5000);
    *p5 = sys_heap_alloc(0x6800);
    /* FAKE(dead): never entered: the first list is allocated with no entries. (The
       loop still has to be here; an empty do { } while (0) gives the same
       code.) */
    for (size = 0; size < 0; size++) {
        p0[0][size * 0x14 + 3] = 4;
        p0[0][size * 0x14 + 7] = 0x20;
    }

    size = 0;
    q = p4;
    for (; size < 0x200; size++) {
        q[0][size * 0x28 + 3] = 9;
        q[0][size * 0x28 + 7] = 0x34;
    }
    size = 0;
    q = p5;
    for (; size < 0x200; size++) {
        q[0][size * 0x34 + 3] = 0xC;
        q[0][size * 0x34 + 7] = 0x3C;
    }
    p5++;
    p4++;
    p3++;
    p2++;
    p1++;
    p0++;
    } while ((intptr_t)p5 < (intptr_t)(base + 2));

    idx = disp_buf;
    a = prim_f3_buf[idx];
    b = prim_f4_buf[idx];
    c = prim_ft3_buf[idx];
    d = prim_ft4_buf[idx];
    e = prim_gt3_buf[idx];
    f = prim_gt4_buf[idx];
    prim_f3_next = a;
    prim_f4_next = b;
    prim_ft3_next[0] = (POLY_FT3 *)c;
    prim_ft4_next = d;
    prim_gt3_next = e;
    prim_gt4_next = f;
}

/* Empty; called once by title_init. */
void title_init_hook(void) {
}

/* Initialises the draw-slot records of the frame's packet buffers (mode words, size and offset fields), points each slot's source record at font_table + 0x48 and copies it into the scratchpad words 0x10-0x48, then sets up the two semi-transparent sprite strips. */
void title_init_slots(void)
{
    DispSlot *fp;
    DispSlot *a0;
    FontState *t9;
    DispSlot *p;
    intptr_t a1;
    FontState *q;
    int *xp;
    intptr_t e1;
    intptr_t c1;
    int d1;
    int a2;
    int a3;
    int t0;
    int t1;
    int s1;

    a2 = 7;
    t1 = 3;
    fp = disp_slots;
    a3 = disp_w;
    t0 = disp_h;
    a1 = (intptr_t)font_table;
    a0 = fp;
    t9 = fp->rec;
    disp_cur_slot = (char *)fp;
    fp->flags = a2;
    fp->x = 0;
    fp->y = 0;
    fp->w = a3;
    fp->h = t0;
    fp = fp + 1;
    scratch_save_buf = (char *)t9;
    t9 = fp->rec;
    fp->flags = t1;
    fp->x = 0;
    fp->y = 0;
    fp->w = a3;
    fp->h = t0;
    scratch_save_buf = (char *)t9;

    /* slot 3 and its text state */
    t9 = a0[3].rec;
    e1 = (intptr_t)((FontEntry *)a1 + 3);
    a0[3].flags = a2;
    a0[3].x = 0;
    a0[3].y = 0;
    a0[3].w = a3;
    a0[3].h = t0;
    t9->src = (FontEntry *)e1;
    t9->font_no = t1;
    xp = (int *)t9->src->set;
    *(char *volatile *)&disp_cur_slot = (char *)fp; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    fp = &a0[3];
    disp_cur_slot = (char *)fp;
    scratch_save_buf = (char *)t9;
    t9->clut = ((FontGlyphSet *)xp)->clut;
    t9->cell_h = t9->src->cell_h;
    t9->glyph_set = t9->src->set->page;
    t9->alt_glyph_set = FONT_ALT(t9->src, page);
    t9->row_w = t9->src->set->row_w;
    t9->alt_row_w = FONT_ALT(t9->src, row_w);
    t9->u = t9->src->set->u;
    t9->v = t9->src->set->v;
    t9->cell_w = t9->src->cell_w;
    t9->alt_u = FONT_ALT(t9->src, u);
    t9->alt_v = FONT_ALT(t9->src, v);
    t9->wide_w = t9->src->wide_w;
    FONT_VAL(src) = t9->src;
    FONT_VAL(font_no) = t9->font_no;
    FONT_VAL(clut) = t9->clut;
    FONT_VAL(glyph_set) = t9->glyph_set;
    FONT_VAL(row_w) = t9->row_w;
    FONT_VAL(cell_h) = t9->cell_h;
    FONT_VAL(u) = t9->u;
    FONT_VAL(v) = t9->v;
    FONT_VAL(cell_w) = t9->cell_w;
    FONT_VAL(alt_glyph_set) = t9->alt_glyph_set;
    FONT_VAL(alt_row_w) = t9->alt_row_w;
    FONT_VAL(alt_u) = t9->alt_u;
    FONT_VAL(alt_v) = t9->alt_v;
    FONT_VAL(wide_w) = t9->wide_w;
    FONT_VAL(color) = a2;

    /* slot 2 and its text state */
    t9 = a0[2].rec;
    a0[2].flags = a2;
    a0[2].x = 0;
    a0[2].y = 0;
    a0[2].w = a3;
    a0[2].h = t0;
    t9->src = (FontEntry *)e1;
    t9->font_no = t1;
    t9->clut = t9->src->set->clut;
    t9->cell_h = t9->src->cell_h;
    t9->glyph_set = t9->src->set->page;
    t9->alt_glyph_set = FONT_ALT(t9->src, page);
    t9->row_w = t9->src->set->row_w;
    fp = &a0[2];
    disp_cur_slot = (char *)fp;
    scratch_save_buf = (char *)t9;
    t9->alt_row_w = FONT_ALT(t9->src, row_w);
    t9->u = t9->src->set->u;
    t9->v = t9->src->set->v;
    t9->cell_w = t9->src->cell_w;
    t9->alt_u = FONT_ALT(t9->src, u);
    t9->alt_v = FONT_ALT(t9->src, v);
    t9->wide_w = t9->src->wide_w;
    FONT_VAL(src) = t9->src;
    FONT_VAL(font_no) = t9->font_no;
    FONT_VAL(clut) = t9->clut;
    FONT_VAL(glyph_set) = t9->glyph_set;
    FONT_VAL(row_w) = t9->row_w;
    FONT_VAL(cell_h) = t9->cell_h;
    FONT_VAL(u) = t9->u;
    FONT_VAL(v) = t9->v;
    FONT_VAL(cell_w) = t9->cell_w;
    FONT_VAL(alt_glyph_set) = t9->alt_glyph_set;
    FONT_VAL(alt_row_w) = t9->alt_row_w;
    FONT_VAL(alt_u) = t9->alt_u;
    FONT_VAL(alt_v) = t9->alt_v;
    FONT_VAL(wide_w) = t9->wide_w;
    FONT_VAL(color) = 1;

    /* slot 4, the dbg_info window */
    fp = &a0[4];
    s1 = 0;
    disp_cur_slot = (char *)fp;
    t9 = a0[4].rec;
    a0[4].flags = 12;
    a0[4].w = 0x50;
    a0[4].h = 0x60;
    a0[4].x = 2;
    a0[4].y = 0x20;
    a0[4].draw_fn = (intptr_t)dbg_info_toggle_format;
    scratch_save_buf = (char *)t9;
    a0[4].flags = a0[4].flags | 0x40;

    for (s1 = 0; s1 < 2; s1++) {
        fp->tile[s1].r0 = 0;
        fp->tile[s1].g0 = 0;
        fp->tile[s1].b0 = 0;
        SetSemiTrans(&fp->tile[s1], 1);
    }

    /* slot 4's text state */
    c1 = (intptr_t)font_table;
    q = (FontState *)scratch_save_buf;
    q->src = (FontEntry *)c1 + 3;
    q->font_no = 3;
    q->clut = q->src->set->clut;
    q->cell_h = q->src->cell_h;
    q->glyph_set = q->src->set->page;
    q->alt_glyph_set = FONT_ALT(q->src, page);
    q->row_w = q->src->set->row_w;
    q->alt_row_w = FONT_ALT(q->src, row_w);
    q->u = q->src->set->u;
    q->v = q->src->set->v;
    q->cell_w = q->src->cell_w;
    q->alt_u = FONT_ALT(q->src, u);
    q->alt_v = FONT_ALT(q->src, v);
    q->wide_w = q->src->wide_w;
    FONT_VAL(src) = q->src;
    FONT_VAL(font_no) = q->font_no;
    FONT_VAL(clut) = q->clut;
    FONT_VAL(glyph_set) = q->glyph_set;
    FONT_VAL(row_w) = q->row_w;
    FONT_VAL(cell_h) = q->cell_h;
    FONT_VAL(u) = q->u;
    FONT_VAL(v) = q->v;
    FONT_VAL(cell_w) = q->cell_w;
    FONT_VAL(alt_glyph_set) = q->alt_glyph_set;
    FONT_VAL(alt_row_w) = q->alt_row_w;
    FONT_VAL(alt_u) = q->alt_u;
    FONT_VAL(alt_v) = q->alt_v;
    FONT_VAL(wide_w) = q->wide_w;

    /* slot 5, the dbg_menu window, and its text state */
    c1 += sizeof(FontEntry);
    p = disp_slots;
    t9 = p[5].rec;
    p[5].flags = 12;
    p[5].x = 0xA0;
    p[5].y = 0x78;
    p[5].w = 0x48;
    p[5].h = dbg_menu_count * 12;
    t9->src = (FontEntry *)c1;
    d1 = 1;
    t9->font_no = d1;
    t9->clut = t9->src->set->clut;
    t9->cell_h = t9->src->cell_h;
    t9->glyph_set = t9->src->set->page;
    fp = &p[5];
    FONT_VAL(color) = d1;
    disp_cur_slot = (char *)fp;
    scratch_save_buf = (char *)t9;
    t9->alt_glyph_set = FONT_ALT(t9->src, page);
    t9->row_w = t9->src->set->row_w;
    t9->alt_row_w = FONT_ALT(t9->src, row_w);
    t9->u = t9->src->set->u;
    t9->v = t9->src->set->v;
    t9->cell_w = t9->src->cell_w;
    t9->alt_u = FONT_ALT(t9->src, u);
    t9->alt_v = FONT_ALT(t9->src, v);
    t9->wide_w = t9->src->wide_w;
    FONT_CUR->src = t9->src;
    FONT_CUR->font_no = t9->font_no;
    FONT_CUR->clut = t9->clut;
    FONT_CUR->glyph_set = t9->glyph_set;
    FONT_CUR->row_w = t9->row_w;
    FONT_CUR->cell_h = t9->cell_h;
    FONT_CUR->u = t9->u;
    FONT_CUR->v = t9->v;
    FONT_CUR->cell_w = t9->cell_w;
    FONT_CUR->alt_glyph_set = t9->alt_glyph_set;
    FONT_CUR->alt_row_w = t9->alt_row_w;
    FONT_CUR->alt_u = t9->alt_u;
    FONT_CUR->alt_v = t9->alt_v;
    FONT_CUR->wide_w = t9->wide_w;
    p[5].flags = p[5].flags | 0x40;

    /* black background tiles */
    for (s1 = 0; s1 < 2; s1++) {
        fp->tile[s1].r0 = 0;
        fp->tile[s1].g0 = 0;
        fp->tile[s1].b0 = 0;
    }
}

/* Resets the menu state: widths 0x140 and 0x50, counters cleared, and
   title_phase 0 when word 0x6F of save_slot_rec is positive, else 2. */
void title_reset(void)
{
    D_800B810C = 0x140;
    title_cursor = 1;
    title_fade = 0;
    title_intro_timer = 0;
    D_800B8178 = 0x50;
    D_800B8180 = 0x140;
    if (save_slot_rec->play_time > 0)
        title_phase = 0;
    else
        title_phase = 2;
    title_intro_hold = 0;
    title_intro_phase = 0;
    title_strip_scroll = 0;
    title_tile_scroll = 0;
}

/* Allocates the menu's primitive buffers, one of each per draw buffer, and
 * fills in their constant fields: 3 background quads (title_pic_prims), 48 tiles
 * cut 32x63 from an 8-column texture grid (title_tile_prims), 4 quads of which the
 * last is a full-width strip (title_strip_prims: strips 0 to 2 are additive clouds
 * over y 0 to 128, scrolling and repeating every 255 pixels; strip 3 is the bottom strip, y 438 to 480, a quad textured from one texel), one quad each in title_upper_quad and
 * title_lower_quad, and 1024 green lines (title_line_prims; Japan sets up 2048
 * in the same 0x4000 bytes, and places the two quads differently). */
void title_init_bg_prims(void)
{
    int i, j;
    int u, v;
    POLY_FT4 *p; /* FAKE(expr): its tag words go through PrimWords; as setTagLen the last one is stored again after the loop */
    LINE_F2 *l;

    for (i = 0; i < 2; i++)
        title_pic_prims[i] = (POLY_FT4 *)sys_heap_alloc(0x78);
    for (i = 0; i < 2; i++)
        title_tile_prims[i] = (POLY_FT4 *)sys_heap_alloc(0x780);
    for (i = 0; i < 2; i++)
        title_strip_prims[i] = (POLY_FT4 *)sys_heap_alloc(0xA0);
    title_lower_quad = (POLY_FT4 *)sys_heap_alloc(0x50);
    title_upper_quad = (POLY_FT4 *)sys_heap_alloc(0x50);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = &title_pic_prims[i][j];
            ((PrimWords *)p)->w[0] = 0x09000000;
            *(u_long *)&p->r0 = 0x2C808080;
            p->clut = 0x7850;
            p->tpage = 0x8E;
            if (j == 0) {
                setUVWH(p, 0, 0, 0x7C, 0x40);
                setXYWH(p, 0x8D, 0xF4, 0x7C, 0x40);
            } else if (j == 1) {
                setUVWH(p, 0x7C, 0, 0x83, 0x74);
                setXYWH(p, 0x98, 0x1A, 0x83, 0x74);
            } else {
                setUVWH(p, 0, 0x74, 0xFF, 0x66);
                setXYWH(p, 0x1C, 0x8E, 0xFF, 0x66);
            }
        }

        for (j = 0; j < 0x30; j++) {
            p = &title_tile_prims[i][j];
            ((PrimWords *)p)->w[0] = 0x09000000;
            *(u_long *)&p->r0 = 0x2C808080;
            if ((j & 0xF) >= 8) {
                p->tpage = 0x8A;
                p->clut = 0x7890;
            } else {
                p->tpage = 0x88;
                p->clut = 0x7890;
            }
            u = (j << 5) & 0xE0;
            v = (j & 0xF0) << 2;
            if (u == 0xE0) {
                setUVWH(p, u, v, 0x1F, 0x3F);
            } else {
                setUVWH(p, u, v, 0x20, 0x3F);
            }
        }

        for (j = 0; j < 4; j++) {
            p = &title_strip_prims[i][j];
            ((PrimWords *)p)->w[0] = 0x09000000;
            *(u_long *)&p->r0 = 0x2C808080;
            if (j < 3) {
                SetSemiTrans(p, 1);
                p->tpage = 0x28;
                p->clut = 0x7A8E;
                setUVWH(p, 0, 0xC0, 0xFF, 0x3F);
            } else {
                p->tpage = 0x88;
                p->clut = 0x7890;
                setUVWH(p, 0, 0xBE, 1, 1);
                setXYWH(p, 0, 0x1B6, 0x140, 0x2A);
            }
        }

        p = &title_upper_quad[i];
        ((PrimWords *)p)->w[0] = 0x09000000;
        *(u_long *)&p->r0 = 0x2C808080;
        p->tpage = 0x18;
        p->clut = 0x7915;
        setUVWH(p, 0, 0, 0x50, 0x14);
        setXYWH(p, USA_JPN_JPN1(0x7A, 0x7A, 0x7C), 0x198, 0x50, 0x14);

        p = &title_lower_quad[i];
        ((PrimWords *)p)->w[0] = 0x09000000;
        *(u_long *)&p->r0 = 0x2C606060;
        p->tpage = 0x18;
        p->clut = 0x7A8E;
        setUVWH(p, 0, 0x40, USA_JPN(0xE4, 0xD0), 0x10);
        setXYWH(p, USA_JPN(0x2E, 0x38), 0x1B8, USA_JPN(0xE4, 0xD0), 0x10);
    }

    for (i = 0; i < 2; i++) {
        title_line_prims[i] = (LINE_F2 *)sys_heap_alloc(0x4000);
        for (j = 0; j < USA_JPN(0x400, 0x800); j++) {
            l = &title_line_prims[i][j];
            SetLineF2(l);
            l->r0 = 0;
            l->g0 = 0xFF;
            l->b0 = 0;
        }
    }
}

/* Per-frame fade step: starts the sequence through title_intro_step while idle; otherwise
 * sets the brightness of three quads, links them and two more into the ordering
 * table, advances title_fade and runs title_draw_tiles. Returns title_phase. */
int title_draw(void)
{
    u32 *ot;
    POLY_FT4 *p;
    int color;
    int i;
    int c;
    int off;

    ot = (u32 *)((intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf] + 8);

    if (title_phase == 0) {
        title_phase = title_intro_step();
        if (pad_pressed != 0) {
            pad_pressed = 0;
            title_phase = 1;
            title_fade = 0;
        }
    } else {
        color = title_fade;
        if (color < 0)
            color = 0;
        if (color >= 0x100)
            color = 0x80;

        for (i = 0; i < 3; i++) {
            p = &title_pic_prims[disp_buf][i];
            p->r0 = color;
            p->g0 = color;
            p->b0 = color;
            addPrim(ot, p);
        }

        c = title_fade;
        title_fade = c + 1;
        if ((unsigned)(c - 0x80) < 0x7F)
            title_fade = c + 8;

        off = disp_buf * 0x28;
        p = (POLY_FT4 *)((u8 *)title_lower_quad + off);
        addPrim(ot, p);

        p = (POLY_FT4 *)((u8 *)title_upper_quad + off);
        addPrim(ot, p);

        if (title_phase == 1)
            menu_draw_bg(0);
        if (title_phase > 0)
            title_draw_tiles();
    }

    return title_phase;
}

/* Places the 48 scrolling tiles and four more textured quads, with brightness from title_fade, links the visible ones into the ordering table and advances the two scroll counters.
   The tiles are 16 columns (i & 0xF, every 32 units, 3 rows) projected with
   RotTransPers about the screen's middle (x - 0x100, scaled by 3). Their u
   comes from 8 columns (u = (i << 5) & 0xE0, the second 8 on the next
   texture page), and the column at u 0xE0 is cut 0x1F wide, so its far u is
   0xFF and does not wrap to 0. The three cloud strips (strip_prims 0 to 2)
   are placed from title_strip_scroll: strips 0 and 1 are moved along the
   screen, 0xFF wide at most and cut at the right edge, and strip 2 enters at
   x 0 with its u stepping back as it widens, so a strip's u moves only for
   the one entering. */
void title_draw_tiles(void)
{
    int unused[4]; /* FAKE(pad): frame size */
    int i;
    int mode;
    int x UNSET_INIT(0);
    int y UNSET_INIT(0);
    int z UNSET_INIT(0);
    int v;
    POLY_FT4 *p;
    int *q;

    mode = title_fade - 0x100;
    if (mode < 0)
        mode = 0;
    if (mode >= 0x41)
        mode = 0x40;

    q = &cam_view.eye.vx;
    q[0] = 0;
    cam_view.eye.vy = -0x26C;
    cam_view.eye.vz = -0x172;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    cam_view.roll = 0;

    SetGeomOffset(0xA0, 0x15C);
    SetGeomScreen(0x180);

    CAM_LOOK_AT1(q - 8);
    cam_set_eye(q - 8, q);
    SetTransMatrix((MATRIX *)(q - 8));
    SetRotMatrix((MATRIX *)(q - 8));

    for (i = 0; i < 0x30; i++) {
        p = title_tile_prims[disp_buf] + i;
        if (title_project_tile((short *)p, (title_tile_scroll + ((i & 0xF) << 5)) & 0x1FF,
                          (i & 0xF0) << 2) != 1) {
            p->r0 = mode;
 p->g0 = mode;
 p->b0 = mode;
            addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 3, p);
        }
    }

    p = title_strip_prims[disp_buf] + 3;
    p->r0 = mode;
 p->g0 = mode;
 p->b0 = mode;
    addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 4, p);

    mode = mode >> 2;

    for (i = 0; i < 3; i++) {
        p = title_strip_prims[disp_buf] + i;
        p->r0 = mode;
 p->g0 = mode;
 p->b0 = mode;

        if (i == 0) {
            y = title_strip_scroll;
            z = 0;
            x = 0x140 - y;
        } else if (i == 1) {
            v = title_strip_scroll;
            y = v + 0xFF;
            if (y >= 0x1FE)
                y = v - 0xFF;
            x = 0x140 - y;
            z = 0;
        } else if (i == 2) {
v = title_strip_scroll; if (v < 0xFF) x = v; else x = v - 0xFF;
            y = 0;
            z = 0xFF - x;
        }

        if (x >= 0xFF)
            x = 0xFF;

        if (x > 0) {
            p->x0 = y; p->y0 = 0; p->x1 = y + x; p->y1 = 0; p->x2 = y; p->y2 = 0x80; p->x3 = y + x; p->y3 = 0x80;
            p->u0 = z; p->v0 = 0xC0; p->u1 = z + x; p->v1 = 0xC0; p->u2 = z; p->v2 = 0xFF; p->u3 = z + x; p->v3 = 0xFF;
            addPrim(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 2, p);
        }
    }

    if (!(frame_counter & 1))
        title_tile_scroll = title_tile_scroll + 1;

    title_strip_scroll = title_strip_scroll + 1;
    if (title_tile_scroll >= 0x200)
        title_tile_scroll = 0;
    if (title_strip_scroll >= 0x1FE)
        title_strip_scroll = 0;

    SetGeomOffset(0xA0, 0xF0);
}

/* Projects one 0x60x0xC0 tile of the scrolling plane at grid position x, y
   with RotTransPers into the four vertices of the quad s; returns 1 when it
   lies off the 320-wide screen (its right edge is left of 0 or its left edge
   right of 320). Only the horizontal span is tested. */
int title_project_tile(short *s, int x, int y)
{
    short in[4][4];
    short out[4][2];
    int p, q;
    int i;

    x -= 0x100;
    x = x * 3;
    y -= 0x78;
    y = y * 3;
    in[0][0] = x;
    in[0][1] = y;
    in[0][2] = 0;
    in[1][0] = x + 0x60;
    in[1][1] = y;
    in[1][2] = 0;
    in[2][0] = x;
    in[2][1] = y + 0xC0;
    in[2][2] = 0;
    in[3][0] = x + 0x60;
    in[3][1] = y + 0xC0;
    in[3][2] = 0;
    for (i = 0; i < 4; i++)
        RotTransPers((SVECTOR *)in[i], (int *)out[i], (long *)&p, (long *)&q);
    s[4] = out[0][0];
    s[5] = out[0][1];
    s[8] = out[1][0];
    s[9] = out[1][1];
    s[12] = out[2][0];
    s[13] = out[2][1];
    s[16] = out[3][0];
    s[17] = out[3][1];
    if (s[16] < 0 || s[12] > 0x140)
        return 1;
    return 0;
}

/* Steps a two-phase sequence driven by title_intro_phase and the counter
   title_intro_timer; returns 1 when it has finished. */
int title_intro_step(void)
{
    int s0;
    int s1;
    int flag;
    int r;

    menu_draw_bg(0x10);
    flag = game_state->aircraft;
    title_line_count = 0;

    if (flag & 1) {
        r = title_draw_shape(0, title_intro_phase, title_intro_timer);
        s0 = 0x118 - title_intro_timer;
        if (s0 < 0)
            s0 = 0;

        if (title_intro_phase == 0)
            title_draw_shape(1, 2, s0);
        else
            title_draw_shape(1, 1, title_intro_timer);

        if (r == 1) {
            title_intro_hold++;
            if (title_intro_hold == 0x18) {
                title_intro_phase = 1;
                title_intro_timer = 0;
            }
            return 0;
        }

        if (title_intro_phase == 0) {
            title_intro_timer++;
        } else if (title_intro_phase == 1 && title_intro_timer >= 0x80) {
            title_intro_phase = 0;
            title_intro_timer = 0;
            title_fade = 0;
            title_intro_hold = 0;
            return 1;
        }

        title_intro_timer++;
        return 0;
    } else {
        s0 = 0x78 - title_intro_timer;
        if (s0 >= 0)
            s1 = 1;
        else {
            s0 = 0;
            s1 = 2;
        }
        title_draw_shape(0, s1, s0);
        title_draw_shape(1, s1, s0);
        title_intro_timer++;
        title_fade += 2;
        return title_intro_timer >= 0xA8;
    }
}

/* Queues the line primitives of shape idx (title_shapes[idx]: point count,
   line count, packed x/y points, then index pairs) into the ordering table,
   up to scale lines in mode 0; modes 1 and 2 stretch the points by scale.
   Lines off the 320x480 area are skipped. Returns 1 when the shape's lines
   run out before the limit, 0 otherwise. */
int title_draw_shape(int idx, int mode, int scale)
{
    int *s;
    int *tab;
    short *p;
    int n;
    int n1;
    int limit;
    int i;

    s = title_shapes[idx];
    tab = s + 2;
    n1 = s[1];
    n = s[0];
    limit = n1;
    p = (short *)(s + (n + 2));
    if (mode == 0)
        limit = scale;
    for (i = 0; i < limit; i++) {
        int q1;
        int q2;
        short x1;
        short x2;
        short y1;
        short y2;
        int b1;
        int b2;
        LINE_F2 *prim;

        if (i >= n1)
            return 1;

        q1 = tab[p[i * 2]];
        q2 = tab[p[i * 2 + 1]];
        prim = (LINE_F2 *)((char *)title_line_prims[disp_buf] + (title_line_count << 4));

        x1 = q1;
        x2 = q2;

        if (mode == 1) {
            int d = (short)q1 * scale;
            x2 = q1 + (d >> 2);
            x1 = x2;
        } else if (mode == 2) {
            x1 = q1 + (((short)q1 * scale) >> 4);
            x2 = q2 + (((short)q2 * scale) >> 4);
        }

        x1 += 0xA0;
        x2 += 0xA0;

        if (x1 < 0x141 && x2 < 0x141 &&
            x1 >= 0 && x2 >= 0) {
            b1 = q1 >> 16;
            b2 = q2 >> 16;
            y1 = b1;
            y2 = b2;

            if (mode == 1) {
                int d = b1 * scale;
                y2 = b1 + (d >> 2);
                y1 = y2;
            } else if (mode == 2) {
                y1 = b1 + ((b1 * scale) >> 4);
                y2 = b2 + ((b2 * scale) >> 4);
            }

            y1 += 0xC8;
            y2 += 0xC8;

            if (y1 < 0x1E1 && y2 < 0x1E1 &&
                y1 >= 0 && y2 >= 0) {
                prim->x0 = x1;
                prim->y0 = y1;
                prim->x1 = x2;
                prim->y1 = y2;

                setaddr(prim, getaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 1));
                setaddr(((DispSlot *)disp_cur_slot)->ot[disp_buf] + 1, prim);
                title_line_count = title_line_count + 1;
            }
        }
    }

    return 0;
}

/* Boot-time set-up of the title scene's state, from sys_init_globals: checks
   or rebuilds the game-state block (sys_init_state_block) and runs an empty hook. */
void title_init_once(void) { title_init_state_block(); title_init_once_hook(); }

// name?: title_check_state (wrapper of sys_init_state_block; its role beyond that is unknown)
/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void title_init_state_block(void) {
    sys_init_state_block();
}

/* Points save_slot_rec into the game_state block, runs save_slot_apply, clears
   flag bits 0x1000 and 0x2000 (calling save_slot_init) if 0x1000 was set,
   picks title_screen from bit 0x400 and the word at 0x8A4, runs the per-mode
   setup calls and, for mode 0 with title_phase == 2, two cdq_stream_ctl
   calls. Japan also sets up the caption's glyph sprites and loads the
   option captions' glyphs anew. */
void title_init_state(void)
{
    int tmp;
    GameState *q;
    GameState *r;
    int m;
    int k;

    title_screen_new = 1;
    save_slot_rec = &game_state->slot;
    save_slot_apply();

    q = game_state;
    tmp = q->flags;
    if (tmp & 0x1000) {
        m = tmp & ~0x1000;
        q->flags = m & ~0x2000;
        q->ending = 0;
        save_slot_init(save_slot_rec);
    }

    r = game_state;
    if (r->flags & 0x400) {
        title_screen = 1;
        r->ending = 0;
    } else {
        k = r->ending;
        if (k == 1) {
            r->ending = 0;
            title_screen = 6;
        } else if (k != 0) {
            title_screen = 7;
        } else {
            title_screen = 0;
        }
    }
    title_cursor = 1;

    title_wipe_init();
    title_init_prims();
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    caption_init_sprts();
#endif
    menu_bg_init();
    title_link_data();
    keycfg_calib_reset();
    menu_init_tables();
#ifdef REGION_JAPAN
    opt_load_captions();
#endif
    title_reset();

    if (title_screen == 0 && title_phase == 2) {
        cdq_stream_ctl(0, 0x800, 0x100);
        cdq_stream_ctl(1, 0, 0);
    }
    title_idle_timer = 0;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the key and game configuration captions. */
void opt_load_captions(void)
{
    keycfg_load_captions();
    gamecfg_load_captions();
}
#endif

/* Sets up the title scene's primitives: its background and label quads,
   then the other set-up calls and viewer_init_bg. */
void title_init_prims(void) { title_init_bg_prims(); title_init_label_prims(); win_init(); menu_text_init(); opt_init_prims(); menu_buttons_init(); title_init_mission_pic(); viewer_init_bg(); }

/* Allocates two buffers of four textured quads (one per draw buffer) and
 * fills them in: three 80x16 labels stacked at x 120, cut from one row of
 * the texture page (France and Germany: one 112 wide at x 104 and two 64
 * wide at x 128; Japan's Rev 1: the first two at x 122, the third two
 * lines lower), and a fourth quad left without coordinates. */
void title_init_label_prims(void)
{
    int i, j;
    POLY_FT4 *p;

    for (i = 0; i < 2; i++)
        title_label_prims[i] = (POLY_FT4 *)sys_heap_alloc(0xA0);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p = &title_label_prims[i][j];
            setTagLen(p, 9);
            *(u_long *)&p->r0 = 0x2C808080;
            p->tpage = 0x38;
            SetSemiTrans(p, 1);

            if (j < 3) {
                p->clut = 0x7A8E;
                if (j == 0) {
                    setUVWH(p, 0, 0x30, USA_FRG(0x50, 0x70), 0x10);
                    setXYWH(p, USA_JPN_JPN1(USA_FRG(0x78, 0x68), 0x78, 0x7A), 0x144, USA_FRG(0x50, 0x70), 0x10);
                } else if (j == 1) {
                    setUVWH(p, USA_FRG(0x50, 0x70), 0x30, USA_FRG(0x50, 0x40), 0x10);
                    setXYWH(p, USA_JPN_JPN1(USA_FRG(0x78, 0x80), 0x78, 0x7A), 0x15C, USA_FRG(0x50, 0x40), 0x10);
                } else if (j == 2) {
                    setUVWH(p, USA_FRG(0xA0, 0xB0), 0x30, USA_FRG(0x50, 0x40), 0x10);
                    setXYWH(p, USA_FRG(0x78, 0x80), USA_JPN_JPN1(0x173, 0x173, 0x175), USA_FRG(0x50, 0x40), 0x10);
                }
            } else {
                p->clut = 0x7A8D;
            }
        }
    }
}
