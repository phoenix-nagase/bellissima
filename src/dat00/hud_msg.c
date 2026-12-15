#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
/* ALIAS: entry 7 of hud_alert_counts under its own symbol, for hud_update_alerts */
PART_NAME(int, hud_alert_counts_7, &hud_alert_counts[7]);
/* ALIAS: words 1 and 2 of hud_msg4_frames under their own symbols, for
   hud_update_alerts */
PART_NAME(int, hud_msg3_frames, &hud_msg4_frames[1]);
PART_NAME(int, hud_msg1_target, &hud_msg4_frames[2]);

/* hud_msg's .data, 0x800AAFB4-0x800AB1BC. */
Pair2 hud_shake_offsets[5] = {
    { -10, 2 },
    { 5, -8 },
    { 9, 0x000B },
    { -9, -2 },
    { 5, -3 },
};
unsigned char hud_alarm_table[52] = {
    0x30, 0x2E, 0, 0, 0x50, 0x2F, 0x30, 0,
    0x32, 0x2F, 0x31, 0, 0x28, 0x2F, 0x32, 0,
    0x2D, 0x2F, 0x33, 0, 0x5A, 0x2F, 0x34, 0,
    0x63, 0x2F, 0x35, 0, 0x3C, 0x2F, 0x36, 0,
    0x46, 0x2F, 0x37, 0, 0x1E, 0x38, 0, 0,
    0x23, 0x39, 0, 0, 0x0A, 0x3A, 0, 0,
    0x0A, 0x3B,
};
u16 hud_banner_glyphs[120] = {
    0xD1FA, 4, 0x000C, 0, 0xE4E8, 7, 0x0012, 0,
    0xE4F0, 0x000F, 0x0012, 0, 0xD1F2, 7, 0x0012, 0,
    0xD100, 0x0011, 0x0012, 0, 0xD112, 0x0011, 0x0012, 0,
    0xD124, 0x0011, 0x0012, 0, 0xD136, 0x0011, 0x0012, 0,
    0xD148, 0x000F, 0x0012, 0, 0xD158, 0x000D, 0x0012, 0,
    0xD166, 0x0011, 0x0012, 0, 0xD178, 0x0011, 0x0012, 0,
    0xD18A, 7, 0x0012, 0, 0xD192, 0x000E, 0x0012, 0,
    0xD1A2, 0x0011, 0x0012, 0, 0xD1B4, 0x000F, 0x0012, 0,
    0xD1C4, 0x001B, 0x0012, 0, 0xD1E0, 0x0011, 0x0012, 0,
    0xE400, 0x0011, 0x0012, 0, 0xE412, 0x0011, 0x0012, 0,
    0xE424, 0x0012, 0x0015, 0, 0xE438, 0x0015, 0x0014, 0,
    0xE44E, 0x0011, 0x0012, 0, 0xE460, 0x0011, 0x0012, 0,
    0xE472, 0x0011, 0x0012, 0, 0xE484, 0x0011, 0x0012, 0,
    0xE496, 0x001B, 0x0012, 0, 0xE4B2, 0x0011, 0x0012, 0,
    0xE4C4, 0x0011, 0x0017, 0, 0xE4D6, 0x0011, 0x0012,
};
BannerSeq hud_banner_seqs[26] = {
    { 0, 0, 0, 0x00, 0x00, 0x00 },
    { 1, 1, 1, 0x01, 0x6E, 0x5A },
    { 2, 1, 1, 0x02, 0x52, 0x5A },
    { 3, 1, 1, 0x01, 0x4A, 0x5A },
    { 4, 1, 2, 0x02, 0x6C, 0x5A },
    { 5, 1, 0, 0x1E, 0x75, 0x5A },
    { 6, 1, 0, 0x1E, 0x5A, 0x5A },
    { 7, 1, 0, 0x1E, 0x50, 0x5A },
    { 8, 2, 1, 0x60, 0x46, 0x5A },
    { 9, 0, 1, 0x60, 0x52, 0x73 },
    { 10, 1, 1, 0x5F, 0x59, 0x5A },
    { 11, 1, 0, 0x50, 0x36, 0x5A },
    { 12, 1, 2, 0x5A, 0x59, 0x5A },
    { 13, 1, 2, 0x5A, 0x2C, 0x5A },
    { 14, 1, 2, 0x50, 0x6C, 0x5A },
    { 15, 2, 1, 0x50, 0x52, 0x5A },
    { 4, 0, 1, 0x50, 0x6C, 0x73 },
    { 16, 1, 6, 0x63, 0x3E, 0xA6 },
    { 17, 2, 5, 0x62, 0x6C, 0x9A },
    { 18, 0, 5, 0x62, 0x50, 0xAD },
    { 19, 1, 6, 0x63, 0x3E, 0xA6 },
    { 20, 2, 5, 0x62, 0x6E, 0xA2 },
    { 21, 0, 5, 0x62, 0x40, 0xB5 },
    { 22, 1, 2, 0x50, 0x6B, 0x5A },
    { 23, 1, 2, 0x50, 0x7A, 0x5A },
    { 24, 1, 5, 0x62, 0x3E, 0xA6 },
};

/* hud_msg's .sbss, 0x800B7940-0x800B799C: its statics, in this order. */
static int hud_tone_mode;
static int hud_tone_prev;
static int hud_tone_timer;
static int hud_shake;
static int hud_missiles_used_prev;
static unsigned int hud_missile_result;
static int hud_alarm_snd2;
static int hud_alarm_delay;
static int hud_alarm_prio;
static int hud_alarm_hold;
static int hud_msg_timer;
static unsigned short hud_msg_style;
static unsigned short hud_msg_sprite_h;
static int hud_msg_queued;
static int hud_banner_count;
static int hud_banner_prio;
static int hud_msg_prio;
static int hud_msg_hold;
#ifdef REGION_JAPAN
/* Japan has no message text, offsets or width here, but a word after
   hud_alt_agl that the other releases' hud_msg_width maps to; no function
   of this file names it there. */
static int hud_alt_agl;
static int hud_msg_width;
#else
static char *hud_msg_text;
static int hud_msg_width;
static int hud_msg_dx;
static int hud_msg_dy;
static int hud_alt_agl;
#endif

/* hud_msg's .bss, 0x800B8790-0x800B8910. */
#ifdef REGION_JAPAN
static u8 hud_msg_kanji_pixels[13 * 0x80]; /* the glyphs hud_msg_load_kanji draws, 0x80 bytes each */
#endif
// name?: (two objects in one block: the first 0x14 bytes are the target of each missile in flight that hud_update scans, the rest the banner letter records hud_banner_letters points at; a name waits for the block to be split)
static int D_800B8790[0x180 / 4];

/* hud_msg's .sdata, 0x800B70E8-0x800B70F0. */
#ifdef REGION_JAPAN
RECT hud_msg_kanji_rect = { 0x27C, 0x100, 4, 0xD0 }; /* where hud_msg_load_kanji loads its glyphs in VRAM */
#endif
u8 *hud_banner_letters = (u8 *)((char *)D_800B8790 + 0x14);
int hud_small_text_off = 0;

/* Clears the HUD's per-flight state: shake, missile count, warning tone,
   alarm delay, banner letters, message box and queue, message offsets.
   Declared inline: retail expands it in hud_update_readouts. */
#ifdef REGION_JAPAN
inline void hud_reset_state(void) { hud_shake = 0; hud_missiles_used_prev = 0; hud_alarm_delay = 0; hud_tone_mode = 0; hud_tone_prev = 0; hud_banner_count = 0; hud_banner_prio = 0; hud_msg_timer = 0; hud_msg_queued = 0; }
#else
inline void hud_reset_state(void) { hud_shake = 0; hud_missiles_used_prev = 0; hud_alarm_delay = 0; hud_tone_mode = 0; hud_tone_prev = 0; hud_banner_count = 0; hud_banner_prio = 0; hud_msg_timer = 0; hud_msg_queued = 0; hud_msg_dy = 0; hud_msg_dx = 0; }
#endif

/* Draws the glyph string s (at most 64 characters) as sprites from this
   frame's records in hud_data, centred on a 160-wide box at x0 + 80 and
   offset by hud_msg_dx/hud_msg_dy, linking each into hud_ot. Returns the
   number of characters drawn. */
#ifndef REGION_JAPAN
int hud_msg_draw_text(int x0, unsigned char *s, int clut, int a3)
{
    SPRT *p;
    Glyph *g;
    int i;
    int c;
    int x;

    i = 0;
    p = hud_data->msg[disp_buf];
    {
        int w = ((0xA0 - hud_msg_width) >> 1) + 0x50;
        x = x0 + w;
        x += hud_msg_dx;
    }
    for (; i < 0x40; ) {
        c = *s++;
        if (c == 0)
            break;
        i++;
        g = (Glyph *)((char *)hud_msg_glyphs + ((c - 0x20) << 3));
        {
            int y = g->yo + 0xDD;
            *(int *)&p->x0 = ((y + hud_msg_dy) << 16) | x;
        }
        setlen(p, 4);
        setcode(p, 0x64);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        *(int *)&p->u0 = (clut << 16) | (g->v << 8) | g->u;
        *(int *)&p->w = (g->h << 16) | g->w;
        addPrim(hud_ot, p);
        x += g->w + 1;
        p++;
    }
    return i;
}
#endif

/* Measures a glyph string of at most 64 characters: stores the width (each glyph width from hud_msg_glyphs plus 1) in *out and returns the character count. */
#ifndef REGION_JAPAN
int hud_msg_measure(unsigned char *q, int *out)
{
    int total;
    int i;
    int c;
    Glyph *g;

    total = 0;
    i = 0;
    g = hud_msg_glyphs;
    for (; i < 0x40; ) {
        c = *q++;
        if (c == 0)
            break;
        c -= 0x20;
        i++;
        total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
    }
    *out = total;
    return i;
}
#endif

/* Sets p as the message line and measures it (glyph widths from hud_msg_glyphs plus 1, at most 64 characters): width to hud_msg_width, box width i * 2 + 12 to hud_msg_timer, style word to hud_msg_style. */
#ifndef REGION_JAPAN
void hud_msg_set_line(unsigned char *p, int a3)
{
    int total;
    int i;
    int c;
    Glyph *g;
    unsigned char *q;

    total = 0;
    g = hud_msg_glyphs;
    hud_msg_text = (char *)p;
    q = p;
    for (i = 0; i < 0x40; ) {
        c = *q++;
        if (c == 0)
            break;
        c -= 0x20;
        i++;
        total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
    }
    hud_msg_style = ((a3 << 4) >> 4) | 0x7800;
    hud_msg_width = total;
    hud_msg_timer = i * 2 + 0xC;
}
#endif

#ifdef REGION_JAPAN
/* Japan: draws the Kanji ROM glyphs of two-byte string s (at most 13
   characters) into hud_msg_kanji_pixels, one below the other, and loads them
   to VRAM at hud_msg_kanji_rect, 16 rows a character; sets hud_msg_timer from the
   length and hud_msg_style from style. No caller found. */
void hud_msg_load_kanji(unsigned char *s, int style)
{
    int n;

    for (n = 0; s[n] != 0; n += 2) {
        if (n >= 0x1A)
            break;
        font_kanji_glyph16(hud_msg_kanji_pixels + n * 0x40, (s[n] << 8) | s[n + 1]);
    }
    hud_msg_sprite_h = hud_msg_kanji_rect.h = n * 8;
    LoadImage(&hud_msg_kanji_rect, (u_long *)hud_msg_kanji_pixels);
    hud_msg_timer = n * 2 + 0x18;
    hud_msg_style = ((style << 4) >> 4) | 0x7800;
}
#endif

/* Plays banner sequence pad (hud_banner_play) for code in other units.
   A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches hud_banner_play untouched, in the same register. */
void hud_banner_post(int pad) {
    hud_banner_play(pad);
}

/* Posts radio message arg (an entry of the 4-byte table at hud_msg_table) unless a
   higher-priority one is showing: plays its sound, sets its text line and
   measures the line with the font table, and queues its fourth byte in
   hud_msg_queue_id (four slots). arg 0 clears the message state. Europe
   leaves hud_msg_dy alone and queues with other delays; France and Germany
   number the messages differently. Japan's strings are 32 bytes of
   two-byte characters, drawn with the Kanji ROM as hud_msg_load_kanji
   does, and its queue delays differ. */
#ifdef REGION_JAPAN
void hud_msg_post(int arg)
{
    unsigned char *s1;
    unsigned char *p;
    int a3;
    int n;
    int flags;
    int d;
    int tidx;
    int a2;
    int a1;

    if (arg == 0) {
        hud_flags &= 0xF7FFFFFF;
        hud_msg_queued = 0;
        hud_msg_prio = 0;
        hud_msg_hold = 0;
        return;
    }

    flags = flt_phase;
    if ((flags & 0x100) && (unsigned)(arg - 0x28) >= 0x13)
        return;
    if ((flags & 0x1C) && arg < 0x44)
        return;
    if (!(flt_options & 0x200) && arg < 0x1E)
        return;
    if (flt_mission == 8 && hud_data->time_left_sec >= 0x1FD2)
        return;

    s1 = (unsigned char *)hud_msg_table + arg * 4;
    if (hud_msg_prio >= s1[0])
        return;
    hud_msg_hold = 0x1E;
    hud_msg_prio = s1[0];
    if (s1[1] != 0)
        snd_play(s1[1], 0x7F, 0x7F);

    if (s1[2] != 0) {
        p = (unsigned char *)(hud_msg_strings + (s1[2] << 5));
        a3 = 7;
        if ((unsigned)(arg - 0x1E) < 0xA) {
            a3 = 5;
            hud_flags |= 0x08000000;
        }
        if ((unsigned)(arg - 0x28) < 9 || (unsigned)(arg - 0x68) < 0xA) {
            a3 = 4;
            hud_flags |= 0x08000000;
        }
        if ((unsigned)(arg - 0x44) < 0x24) {
            a3 = 4;
            hud_flags |= 0x08000000;
        }

        for (n = 0; p[n] != 0; n += 2) {
            if (n >= 0x1A)
                break;
            font_kanji_glyph16(hud_msg_kanji_pixels + n * 0x40, (p[n] << 8) | p[n + 1]);
        }
        hud_msg_sprite_h = hud_msg_kanji_rect.h = n * 8;
        LoadImage(&hud_msg_kanji_rect, (u_long *)hud_msg_kanji_pixels);
        /* PERFRAME(timer): the message shows for 0x18 steps and 2 for each
           byte of its text. */
        hud_msg_timer = n * 2 + 0x18;
        hud_msg_style = a3 | 0x7800;
    }

    d = s1[3];
    a2 = d & 0xFF;
    if (a2 == 0)
        return;
    tidx = hud_msg_queued;
    if (tidx >= 4)
        return;
    a1 = 0x2C;
    if ((unsigned)(d - 0x28) < 0x13)
        a1 = 0x1E;
    if ((unsigned)(d - 0x68) < 0xA)
        a1 = 0x4B;

    hud_msg_queue_id[tidx].tag = a2;
    hud_msg_queued = tidx + 1;
    /* PERFRAME(timer): the follow-up message is due a1 steps on (0x2C, 0x1E
       or 0x4B), kept as the phase's step count it is due at;
       hud_phase_events posts it on the step the count equals that. A test
       of equality: with a finer step, when the time passes it. */
    hud_msg_queue_id[tidx].w = flt_phase_time + a1;
}
#else
void hud_msg_post(int arg)
{
    unsigned char *s1;
    unsigned char *p;
    int i;
    int total;
    int a3;
    Glyph *g;
    int flags;
    unsigned char *q;
    int c;
    int d;
    int tidx;
    int a2;
    int a1;

    if (arg == 0) {
        hud_flags &= 0xF7FFFFFF;
        hud_msg_queued = 0;
        hud_msg_prio = 0;
        hud_msg_hold = 0;
        return;
    }

#ifndef REGION_EUROPE
    hud_msg_dy = 0;
    do { } while (0); /* FAKE(block): keeps the load of flt_phase after the store */
#endif

    flags = flt_phase;
    if ((flags & 0x100) && (unsigned)(arg - 0x28) >= USA_FRA_GER(0x14, 0x13, 0x12))
        return;
    if ((flags & 0x1C) && arg < USA_FRG(0x48, 0x44))
        return;
    if (!(flt_options & 0x200) && arg < 0x1E)
        return;
    if (flt_mission == 8 && hud_data->time_left_sec >= 0x1FD2)
        return;

    s1 = (unsigned char *)hud_msg_table + arg * 4;
    if (hud_msg_prio >= s1[0])
        return;
    hud_msg_hold = 0x1E;
    hud_msg_prio = s1[0];
    if (s1[1] != 0)
        snd_play(s1[1], 0x7F, 0x7F);

    if (s1[2] != 0) {
        p = (unsigned char *)(hud_msg_strings + (s1[2] << 6));
        a3 = 7;
        if ((unsigned)(arg - 0x1E) < 0xA) {
            a3 = 5;
            hud_flags |= 0x08000000;
        }
        if ((unsigned)(arg - 0x28) < 9 ||
            (unsigned)(arg - USA_FRA_GER(0x6F, 0x66, 0x69)) < USA_FRA_GER(0x12, 0x11, 0x15)) {
            a3 = 4;
            hud_flags |= 0x08000000;
        }
        if ((unsigned)(arg - USA_FRG(0x48, 0x44)) < USA_FRA_GER(0x27, 0x22, 0x25)) {
            a3 = 4;
            hud_flags |= 0x08000000;
        }

        total = 0;
        g = hud_msg_glyphs;
        hud_msg_text = (char *)p;
        q = p;
        for (i = 0; i < 0x40; ) {
            c = *q++;
            if (c == 0)
                break;
            c -= 0x20;
            i++;
            total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
        }
        hud_msg_style = a3 | 0x7800;
        hud_msg_width = total;
        /* PERFRAME(timer): the message shows for 0xC steps and 2 for each
           letter. */
        hud_msg_timer = i * 2 + 0xC;
    }

    d = s1[3];
    a2 = d & 0xFF;
    if (a2 == 0)
        return;
    tidx = hud_msg_queued;
    if (tidx >= 4)
        return;
    a1 = 0x2C;
    if ((unsigned)(d - 0x28) < USA_FRA_GER(0x14, 0x13, 0x12))
        a1 = USA_FRA_GER(USA_EUR(0x2E, 0x24), 0x26, 0x20);
#if defined(REGION_EUROPE) && !defined(REGION_FRA)
    if ((unsigned)(d - USA_FRA_GER(0x68, 0, 0x62)) < 7)
        a1 = USA_FRA_GER(0x22, 0, 0x1E);
#endif
    if ((unsigned)(d - USA_FRA_GER(0x6F, 0x66, 0x69)) < USA_FRA_GER(0x12, 0x11, 0x15))
        a1 = USA_FRA_GER(USA_EUR(0x3E, 0x33), 0x36, 0x2F);

    hud_msg_queue_id[tidx].tag = a2;
    hud_msg_queued = tidx + 1;
    /* PERFRAME(timer): the follow-up message, due at this count of the
       phase's steps (posted when the count equals it, hud_phase_events). */
    hud_msg_queue_id[tidx].w = flt_phase_time + a1;
}
#endif

/* Posts message a for the wingman (sup_wingman at 0x38 of game_state): a for
   the first, a + 5 for the second, nothing when there is none. */
void hud_msg_post_wingman(int a) { int v = game_state->wingman; if (v >= 0) { if (v != 0) a += 5; hud_msg_post(a); } }

/* Warning alarm: starts the cue for entry n of the table hud_alarm_table, if the sound is idle and it outranks the one playing.
   Declared inline: retail expands it in hud_phase_events. */
inline void hud_alarm(int n) {
    unsigned char *e = hud_alarm_table + n * 4;
    int v;
    if (n == 0) {
        hud_alarm_hold = 0;
        hud_alarm_prio = 0;
        hud_alarm_snd2 = 0;
        hud_alarm_delay = 0;
    }
    if ((flt_phase & ~1) == 0 && hud_alarm_prio < e[0]) {
        snd_play(e[1], 0x7F, 0x7F);
        /* PERFRAME(timer): an alarm holds its priority 0x1E steps (1 s),
           and its second sound comes 0x12 steps after the first;
           hud_phase_events counts both down. */
        hud_alarm_hold = 0x1E;
        hud_alarm_prio = e[0];
        v = e[2];
        if (v != 0) {
            hud_alarm_snd2 = v;
            hud_alarm_delay = 0x12;
        } else {
            hud_alarm_delay = 0;
        }
    }
}

/* Adds the letters of the banner string d at (b, c) to hud_banner_letters
   (at most 30), animated and timed by kind a (life 30, 60 or 180 frames or
   until cleared; most kinds start each letter a frame or two after the one
   before). */
void hud_banner_add_text(int a, int b, int c, char *d)
{
    BannerLetter *r;
    u16 *e;
    int ch;

    r = (BannerLetter *)(hud_banner_letters + hud_banner_count * 12);
    ch = *(unsigned char *)d;
    if (ch == 0) return;
    do {
        if (hud_banner_count >= 0x1E) return;
        switch (ch) {
        case ' ': ch = 0; break;
        case '!': ch = 1; break;
        case '?': ch = 2; break;
        case ',': ch = 3; break;
        default:  ch -= 0x3D; break;
        }
        e = &hud_banner_glyphs[ch * 4];
        r->flags = 0x10;
        r->kind = ch;
        r->x = b + (e[1] >> 1);
        r->y = c;
        r->age = 0;
        switch (a) {
        case 0:
            r->flags = r->flags;
            /* PERFRAME(timer): each letter of a banner waits delay frames
               and lasts life, set from its place in the line
               (hud_banner_draw counts them). */
            r->delay = 0;
            r->life = 0x1E;
            break;
        case 1:
            r->flags |= 1;
            r->delay = hud_banner_count;
            r->life = hud_banner_count + 0x3C;
            break;
        case 2:
            r->flags = r->flags;
            r->delay = hud_banner_count;
            r->life = 0x3C;
            break;
        case 3:
            r->flags |= 2;
            r->delay = hud_banner_count;
            r->life = 0xB4;
            break;
        case 4:
            r->flags |= 3;
            r->delay = hud_banner_count * 2;
            r->life = 0xB4;
            break;
        case 5:
            r->flags |= 2;
            r->delay = hud_banner_count;
            r->life = 0x7FFF;
            break;
        case 6:
            r->flags |= 3;
            r->delay = hud_banner_count * 2;
            r->life = 0x7FFF;
            break;
        }
        r++;
        hud_banner_count++;
        d++;
        b += e[1];
        ch = *(unsigned char *)d;
    } while (ch != 0);
}

/* Draws the active screen flashes of hud_banner_letters (hud_banner_count records): each
 * is two shaded textured quads whose size, offset and corner brightness
 * follow the record's age and remaining life by its kind (flags & 0xF).
 * Ages the records unless sys_paused is set, clears the list when nothing
 * was drawn, and returns the number of quads. */
int hud_banner_draw(void)
{
    BannerLetter *e;
    POLY_GT4 *p;
    BannerGlyph *tex;
    int i, j, count;
    int type;
    int n UNSET_INIT(0);
    int c0 UNSET_INIT(0), c1 UNSET_INIT(0), c2 UNSET_INIT(0), c3 UNSET_INIT(0);
    int dx UNSET_INIT(0), dy UNSET_INIT(0);
    short scale UNSET_INIT(0);
    short age;
    int x, y, x1, y2;
    short x0, y0;

    e = (BannerLetter *)hud_banner_letters;
    count = 0;
    p = hud_data->banner[disp_buf];
    for (i = 0; i < hud_banner_count; i++, e++) {
        if (e->flags & 0x10) {
            /* PERFRAME(timer): a letter's life and delay go down one per
               frame drawn while not paused: the HUD runs from flt_draw, so
               its counts are of frames drawn. */
            if (sys_paused == 0)
                e->life--;
            if (e->life <= 0)
                e->flags &= ~0x10;
            if (e->delay == 0) {
                tex = (BannerGlyph *)&hud_banner_glyphs[e->kind * 4];
                type = e->flags & 0xF;
                switch (type) {
                case 0:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    dy = 0;
                    dx = 0;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                case 1:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    scale = (4 - n) * 0x400 + 0x1000;
                    if (e->life > 12) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        j = age - 3;
                        c0 = c3;
                        if (j < 0) j = 0;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        c1 = c2;
                    } else {
                        j = e->life - 4;
                        if (j < 0) j = 0;
                        c3 = j << 4;
                        c0 = c3;
                        j = e->life;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        c1 = c2;
                    }
                    break;
                case 2:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    dy = 0;
                    dx = 0;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        j = age - 3;
                        c1 = c2;
                        if (j < 0) j = 0;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                case 3:
                    age = e->age;
                    n = age;
                    if (n > 8) n = 8;
                    scale = 0x1000;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                }
                for (j = 0; j < 2; j++) {
                    switch (type) {
                    case 0:
                        if (j == 0)
                            scale = (4 - n) * 0x800 + 0x1000;
                        else
                            scale = 0x1000 - (4 - n) * 0x200;
                        break;
                    case 1:
                        if (j == 0) {
                            dy = (4 - n) * 2;
                            dx = dy;
                        } else {
                            dy = -((4 - n) * 2);
                            dx = dy;
                        }
                        break;
                    case 2:
                        if (j == 0)
                            scale = (4 - n) * 0x800 + 0x1000;
                        else
                            scale = 0x1000 - (4 - n) * 0x400;
                        break;
                    case 3:
                        if (j == 0) {
                            dx = 8 - n;
                            dy = 0;
                        } else {
                            dx = n - 8;
                            dy = 0;
                        }
                        break;
                    }
                    p->r0 = c0; p->g0 = c0; p->b0 = c0;
                    p->r1 = c1; p->g1 = c1; p->b1 = c1;
                    p->r2 = c2; p->g2 = c2; p->b2 = c2;
                    p->r3 = c3; p->g3 = c3; p->b3 = c3;
                    setUVWH(p, tex->u, tex->v, tex->w, tex->h);
                    x = e->x - (((tex->w + dx) * scale) >> 13);
                    y = e->y - (((dy + 0x12) * scale) >> 13);
                    x0 = x;
                    y0 = y;
                    x1 = x + ((tex->w * scale) >> 12);
                    y2 = y + ((tex->h * scale) >> 12);
                    p->x0 = x0; p->y0 = y0;
                    p->x1 = x1; p->y1 = y0;
                    p->x2 = x0; p->y2 = y2;
                    p->x3 = x1; p->y3 = y2;
                    if (hud_data->flags & 1) {
                        addPrim(hud_ot, p);
                    }
                    p++;
                    count++;
                }
                if (sys_paused == 0)
                    e->age++;
            } else if (sys_paused == 0) {
                e->delay--;
            }
        }
    }
    if (count == 0 && hud_banner_count != 0) {
        hud_banner_count = 0;
        hud_banner_prio = 0;
    }
    return count;
}

/* Banner: plays the sequence of strings for cue n from hud_banner_seqs if it outranks the current one (or n is 0). */
void hud_banner_play(int n) {
    BannerSeq *e = &hud_banner_seqs[n];
    int i, cnt;
    if (n == 0 || hud_banner_prio < e->prio) {
        hud_banner_prio = e->prio;
        hud_banner_count = 0;
        cnt = e->count;
        for (i = 0; i < cnt; i++, e++) {
            hud_banner_add_text(e->kind, e->x, e->y, hud_banner_strings + (e->text << 4));
        }
    }
}

/* Unless hud_small_text_off is set, fills the next free sprite records of this frame
   in hud_data with the characters of s, 5 pixels apart from (x, y): the
   texture column and row come from the character's range (space, digits,
   two letter ranges); hud_data->n counts the records used. Inline: its body
   is repeated at the end of hud_draw_number. */
inline void hud_draw_small_text(int x, int y, unsigned char *s)
{
    SPRT *p;
    unsigned char c;
    short b UNSET_INIT(0);
    int v UNSET_INIT(0);
    int i;

    if (hud_small_text_off != 0)
        return;
    c = *s++;
    p = hud_data->text[disp_buf] + hud_data->n;
    for (i = 0; c != 0; i++) {
        if (c == ' ') {
            b = 0x14;
            v = 0;
        } else if (c < 0x3D) {
            b = 0x30;
            v = 0;
        } else if (c < 0x4E) {
            b = 0x41;
            v = 6;
        } else if (c < 0x5B) {
            b = 0x4E;
            v = 0xC;
        }
        p->u0 = (c - b) * 4;
        p->v0 = v;
        p->x0 = x + i * 5;
        p->y0 = y;
        p++;
        hud_data->n++;
        c = *s++;
    }
}

/* Formats num right-aligned into a buffer of up to seven characters and
   draws it at (x, y) with hud_draw_small_text. The low byte of flags is the field
   width (8 or more returns -1); 0x100 pads with zeros instead of spaces,
   0x400 stops at the last digit instead of padding, 0x200 puts a sign glyph
   in front (0x3A when negative, 0x3B otherwise; at u 40 and 44 of the HUD
   page these are the two halves of an arrow, not a minus and a plus).
   Zero prints as "0" only through the preset last digit. */
int hud_draw_number(int x, int y, int num, int flags)
{
    char buf[8];
    char *p;
    int hi;
    unsigned int cnt;
    int sgn;
    unsigned short i;

    hi = flags & 0xF00;
    cnt = flags & 0xFF;
    if (cnt >= 8)
        return -1;

    p = buf + 7;
    sgn = num;
    num = abs(num);
    *p = 0;
    buf[6] = '0';

    for (i = 0; i < (unsigned)(flags & 0xFF); i++) {
        p--;
        if (num != 0) {
            *p = num % 10 + '0';
            num /= 10;
        } else if (i != 0) {
            if (flags & 0x400) {
                p++;
                break;
            }
            if (flags & 0x100)
                *p = '0';
            else
                *p = ' ';
        }
    }

    if (hi & 0x200) {
        p--;
        if (sgn < 0)
            *p = 0x3A;
        else
            *p = 0x3B;
    }

    hud_draw_small_text(x, y, (unsigned char *)p);
    FELL_OFF(0);
}

/* Links this frame's small-text sprites (hud_draw_small_text) and a draw
   mode into hud_ot. */
void hud_flush_small_text(void) {
    SPRT *p = hud_data->text[disp_buf];
    int i;
    DR_TPAGE *e;
    for (i = 0; i < hud_data->n; i++) {
        addPrim(hud_ot, p);
        p++;
    }
    e = &hud_data->text_tpage[disp_buf];
    setlen(e, 1);
    e->code[0] = (hud_blend_mode << 5) | 0xE1000419;
    addPrim(hud_ot, e);
}

/* Draws the radio message box: sets the colour and position of this frame's
   records in hud_data, adds them to the hud_ot list and, when a0 is set,
   draws the message line with hud_msg_draw_text (a2/a3). Japan links
   the message sprite instead. */
void hud_msg_draw_box(int a0, int a1, unsigned short a2, int a3)
{
    HudData *base = hud_data;
    int n = disp_buf;
    DR_TPAGE *s2 = base->msg_tpage[n];
    SPRT *r = &base->msg_spr[n];
    TILE *s0 = &base->msg_bg[n];

    r->clut = a2;
    r->h = a3;
    s0->r0 = a1;
    s0->g0 = a1;
    s0->b0 = a1;

    addPrim(hud_ot, s2);
    s2++;

#ifdef REGION_JAPAN
    if (a0 != 0) {
        addPrim(hud_ot, r);
    }
#else
    if (a0 != 0) {
        s0->w = hud_msg_width + 6;
        s0->x0 = ((0xA0 - hud_msg_width) >> 1) + hud_msg_dx + 0x4D;
        s0->y0 = hud_msg_dy + 0xDC;
        hud_msg_draw_text(0, (unsigned char *)hud_msg_text, a2, a3);
    }
#endif

    addPrim(hud_ot, s0);
    addPrim(hud_ot, s2);
}

/* Per-frame cockpit alerts (time, altitude, stall, area, lock-on and so on): steps the condition counters hud_alert_counts..,
   queues cues through hud_msg_post and hud_alarm, and builds the
   active-alert bit mask hud_alert_mask. Returns its argument. */
int hud_update_alerts(int a)
{
    PS *s1;
    int v;
    int k;
    int i;

    /* PERFRAME(timer): hud_alert_counts: each alert counts the frames drawn
       (not paused) its condition has held, from 0 again when it stops. The
       alarms repeat by these counts (low fuel every 210 from 0x6A, pull up
       every 100 from 0x79, altitude and area every 210 and 120, lock every
       80), the messages come at a count exactly (0xA, 0x28, 0x5A, 0x64,
       0xA0), and hud_alert_mask below blinks each with its own period. */
    if (sys_paused == 0) {
        s1 = plr_actor;
        if (hud_data->fuel <= 0) {
            if (hud_alert_counts[8] == 0)
                hud_alarm(4);
            /* FAKE(expr): entry 7 through its own symbol; as hud_alert_counts[7] this store shares the address of entry 8 and the function is two instructions longer */
            hud_alert_counts_7[0] = 0;
            hud_alert_counts[8]++;
        } else {
            hud_alert_counts[8] = 0;
            if (hud_data->fuel < 0xCD) {
                if (hud_alert_counts[7] == 0)
                    hud_msg_post(0x14);
                if (hud_alert_counts[7] % 210 == 0 && hud_alert_counts[7] >= 0x6A)
                    hud_alarm(3);
                hud_alert_counts[7]++;
            } else {
                hud_alert_counts[7] = 0;
            }
        }
        if (flt_mission == 6 || flt_mission == 0x10 || flt_mission == 0x18 || (flt_phase & 0x100))
            v = 0x7FFFFFFF;
        else {
            v = s1->m.vel.vy;
            if (v != 0)
                v = hud_alt_agl / v;
            else
                v = 0x7FFFFFFF;
        }
        if ((hud_data->alt_warn_low < hud_alt_agl && s1->m.rot.pitch < 0x38)
            || (v < 0 && -flt_level * 40 - 10 < v)) {
            if (hud_alert_counts[5] == 0)
                hud_msg_post(0x15);
            if (hud_alert_counts[5] % 100 == 0 && hud_alert_counts[5] >= 0x79)
                hud_alarm(2);
            hud_alert_counts[5]++;
        } else {
            hud_alert_counts[5] = 0;
        }
        if (hud_alt_agl < hud_data->alt_warn_high && s1->m.rot.pitch >= -0x37) {
            if (hud_alert_counts[6] % 210 == 0)
                hud_alarm(7);
            hud_alert_counts[6]++;
        } else {
            hud_alert_counts[6] = 0;
        }
        if ((unsigned int)((s1->m.pos.vz >> 11) + 0x82000) > 0x104000
            || (unsigned int)((s1->m.pos.vx >> 11) + 0x82000) > 0x104000
            || (flt_mission == 0x10 && abs(s1->m.rot.yaw) > 0x400)) {
            if (hud_alert_counts[9] % 120 == 0)
                hud_alarm(8);
            hud_alert_counts[9]++;
        } else {
            hud_alert_counts[9] = 0;
        }
        if (a == 0) {
            if (hud_alert_counts[3] == 0xA)
                hud_alarm(1);
            hud_alert_counts[3]++;
        } else {
            hud_alert_counts[3] = 0;
        }
        if (a == 1) {
            if (hud_alert_counts[2] % 80 == 0)
                hud_alarm(0);
            if (hud_alert_counts[2] == 0x28 && tgt_records->target != hud_msg1_target[0]) {
                hud_msg_post(1);
                hud_msg1_target[0] = tgt_records->target;
            }
            if (hud_alert_counts[2] == 0x64)
                hud_msg_post(5);
            hud_alert_counts[2]++;
        } else {
            hud_alert_counts[2] = 0;
        }
        if (s1->plr_flags & 1) {
            if (hud_alert_counts[4] == 0xA)
                hud_msg_post(0x16);
            if (hud_alert_counts[4] == 0)
                hud_alarm(5);
            hud_alert_counts[4]++;
        } else {
            hud_alert_counts[4] = 0;
        }
        if (a == 2) {
            if (hud_msg4_frames[0] == 0x5A)
                hud_msg_post(4);
            if (hud_alert_counts[0] == 0xA0)
                hud_msg_post(5);
            hud_msg4_frames[0]++;
        } else {
            hud_msg4_frames[0] = 0;
        }
        {
            int j = tgt_records->pursuer;
            if (j >= 0) {
                TgtRecord *r = tgt_records + j;
                if (r->grade == 0 && abs(r->hdg_diff) < 0x2E4) {
                    if (hud_msg3_frames[0] == 0xA)
                        hud_msg_post(3);
                    hud_msg3_frames[0]++;
                } else {
                    hud_msg3_frames[0] = 0;
                }
            }
        }
        /* PERFRAME(pulse): the hit flags last one step: a round's hit holds
           the damage alert 5 frames, a missile's 0x1E. */
        if (s1->flags & 0x2000)
            hud_alert_counts[0] = 5;
        if (s1->flags & 0x1000) {
            hud_msg_post(6);
            hud_alert_counts[0] = 0x1E;
        }
        if (hud_alert_counts[0] != 0) {
            if (--hud_alert_counts[0] == 0)
                hud_alarm(6);
        }
        if (hud_alert_counts[8] == 1 || hud_alert_counts[7] == 1 || hud_alert_counts[5] == 1 || hud_alert_counts[6] == 1
            || hud_alert_counts[9] == 1 || hud_alert_counts[4] == 1)
            /* PERFRAME(timer): counts 1, 10 and 11 hold 0x1E and 0x14
               frames, down one a frame. */
            hud_alert_counts[1] = 0x1E;
        if (hud_alert_counts[1] != 0)
            hud_alert_counts[1]--;
        switch (hud_missile_result) {
        case 1:
            hud_alert_counts[11] = 0x14;
            break;
        case 2:
        case 3:
            hud_alert_counts[10] = 0x14;
            break;
        }
        if (hud_alert_counts[10] != 0)
            hud_alert_counts[10]--;
        if (hud_alert_counts[11] != 0) {
            hud_alert_counts[11] = hud_alert_counts[11] - 1;
            if (hud_alert_counts[11] == 2)
                hud_msg_post(0x13);
        }
        if (flt_phase == 0x100) {
            k = 0;
            switch (plr_stage) {
            case 1:
                if (flt_mission_flags & 0x200) {
                    /* PERFRAME(timer): the landing's radio calls come at
                       exact steps of the stage (3, 0x5A, 0x8A or 0x7C in
                       the PAL releases; 2 and 0x50 below). */
                    switch (plr_stage_time) {
                    case 3:
                        k = USA_JPN(USA_FRA_GER(0x39, 0x38, 0x37), 0x37);
                        break;
                    case 0x5A:
                        k = 0x2E;
                        break;
                    }
                } else {
                    switch (plr_stage_time) {
                    case 3:
                        k = 0x31;
                        break;
                    case NTSC_PAL(0x8A, 0x7C):
                        k = 0x28;
                        break;
                    }
                }
                if (k != 0)
                    hud_msg_post(k);
                break;
            case 3:
                if (plr_stage_time == 2) {
                    hud_alert_counts[14] = 0x59;
                    hud_alert_counts[15] = 0x12;
                    hud_alert_counts[16] = 0x12;
                    hud_alert_counts[17] = 0x12;
                    hud_alert_counts[18] = 0x12;
                    hud_alert_counts[19] = 0x12;
                    if (flt_mission_flags & 0x200) {
                        snd_stop(0x6A);
                        snd_stop(0x6B);
                        snd_stop(0x6C);
                        snd_stop(0x6D);
                        snd_stop(0x6E);
                        snd_stop(0x6F);
                    } else {
                        snd_stop(0x72);
                        snd_stop(0x73);
                        snd_stop(0x74);
                        snd_stop(0x75);
                    }
                }
                /* PERFRAME(step): the landing's panels slide in 8 a frame
                   from steps 0x1C, 0x1F, 0x2E and 0x38 of the stage (0x18 a
                   frame and back 8 for the brake's). */
                if (plr_stage_time >= 0x1C && hud_alert_counts[15] < 0x59)
                    hud_alert_counts[15] += 8;
                if (plr_stage_time >= 0x1F && hud_alert_counts[16] < 0x59)
                    hud_alert_counts[16] += 8;
                if (plr_stage_time >= 0x2E && hud_alert_counts[17] < 0x59)
                    hud_alert_counts[17] += 8;
                if (plr_stage_time >= 0x38 && (plr_land_flags & 0x10000000) && hud_alert_counts[18] < 0x59)
                    hud_alert_counts[18] += 8;
                break;
            case 4:
                {
                int f = 0;
                if (pad_axis_mask & 1)
                    f = pad_axes[0] > 0x400;
                else if (pad_held & 0x20)
                    f = 1;
                if (f != 0) {
                    if (hud_alert_counts[19] < 0x59)
                        hud_alert_counts[19] += 0x18;
                } else if (hud_alert_counts[19] >= 0x13) {
                    hud_alert_counts[19] -= 8;
                }
                }
                if (hud_alert_counts[14] >= 0x13)
                    hud_alert_counts[14] -= 8;
                /* PERFRAME(every): the approach's calls: every 64 steps of
                   the mode's count over the runway, every 128 for the glide
                   path (on count 0x1F of them) and for the line-up. */
                if (!(sys_frame_count & 0x3F) && hud_data->runway_dist == 0)
                    hud_alarm(12);
                if ((sys_frame_count & 0x7F) == 0x1F) {
                    if (hud_data->ils_vertical > 0x190)
                        hud_msg_post(0x2D);
                    else if (hud_data->ils_vertical < -0x190)
                        hud_msg_post(0x2C);
                }
                if (!(sys_frame_count & 0x7F)) {
                    if (hud_data->ils_lateral > 0x190)
                        hud_msg_post(0x2A);
                    else if (hud_data->ils_lateral < -0x190)
                        hud_msg_post(0x29);
                }
                break;
            case 5:
                hud_msg_post(0x2B);
                break;
            case 6:
                if (plr_stage_time == 0x50 && !(plr_land_flags & 0x10000000))
                    hud_msg_post(USA_JPN(USA_FRG(0x37, 0x36), 0x36));
                break;
            }
        }
    }
    if (hud_flags & 0x08000000) {
        hud_alert_counts[13] = 0x40;
    } else if (hud_alert_counts[13] != 0) {
        if (sys_paused == 0) {
            /* PERFRAME(step): fades 0xC a frame. */
            hud_alert_counts[13] -= 0xC;
            if (hud_alert_counts[13] < 0)
                hud_alert_counts[13] = 0;
        }
    }
    hud_alert_mask = 0;
    for (i = 0; i < 20; i++) {
        if (hud_alert_counts[i] != 0)
            hud_alert_mask |= 1 << i;
    }
    if (hud_alert_mask & 8)
        hud_alert_mask &= ~6;
    if (hud_alert_mask & 4)
        hud_alert_mask &= ~2;
    if (hud_alert_mask & 1)
        hud_alert_mask &= ~0x3F0;
    if (hud_alert_mask & 0x200)
        hud_alert_mask &= ~0x1F0;
    if (hud_alert_mask & 0x10)
        hud_alert_mask &= ~0x1E0;
    if (hud_alert_mask & 0x60)
        hud_alert_mask &= ~0x180;
    /* PERFRAME(every): each alert blinks by its own count: on 0x19 frames
       in 48 (fuel), 6 in 10 (pull up, altitude), 0x13 in 36 (area), 0xD in
       25 (lock), 3 in 4 (missile), 8 in 15 (stall). */
    if (hud_alert_counts[7] % 48 > 0x18)
        hud_alert_mask &= ~0x80;
    if (hud_alert_counts[5] % 10 > 5)
        hud_alert_mask &= ~0x20;
    if (hud_alert_counts[6] % 10 > 5)
        hud_alert_mask &= ~0x40;
    if (hud_alert_counts[9] % 36 > 0x12)
        hud_alert_mask &= ~0x200;
    if (hud_alert_counts[2] % 25 > 0xC)
        hud_alert_mask &= ~4;
    if (hud_alert_counts[3] % 4 > 2)
        hud_alert_mask &= ~8;
    if (hud_alert_counts[4] % 15 > 7)
        hud_alert_mask &= ~0x10;
    return a;
}

/* Flight phase events and message upkeep: steps the phase in flt_phase (1, 2, 4, 8, 0x10 or 0x100) by its frame
   count flt_phase_time: queues entries through hud_msg_post, fills fields of
   game_state and calls cdq_stream_ctl. Then calls hud_msg_draw_box while
   hud_msg_timer counts down, passes to hud_msg_post and removes the queued
   hud_msg_queue_id entries whose frame (the second word) is flt_phase_time, and counts down hud_msg_hold, hud_alarm_delay and hud_alarm_hold.
   Japan also draws the box, empty, when no message is showing, unless in
   phases 4 to 0x10, or at plr_stage 7 in phase 0x100, with nothing queued.
   Runs from the draw, after the step's increment: a test of flt_phase_time
   or sys_frame_count for an exact count (== n) sees the end of the step
   that completes n. None of this tests sys_paused, so on the console, while
   paused, the count stands and each exact-count block (the banner and the
   posts) repeats on every paused frame that draws. */
#define W game_state
void hud_phase_events(void)
{
    int *o = (int *)obj_table[0];
    int i, j, t, a;
    int e;

    hud_banner_draw();
    switch (flt_phase) {
    case 1:
        if (abs(o[0x24 / 4]) >> 11 > 0x95000 || abs(o[0x2C / 4]) >> 11 > 0x95000) {
            flt_ending = flt_phase;
            flt_phase = 0x10;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
            hud_data->event_flags |= 4;
        }
        if (flt_mission == 0x19) {
            /* PERFRAME(timer): mission 0x19's times in steps of the mode:
               180 s and 280 s, with the PAL releases' own counts. */
            if (sys_frame_count >= NTSC_PAL(0x1518, 0x1194))
                obj_table[2]->flags &= ~4;
            if (sys_frame_count >= NTSC_PAL(0x20D0, 0x1B58)) {
                flt_ending = 1;
                flt_phase = 0x10;
                plr_stage_time = 0;
                plr_stage = 0;
                flt_phase_time = 0;
            }
        }
        break;

    case 2:
        /* PERFRAME(timer): the take-off phase: the banner on step 0x14
           exactly and the hand-over from step 0x4C (2.5 s). The other
           phases below post their messages on step 1 or 2 of the phase
           exactly, and at counts the PAL releases change (NTSC_PAL). */
        if (flt_phase_time == 0x14)
            hud_banner_play(2);
        if (flt_mission != 0x10) {
            if (flt_phase_time >= 0x4C) {
                flt_phase = 1;
                plr_stage_time = 0;
                plr_stage = 0;
                flt_phase_time = 0;
            }
        } else if (flt_phase_time >= 0x4C && o[0x2C / 4] > (int)0xE0624000) {
            flt_phase = 1;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
        }
        break;

    case 0x10:
        if (flt_phase_time == 1) {
            hud_alarm(0);
            hud_msg_post(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    hud_alert_counts[k] = 0;
            }
            hud_data->alt_warn_low = 0x7FFFFFFF;
            hud_data->alt_warn_high = 0x80000000;
            snd_stop(0x23);
            snd_stop(0x22);
            snd_stop_grouped();
            /* PERFRAME(timer): the end phase's first step (flt_phase_time
               == 1) sets end_hp and end_time, the mission's time in steps
               (flight init cleared both). */
            if (!(plr_land_flags & 0x1000000)) {
                W->end_hp = hud_data->hp;
                W->end_time = sys_frame_count;
            }
            if (flt_end_phase == 0)
                flt_end_phase = 0x10;
            e = plr_land_flags;
            if (e & 0x1000000) {
                hud_banner_play(0x11);
                cdq_stream_ctl(0, 0xD00, 0x40);
                cdq_stream_ctl(1, 0, 6);
            } else if (flt_end_phase == 0x10) {
                hud_banner_play(0x14);
                cdq_stream_ctl(0, 0xD00, 0x40);
                cdq_stream_ctl(1, 0, 3);
            }
        }
        if (flt_phase_time == 2 && evt_msg_phase10[0] != 0 && flt_end_phase == 0x10 && !(hud_data->event_flags & 4))
            hud_msg_post(evt_msg_phase10[0]);
        break;

    case 8:
        if (flt_phase_time == 1) {
            W->end_hp = -1;
            if (!(plr_land_flags & 0x1000000)) {
                W->end_time = sys_frame_count;
                if (flt_end_phase == 0)
                    flt_end_phase = flt_phase;
            }
            hud_alarm(0);
            hud_msg_post(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    hud_alert_counts[k] = 0;
            }
            hud_data->alt_warn_low = 0x7FFFFFFF;
            hud_data->alt_warn_high = 0x80000000;
            snd_stop(0x23);
            snd_stop(0x22);
            snd_stop_grouped();
            e = plr_land_flags;
            if (e & 0x1000000) {
                hud_banner_play(0x11);
                cdq_stream_ctl(0, 0xD00, 0x40);
                cdq_stream_ctl(1, 0, 6);
            } else if (flt_end_phase == 8) {
                hud_banner_play(0x14);
                cdq_stream_ctl(0, 0xD00, 0x40);
                cdq_stream_ctl(1, 0, 3);
            }
        }
        break;

    case 4:
        if (flt_phase_time == 1) {
            snd_stop(0x23);
            snd_stop(0x22);
            snd_stop_grouped();
            W->end_hp = hud_data->hp;
            W->end_time = sys_frame_count;
            hud_alarm(0);
            hud_msg_post(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    hud_alert_counts[k] = 0;
            }
            hud_data->alt_warn_low = 0x7FFFFFFF;
            hud_data->alt_warn_high = 0x80000000;
            if (flt_end_phase == 0)
                flt_end_phase = 4;
            if (flt_mission != 0x21) {
                a = 0x19;
                if ((unsigned)(flt_mission - 10) >= 2)
                    a = 0x15;
                hud_banner_play(a);
                if (flt_mission == 0x1F && evt_msg_accomplished[0] != 0) {
                    cdq_stream_ctl(0, 0xD00, 0x40);
                    cdq_stream_ctl(1, 0, 7);
                } else {
                    cdq_stream_ctl(0, 0xD00, 0x40);
                    cdq_stream_ctl(1, 0, 2);
                }
            } else {
                cdq_stream_ctl(2, 0, 0);
            }
        }
        if (flt_phase_time == 2 && evt_msg_accomplished[0] != 0 && flt_mission != 0x1F && flt_mission != 0x21)
            hud_msg_post(evt_msg_accomplished[0]);
        if (flt_mission == 0x1F && evt_msg_accomplished[0] != 0 && flt_phase_time == NTSC_PAL(0x163, 0x129))
            hud_msg_post(evt_msg_accomplished[0]);
        if (flt_mission == 0x21) {
            if (plr_stage == 5) {
                cdq_stream_ctl(0, 0xD00, 0x40);
                cdq_stream_ctl(1, 0, 8);
                hud_banner_play(0x15);
            } else if (plr_stage == 7 && plr_stage_time == NTSC_PAL(0x67, 0x30)) {
                hud_msg_post(evt_msg_accomplished[0]);
            }
        }
        break;

    case 0x100:
        if (plr_stage == 3) {
            if (plr_stage_time == 2) {
                hud_alarm(0);
                hud_msg_post(0);
                {
                    int k;
                    for (k = 0x13; k >= 0; k--)
                        hud_alert_counts[k] = 0;
                }
                hud_data->alt_warn_low = 0x7FFFFFFF;
                hud_data->alt_warn_high = 0x80000000;
                snd_stop(0x23);
                snd_stop(0x22);
            }
            if (plr_stage == 3) {
                if (plr_stage_time == 0x1E)
                    hud_banner_play(3);
                if (plr_stage == 3 && plr_stage_time >= 0x4C) {
                    plr_stage = 4;
                    plr_stage_time = 0;
                    hud_msg_post(USA_JPN(USA_FRG(0x36, 0x35), 0x35));
                    cdq_stream_ctl(0, 0xD80, 0x100);
                    cdq_stream_ctl(1, 1, 4);
                }
            }
        }
        if (plr_stage == 7 && plr_stage_time == 1) {
            if (plr_land_flags & 0x10000000) {
                hud_banner_play(0x12);
                hud_msg_post(USA_JPN(USA_FRG(0x37, 0x36), 0x36));
            } else {
                hud_banner_play(0x12);
            }
            cdq_stream_ctl(0, 0xD00, 0x40);
            cdq_stream_ctl(1, 0, 5);
        }
        break;
    }

    /* PERFRAME(timer): the message's time, down one a frame while not
       paused; its box fades in the last 6 (20 a frame). */
    if (hud_msg_timer != 0) {
        if ((hud_data->flags & 0x20) && (flt_options & 0x100)) {
#ifdef REGION_JAPAN
            hud_msg_draw_box(hud_msg_timer >= 5, 0, hud_msg_style, hud_msg_sprite_h);
#else
            hud_msg_draw_box(hud_msg_timer >= 5, hud_msg_timer < 6 ? hud_msg_timer * 20 : 0x80, hud_msg_style, hud_msg_sprite_h);
#endif
        }
        if (sys_paused == 0) {
            if (--hud_msg_timer == 0)
                hud_flags &= ~0x8000000;
        }
    }
#ifdef REGION_JAPAN
    else if ((hud_data->flags & 0x20) && (flt_options & 0x100)) {
        if ((!(flt_phase & 0x1C) && !((flt_phase & 0x100) && plr_stage == 7)) || hud_msg_queued != 0)
            hud_msg_draw_box(0, 0, hud_msg_style, 0);
    }
#endif

    if (hud_msg_queued != 0) {
        for (i = 0; i < hud_msg_queued; i++) {
            /* PERFRAME(timer): a queued message is posted on the step the
               phase's count equals its due count. */
            if (hud_msg_queue_id[i].w == flt_phase_time) {
                t = hud_msg_queue_id[i].tag;
                for (j = i + 1; j < hud_msg_queued; j++) {
                    hud_msg_queue_id[j - 1].tag = hud_msg_queue_id[j].tag;
                    hud_msg_queue_id[j - 1].w = hud_msg_queue_id[j].w;
                }
                i--;
                hud_msg_queued--;
                hud_msg_post(t);
            }
        }
    }

    /* PERFRAME(timer): the holds of the message's and the alarm's priority
       and the wait for the alarm's second sound, down one a frame. These
       three are the only HUD timers that do not test sys_paused: on the
       console they keep counting down while the game is paused. */
    if (hud_msg_hold != 0 && --hud_msg_hold == 0)
        hud_msg_prio = 0;
    if (hud_alarm_delay != 0 && --hud_alarm_delay == 0)
        snd_play(hud_alarm_snd2, 0x7F, 0x7F);
    if (hud_alarm_hold != 0 && --hud_alarm_hold == 0)
        hud_alarm_prio = 0;
}
#undef W

/* Per-frame HUD update: picks the clut and colour (hud_clut,
   hud_color) from the height band in flt_mission_info, counts down the f24 timer
   and the hud_shake shake, gets the target from hud_update_targets and stores it
   with its range class in hud_data radar_mode..radar_sel, scans the D_800B8790 entries
   for the lock state hud_missile_result and its cue, runs the warning tone states
   hud_tone_mode..hud_tone_timer and the random f84 countdown, and handles the
   events of stages 0x18, 0x19 and 0x21. It runs as the frame is drawn
   (hud_frame), paused too, and clears and sets the player's target each time
   (tgt_clear_player_target, tgt_set_player_target, tgt_update_player). */
void hud_update(void)
{
    int sp10;
    int sp14;
    int sp18;
    int *o;
    unsigned int x;
    int r;
    int y;
    int g;
    int b;
    int s3;
    int s2;
    int s4;
    int k;
    int f;

    o = (int *)obj_table[0];
    hud_data->n = 0;
    hud_missile_result = 0;
    if (o[10] < flt_mission_info->band_top && flt_mission_info->band_bottom < o[10]) {
        s4 = 0;
        x = 0x60;
        y = 0x1E4;
        r = 0;
        g = 0x80;
        b = 0;
        hud_blend_mode = 0;
        hud_flags |= 0x20000000;
    } else {
        s4 = 0;
        x = 0;
        y = 0x1E2;
        r = 0;
        g = 0x80;
        b = 0;
        hud_blend_mode = 1;
        hud_flags &= ~0x20000000;
    }

    if (sys_paused == 0 && flt_phase == 1) {
        /* PERFRAME(timer): the fuel is the mission's time: what is left of
           fuel_frames steps of the mode's count, less 0x5A, and the flight
           ends when the count passes it. */
        int t = sys_frame_count + 0x5A;
        hud_data->fuel = ((hud_data->fuel_frames - t) << 12) / (hud_data->fuel_frames - 0x5A);
        if (hud_data->fuel < 0) {
            hud_data->fuel = 0;
        }
        if (hud_data->fuel_frames < sys_frame_count && (flt_phase & 1)) {
            flt_ending = 1;
            flt_phase = 0x10;
            plr_stage_time = 0;
            plr_stage = 0;
            flt_phase_time = 0;
            hud_data->event_flags |= 4;
        }
    }
    hud_data->hp = (o[6] << 12) / hud_data->hp_max;
    s3 = tgt_player_threat(&sp10);
    if ((flt_phase & 1) && (flt_mission_flags & 0x1000)
        && ((flt_mission == 6 && obj_table[0]->m.pos.vy < (int)0xFF830000)
            || (flt_mission == 0x10 && obj_table[0]->m.pos.vy < (int)0xFFA24000))) {
        s3 = 0;
    }
    /* While tgt_player_threat finds a missile (returns 0) or the player is
       hit, 0x78C0 (red, as for the hit's shake below) or 0x7907 in the band;
       else the green palette above, 0x7880 outside the band, 0x7906 in it. */
    if (s3 == 0 || (obj_table[0]->flags & 0x3000)) {
        if (hud_flags & 0x20000000) {
            hud_clut = 0x7907;
        } else {
            hud_clut = 0x78C0;
        }
        hud_color = 0x80;
        hud_flags |= 0x10000000;
    } else {
        hud_clut = (y << 6) | (x >> 4);
        hud_color = r | (g << 8) | (b << 16);
        hud_flags &= ~0x10000000;
    }

    /* PERFRAME(pulse): a missile's hit (flag 0x1000, one step) shakes the
       HUD for 5 frames, an offset from hud_shake_offsets on each. */
    if ((obj_table[0]->flags & 0x1000) && hud_shake == 0) {
        hud_shake = 5;
    }
    if (hud_shake != 0) {
        if (sys_paused == 0) {
            hud_shake--;
            hud_center_x += hud_shake_offsets[hud_shake].x;
            hud_center_y += hud_shake_offsets[hud_shake].y;
        }
        hud_clut = 0x78C0;
        hud_color = 0x80;
    }

    k = 0;
    if (sys_paused == 0) {
        k = ((unsigned int)pad_pressed >> 8) & 2;
        if (pad_pressed & 0x100) {
            k = 1;
        }
    }
    tgt_clear_player_target();
    s2 = hud_update_targets(k, &sp14, &sp18);
    if (o[10] >> 11 < -0x2EE0) {
        sp18 = 1;
    }
    if (s2 >= 0) {
        tgt_set_player_target(s2);
        tgt_update_player();
    }

    if (o[5] != hud_missiles_used_prev) {
        int t = -1;
        int i;
        if (hud_missiles_used_prev < o[5]) {
            if (o[5] == 0xF) {
                hud_alarm(9);
            } else if (o[5] == 0) {
                hud_alarm(10);
            }
            for (i = hud_missiles_used_prev; i < o[5]; i++) {
                D_800B8790[i] = o[8];
            }
        } else {
            for (i = 0; i < hud_missiles_used_prev; i++) {
                int e = D_800B8790[i];
                int *q;
                if (e < 0) {
                    continue;
                }
                q = (int *)obj_table[e];
                if (q[6] <= 0 && !(q[0] & 0x1000)) {
                    continue;
                }
                if (q[0] & 0x40000) {
                    continue;
                }
                if (q[0] & 0x1000) {
                    t = e;
                    if (q[6] <= 0) {
                        hud_missile_result = 3;
                    } else if (hud_missile_result < 2) {
                        hud_missile_result = 2;
                    }
                } else if (q[6] > 0 && hud_missile_result == 0) {
                    hud_missile_result = 1;
                }
            }
            if (hud_missile_result - 2 < 2) {
                int *e = (int *)obj_table[t];
                int s;
                int a;
                if (hud_missile_result == 2) {
                    int tb[4] = { 13, 14, 17, 18 };
                    /* PERFRAME(every): the message is picked from four by
                       the mode's step count and the target's number. */
                    s = tb[(sys_frame_count + *(short *)((char *)e + 0x8C)) & 3];
                } else {
                    if (e[0] & 1) {
                        s = 0x12;
                        if (*(short *)((char *)e + 0x90) >= 5) {
                            a = 6;
                        } else {
                            int t1[6] = { 13, 14, 15, 16, 17, 18 };
                            int t2[6] = { 5, 5, 7, 5, 6, 6 };
                            short n = *(short *)((char *)e + 0x8C) % 6;
                            s = t1[n];
                            a = t2[n];
                        }
                    } else {
                        int t1[5] = { 13, 14, 16, 17, 18 };
                        int t2[5] = { 5, 5, 5, 6, 6 };
                        short n = *(short *)((char *)e + 0x8C) % 5;
                        s = t1[n];
                        a = t2[n];
                    }
                    if (hud_missile_result == 3) {
                        hud_banner_play(a);
                    }
                }
                hud_msg_post(s);
            }
        }
    }
    hud_missiles_used_prev = o[5];

    if (s2 >= 0 && (!(obj_table[s2]->flags & 0x20) || tgt_detect_range * 2 / 3 >= obj_table[s2]->plr_dist)) {
        s4 = hud_actor_range_class(s2);
    } else if (sp14 >= 0) {
        s4 = hud_actor_range_class(sp14);
    }
    if (s3 == 1) {
        s4 = hud_range_class(sp10);
    }
    if (s3 == 0) {
        s4 = 2;
    }
    if (flt_phase == 0x100) {
        s4 = hud_range_class(hud_data->runway_dist);
    }
    if (s3 == 0) {
        hud_tone_mode = 2;
    } else if (s3 == 1) {
        hud_tone_mode = s3;
    } else {
        hud_tone_mode = 0;
    }
    if (flt_phase != 1) {
        hud_tone_mode = 0;
    }
    switch ((unsigned int)hud_tone_mode) {
    case 0:
        if (hud_tone_prev != 0) {
            snd_stop(0x22);
        }
        break;
    case 1:
        if (hud_tone_prev != hud_tone_mode) {
            /* PERFRAME(timer): the warning tone's period, 5 frames and more
               with the threat's distance (>> 10); it sounds when the count
               equals hud_tone_mode and stops at 0. snd_play is called while
               the timer stands, so on the console, paused, the tone restarts
               on every frame drawn. */
            hud_tone_timer = (sp10 >> 10) + 5;
        }
        if (hud_tone_timer == hud_tone_mode) {
            int v = 0x5F - (sp10 >> 10) * 4;
            if (v < 0) {
                v = 0;
            }
            v += 0x10;
            snd_play(0x22, v, v);
        }
        if (hud_tone_timer == 0) {
            snd_stop(0x22);
        }
        if (sys_paused == 0) {
            if (--hud_tone_timer < 0) {
                hud_tone_timer = (sp10 >> 10) + 5;
            }
        }
        break;
    case 2:
        if (hud_tone_prev != hud_tone_mode) {
            snd_play(0x22, 0x7F, 0x7F);
        }
        break;
    }
    hud_tone_prev = hud_tone_mode;
    hud_data->radar_mode = s4;
    hud_data->radar_tgt = s2;
    if (s2 < 0) {
        hud_data->radar_lock = sp14;
    } else {
        hud_data->radar_lock = -1;
    }
    hud_data->radar_sel = -1;
    hud_update_alerts(s3);
    if (hud_data->flags & 0x40) {
        hud_draw_alerts();
    }
    if (hud_data->flags & 4) {
        if (cam_target == 0) {
            hud_draw_gauges();
        }
        if (cam_mode != 2) {
            hud_draw_main();
            hud_draw_gunsight(s2, sp18);
        }
    }
    hud_flush_small_text();

    if (hud_data->radar_clear == 0 && sys_paused == 0) {
        /* PERFRAME(timer): the jammed radar shows for a random number of
           frames (under 18, 14 or 10 by level) and hides for another (under
           60, 75 or 90), each drawn from rand when the last runs out,
           counted down one a frame drawn. The draws are of the BIOS's rand,
           which the logic shares. */
        if (hud_data->jam_timer == 0) {
            int t1[3] = { 18, 14, 10 };
            int t2[3] = { 60, 75, 90 };
            if ((hud_data->radar_visible = (hud_data->radar_visible == 0)) != 0) {
                hud_data->jam_timer = rand() / (0x8000 / t1[flt_level]) % t1[flt_level];
            } else {
                hud_data->jam_timer = rand() / (0x8000 / t2[flt_level]) % t2[flt_level];
            }
        } else {
            hud_data->jam_timer = hud_data->jam_timer - 1;
        }
        hud_data->jam_noise = 1;
        if (flt_mission == 0x17 && obj_table[0]->m.pos.vy < (int)0xFC568000) {
            hud_data->jam_noise = 0;
            hud_data->radar_visible = 1;
        }
    }

    if (flt_mission == 0x18 && ((f = hud_data->event_flags) & 1)) {
        int *q = (int *)obj_table[2];
        if (q[3] <= 0x1116F) {
            hud_data->event_flags = f & ~1;
            obj_ai_off_2_3(q);
            hud_msg_post(USA_JPN(USA_FRG(0x41, 0x3F), 0x40));
            hud_banner_play(0x17);
            hud_data->alt_warn_high = 0x80000000;
            evt_switch_music();
        } else if ((q = (int *)obj_table[0])[10] < (int)0xFFC18000) {
            hud_data->event_flags = f & ~1;
            obj_wake_all(q);
            hud_msg_post(USA_JPN(USA_FRG(0x45, 0x42), 0x42));
            hud_alarm(11);
            hud_banner_play(0x18);
            hud_data->alt_warn_high = 0x80000000;
            evt_switch_music();
        }
    } else if (flt_mission == 0x19 && (flt_phase & 1)) {
        /* PERFRAME(timer): mission 0x19's events at exact steps of the
           mode's count, with the PAL releases' own. Read from the draw, so
           after the step's increment: == n is the end of the step that
           completes n. evt_switch_music is called at an exact count too, so
           on the console, paused, once on every frame drawn while the count
           holds. */
        if (sys_frame_count == NTSC_PAL(0x14DC, 0x1162)) {
            hud_msg_post(USA_JPN(USA_FRG(0x5A, 0x54), 0x54));
            evt_switch_music();
        }
        if (sys_frame_count == NTSC_PAL(0x1554, 0x11C6)) {
            hud_banner_play(0xF);
            hud_data->event_flags |= 8;
        }
        if (sys_frame_count == NTSC_PAL(0x1C20, 0x1770)) {
            hud_banner_play(8);
        }
        if (sys_frame_count == NTSC_PAL(0x1FA4, 0x1A5E)) {
            hud_msg_post(USA_JPN(USA_FRG(0x5D, 0x57), 0x57));
            hud_banner_play(0xA);
        }
    } else if (flt_mission == 0x21 && (obj_table[2]->flags & 0x100)) {
        hud_data->event_flags |= 8;
    }
}

/* HUD readouts: altitude and speed (feet or metres by hud_flags sign),
   time left, fills fields of hud_data from the object p (scaled p[1] and p[12],
   counters from sys_frame_count), updates the hud_flags bits, and when
   plr_stage is 3 or 4 sets a point (f64) between land_rect and the
   results of vec_distance/vec_local_angles for it (f58-f60). Of what it
   works out, the game reads hud_alt_agl, the height above the ground
   (hud_update_alerts' ground warning); the angles f18, f1C, f20 and
   hud_map_angle are only drawn (the ladder, the tapes, the radar). The
   angles it copies (words 4 to 6 of the object) are those mat_to_angles
   worked out from the attitude matrix, which cuts toward zero, so they can
   differ by a step from the nearest rounding of the attitude. */
void hud_update_readouts(int *arg) {
    short sv[2];
    int *o = (int *)obj_table[0];
    int *p = arg;
    int *q = p + 4;
    int v, d, k, a, s0, s1, s2, s3;

    if (hud_flags >= 0) {
        hud_data->alt_readout = (-p[1] >> 11) * 100;
    } else {
        hud_data->alt_readout = (-p[1] >> 9) * 3281 / 40;
    }
    if (hud_data->alt_readout < 0) {
        hud_data->alt_readout = 0;
    }
    /* PERFRAME(timer): steps to seconds and minutes: 30 and 1800 to one (25
       and 1500 in the PAL releases), the one place a step's length is
       written down. */
    hud_data->time_left_sec = (hud_data->time_end_frames - sys_frame_count + NTSC_PAL(29, 24)) / NTSC_PAL(30, 25);
    hud_data->clock_min = (hud_data->clock_base_frames + sys_frame_count + NTSC_PAL(29, 24)) / NTSC_PAL(1800, 1500);
    if (flt_mission_info->time_warn_sec != 0
        && flt_mission_info->time_limit_sec - hud_data->time_left_sec >= flt_mission_info->time_warn_sec) {
        if (flt_mission_info->time_warn_mode == 1) {
            hud_flags = (hud_flags & ~0x40000) | 0x20000;
        } else if (flt_mission_info->time_warn_mode == 2) {
            hud_flags &= ~0x40000;
            hud_flags &= ~0x20000;
        } else {
            hud_flags |= 0x40000;
        }
    }
    if (hud_flags >= 0) {
        hud_data->speed_readout = arg[12] * 527 / 100;
    } else {
        hud_data->speed_readout = arg[12] * 327 / 100;
    }
    hud_data->f18 = q[1];
    hud_data->f1C = q[0];
    hud_data->f20 = q[2];
    v = map_ground_height(arg);
    hud_map_center = p;
    hud_alt_agl = p[1] - v;
    hud_map_angle = q[1];
    if (flt_phase != 0x100) {
        hud_data->msl_icon_n = o[0x134 / 4] - o[5];
        if (hud_data->msl_icon_n < 0) {
            hud_data->msl_icon_n = 0;
        }
        if (o[0x138 / 4] < hud_data->msl_icon_n) {
            hud_data->msl_icon_n = o[0x138 / 4];
        }
    } else {
        hud_data->msl_icon_n = 0;
    }
    if (flt_phase & 0x100) {
        if (plr_stage == 1 && plr_stage_time < 3) {
            hud_reset_state();
            obj_deactivate_marked();
            hud_msg_post(0);
        }
        if (plr_stage == 3 || plr_stage == 4) {
            if (plr_stage == 3) {
                /* PERFRAME(timer): 0x960 steps (80 s) for the landing. */
                hud_data->time_end_frames = sys_frame_count + 0x960;
                if (plr_stage_time < 3) {
                    int d, h, m;
                    hud_reset_state();
                    hud_flags = (hud_flags & 0xFFD9FFFF) | 0x188000;
                    d = land_rect.x0 - land_rect.x1;
                    h = (d < 0 ? land_rect.x1 - land_rect.x0 : d) / 2;
                    hud_data->runway_x = (land_rect.x0 < land_rect.x1 ? land_rect.x0 : land_rect.x1) + h;
                    if (plr_land_flags & 0x10000000) {
                        hud_data->runway_x += 0x42000;
                    }
                    hud_data->runway_y = map_ground_height(&hud_data->runway_x);
                }
            }
            d = land_rect.z0 - land_rect.z1;
            if (d >= 0) {
                k = d * 98 / 100;
            } else {
                k = (land_rect.z1 - land_rect.z0) * 98 / 100;
            }
            if ((land_rect.z0 + land_rect.z1) >> 1 < p[2] || (plr_land_flags & 0x10000000)) {
                HudData *g = hud_data;
                int m = land_rect.z0;
                if (m < land_rect.z1) {
                    m = land_rect.z1;
                }
                g->runway_z = m - k;
                if (g->runway_z < o[11]) {
                    s1 = vec_distance(o + 9, &g->runway_x);
                    s2 = (hud_data->runway_x - o[9]) >> 11;
                    s0 = s1 * 9715 / 100000 + (o[10] >> 11);
                    vec_local_angles(o + 13, o + 9, &hud_data->runway_x, sv);
                    s3 = sv[1];
                } else {
                    s1 = vec_distance(o + 9, &g->runway_x); s0 = 0; s2 = 0; s3 = 0;
                }
            } else {
                HudData *g = hud_data;
                int m = land_rect.z0;
                if (land_rect.z1 < m) {
                    m = land_rect.z1;
                }
                g->runway_z = m + k;
                if (o[11] < g->runway_z) {
                    vec_local_angles(o + 13, o + 9, &g->runway_x, sv);
                    s3 = sv[1];
                    s1 = vec_distance(o + 9, &hud_data->runway_x);
                    s2 = (o[9] - hud_data->runway_x) >> 11;
                    s0 = s1 * 9715 / 100000 + (o[10] >> 11);
                } else {
                    s1 = vec_distance(o + 9, &g->runway_x); s0 = 0; s2 = 0; s3 = 0;
                }
            }
            if (abs(o[15]) >= 0x4E3) {
                s0 = 0;
                s2 = 0;
            }
            a = abs(s3);
            if (a < 0x400) {
                v = 0x400 - a;
            } else {
                v = -a + 0x400;
            }
            hud_data->ils_vertical = s0;
            hud_data->runway_dist = s1;
            hud_data->ils_lateral = s2 * v >> 10;
        }
    }
}
