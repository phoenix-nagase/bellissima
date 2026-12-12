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
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Commons of this file: demo_init reaches them through $gp, while
   demo_main.c, which only declares them extern (dat00/demo.h), reaches them
   with lui (docs/toolchain.md). */
int demo_input_seq;
int demo_flight_no;

/* Set-up of state 5, the replayed flight ("DEMONSTRATION", or "BONUS
   ATTRACT" after the campaign): loads its files, initialises the flight, and
   builds the floating texts for the 21 missions ("1ST MISSION" .. "FINAL
   MISSION", the title flown at each step and its time) and the three closing
   lines ("CONGRATULATIONS!" ...), then copies fields of the header at
   sys_parts[13] into globals and sets up the display.

   The title's demo flies flt_mission 3 (from sys_parts[8][3]): the player
   starts at (50000, -3500, -115000) units and the city it flies through is
   around x 8000..19000, y -300..-1700, z -13000..1700 (measured on the USA
   disc). */
#define H ((u8 *)sys_parts[13])
/* demo_init's .data, 0x800ACF60-0x800AD53C. */
MisRow demo_text_layout[21] = {
    {
        0x18,
        0x18,
        0x80,
        0,
        0x78,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0xD2,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x12C,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x186,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x1E0,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x23A,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x294,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x2EE,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x348,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x3A2,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x3FC,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x456,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x4B0,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x50A,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x564,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x5BE,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x618,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x672,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
    {
        0x18,
        0x18,
        0x80,
        0,
        0x6CC,
        0x3C,
        0,
        0xA,
        0xC0,
        0,
        0x41,
        0,
        0x14,
        0x100,
        0,
        0x46,
    },
    {
        0xA0,
        0xC8,
        -128,
        0,
        0x726,
        0x3C,
        0,
        0xA,
        -192,
        0,
        0x41,
        0,
        0x14,
        -256,
        0,
        0x46,
    },
    {
        0x18,
        0xC8,
        0,
        -256,
        0x780,
        0x46,
        0,
        0xA,
        0,
        -192,
        0x41,
        0,
        0x14,
        0,
        -128,
        0x3C,
    },
};
char *demo_mission_titles[33] = {
    "GAMBIT",
    "EASY MONEY",
    "CITY ON FIRE",
    "TIN CASTLE",
    "OPERA HOUSE",
    "GREASED LIGHTNING",
    "MIDNIGHT ASSASSIN",
    "BEAR TRACKS",
    "SLEDGEHAMMER",
    "RISING HIGH",
    "CUCKOO'S NEST",
    "SWORDSMITH",
    "TOY BOX",
    "",
    "SEAGULL",
    "ONE NIGHT STAND",
    "POWER PLAY",
    "",
    "EL DORADO",
    "",
    "ELECTRIC DREAMS",
    "ST.ELMO'S FIRE",
    "DARK STAR",
    "DEAD END",
    "VISITING HOURS",
    "JUGGERNAUT",
    "CAVALRY",
    "SENTINEL",
    "FINAL COUNTDOWN",
    "JEWEL BOX",
    "KINGPIN",
    "LAST RESORT",
    "FIGHTER'S HONOR",
};
char demo_ordinals[4][3] = {
    { 0x53, 0x54 },
    { 0x4E, 0x44 },
    { 0x52, 0x44 },
    { 0x54, 0x48 },
};
char *demo_end_strings[3] = {
    "CONGRATULATIONS!",
    "YOU'RE THE ACE PILOT!",
    "THANK YOU FOR PLAYING!",
};

/* demo_init's uninitialised data: commons, which the linker places. */
Item38 *demo_mission_texts;
Item38 *demo_title_texts;
Item38 *demo_time_texts;
Item38 *demo_end_texts;

/* Sets up the replay (game state 5) behind the loading screen: loads the files, sets
   up the display slots, the camera, the objects and the replay data, then
   puts the draw and display environments and ends with SetDispMask(1).
   There is no SetDispMask(0) in it before that: the display has been on
   since sys_load_mode's loadscr_init, so the frames shown before cam_mode and
   the camera are set are whatever VRAM holds (a frame of the red logo over
   the sky and one of grey ground, on the way from the title). */
void demo_init(void)
{
    int depth[8];
    int i, n;

    flt_init_globals();
    sys_load_mode();
    {
        int m = ((u8 *)sys_parts[8])[3];
        flt_mission = m;
        flt_mission_flags = mission_flags_tbl[m];
    }
    demo_init_gfx();
    sys_reset_state();
    flt_init_options();
    demo_reset_vars();
    for (i = 7; i >= 0; i--)
        depth[i] = 3;
    depth[3] = 0x880;
    disp_init_slots(disp_w, disp_h, 8, (intptr_t)depth);
    flt_init_slots();
    disp_slots_setup();
    flt_load_env();
    cam_init();
    demo_link_data();
    sky_init();
    flt_init_fog_cluts();
    demo_init_objects();
    demo_mission_texts = (Item38 *)sys_heap_alloc(0x498);
    demo_title_texts = (Item38 *)sys_heap_alloc(0x498);
    demo_time_texts = (Item38 *)sys_heap_alloc(0x498);
    demo_text_count = 0;
    for (i = 0; i < 21; i++) {
        Item38 *it;
        MisRow *r;
        char *s;
        int k;

        it = &demo_mission_texts[i];
        it->kind = 0x104;
        r = &demo_text_layout[i];
        it->x = r->x << 8;
        it->y = r->y << 8;
        it->f10 = 0;
        it->fC = 0;
        it->vel_x = r->f8;
        it->vel_y = r->fC;
        {
            int t = r->f10;
            it->start_time = t;
            it->end_time = t + r->f14;
        }
        n = i + 1;
        if (n < 10) {
            it->str[0] = i + '1';
            k = 3;
            if (i < 3) {
                it->str[1] = demo_ordinals[i][0];
                it->str[2] = demo_ordinals[i][1];
            } else {
                it->str[1] = 'T';
                it->str[2] = 'H';
            }
        } else if (n == 21) {
            k = 5;
            it->str[0] = 'F';
            it->str[3] = 'A';
            it->str[1] = 'I';
            it->str[2] = 'N';
            it->str[4] = 'L';
        } else {
            k = 4;
            it->str[2] = 'T';
            it->str[3] = 'H';
            it->str[0] = n / 10 + '0';
            it->str[1] = n % 10 + '0';
        }
        it->str[k++] = ' ';
        it->str[k++] = 'M';
        it->str[k++] = 'I';
        it->str[k++] = 'S';
        it->str[k++] = 'S';
        it->str[k++] = 'I';
        it->str[k++] = 'O';
        it->str[k++] = 'N';
        it->str[k] = 0;
        demo_texts[demo_text_count++] = (DemoText *)it;
    }
    for (i = 0; i < 21; i++) {
        Item38 *it, *f;
        MisRow *r;
        char *s;
        int k;

        it = &demo_title_texts[i];
        it->kind = 0x104;
        r = &demo_text_layout[i];
        f = &demo_mission_texts[i];
        it->x = f->x + (r->x2 << 8);
        it->y = f->y + (r->y2 << 8);
        it->f10 = 0;
        it->fC = 0;
        it->vel_x = r->f20;
        it->vel_y = r->f24;
        {
            int t = f->start_time;
            it->start_time = t;
            it->end_time = t + r->f28;
        }
        k = (char)game_state->slot.stage_mission[i]; /* FAKE(expr): retail loads the byte signed */
        if ((unsigned)k > 0x20)
            k = 0;
        s = demo_mission_titles[k];
        for (k = 0; s[k] != 0; k++)
            it->str[k] = s[k];
        it->str[k] = 0;
        demo_texts[demo_text_count++] = (DemoText *)it;
    }
    for (i = 0; i < 21; i++) {
        Item38 *it, *f;
        MisRow *r;
        char *s;
        int k;

        it = &demo_time_texts[i];
        it->kind = 0x104;
        r = &demo_text_layout[i];
        f = &demo_mission_texts[i];
        it->x = f->x + (r->x3 << 8);
        it->y = f->y + (r->y3 << 8);
        it->f10 = 0;
        it->fC = 0;
        it->vel_x = r->f34;
        it->vel_y = r->f38;
        {
            int t = f->start_time;
            it->start_time = t;
            it->end_time = t + r->f3C;
        }
        fmt_mission_time(game_state->slot.stage_time[i], (u8 *)it->str);
        if (it->str[0] == ' ')
            it->x -= 0x800;
        demo_texts[demo_text_count++] = (DemoText *)it;
    }
    {
    Item38 *it;
    char *s;
    int k;

    it = (Item38 *)sys_heap_alloc(0xA8);
    it->kind = 0x107;
    it->x = 0x6000;
    it->y = 0x6400;
    it->vel_x = -0x80;
    it->start_time = 0x852;
    it->f10 = 0;
    it->fC = 0;
    it->vel_y = 0;
    it->end_time = 0x960;
    demo_end_texts = it;
    s = demo_end_strings[0];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    demo_texts[demo_text_count] = (DemoText *)it;
    demo_end_texts[1].kind = 0x107;
    demo_end_texts[1].x = 0x4C00;
    demo_end_texts[1].y = 0x6E00;
    demo_end_texts[1].vel_x = 0x80;
    demo_end_texts[1].start_time = 0x852;
    demo_end_texts[1].f10 = 0;
    demo_end_texts[1].fC = 0;
    demo_end_texts[1].vel_y = 0;
    demo_end_texts[1].end_time = 0x960;
    demo_text_count++;
    it = &demo_end_texts[1];
    s = demo_end_strings[1];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    demo_texts[demo_text_count] = (DemoText *)it;
    demo_end_texts[2].kind = 0x187;
    demo_end_texts[2].x = 0x4800;
    demo_end_texts[2].y = 0x8200;
    demo_end_texts[2].vel_y = 0x80;
    demo_end_texts[2].start_time = 0x852;
    demo_end_texts[2].f10 = 0;
    demo_end_texts[2].fC = 0;
    demo_end_texts[2].vel_x = 0;
    demo_end_texts[2].end_time = 0x960;
    demo_text_count++;
    it = &demo_end_texts[2];
    s = demo_end_strings[2];
    for (k = 0; s[k] != 0; k++)
        it->str[k] = s[k];
    it->str[k] = 0;
    demo_texts[demo_text_count] = (DemoText *)it;
    }
    {
    int f = game_state->flags;
    demo_text_count++;
    if (!(f & 0x2000)) {
        demo_end_texts->kind = 0x187;
        demo_end_texts->y = 0x6E00;
        demo_end_texts->vel_x = 0;
        demo_end_texts->vel_y = -0x80;
        demo_end_texts[1].kind = 0;
    }
    }
    flt_phase = 2;
    plr_stage_time = 0;
    plr_stage = 0;
    flt_phase_time = 0;
    cam_circle_angle = ((Hdr *)H)->f2 * 2;
    {
        int t = *(short *)(H + 6); /* FAKE(expr): Hdr.f6 by offset; as a member the loads around it are scheduled differently */
        replay_fx_per_frame = (t & 0x3F) % 49;
    }
    demo_flight_no = H[7];
    replay_capacity = *(unsigned short *)H; /* FAKE(expr): Hdr.f0 through a cast, here and below; as a member the loads are scheduled differently */
    replay_fx_events = (Rec24 *)(H + 8);
    replay_fx_buf = (char *)(H + 8);
    replay_frames = *(unsigned short *)H;
    if (replay_capacity < replay_frames) {
        replay_frames = replay_capacity;
        dbg_error = 0x50;
    }
    flt_ending = 0;
    demo_input_seq = 0;
    replay_rec_total = 0;
    replay_fx_count = 0;
    flt_phase_before_replay = 0;
    demo_replay_view = 0;
    demo_replay_frame = replay_start = ((Hdr *)H)->start_frame;
    VSyncCallback((void (*)(void))sys_vsync_cb);
    {
        PutDrawEnv(&((DispSlot *)disp_cur_slot)->env[disp_buf]);
    }
    PutDispEnv((DISPENV *)sys_draw_ctx);
    cam_mode = 0;
    cam_target = 0;
    SetDispMask(1);
}
#undef H

/* Display set-up for the replay: both display environments, geometry offset, and the
   primitive pools of both frame buffers with their fixed tag bytes. */
void demo_init_gfx(void)
{
    char *p;
    int i;
    int j;
    char *t0, *t1, *t2, *t3, *t4, *t5;

    SetDefDispEnv(&sys_draw_ctxs[1].disp, 0, 0, disp_w, disp_h);
    SetDefDispEnv(&sys_draw_ctxs[0].disp, 0, disp_h, disp_w, disp_h);
    opt_apply_screen_offset();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
    sys_prim_ofs = 0;
    for (i = 0, p = (char *)sys_draw_ctxs; i < 2; i++) {
        ((DispBuf *)p)->buf = sys_heap_alloc(0x4000);
        p += sizeof(DispBuf);
    }

    for (i = 0; i < 2; i++) {
        prim_f3_buf[i] = sys_heap_alloc(0x140);
        prim_f4_buf[i] = sys_heap_alloc(0x180);
        prim_ft3_buf[i] = sys_heap_alloc(0xA000);
        prim_ft4_buf[i] = sys_heap_alloc(0xA000);
        prim_gt3_buf[i] = sys_heap_alloc(0x4600);
        prim_gt4_buf[i] = sys_heap_alloc(0x5B00);

        for (j = 0; j < 16; j++) {
            prim_f3_buf[i][j * 0x14 + 3] = 4;
            prim_f3_buf[i][j * 0x14 + 7] = 0x20;
        }
        for (j = 0; j < 16; j++) {
            prim_f4_buf[i][j * 0x18 + 3] = 5;
            prim_f4_buf[i][j * 0x18 + 7] = 0x28;
        }
        for (j = 0; j < 0x500; j++) {
            prim_ft3_buf[i][j * 0x20 + 3] = 7;
            prim_ft3_buf[i][j * 0x20 + 7] = 0x24;
        }
        for (j = 0; j < 0x400; j++) {
            prim_ft4_buf[i][j * 0x28 + 3] = 9;
            prim_ft4_buf[i][j * 0x28 + 7] = 0x2C;
        }
        for (j = 0; j < 0x1C0; j++) {
            prim_gt3_buf[i][j * 0x28 + 3] = 9;
            prim_gt3_buf[i][j * 0x28 + 7] = 0x34;
        }
        for (j = 0; j < 0x1C0; j++) {
            prim_gt4_buf[i][j * 0x34 + 3] = 0xC;
            prim_gt4_buf[i][j * 0x34 + 7] = 0x3C;
        }
    }

    t0 = prim_f3_buf[disp_buf];
    t1 = prim_f4_buf[disp_buf];
    t2 = prim_ft3_buf[disp_buf];
    t3 = prim_ft4_buf[disp_buf];
    t4 = prim_gt3_buf[disp_buf];
    t5 = prim_gt4_buf[disp_buf];
    prim_f3_next = t0;
    prim_f4_next = t1;
    prim_ft3_next[0] = (POLY_FT3 *)t2;
    prim_ft4_next = t3;
    prim_gt3_next = t4;
    prim_gt4_next = t5;
}

/* Clears six flight state words (plr_land_flags among them) for the replay. */
void demo_reset_vars(void) { D_800B8258 = 0; plr_debug_ground_y = 0; plr_debug_cell = 0; plr_debug_ground_hits = 0; plr_view_target = 0; plr_land_flags = 0; }

/* Not called: a copy of flt_init_light without its matrix clears. Sets the
   three halfwords at gte_light_matrix and the first of each triple at
   gte_color_matrix, by bit 11 of flt_mission_flags, and passes each on. */
void demo_init_light(void) {
    gte_light_matrix[1] = -0x1000;
    gte_light_matrix[2] = 0x1000;
    gte_light_matrix[0] = 0x1000;
    SetLightMatrix((MATRIX *)gte_light_matrix);
    if (flt_mission_flags & 0x800) {
        gte_color_matrix.m[2][0] = 0xC8;
        gte_color_matrix.m[1][0] = 0xC8;
        gte_color_matrix.m[0][0] = 0xC8;
    } else {
        gte_color_matrix.m[2][0] = 0x44C;
        gte_color_matrix.m[1][0] = 0x44C;
        gte_color_matrix.m[0][0] = 0x44C;
    }
    SetColorMatrix(&gte_color_matrix);
}

/* Replay data linking: allocates the offset tables at map_high_models and map_models and fills them
   with the entries of the data blocks at sys_parts[7] and sys_parts[2] made
   absolute, then allocates map_objs and clears 24 of its 0x48-byte
   records. Shorter form of flt_link_data. */
void demo_link_data(void)
{
    char *s;
    u32 **pp;
    u32 *t;
    u32 *w;
    int i;
    int n;

    map_high_models = (unsigned char **)sys_heap_alloc(16 * sizeof(unsigned char *));
    for (i = 0, s = (char *)sys_parts[7] + 4, pp = (u32 **)&sys_parts[7]; i < 16; i++, s += 4)
        map_high_models[i] = (unsigned char *)(*(u32 *)s + (uintptr_t)pp[0]);

    wpn_missile_model_far = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[7]);
    s += 4;
    wpn_missile_model_near = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[7]);

    map_models = (short **)sys_heap_alloc(0x118 * sizeof(short *));
    t = (u32 *)sys_parts[2];
    s = (char *)t + 4;
    n = (int)t[0] - 1;
    for (i = 0; i < 0x100; i++, s += 4)
        map_models[i] = (short *)(*(u32 *)s + (uintptr_t)sys_parts[2]);
    map_cells = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[2]);
    s += 4;
    for (; i < n; i++, s += 4)
        map_models[i] = (short *)(*(u32 *)s + (uintptr_t)sys_parts[2]);

    map_objs = (MapObj *)sys_heap_alloc(0x6C0);
    for (i = 0x17, w = (u32 *)((char *)map_objs + 0x678); i >= 0; i--) {
        *w = 0;
        w -= 0x12;
    }
}

/* Replay object set-up: allocates and initialises the object pools: the 64 records at fx_debris,
 * the obj_model_lods table built from the sys_parts[3] data, the plr_actor and
 * obj_actors slots indexed by obj_table, and the prim pools at fx_sprites,
 * wpn_bullets and wpn_missiles. */
void demo_init_objects(void)
{
    char *p;
    ModelLods *r;
    int *s1;
    int i;
    int j;
    int m;
    int n;
    int o;
    int *q;

    flt_unused_buf = sys_heap_alloc(0x40);
    plr_actor = (PS *)sys_heap_alloc(sizeof(PS));
    obj_actors = sys_heap_alloc(0x5B8C);
    fx_debris = (FxDebris *)sys_heap_alloc(0x2A00);
    fx_debris_count = 0x40;
    for (i = 0; i < fx_debris_count; i++) {
        fx_debris[i].flags = 0;
        setTagLen(&fx_debris[i].tri[1], 4);
        setTagLen(&fx_debris[i].tri[0], 4);
        setTagLen(&fx_debris[i].dot[1], 2);
        setTagLen(&fx_debris[i].dot[0], 2);
    }
    sky_rain_count = 0;
    sky_star_count = 0;

    n = *(int *)sys_parts[3] / 3;
    s1 = (int *)sys_parts[3] + 1;
    obj_model_lods = (ModelLods *)sys_heap_alloc((n + 2) * sizeof(ModelLods));
    for (i = 0; i < n + 2; i++) {
        obj_model_lods[i].flags = 7;
        obj_model_lods[i].dist2_far = 0x17D78400;
        obj_model_lods[i].dist2_mid = 0x895440;
        obj_model_lods[i].dist2_near = 0xF4240;
    }
    for (i = 0; i < n; i++, s1 += 3) {
        obj_model_lods[i].lod_far = (unsigned char *)(s1[0] + (intptr_t)sys_parts[3]);
        obj_model_lods[i].lod_mid = (unsigned char *)(s1[1] + (intptr_t)sys_parts[3]);
        obj_model_lods[i].lod_near = (unsigned char *)(s1[2] + (intptr_t)sys_parts[3]);
    }
    obj_model_lod_count = i;
    obj_wingman_model_lod = i;
    r = obj_model_lods + obj_model_lod_count;
    obj_model_lod_count++;
    s1 = (int *)sys_parts[1];
    r->lod_far = (unsigned char *)((intptr_t)s1 + ((WingmanFile *)s1)->lod_far);
    r->lod_mid = (unsigned char *)((intptr_t)sys_parts[1] + ((WingmanFile *)s1)->lod_mid);
    r->lod_near = (unsigned char *)((intptr_t)sys_parts[1] + ((WingmanFile *)s1)->lod_near);

    plr_actor->flags = 0;
    for (i = 0x3E; i >= 0; i--)
        ((Actor *)obj_actors)[i].flags = 0;

    i = 0;
    for (j = 0; j < 1; j++) {
        obj_table[i] = (Actor *)&plr_actor[j];
        plr_actor[j].slot = i;
        i++;
    }
    for (j = 0; j < 0x3F; j++) {
        obj_table[i] = &((Actor *)obj_actors)[j];
        ((Actor *)obj_actors)[j].slot = i;
        i++;
    }
    flt_init_mission(0);

    p = (char *)map_objs;
    map_obj_count = 0;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)p & 0x100)
            map_obj_count++;
        p += 0x48;
    }
    flt_init_player(plr_actor);

    fx_sprites = sys_heap_alloc(0x20 * sizeof(FxSprite));
    for (i = 0; i < 32; i++) {
        ((FxSprite *)fx_sprites)[i].flags = 0;
        for (m = 0; m < 2; m++) {
            o = m * 40 + 0x38;
            q = (int *)((char *)fx_sprites + i * sizeof(FxSprite) + o);
            setTagLen((POLY_FT4 *)q, 9);
            *(u_long *)&((POLY_FT4 *)q)->r0 = 0x2C808080;
        }
    }
    plr_shadow = fx_spawn_shadow(&plr_actor->m.pos.vx, 0x32, 0x80);

    wpn_bullets = sys_heap_alloc(64 * sizeof(Bullet));
    for (i = 0; i < 64; i++) {
        ((Bullet *)wpn_bullets)[i].flags = 0;
        for (m = 0; m < 2; m++) {
            o = m * sizeof(LINE_F2) + OFFSET_OF(Bullet, prims);
            q = (int *)(wpn_bullets + i * sizeof(Bullet) + o);
            setTagLen((LINE_F2 *)q, 3);
            *(u_long *)&((LINE_F2 *)q)->r0 = 0x4060F0FF;
        }
    }

    wpn_missiles = (Missile *)sys_heap_alloc(0x10 * sizeof(Missile));
    for (i = 0xF; i >= 0; i--)
        wpn_missiles[i].flags = 0;
}

