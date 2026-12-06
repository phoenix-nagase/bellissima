#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* 851C4's .sbss, 0x800B7C00-0x800B7C08: its statics, in this order. */
static int dmgcost_percent;
static int dmgcost_amount;

/* 851C4's uninitialised data: commons, which the linker places. */
int dmgcost_tick;
int dmgcost_text_done;
int dmgcost_text_len;

/* The damage costs screen. Its read-only data follows 70DCC.c's jump
   tables, and it has its own "NOW LOADING" and "PRESS ANY BUTTON", which one
   file would share: a file of its own. */

#if defined(REGION_JAPAN)
char *D_800B1A48[4] = {
    "\215\241\211\361\202\314\215\354\220\355\202\305\216\270\202\355\202\352\202\275\213@\221\314\202\315",
    "\223\235\215\207\214R\226{\225\224\202\252\227p\210\323\202\265\202\275\201B",
    "\210\352\221w\202\314\214\222\223\254\202\360\212\372\221\322\202\265\202\304\202\242\202\351\201B",
    "\222\274\202\277\202\311\215\354\220\355\202\311\225\234\213A\202\271\202\346\201B",
}; /* captions of the damage costs screen, one per 64 ticks */
#endif
#if defined(REGION_FRA)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = {
    "Avion abattu en cours de mission.\n\nLes militaires vous le remplaceront.\n\nRevenez sur-le-champ ! \n\nBonne chance pour la suite !",
};
#elif defined(REGION_GER)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = {
    "Das bei Ihrer Mission zerstoerte Flugzeug \nwird vom Militaerkorps ersetzt. \n\nWir hoffen, dass Sie bei Ihrer naechsten \nMission mehr Erfolg haben. \n\nKehren Sie umgehend zurueck!",
};
#elif defined(REGION_JPN1)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = {
    " The plane that was destroyed on your mission,\nwill be replaced by the military corps.\n\n We hope that you have more success\non your next mission, return immediately.",
};
#elif defined(REGION_JPN)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = {
    " The plane that destroyed on your mission,\nwill be replaced by the military corps.\n\n We hope that you have more success\non your next mission, return immediately.",
};
#else
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *dmgcost_texts[1] __attribute__((section(".data"))) = {
    " The plane that was destroyed on your mission\nwill be replaced by the military corps.\n\n We hope that you have more success\non your next mission. Return immediately.",
};
#endif
u32 dmgcost_clut[8] = {
    0x80000000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0x80008000, 0xA5698000,
};

/* Damage-cost screen setup: loads a 16-colour CLUT to (0x1B0, 0x1E4) and
   resets the screen's counters; Japan also loads its captions' glyphs
   anew. */
void dmgcost_init(void) {
    RECT r;
    r.x = 0x1B0;
    r.y = 0x1E4;
    r.w = 0x10;
    r.h = 1;
    LoadImage(&r, dmgcost_clut);
    DrawSync(0);
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    dmgcost_load_captions();
#endif
    dmgcost_tick = 0;
    dmgcost_text_len = 0;
    dmgcost_text_done = 0;
    menu_title = -1;
    win_count = 0;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the damage costs screen's four captions. */
void dmgcost_load_captions(void)
{
    int i;

    for (i = 0; i < 4; i++)
        caption_glyphs_load(D_800B1A48[i]);
}
#endif

/* Damage-cost screen (menu screen 0): on the first frame works out the
   damage in percent (100 when the aircraft was lost) and its cost from the
   aircraft's value and word 0x20 of game_state, taken off the credits when
   word 0x5C is 0; types out the replacement text, then prints the aircraft
   name, "DAMAGE COSTS:" and the percentage, and after a button press moves
   on to menu screen 3 or 1. Japan also prints a caption, one per 64 ticks
   (D_800B1A48), and reads the buttons as Europe does. */
void dmgcost_frame(void)
{
    char buf[8];
    int a54;
    int s;
    int neg;
    int idx;
    int q;
    int m;

    if (menu_page_new == 1) {
        menu_page_new = 0;
        dmgcost_init();
        a54 = game_state->end_hp;
        idx = game_state->aircraft;
        if (a54 < 0)
            dmgcost_percent = 0x1000;
        else
            dmgcost_percent = 0x1000 - a54;
        s = dmgcost_percent * 100;
        if (s < 0)
            s += 0xFFF;
        s >>= 12;
        q = (s * ((int *)menu_obj_values)[idx] + 999) / 1000;
        m = (game_state->level + 1) * 10;
        dmgcost_percent = s;
        neg = -(q * m);
        dmgcost_amount = neg;
        if (game_state->ok == 0)
            save_slot_rec->money += neg;
        if (save_slot_rec->money < 0)
            save_slot_rec->money = 0;
    }

    menu_draw_bg(0);
    menu_font_prop = 1;
    if (dmgcost_tick < 0x100) {
        if (dmgcost_text_done == 0) {
            dmgcost_text_done = menu_print_typed((int)dmgcost_texts[0], USA_FRG(0x20, 0x28), 0x50, dmgcost_text_len);
            if (frame_counter & 1)
                dmgcost_text_len++;
        } else {
            menu_print((int)dmgcost_texts[0], USA_FRG(0x20, 0x28), 0x50);
        }
#ifdef REGION_JAPAN
        MENU_CAPTION(D_800B1A48[dmgcost_tick >> 6]);
#endif
        menu_print(((int *)menu_obj_names)[game_state->aircraft], 0x78, 0x120);
        menu_font_clut = 5;
        menu_print((int)USA_FRA_GER("DAMAGE COSTS:", "Ampleur des dommages :", "Schadenskosten:"), USA_FRA_GER(0x78, 0x58, 0x78), 0x140);
        menu_font_prop = 0;
        fmt_int_right(dmgcost_amount, buf, 7);
        menu_print((int)buf, 0xDC, 0x140);
        menu_font_clut = 0;
        if (game_state->end_hp >= 0) {
            fmt_int_right(dmgcost_percent, buf, 7);
            menu_print((int)buf, 0xDC, 0x160);
            menu_print((int)"%", 0x114, 0x160);
        }
        {
        int k = dmgcost_tick;
        menu_font_prop = 1;
        if (k == 0xFF) {
            if (menu_load_done == 0)
                menu_print((int)"NOW LOADING", 0xC8, 0x180);
            else if (frame_counter & 0x10)
                menu_print((int)"PRESS ANY BUTTON", 0xC8, 0x180);
        }
        }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
        if ((pad_pressed & 0x0E000000) && *(volatile int *)&menu_load_done == 1) { /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
#else
        if ((pad_raw_pressed & 0x8F0) && *(volatile int *)&menu_load_done == 1) { /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
#endif
            snd_play(1, 0x54, 0x54);
            dmgcost_tick = 0x100;
        }
    }

    if (dmgcost_tick != 0xFF)
        dmgcost_tick++;
    if (dmgcost_tick == 0x104) {
        if (game_state->ok == 0) {
            debrief_add_time();
            menu_async_done();
            menu_page_step = 3;
            menu_page_new = 1;
        } else if (game_state->end_hp < 0) {
            short *h = &save_slot_rec->losses;
            if (*h < 0x7FFF)
                *h = *h + 1;
            menu_page_step = 1;
            menu_page_new = 1;
            save_sys_rec->losses++;
        }
    }
}
