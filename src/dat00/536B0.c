#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Commons of this file: demo_init reaches them through $gp, while
   demo_main.c, which only declares them extern (dat00/variables.h), reaches them
   with lui (docs/toolchain.md). */
int D_800B8104;
int D_800B8580;

/* Set-up of state 5, the replayed flight ("DEMONSTRATION", or "BONUS
   ATTRACT" after the campaign): loads its files, initialises the flight, and
   builds the floating texts for the 21 missions ("1ST MISSION" .. "FINAL
   MISSION", the title flown at each step and its time) and the three closing
   lines ("CONGRATULATIONS!" ...), then copies fields of the header at
   D_800BC124[0] into globals and sets up the display. */
#define H ((u8 *)D_800BC124[0])
/* 536B0's .data, 0x800ACF60-0x800AD5E0. */
extern char D_800B71D4[];
extern char D_800B71DC[];
extern char D_800B71E4[];
extern char D_800B71EC[];
extern char D_800B71F0[];
extern char D_800B71F8[];
extern char str_end_congratulations[];
extern char str_end_thank_you_for_playing[];
extern char str_end_you_re_the_ace_pilot[];
extern char str_mis_bear_tracks[];
extern char str_mis_city_on_fire[];
extern char str_mis_cuckoo_s_nest[];
extern char str_mis_dark_star[];
extern char str_mis_dead_end[];
extern char str_mis_easy_money[];
extern char str_mis_el_dorado[];
extern char str_mis_electric_dreams[];
extern char str_mis_fighter_s_honor[];
extern char str_mis_final_countdown[];
extern char str_mis_greased_lightning[];
extern char str_mis_jewel_box[];
extern char str_mis_juggernaut[];
extern char str_mis_last_resort[];
extern char str_mis_midnight_assassin[];
extern char str_mis_one_night_stand[];
extern char str_mis_opera_house[];
extern char str_mis_power_play[];
extern char str_mis_rising_high[];
extern char str_mis_sentinel[];
extern char str_mis_sledgehammer[];
extern char str_mis_st_elmo_s_fire[];
extern char str_mis_swordsmith[];
extern char str_mis_tin_castle[];
extern char str_mis_visiting_hours[];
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
    D_800B71F8,
    str_mis_easy_money,
    str_mis_city_on_fire,
    str_mis_tin_castle,
    str_mis_opera_house,
    str_mis_greased_lightning,
    str_mis_midnight_assassin,
    str_mis_bear_tracks,
    str_mis_sledgehammer,
    str_mis_rising_high,
    str_mis_cuckoo_s_nest,
    str_mis_swordsmith,
    D_800B71F0,
    D_800B71EC,
    D_800B71E4,
    str_mis_one_night_stand,
    str_mis_power_play,
    D_800B71EC,
    str_mis_el_dorado,
    D_800B71EC,
    str_mis_electric_dreams,
    str_mis_st_elmo_s_fire,
    str_mis_dark_star,
    str_mis_dead_end,
    str_mis_visiting_hours,
    str_mis_juggernaut,
    D_800B71DC,
    str_mis_sentinel,
    str_mis_final_countdown,
    str_mis_jewel_box,
    D_800B71D4,
    str_mis_last_resort,
    str_mis_fighter_s_honor,
};
char demo_ordinals[4][3] = {
    { 0x53, 0x54 },
    { 0x4E, 0x44 },
    { 0x52, 0x44 },
    { 0x54, 0x48 },
};
char *demo_end_strings[3] = {
    str_end_congratulations,
    str_end_you_re_the_ace_pilot,
    str_end_thank_you_for_playing,
};
char loadscr_str_title[28] = "ACECOMBAT2\n\n  STFS:SCARFACE";
char loadscr_str_demo[16] = "DEMONSTRATION";
char loadscr_str_bonus[16] = "BONUS ATTRACT";
char loadscr_str_menu[48] = "Memory Allocation... OK\nData Transfer... OK\n...";
char D_800AD5A8[56] = "Data Transfer... OK\nGarbage Collecting...\nRestart.\n...";

/* 536B0's uninitialised data: commons, which the linker places. */
Item38 *demo_mission_texts;

void demo_init(void)
{
    int depth[8];
    int i, n;

    flt_init_globals();
    sys_load_mode();
    {
        int m = ((u8 *)D_800BC110[0])[3];
        D_800B8690 = m;
        D_800B83B4 = mission_flags_tbl[m];
    }
    demo_init_gfx();
    sys_reset_state();
    flt_init_options();
    demo_reset_vars();
    for (i = 7; i >= 0; i--)
        depth[i] = 3;
    depth[3] = 0x880;
    disp_init_slots(disp_w, disp_h, 8, (int)depth);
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
    cam_circle_angle = H[2] * 2;
    {
        int t = *(short *)(H + 6);
        D_800B80F4 = (t & 0x3F) % 49;
    }
    D_800B8580 = H[7];
    replay_capacity = *(unsigned short *)H;
    replay_fx_events = (Rec24 *)(H + 8);
    D_800B8540 = (char *)(H + 8);
    D_800B835C = *(unsigned short *)H;
    if (replay_capacity < D_800B835C) {
        D_800B835C = replay_capacity;
        D_800B81C0 = 0x50;
    }
    D_800B839C = 0;
    D_800B8104 = 0;
    replay_rec_total = 0;
    D_800B85AC = 0;
    flt_phase_before_replay = 0;
    demo_replay_view = 0;
    demo_replay_frame = replay_start = ((Hdr *)H)->start_frame;
    VSyncCallback((int)sys_vsync_cb);
    {
        int off = disp_buf * 0x5C + 0x40;
        PutDrawEnv(D_800B8008 + off);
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
    char **p0;
    char **p1;
    char **p2;
    char **p3;
    char **p4;
    char **p5;
    char *p;
    int i;
    int j;
    char **q;
    char *t0, *t1, *t2, *t3, *t4, *t5;
    int n;

    SetDefDispEnv((DISPENV *)(D_800BC250 + 0x18), 0, 0, disp_w, disp_h);
    SetDefDispEnv((DISPENV *)D_800BC250, 0, disp_h, disp_w, disp_h);
    opt_apply_screen_offset();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
    D_800B85A8 = 0;
    for (i = 0, p = D_800BC250; i < 2; i++) {
        *(void **)(p + 0x14) = sys_heap_alloc(0x4000);
        p += 0x18;
    }

    p5 = prim_gt4_buf;
    n = 0;
    p4 = prim_gt3_buf;
    p3 = prim_ft4_buf;
    p2 = prim_ft3_buf;
    p1 = prim_f4_buf;
    p0 = prim_f3_buf;

top:
    {
        p0[0] = sys_heap_alloc(0x140);
        p1[0] = sys_heap_alloc(0x180);
        p2[0] = sys_heap_alloc(0xA000);
        p3[0] = sys_heap_alloc(0xA000);
        p4[0] = sys_heap_alloc(0x4600);
        p5[0] = sys_heap_alloc(0x5B00);

        for (j = 0; j < 16; j++) {
            p0[0][j * 0x14 + 3] = 4;
            p0[0][j * 0x14 + 7] = 0x20;
        }
        j = 0;
        q = p1;
        for (; j < 16; j++) {
            q[0][j * 0x18 + 3] = 5;
            q[0][j * 0x18 + 7] = 0x28;
        }
        j = 0;
        q = p2;
        for (; j < 0x500; j++) {
            q[0][j * 0x20 + 3] = 7;
            q[0][j * 0x20 + 7] = 0x24;
        }
        j = 0;
        q = p3;
        for (; j < 0x400; j++) {
            q[0][j * 0x28 + 3] = 9;
            q[0][j * 0x28 + 7] = 0x2C;
        }
        j = 0;
        q = p4;
        for (; j < 0x1C0; j++) {
            q[0][j * 0x28 + 3] = 9;
            q[0][j * 0x28 + 7] = 0x34;
        }
        j = 0;
        q = p5;
        for (; j < 0x1C0; j++) {
            q[0][j * 0x34 + 3] = 0xC;
            q[0][j * 0x34 + 7] = 0x3C;
        }

        p5++;
        n += 4;
        p4++;
        p3++;
        p2++;
        p1++;
        p0++;
    }
    if (n < 8) goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; goto-closed outer loop as its sibling disp_init, not tried) */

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
void demo_reset_vars(void) { D_800B8258 = 0; plr_debug_ground_y = 0; plr_debug_cell = 0; D_800B82E8 = 0; D_800B8688 = 0; plr_land_flags = 0; }

/* Not called: a copy of flt_init_light without its matrix clears. Sets the
   three halfwords at gte_light_matrix and the first of each triple at
   gte_color_matrix, by bit 11 of D_800B83B4, and passes each on. */
void demo_init_light(void) {
    gte_light_matrix[1] = -0x1000;
    gte_light_matrix[2] = 0x1000;
    gte_light_matrix[0] = 0x1000;
    SetLightMatrix(gte_light_matrix);
    if (D_800B83B4 & 0x800) {
        gte_color_matrix[6] = 0xC8;
        gte_color_matrix[3] = 0xC8;
        gte_color_matrix[0] = 0xC8;
    } else {
        gte_color_matrix[6] = 0x44C;
        gte_color_matrix[3] = 0x44C;
        gte_color_matrix[0] = 0x44C;
    }
    SetColorMatrix(gte_color_matrix);
}

/* Replay data linking: allocates the offset tables at map_high_models and map_models and fills them
   with the entries of the data blocks at D_800BC10C and D_800BC0F8 made
   absolute, then allocates map_objs and clears 24 of its 0x48-byte
   records. Shorter form of flt_link_data. */
void demo_link_data(void)
{
    char *s;
    u32 **pp;
    u32 *q;
    u32 *t;
    u32 *r;
    u32 *w;
    int i;
    int n;

    q = (u32 *)sys_heap_alloc(0x40);
    map_high_models = (unsigned char **)q;
    for (i = 0, s = (char *)D_800BC10C[0] + 4, pp = D_800BC10C; i < 16; i++, s += 4)
        q[i] = *(u32 *)s + (u32)pp[0];

    D_800B86A8 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);
    s += 4;
    D_800B86B4 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);

    r = (u32 *)sys_heap_alloc(0x460);
    map_models = (short **)r;
    t = D_800BC0F8[0];
    s = (char *)t + 4;
    n = (int)t[0] - 1;
    for (i = 0; i < 0x100; i++, s += 4)
        r[i] = *(u32 *)s + (u32)D_800BC10C[-5];
    map_cells = (unsigned char *)(*(u32 *)s + (u32)D_800BC0F8[0]);
    s += 4;
    for (; i < n; i++, s += 4)
        ((u32 *)map_models)[i] = *(u32 *)s + (u32)D_800BC0F8[0];

    map_objs = sys_heap_alloc(0x6C0);
    for (i = 0x17, w = (u32 *)(map_objs + 0x678); i >= 0; i--) {
        *w = 0;
        w -= 0x12;
    }
}

/* Replay object set-up: allocates and initialises the object pools: the 64 records at fx_debris,
 * the D_800B808C table built from the D_800BC0FC data, the plr_actor and
 * D_800B82D8 slots indexed by D_800BC790, and the prim pools at fx_sprites,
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

    D_800B8270 = sys_heap_alloc(0x40);
    plr_actor = (PS *)sys_heap_alloc(0x3F8);
    D_800B82D8 = sys_heap_alloc(0x5B8C);
    fx_debris = (u32)sys_heap_alloc(0x2A00);
    fx_debris_count = 0x40;
    for (i = 0; i < fx_debris_count; i++) {
        ((FxDebris *)fx_debris)[i].flags = 0;
        ((FxDebris *)fx_debris)[i].poly1_tag = 0x04000000;
        ((FxDebris *)fx_debris)[i].poly0_tag = 0x04000000;
        ((FxDebris *)fx_debris)[i].dot1_tag = 0x02000000;
        ((FxDebris *)fx_debris)[i].dot0_tag = 0x02000000;
    }
    sky_rain_count = 0;
    D_800B8730 = 0;

    n = *D_800BC0FC[0] / 3;
    s1 = D_800BC0FC[0] + 1;
    D_800B808C = sys_heap_alloc((n + 2) * 0x1C);
    for (i = 0; i < n + 2; i++) {
        ((ModelLods *)D_800B808C)[i].w[0] = 7;
        ((ModelLods *)D_800B808C)[i].w[4] = 0x17D78400;
        ((ModelLods *)D_800B808C)[i].w[5] = 0x895440;
        ((ModelLods *)D_800B808C)[i].w[6] = 0xF4240;
    }
    for (i = 0; i < n; i++, s1 += 3) {
        ((ModelLods *)D_800B808C)[i].w[1] = s1[0] + (int)D_800BC0FC[0];
        ((ModelLods *)D_800B808C)[i].w[2] = s1[1] + (int)D_800BC0FC[0];
        ((ModelLods *)D_800B808C)[i].w[3] = s1[2] + (int)D_800BC0FC[0];
    }
    D_800B86F8 = i;
    D_800B8264 = i;
    r = (ModelLods *)D_800B808C + D_800B86F8;
    D_800B86F8++;
    s1 = (int *)D_800BC0F4[0];
    r->w[1] = (int)s1 + s1[2];
    r->w[2] = (int)D_800BC0F4[0] + s1[3];
    r->w[3] = (int)D_800BC0F4[0] + s1[4];

    plr_actor->flags = 0;
    for (i = 0x3E; i >= 0; i--)
        ((Actor *)D_800B82D8)[i].flags = 0;

    i = 0;
    for (j = 0; j < 1; j++) {
        D_800BC790[i] = (int *)&plr_actor[j];
        plr_actor[j].slot = i;
        i++;
    }
    for (j = 0; j < 0x3F; j++) {
        D_800BC790[i] = (int *)&((Actor *)D_800B82D8)[j];
        ((Actor *)D_800B82D8)[j].slot = i;
        i++;
    }
    /* PROTO: called with an argument it does not take */
    ((void (*)(int))flt_init_mission)(0);

    p = map_objs;
    map_obj_count = 0;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)p & 0x100)
            map_obj_count++;
        p += 0x48;
    }
    flt_init_player(plr_actor);

    fx_sprites = sys_heap_alloc(0x1980);
    for (i = 0; i < 32; i++) {
        *(int *)(fx_sprites + i * 0xCC) = 0;
        for (m = 0; m < 2; m++) {
            o = m * 40 + 0x38;
            q = (int *)(fx_sprites + i * 0xCC + o);
            q[0] = 0x09000000;
            q[1] = 0x2C808080;
        }
    }
    plr_shadow = (int *)fx_spawn_shadow(&plr_actor->m.pos.vx, 0x32, 0x80);

    wpn_bullets = sys_heap_alloc(0x1800);
    for (i = 0; i < 64; i++) {
        *(int *)(wpn_bullets + i * 0x60) = 0;
        for (m = 0; m < 2; m++) {
            o = m * 16 + 0x40;
            q = (int *)(wpn_bullets + i * 0x60 + o);
            q[0] = 0x03000000;
            q[1] = 0x4060F0FF;
        }
    }

    wpn_missiles = sys_heap_alloc(0x600);
    for (i = 0xF; i >= 0; i--)
        ((Missile *)wpn_missiles)[i].w48 = 0;
}

/* Loads the files of the state in sys_mode behind the loading screen, then
   clears the display. */
void sys_load_mode(void) {
    loadscr_init();
    switch (sys_mode) {
    case 2:
        sys_load_title();
        break;
    case 3:
        sys_load_menu();
        break;
    case 4:
        sys_load_flight();
        break;
    case 5:
        sys_load_demo();
        break;
    case 1:
    default:
        sys_load_boot();
        break;
    }
    disp_clear();
}

/* Files for state 1 and any other: pack 2, the sound set-up and two TIM
   packs. */
void sys_load_boot(void) {
    int v[2];
    v[0] = 2;
    sys_load_pack(v, 1, 3, 0);
    snd_init();
    sys_load_tim_pack(D_800BC0F4[0]);
    sys_load_tim_pack(D_800BC0F8[0]);
}

/* Files for the title (state 2): pack 3 and its TIMs. */
void sys_load_title(void) { int v[2]; v[0] = 3; sys_load_pack(v, 1, 1, 0); sys_load_tim_pack(D_800BC0F4[0]); }

/* Files for the mission menu (state 3): the two packs menu_entry_ids picks
   and their TIMs. */
void sys_load_menu(void) {
    int a[2];
    int o1;
    int o2;
    menu_entry_ids(&o1, &o2, 0, 0);
    a[0] = o2;
    a[1] = o1;
    sys_load_pack(a, 2, 2, 0);
    sys_load_tim_pack(D_800BC10C[0]);
    sys_load_tim_pack(D_800BC110[0]);
}

/* Files for the flight (state 4): one file picked by the work block's field 0x34, one by 0x3C and one by 0x30; sys_heap_used is moved back by the part of each of the first two buffers left unused. */
void sys_load_flight(void) {
    int v[2];
    int *p;
    int x;

    v[0] = game_state->aircraft + 0x1E;
    sys_load_pack(v, 1, -1, 0);
    p = (int *)D_800BC0F0[0];
    sys_load_tim((int *)(p[0] + (int)p));
    sys_heap_alloc(0x10000);
    {
        int t = p[0];
        p = (int *)0x10000;
        sys_heap_used -= (int)p - t;
    }
    x = game_state->wingman_ac;
    if (x < 0)
        v[0] = 0x36;
    else
        v[0] = x + 0x36;
    sys_load_pack(v, 1, -1, 1);
    p = (int *)D_800BC0F4[0];
    sys_load_tim((int *)(p[5] + (int)p));
    sys_heap_alloc(0x8000);
    {
        int t = p[5];
        p = (int *)0x8000;
        sys_heap_used -= (int)p - t;
    }
    switch (game_state->mission) {
    case 1:
        v[0] = game_state->level + 0x51;
        break;
    case 2:
        v[0] = game_state->level + 0x54;
        break;
    case 3:
        v[0] = game_state->level + 0x57;
        break;
    case 4:
        v[0] = game_state->level + 0x5A;
        break;
    case 5:
        v[0] = game_state->level + 0x5D;
        break;
    case 6:
        v[0] = game_state->level + 0x60;
        break;
    case 7:
        v[0] = game_state->level + 0x63;
        break;
    case 8:
        v[0] = game_state->level + 0x66;
        break;
    case 9:
        v[0] = game_state->level + 0x69;
        break;
    case 10:
        v[0] = game_state->level + 0x6C;
        break;
    case 11:
        v[0] = game_state->level + 0x6F;
        break;
    case 12:
        v[0] = game_state->level + 0x72;
        break;
    case 14:
        v[0] = game_state->level + 0x75;
        break;
    case 15:
        v[0] = game_state->level + 0x78;
        break;
    case 16:
        v[0] = game_state->level + 0x7B;
        break;
    case 18:
        v[0] = game_state->level + 0x7E;
        break;
    case 20:
        v[0] = game_state->level + 0x81;
        break;
    case 21:
        v[0] = game_state->level + 0x84;
        break;
    case 22:
        v[0] = game_state->level + 0x87;
        break;
    case 23:
        v[0] = game_state->level + 0x8A;
        break;
    case 24:
        v[0] = game_state->level + 0x8D;
        break;
    case 25:
        v[0] = game_state->level + 0x90;
        break;
    case 26:
        v[0] = game_state->level + 0x93;
        break;
    case 27:
        v[0] = game_state->level + 0x96;
        break;
    case 28:
        v[0] = game_state->level + 0x99;
        break;
    case 29:
        v[0] = game_state->level + 0x9C;
        break;
    case 30:
        v[0] = game_state->level + 0x9F;
        break;
    case 31:
        v[0] = game_state->level + 0xA2;
        break;
    case 32:
        v[0] = game_state->level + 0xA5;
        break;
    case 0:
    default:
        v[0] = game_state->level + 0x4E;
        break;
    }
    sys_load_pack(v, 1, 3, 2);
    sys_load_tim_pack(D_800BC118[0]);
    sys_load_tim_pack(D_800BC11C[0]);
    snd_upload_extra(D_800BC120[0], 0x128E0);
}

/* Files for the replay (state 5): one picked by the bonus flag 0x1000 or the
   attract counter at 0x8A8, one by field 0x34 of the work block (or one of
   five at random), and pack 0x43. */
void sys_load_demo(void)
{
    int code;
    int id;
    int flags;
    int size;
    int st;
    int off;
    GameState *p;
    char *ptr;

    p = game_state;
    flags = p->flags;
    if (flags & 0x1000) {
        st = p->level;
        if (st == 2) {
            if (flags & 0x2000)
                code = 0xB0;
            else
                code = 0xB2;
        } else if (st == 1) {
            code = 0xB1;
        }
    } else {
        switch (p->demo_count) {
        case 3:
            code = 0xAF;
            break;
        case 5:
            code = 0xAA;
            break;
        case 7:
            code = 0xAE;
            break;
        case 9:
            code = 0xAC;
            break;
        case 11:
            code = 0xAB;
            break;
        case 13:
            code = 0xAD;
            break;
        case 15:
            code = 0xA8;
            break;
        default:
        case 1:
            code = 0xA9;
            break;
        }
    }
    id = code;
    sys_load_pack(&code, 1, 2, 2);

    D_800BC124[0] = D_800BC114[0];
    sys_load_tim_pack(D_800BC118[0]);
    sys_load_tim_pack(D_800BC11C[0]);

    p = game_state;
    if (p->flags & 0x1000) {
        code = p->aircraft + 0x1E;
    } else if (id == 0xA8) {
        code = 0x2B;
    } else {
        switch (rand() % 5) {
        case 1:
            code = 0x1F;
            break;
        case 2:
            code = 0x26;
            break;
        case 3:
            code = 0x22;
            break;
        case 4:
            code = 0x2B;
            break;
        default:
        case 0:
            code = 0x1E;
            break;
        }
    }
    sys_load_pack(&code, 1, -1, 0);

    ptr = D_800BC0F0[0];
    size = 0x10000;
    sys_load_tim((int *)(*(int *)ptr + (int)ptr));
    sys_heap_alloc(0x10000);
    off = *(int *)ptr;
    code = 0x43;
    sys_heap_used = sys_heap_used - (size - off);
    sys_load_pack(&code, 1, -1, 1);

    ptr = (char *)D_800BC0F4[0];
    size = 0x8000;
    sys_load_tim((int *)(*(int *)(ptr + 0x14) + (int)ptr));
    sys_heap_alloc(0x8000);
    sys_heap_used = sys_heap_used - (size - *(int *)(ptr + 0x14));
}

/* Loads a pack with sys_heap_alloc and loadscr_load, then records in
   D_800BC0F0 from slot d either the pack itself (c < 0) or every entry of
   each of the b sections it lists; with c > 0 the size up to the entry c
   from the end is taken from sys_heap_used. Declared int, but returns no
   value. */
/* PROTO: declared int although it returns no value */
int sys_load_pack(void *a, int b, int c, int d)
{
    int i, j;
    char *s1;
    char *elem;
    int *offsets;
    int count;

    s1 = sys_heap_alloc(0);
    loadscr_load(a, b, s1);

    if (c < 0) {
        D_800BC0F0[d] = s1;
        return;
    }

    for (i = 0; i < b; i++) {
        elem = ((char **)a)[i];
        count = *(int *)(elem + 4);
        offsets = (int *)(elem + 8);
        for (j = 0; j < count; j++)
            D_800BC0F0[d++] = (char *)(*offsets++ + (int)elem);
    }

    if (c != 0) {
        sys_heap_used = sys_heap_used + ((int)D_800BC0F0[d - c] - (int)((char **)a)[0]);
    }
}

/* Load every TIM in a pack: a count, then that many offsets from the start of
   the pack. */
void sys_load_tim_pack(u32 *pack) {
    int count;
    int i;
    u32 *offset;

    offset = pack + 1;
    count = *pack;
    for (i = 0; i < count; i++, offset++) {
        sys_load_tim((int *)(*offset + (u32)pack));
    }
}

/* Load completion callback of loadscr_load. */
void sys_load_done_cb(void) { sys_load_done = 1; }

/* Sets up one loading-screen draw buffer: 16 sprites, two translucent
   full-screen tiles and two draw modes. */
void loadscr_init_prims(void *a)
{
    u8 *arg0 = a;
    int clut;
    SPRT *sp;
    int i;
    int c0;
    int c1;
    int c2;
    int c3;
    volatile u8 *q;
    TILE *tp;
    int j;
    int d1;
    int d2;
    int d3;
    volatile u8 *p;

    clut = 0x780C;
    sp = (SPRT *)(arg0 + 0x70);
    i = 0;
    c0 = 0xD8;
    c1 = 0x6F;
    c2 = 4;
    c3 = 0x80;
    q = (volatile u8 *)(arg0 + 0x76); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */

    arg0[0x18] = 1;
    arg0[0x1A] = 0x10;
    arg0[0x19] = 0;
    arg0[0x1B] = 0;
    *(s16 *)(arg0 + 0xC) = 0;
    *(s16 *)(arg0 + 0x10) = 0;
    *(s16 *)(arg0 + 0xE) = 0;
    *(s16 *)(arg0 + 0x12) = 0;
    *(s16 *)(arg0 + 0x14) = 0x15;

    do {
        SetSprt(sp);
        SetSemiTrans(sp, 0);
        i++;
        q[6] = c0;
        q[7] = c1;
        *(volatile s16 *)(q + 0xA) = c2; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        *(volatile s16 *)(q + 0xC) = c2;
        *(volatile s16 *)(q + 0x8) = clut;
        q[-2] = c3;
        q[-1] = c3;
        q[0] = c3;
        q += 0x14;
        sp++;
    } while (i < 16);

    tp = (TILE *)(arg0 + 0x208);
    j = 0;
    d1 = 0x140;
    d2 = 0xF0;
    d3 = 8;
    p = (volatile u8 *)(arg0 + 0x20E); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */

    do {
        SetTile(tp);
        *(volatile s16 *)(p + 2) = 0; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        *(volatile s16 *)(p + 4) = 0;
        *(volatile s16 *)(p + 6) = d1;
        *(volatile s16 *)(p + 8) = d2;
        p[-2] = d3;
        p[-1] = d3;
        *(u8 *)p = d3;
        SetSemiTrans(tp, 1);
        j++;
        p += 0x10;
        tp++;
    } while (j < 2);

    SetDrawMode((DR_MODE *)(arg0 + 0x1B0), 0, 0, 0x55, 0);
    SetDrawMode((DR_MODE *)(arg0 + 0x1BC), 0, 0, 0x15, 0);
}

/* Moves the 16 loading-screen sprites to random positions. */
void loadscr_scatter(short *p) {
    int i;
    for (i = 0; i < 16; i++, p += 4) {
        p[0] = (rand() % 80) * 4;
        p[1] = (rand() % 60) * 4;
    }
}

/* Loading screen set-up: draw and display environments of both buffers,
   the screen offset from the save block, both buffers' primitives and the
   sprite positions. */
void loadscr_init(void)
{
    int h = 0xF0;
    unsigned char *p = loadscr_bufs;

    disp_clear();
    SetDispMask(0);
    ResetGraph(1);

    SetDefDrawEnv((DRAWENV *)p, 0, 0, 0x140, h);
    SetDefDrawEnv((DRAWENV *)(p + 0x228), 0, 0xF0, 0x140, h);
    SetDefDispEnv((DISPENV *)(p + 0x5C), 0, 0xF0, 0x140, h);
    SetDefDispEnv((DISPENV *)(p + 0x284), 0, 0, 0x140, h);

    if (sys_mode != 1) {
        GameState *q = game_state;
        unsigned int t;

        t = (unsigned short)q->sys.scr_x;
        if (((t + 0xC) & 0xFFFF) < 0x2D) {
            D_800BC964[0] = t;
            D_800BCB8C[0] = q->sys.scr_x;
        }
        t = (unsigned short)q->sys.scr_y;
        if (t < 0x21) {
            D_800BC966[0] = t;
            D_800BCB8E[0] = q->sys.scr_y;
        }
    }

    loadscr_init_prims(loadscr_bufs);
    loadscr_init_prims(loadscr_bufs + 0x228);
    loadscr_scatter((short *)loadscr_pos);
    menu_text_init_static();
    SetDispMask(1);
    loadscr_tick = 0;
}

/* Loading screen: starts the load of a2 with sys_load_done_cb as its completion
   callback, then until sys_load_done is set draws the 16 sprites at the
   positions of loadscr_pos and a caption chosen by sys_mode (modes 4 and 5
   draw it a character at a time, each sliding in from alternate sides). */
void loadscr_load(void *a0, int a1, char *a2)
{
    char name[64];
    char text[8];
    int count;
    int mode;
    int n;
    unsigned char *q;
    unsigned short u0, u1;
    char *str;
    int px;
    int py;
    unsigned char *bf;
    unsigned char *sp;
    unsigned char *ot;
    short *pos;
    int i;

    int cx;
    int cy;
    unsigned char *p;

    count = 0;
    n = 16;
    sys_load_done = 0;
    if (sys_mode == 5)
        cdq_set_load_area((int)a2, 0, 0x120000, 0);
    else
        cdq_set_load_area((int)a2, 0, 0x100000, 0);
    cdq_load_list((int *)a0, a1, (int)sys_load_done_cb);

    while (sys_load_done == 0) {
        mode = sys_mode;
        if (mode == 3) {
            if (game_state->ok == 0)
                str = D_800AD5A8;
            else
                str = loadscr_str_menu;
            px = 0x20;
            py = 0x20;
        } else if (mode == 4) {
            __builtin_memcpy(name, loadscr_str_flight_prefix, 13);
            px = 0x30;
            strcat(name, ((char **)D_800B8288)[game_state->mission]);
            str = name;
            py = 0x70;
        } else if (mode == 2) {
            if (game_state->ending == 1) {
                str = D_800B7200;
            } else {
                str = loadscr_str_title;
                px = 0x64;
                py = 0x60;
            }
        } else if (mode == 5) {
            if (game_state->flags & 0x1000)
                str = loadscr_str_bonus;
            else
                str = loadscr_str_demo;
            px = 0x6C;
            py = 0x60;
        } else {
            str = D_800B7200;
        }

        q = loadscr_bufs;
        if (loadscr_cur == q)
            q += 0x228;
        loadscr_cur = q;
        ClearOTag((u32 *)(q + 0x1C8), 0x10);

        pos = (short *)loadscr_pos;
        i = 0;
        bf = loadscr_cur;
        sp = bf + 0x70;
        addPrim(bf + 0x1C8, bf + 0x208);
        addPrim(bf + 0x1C8, bf + 0x1B0);
        loadscr_scatter(pos);
        ot = bf + 0x1C8;
        for (; i < n; i++, pos += 4) {
            u0 = pos[0];
            u1 = pos[1];
            ((SPRT *)sp)->x0 = u0;
            ((SPRT *)sp)->y0 = u1;
            addPrim(ot, sp);
            sp += 0x14;
        }
        addPrim(ot, loadscr_cur + 0x1BC);
        menu_text_begin_clut();

        mode = sys_mode;
        menu_font = 6;
        if (mode == 2 || mode == 3) {
            menu_font_prop = 0;
            if (loadscr_tick == 2) {
                menu_print((int)str, px, py);
                loadscr_tick = 1;
            } else {
                loadscr_tick = menu_print_typed((int)str, px, py, count / 2);
            }
        } else if (mode == 4 || mode == 5) {
            for (i = 0, p = (unsigned char *)str; i < 0x40; i++, p++) {
                menu_font_prop = 0;
                text[1] = 0;
                if (*p == 0)
                    break;
                if (*p == '\n')
                    *p = ' ';
                text[0] = *p;
                if (*p >= loadscr_tick) {
                    if (i & 1)
                        cx = px - (*p - loadscr_tick);
                    else
                        cx = px + (*p - loadscr_tick);
                    if ((unsigned)cx > 0x140)
                        continue;
                    cy = py;
                } else {
                    cx = px;
                    cy = py;
                }
                if (text[0] == '-') {
                    text[0] = 0;
                    px -= 8;
                }
                px += menu_print((int)text, cx, cy);
            }
        }
        menu_text_flush_ot((int)ot);
        if (loadscr_tick < 0xBA)
            loadscr_tick++;
        DrawSync(0);
        VSync(0);
        PutDispEnv((DISPENV *)(loadscr_cur + 0x5C));
        PutDrawEnv((int)loadscr_cur);
        DrawOTag((u32 *)(loadscr_cur + 0x1C8));
        loadscr_cur[0x18] = 0;
        count++;
    }
    DrawSync(0);
    VSync(0);
}

