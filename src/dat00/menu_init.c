/* Menu setup (menu_init_*) and the save slot and system record initialisation. */
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/prim.h"
#include "dat00/save.h"
#include "dat00/sys.h"
#include "dat00/functions.h"


/* Fill a 0x4C-byte record from its source entry, then copy it to the
   scratchpad at 0x14. */
#define FILLREC(r) \
        r->clut = r->src->set->clut; \
        r->cell_h = r->src->cell_h; \
        r->glyph_set = r->src->set->page; \
        r->alt_glyph_set = FONT_ALT(r->src, page); \
        r->row_w = r->src->set->row_w; \
        r->alt_row_w = FONT_ALT(r->src, row_w); \
        r->u = r->src->set->u; \
        r->v = r->src->set->v; \
        r->cell_w = r->src->cell_w; \
        r->alt_u = FONT_ALT(r->src, u); \
        r->alt_v = FONT_ALT(r->src, v); \
        r->wide_w = r->src->wide_w;
#define TOSCR(r) \
        FONT_VAL(src) = r->src; \
        FONT_VAL(font_no) = r->font_no; \
        FONT_VAL(clut) = r->clut; \
        FONT_VAL(glyph_set) = r->glyph_set; \
        FONT_VAL(row_w) = r->row_w; \
        FONT_VAL(cell_h) = r->cell_h; \
        FONT_VAL(u) = r->u; \
        FONT_VAL(v) = r->v; \
        FONT_VAL(cell_w) = r->cell_w; \
        FONT_VAL(alt_glyph_set) = r->alt_glyph_set; \
        FONT_VAL(alt_row_w) = r->alt_row_w; \
        FONT_VAL(alt_u) = r->alt_u; \
        FONT_VAL(alt_v) = r->alt_v; \
        FONT_VAL(wide_w) = r->wide_w;

/* menu_init's uninitialised data: commons, which the linker places. */
int menu_heap_mark;
/* The menus' two CD entries, the list cdq_load_list loads: [0] the aircraft
   set's, [1] the mission's; entry numbers, which the load turns into the
   addresses the entries are loaded to. */
intptr_t menu_entries[2];

/* Loads the scene's two CD entries behind the loading screen
   (sys_load_mode), then sets up the slots, the menu state and the music. */
void menu_init_sync(void) {
    menu_alloc_prims();
    sys_load_mode();
    sys_reset_state();
    menu_init_hook();
    disp_init_slots(disp_w, disp_h, 8, 0);
    menu_init_slots();
    disp_slots_setup();
    menu_init_state();
    menu_init_music();
}

/* Completion callback of cdq_load_list: sets menu_load_done. */
void menu_load_done_cb(void) { menu_load_done = 1; }

/* Starts loading the scene's two CD entries in the background (n 1 when the
   state's +0x5C is set) at the heap noted in menu_heap_mark, with minimal
   packet buffers meanwhile, and picks the first page after the flight. */
void menu_init_async(void) {
    int o1, o2;
    menu_init_common();
    sys_reset_state();
    menu_init_hook();
    disp_init_slots(disp_w, disp_h, 8, 0);
    menu_init_slots();
    disp_slots_setup();
    menu_load_done = 0;
    menu_heap_mark = sys_heap_used;
    cdq_set_load_area(sys_heap_used + (intptr_t)sys_heap, 0, 0x100000, 0);
    if (game_state->ok == 0) {
        menu_entry_ids(&o1, &o2, 0);
    } else {
        menu_entry_ids(&o1, &o2, 1);
    }
    menu_entries[0] = o2;
    menu_entries[1] = o1;
    cdq_load_list(menu_entries, 2, (intptr_t)menu_load_done_cb);
    sys_heap_alloc(0x100000);
    menu_alloc_prims_min();
    menu_init_result_state();
}

/* Once the background load is done (from debrief_frame and dmgcost_frame):
   takes the heap back to the entries, links their parts, uploads the TIMs,
   allocates the full packet buffers, resets the page state and starts the
   music. */
void menu_async_done(void) { sys_heap_used = menu_heap_mark; menu_link_parts(); menu_upload_tims(); menu_alloc_prims(); menu_init_state_async(); menu_init_music(); }

/* menu_link_parts for the two buffers menu_entry_ids returns: resolves the
   offset tables of both into sys_parts[0..8] and moves sys_heap_used by the
   part of the first buffer before sys_parts[7]. */
// name?: menu_link_parts_ids (never referenced; menu_link_parts on the entry numbers menu_entry_ids returns, read as addresses)
void menu_link_parts_by_ids(void)
{
    int o1, o2;
    int i;
    intptr_t b;

    menu_entry_ids(&o1, &o2, 0);
    {
        int a[2];

        a[0] = o2;
        a[1] = o1;
        b = a[0];
        for (i = 0; i < 2; i++) {
            sys_parts[i] = (char *)(b + ((int *)b)[2 + i]);
        }
        for (i = 2, b = a[1]; i < 9; i++) {
            sys_parts[i] = (char *)(b + ((int *)b)[i]);
        }
        sys_heap_used += (intptr_t)sys_parts[7] - a[0];
    }
}

/* Points sys_parts[0..8] at the parts of the two loaded entries (the
   aircraft set's two, then the mission's seven) and moves the heap
   sys_heap_used to the mission's part 5 (sys_parts[7]). */
void menu_link_parts(void) {
    int i;
    intptr_t b = menu_entries[0];
    for (i = 0; i < 2; i++) {
        sys_parts[i] = (char *)(b + ((int *)b)[2 + i]);
    }
    b = menu_entries[1];
    for (i = 2; i < 9; i++) {
        sys_parts[i] = (char *)(b + ((int *)b)[i]);
    }
    sys_heap_used += (intptr_t)sys_parts[7] - menu_entries[0];
}

/* Display globals of state 3 (the title, state 2, sets the same in title_init_vars):
   320x480, interlaced (disp_interlace), and the heap
   reset to sys_heap_mark; flt_init_globals sets the same for the flight at
   320x240. */
void menu_init_globals(void) { disp_interlace = 1; disp_w = 0x140; dbg_count_5 = 0; dbg_count_4 = 0; dbg_count_3 = 0; dbg_count_2 = 0; dbg_count_1 = 0; dbg_count_0 = 0; disp_h = 0x1E0; sys_heap_used = sys_heap_mark; }

/* Uploads every TIM of the two packs sys_parts[7] and sys_parts[8] (the
   mission's parts 5 and 6). */
void menu_upload_tims(void) {
    int i, n;
    u32 *p;
    n = *(u32 *)sys_parts[7];
    for (i = 0, p = (u32 *)sys_parts[7] + 1; i < n; i++, p++) {
        sys_load_tim((int *)(*p + (uintptr_t)sys_parts[7]));
    }
    i = 0;
    n = *(u32 *)sys_parts[8];
    for (p = (u32 *)sys_parts[8] + 1; i < n; i++, p++) {
        sys_load_tim((int *)(*p + (uintptr_t)sys_parts[8]));
    }
}

/* Sets the two display environments (both at 0,0 and interlaced when
   disp_interlace is set, as menu_init_globals leaves it), the screen offset, the
   geometry offset and the projection. Both buffers show VRAM 0,0, the
   offset is the display's centre (160,240) and the projection distance
   0x180, so the menus project about the middle of the screen as the flight
   does. sys_vsync_mode stays 0 (sys_reset_state sets it), a new picture
   every frame; flt_init_options sets 2 for the flight. */
void menu_init_gfx(void) {
    SetDefDispEnv(&sys_draw_ctxs[1].disp, 0, 0, disp_w, disp_h);
    if (disp_interlace == 0) {
        SetDefDispEnv(&sys_draw_ctxs[0].disp, disp_h, 0, disp_w, disp_h);
    } else {
        SetDefDispEnv(&sys_draw_ctxs[0].disp, 0, 0, disp_w, disp_h);
        sys_draw_ctxs[1].disp.isinter = 1;
        sys_draw_ctxs[0].disp.isinter = 1;
    }
    opt_apply_screen_offset();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
}

/* Allocates the two 0x6000-byte packet areas (sys_draw_ctxs + 0x14) and, per
   frame buffer, 512 POLY_GT3 and 512 POLY_GT4 packets with their tag lengths
   and codes set. */
void menu_alloc_prims(void)
{
    int i;
    int k;
    int j;
    intptr_t off;
    int c1;
    int c2;
    int c3;
    int c4;
    char *p;
    char **pp;
    char **qq;
    char **rr;

    i = 0;
    p = (char *)sys_draw_ctxs;
    sys_prim_ofs = 0;
    do {
        ((DispBuf *)p)->buf = sys_heap_alloc(0x6000);
        i++;
        p += sizeof(DispBuf);
    } while (i < 2);

    c1 = 9;
    c2 = 0x34;
    qq = prim_gt4_buf;
    k = 0;
    pp = prim_gt3_buf;

    do {
        *pp = sys_heap_alloc(0x5000);
        *qq = sys_heap_alloc(0x6800);

        for (j = 0, off = 0; j < 0x200; j++, off += 0x28) {
            *(char *)(off + (intptr_t)*pp + 3) = c1;
            *(char *)(off + (intptr_t)*pp + 7) = c2;
        }

        j = 0;
        rr = qq;
        c3 = 0xC;
        c4 = 0x3C;
        for (off = 0; j < 0x200; j++, off += 0x34) {
            *(char *)(off + (intptr_t)*rr + 3) = c3;
            *(char *)(off + (intptr_t)*rr + 7) = c4;
        }

        qq++;
        k += 4;
        pp++;
    } while (k < 8);

    prim_gt3_next = prim_gt3_buf[disp_buf];
    prim_gt4_next = prim_gt4_buf[disp_buf];
}

/* Allocates the two 4 KiB buffers and the two sets of packet buffers, and selects the current ones. */
void menu_alloc_prims_min(void) {
    int i;
    char *p;
    sys_prim_ofs = 0;
    for (i = 0, p = (char *)sys_draw_ctxs; i < 2; i++, p += sizeof(DispBuf)) {
        ((DispBuf *)p)->buf = sys_heap_alloc(0x1000);
    }
    for (i = 0; i < 2; i++) {
        prim_gt3_buf[i] = sys_heap_alloc(0x28);
        prim_gt4_buf[i] = sys_heap_alloc(0x34);
        prim_gt3_buf[i][3] = 9;
        prim_gt3_buf[i][7] = 0x34;
        prim_gt4_buf[i][3] = 0xC;
        prim_gt4_buf[i][7] = 0x3C;
    }
    prim_gt3_next = prim_gt3_buf[disp_buf];
    prim_gt4_next = prim_gt4_buf[disp_buf];
}

/* Empty; called by menu_init_sync and menu_init_async after sys_reset_state. */
void menu_init_hook(void) {
}

/* Sets up the positions, sizes and flags of slots 0 to 5 at disp_slots,
   fills the records of slots 3, 2 and 5 and copies each to the scratchpad,
   and clears the colour of the tile packets of slots 4 and 5. */
void menu_init_slots(void)
{
    DispSlot *s;
    FontState *r;
    int i;

    s = disp_slots;
    disp_cur_slot = (char *)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (char *)r;

    s = disp_slots + 1;
    disp_cur_slot = (char *)s;
    s->flags = 3;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (char *)r;
    FONT_VAL(clut) = 0x7A88;

    s = disp_slots + 3;
    disp_cur_slot = (char *)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (char *)r;
    r->src = font_table + 3;
    r->font_no = 3;
    FILLREC(r)
    TOSCR(r)
    FONT_VAL(color) = 0;
    FONT_CUR->clut = 0x7A88;

    s = disp_slots + 2;
    disp_cur_slot = (char *)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (char *)r;
    r->src = font_table + 3;
    r->font_no = 3;
    FILLREC(r)
    TOSCR(r)
    s = disp_slots + 4;
    disp_cur_slot = (char *)s;
    FONT_CUR->clut = 0x7A88;
    FONT_CUR->color = 1;

    r = s->rec;
    scratch_save_buf = (char *)r;
    s->flags = 0xC;
    s->w = 0x50;
    s->h = 0x60;
    s->x = 2;
    s->y = 4;
    s->draw_fn = (intptr_t)dbg_info_toggle_format;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        s->tile[i].r0 = 0;
        s->tile[i].g0 = 0;
        s->tile[i].b0 = 0;
        SetSemiTrans(&s->tile[i], 1);
    }

    s = disp_slots + 5;
    disp_cur_slot = (char *)s;
    s->flags = 0xC;
    s->x = 0xA0;
    s->y = 0x78;
    s->w = 0x48;
    s->h = dbg_menu_count * 12;
    r = s->rec;
    scratch_save_buf = (char *)r;
    r->src = font_table + 1;
    r->font_no = 1;
    FILLREC(r)
    TOSCR(r)
    FONT_CUR->clut = 0x7A88;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        s->tile[i].r0 = 0;
        s->tile[i].g0 = 0;
        s->tile[i].b0 = 0;
    }
}

/* Picks the scene's two CD entries from the slot record save_slot_rec: o2 the
   aircraft set (record[1] + 4), o1 the mission's (record[2] + n + 6, or + 13
   for missions 14-16 when word 1 is 1). */
void menu_entry_ids(int *o1, int *o2, int n) {
    int m = save_slot_rec->stage;
    int t = m + n;
    *o1 = t + 6;
    if (save_slot_rec->alt_route == 1 && (unsigned)(t - 0xE) < 3) {
        *o1 = t + 0xD;
    }
    *o2 = save_slot_rec->ac_set + 4;
}

/* Empty; called only by title_init_once. */
void title_init_once_hook(void) {
}

/* Named for its one caller, the title game menu on leaving for the menus (sets msel_state to 1 and the state's +0x5C, with which menu_init_async asks for the next mission; called before state 3 is entered from the title menus; what +0x5C stands for is not pinned) */
void menu_enter_from_title(void) { GameState *p = game_state; msel_state = 1; p->ok = 1; }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the mission select's, the briefing's and the
   aircraft select's captions. */
void menu_load_captions(void)
{
    msel_load_captions();
    brief_load_captions();
    sup_load_captions();
    acsel_load_captions();
}
#endif

/* Typed int with no return value: retail keeps $v0 live to the end. */
/* PROTO: typed int although it returns no value; retail keeps $v0 live to the end */
/* Japan also loads the menus' captions' glyphs anew. */
int menu_init_data(void) {
    GameState *p;
    int v;
    menu_init_tables(); mmdl_init_tables(); mmdl_init_aircraft_tables(); menu_init_mission();
#ifdef REGION_JAPAN
    caption_glyphs_clear();
#endif
    menu_init_page_prims();
#ifdef REGION_JAPAN
    menu_load_captions();
#endif
    p = game_state;
    v = p->flags;
    if (v & 0x800) p->flags = (v & ~3) | 4;
    FELL_OFF(0);
}

/* Starts the menus on page 3 (msel_frame): resets the page state, sets up
   the shared graphics and tables, notes the heap in menu_screen_heap_mark and clamps a
   mission number above 0x14 to 0. */
void menu_init_state(void) {
    menu_page = 3;
    menu_page_new = 1;
    menu_tick = 0;
    msel_state = 1;
    brief_mode_new = 1;
    menu_page_switching = 0;
    menu_page_step = 0;
    acsel_load_delay = 0;
    menu_init_common();
    menu_init_data();
    menu_snd_reset();
    menu_screen_heap_mark = sys_heap_used;
    if (game_state->stage > 0x14) {
        game_state->stage = 0;
    }
}

/* menu_init_state's resets for the background-load route; also sets up the
   ranking graphics. */
void menu_init_state_async(void) { msel_state = 1; brief_mode_new = 1; menu_page_switching = 0; menu_page_step = 0; acsel_load_delay = 0; menu_init_data(); rank_init_prims(); menu_screen_heap_mark = sys_heap_used; }

/* Picks the first page after a flight: 1 (debrief_frame), or 0
   (dmgcost_frame) when the state's +0x54 is negative or, with +0x5C clear,
   not 0x1000; then resets the page state and sets up the debriefing. */
void menu_init_result_state(void) {
    if (!(game_state->flags & 0x400)) {
        if (game_state->end_hp < 0) {
            menu_page = 0;
        } else if (game_state->ok == 0) {
            if (game_state->end_hp != 0x1000) {
                menu_page = 0;
            }
        } else {
            menu_page = 1;
        }
    } else {
        menu_page = 1;
    }
    menu_init_tables();
    menu_page_new = 1;
    menu_tick = 0;
    brief_mode_new = 1;
    menu_page_switching = 0;
    menu_page_step = 0;
    acsel_load_delay = 0;
    debrief_init_prims();
    menu_snd_reset();
}

/* Copy the three words at sys_parts[2] and fields of the record at save_slot_rec
   into the game state, look up the record's entries with msel_stage_missions and set bit 0
   of each listed byte of save_sys_rec. */
void menu_init_mission(void) {
    int v[3];
    SaveSlot *p;
    int i;

    msel_map_data = (u32 *)sys_parts[2];
    msel_choice_data[0] = sys_parts[3];
    msel_choice_data[1] = sys_parts[4];
    p = save_slot_rec;
    game_state->stage = p->stage;
    game_state->alt_route = p->alt_route;
    msel_branch = p->branch;
    msel_stage_missions(p->stage, v);
    msel_choice_count = v[0];
    msel_choice_missions[0] = v[1];
    msel_choice_missions[1] = v[2];
    for (i = 0; i < msel_choice_count; i++) {
        SaveSys *b = save_sys_rec;

        b->missions[msel_choice_missions[i]] |= 1;
    }
}

/* Writes the checksum of a 0x21C-byte record: the sum of its first 0x218
   bytes into the word that follows them. The first value of n is never
   read. */
void save_slot_set_sum(SaveSlot *data) {
    int n = 0; /* FAKE(dead): the first value of n is never read, as in save_sys_set_sum */
    u8 *p = (u8 *)data;
    int i;

    data->sum = 0;
    i = 0;
    n = 0x218;
    while (i < n) {
        i++;
        data->sum += *p++;
    }
}

/* Whether a 0x21C-byte slot record's checksum holds (see save_slot_set_sum).
   Returns 1 if so. */
int save_slot_check_sum(SaveSlot *p) { int s = 0; unsigned char *q = (unsigned char *)p; int i = 0; int n = 0x218; while (i < n) { i++; s += *q++; } return s == p->sum; }

/* Resets the eight slot records of the game state and the backup slot. */
void save_slot_init_all(void) {
    int i;
    SaveSlot *p = game_state->file.slot;
    for (i = 0; i < 8; i++) {
        save_slot_init(p);
        p++;
    }
    save_slot_init(&game_state->file.slot_bak);
}

/* Resets a 0x21C-byte slot record to a new game and writes its checksum. */
void save_slot_init(SaveSlot *p)
{
    int i;
    int j;
    char *q;
    char *q1;
    char *q2;
    char *r;
    unsigned char c5;

    i = 0xF;
    q = (char *)p + 0xF;

    p->level = 1;
    p->ac_set = 0;
    p->stage = 0;
    p->alt_route = 0;
    p->branch = 0;
    p->money = 0;
    p->points = 0;

    for (; i >= 0; i--) {
        q[0x10] = 0;
        q--;
    }

    i = 2;
    p->ac_owned[1] = 1;
    p->ac_owned[0] = 1;
    for (; i < 0x10; i++)
        p->ac_owned[i] = 0;

    i = 2;
    p->ac_seen[1] = 1;
    p->ac_seen[0] = 1;
    for (; i < 0x10; i++)
        p->ac_seen[i] = 0;

    i = 2;
    p->ac_uses[1] = 0;
    p->ac_uses[0] = 0;
    for (; i < 0x10; i++)
        p->ac_uses[i] = 0xFF;

    q1 = (char *)p + 0x15;
    c5 = 0xFF;
    i = 0x15;
    p->last_ac = 0;
    p->losses = 0;
    p->aces_down = 0;
    p->wingman = 0;
    p->wingman_down[0] = 0;
    p->wingman_down[1] = 0;
    for (; i >= 0; i--) {
        q1[0x5C] = c5;
        q1--;
    }

    i = 0;
    r = (char *)p;
    for (; i < 0x16; i++, r += 0xC) {
        j = 0xB;
        q2 = r + 0xBF;
        p->f72[i] = 0;
        p->f88[i] = 0;
        p->f9E[i] = 0;
        for (; j >= 0; j--) {
            *q2 = 0;
            q2--;
        }
    }

    p->play_time = 0;
    for (i = 0x15; i >= 0; i--)
        p->stage_time[i] = 0;
    p->sum = 0;
    save_slot_set_sum(p);
}

/* Copies the first two settings of game_state (words 8 and 9) to
   save_slot_rec, sets its word 0x6F, passes word 9 to menu_set_ac_types and
   zeroes whichever of the two halfwords at save_sys_rec + 0x1D0, indexed by
   menu_ac_types[0], is negative. */
void save_slot_new_game(void)
{
    short *q;

    save_slot_rec->level = game_state->level;
    save_slot_rec->ac_set = game_state->ac_set;
    save_slot_rec->play_time = 1;
    menu_set_ac_types(game_state->ac_set);

    q = &save_sys_rec->ac_flown[(unsigned char)menu_ac_types[0]];
    if (q[0] < 0)
        q[0] = 0;
    q++;
    if (q[0] < 0)
        q[0] = 0;
}

/* FREE MISSION set-up (title_game_choice 2, which also sets state flag 0x400):
   fills the scratch slot record from the state's words 8-12 (the mission
   chosen in the list) and makes every aircraft available. */
void save_slot_new_free_mission(void)
{
    int i;
    int v;
    int t;
    SaveSlot *p;
    GameState *src;

    save_slot_rec->level = game_state->level;
    save_slot_rec->ac_set = game_state->ac_set;
    save_slot_rec->stage = game_state->stage;

    v = game_state->alt_route;
    p = save_slot_rec;
    p->branch = 1;
    src = game_state;
    p->alt_route = v;
    t = src->mission;

    if (t == 8) {
        save_slot_rec->aces_down = 0;
    } else if (t == 0xE) {
        save_slot_rec->aces_down = 1;
    } else if (t == 0x10) {
        save_slot_rec->aces_down = 2;
    } else if (t == 0x1E) {
        save_slot_rec->aces_down = 3;
    } else if (t == 0x20) {
        save_slot_rec->aces_down = 4;
    }

    menu_set_ac_types(game_state->ac_set);

    for (i = 0; i < 0x10; i++) {
        if (save_sys_rec->ac_flown[((u8 *)menu_ac_types)[i]] >= -1) {
            save_slot_rec->ac_owned[i] = 1;
            save_slot_rec->ac_seen[i] = 1;
        }
    }
}

/* Merges the record at arg with the one at game_state + 0x8B4 (flag bytes
   or-ed, nonzero minima, maxima or sums, halfwords clamped to 0x7FFF),
   copies the result to both and sets the word at game_state + 0x8AC. */
int save_sys_merge(SaveSys *a)
{
    SaveSys *b;
    int i, j, x, y, v, lim;
    short r;

    b = &game_state->sys;

    for (i = 0; i < 0x21; i++) {
        if (a->missions[i] & 3)
            b->missions[i] |= a->missions[i];
        a->missions[i] = b->missions[i];
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x21; j++) {
            x = a->best_time[i][j];
            if (x != 0) {
                y = b->best_time[i][j];
                if (x < y || y == 0)
                    b->best_time[i][j] = x;
            }
        }
        for (j = 0; j < 0x21; j++)
            a->best_time[i][j] = b->best_time[i][j];
    }

    x = b->play_time;
    y = a->play_time;
    if (x < y) {
        if (game_state->sys_merged == 0)
            y = b->play_time + a->play_time;
    } else {
        y = x;
    }
    a->play_time = y;
    b->play_time = y;
    x = b->best_rank;
    y = a->best_rank;
    if (x < y)
        b->best_rank = y;
    else
        a->best_rank = x;

    for (i = 0; i < 0x10; i++) {
        b->bonus_ac[i] |= a->bonus_ac[i];
        a->bonus_ac[i] = b->bonus_ac[i];
    }

    x = b->kills;
    y = a->kills;
    if (x < y) {
        if (game_state->sys_merged == 0)
            y = b->kills + a->kills;
    } else {
        y = x;
    }
    a->kills = y;
    b->kills = y;
    x = b->losses;
    y = a->losses;
    if (x < y) {
        if (game_state->sys_merged == 0)
            y = b->losses + a->losses;
    } else {
        y = x;
    }
    a->losses = y;
    b->losses = y;

    lim = 0x7FFF;
    for (i = 0; i < 0x18; i++) {
        if (game_state->sys_merged == 0 && b->ac_flown[i] > 0 && a->ac_flown[i] > 0) {
            v = b->ac_flown[i] + a->ac_flown[i];
        } else {
            x = b->ac_flown[i];
            v = a->ac_flown[i];
            if (v < x)
                v = x;
        }
        if (lim < v)
            v = 0x7FFF;
        r = v;
        b->ac_flown[i] = a->ac_flown[i] = r;
    }

    b->unlocks |= a->unlocks;
    a->unlocks = b->unlocks;
    if (a->f202 != 0)
        b->f202 = 1;
    a->f202 = b->f202;
    if (a->f203 != 0)
        b->f203 = 1;
    a->f203 = b->f203;

    game_state->sys_merged = 1;
    return 1;
}

/* Writes a save block's checksum: the sum of its first 0x35C bytes into the
   word that follows them (the check is save_sys_check_sum). The first value of n
   is never read. */
void save_sys_set_sum(SaveSys *data) {
    int n = 0; /* FAKE(dead): the first value of n is never read; an insn in front of p's copy keeps the parameter in its register and p in the next (any dead initialiser there does it) */
    u8 *p = (u8 *)data;
    int i;

    data->sum = 0;
    i = 0;
    n = 0x35C;
    while (i < n) {
        i++;
        data->sum += *p++;
    }
}

/* Whether a save block's checksum holds: the sum of its first 0x35C bytes
   against the word that follows them. Returns 1 if so. */
int save_sys_check_sum(SaveSys *data) {
    int sum = 0;
    u8 *p = (u8 *)data;
    int i = 0;
    int n = 0x35C;

    while (i < n) {
        i++;
        sum += *p++;
    }
    return sum == data->sum;
}

/* Resets the 0x360-byte record at +0x1030 of the game state and its backup
   at +0x2470. */
void save_sys_init_both(void) { save_sys_init(&game_state->file.sys); save_sys_init(&game_state->file.sys_bak); }

/* Resets a 0x360-byte record (the one save_sys_rec points to in play: the
   options word at 0x20C, the screen offset at 0x204 (y 0x18 in Europe), the
   aircraft halfwords at 0x1D0 set to -2, the distance unit at 0x214 0 in
   France and Germany), calls keycfg_record_defaults on it and writes its checksum. */
void save_sys_init(SaveSys *a)
{
    int i;
    char *p;
    int j;
    int v;

    i = 0x23;
    p = (char *)a + 0x23;
    a->unlocks = 0;
    a->f202 = 0;
    a->f203 = 0;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);

    for (i = 0; i < 3; i++) {
        for (j = 0x20, p = (char *)a + i * 0x84 + 0xA4; j >= 0; j--) {
            *(int *)p = 0;
            p -= 4;
        }
    }

    i = 0xF;
    p = (char *)a + 0xF;
    a->play_time = 0;
    a->best_rank = 0;
    do {
        *(char *)(p + 0x1B8) = 0; /* FAKE(expr): bonus_ac cleared from its end through a byte pointer into the record; the indexed loop compiles differently */
        i--;
        p--;
    } while (i >= 0);

    v = -2;
    i = 0x17;
    p = (char *)a + 0x2E;
    a->kills = 0;
    a->losses = 0;
    do {
        *(short *)(p + 0x1D0) = v; /* FAKE(expr): ac_flown set from its end through a byte pointer into the record; the indexed loop compiles differently */
        i--;
        p -= 2;
    } while (i >= 0);

#ifdef REGION_PAL
    a->scr_y = 0x18;
#endif
    a->flags = 0xB0C;
    a->se_volume = 0x27FF;
    a->cd_volume = 0x4FFF;

    a->last_slot = 0;
    a->menu_slot = 0;
    a->scr_x = 0;
#ifndef REGION_PAL
    a->scr_y = 0;
#endif
    a->opt_mono = 0;
    a->f211 = 1;
    a->f212 = 1;
    a->opt_per_mission = 1;
    a->opt_units = USA_JPN(USA_FRG(1, 0), 0);
    a->opt_hud_dir = 0;

    keycfg_record_defaults(a);
    a->sum = 0;
    save_sys_set_sum(a);
}

/* Sets up the menu background (menu_bg_init) and the parts menu_text_init and
   win_init set up; Japan also the caption's glyph sprites. */
void menu_init_common(void) {
    menu_bg_init();
    menu_text_init();
    win_init();
#ifdef REGION_JAPAN
    caption_init_sprts();
#endif
}

/* Sets up the graphics of the menu pages' modules (mission select, briefing,
   sup_, wipe, arrows, ranking, hangar floor and others). */
void menu_init_page_prims(void) {
    msel_choice_pic_init();
    msel_init_prims();
    brief_init_prims();
    sup_init_prims();
    menu_wipe_init();
    menu_arrows_init();
    rank_grid_init_prims();
    hgr_init_floor();
    rec_sorties_init_bars();
    rec_sorties_init_icons();
    menu_buttons_init();
}
