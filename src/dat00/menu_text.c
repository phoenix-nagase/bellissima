#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/menu.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern char *menu_text_modes[];
extern char menu_text_static_modes[];
extern char menu_text_static_sprts[];
#ifdef REGION_FRA_GER
extern char *caption_modes[]; /* the caption printer's (caption_queue_text) draw-mode packets */
#endif

/* menu_text's .data, 0x800AEC74-0x800AECA4. */
unsigned char menu_snd_echo_delay[48] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 8, 0, 4, 0, 8, 0, 1,
    0, 8, 0, 4, 0, 8, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 4, 0, 4, 0, 0, 0, 0,
    0, 4, 0, 4, 0, 4, 0, 8,
};

/* Draws the current menu title (menu_title_draw on menu_title). */
void menu_title_draw_cur(void) { menu_title_draw(menu_title); }

/* Clears the delay and repeat counts of the 12 menu sound echo entries. */
void menu_snd_reset(void) { int i; for (i = 0; i < 0x30; i += 4) { menu_snd_echo_delay[i] = 0; (menu_snd_echo_delay + 2)[i] = 0; } }

/* Plays the menu sounds whose bits are set in menu_snd_queue (bit i is
   sound i), arming each one's echo entry, then plays the pending echoes
   (sounds 12-23) at falling volume as their delays run out. */
void menu_snd_update(void)
{
    int i;
    int j;
    int one;
    int a0;
    int a1;
    int a2;
    int a3;
    unsigned char *p;
    unsigned char *q;
    unsigned char *r;
    int s;

    if (menu_snd_queue > 0) {
        i = 0;
        one = 1;
        j = 0;
        for (; i < 12; i++, j += 4) {
            if (menu_snd_queue & (one << i)) {
                snd_play(i, 0x54, 0x54);
                menu_snd_echo_delay[j] = (menu_snd_echo_delay + 1)[j];
                (menu_snd_echo_delay + 2)[j] = (menu_snd_echo_delay + 3)[j];
            }
        }
        menu_snd_queue = 0;
    }

    i = 0;
    p = menu_snd_echo_delay;
    r = p + 2;
    q = p;
    s = 0;
    for (; i < 12; p += 4, r += 4, q += 4, i++, s += 4) {
        if (*p != 0) {
            *q = *p - 1;
        } else {
            a3 = *r;
            if ((a3 & 0xFF) != 0) {
                a0 = (menu_snd_echo_delay + 3)[s];
                a2 = 0x40 >> (a0 - (a3 & 0xFF));
                a1 = a2;
                if (a0 != 1) {
                    if (a3 & 1)
                        a1 = a2 >> 2;
                    else
                        a2 = a2 >> 2;
                }
                if (a1 == 0)
                    a1 = 1;
                if (a2 == 0)
                    a2 = 1;
                snd_play(i + 12, a1, a2);
                q[2] = *r - 1;
                *p = (menu_snd_echo_delay + 1)[s];
            }
        }
    }
}

/* Takes the two text sprite buffers (0x140 SPRTs each) and their pair of
   draw modes from the heap and initialises them (France and Germany: also
   the caption printer's, 0xA0 SPRTs each). */
void menu_text_init(void) {
    int i;
    int j;
    SPRT *prim;

    for (i = 0; i < 2; i++) {
        menu_text_sprts[i] = sys_heap_alloc(USA_JPN(0x1900, 0x1400));
        menu_text_modes[i] = (char *)sys_heap_alloc(0x18);
#ifdef REGION_FRA_GER
        caption_sprts[i] = sys_heap_alloc(0xC80);
        caption_modes[i] = (char *)sys_heap_alloc(0x18);
#endif
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < USA_JPN(0x140, 0x100); j++) {
            prim = (SPRT *)(menu_text_sprts[i] + j * 0x14);
            setTagLen(prim, 4);
            *(u_long *)&prim->r0 = 0x64808080;
            SetSemiTrans(prim, 0);
        }
#ifdef REGION_FRA_GER
        for (j = 0; j < 0xA0; j++) {
            prim = (SPRT *)(caption_sprts[i] + j * 0x14);
            setTagLen(prim, 4);
            *(u_long *)&prim->r0 = 0x64808080;
            SetSemiTrans(prim, 0);
        }
#endif
        SetDrawMode((DR_MODE *)menu_text_modes[i], 0, 0, 7, 0);
        SetDrawMode((DR_MODE *)menu_text_modes[i] + 1, 0, 1, 7, 0);
#ifdef REGION_FRA_GER
        SetDrawMode((DR_MODE *)caption_modes[i], 0, 0, 0x1B, 0);
        SetDrawMode((DR_MODE *)caption_modes[i] + 1, 0, 1, 0x1B, 0);
#endif
    }
}

/* As menu_text_init with fixed buffers of 0x40 SPRTs (menu_text_static_sprts,
   menu_text_static_modes) and draw-mode texture page 0x15; used by the loading screen. */
void menu_text_init_static(void) {
    int i;
    int j;
    SPRT *p;

    for (i = 0; i < 2; i++) {
        menu_text_sprts[i] = menu_text_static_sprts + i * 0x500;
        menu_text_modes[i] = (char *)(menu_text_static_modes + i * 0x18);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x40; j++) {
            p = (SPRT *)(menu_text_sprts[i] + j * 0x14);
            setTagLen(p, 4);
            *(u_long *)&p->r0 = 0x64808080;
            SetSemiTrans(p, 0);
        }

        SetDrawMode((DR_MODE *)menu_text_modes[i], 0, 0, 0x15, 0);
        SetDrawMode((DR_MODE *)(menu_text_modes[i] + 0xC), 0, 1, 0x15, 0);
    }
}

/* Starts a frame of menu text: resets the print state, relinks the current
   buffer's draw mode to its sprites, and selects font 5 with texture page
   0x15 for type 1, else the proportional font with page 7. France and
   Germany also restart the caption printer's sprites. */
void menu_text_begin(int type) {
    int idx;
    int i;
    char **p;

    idx = disp_buf;

    menu_text_count = 0;
    menu_font_clut = 0;
    menu_font = 1;
    menu_print_only = 0;
    menu_print_reveal = 0;
    menu_font_prop = 1;

    CatPrim((int *)menu_text_modes[idx], (void *)menu_text_sprts[idx]);

    if (type == 1) {
        p = menu_text_modes;
        i = 0;
        do {
            SetDrawMode((DR_MODE *)p[0], 0, 0, 0x15, 0);
            SetDrawMode((DR_MODE *)(p[0] + 12), 0, 1, 0x15, 0);
            p++;
            i++;
        } while (i < 2);
        menu_font_prop = 0;
        menu_font = 5;
    } else {
        p = menu_text_modes;
        i = 0;
        do {
            SetDrawMode((DR_MODE *)p[0], 0, 0, 7, 0);
            SetDrawMode((DR_MODE *)(p[0] + 12), 0, 1, 7, 0);
            p++;
            i++;
        } while (i < 2);
    }
#ifdef REGION_FRA_GER
    caption_count = 0;
    CatPrim((int *)caption_modes[disp_buf], (void *)caption_sprts[disp_buf]);
#endif
}

/* As menu_text_begin(1) with the font clut set to -0x27C. */
void menu_text_begin_clut(void) {
    int i;
    menu_text_count = 0;
    menu_font_clut = -0x27C;
    menu_print_only = 0;
    menu_print_reveal = 0;
    menu_font_prop = 0;
    menu_font = 5;
    CatPrim((int *)menu_text_modes[disp_buf], (void *)menu_text_sprts[disp_buf]);
    for (i = 0; i < 2; i++) {
        SetDrawMode((DR_MODE *)menu_text_modes[i], 0, 0, 0x15, 0);
        SetDrawMode((DR_MODE *)(menu_text_modes[i] + 0xC), 0, 1, 0x15, 0);
    }
}

/* Links the frame's text sprites, between their two draw modes, into the
   current display's ordering table; France and Germany then do the same
   with the caption printer's. */
void menu_text_flush(void) {
#ifdef REGION_FRA_GER
    if (menu_text_count > 0) {
#else
    if (menu_text_count != 0) {
#endif
        CatPrim((int *)(menu_text_sprts[disp_buf] + (menu_text_count * 20 - 0x14)), (void *)(menu_text_modes[disp_buf] + 0xC));
        AddPrims((P_TAG *)(intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf], (P_TAG *)menu_text_modes[disp_buf], (P_TAG *)(menu_text_modes[disp_buf] + 0xC));
    }
#ifdef REGION_FRA_GER
    if (caption_count > 0) {
        CatPrim((int *)(caption_sprts[disp_buf] + (caption_count * 20 - 0x14)), (void *)(caption_modes[disp_buf] + 0xC));
        AddPrims((P_TAG *)(intptr_t)((DispSlot *)disp_cur_slot)->ot[disp_buf], (P_TAG *)caption_modes[disp_buf], (P_TAG *)(caption_modes[disp_buf] + 0xC));
    }
#endif
}

/* As menu_text_flush into the ordering table entry a. */
void menu_text_flush_ot(intptr_t a) {
    if (menu_text_count != 0) {
        CatPrim((int *)(menu_text_sprts[disp_buf] + (menu_text_count * 20 - 0x14)), (void *)(menu_text_modes[disp_buf] + 0xC));
        AddPrims((P_TAG *)a, (P_TAG *)menu_text_modes[disp_buf], (P_TAG *)(menu_text_modes[disp_buf] + 0xC));
    }
}
