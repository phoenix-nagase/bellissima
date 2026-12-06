#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define W game_state
#define SYS save_sys_rec

/* title_screens's .data (0x800AD5E0-0x800AD93C in USA) is defined in three
   places, where its strings lie among the functions' literals: the
   captions and labels here, the save prompt's messages before
   title_save_prompt, the story texts and camera paths after it. */
#if defined(REGION_FRA)
char *D_800AF7FC[8] = {
    "Continuer",
    "Nouvelle partie",
    "S\351lectionnez une mission",
    "Difficult\351 : facile",
    "Difficult\351: normale",
    "Difficult\351 : \351lev\351e",
    "Liste d'avions (NORMALE)",
    "Liste d'avions (SUPPL\311MENTAIRE)",
}; /* captions of the new-game choices, the levels and the aircraft sets (title_game_update) */
char *D_800AF81C[7] = {
    "Enregistrer toutes les missions termin\351es ?",
    "Enregistrer meilleur temps ?",
    "Pas de carte m\351moire",
    "Formater la carte m\351moire ?",
    "",
    "Enregistrement en cours. \nNe retirez pas la carte m\351moire \net n'\351teignez pas ! ",
    "Enregistrement du meilleur temps",
}; /* captions of the save prompt (title_save_prompt) and of the free mission choice */
#elif defined(REGION_GER)
char *D_800AF7FC[8] = {
    "Fortsetzen",
    "Neues Spiel starten",
    "Mission ausw\344hlen",
    "Schwierigkeitsgrad:  Leicht",
    "Schwierigkeitsgrad:  Normal",
    "Schwierigkeitsgrad:  Schwer",
    "Flugzeug-Aufstellung (NORMAL)",
    "Flugzeug-Aufstellung (EXTRA)",
}; /* captions of the new-game choices, the levels and the aircraft sets (title_game_update) */
char *D_800AF81C[7] = {
    "Alle erfolgreich \n@@@abgeschlossenen Missionen speichern ?",
    "Bestzeit speichern?",
    "Keine Memory Card",
    "Memory Card formatieren?",
    "",
    "Zugriff erfolgt. \nNicht ausschalten, \n@@und nicht die Memory Card entfernen !",
    "Bestzeit wird gespeichert",
}; /* captions of the save prompt (title_save_prompt) and of the free mission choice */
#elif defined(REGION_JAPAN)
char *D_800AF7FC[8] = {
    "\203Q\201[\203\200\202\314\221\261\202\253\202\360\202\315\202\266\202\337\202\351",
    "\220V\213K\202\311\203Q\201[\203\200\202\360\202\315\202\266\202\337\202\351",
    "\203~\203b\203V\203\207\203\223\202\360\221I\221\360\202\265\202\304\202\315\202\266\202\337\202\351",
    "\223\357\210\325\223x\201F\202\342\202\263\202\265\202\242",
    "\223\357\210\325\223x\201F\202\323\202\302\202\244",
    "\223\357\210\325\223x\201F\223\357\202\265\202\242",
    "\216\251\213@\203\211\203C\203\223\203i\203b\203v\201F\203m\201[\203}\203\213",
    "\216\251\213@\203\211\203C\203\223\203i\203b\203v\201F\203G\203N\203X\203g\203\211",
}; /* captions of the new-game choices, the levels and the aircraft sets (title_game_update) */
char *D_800AF81C[7] = {
    "\203N\203\212\203A\202\265\202\275\203f\201[\203^\202\360\225\333\221\266\202\265\202\334\202\267\202\251\201H",
    "\203x\203X\203g\203^\203C\203\200\202\360\225\333\221\266\202\265\202\334\202\267\202\251\201H",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\202\240\202\350\202\334\202\271\202\361\201B",
    "\217\211\212\372\211\273\202\265\202\334\202\267\202\251\201H",
    "",
    "\201@\201\\\201@\203A\203N\203Z\203X\222\206\201@\201\\\201@",
    "\203x\203X\203g\203^\203C\203\200\202\314\225\333\221\266",
}; /* captions of the save prompt (title_save_prompt) and of the free mission choice */
#endif
char *title_game_labels[3] = {
    "CONTINUE",
    "NEW GAME",
    "FREE MISSION",
};
char *title_level_labels[3] = {
    "EASY",
    "NORMAL",
    "HARD",
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *title_aircraft_labels[2] __attribute__((section(".data"))) = {
    "NORMAL",
    "EXTRA",
};
unsigned char title_free_desc_x[36] = {
    0x89, 0x79, 0x77, 0x7C, 0x75, 0x61, 0x62, 0x76,
    0x6D, 0x7A, 0x6F, 0x78, 0x85, 0, 0x85, 0x69,
    0x79, 0, 0x7D, 0, 0x67, 0x71, 0x7E, 0x82,
    0x6D, 0x78, 0x84, 0x82, 0x67, 0x7E, 0x87, 0x76,
    0x69,
};

/* title_screens's .sbss, 0x800B7AA8-0x800B7AE0: its statics, in this order. */
static int *title_story_secs;
static int title_story_line;
static int title_story_chars;
static int title_story_tick;
static int title_story_frames;
static int title_story_len;
static int title_cam_t;
static int title_cam_seg;
static int *title_cam_eye_path;
static int *title_cam_at_path;
static int *title_cam_seg_len;
static int *title_cam_roll_path;
static int title_cam_roll0;
static int title_cam_roll1;

/* title_screens's .bss, 0x800B9768-0x800B97E8: the story's message
   pointers, then its captions, one per tick (no function of the USA and
   European releases reads those). */
#if defined(REGION_JPN1)
static int title_story_msgs[6];
static char *title_story_captions[28];
#else
static int title_story_msgs[5];
static char *title_story_captions[USA_FRA_GER(27, 15, 15)];
#endif

/* title_screens's uninitialised data: commons, which the linker places. */
unsigned char title_game_avail[3];
int title_rank_state;
int title_save_state;
int title_game_state;
int title_game_choice;
int title_level_sel;
int title_game_wait;
int title_free_choice;
int title_rank_shown;
int title_ending_state;
int title_aircraft_sel;
int title_save_timer;

/* Title-mode frame: runs the screen chosen by title_screen (0 the top menu,
   1 the game-start menu, 2 loading a save, 3 the options, 6 the ending text,
   7 the final rank), then the heading and the open or close wipe. */
void title_screen_update(void)
{
    menu_text_begin(0);
    D_800B8170 = 0;
    menu_line_count = 0;
    menu_tile_count = 0;
    switch (title_screen) {
    case 0:
        game_state->flags &= ~0x400;
        save_sys_rec->flags &= ~0x400;
        menu_title = -1;
        title_top_update();
        break;
    case 1:
        menu_draw_bg(0);
        if (pad_mode_flags & 1)
            game_state->expert_ctrl = 1;
        else
            game_state->expert_ctrl = 0;
        if (title_game_update() != 1) {
            func_8007EE14();
            sys_mode_done = 1;
            sys_next_mode = 3;
        }
        break;
    case 2:
        if (!save_menu_load(title_screen_new)) {
            title_screen_new = 0;
            win_update_all();
            if (title_wipe == 3) {
                title_screen_new = 1;
                title_screen = title_cursor;
            }
        } else {
            win_update_all();
            menu_font = 1;
        }
        break;
    case 3:
        opt_update();
        menu_draw_bg(0);
        break;
    case 4:
        snd_stop_all_and_stream();
        sys_exec_load_and_run();
        break;
    case 5:
        title_screen5_update();
        menu_draw_bg(0);
        break;
    case 6:
        title_ending_update();
        menu_draw_bg(0);
        break;
    case 7:
        title_rank_update();
        menu_draw_bg(0);
        break;
    default:
        title_top_update();
        break;
    }
    title_draw_heading();
    if (title_wipe == 3)
        title_wipe = 1;
    if (title_wipe == 1)
        title_wipe_open();
    else if (title_wipe == 2)
        title_wipe_close();
    menu_text_flush();
}

/* Starts the close wipe with title_cursor 0, so the screen that ends with
   it returns to the top menu; called from the save screen in title mode. */
void title_back_to_top(void) { title_cursor = 0; title_wipe = 2; }

/* Draws the heading selected by menu_title. */
void title_draw_heading(void) { menu_title_draw(menu_title); }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the new-game, level and aircraft set captions
   (eight from D_800AF7FC). */
void title_game_load_captions(void)
{
    int i;

    for (i = 0; i < 8; i++)
        caption_glyphs_load(D_800AF7FC[i]);
}

/* Japan: loads the glyphs of the save prompt's and the free mission's
   captions (seven from D_800AF81C). */
void title_prompt_load_captions(void)
{
    int i;

    for (i = 0; i < 7; i++)
        caption_glyphs_load(D_800AF81C[i]);
}
#endif

/* Game-start menu set-up: which of CONTINUE, NEW GAME and FREE MISSION are
   offered (from the save slot and the record at save_sys_rec), the default
   choice and screen, and the level and aircraft defaults. */
void title_game_init(void) {
    title_game_avail[2] = 0;
    title_game_avail[1] = 0;
    title_game_avail[0] = 0;
    if (save_slot_rec->play_time > 0) {
        title_game_avail[1] = 1;
        title_game_avail[0] = 1;
    }
    if (save_sys_rec->unlocks & 2) {
        title_game_avail[2] = 1;
        title_game_avail[1] = 1;
    }
    if (title_game_avail[1] == 0) {
        title_game_state = 2;
    } else {
        title_game_state = 0;
    }
    if (title_game_avail[0] == 1) {
        title_game_choice = 0;
    } else {
        title_game_choice = 1;
    }
    if (game_state->flags & 0x400) {
        title_game_state = 1;
        title_game_choice = 2;
    }
    title_level_sel = 1;
    title_aircraft_sel = 0;
    cdq_stream_ctl(2, 0, 0);
}

/* Game-start menu ("Game"), stepped once a frame: title_game_state selects the
   screen (0 the CONTINUE / NEW GAME / FREE MISSION choice, 1 the free mission
   list, 2 "Play Level", 3 "Aircrafts", 4 start, 5 the save prompt), whose text is drawn through menu_print; the pad bits in pad_pressed move
   the cursor (0x400000, 0x200000), confirm (0x6000000) or cancel (0x8000000).
   Returns 0 from state 4, 1 otherwise. France, Germany and Japan add a
   caption to states 0 to 3; Japan loads the captions' glyphs anew on
   entering and the option captions' on leaving. */
int title_game_update(void)
{
    char num[16];
    char buf[64];
    int i, j;
    int k;
    int b, a;
    int snd;
    int n;

    if (title_screen_new == 1) {
        title_screen_new = 0;
        title_game_init();
        title_game_wait = 1;
        return 1;
    }
    if (title_game_wait == 2) {
#ifdef REGION_JAPAN
        caption_glyphs_clear();
        title_game_load_captions();
        title_prompt_load_captions();
        msel_load_mission_captions();
        save_load_status_captions();
#endif
        title_game_wait = 0;
    } else if (title_game_wait == 1) {
        title_game_wait = 2;
        return 1;
    }

    switch (title_game_state) {
    case 0:
        menu_title = 0x12;
        menu_font = 1;
        menu_font_clut = 0;
        W->flags &= ~0x400;
        SYS->flags &= ~0x400;
        menu_print((int)"Game", 0x20, 0x20);
        for (i = 0, j = 0; i < 3; i++, j++) {
            if (title_game_avail[i] == 0) {
                j--;
            } else {
                if (i == title_game_choice)
                    menu_font_clut = 0;
                else
                    menu_font_clut = 7;
                menu_print((int)title_game_labels[i], 0x30, j * 32 + 0x40);
            }
        }
        if (pad_pressed & 0x400000) {
            if (title_game_avail[title_game_choice + 1] != 0 && title_game_choice < 2) {
                title_game_choice = title_game_choice + 1;
                snd_play(0, 0x54, 0x54);
            }
        } else if ((pad_pressed & 0x200000) && title_game_avail[title_game_choice - 1] != 0 && title_game_choice > 0) {
            title_game_choice = title_game_choice - 1;
            snd_play(0, 0x54, 0x54);
        }
        if (title_wipe == 0 && (pad_pressed & 0x6000000)) {
            if (title_game_choice == 1)
                title_game_state = 2;
            else if (title_game_choice == 0)
                title_game_state = 4;
            else if (title_game_choice == 2)
                title_game_state = 1;
            snd_play(1, 0x54, 0x54);
        } else if (pad_pressed & 0x8000000) {
            title_wipe = 2;
            snd_play(2, 0x54, 0x54);
        }
        if (title_wipe == 3) {
#ifdef REGION_JAPAN
            caption_glyphs_clear();
            opt_load_captions();
#endif
            title_screen = 0;
            title_screen_new = 1;
        }
        MENU_CAPTION(D_800AF7FC[title_game_choice]);
        return 1;

    case 1:
        menu_title = 0x19;
        menu_font_clut = 0;
        menu_font = 1;
        menu_print((int)"Free Mission", 0x20, 0x20);
        menu_font_prop = 1;
        if (title_free_choice == 0)
            menu_font_clut = 7;
        else
            menu_font_clut = 0;
        menu_print((int)"Save", 0x20, 0x168);
        if (title_free_choice == 0) {
            title_free_mission_step();
            MENU_CAPTION(((char **)D_800B8410)[W->mission]);
            menu_font_clut = 0;
        } else {
            MENU_CAPTION(D_800AF81C[6]);
            menu_font_clut = 7;
        }
        title_draw_mission_pic(W->mission);
        menu_print(((int *)D_800B8404)[W->mission], 0x20, 0x60);
        menu_font = 1;
        k = 0;
        n = 0;
        do {
            buf[n] = ((char **)D_800B8288)[W->mission][k];
            if (buf[n] == '\n')
                buf[n] = ' ';
            if (buf[n] == '-')
                n--;
            if (buf[n++] == 0)
                break;
            k++;
        } while (n < 0x40);
        menu_print((int)buf, title_free_desc_x[W->mission], 0x94);
        menu_font = 1;
        for (i = 0; i < 3; i++) {
            fmt_mission_time(SYS->best_time[i][W->mission], num);
            menu_font_prop = 1;
            menu_font = 0;
            menu_print((int)title_level_labels[i], 0xA8, i * 32 + 0xDB);
            menu_font_prop = 0;
            menu_font = 1;
            menu_print((int)num, 0xE0, i * 32 + 0xD7);
        }
        menu_font_prop = 1;
        if (pad_pressed & 0x400000) {
            if (title_free_choice != 1) {
                title_free_choice = 1;
                snd_play(0, 0x54, 0x54);
            }
        } else if ((pad_pressed & 0x200000) && title_free_choice != 0) {
            title_free_choice = 0;
            snd_play(0, 0x54, 0x54);
        }
        if (pad_pressed & 0x6000000) {
            snd = 1;
            if (title_free_choice == 0) {
                title_game_state = 2;
                goto snd1; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; a copy of the call here takes snd as the constant 1 and is not cross-jumped; goto ret became break) */
            }
            title_game_state = 5;
            snd_play(1, 0x54, 0x54);
            title_save_state = -1;
            break;
        }
        if (pad_pressed & 0x8000000) {
            W->flags &= ~0x400;
            SYS->flags &= ~0x400;
            title_game_init();
            snd = 2;
        snd1:
            snd_play(snd, 0x54, 0x54);
            return 1;
        }
        return 1;

    case 5:
        menu_title = 0x19;
        menu_font_clut = 0;
        menu_font = 1;
        menu_print((int)"Free Mission", 0x20, 0x20);
        title_save_prompt(1);
        if (pad_pressed & 0x8000000) {
            title_game_state = 1;
            title_free_choice = 0;
            snd_play(2, 0x54, 0x54);
            return 1;
        }
        return 1;

    case 2:
        menu_title = 0x16;
        menu_font = 1;
        menu_font_clut = 0;
        menu_print((int)"Play Level", 0x20, 0x20);
        for (i = 0, j = 0; i < 3; i++, j++) {
            if (i == title_level_sel)
                menu_font_clut = 0;
            else
                menu_font_clut = 7;
            menu_print((int)title_level_labels[i], 0x30, j * 32 + 0x40);
        }
        if ((pad_pressed & 0x400000) && title_level_sel < 2) {
            title_level_sel = title_level_sel + 1;
            snd_play(0, 0x54, 0x54);
        } else if ((pad_pressed & 0x200000) && title_level_sel > 0) {
            title_level_sel = title_level_sel - 1;
            snd_play(0, 0x54, 0x54);
        }
        if (pad_pressed & 0x6000000) {
            snd_play(1, 0x54, 0x54);
            W->level = title_level_sel;
            if (save_sys_rec->unlocks & 1) {
                title_game_state = 3;
            } else if (title_game_choice == 1) {
                title_game_state = 4;
                W->ac_set = title_aircraft_sel;
                title_story_init(0);
            } else if (title_game_choice == 2) {
                title_game_state = 4;
            }
        } else if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            if (title_game_choice == 2)
                title_game_state = 1;
            else if (title_game_avail[1] == 1)
                title_game_state = 0;
            else {
#ifdef REGION_JAPAN
                caption_glyphs_clear();
                opt_load_captions();
#endif
                title_wipe = 2;
            }
        }
        if (title_wipe == 3) {
            title_screen = 0;
            title_screen_new = 1;
        }
        MENU_CAPTION(D_800AF7FC[3 + title_level_sel]);
        return 1;

    case 3:
        menu_title = 0x1A;
        menu_font = 1;
        menu_font_clut = 0;
        menu_print((int)"Aircrafts", 0x20, 0x20);
        for (i = 0; i < 2; i++) {
            if (i == title_aircraft_sel)
                menu_font_clut = 0;
            else
                menu_font_clut = 7;
            menu_print((int)title_aircraft_labels[i], 0x30, i * 32 + 0x40);
        }
        if (pad_pressed & 0x400000) {
            if (title_aircraft_sel != 1) {
                title_aircraft_sel = 1;
                snd_play(0, 0x54, 0x54);
            }
        } else if ((pad_pressed & 0x200000) && title_aircraft_sel != 0) {
            title_aircraft_sel = 0;
            snd_play(0, 0x54, 0x54);
        }
#ifdef HAS_CAPTION
        if (pad_pressed & 0x6000000) {
            snd_play(1, 0x54, 0x54);
            title_game_state = 4;
            W->ac_set = title_aircraft_sel;
            if (title_game_choice == 1)
                title_story_init(0);
        } else if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            title_game_state = 2;
        }
        MENU_CAPTION(D_800AF7FC[6 + title_aircraft_sel]);
        return 1;
#else
        if (pad_pressed & 0x6000000) {
            snd_play(1, 0x54, 0x54);
            title_game_state = 4;
            W->ac_set = title_aircraft_sel;
            if (title_game_choice == 1)
                title_story_init(0);
            return 1;
        }
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            title_game_state = 2;
            return 1;
        }
        return 1;
#endif

    case 4:
        menu_title = -1;
        if (title_game_choice == 1) {
            W->flags &= ~0x400;
            SYS->flags &= ~0x400;
            if (title_story_frame(0) == 0) {
                save_slot_init(save_slot_rec);
                save_slot_new_game();
                return 0;
            }
            return 1;
        }
        if (title_game_choice == 2) {
            save_slot_rec = (SaveSlot *)D_800BCEE8;
            W->flags |= 0x400;
            a = D_800BCF38[0];
            b = D_800BCF40[0];
            save_slot_init((SaveSlot *)D_800BCEE8);
            save_slot_rec->last_ac = a & 0xF;
            save_slot_rec->wingman = b & 1;
            save_slot_new_free_mission();
            return 0;
        }
        W->flags &= ~0x400;
        SYS->flags &= ~0x400;
        return 0;

    }
    return 1;
}

/* Resets the rank screen and the save prompt; Japan first loads their
   captions' glyphs anew. */
void title_rank_init(void) {
#ifdef REGION_JAPAN
    caption_glyphs_clear();
    title_prompt_load_captions();
    save_load_status_captions();
#endif
    title_rank_state = 0; title_rank_shown = 0; title_save_timer = 0; title_save_state = -1;
}

/* Rank screen after the campaign ends ("Rank"): counts title_rank_shown up to
   the rank at 0x8B0 of the game_state block with its badge and name, then
   offers the save prompt. When the close wipe ends it either sets flag 0x1000
   (0x3000) and leaves for state 5, or clears both and returns to the top
   menu. Japan reads the buttons as Europe does and loads the option
   captions' glyphs anew before the close wipe. */
void title_rank_update(void)
{
    if (title_screen_new == 1) {
        title_rank_init();
        title_screen_new = 0;
        menu_title = -1;
    }

    if (title_rank_state == 0) {
        menu_font_clut = 0;
        menu_font = 1;
        menu_font_prop = 1;
        menu_print((int)"Rank", 0x20, 0x20);

        if ((frame_counter & 7) == 0) {
            if (title_rank_shown < game_state->rank) {
                snd_play(0, 0x54, 0x54);
                title_rank_shown = title_rank_shown + 1;
            }
        }

        rank_draw_badge(0xA0, 0xF0, title_rank_shown, 0x3E8);

        menu_print(((int *)rank_names)[title_rank_shown], 0x40, 0x40);
        menu_font = 2;

        if (frame_counter & 0x20)
            menu_print((int)"PRESS ANY BUTTON", 0xC8, 0x1A4);

#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
        if (pad_pressed & 0x0E000000) {
#else
        if (pad_raw_pressed & 0x8F0) {
#endif
            snd_play(1, 0x54, 0x54);
            if (title_rank_shown < game_state->rank)
                title_rank_shown = game_state->rank;
            else
                title_rank_state = 1;
        }
    } else {
        title_save_prompt(0);
        if (pad_pressed & 0x8000000) {
            snd_play(2, 0x54, 0x54);
            if ((unsigned)(title_save_state + 1) < 2) {
#ifdef REGION_JAPAN
                caption_glyphs_clear();
                opt_load_captions();
#endif
                title_cursor = 1;
                title_wipe = 2;
            } else if (title_save_state > 0) {
                title_save_state = -1;
            }
        }
    }

    if (title_wipe == 3) {
        SaveSlot *q = save_slot_rec;

        if (q->level != 0) {
            GameState *p = game_state;
            int f = p->flags;

            if (!(f & 0x400) && p->ending == title_wipe) {
                p->flags = f | 0x1000;
                if (q->level == 2 && p->rank == 0x14)
                    p->flags = f | 0x3000;
                sys_mode_done = 1;
                sys_next_mode = 5;
                return;
            }
        }

        {
            GameState *p2 = game_state;
            SaveSlot *q2 = save_slot_rec;
            p2->ending = 0;
            p2->flags &= ~0x1000;
            p2->flags &= ~0x2000;
            save_slot_init(q2);
            title_screen = 0;
            title_screen_new = 1;
        }
    }
}

/* The save prompt's messages: accessing the card, the two questions, the
   four lines shown when no card or no save is found, and (not Japan) the warning
   not to switch off. */
#if defined(REGION_JAPAN)
int title_save_msgs[7] = {
    (int)"Now accessing Memory card.",
    (int)"Save best mission clear time ?",
    (int)"Save Clear Data ?",
    (int)"Please insert a Memory card slot 1.",
    (int)"No file on this Memory card.",
    (int)"Please insert a Memory card",
    (int)"       with ACECOMBAT2 game data.",
};
#else
int title_save_msgs[8] = {
    (int)"Now accessing Memory card.",
    (int)"Save best mission clear time ?",
    (int)"Save Clear Data ?",
    (int)"Please insert a Memory card into slot 1.",
    (int)"No file on this Memory card.",
    (int)"Please insert a Memory card",
    (int)"       with ACECOMBAT2 game data.",
    (int)"Do not turn power off,\n    or remove Memory card !",
};
#endif

#ifdef REGION_JAPAN
/* Japan: the strings of title_save_prompt, which is assembly there. */
const char title_str_format_card[] = "Format Memory card ?";
const char title_str_yes_start[] = "YES@: START@Button";
const char title_str_save_ok[] = "Save OK !";
const char title_str_no_card[] = "No Memory card.";
#endif

/* Memory card save prompt ("Save"), stepped by title_save_state: checks the
   card, asks to format it ("Format Memory card ?"), writes the save and shows
   "Save OK !" or "No Memory card.". France and Germany add a caption to
   most states. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/title_screens", title_save_prompt);
#else
void title_save_prompt(int a0)
{
    int old;
    int state;

    old = title_save_state;
    menu_print((int)"Save", 0x20, 0x168);
    state = title_save_state;

    switch (state) {
    case -5:
        title_save_poll_card();
        save_draw_status(2);
        menu_font = 0;
        menu_print((int)"PRESS ANY BUTTON", 0x60, 0x110);
        break;

    case -4:
        title_save_poll_card();
        menu_font = 1;
        menu_print((int)"Format Memory card ?", 0x40, 0xA0);
        menu_font = 0;
        menu_print((int)USA_FRA_GER("YES@: START@Button", "OUI@: START@Button", "JA@@: START@Button"), 0x60, 0xE0);
        menu_print((int)USA_FRA_GER("NO@@:", "NON@:", "NEIN@:"), 0x60, 0x100);
        menu_draw_button(pad_type == 2 ? 9 : USA_EUR(5, 4), 1, 0x88, 0xFC);
        menu_print((int)"Button", 0xA8, 0x100);
        MENU_CAPTION(D_800AF81C[3]);
        break;

    case -3:
        if (++title_save_timer == 4) {
            title_save_state = save_format_card();
            if (title_save_state == 0)
                title_save_state = save_merge_write(a0);
        } else {
            menu_print(title_save_msgs[0], 0x40, 0xA0);
            menu_print(title_save_msgs[7], 0x40, 0xE0);
            MENU_CAPTION(D_800AF81C[5]);
        }
        break;

    case -2:
        if (++title_save_timer == 4) {
            title_save_state = save_merge_write(a0);
        } else {
            menu_print(title_save_msgs[0], 0x40, 0xA0);
            menu_print(title_save_msgs[7], 0x40, 0xE0);
            MENU_CAPTION(D_800AF81C[5]);
        }
        if (title_save_state == 2) {
            title_save_state = -5;
            title_save_timer = 0;
        }
        break;

    case -1:
        if (a0 == 1)
            menu_print(title_save_msgs[1], 0x40, 0xA0);
        else
            menu_print(title_save_msgs[2], 0x40, 0xA0);
        menu_font = 0;
        menu_print((int)USA_FRA_GER("YES@: START@Button", "OUI@: START@Button", "JA@@: START@Button"), 0x60, 0xE0);
        menu_print((int)USA_FRA_GER("NO@@:", "NON@:", "NEIN@:"), 0x60, 0x100);
        menu_draw_button(pad_type == 2 ? 9 : USA_EUR(5, 4), 1, 0x88, 0xFC);
        menu_print((int)"Button", 0xA8, 0x100);
        MENU_CAPTION(D_800AF81C[a0]);
        break;

    case 0:
        menu_print((int)"Save OK !", 0x40, 0xA0);
        break;

    case 1:
        if (++title_save_timer >= 4) {
            if (save_check_card() != state)
                title_save_state = -1;
        }
        menu_print((int)"No Memory card.", 0x40, 0xA0);
        menu_print(title_save_msgs[3], 0x40, 0xC0);
        MENU_CAPTION(D_800AF81C[2]);
        break;

    case 0x63:
        break;

    default:
        title_save_poll_card();
        save_draw_status(title_save_state);
        break;
    }

    if (title_save_state >= 0) {
#ifdef REGION_EUROPE
        if (pad_pressed & 0x06000000)
#else
        if (pad_raw_pressed & 0x8F0)
#endif
            pad_pressed |= 0x8000000;
        menu_font = 0;
        menu_print((int)"PRESS ANY BUTTON", 0x60, 0x110);
    }

    if (title_save_state == -1) {
        if (pad_pressed & 0x2000000) {
            snd_play(1, 0x54, 0x54);
            title_save_state = -2;
        }
    }

    if (title_save_state == -4) {
        if (pad_pressed & 0x2000000) {
            snd_play(1, 0x54, 0x54);
            title_save_state = -3;
        }
        if (pad_pressed & 0x8000000)
            title_save_state = 0x63;
    }

    if (title_save_state == -5) {
#ifdef REGION_EUROPE
        if (pad_pressed & 0x0E000000) {
#else
        if (pad_raw_pressed & 0x8F0) {
#endif
            snd_play(1, 0x54, 0x54);
            title_save_state = -4;
            pad_pressed &= 0xF7FFFFFF;
        }
    }

    if (title_save_state != old)
        title_save_timer = 0;
}
#endif

/* The story screens' texts, their sections and the camera paths. */
#if defined(REGION_EUROPE)
int title_story_msgs_prologue[5] = {
    (int)"Communication mode : Level S\nOperation code : TC2012\nCommunication description :\n\n    A coup d'etat broke out in the military\n    corps' general area code NA-P2700'.\n",
    (int)"\n    They saw an opportunity during a time when\n    their leaders were away from the country\n    on a diplomatic mission.\n\n    After the forces occupied the center of\n    administration, they seized control of\n    important facilities in each district.\n\n    They are expanding their influence while\n    strengthening their fighting power.\n",
    (int)"\n    Their military capabilities include air and\n    sea forces. It has also been confirmed that\n    they are in possession of extra powerful\n    cruise missiles.\n\n    To respond to the rebel's forces, the military\n    corps' headquarters made a decision to use\n    the Special Tactical Fighter Squadron, \n    \"Scarface\" which consists of you,\n    my fellow pilots.\n",
    (int)"\n    We want you to go on this mission and\n    suppress the coup d'etat immediately.\n\n    You will receive all-out support from our\n    military corps, full information regarding\n    the rebels, full cooperation through our\n    intelligence division, and military supplies.\n",
    (int)"\n    The situation is tense,\n    and there is no time to waste.\n    Take on this mission immediately.\n    That is all.\n",
};
#elif defined(REGION_JPN1)
int title_story_msgs_prologue[6] = {
    (int)"Communication mode : Level S\nOperation code      : TC2012\nCommunication description   :\n\n    A coup d'etat broke out in the military\n    corps' general area code NA-P2700'.\n",
    (int)"\n    They saw an opportunity during a time when\n    their leaders were away from the country\n    on a diplomatic mission.\n\n    After the forces occupied the center of\n    administration, they seized control of\n    important facilities in each district.\n",
    (int)"\n    They are expanding their influence while\n    strengthening their fighting power.\n\n    Their military capabilities include air and\n    sea forces. It has also been confirmed that\n    they are in possession of extra powerful\n    cruise missiles.\n",
    (int)"\n    To respond to the rebel's forces, the military\n    corps' headquarters made a decision to use\n    the Special Tactical Fighter Squadron,\n    \"Scarface\" which consists of you,\n    my fellow pilots.\n",
    (int)"\n    We want you to go on this mission and\n    suppress the coup d'etat immediately.\n\n    You will receive all-out support from our\n    military corps, full information regarding\n    the rebels, full cooperation through our\n    intelligence division, and military supplies.\n",
    (int)"\n    The situation is tense,\n    and there is no time to waste.\n    Take on this mission immediately.\n    That is all.\n",
};
#elif defined(REGION_JPN)
int title_story_msgs_prologue[5] = {
    (int)"Communication mode : Level S\nOperation code      : TC2012\nCommunication description   :\n\n    A coup d'etat broke out in the military\n    corps' general area code NA-P2700.\n",
    (int)"\n    They saw an opportunity during a time when\n    leaders were away from the country\n    on a diplomatic mission.\n    \n    After the forces occupied the center of\n    administration, they seized control of\n    important facilities in each district.\n    \n    They are expanding their influence while\n    strengthening their fighting power.\n",
    (int)"\n    Their broad war powers include air and\n    sea forces. It is confirmed they possess\n    extra powerful cruise missiles.\n\n    To respond to the coup's forces, the military\n    corps' headquarters made a decision to use\n    the SpecialTactical Fighter Squadron, \n    \"Scarface\" which is formed of you,\n    my fellow pilots.\n",
    (int)"\n    We want you to go on this mission to\n    suppress this coup immediately.\n\n    You will receive all-out support from our\n    military corps, full information regarding\n    the military coup group, full cooperation\n    through our intelligence division,\n    and military supplies.\n",
    (int)"\n    The situation is tense,\n    and there is no time to waste. \n    Take on this mission immediately.\n    That is all.\n",
};
#else
int title_story_msgs_prologue[5] = {
    (int)"Communication mode : Level S\nOperation code      : TC2012\nCommunication description   :\n\n    A coup d'etat broke out in the military\n    corps' general area code NA-P2700'.\n",
    (int)"\n    They saw an opportunity during a time when\n    their leaders were away from the country\n    on a diplomatic mission.\n\n    After the forces occupied the center of\n    administration, they seized control of\n    important facilities in each district.\n\n    They are expanding their influence while\n    strengthening their fighting power.\n",
    (int)"\n    Their military capabilities include air and\n    sea forces. It has also been confirmed that\n    they are in possession of extra powerful\n    cruise missiles.\n\n    To respond to the rebel's forces, the military\n    corps' headquarters made a decision to use\n    the Special Tactical Fighter Squadron,\n    \"Scarface\" which consists of you,\n    my fellow pilots.\n",
    (int)"\n    We want you to go on this mission and\n    suppress the coup d'etat immediately.\n\n    You will receive all-out support from our\n    military corps, full information regarding\n    the rebels, full cooperation through our\n    intelligence division, and military supplies.\n",
    (int)"\n    The situation is tense,\n    and there is no time to waste.\n    Take on this mission immediately.\n    That is all.\n",
};
#endif
#if defined(REGION_JAPAN)
unsigned int D_800AF214[27] = {
    (int)"\222\312\220M\203\202\201[\203h\201F\203\214\203x\203\213\202r",
    (int)"\215\354\220\355\203R\201[\203h\201F\202s\202b\202Q\202O\202P\202Q",
    (int)"\222\312\220M\223\340\227e\201@\201F\223\235\215\207\214R\223\235\212\207\203G\203\212\203A\203R\201[\203h",
    (int)"\202m\202`\201|\202o\202Q\202V\202O\202O\202\311\202\250\202\242\202\304",
    (int)"\214R\216\226\203N\201[\203f\203^\201[\202\252\224\255\220\266\202\265\202\275\201B",
    (int)"\216\361\224]\220w\202\252\212O\214\360\214\360\217\302\202\314\202\275\202\337",
    (int)"\226{\215\221\202\360\227\243\202\352\202\275\214\204\202\360\223\313\202\253\201A",
    (int)"\203N\201[\203f\203^\201[\214R\202\315\215s\220\255\222\206\220\225\202\360\220\350\213\222\202\314\214\343\201A",
    (int)"\212e\222n\202\314\217d\227v\216{\220\335\202\360\220\247\210\263\201A",
    (int)"\220\355\227\315\213\255\211\273\202\360\215s\202\310\202\242\202\310\202\252\202\347",
    (int)"\202\273\202\314\220\250\227\315\224\315\210\315\202\360\212g\221\345\202\265\202\302\202\302\202\240\202\351\201B",
    (int)"\202\273\202\314\220\355\227\315\202\315\215q\213\363\201A\212C\217\343\225\272\227\315\202\306\202\340\202\311\221\275\220\224\201B",
    (int)"\220\355\227\252\225\272\212\355\202\305\202\240\202\351\221\345\214^\217\204\215q\203~\203T\203C\203\213\202\314",
    (int)"\225\333\227L\202\340\212m\224F\202\263\202\352\202\304\202\242\202\351\201B",
    (int)"\202\261\202\352\202\311\221\316\202\265\223\235\215\207\214R\226{\225\224\202\315\201A",
    (int)"\217\224\214N\202\347\227b\225\272\225\224\221\340\202\311\202\346\202\350\225\322\220\254\202\263\202\352\202\351",
    (int)"\223\301\216\352\220\355\217p\220\355\223\254\224\362\215s\221\340\201u\203X\203J\201[\203t\203F\203C\203X\201v",
    (int)"\202\314\217o\214\202\202\360\214\210\222\350\202\265\202\275\201B",
    (int)"\222\274\202\277\202\311\203N\201[\203f\203^\201[\214R\222\301\210\263\202\314\224C\202\311",
    (int)"\202\302\202\242\202\304\202\340\202\347\202\242\202\275\202\242\201B",
    (int)"\202\310\202\250\201A\217\224\214N\202\326\202\314\220\355\227\315\202\314\213\237\213\213\225\300\202\321\202\311",
    (int)"\203N\201[\203f\203^\201[\214R\202\311\212\326\202\267\202\351\217\356\225\361\222\361\213\237\202\315",
    (int)"\223\235\215\207\214R\226{\225\224\213y\202\321\217\356\225\361\225\224\202\252",
    (int)"\221S\226\312\223I\202\311\216x\211\207\202\267\202\351\201B",
    (int)"\216\226\221\324\202\315\213\331\224\227\202\265\202\304\202\250\202\350\201A",
    (int)"\202\340\202\315\202\342\210\352\215\217\202\314\227P\227\\\202\340\213\226\202\263\202\352\202\310\202\242\201B",
    (int)"\221\254\202\342\202\251\202\311\215\354\220\355\202\360\220\213\215s\202\271\202\346\201B\210\310\217\343\201B",
};
#endif
#if defined(REGION_FRA)
char *D_800AF8B0[14] = {
    "Mode de communication : Niveau S\nCode de l'op\351ration : TC2012\nDescription du message :",
    "Un coup d'\311tat a \351clat\351 dans le secteur \ng\351n\351ral de l'arm\351e, code NA-P2700'. ",
    "Les militaires ont profit\351 de l'absence \nde leurs chefs, partis en mission \ndiplomatique, ",
    "pour occuper l'administration centrale et \nprendre le contr\364le d'importantes \ninstallations dans les diff\351rentes r\351gions. ",
    "Leur action prend de plus en plus \nd'importance et leur force de combat \ns'intensifie. ",
    "Outre leur puissance a\351rienne et navale, ",
    "il nous a \351t\351 confirm\351 qu'ils sont en \npossession de missiles de croisi\350re \nextr\352mement efficaces. ",
    "Amis pilotes, le quartier g\351n\351ral militaire \na d\351cid\351 de vous confier, ",
    "\340 vous, Escadron sp\351cial de bombardiers \nstrat\351giques, \253Scarface\273 ', \nle soin de contrer ces forces rebelles. ",
    "Nous voulons que vous vous chargiez de \ncette mission et que vous mettiez tout \nde suite un terme \340 ce coup d'\311tat. ",
    "Vous recevrez toute l'aide militaire \nn\351cessaire, vous serez inform\351s de \nce que nous savons sur les rebelles, ",
    "notre service de renseignements se \nmettra \340 votre disposition et nous vous \nfournirons le mat\351riel militaire requis. ",
    "La situation est difficile et il n'y \na pas de temps \340 perdre. ",
    "Prenez imm\351diatement les commandes.\nCe sera tout.",
}; /* captions of the prologue */
#elif defined(REGION_GER)
char *D_800AF8B0[15] = {
    "Kommunikationsmodus: Stufe S\nOperations-Code\t: TC2012\nKommunikationsbeschreibung:",
    "Im allgemeinen milit\344rischen Gebietscode \nNA-P2700' ist ein Staatsstreich \nausgebrochen.",
    "Die Rebellen haben ihre Chance \ngenutzt, als sich die F\374hrer fern ihres \nLandes auf diplomatischer Mission befanden. ",
    "Nachdem die Aufst\344ndler die zentrale \nVerwaltung besetzt hatten,",
    "haben sie sich der wichtigen Einrichtungen \nin den einzelnen Bezirken bem\344chtigt.",
    "Sie weiten derzeit ihr Einflu\337gebiet aus\nund verbessern gleichzeitig ihre \nKampfst\344rke. ",
    "Sie verf\374gen sowohl \374ber Luft- als auch \n\374ber Seestreitkr\344fte. ",
    "Best\344tigten Angaben zufolge besitzen sie \nextrem wirkungsvolle Marschflugk\366rper. ",
    "Als Antwort auf die Aggression hat das \nmilit\344rische Hauptquartier beschlossen, ",
    "die spezialtaktische J\344gerstaffel (Special \nTactical Fighter Squadron)' 'Scarface'' \neinzusetzen, zu der auch Sie geh\366ren.",
    "Sie sollen auf diese Mission gehen und \nden Staatsstreich umgehend niederschlagen.",
    "Sie erhalten uneingeschr\344nkte Unterst\374tzung \nvon unseren Milit\344rkr\344ften, ",
    "umfassende Informationen bez\374glich der \nRebellen, volle Kooperation durch unseren \nNachrichtendienst und Waffenversorgung.",
    "Die Situation ist kritisch, und es ist \nkeine Zeit zu verlieren.",
    "Starten Sie diese Mission auf der Stelle.\nDas ist alles.",
}; /* captions of the prologue */
#endif
#if defined(REGION_EUROPE)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_msgs_ending[2] __attribute__((section(".data"))) = {
    (int)"Communication mode : Level S\nOperation code      : TC2012F\nCommunication description    :\n\n    The operation to suppress the military coup\n    was successful due to the attack\n    on the enemy's headquarters'.\n",
    (int)"\n    However, the city suffered great damage\n    from the enemy's heavy missile attack,\n    and we incurred many losses, losing half\n    of our invading forces.\n\n    Record  : The military corps'\n@@@@@@@@@@@@@@@@@@@intelligence division.\n",
};
#elif defined(REGION_JPN)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_msgs_ending[2] __attribute__((section(".data"))) = {
    (int)"Communication mode : Level S\nOperation code      : TC2012F\nCommunication description    :\n\n    The operation to suppress the military coup\n    was successful due to the attack\n    on the enemy's headquarters'.\n",
    (int)"\n    However, the city suffered great damage\n    by the enemy's heavy missile attack,\n    and we lost half of our forces who had\n    invaded the city.\n\n    Record  : The military corps'\n                                       intelligence division.\n",
};
#else
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_msgs_ending[2] __attribute__((section(".data"))) = {
    (int)"Communication mode : Level S\nOperation code      : TC2012F\nCommunication description    :\n\n    The operation to suppress the military coup\n    was successful due to the attack\n    on the enemy's headquarters'.\n",
    (int)"\n    However, the city suffered great damage\n    from the enemy's heavy missile attack,\n    and we incurred many losses, losing half\n    of our invading forces.\n\n    Record  : The military corps'\n                                       intelligence division.\n",
};
#endif
#if defined(REGION_JAPAN)
unsigned int D_800AF288[11] = {
    (int)"\222\312\220M\203\202\201[\203h\201F\203\214\203x\203\213\202r",
    (int)"\215\354\220\355\203R\201[\203h\201F\202s\202b\202Q\202O\202P\202Q\202e",
    (int)"\222\312\220M\223\340\227e\201@\201F\223G\216i\227\337\225\224\215U\214\202\202\311\202\346\202\350",
    (int)"\203N\201[\203f\203^\201[\214R\202\314\222\301\210\263\215\354\220\355\202\315\220\254\214\367\202\265\202\275\201B",
    (int)"\202\265\202\251\202\265\201A\223G\220\366\220\205\212\315\202\251\202\347\224\255\216\313\202\263\202\352\202\275",
    (int)"\221\345\214^\217\204\215q\203~\203T\203C\203\213\202\314\222\274\214\202\202\311\202\346\202\350",
    (int)"\223s\216s\225\224\202\315\211\363\226\305\201A",
    (int)"\221\275\221\345\202\310\224\355\212Q\202\360\217o\202\267\202\306\202\306\202\340\202\311\201A",
    (int)"\223s\216s\216\374\225\323\202\311\220N\215U\202\265\202\304\202\242\202\275\211\344\202\252\214R\202\340",
    (int)"\202\273\202\314\220\355\227\315\202\314\224\274\220\224\202\360\216\270\202\301\202\275\201B",
    (int)"\213L\230^\201@\201@\201@\201F\223\235\215\207\214R\217\356\225\361\225\224",
};
#endif
#if defined(REGION_FRA)
char *D_800AF8F0[6] = {
    "Mode de communication : Niveau S\nCode de l'op\351ration\t: TC2012F\nDescription du message :",
    "L'op\351ration visant \340 mettre un terme au \ncoup d'\311tat militaire a \351t\351 un v\351ritable ",
    "succ\350s gr\342ce \340 l'attaque lanc\351e contre \nle quartier g\351n\351ral de l'ennemi. ",
    "La ville cependant a \351t\351 s\351v\350rement \ntouch\351e lorsque l'ennemi a d\351ploy\351 en \nforce ses missiles. ",
    "Nous avons subi beaucoup de pertes, \nla moiti\351 de nos forces de combat ont p\351ri. ",
    "Source : service de renseignements \n@@@@de l'arm\351e.",
}; /* and of the ending */
#elif defined(REGION_GER)
char *D_800AF8F0[7] = {
    "Kommunikationsmodus: Stufe S\nOperations-Code\t: TC2012F\nKommunikationsbeschreibung:\t",
    "Die Operation zur Niederschlagung des \nStaatsstreichs war erfolgreich. ",
    "Ma\337geblich dabei war der Angriff auf \ndas feindliche Hauptquartier.",
    "Die Stadt hat jedoch durch die schweren \nRaketenangriffe des Feindes schweren \nSchaden erlitten, ",
    "und wir haben zahlreiche Verluste zu \nmelden. ",
    "Die H\344lfte unserer Invasionskr\344fte ist \nin der Schlacht zur\374ckgeblieben.",
    "Aufzeichnung: Der milit\344rische \n@@@@@@Nachrichtendienst.",
}; /* and of the ending */
#endif
#if defined(REGION_EUR)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x17110A04, 0x1B };
#elif defined(REGION_FRA)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x0C090502, 0xE };
#elif defined(REGION_GER)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x0D0A0602, 0xF };
#elif defined(REGION_JPN1)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x120E0905, 0x1B18 };
#else
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x18120B05, 0x1B };
#endif
#if defined(REGION_EUR)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_ending[1] __attribute__((section(".data"))) = { 0xB05 };
#elif defined(REGION_FRA)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_ending[1] __attribute__((section(".data"))) = { 0x603 };
#elif defined(REGION_GER)
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_ending[1] __attribute__((section(".data"))) = { 0x703 };
#else
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_ending[1] __attribute__((section(".data"))) = { 0xB04 };
#endif
int title_cam_rolls[9] = { -432, -367, -218, -68 };
int title_cam_seg_lens[9] = {
    0xA, 0x14, 0x28, 0x50, 0x2D0, 0x2D0, 0x2D0, 0x2D0,
    0x2D0,
};
int title_cam_eye_prologue[36] = {
    0x2AE, -270, 0x149, 0, 0x205, -258, 0x125, 0,
    0x12F, -246, 0xEA, 0, -7, -283, -62, 0,
    0xF8, -512, -823, 0, 0x28C, -512, -652, 0,
    0x28C, -512, 0x28C, 0, -652, -512, 0x28C, 0,
    0xF8, -512, -823,
};
int title_cam_at_prologue[54] = {
    0x31F, 0, 0x40B, 0, 0x307, -200, 0x40B, 0,
    0x2D4, -544, 0x40A, 0, 0x2A1, -545, 0x40A, 0,
    0x28C, -545, 0x40A, 0, -652, -542, 0x28C, 0,
    -652, -542, -652, 0, 0x28C, -542, -652, 0,
    0x28C, -545, 0x40A, 0, -432, -367, -218, -68,
    0, 0, 0, 0, 0, 0xA, 0x14, 0x28,
    0x50, 0x2D0, 0x2D0, 0x2D0, 0x2D0, 0x2D0,
};
int title_cam_eye_ending[36] = {
    0x2AE, -270, 0x149, 0, 0x205, -258, 0x125, 0,
    0x12F, -246, 0xEA, 0, -7, -283, -62, 0,
    0xF8, -512, -823, 0, 0x28C, -512, -652, 0,
    0x28C, -512, 0x28C, 0, -652, -512, 0x28C, 0,
    0xF8, -512, -823,
};
int title_cam_at_ending[36] = {
    0x31F, 0, 0x40B, 0, 0x307, -200, 0x40B, 0,
    0x2D4, -544, 0x40A, 0, 0x2A1, -545, 0x40A, 0,
    0x28C, -545, 0x40A, 0, -652, -542, 0x28C, 0,
    -652, -542, -652, 0, 0x28C, -542, -652, 0,
    0x28C, -545, 0x40A,
};

/* After four frames in a state, checks the card and goes to state 1 (no
   card) if save_check_card says so. */
void title_save_poll_card(void) { int r; if (++title_save_timer >= 4) { r = save_check_card(); if (r == 1) title_save_state = r; } }

/* Ending screen (title_screen 6, after the last mission): plays the ending
   text over the camera path, then returns to the top menu. Steps
   title_ending_state, starting it when title_screen_new is 1.
   Returns nothing but is not void: with void the last branch's delay slot
   is filled. Japan loads the option captions' glyphs anew at the end. */
int title_ending_update(void) {
    if (title_screen_new == 1) {
        title_story_init(1);
        title_screen_new = 0;
        title_ending_state = 1;
        menu_title = -1;
    }
    if (title_ending_state == 1) {
        title_ending_state = title_story_frame(1);
    } else if (title_ending_state == 0) {
        title_ending_state = -1;
#ifdef REGION_JAPAN
        caption_glyphs_clear();
        opt_load_captions();
#endif
        title_cursor = 1;
        title_wipe = 2;
    }
    if (title_wipe == 3) {
        title_screen = 0;
        title_screen_new = 1;
    }
}

/* Sets up a text-and-camera sequence, 0 the new-game prologue, 1 the ending:
   its text, its camera path and its music stream. */
void title_story_init(int a) {
    title_story_text_init(a);
    title_story_cam_init(a);
    cdq_stream_ctl(0, 0xB40, 0x100);
    if (a == 0) {
        cdq_stream_ctl(1, 0, 1);
    } else if (a == 1) {
        cdq_stream_ctl(1, 0, 2);
    }
}

/* One frame of the sequence: camera and models, then the text; 0 when done. */
int title_story_frame(int a) { return title_story_text_draw(a, title_story_cam_step(a)); }

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the story screen's captions: the first 0xB,
   or 0x1B when a is 0. */
void title_story_load_captions(int a)
{
    int i, n;

    n = 0xB;
    if (a == 0)
        n = 0x1B;
    for (i = 0; i < n; i++)
        caption_glyphs_load(title_story_captions[i]);
}
#endif

/* Selects the sequence's text: message pointers (title_story_msgs), seconds per
   message and total length; prologue (0) or ending (1); France and Germany
   also copy that sequence's captions to title_story_captions. Sets up two
   draw modes. */
#ifdef REGION_JAPAN
INCLUDE_REGION_ASM("asm/jpn1/dat00/nonmatchings/title_screens", title_story_text_init);
#else
void title_story_text_init(int a) {
    int i = 0;
    title_story_frames = 0;
    title_story_tick = 0;
    title_story_chars = 0;
    title_story_line = 0;
    if (a == 0) {
        title_story_len = USA_FRA_GER(0x1B, 0xE, 0xF);
        title_story_secs = title_story_secs_prologue;
        do {
            title_story_msgs[i] = title_story_msgs_prologue[i];
            i++;
        } while (i < 5);
#ifdef REGION_FRA_GER
        i = 0;
        do {
            title_story_captions[i] = D_800AF8B0[i];
            i++;
        } while (i < USA_FRA_GER(0, 0xE, 0xF));
#endif
    } else {
        title_story_len = USA_FRA_GER(0xB, 6, 7);
        title_story_secs = title_story_secs_ending;
        do {
            title_story_msgs[i] = title_story_msgs_ending[i];
            i++;
        } while (i < 2);
#ifdef REGION_FRA_GER
        i = 0;
        do {
            title_story_captions[i] = D_800AF8F0[i];
            i++;
        } while (i < USA_FRA_GER(0, 6, 7));
#endif
    }
    SetDrawMode((DR_MODE *)((int)D_800BD220), 0, 1, 0x40, 0);
    SetDrawMode((DR_MODE *)((int)(D_800BD220 + 0xC)), 0, 1, 0x40, 0);
}
#endif

/* Fade tile and text step: links a full-screen or panel TILE and the draw
 * mode into the ordering table, then steps the scrolling message string;
 * returns 0 once the message has finished and the state was advanced. */
int title_story_text_draw(int a0, int a1)
{
    int t1;
    int s1;
    int addr;
    TILE *t;
    u32 *tp;
    u32 *ot2;
    int v;
    int c;

    t1 = a1;

    if (a0 == 0)
        s1 = NTSC_PAL(4500, 3750) / title_story_len;
    else
        s1 = 1000 / title_story_len;

    addr = *(int *)(disp_buf * 4 + D_800B8008 + 0x178);
    tp = (u32 *)(addr + 0xC);

    if (a0 == 1 || t1 >= 4) {
        t = (TILE *)(menu_tile_prims[disp_buf] + menu_tile_count);
        t->tag.code |= 2;

        if (a0 == 0) {
            t->x0 = 0x10;
            t->y0 = 0x20;
            t->w = 0x120;
            t->h = 0x138;
            t->tag.r0 = 0x30;
            t->tag.g0 = 0x40;
            t->tag.b0 = 0x30;
        } else {
            t->w = 0x140;
            t->x0 = 0;
            t->y0 = 0;
            t->h = 0x1E0;

            v = (frame_counter & 0x1F) << 3;
            if (v > 0x80)
                v = 0x100 - v;

            t->tag.r0 = 0;
            t->tag.b0 = v + 0x20;
            t->tag.g0 = v + 0x20;
        }

        setaddr(t, getaddr(tp));
        /* FAKE(expr): the second half of addPrim through a plain word, not P_TAG */
        *tp = (*tp & 0xFF000000) | ((u32)t & 0xFFFFFF);
        menu_tile_count = menu_tile_count + 1;
        v = (int)D_800BD220;
        ot2 = (u32 *)(disp_buf * 12 + v);
        addPrim(tp, ot2);

        if (t1 >= 4) {
            menu_font = 1;
            menu_font_prop = 1;
            menu_font_clut = 0;

            if (title_story_line == USA_JPN_JPN1(5, 5, 6)) {
                menu_print(title_story_msgs[USA_JPN_JPN1(4, 4, 5)], 0x14, 0x30);
            } else {
                if (menu_print_typed(title_story_msgs[title_story_line], 0x14, 0x30,
                                  title_story_chars) == 0) {
                    if ((frame_counter & 1) == 0) {
                        title_story_chars = title_story_chars + 1;
                        if (*(u8 *)(title_story_msgs[title_story_line] + title_story_chars)
                            != 0x20)
                            snd_play(6, 0x54, 0x54);
                    }
                }
            }

            c = *((u8 *)title_story_secs + title_story_line);

            if (title_story_tick == c) {
                if (title_story_frames == 0) {
                    title_story_line = title_story_line + 1;
                    title_story_chars = 0;
                }
            }

            MENU_CAPTION(title_story_captions[title_story_tick]);

            title_story_frames = title_story_frames + 1;

            if (title_story_frames == s1) {
                title_story_frames = 0;
                title_story_tick = title_story_tick + 1;
            }

            if (title_story_tick >= title_story_len) {
                if (cdq_get_stream_index() != -1)
                    cdq_stream_ctl(2, 0, 0);
                return 0;
            }
        }
    }

    if (pad_held & 0x08000000) {
        if (!(pad_pressed & 0x06000000))
            return 1;
        if (cdq_get_stream_index() != -1)
            cdq_stream_ctl(2, 0, 0);
        return 0;
    }
    return 1;
}

/* Points the camera at the sequence's eye, look-at and roll paths and loads
   the first segment. */
void title_story_cam_init(int a)
{
    title_cam_t = 0;
    title_cam_seg = 0;

    if (a == 0) {
        title_cam_seg_len = title_cam_seg_lens;
        title_cam_roll_path = title_cam_rolls;
        title_cam_eye_path = title_cam_eye_prologue;
        title_cam_at_path = title_cam_at_prologue;
    } else {
        title_cam_seg_len = title_cam_seg_lens;
        title_cam_roll_path = title_cam_rolls;
        title_cam_eye_path = title_cam_eye_ending;
        title_cam_at_path = title_cam_at_ending;
    }

    D_800BC5A8 = *(V16 *)title_cam_eye_path;
    D_800BC5CC = *(V16 *)title_cam_at_path;

    title_cam_roll0 = title_cam_roll_path[0];

    *(V16 *)D_800BC5B8 = *(V16 *)(title_cam_eye_path + 4);
    *(V16 *)D_800BC5DC = *(V16 *)(title_cam_at_path + 4);

    title_cam_roll1 = title_cam_roll_path[1];
}

/* Moves the camera one frame along the current path segment (looping
   segments 4-7), sets the view and draws the eleven models; returns the
   segment number. */
int title_story_cam_step(int unused)
{
    VECTOR tmp0;
    VECTOR tmp1;
    int n;
    int i;

    n = title_cam_seg_len[title_cam_seg];
    tmp0 = vec_lerp((VECTOR *)&D_800BC5A8, (VECTOR *)((char *)&D_800BC5A8 + 0x10), title_cam_t, n);
    cam_view.eye = tmp0;
    tmp1 = vec_lerp((VECTOR *)((char *)&D_800BC5A8 + 0x24), (VECTOR *)((char *)&D_800BC5A8 + 0x34), title_cam_t, n);
    cam_view.at = tmp1;

    cam_view.roll = (title_cam_roll1 - title_cam_roll0) * title_cam_t / n + title_cam_roll0;
    if (++title_cam_t == n) {
        title_cam_t = 0;
        if (++title_cam_seg == 8)
            title_cam_seg = 4;
        *(V16 *)((char *)&D_800BC5A8 + 0x00) = ((V16 *)title_cam_eye_path)[title_cam_seg];
        *(V16 *)((char *)&D_800BC5A8 + 0x24) = ((V16 *)title_cam_at_path)[title_cam_seg];
        *(V16 *)((char *)&D_800BC5A8 + 0x10) = ((V16 *)title_cam_eye_path)[title_cam_seg + 1];
        *(V16 *)((char *)&D_800BC5A8 + 0x34) = ((V16 *)title_cam_at_path)[title_cam_seg + 1];
        title_cam_roll0 = title_cam_roll_path[title_cam_seg];
        title_cam_roll1 = title_cam_roll_path[title_cam_seg + 1];
    }

    SetGeomOffset(0xA0, 0xF0);
    SetGeomScreen(0xA0);
    cam_apply(&cam_view, (int)&cam_view.eye);
    for (i = 0; i < 11; i++)
        mmdl_render_ft(D_800B81A4[i]);
    SetGeomScreen(0x180);
    return title_cam_seg;
}

/* Top menu set-up: cursor on the first entry unless one is chosen. */
void title_top_init(void) {
    if (title_cursor == 0) {
        title_cursor = 1;
    }
    D_800B8178 = 0x50;
    D_800B8180 = 0x160;
}

/* Top menu frame: idle timer (0x4B0 frames, then state 5 or a restart),
   three option panels with the selected one bright, and a pulsing highlight
   box over the selection; confirm closes the wipe and opens title_cursor's
   screen. */
int title_top_update(void)
{
    int i;
    unsigned char *p;
    int c;
    int x0;
    int x1;
    int y1;

    if (title_screen_new == 1) {
        title_top_init();
        title_screen_new = 0;
        return;
    }
    if (pad_pressed != 0)
        title_idle_timer = 0;
    if (++title_idle_timer == 0x4B0) {
        GameState *base = game_state;
        int v = base->demo_count;
        if (!(base->demo_count & 1)) {
            base->demo_count = v + 1;
            title_idle_timer = 0;
            sys_mode_done = 1;
            sys_next_mode = 5;
        } else {
            v++;
            base->demo_count = v;
            if (v == 0x10)
                base->demo_count = 0;
            if (cdq_get_stream_index() != -1)
                cdq_stream_ctl(2, 0, 0);
            game_state->ending = 0;
            sys_exec_load_and_run();
        }
    }
    if (title_draw() > 0) {
        for (i = 0; i < 3; i++) {
            p = (unsigned char *)title_label_prims[disp_buf] + i * 0x28;
            if (title_cursor == i + 1) {
                p[4] = 0x80;
                p[5] = 0x80;
                p[6] = 0x80;
            } else {
                p[4] = 0x40;
                p[5] = 0x40;
                p[6] = 0x40;
            }
            addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1, p);
        }
        p = (unsigned char *)title_label_prims[disp_buf] + 0x78;
        {
            int t = (frame_counter * 2) & 0xFF;
            c = t + 0x10;
        }
        if (c > 0x80 && c < 0xA0)
            c = 0x80;
        else if (c >= 0xA0)
            c = 0x11F - c;
        p[4] = c;
        p[5] = c;
        p[6] = c;
        if (title_cursor == 1) {
            y1 = 0x18;
            x1 = USA_FRG(0x4F, 0x6F);
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            x0 = USA_JPN_JPN1(USA_FRG(0x78, 0x68), 0x78, 0x7A);
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = 0x140;
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = USA_JPN_JPN1(USA_FRG(0xC8, 0xD8), 0xC8, 0xCA);
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x158;
            p[0xC] = 0;
            p[0x1C] = 0;
        } else if (title_cursor == 2) {
            x0 = USA_FRG(0x50, 0x70);
            y1 = 0x18;
            x1 = USA_FRG(0x9F, 0xAF);
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            p[0xC] = x0;
            p[0x1C] = x0;
            x0 = USA_JPN_JPN1(USA_FRG(0x78, 0x80), 0x78, 0x7A);
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = 0x158;
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = USA_JPN_JPN1(USA_FRG(0xC8, 0xC0), 0xC8, 0xCA);
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x170;
        } else if (title_cursor == 3) {
            x0 = USA_FRG(0xA0, 0xB0);
            y1 = 0x18;
            x1 = 0xEF;
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            p[0xC] = x0;
            p[0x1C] = x0;
            x0 = USA_FRG(0x78, 0x80);
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = USA_JPN_JPN1(0x16F, 0x16F, 0x171);
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = USA_FRG(0xC8, 0xC0);
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = USA_JPN_JPN1(0x187, 0x187, 0x189);
        } else {
            x0 = 0x140;
            y1 = 1;
            p[0x14] = y1;
            p[0x1D] = y1;
            p[0x24] = y1;
            p[0x25] = y1;
            y1 = 0x1E0;
            x1 = 0x141;
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x1E1;
            p[0xC] = 0;
            p[0xD] = 0;
            p[0x15] = 0;
            p[0x1C] = 0;
        }
        *(short *)(p + 0x08) = x0;
        *(short *)(p + 0x10) = x1;
        *(short *)(p + 0x18) = x0;
        *(short *)(p + 0x1A) = y1;
        *(short *)(p + 0x20) = x1;
        do { /* FAKE(block): kept from the matched draft; purpose unknown; the plain statement without it does not match */
        } while (0);
        *(short *)(p + 0x22) = y1;
        addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 1, p);
    }
    menu_font = 1;
    menu_font_clut = 6;
    menu_font_prop = 1;
    if (title_wipe == 0) {
        if (pad_pressed & 0x400000) {
            snd_play(0, 0x54, 0x54);
            if (++title_cursor >= 4)
                title_cursor = 1;
        } else if (pad_pressed & 0x200000) {
            title_cursor--;
            snd_play(0, 0x54, 0x54);
            if (title_cursor == 0)
                title_cursor = 3;
        }
    }
    if (pad_pressed & 0x6000000) {
        title_wipe = 2;
        snd_play(1, 0x54, 0x54);
    }
    if (title_wipe == 3) {
        title_screen_new = 1;
        title_screen = title_cursor;
    }
}

/* Shrinks the draw area to the screen centre over ten frames; sets
   title_wipe to 3 when it is closed. */
int title_wipe_close(void)
{
    u32 *ot;
    u8 c;

    if (title_wipe_rect.x < 0xA0)
        title_wipe_rect.x += 0x10;
    if (title_wipe_rect.y < 0xF0)
        title_wipe_rect.y += 0x18;
    if (title_wipe_rect.w > 0)
        title_wipe_rect.w -= 0x20;
    if (title_wipe_rect.h > 0)
        title_wipe_rect.h -= 0x30;

    ot = (u32 *)title_wipe_area;
    SetDrawArea((DR_AREA *)ot, &title_wipe_rect);

    addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 2, (DR_AREA *)ot);

    c = *(u8 *)&title_wipe_count - 1;
    *(u8 *)&title_wipe_count = c;
    if (c == 0) {
        title_wipe = 3;
        *(u8 *)&title_wipe_count = 10;
        return 0;
    }
    return c;
}

/* Grows the draw area back to the full screen over ten frames; sets
   title_wipe to 0 when it is open. */
int title_wipe_open(void)
{
    u32 *p;
    unsigned char c;

    if (title_wipe_rect.x > 0)
        title_wipe_rect.x -= 0x10;
    if (title_wipe_rect.y > 0)
        title_wipe_rect.y -= 0x18;
    if (title_wipe_rect.w < 0x140)
        title_wipe_rect.w += 0x20;
    if (title_wipe_rect.h < 0x1E0)
        title_wipe_rect.h += 0x30;

    p = (u32 *)title_wipe_area;
    SetDrawArea((DR_AREA *)p, &title_wipe_rect);

    addPrim(*(u32 **)(disp_buf * 4 + D_800B8008 + 0x178) + 2, (DR_AREA *)p);

    c = title_wipe_count - 1;
    title_wipe_count = c;
    if (c == 0) {
        title_wipe = 0;
        title_wipe_count = 10;
        return 0;
    }
    return c;
}

#ifdef REGION_JAPAN
/* Japan: calls the empty func_80073E64 with 0. */
void title_screen5_init(void) { func_80073E64(0); }
#else
// Empty set-up of title_screen 5; that screen's role is unknown.
void title_screen5_init(void) {
}
#endif

// title_screen 5: "PRESS ANY BUTTON", then state 5 or the top menu; nothing found that selects screen 5.
void title_screen5_update(void)
{
    unsigned char state;

    if (title_screen_new == 1) {
        title_screen_new = 0;
        title_screen5_init();
    }

    state = title_wipe;
    menu_title = -1;
    if (state == 0) {
        if (pad_pressed != 0) {
            title_cursor = 1;
            snd_play(2, 0x54, 0x54);
            title_wipe = 2;
        }
    }

    if (title_wipe == 3) {
        title_goto_top();
    } else {
        menu_print((int)"PRESS ANY BUTTON", 0xB4, 0x140);
        sys_mode_done = 1;
        sys_next_mode = 5;
    }
}

/* Japan links title_goto_top (5AF00.c in USA) here, and an empty function
   after it. */
#ifdef REGION_JAPAN
void title_goto_top(void) { title_screen_new = 1; title_screen = 0; func_80073E64(1); }

/* Japan: empty; title_screen5_init passes 0, title_goto_top 1. */
void func_80073E64(int a) { }
#endif
