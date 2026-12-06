#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Runs the current menu page (menu_page: 0 dmgcost, 1 debrief, 2 rank,
   3 msel_frame, 4 brief, 5 sup, 6 acsel) and the shared parts; a page
   change (menu_page_step) takes effect two frames later, and step 9 instead
   stops the wipe. */
void menu_update(void)
{
    int pad[2]; /* FAKE(pad): frame size */

    if (menu_page_step != 0)
        menu_page_switching = 1;

    if (menu_page_switching == 1) {
        pad_pressed = 0;
        pad_held = 0;
        menu_page_new = 0;
    }

    if (menu_page < 3)
        menu_text_begin(1);
    else
        menu_text_begin(0);

    if (menu_page < 0)
        menu_page = 3;
    if (menu_page >= 7)
        menu_page = 6;

    caption_glyph_count = 0;
    menu_line_count = 0;
    menu_tile_count = 0;

    switch (menu_page) {
    case 0:
        dmgcost_frame();
        break;
    case 1:
        debrief_frame();
        break;
    case 2:
        rank_frame();
        break;
    case 3:
        msel_frame();
        break;
    case 4:
        brief_frame();
        break;
    case 5:
        sup_frame();
        break;
    case 6:
        acsel_frame();
        break;
    }

    win_update_all();

    if (win_count > 0) {
        int i = 0;
        int n = win_count;
        int a = D_800B86A4;
        int b = menu_page_switching;
        int p = (int)win_recs;

    top:
        if (a != 0 || b != 0) {
            if (*(short *)(p + 0xC) > 0)
                (*(short *)(p + 0xC))--;
        }
        p += 0x2C;
        i++;
        if (i < n)
            goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; documented goto loop (loop.md goto-loop), not tried) */
    }

    menu_title_draw_cur();

    if (menu_page_switching == 0)
        menu_tick = menu_tick + 1;

    menu_snd_update();
    menu_text_flush();

    if (menu_page_switching == 1) {
        if (D_800B827C == 1) {
            if (menu_page_step == 9) {
                menu_wipe_tick = 0;
            } else {
                menu_page_new = 1;
                menu_page = menu_page + menu_page_step;
            }
            menu_page_step = 0;
            menu_page_switching = 0;
            D_800B827C = 0;
        } else {
            D_800B827C = 1;
        }
    }
}
