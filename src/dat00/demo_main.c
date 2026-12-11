#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/dbg.h"
#include "dat00/demo.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/font.h"
#include "dat00/map.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

#define O803C ((Obj803C *)plr_actor)
#define CUR ((FontState *)scratch_save_buf)
#define SET(o, k) \
    q->src = (o); q->font_no = k; q->clut = q->src->set->clut; q->cell_h = q->src->cell_h; q->glyph_set = q->src->set->page; q->alt_glyph_set = FONT_ALT(q->src, page); \
    q->row_w = q->src->set->row_w; q->alt_row_w = FONT_ALT(q->src, row_w); q->u = q->src->set->u; q->v = q->src->set->v; q->cell_w = q->src->cell_w; \
    q->alt_u = FONT_ALT(q->src, u); q->alt_v = FONT_ALT(q->src, v); q->wide_w = q->src->wide_w; \
    FONT_VAL(src) = q->src; FONT_VAL(font_no) = q->font_no; FONT_VAL(clut) = q->clut; FONT_VAL(glyph_set) = q->glyph_set; FONT_VAL(row_w) = q->row_w; \
    FONT_VAL(cell_h) = q->cell_h; FONT_VAL(u) = q->u; FONT_VAL(v) = q->v; FONT_VAL(cell_w) = q->cell_w; FONT_VAL(alt_glyph_set) = q->alt_glyph_set; \
    FONT_VAL(alt_row_w) = q->alt_row_w; FONT_VAL(alt_u) = q->alt_u; FONT_VAL(alt_v) = q->alt_v; FONT_VAL(wide_w) = q->wide_w;
#define OT (((DispSlot *)disp_cur_slot)->ot[disp_buf])
#define DRAW(c) \
    if ((c) > 0) { \
        POLY_F4 *q = &flt_fade_quads[disp_buf]; \
        u32 *ot = OT; \
        *(u_long *)&q->r0 = (c) | 0x2A000000; \
        addPrim(ot, q); \
        addPrim(ot, (DR_TPAGE *)(flt_fade_tpages + disp_buf * 8)); \
    }
#define SAVE() \
    CUR->x = FONT_VAL(x); CUR->y = FONT_VAL(y); CUR->home_x = FONT_VAL(home_x); CUR->home_y = FONT_VAL(home_y); \
    CUR->color = FONT_VAL(color); CUR->src = FONT_VAL(src); CUR->font_no = FONT_VAL(font_no); \
    CUR->cell_h = FONT_VAL(cell_h); CUR->glyph_set = FONT_VAL(glyph_set); CUR->row_w = FONT_VAL(row_w); CUR->u = FONT_VAL(u); \
    CUR->v = FONT_VAL(v); CUR->cell_w = FONT_VAL(cell_w); CUR->alt_glyph_set = FONT_VAL(alt_glyph_set); CUR->alt_row_w = FONT_VAL(alt_row_w); \
    CUR->alt_u = FONT_VAL(alt_u); CUR->alt_v = FONT_VAL(alt_v); CUR->wide_w = FONT_VAL(wide_w);
#define LOAD(q) \
    FONT_VAL(x) = q->x; FONT_VAL(y) = q->y; FONT_VAL(home_x) = q->home_x; FONT_VAL(home_y) = q->home_y; \
    FONT_VAL(color) = q->color; FONT_VAL(src) = q->src; FONT_VAL(font_no) = q->font_no; FONT_VAL(clut) = q->clut; \
    FONT_VAL(cell_h) = q->cell_h; FONT_VAL(glyph_set) = q->glyph_set; FONT_VAL(row_w) = q->row_w; FONT_VAL(u) = q->u; \
    FONT_VAL(v) = q->v; FONT_VAL(cell_w) = q->cell_w; FONT_VAL(alt_glyph_set) = q->alt_glyph_set; FONT_VAL(alt_row_w) = q->alt_row_w; \
    FONT_VAL(alt_u) = q->alt_u; FONT_VAL(alt_v) = q->alt_v; FONT_VAL(wide_w) = q->wide_w;

/* demo_main's .data, 0x800ACF48-0x800ACF60. */
/* ? */ /* Custom glyphs 0x9C-0x9F printed blinking during a replay; the glyphs are not identified. */
/* The label has no terminator: printing it reads on into
   demo_flight_initials, whose first bytes are 0xA0 and 0. A host has the
   string it prints in the array. */
#ifdef PSX_BUILD
char demo_replay_label[] = { 0x9C, 0x9D, 0x9E, 0x9F };
#else
char demo_replay_label[] = { 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0 };
#endif
char demo_flight_initials[20] = {
    0xA0, 0, 0, 0, 0x4E, 0x2E, 0x59, 0,
    0x54, 0x2E, 0x54, 0, 0x4D, 0x2E, 0x4B, 0,
    0x4E, 0x2E, 0x53,
};

// name?: demo_stream_frames (computes the frame count of file arg of table 1 with cdld_request_count and discards it; not called, purpose unknown)
void cdld_file_frames(int arg) {
    CdldRequest record;

    record.entry = (unsigned int *)filetab_entry(1, arg);
    record.mode = 1;
    cdld_request_count(&record);
}

/* Game state 5, the replay ("DEMONSTRATION" / "BONUS ATTRACT"; state flag
   0x1000 shows the texts of demo_texts): sets it up with demo_init and runs demo_frame until the
   replay has looped twice (demo_loops) or the pad ends it, then returns to
   state 2, the title. */
int demo_run(void) {
    RECT r;

    demo_init();
    pad_read();
    VSync(0);
    sys_frame_count = 0;
    demo_loops = 0;

    for (;;) {
        if (demo_loops >= 2
            || (!(game_state->flags & 0x1000) ? (pad_raw_pressed & 0x800) != 0
                                                       : pad_raw == 0x802F)) {
            sys_mode_done = 1;
            sys_next_mode = 2;
        }

        if (sys_mode_done == 1)
            break;

        pad_read();
        demo_frame();
    }

    VSync(0);
    SetDispMask(0);

    r.y = 0;
    r.x = 0;
    r.h = 0x1E0;
    r.w = disp_w;

    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(2);
    snd_stop_all();
    snd_stop_all_and_stream();

    return sys_next_mode;
}

/* One replay frame (the counterpart of flt_frame): unless sys_paused is set, plays back the recording, steps the game and moves
 * map_scroll_x/map_scroll_z by a rotated vector; then waits for VSync, puts the
 * display environment, passes each 0x6A8-byte view record with flag 2 to
 * disp_slot_draw, flips disp_buf, clears the records' ordering tables for
 * the new buffer and selects that buffer's primitive pools. */
void demo_frame(void)
{
    u8 *pp;
    DispSlot *q;
    SVECTOR *v;
    int t;
    int z;
    intptr_t i;
    int k;
    int m;
    int *e;

    dbg_win_pick();
    pp = 0;
    if (sys_paused == 0) {
        demo_replay_load_frame();
        demo_replay_camera();

        {
        int f = game_state->flags;
        demo_replay_frame = demo_replay_frame + 1;
        if (f & 0x1000) {
            demo_texts_update();
        }
        }

        SetRotMatrix(&plr_actor->mat);

        {
        z = 0x200 - (abs(cam_obj.m.pos.vy + 0x3A98000) >> 16);
        }
        if (z < 0x40) {
            z = 0x40;
        }

        v = &SCRATCH->sv;
        v->vy = 0;
        v->vx = 0;
        v->vz = z << 3;
        ApplyRotMatrix(v, &SCRATCH->vec);

        map_scroll_x = (map_scroll_x - (SCRATCH->vec.vx >> 3)) % 0x8000;
        map_scroll_z = (map_scroll_z - (SCRATCH->vec.vz >> 3)) % 0x8000;

        sys_frame_count = sys_frame_count + 1;
        flt_phase_time = flt_phase_time + 1;
        plr_stage_time = plr_stage_time + 1;
    }

    map_high_prev = map_high;
    if (cam_obj.m.pos.vy < -0x3A98000) {
        map_high = 1;
    } else {
        map_high = 0;
    }

    demo_draw();
    DrawSync(0);
    /* pp is still 0 here, so this call never runs; retail has the test and
       the call all the same (title_frame's has a value to test). */
    if (pp) {
        disp_slot_set_envs(pp);
    }

    sys_frame_total = sys_frame_total + 1;
    sys_work_rcnt = GetRCnt(0xF2000001);
    sys_work_vblanks = sys_frame_vblanks;

    VSync(2);
    sys_frame_vblanks = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);
    PutDispEnv((DISPENV *)sys_draw_ctx);

    if (map_high != map_high_prev) {
        q = disp_slots;
        pp = (u8 *)&q[1];

        if (map_high) {
            t = sky_high_colors[flt_mission_flags & 7][3];
            *(int *)&q[1].env[1].isbg = t;
        } else {
            t = q[1].bg;
            *(int *)&q[1].env[1].isbg = t;
        }
        *(int *)&q[1].env[0].isbg = t;

        SetDrawEnv(&((DispSlot *)pp)->drenv[0], &((DispSlot *)pp)->env[0]);
        SetDrawEnv(&((DispSlot *)pp)->drenv[1], &((DispSlot *)pp)->env[1]);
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

    for (i = dbg_win_count - 1; i >= 0; i--) {
        e = (int *)dbg_win_list[i];
        if (((DispSlot *)e)->flags & 2) {
            disp_slot_draw(e);
        }
    }

    {
        int oldstate;
        int oldcount;

        oldstate = disp_buf;
        oldcount = sys_vblank_count;
        sys_vblank_count = 0;
        disp_buf = oldstate ^ 1;
        sys_frame_ticks = oldcount;
    }

    for (k = 0; k < 8; k++) {
        pp = (u8 *)disp_slots + k * sizeof(DispSlot);

        if (((DispSlot *)pp)->flags & 0x102) {
            ClearOTagR((u_long *)((DispSlot *)pp)->ot[disp_buf], ((DispSlot *)pp)->depth);

            if (((DispSlot *)pp)->flags & 4) {
                for (z = 0, i = 0; z < 1; z++, i += sizeof(FontTextList)) {
                    if (*(int *)(i + (intptr_t)((DispSlot *)pp)->mode[disp_buf]) == 1) {
                        ClearOTagR((u_long *)((FontTextList *)(i + (intptr_t)((DispSlot *)pp)->mode[disp_buf]))->ot, 2);
                        *(int *)(i + (intptr_t)((DispSlot *)pp)->mode[disp_buf]) = 0;
                    }
                }
            }

            if (((DispSlot *)pp)->flags & 8) {
                ClearOTagR((u_long *)&((DispSlot *)pp)->ot1[disp_buf], 1);
            }

            ((DispSlot *)pp)->rec->x = ((DispSlot *)pp)->rec->home_x;
            ((DispSlot *)pp)->rec->y = ((DispSlot *)pp)->rec->home_y;

            if (((DispSlot *)pp)->flags & 0x100) {
                ((DispSlot *)pp)->flags = ((DispSlot *)pp)->flags & ~0x100;
            }
        }

        if (((DispSlot *)pp)->flags & 0x200) {
            int flags;
            DispSlot *elem;
            DispSlot *head;

            flags = ((DispSlot *)pp)->flags & ~0x200;
            m = dbg_win_count;
            ((DispSlot *)pp)->flags = flags | 3;

            if (m > 0) {
                do {
                    elem = (DispSlot *)dbg_win_list[m - 1];
                    dbg_win_list[m] = (char *)elem;
                    elem->order = elem->order + 1;
                    m--;
                } while (m > 0);
            }

            dbg_win_list[0] = (char *)pp;
            head = (DispSlot *)dbg_win_list[0];
            dbg_win_count = dbg_win_count + 1;
            head->order = 0;
        }
    }

    sys_prim_ofs = 0;
    dbg_sp_count = 0;
    {
    int t = disp_buf;
    sys_draw_ctx = (char *)&sys_draw_ctxs[t];
    prim_f3_next = prim_f3_buf[t];
    prim_f4_next = prim_f4_buf[t];
    { POLY_FT3 **p9 = prim_ft3_next; *p9 = (POLY_FT3 *)prim_ft3_buf[t]; }
    prim_ft4_next = prim_ft4_buf[t];
    prim_gt3_next = prim_gt3_buf[t];
    prim_gt4_next = prim_gt4_buf[t];
    }

    DrawSyncCallback((void (*)(void))sys_drawsync_cb);
}

/* Draws a replay frame (the counterpart of flt_draw): switches the scratchpad draw context between the
 * three views under disp_slots (saving and reloading the 19-word record at
 * scratch_save_buf each time), draws a full-screen fade whose level comes from
 * cam_obj.m.pos.vy or sys_frame_count, then the overlay text and the input-sequence
 * counter demo_input_seq. */
void demo_draw(void) {
    FontState *q;
    int v;
    int t;
    int *c;
    int *bc;

    if (O803C->f[0] & 0x400) {
        ((Obj803C *)plr_shadow)->f[0] |= 0x400;
        ((Obj803C *)plr_shadow)->f[1] = O803C->f[9];
        ((Obj803C *)plr_shadow)->f[2] = O803C->f[7] + 0x10000;
        ((Obj803C *)plr_shadow)->f[3] = O803C->f[11];
    } else {
        ((Obj803C *)plr_shadow)->f[0] &= ~0x400;
    }
    SAVE();
    {
        FontState *np = (FontState *)disp_slots[1].rec;
        disp_cur_slot = (char *)&disp_slots[1];
        scratch_save_buf = (char *)np;
        LOAD(np);
    }
#ifdef PSX_BUILD
    /* PROTO: this call passes disp_cur_slot, which sky_draw does not read;
       a host calls it with none */
    ((void (*)(char *))sky_draw)(disp_cur_slot);
#else
    sky_draw();
#endif
    SAVE();
    {
        FontState *np = (FontState *)disp_slots[3].rec;
        disp_cur_slot = (char *)&disp_slots[3];
        scratch_save_buf = (char *)np;
        LOAD(np);
    }
    SAVE();
    bc = &cam_obj.m.pos.vx;
    map_draw(bc[1]);
    obj_draw_all();
    LOAD(CUR);
    if (bc[1] < (int)0xFCD68000 ||
        ((game_state->flags & 0x1000) && sys_frame_count >= 0x9B7)) {
        if ((game_state->flags & 0x1000) && sys_frame_count >= 0x9B7) {
            v = (sys_frame_count - 0x9B6) * 4;
            if (v >= 0x100) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            goto tail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; a copy of the tail in this arm is not merged by cross-jumping */
        } else if ((flt_mission_flags & 0x400800) == 0x800) {
            v = abs(bc[1] + 0x3A98000);
            v = 0xFF - (v >> 14);
        tail:
            if (v > 0) {
                v = v + (((v << 8) + v) << 8);
                SetDrawTPage((DR_TPAGE *)((intptr_t)flt_fade_tpages + disp_buf * 8), 0, 1, 0x41);
                DRAW(v)
            }
        } else {
            v = abs(bc[1] + 0x3A98000);
            v = 0xFF - (v >> 15);
            if (!(flt_mission_flags & 0x400000) && map_high != 0) {
                if (v < 0x25) {
                    v = 0x25;
                }
                if (cam_obj.m.rot.pitch > 0x200) {
                    t = (cam_obj.m.rot.pitch >> 2) - 0xC0;
                    if (t > 0) {
                        v += t;
                        if (v >= 0x100) {
                            v = 0xFF;
                        }
                    }
                }
            }
            v = v + (((v << 8) + v) << 8);
            DRAW(v)
        }
    }
    SAVE();
    {
        FontState *np = (FontState *)disp_slots[2].rec;
        disp_cur_slot = (char *)&disp_slots[2];
        scratch_save_buf = (char *)np;
        LOAD(np);
    }
    if (game_state->flags & 0x1000) {
        demo_texts_draw();
    } else if (sys_frame_count & 0xC) {
        FONT_CUR->color = 0xB;
        font_print_ascii(demo_replay_label, 0xFC, 0x10);
    }
    if (pad_raw_pressed == 0x40) {
        demo_input_seq = demo_input_seq + 1;
    } else if ((pad_raw & ~0x4F) == 0) {
        if (demo_input_seq != 7 && (pad_raw & ~0x40)) {
            demo_input_seq = 8;
        }
    } else {
        demo_input_seq = 8;
    }
    if ((pad_raw & 0xF) == 0xF && demo_input_seq == 7) {
        if ((unsigned)(demo_flight_no - 1) < 4) {
            FONT_VAL(color) = 0xC;
            {
                FontState *q = CUR;
                SET(font_table, 0);
            }
            font_print_ascii("FLIGHT ", 0x108, 0xD8);
            font_print_ascii(demo_flight_initials + demo_flight_no * 4, FONT_CUR->x, 0xD8);
            {
                FontState *q = CUR;
                SET(font_table + 2, 2);
            }
        }
    }
    FONT_CUR->color = 7;
    dbg_frame_hook();
    dbg_menu_update();
}

/* Slides the texts of demo_texts in before their start frame and out after
   their end frame (fields 0x1C and 0x1E against sys_frame_count), by the
   per-frame steps in fields 0x14 and 0x18. */
void demo_texts_update(void)
{
    int i;
    DemoText *p;

    for (i = 0; i < demo_text_count; i++) {
        p = demo_texts[i];
        if (p->flags & 0x100) {
            if (sys_frame_count < p->arrive_time) {
                int d = p->arrive_time - sys_frame_count;

                if (p->accel_x != 0)
                    p->off_x = p->accel_x * (d + 1) * (d / 2);
                if (p->accel_y != 0)
                    p->off_y = p->accel_y * (d + 1) * (d / 2);
                if (d & 1) {
                    p->off_x += p->accel_x * ((d + 1) / 2);
                    p->off_y += p->accel_y * ((d + 1) / 2);
                }
            } else if (sys_frame_count > p->leave_time) {
                int e = sys_frame_count - p->leave_time;

                if (p->accel_x != 0)
                    p->off_x = -(p->accel_x * (e + 1)) * (e / 2);
                if (p->accel_y != 0)
                    p->off_y = -(p->accel_y * (e + 1)) * (e / 2);
                if (e & 1) {
                    p->off_x -= p->accel_x * ((e + 1) / 2);
                    p->off_y -= p->accel_y * ((e + 1) / 2);
                }
                if (p->flags & 0x80) {
                    p->off_x = ~p->off_x + 1;
                    p->off_y = ~p->off_y + 1;
                }
            } else {
                p->off_x = 0;
                p->off_y = 0;
            }
        }
    }
}

/* Draws the text of each visible entry of demo_texts at its position, in the
   colour of its low three flag bits. */
void demo_texts_draw(void)
{
    int i;
    DemoText *p;
    int x;
    int y;

    for (i = 0; i < demo_text_count; i++) {
        p = demo_texts[i];
        x = (p->x + p->off_x) >> 8;
        y = (p->y + p->off_y) >> 8;
        if ((p->flags & 0x100) && (unsigned int)(x + 0x9F) < 0x1DF
            && (unsigned int)(y + 7) < 0xF7) {
            FONT_CUR->color = p->flags & 7;
            font_print_ascii((unsigned char *)(p + 1), x, y);
        }
    }
}
