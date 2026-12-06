#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define W game_state
#define SYS save_sys_rec

#ifdef REGION_USA /* REGION(data): defined for USA only; the other releases differ here and keep the range as assembly */
/* title_screens's .data, 0x800AD5E0-0x800AD93C. */
extern char D_800B7204[];
extern char D_800B720C[];
extern char D_800B7214[];
extern char D_800B721C[];
extern char title_str_accessing_card[];
extern char title_str_do_not_turn_off[];
extern char title_str_ending_0[];
extern char title_str_ending_1[];
extern char title_str_insert_card[];
extern char title_str_insert_card_slot1[];
extern char title_str_label_continue[];
extern char title_str_label_free_mission[];
extern char title_str_label_new_game[];
extern char title_str_no_file[];
extern char title_str_prologue_0[];
extern char title_str_prologue_1[];
extern char title_str_prologue_2[];
extern char title_str_prologue_3[];
extern char title_str_prologue_4[];
extern char title_str_save_best_time[];
extern char title_str_save_clear_data[];
extern char title_str_with_ac2_data[];
char *title_game_labels[3] = {
    title_str_label_continue,
    title_str_label_new_game,
    title_str_label_free_mission,
};
char *title_level_labels[3] = { D_800B7214, D_800B720C, D_800B7204 };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
char *title_aircraft_labels[2] __attribute__((section(".data"))) = { D_800B720C, D_800B721C };
unsigned char title_free_desc_x[36] = {
    0x89, 0x79, 0x77, 0x7C, 0x75, 0x61, 0x62, 0x76,
    0x6D, 0x7A, 0x6F, 0x78, 0x85, 0, 0x85, 0x69,
    0x79, 0, 0x7D, 0, 0x67, 0x71, 0x7E, 0x82,
    0x6D, 0x78, 0x84, 0x82, 0x67, 0x7E, 0x87, 0x76,
    0x69,
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_save_msg_busy[1] __attribute__((section(".data"))) = { (int)title_str_accessing_card };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_save_msg_ask_free[1] __attribute__((section(".data"))) = { (int)title_str_save_best_time };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_save_msg_ask_rank[1] __attribute__((section(".data"))) = { (int)title_str_save_clear_data };
int title_save_msg_no_card[4] = {
    (int)title_str_insert_card_slot1,
    (int)title_str_no_file,
    (int)title_str_insert_card,
    (int)title_str_with_ac2_data,
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_save_msg_busy2[1] __attribute__((section(".data"))) = { (int)title_str_do_not_turn_off };
int title_story_msgs_prologue[5] = {
    (int)title_str_prologue_0,
    (int)title_str_prologue_1,
    (int)title_str_prologue_2,
    (int)title_str_prologue_3,
    (int)title_str_prologue_4,
};
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_msgs_ending[2] __attribute__((section(".data"))) = { (int)title_str_ending_0, (int)title_str_ending_1 };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_prologue[2] __attribute__((section(".data"))) = { 0x18120B05, 0x1B };
/* FAKE(section): small object retail has in .data, reached with lui; cc1 -G8 would put it in .sdata */
int title_story_secs_ending[1] __attribute__((section(".data"))) = { 0xB04 };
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
#else
extern char *title_game_labels[];
extern char *title_level_labels[];
extern char *title_aircraft_labels[];
extern unsigned char title_free_desc_x[];
extern int title_save_msg_busy[];
extern int title_save_msg_ask_free[];
extern int title_save_msg_ask_rank[];
extern int title_save_msg_no_card[];
extern int title_save_msg_busy2[];
extern int title_story_msgs_prologue[];
extern int title_story_msgs_ending[];
extern int title_story_secs_prologue[];
extern int title_story_secs_ending[];
extern int title_cam_rolls[];
extern int title_cam_seg_lens[];
extern int title_cam_eye_prologue[];
extern int title_cam_at_prologue[];
extern int title_cam_eye_ending[];
extern int title_cam_at_ending[];
#endif

/* title_screens's uninitialised data: commons, which the linker places. */
int *title_story_secs;
int title_story_line;
int title_story_chars;
int title_story_tick;
int title_story_frames;
int title_story_len;
int title_cam_t;
int title_cam_seg;
int *title_cam_eye_path;
int *title_cam_at_path;
int *title_cam_seg_len;
int *title_cam_roll_path;
int title_cam_roll0;
int title_cam_roll1;
unsigned char title_game_avail[3];
int title_rank_state;
int title_save_state;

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
        menu_print((int)title_str_free_mission, 0x20, 0x20);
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
            MENU_CAPTION(D_800AF834);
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
        menu_print((int)title_str_free_mission, 0x20, 0x20);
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
        menu_print((int)title_str_play_level, 0x20, 0x20);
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
        MENU_CAPTION(D_800AF808[title_level_sel]);
        return 1;

    case 3:
        menu_title = 0x1A;
        menu_font = 1;
        menu_font_clut = 0;
        menu_print((int)title_str_aircrafts, 0x20, 0x20);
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
        MENU_CAPTION(D_800AF814[title_aircraft_sel]);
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
            menu_print((int)title_str_press_any_button, 0xC8, 0x1A4);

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
        menu_print((int)title_str_press_any_button, 0x60, 0x110);
        break;

    case -4:
        title_save_poll_card();
        menu_font = 1;
        menu_print((int)title_str_format_card, 0x40, 0xA0);
        menu_font = 0;
        menu_print((int)D_80019350, 0x60, 0xE0);
        menu_print((int)USA_FRA_GER("NO@@:", "NON@:", "NEIN@:"), 0x60, 0x100);
        menu_draw_button(pad_type == 2 ? 9 : USA_EUR(5, 4), 1, 0x88, 0xFC);
        menu_print((int)"Button", 0xA8, 0x100);
        MENU_CAPTION(D_800AF828);
        break;

    case -3:
        if (++title_save_timer == 4) {
            title_save_state = save_format_card();
            if (title_save_state == 0)
                title_save_state = save_merge_write(a0);
        } else {
            menu_print(title_save_msg_busy[0], 0x40, 0xA0);
            menu_print(title_save_msg_busy2[0], 0x40, 0xE0);
            MENU_CAPTION(D_800AF830);
        }
        break;

    case -2:
        if (++title_save_timer == 4) {
            title_save_state = save_merge_write(a0);
        } else {
            menu_print(title_save_msg_busy[0], 0x40, 0xA0);
            menu_print(title_save_msg_busy2[0], 0x40, 0xE0);
            MENU_CAPTION(D_800AF830);
        }
        if (title_save_state == 2) {
            title_save_state = -5;
            title_save_timer = 0;
        }
        break;

    case -1:
        if (a0 == 1)
            menu_print(title_save_msg_ask_free[0], 0x40, 0xA0);
        else
            menu_print(title_save_msg_ask_rank[0], 0x40, 0xA0);
        menu_font = 0;
        menu_print((int)D_80019350, 0x60, 0xE0);
        menu_print((int)USA_FRA_GER("NO@@:", "NON@:", "NEIN@:"), 0x60, 0x100);
        menu_draw_button(pad_type == 2 ? 9 : USA_EUR(5, 4), 1, 0x88, 0xFC);
        menu_print((int)"Button", 0xA8, 0x100);
        MENU_CAPTION(D_800AF81C[a0]);
        break;

    case 0:
        menu_print((int)title_str_save_ok, 0x40, 0xA0);
        break;

    case 1:
        if (++title_save_timer >= 4) {
            if (save_check_card() != state)
                title_save_state = -1;
        }
        menu_print((int)title_str_no_card, 0x40, 0xA0);
        menu_print(title_save_msg_no_card[0], 0x40, 0xC0);
        MENU_CAPTION(D_800AF824);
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
        menu_print((int)title_str_press_any_button, 0x60, 0x110);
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
                menu_print(D_800B9778[0], 0x14, 0x30);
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
        menu_print((int)title_str_press_any_button, 0xB4, 0x140);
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
