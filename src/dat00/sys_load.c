#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern unsigned char loadscr_bufs[];
/* The screen x and y of the two display environments in loadscr_bufs. */
extern unsigned short loadscr_disp0_screen_x[];
extern unsigned short loadscr_disp0_screen_y[];
extern unsigned short loadscr_disp1_screen_x[];
extern unsigned short loadscr_disp1_screen_y[];
extern unsigned char loadscr_pos[];

/* sys_load's .data, 0x800AD53C-0x800AD5E0. */
char loadscr_str_title[28] = "ACECOMBAT2\n\n  STFS:SCARFACE";
char loadscr_str_demo[16] = "DEMONSTRATION";
char loadscr_str_bonus[16] = "BONUS ATTRACT";
char loadscr_str_menu[48] = "Memory Allocation... OK\nData Transfer... OK\n...";
char loadscr_str_menu_restart[56] = "Data Transfer... OK\nGarbage Collecting...\nRestart.\n...";

/* sys_load's uninitialised data: commons, which the linker places. */
int sys_load_done;
unsigned char *loadscr_cur;
unsigned char loadscr_tick;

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
    sys_load_tim_pack((u32 *)sys_parts[1]);
    sys_load_tim_pack((u32 *)sys_parts[2]);
}

/* Files for the title (state 2): pack 3 and its TIMs. */
void sys_load_title(void) { int v[2]; v[0] = 3; sys_load_pack(v, 1, 1, 0); sys_load_tim_pack((u32 *)sys_parts[1]); }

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
    sys_load_tim_pack((u32 *)sys_parts[7]);
    sys_load_tim_pack((u32 *)sys_parts[8]);
}

/* Files for the flight (state 4): one file picked by the work block's field 0x34, one by 0x3C and one by 0x30; sys_heap_used is moved back by the part of each of the first two buffers left unused. */
void sys_load_flight(void) {
    int v[2];
    int *p;
    int x;

    v[0] = game_state->aircraft + 0x1E;
    sys_load_pack(v, 1, -1, 0);
    p = (int *)sys_parts[0];
    sys_load_tim((int *)(p[0] + (intptr_t)p));
    sys_heap_alloc(0x10000);
    {
        int t = p[0];
        p = (int *)0x10000;
        sys_heap_used -= (intptr_t)p - t;
    }
    x = game_state->wingman_ac;
    if (x < 0)
        v[0] = 0x36;
    else
        v[0] = x + 0x36;
    sys_load_pack(v, 1, -1, 1);
    p = (int *)sys_parts[1];
    sys_load_tim((int *)(p[5] + (intptr_t)p));
    sys_heap_alloc(0x8000);
    {
        int t = p[5];
        p = (int *)0x8000;
        sys_heap_used -= (intptr_t)p - t;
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
    sys_load_tim_pack((u32 *)sys_parts[10]);
    sys_load_tim_pack((u32 *)sys_parts[11]);
    snd_upload_extra((intptr_t)sys_parts[12], 0x128E0);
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

    sys_parts[13] = sys_parts[9];
    sys_load_tim_pack((u32 *)sys_parts[10]);
    sys_load_tim_pack((u32 *)sys_parts[11]);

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

    ptr = sys_parts[0];
    size = 0x10000;
    sys_load_tim((int *)(*(int *)ptr + (intptr_t)ptr));
    sys_heap_alloc(0x10000);
    off = *(int *)ptr;
    code = 0x43;
    sys_heap_used = sys_heap_used - (size - off);
    sys_load_pack(&code, 1, -1, 1);

    ptr = (char *)sys_parts[1];
    size = 0x8000;
    sys_load_tim((int *)(*(int *)(ptr + 0x14) + (intptr_t)ptr));
    sys_heap_alloc(0x8000);
    sys_heap_used = sys_heap_used - (size - *(int *)(ptr + 0x14));
}

/* Loads a pack with sys_heap_alloc and loadscr_load, then records in
   sys_parts from slot d either the pack itself (c < 0) or every entry of
   each of the b sections it lists; with c > 0 the size up to the entry c
   from the end is taken from sys_heap_used. Declared int, but returns no
   value. */
/* PROTO: declared int although it returns no value; as void the exit loses the instruction that keeps v0 live */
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
        sys_parts[d] = s1;
        RETURN_UNSET;
    }

    for (i = 0; i < b; i++) {
        elem = ((char **)a)[i];
        count = *(int *)(elem + 4);
        offsets = (int *)(elem + 8);
        for (j = 0; j < count; j++)
            sys_parts[d++] = (char *)(*offsets++ + (intptr_t)elem);
    }

    if (c != 0) {
        sys_heap_used = sys_heap_used + ((intptr_t)sys_parts[d - c] - (intptr_t)((char **)a)[0]);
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
        sys_load_tim((int *)(*offset + (uintptr_t)pack));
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
    /* FAKE(expr): volatile keeps q a plain stepped pointer at the sprite's b0. Without
       it the stores are split over two stepped registers; SPRT field stores
       indexed by i (with sp stepped for the calls or not) use one register
       based at the record's start and leave the clut constant in the loop. */
    q = (volatile u8 *)(arg0 + 0x76);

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
        *(volatile s16 *)(q + 0xA) = c2; /* FAKE(expr): volatile, as for q above */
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
    p = (volatile u8 *)(arg0 + 0x20E); /* FAKE(expr): volatile, as for q above */

    do {
        SetTile(tp);
        *(volatile s16 *)(p + 2) = 0; /* FAKE(expr): volatile, as for q above */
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
            loadscr_disp0_screen_x[0] = t;
            loadscr_disp1_screen_x[0] = q->sys.scr_x;
        }
        t = (unsigned short)q->sys.scr_y;
        if (t < 0x21) {
            loadscr_disp0_screen_y[0] = t;
            loadscr_disp1_screen_y[0] = q->sys.scr_y;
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
        cdq_set_load_area((intptr_t)a2, 0, 0x120000, 0);
    else
        cdq_set_load_area((intptr_t)a2, 0, 0x100000, 0);
    cdq_load_list((int *)a0, a1, (intptr_t)sys_load_done_cb);

    while (sys_load_done == 0) {
        mode = sys_mode;
        if (mode == 3) {
            if (game_state->ok == 0)
                str = loadscr_str_menu_restart;
            else
                str = loadscr_str_menu;
            px = 0x20;
            py = 0x20;
        } else if (mode == 4) {
            __builtin_memcpy(name, "CODE NAME : ", 13);
            px = 0x30;
            strcat(name, ((char **)msel_mission_names)[game_state->mission]);
            str = name;
            py = 0x70;
        } else if (mode == 2) {
            if (game_state->ending == 1) {
                str = "";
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
            str = "";
        }

        q = loadscr_bufs;
        if (loadscr_cur == q)
            q += 0x228;
        loadscr_cur = q;
        ClearOTag((u_long *)(q + 0x1C8), 0x10);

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
                menu_print((char *)str, px, py);
                loadscr_tick = 1;
            } else {
                loadscr_tick = menu_print_typed((char *)str, px, py, count / 2);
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
                px += menu_print((char *)text, cx, cy);
            }
        }
        menu_text_flush_ot((intptr_t)ot);
        if (loadscr_tick < 0xBA)
            loadscr_tick++;
        DrawSync(0);
        VSync(0);
        PutDispEnv((DISPENV *)(loadscr_cur + 0x5C));
        PutDrawEnv((DRAWENV *)loadscr_cur);
        DrawOTag((u_long *)(loadscr_cur + 0x1C8));
        loadscr_cur[0x18] = 0;
        count++;
    }
    DrawSync(0);
    VSync(0);
}
