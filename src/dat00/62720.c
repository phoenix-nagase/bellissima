#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared per unit: other units index D_800B83E8 with lui; this function
   reaches it as a scalar with $gp and its second byte with lui. */
unsigned char D_800B83E8;
extern unsigned char D_800B83E9[];

#ifdef REGION_USA /* REGION(data): defined for USA only; the other releases differ here and keep the range as assembly */
/* 62720's .data, 0x800AE97C-0x800AEC74. */
extern char D_800B74C4[];
extern char D_800B74D4[];
extern char D_800B74DC[];
extern char D_800B74E4[];
extern char D_800B74EC[];
extern char save_str_card_error[];
extern char save_str_data_error[];
extern char save_str_no_card[];
extern char save_str_no_error[];
extern char save_str_no_file[];
extern char save_str_no_space[];
extern char save_str_unformatted[];
extern char sndtest_str_a_fresh_youngster[];
extern char sndtest_str_aerial_hawk[];
extern char sndtest_str_aim_high[];
extern char sndtest_str_bear_tracks[];
extern char sndtest_str_blow_away[];
extern char sndtest_str_briefing[];
extern char sndtest_str_completion[];
extern char sndtest_str_dead_end[];
extern char sndtest_str_dynapolis[];
extern char sndtest_str_dystopia[];
extern char sndtest_str_el_dorado[];
extern char sndtest_str_elemental_particle[];
extern char sndtest_str_ending_atract[];
extern char sndtest_str_fire_away[];
extern char sndtest_str_fire_youngman[];
extern char sndtest_str_into_the_geo[];
extern char sndtest_str_lightning_speed[];
extern char sndtest_str_lode_stone[];
extern char sndtest_str_melt_down[];
extern char sndtest_str_night_and_day[];
extern char sndtest_str_on_the_sly[];
extern char sndtest_str_rising_high[];
extern char sndtest_str_sunset_glow[];
extern char sndtest_str_warning_line[];
char save_icon_clut[32] = {
    -1, -1, 0x1D, 0x80, 0x7B, 0xEF, 0x39, 0xE7,
    0xB5, 0xD6, 0xD3, 0x98, 0x13, 0x80, 0x31, 0xC6,
    0x0C, 0x80, 0x4A, 0xA9, 0xC6, 0x98, 6, 0x80,
    0, 0, 0, 0x88, 0, 0x80, 0, 0x88,
};
char save_icon_0[128] = {
    0xCC, 0xCC, 0x2A, 0x22, 0x22, 0x22, 0xCC, 0xCC,
    0xCC, 0x2C, 0x12, 0x11, 0x11, 0x11, 0xD7, 0xCC,
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x11, 0x71, 0xCD,
    0x2C, 0x11, 0x11, 0x11, 0x11, 0x71, 0x11, 0xD7,
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x17, 0x17, 0xD7,
    0xCC, 0x2C, 0x11, 0x51, 0x51, 0x51, 0x71, 0x71,
    0xCC, 0x12, 0x66, 0x16, 0x25, 0x15, 0x75, 0x75,
    0x2C, 0x61, 0xAA, 0x6A, 0x61, 0x62, 0x76, 0x75,
    0xCC, 0xD4, 0xDD, 0x3D, 0x66, 0x25, 0x76, 0x77,
    0x2C, 0xA7, 0xCD, 0x3C, 0x66, 0x26, 0x36, 0xA7,
    0x82, 0x83, 0xCA, 0x3C, 0x68, 0x38, 0x38, 0xD7,
    0x34, 0x38, 0x77, 0x83, 0x86, 0x96, 0x77, 0xDA,
    0x84, 0x73, 0xB3, 0x88, 0x88, 0x98, 0xA7, 0xCD,
    0x7D, 0x88, 0x88, 0x88, 0x88, 0x99, 0xDA, 0xCC,
    0xDC, 0xB7, 0xBB, 0xBB, 0x99, 0xDD, 0xCD, 0xCC,
    0xCC, 0x7D, 0x77, 0x99, 0xDD, 0xCC, 0xCC, 0xCC,
};
char save_icon_1[128] = {
    0xCC, 0xCC, 0x2A, 0x22, 0x22, 0x22, 0xCC, 0xCC,
    0xCC, 0x2C, 0x12, 0x11, 0x11, 0x11, 0xD7, 0xCC,
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x11, 0x71, 0xCD,
    0x2C, 0x11, 0x11, 0x11, 0x11, 0x71, 0x11, 0xD7,
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x17, 0x17, 0xD7,
    0xCC, 0x2C, 0x11, 0x51, 0x51, 0xA1, 0xAA, 0x71,
    0xCC, 0x12, 0x66, 0x16, 0x25, 0x3A, 0x73, 0x7A,
    0x2C, 0x61, 0xAA, 0x6A, 0xA1, 0x70, 0x37, 0x7A,
    0xCC, 0xD4, 0xDD, 0x3D, 0x66, 0xAA, 0x73, 0x7A,
    0x2C, 0xA7, 0xCD, 0x3C, 0x66, 0x3A, 0xA3, 0xA7,
    0x82, 0x83, 0xCA, 0x3C, 0xA8, 0x70, 0x3A, 0xD7,
    0x34, 0x38, 0x77, 0x83, 0x3A, 0x33, 0xA7, 0xDA,
    0x84, 0x73, 0xB3, 0x88, 0x3A, 0x33, 0xAA, 0xCD,
    0x7D, 0x88, 0x88, 0x88, 0xAA, 0xAA, 0xDA, 0xCC,
    0xDC, 0xB7, 0xBB, 0xBB, 0x99, 0xDD, 0xCD, 0xCC,
    0xCC, 0x7D, 0x77, 0x99, 0xDD, 0xCC, 0xCC, 0xCC,
};
char save_icon_2[128] = {
    0xCC, 0xCC, 0x2A, 0x22, 0x22, 0x22, 0xCC, 0xCC,
    0xCC, 0x2C, 0x12, 0x11, 0x11, 0x11, 0xD7, 0xCC,
    0xCC, 0x12, 0x11, 0x11, 0x11, 0xDD, 0xDD, 0xCD,
    0x2C, 0x11, 0x11, 0x11, 0xD1, 2, 0x20, 0xDD,
    0xCC, 0x12, 0x11, 0x11, 0x0D, 0x33, 0x43, 0xD2,
    0xCC, 0x2C, 0x11, 0xD1, 0x30, 0xA7, 0x37, 0xD7,
    0xCC, 0x12, 0x66, 0xD6, 0x32, 0xDA, 0x34, 0xD7,
    0x2C, 0x61, 0xAA, 0xDA, 0xDD, 0x2D, 0x73, 0x7D,
    0xCC, 0xD4, 0xDD, 0x3D, 0xD6, 0x32, 0xD7, 0x77,
    0x2C, 0xA7, 0xCD, 0x3C, 0x0D, 0x73, 0x3D, 0xA7,
    0x82, 0x83, 0xCA, 0xDC, 0x30, 0xD7, 0x38, 0xD7,
    0x34, 0x38, 0x77, 0x0D, 0x73, 0xDD, 0x7D, 0xDA,
    0x84, 0x73, 0xD3, 0x34, 0x33, 0x33, 0xD7, 0xCD,
    0x7D, 0x88, 0xD8, 0x33, 0x33, 0x73, 0xDD, 0xCC,
    0xDC, 0xB7, 0xDB, 0x77, 0x77, 0xD7, 0xCD, 0xCC,
    0xCC, 0x7D, 0xD7, 0xDD, 0xDD, 0xDD, 0xCC, 0xCC,
};
int save_status_msgs[11] = {
    (int)save_str_no_error,
    (int)save_str_no_card,
    (int)save_str_unformatted,
    (int)save_str_card_error,
    (int)save_str_no_space,
    (int)D_800B74C4,
    (int)save_str_card_error,
    (int)save_str_no_file,
    (int)save_str_card_error,
    (int)save_str_card_error,
    (int)save_str_data_error,
};
int viewer_obj_ids[0x2F] = {
    0, 3, 0x19, 0x21, 6, 1, 8, 0x1D,
    0x16, 4, 9, 0xC, 0x23, 0xF, 0xE, 5,
    0x10, 7, 0x14, 0x12, 0xD, 0x20, 0x22, 0x11,
    0x1A, 0x15, 0x13, 2, 0xA, 0x18, 0x1B, 0xB,
    0x1C, 0x17, 0x24, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
    0x2F, 0x35, 0x30, 0x31, 0x26, 0x27, 0x28,
};
char *sndtest_track_names[28] = {
    D_800B74EC,
    sndtest_str_lightning_speed,
    sndtest_str_dystopia,
    D_800B74E4,
    sndtest_str_briefing,
    sndtest_str_lode_stone,
    sndtest_str_aim_high,
    sndtest_str_el_dorado,
    sndtest_str_fire_away,
    sndtest_str_bear_tracks,
    sndtest_str_rising_high,
    sndtest_str_on_the_sly,
    sndtest_str_dead_end,
    sndtest_str_warning_line,
    sndtest_str_melt_down,
    sndtest_str_fire_youngman,
    sndtest_str_elemental_particle,
    sndtest_str_blow_away,
    sndtest_str_aerial_hawk,
    sndtest_str_into_the_geo,
    sndtest_str_night_and_day,
    sndtest_str_sunset_glow,
    sndtest_str_dynapolis,
    sndtest_str_completion,
    D_800B74DC,
    sndtest_str_a_fresh_youngster,
    D_800B74D4,
    sndtest_str_ending_atract,
};
#else
extern char save_icon_clut[];
extern char save_icon_0[];
extern char save_icon_1[];
extern char save_icon_2[];
extern int save_status_msgs[];
extern int viewer_obj_ids[0x2F];
extern char *sndtest_track_names[];
#endif

/* 62720's uninitialised data: commons, which the linker places. */
int viewer_sel;
int viewer_model;
int sndtest_track;
int sndtest_cursor;
int sndtest_playing;
int sndtest_heap_save;
int sndtest_wave_buf;
int sndtest_wave_half;
char *sndtest_peak_l[2];
int sndtest_line_count;
int sndtest_view;
int viewer_entry;
int viewer_text;
int viewer_mdl;

/* Number of files on the card in port, slot: reads the directory
   (firstfile/nextfile on card_dir_fmt, "bu%1d%1d:*") into card_dir. */
int card_dir_count(int port, int slot) {
    char path[32];
    DIRENTRY *dir;
    int count = 0;

    sprintf(path, card_dir_fmt, port, slot);
    dir = card_dir;
    if (firstfile(path, dir) == dir) {
        do {
            count++;
            dir++;
        } while (nextfile(dir) == dir);
    }
    return count;
}

/* Free blocks on a card: fifteen less the 8 KB blocks taken by the first
   count directory entries. */
int card_free_blocks(int count) {
    int i;
    int used = 0;

    for (i = 0; i < count; i++) {
        used += (card_dir + i)->size;
    }
    used = used / 8192;
    return 15 - used;
}

/* Whether the directory's first count entries include the named file. Names
   are compared up to the end of the one given, at most 21 characters. */
int card_dir_has_file(int count, char *name) {
    int i;
    int found = 0;
    int diff;
    int j;

    for (i = 0; i < count; i++) {
        diff = 0;
        for (j = 0; j < 21; j++) {
            if (name[j] == 0) {
                break;
            }
            if (name[j] != card_dir[i].name[j]) {
                diff++;
                break;
            }
        }
        if (diff == 0) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Reads blocks 8 KB blocks of the named file into buf, waiting on the card
   events; 0 on success, -1 on failure. */
int card_read_file(int port, int slot, char *name, void *buf, int blocks) {
    char path[32];
    int fd;
    int ret;
    int size;

    sprintf(path, card_file_fmt, port, slot, name);
    size = blocks * 8192;
    fd = open(path, 0x8001);
    if (fd != -1) {
        card_clear_sw_events();
        read(fd, buf, size);
        while ((ret = card_test_sw_event()) == 0) {
        }
        if (ret == 1) {
            ret = 0;
        } else {
            ret = -1;
        }
        close(fd);
    } else {
        ret = -1;
    }
    return ret;
}

/* Writes blocks 8 KB blocks from buf to the named file, first creating it
   with that many blocks when create is 1; 0 on success, -1 on failure. */
int card_write_file(int port, int slot, char *name, void *buf, int blocks, int create) {
    char path[32];
    int fd;
    int ret;
    int size;

    sprintf(path, card_file_fmt, port, slot, name);
    if (create == 1) {
        fd = open(path, (blocks << 16) | 0x200);
        if (fd == -1) {
            return -1;
        }
        close(fd);
    }
    size = blocks * 8192;
    fd = open(path, 0x8002);
    if (fd != -1) {
        card_clear_sw_events();
        write(fd, buf, size);
        while ((ret = card_test_sw_event()) == 0) {
        }
        if (ret == 1) {
            ret = 0;
        } else {
            ret = -1;
        }
        close(fd);
    } else {
        ret = -1;
    }
    return ret;
}

/* Check a card and, if it is usable, load its directory: 1 ready, 2 new card,
   -1 none, -2 unformatted, -3 error. A new card is cleared first. */
int card_load_dir(int port, int slot) {
    int chan = port * 16 + slot;
    int ret;

    _card_info(chan);
    switch (card_wait_sw_event()) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = 2;
        card_clear_hw_events();
        _card_clear(chan);
        card_wait_hw_event();
        break;
    default:
        ret = -3;
        break;
    }
    if (ret == -1 || ret == -3) {
        return ret;
    }
    card_clear_sw_events();
    _card_load(chan);
    switch (card_wait_sw_event()) {
    case 1:
        break;
    case 2:
        ret = -3;
        break;
    case 3:
        ret = -1;
        break;
    case 4:
        ret = -2;
        break;
    default:
        ret = -3;
        break;
    }
    return ret;
}

/* Formats the card ("bu%1d%1d:"): 1 done, -1 none, -3 error. */
int card_format(int port, int slot) {
    char path[8];
    int ret;

    sprintf(path, card_dev_fmt, port, slot);
    card_clear_hw_events();
    format(path);
    ret = card_wait_hw_event();
    switch (ret) {
    case 1:
        break;
    case 3:
        ret = -1;
        break;
    default:
        ret = -3;
        break;
    }
    return ret;
}

/* Check a card: 1 present, 2 newly inserted, -1 timeout (none), -3 error. */
int card_check(int port, int slot) {
    _card_info(port * 16 + slot);
    switch (card_wait_sw_event()) {
    case 1:
        return 1;
    case 2:
        return -3;
    case 3:
        return -1;
    case 4:
        return 2;
    }
    return -3;
}

/* Opens the card events (card_init), then fills the save file header at
   game_state + 0xE30: the "SC" magic, icon flag 0x13 (three frames; 0x11,
   one frame, in Europe), one block, the title save_title, and the icon
   palette and three icon frames. */
void save_init(int a)
{
    int i;
    char *p;
    char *q;
    char *r;

    card_init(a);

    i = 0x1B;
    p = (char *)game_state;
    q = p + 0xE30;

    p[0xE30] = 0x53;
    p[0xE31] = 0x43;
#ifdef REGION_EUROPE
    p[0xE32] = 0x11;
#else
    p[0xE32] = 0x13;
#endif
    p[0xE33] = 0x01;

    memcpy(p + 0xE34, save_title, 0x15);

    r = p + 0xE4B;
    for (; i >= 0; i--, r--)
        r[0x44] = 0;

    memcpy(q + 0x60, save_icon_clut, 0x20);
    memcpy(q + 0x80, save_icon_0, 0x80);
    memcpy(q + 0x100, save_icon_1, 0x80);
    memcpy(q + 0x180, save_icon_2, 0x80);
}

/* Checks for the card (save_probe) and keeps the status in save_status. */
int save_check_card(void) { return save_status = save_probe(); }

/* Reads the save file to the heap top (save_read_file) and, when it read,
   copies its parts into the game state: the 0x200-byte header to +0xE30, the
   0x360-byte record to +0x1030, the eight 0x21C-byte slots to +0x1390 and
   the two backups to +0x2470 and +0x27D0. Returns save_status. */
int save_read_card(void)
{
    SaveFile *p;
    int i;

    p = (SaveFile *)sys_heap_alloc(0);
    save_status = save_read_file((char *)p);
    if (save_status == 0) {
        memcpy((char *)((int)game_state + 0xE30), p, 0x200); /* FAKE(expr): file.head through an int, so the inline copy does not assume it aligned */
        game_state->file.sys = p->sys;

        for (i = 0; i < 8; i++)
            game_state->file.slot[i] = p->slot[i];

        game_state->file.sys_bak = p->sys_bak;
        game_state->file.slot_bak = p->slot_bak;
    }
    return save_status;
}

/* Writes the save file from the game state at +0xE30 (save_write_file);
   returns the status, also kept in save_status. */
int save_write_card(void) { return save_status = save_write_file((char *)&game_state->file); }

/* Opens the card, formatting it if it is unformatted (save_open_format);
   returns the status, also kept in save_status. */
int save_format_card(void) { return save_status = save_open_format(); }

/* Sets save_status to 4 (card full) when the card has no free block and no
   save file; returns save_status. */
int save_check_space(void) {
    SaveTitle buf;
    int a;
    int b;
    int c;

    buf = *(SaveTitle *)save_file_name;

    a = card_dir_count(0, 0);
    b = card_free_blocks(a);
    c = card_dir_has_file(a, (char *)(&buf));

    if (b <= 0 && c == 0)
        save_status = 4;

    return save_status;
}

/* Checks the card in port 0, slot 0 up to three times while it reports an
   error; status 1 none, 3 error, 9 new card, 0 present. */
int save_probe(void) {
    int i;
    int r;
    for (i = 0; i < 3; i++) {
        r = card_check(0, 0);
        if (r != -3) break;
    }
    switch (r) {
    case -1: return 1;
    case 2: return 9;
    case -3: return 3;
    }
    return 0;
}

/* Check the card in port 0, slot 0, retrying while it reports an error, and
   turn the answer into a status: 1 none, 2 unformatted, 3 error, 9 new card,
   0 ready. */
int save_open(void) {
    int i;
    int ret;

    i = 0;
    do {
        ret = card_load_dir(0, 0);
        if (ret != -3) {
            break;
        }
        i++;
    } while (i < 3);
    switch (ret) {
    case -1:
        return 1;
    case -2:
        return 2;
    case -3:
        return 3;
    case 2:
        return 9;
    }
    return 0;
}

/* Check the card, and when it reports unformatted, retry the format up to three
   times; returns 0 when the format succeeded, 1 or 3 on the two failures. */
int save_open_format(void) {
    int i;
    int ret;

    ret = save_open();
    if (ret != 2) {
        return ret;
    }
    i = 0;
    do {
        ret = card_format(0, 0);
        if (ret != -3) {
            break;
        }
        i++;
    } while (i < 3);
    switch (ret) {
    case 1:
        return 0;
    case -1:
        return 1;
    case -3:
        return 3;
    }
}

/* Reads the one-block save file save_file_name into buf (three tries):
   0 read, 7 no save file, 8 read failed, or save_open's status. */
int save_read_file(char *save) {
    char name[21];
    int status;
    int i;

    *(SaveTitle *)name = *(SaveTitle *)save_file_name;
    status = save_open();
    if (status != 0 && status != 9) {
        return status;
    }
    if (card_dir_has_file(card_dir_count(0, 0), name) == 0) {
        return 7;
    }
    for (i = 0; i < 3; i++) {
        if (card_read_file(0, 0, name, save, 1) >= 0) {
            return 0;
        }
    }
    return 8;
}

/* Writes p as the one-block save file save_file_name (three tries), creating
   it when absent: 0 written, 4 no free block, 6 write failed, or save_open's
   status. */
int save_write_file(char *p) {
    char name[21];
    int id;
    int slot;
    int ret;
    int i;

    memcpy(name, save_file_name, 21);

    ret = save_open();
    if (ret != 0)
        return ret;

    id = card_dir_count(0, 0);
    slot = card_free_blocks(id);
    ret = card_dir_has_file(id, name);

    if (slot <= 0 && ret == 0)
        return 4;
    if (ret == 0) {
        for (i = 0; i < 3; i++) {
            if (card_write_file(0, 0, name, p, 1, 1) >= 0)
                return 0;
        }
        return 6;
    }
    for (i = 0; i < 3; i++) {
        if (card_write_file(0, 0, name, p, 1, 0) >= 0)
            return 0;
    }
    return 6;
}

#ifdef REGION_JAPAN
/* Japan: loads the glyphs of the eleven save status captions. */
void save_load_status_captions(void)
{
    int i;

    for (i = 0; i < 0xB; i++)
        caption_glyphs_load(D_800B0E54[i]);
}
#endif

/* Prints the message for save status i (save_status_msgs) at 60, 180;
   France and Germany first show its caption (func_8008BFE8). */
void save_draw_status(int i) {
    MENU_CAPTION(D_800B0E54[i]);
    menu_print(save_status_msgs[i], 0x3C, 0xB4);
}

/* LZSS decompression; returns the end of the output. The stream starts with
   the number of bits of each back-reference that are the distance — the rest
   are the length — and then runs of eight items, each run led by a flag byte
   read from bit 0 up, 1 for a literal byte and 0 for a two-byte big-endian
   back-reference. A set bit above the last item ends the run; a zero flag byte
   ends the stream. A distance or length of zero stands for the largest. */
u8 *lzss_decode(u8 *src, u8 *dst) {
    int shift;
    u8 flags;
    int mask;
    int maxlen;
    int bit;
    int word;
    int dist;
    int len;
    u8 *from;
    int i;
    int high;

    shift = *src++;
    flags = *src++;
    mask = (1 << shift) - 1;
    maxlen = 1 << (16 - shift);
    while (flags != 0) { bit = flags & 1; while ((flags >>= 1) != 0) { if (bit) {
                *dst++ = *src++;
            } else {
                high = *src++; word = *src++ | (high << 8);
                dist = word & mask;
                if (dist == 0) {
                    dist = mask + 1;
                }
                len = word >> shift;
                if (len == 0) {
                    len = maxlen;
                }
                from = dst - dist;
                for (i = 0; i < len; i++) {
                    *dst++ = *from++;
                }
            } bit = flags & 1; } flags = *src++; }
    return dst;
}

/* Allocates the two full-screen textured quads (one per frame buffer) that
   viewer_draw_model links at the back of the ordering table. */
void viewer_init_bg(void) {
    int i;
    viewer_bg = (POLY_FT4 *)sys_heap_alloc(0x50);
    for (i = 0; i < 2; i++) {
        POLY_FT4 *p = viewer_bg + i;
        *(unsigned *)p = 0x9000000;
        ((unsigned *)p)[1] = 0x2C505860;
        p->tpage = 5;
        p->clut = 0x7B90;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xFF;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xF0;
        p->u3 = 0xFF;
        p->v3 = 0xF0;
        p->x0 = 0x20;
        p->y0 = 0;
        p->x1 = 0x11F;
        p->y1 = 0;
        p->x2 = 0x20;
        p->y2 = 0x1E0;
        p->x3 = 0x11F;
        p->y3 = 0x1E0;
    }
}

/* Allocates the 0x5A000-byte buffer for the viewer's file and clears the
   load delay. */
void viewer_alloc(void) {
    viewer_buf = sys_heap_alloc(0x5A000);
    viewer_load_delay = 0;
}

/* Read file viewer_sel + 0xB3 into the viewer_buf buffer, wait for the read
   callback, load the image at the offset in word 1 and point viewer_models at the
   remaining entries (their count, word 0 less one, in viewer_model_count). */
void viewer_load(int arg) {
    int *p;
    int i;

    cdq_set_load_area((int)viewer_buf, 0, 0x100000, 0);
    *(volatile int *)&menu_load_done = 0; /* volatile: the callback below sets this flag */
    viewer_entry = viewer_sel + 0xB3;
    cdq_load_list(&viewer_entry, 1, (int)menu_load_done_cb);
    /* The flag is set by the callback; read it on every pass. */
    while (*(volatile int *)&menu_load_done == 0) {
    }
    sys_load_tim((int *)(viewer_buf + ((int *)viewer_buf)[1]));
    p = (int *)viewer_buf;
    viewer_model_count = p[0] - 1;
    for (i = 0; i < viewer_model_count; i++) {
        viewer_models[i] = (int *)(viewer_buf + p[i + 2]);
    }
    viewer_model = 0;
    viewer_show_model(0);
}

/* Shows model idx of the loaded file: resets the camera and the rotation,
   points viewer_text and viewer_mdl at the model's parts (words 1 and 2) and
   uploads the images its remaining words point to. */
void viewer_show_model(int idx) {
    int h;
    int i;
    int *q;

    h = 0x80;
    cam_view.eye.vz = -0xE10;
    cam_view.eye.vx = 0;
    cam_view.eye.vy = 0;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;
    viewer_rot[0] = h;
    viewer_rot[1] = 0x600;
    viewer_rot[2] = 0;

    viewer_text = (int)viewer_models[idx] + viewer_models[idx][1];
    viewer_rot_x = h;
    viewer_mdl = (int)viewer_models[idx] + viewer_models[idx][2];

    for (i = 2, q = viewer_models[idx] + 3; i < viewer_models[idx][0]; i++, q++)
        sys_load_tim((int *)(*q + (int)viewer_models[idx]));
}

/* Title-menu state 4, the model viewer: allocates on the first frame, then
   runs the list or the view. */
void viewer_update(void) { if (D_800B854C == 1) { D_800B854C = 0; viewer_alloc(); } if (viewer_mode == 0) viewer_list_update(); else viewer_view_update(); }

/* The viewer's list: moves the cursor over the 47 names (four columns of
   12), and on confirm, two frames later, loads the chosen entry and
   switches to the view; cancel fades out (title_wipe) and returns to title
   state 0. */
void viewer_list_update(void)
{
    int t;

    menu_title = 0x11;
    if (cdq_get_stream_index() != -1)
        cdq_stream_ctl(2, 0, 0);
    while (cdq_get_stream_index() != -1)
        VSync(0);
    if (title_wipe == 0 && viewer_load_delay == 0) {
        if (pad_pressed & 0x6000000) {
            snd_play(1, 0x54, 0x54);
            viewer_load_delay = 1;
        }
    }
    if (viewer_load_delay != 0) {
        pad_repeat = 0;
        pad_pressed = 0;
    }
    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        title_wipe = 2;
    }
    if (title_wipe == 3) {
        opt_screen = 0;
        title_start_stream();
        sys_heap_used = sys_heap_used + 0xFFFA6000;
    }
    if (pad_repeat & 0x1000000) {
        viewer_sel = viewer_sel + 0xC;
        if (viewer_sel >= 0x2F)
            viewer_sel = viewer_sel - 0x30;
        if (viewer_sel < 0)
            viewer_sel = viewer_sel + 0xC;
    } else if (pad_repeat & 0x800000) {
        viewer_sel = viewer_sel - 0xC;
        if (viewer_sel < 0)
            viewer_sel = viewer_sel + 0x30;
        if (viewer_sel >= 0x2F)
            viewer_sel = viewer_sel - 0xC;
    }
    if (pad_repeat & 0x400000) {
        int v;
        t = viewer_sel;
        if (t == 0x2E)
            v = 0x24;
        else if (t % 12 == 0xB)
            v = t - 0xB;
        else
            v = t + 1;
        viewer_sel = v;
    } else if (pad_repeat & 0x200000) {
        int v;
        t = viewer_sel;
        if (t == 0x24)
            v = 0x2E;
        else if (t != 12 * (t / 12))
            v = t - 1;
        else
            v = t + 0xB;
        viewer_sel = v;
    }
    if (pad_repeat & 0x1E00000)
        snd_play(0, 0x54, 0x54);
    if (viewer_load_delay == 3) {
        t = viewer_sel;
        viewer_load_delay = 0;
        viewer_mode = 1;
        viewer_load(t);
    }
    if (viewer_load_delay > 0)
        viewer_load_delay = viewer_load_delay + 1;
    {
        int i;
        for (i = 0; i < 0x2F; i++) {
            if (i == viewer_sel)
                menu_font_clut = 0;
            else
                menu_font_clut = 7;
            menu_print(((int *)menu_obj_names)[viewer_obj_ids[i]],
                          (i / 12) * 0x42 + 0x20,
                          (i % 12) * 0x20 + 0x30);
        }
    }
}

/* The viewer's view: rotates the model with the pad, zooms between -0xE10
   and -0x4B0, steps through the file's models on confirm, prints the
   model's three text lines and "n/count", and draws it; cancel goes back to
   the list. */
void viewer_view_update(void) {
    char buf[8];

    menu_title = -1;

    if (pad_pressed & 0x8000000) {
        snd_play(2, 0x54, 0x54);
        viewer_mode = 0;
    }

    if (pad_held & 0x1000000) {
        viewer_rot[1] = viewer_rot[1] - 0x20;
    } else if (pad_held & 0x800000) {
        viewer_rot[1] = viewer_rot[1] + 0x20;
    }
    viewer_rot[1] = viewer_rot[1] & 0xFFF;

    if (pad_held & 0x400000) {
        viewer_rot_x = viewer_rot_x - 0x20;
    } else if (pad_held & 0x200000) {
        viewer_rot_x = viewer_rot_x + 0x20;
    }
    viewer_rot_x = viewer_rot_x & 0xFFF;
    viewer_rot[0] = viewer_rot_x;

    viewer_rot[2] = 0;

    if (pad_pressed & 0x6000000) {
        snd_play(1, 0x54, 0x54);
        viewer_model = viewer_model + 1;
        if (viewer_model >= viewer_model_count)
            viewer_model = 0;
        viewer_show_model(viewer_model);
    }

    if (pad_held & 0x10000000) {
        cam_view.eye.vz = cam_view.eye.vz - 0x40;
    } else if (pad_held & 0x20000000) {
        cam_view.eye.vz = cam_view.eye.vz + 0x40;
    }
    if (cam_view.eye.vz >= -0x4AF)
        cam_view.eye.vz = -0x4B0;
    if (cam_view.eye.vz < -0xE10)
        cam_view.eye.vz = -0xE10;

    menu_font = 1;
    menu_font_clut = 0;
    menu_print(viewer_text + 8, 0x20, 0x50);
    menu_print(viewer_text + 0x10, 0x20, 0x70);
    menu_print(viewer_text + 0x18, 0x20, 0x90);

    fmt_int_right(viewer_model + 1, buf, 3);
    menu_print((int)buf, 0x108, 0x1A0);
    menu_print((int)viewer_str_slash, 0x118, 0x1A0);
    fmt_int_right(viewer_model_count, buf, 3);
    menu_print((int)buf, 0x120, 0x1A0);

    viewer_draw_model();
}

/* Links this frame's viewer_bg quad at ordering-table entry 0x7FF, sets the
   projection (SetGeomScreen(0x180), offset 160,240), resets the cam_view
   matrix, applies the viewer_rot rotation with a zero vector and draws the
   viewer_mdl model. */
void viewer_draw_model(void) {
    int v[3];
    POLY_FT4 *p;
    char *ot;
    u32 a;
    int t;

    /* FAKE(var): one variable holds the frame index * 4, then the ordering
       table slot's base, then the table pointer; all three share a register */
    ot = (char *)(disp_buf << 2);
    /* FAKE(var): t holds the quad's byte offset and then D_800B8008, which
       keeps that load below the quad's address */
    t = (int)ot + disp_buf;
    t <<= 3;
    p = (POLY_FT4 *)((char *)viewer_bg + t);
    t = D_800B8008;
    ot += t;
    setaddr(p, getaddr(*(u32 **)(ot + 0x178) + 0x7FF));
    ot = *(char **)(ot + 0x178);
    a = (u32)p & 0xFFFFFF;
    do { } while (0); /* FAKE(block): the tag word is read after the pointer and the masked address; purpose unknown */
    *(u32 *)(ot + 0x1FFC) = (*(u32 *)(ot + 0x1FFC) & 0xFF000000) | a;
    do { /* FAKE(block): keeps the store and the call's argument below the link; purpose unknown */
        v[1] = 0;
    } while (0);
    SetGeomScreen(0x180);
    SetGeomOffset(0xA0, 0xF0);
    cam_apply(&cam_view, (int)&cam_view.eye);
    v[2] = 0;
    v[0] = 0;
    cam_model_matrix_local(&cam_view, v, viewer_rot);
    mmdl_render_gt(viewer_mdl);
}

/* Sets up the sound test: level and line buffers, the viewer's file for the
   current aircraft, the camera, the 28-track stream list and the buffer
   SpuReadDecodedData fills. */
void sndtest_init(void)
{
    int buf[28];
    int i, j, k, m, a;
    short *p;
    int *q;
    Chunk16 *s, *d, *e;

    q = buf;
    d = (Chunk16 *)q;
    s = (Chunk16 *)sndtest_streams;
    e = s + 7;
    do {
        *d = *s;
        s++;
        d++;
    } while (s != e);

    sndtest_track = 0;
    sndtest_cursor = 1;
    sndtest_playing = 0;
    sndtest_view = 0;
    sndtest_heap_save = sys_heap_used;

    for (i = 0; i < 2; i++) {
        sndtest_peak_l[i] = sys_heap_alloc(8);
        for (j = 0; j < 2; j++)
            *(int *)(sndtest_peak_l[i] + j * 4) = 0;
    }

    for (i = 0; i < 2; i++) {
        sndtest_lines[i] = sys_heap_alloc(0x2800);
        for (j = 0; j < 0x280; j++) {
            int *r = (int *)(sndtest_lines[i] + j * 16);
            r[0] = 0x03000000;
            r[1] = 0x40000000;
        }
    }

    viewer_alloc();

    if (!(save_sys_rec->unlocks & 8)) {
        k = 0;
        q = viewer_obj_ids;
        viewer_sel = 0;
        a = game_state->aircraft;
        do {
            if (a == *q)
                viewer_sel = k;
            k++;
            q++;
        } while (k < 0x2F);
        viewer_model = 0;
    }

    viewer_load(viewer_sel);

    cam_view.eye.vx = 0;
    cam_view.eye.vy = 0;
    cam_view.eye.vz = -0xE10;
    cam_view.at.vx = 0;
    cam_view.at.vy = 0;
    cam_view.at.vz = 0;

    cdq_set_stream_list(buf, 0x1C);
    cdq_stream_ctl(0, 0xB40, 0x100);

    sndtest_wave_buf = (int)sys_heap_alloc(0);
    m = 0;
    p = (short *)sndtest_wave_buf;
    for (; m < 0x200; m++) {
        p[0x200] = 0;
        p[0] = 0;
        p++;
    }
}

/* Title-menu state 5, the sound test: reads the decoded audio, moves the
   cursor over PLAY/STOP, <<, >> and EXIT, changes track or the view, starts
   and stops the stream, draws the screen, and on leaving (title state 0)
   waits for the stream to stop and restores the heap. */
void sndtest_update(void)
{
    int s0 = 0;
    int s1 = 1;
    int t;
    int bits;

    if (D_800B854C == s1) {
        D_800B854C = 0;
        sndtest_init();
    }

    if (title_wipe != 0) {
        pad_pressed = 0;
    }

    sndtest_wave_half = SpuReadDecodedData((u8 *)sndtest_wave_buf, 5);

    t = cdq_get_stream_index();
    if (t == -1) {
        sndtest_playing = 0;
    } else {
        sndtest_track = t;
        sndtest_playing = s1;
    }

    bits = pad_pressed;
    if (bits & 0x200000) {
        if (sndtest_cursor == 4)
            sndtest_cursor = 1;
    } else if (bits & 0x1000000) {
        if (sndtest_cursor == 3)
            sndtest_cursor = 1;
        else if (sndtest_cursor == 1)
            sndtest_cursor = 2;
    } else if (bits & 0x800000) {
        if (sndtest_cursor == 2)
            sndtest_cursor = 1;
        else if (sndtest_cursor == 1)
            sndtest_cursor = 3;
    } else if (bits & 0x400000) {
        sndtest_cursor = 4;
    }

    bits = pad_pressed;
    if (bits & 0x2000000) {
        sndtest_cursor = 1;
        s0 = 1;
    } else if (bits & 0x40000000) {
        sndtest_view = sndtest_view + 1;
        if (sndtest_view >= 3)
            sndtest_view = 0;
    }

    bits = pad_pressed;
    if (bits & 0x10000000) {
        s0 = 1;
        sndtest_cursor = 3;
    }
    if (bits & 0x20000000) {
        s0 = 1;
        sndtest_cursor = 2;
    }
    if (bits & 0x4000000) {
        s0 = 1;
    }
    if (bits & 0x8000000) {
        s0 = 1;
        sndtest_cursor = 4;
    }

    if (s0) {
        s0 = 0;

        if (sndtest_cursor == 2) {
            sndtest_track = sndtest_track + 1;
            s0 = 1;
        }
        if (sndtest_cursor == 3) {
            sndtest_track = sndtest_track - 1;
            s0 = 1;
        }

        if (sndtest_track < 0)
            sndtest_track = 0x1B;
        if (sndtest_track == 0x1C)
            sndtest_track = 0;

        if (sndtest_playing == 1) {
            if (sndtest_cursor == 1)
                cdq_stream_ctl(2, 0, 0);
        } else {
            if (sndtest_cursor == 1)
                s0 = 1;
        }

        if (s0)
            cdq_stream_ctl(1, 3, sndtest_track);

        if (sndtest_cursor == 4) {
            title_wipe = 2;
            snd_play(2, 0x54, 0x54);
            cdq_stream_ctl(2, 0, 0);
        }
    }

    sndtest_draw();

    if (title_wipe == 3) {
        s0 = -1;
        opt_screen = 0;
        sys_heap_used = sndtest_heap_save;

        do {
            if (cdq_get_stream_index() == s0)
                break;
            VSync(0);
        } while (1);

        title_start_stream();
    }
}

/* Draws the two-channel level display: labels and the track number, peak
   tiles per channel from the buffers' extremes, both waveforms as line strips,
   and (sndtest_view > 0) a line pair per sample rotated by mat_sin; with
   sndtest_view == 0 it also advances viewer_rot[1] and the viewer_model selection,
   then calls viewer_draw_model. */
int sndtest_draw(void)
{
    char buf[8];
    short *s5, *s6, *r;
    u32 *ot;
    int i, j, k;
    short mxa, mxb, mna, mnb;
    short sa_, sb_;
    int c0, c1, cnt, x;
    int *w;
    int v;
    TILE *t;
    LINE_F2 *l;
    int off;

    menu_font_clut = 0;
    menu_font = 0;
    sndtest_line_count = 0;
    off = (sndtest_wave_half == 0) << 9;
    {
        /* FAKE(var): the second buffer's offset as its own sum; written inline the
           add order differs */
        int o2 = off + 0x400;
        s6 = (short *)(sndtest_wave_buf + o2);
    }
    s5 = (short *)(sndtest_wave_buf + off);
    ot = ((Disp8008 *)D_800B8008)->ot[disp_buf];
    if (snd_mono == 1)
        s6 = s5;
    if (sndtest_view < 2) menu_title = 0x13; else menu_title = -1;
    if (sndtest_view < 2 || sndtest_playing == 0) {
        menu_print((int)sndtest_track_names[sndtest_track], 0x1F, 0x3C);
        if (sndtest_cursor == 1) menu_font_clut = 0; else menu_font_clut = 7;
        if (sndtest_playing == 1)
            menu_print((int)sndtest_str_stop, 0x21, 0x1A4);
        else
            menu_print((int)sndtest_str_play, 0x22, 0x1A4);
        if (sndtest_cursor == 3) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print((int)sndtest_str_prev, 0x10, 0x1A4);
        if (sndtest_cursor == 2) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print((int)sndtest_str_next, 0x40, 0x1A4);
        if (sndtest_cursor == 4) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print((int)sndtest_str_exit, 0x23, 0x1B8);
        menu_font_clut = 0;
        fmt_int_right(sndtest_track + 1, buf, 4);
        menu_print((int)buf, 0x24, 0x190);
        if (sndtest_playing == 1)
            menu_print((int)sndtest_str_on, 0x98, 0x50);

        mxb = -0x8000;
        mxa = -0x8000;
        mnb = 0x7FFF;
        mna = 0x7FFF;
        for (i = 0; i < 256; i++) {
            sa_ = s5[i];
            if (mxa < sa_) mxa = sa_;
            sb_ = s6[i];
            if (mxb < sb_) mxb = sb_;
            if (sa_ < mna) mna = sa_;
            if (sb_ < mnb) mnb = sb_;
        }
        if (-mna > mxa) mxa = -mna;
        if (-mnb > mxb) mxb = -mnb;
        *(int *)sndtest_peak_l[0] = *(int *)(sndtest_peak_l[0] + 4);
        *(int *)sndtest_peak_r[0] = *(int *)(sndtest_peak_r[0] + 4);
        *(int *)(sndtest_peak_l[0] + 4) = mxa >> 8;
        *(int *)(sndtest_peak_r[0] + 4) = mxb >> 8;
        *(int *)(sndtest_peak_l[0] + 4) = (*(int *)(sndtest_peak_l[0] + 4) >> 3) + 1;
        *(int *)(sndtest_peak_r[0] + 4) = (*(int *)(sndtest_peak_r[0] + 4) >> 3) + 1;

        w = (int *)sndtest_peak_l[0];
        k = w[1];
        v = w[0];
        if (k < v) {
            if (frame_counter & 1) {
                w[1] = v - 1;
                c0 = v - 1;
            } else {
                w[1] = v;
                c0 = v;
            }
        } else
            c0 = k;
        w = (int *)sndtest_peak_r[0];
        k = w[1];
        v = w[0];
        if (k < v) {
            if (frame_counter & 1) {
                w[1] = v - 1;
                c1 = v - 1;
            } else {
                w[1] = v;
                c1 = v;
            }
        } else
            c1 = k;

        t = menu_tile_prims[disp_buf] + menu_tile_count;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                cnt = c0;
                x = 0x122;
            } else {
                cnt = c1;
                x = 0x12A;
            }
            for (i = 0; i < cnt; i++) {
                t->tag.code &= 0xFD;
                t->x0 = x;
                t->y0 = 0x190 - i * 8;
                t->w = 6;
                t->h = 4;
                if (i >= 9)
                    t->tag.r0 = 0xC0;
                else
                    t->tag.r0 = 0;
                t->tag.g0 = 0x80;
                t->tag.b0 = 0;
                addPrim(ot, t);
                menu_tile_count++;
                t++;
            }
        }

        l = (LINE_F2 *)sndtest_lines[disp_buf] + sndtest_line_count;
        for (j = 0; j < 2; j++) {
            r = (j == 0) ? s5 : s6;
            c0 = r[0] / 512 + 0x190;
            for (i = 0; i < 252; i += 4) {
                c1 = r[i + 4] / 512 + 0x190;
                l->x0 = i / 2 + 0xA0;
                l->y0 = c0;
                l->x1 = i / 2 + 0xA2;
                l->y1 = c1;
                l->tag.r0 = 0;
                l->tag.g0 = 0xC0;
                l->tag.b0 = 0;
                addPrim(ot, l);
                sndtest_line_count++;
                l++;
                c0 = c1;
            }
        }
    }

    if (sndtest_view > 0) {
        l = (LINE_F2 *)sndtest_lines[disp_buf] + sndtest_line_count;
        for (i = 0; i < 256; i++) {
            int a, b;
            int sa, sb;
            a = s5[i];
            b = s6[i];
            sa = mat_sin(i << 4);
            sb = mat_sin(0x400 - (i << 4));
            ot = ((Disp8008 *)D_800B8008)->ot[disp_buf];
            for (j = 0; j < 2; j++) {
                if (j == 1)
                    a = b;
                c0 = (a * sa) / 56 >> 16;
                l->tag.g0 = (a & 0x3E0) >> 2;
                l->tag.r0 = 0;
                c1 = (a * sb) / 56 >> 16;
                v = c0 + 0xA0;
                l->x0 = v;
                l->x1 = v;
                l->y0 = c1 + 0xF0;
                l->y1 = c1 + 0xF1;
                l->tag.b0 = (a & 0x7C00) >> 7;
                sndtest_line_count++;
                addPrim(ot, l);
                l++;
            }
        }
    }

    if (sndtest_view == 0) {
        if (sndtest_playing == 1) {
            viewer_rot[1] = (viewer_rot[1] + 8) & 0xFFF;
            if (viewer_rot[1] == 0x600) {
                viewer_model++;
                if (viewer_model >= viewer_model_count)
                    viewer_model = 0;
                viewer_show_model(viewer_model);
            }
        }
        viewer_rot[0] = 0x200;
        viewer_rot[2] = 0;
        viewer_draw_model();
    }
}

/* Game state 3, the briefing and hangar menus: sets it up with menu_init,
   runs frames until sys_mode_done is 1, then clears the screen and returns the
   next state sys_next_mode. */
int menu_run(void) {
    RECT r;
    int one;
    menu_init();
    pad_read();
    one = 1;
    VSync(0);
top:
    if (sys_mode_done != one) {
        pad_read();
        pad_repeat_update();
        snd_update();
        func_80067DA0();
        menu_frame();
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; while and for (;;) with break are rotated (test copied before the loop); retail tests at the top and jumps back at the bottom) */
    }
    VSync(0);
    SetDispMask(0);
    r.y = 0;
    r.x = 0;
    r.w = disp_w;
    r.h = 0x1E0;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(2);
    snd_stop_all();
    snd_stop_all_and_stream();
    return sys_next_mode;
}

/* End of frame: flips the buffer index disp_buf, submits the primitive lists of the eight 0x6A8-byte slots, clears the per-frame counters and selects the next buffer's tables. */
void menu_frame(void) {
    u8 *s1;
    int s0;
    int s2;
    int s3;
    int s4;
    int s5;
    int v0;
    int v1;
    int i;
    int j;
    u32 *p;
    u32 t;

    dbg_win_pick();
    func_80064008();
    D_800B84D4 = 0;
    func_8007D594();
    D_800B84E0 = D_800B84E0 + 1;
    menu_update_slots();

    s1 = (u8 *)(func_80064000());
    font_kanji_upload((KanjiCache *)font_kanji_cache);
    font_kanji_upload((KanjiCache *)(font_kanji_cache + 0x41C));

    if (*(int *)(disp_slots + 0x1AA4) & 2) {
        dbg_info_draw();
    }

    DrawSync(0);

    if (s1) {
        disp_slot_set_envs(s1);
    }

    D_800B8770 = D_800B8770 + 1;
    sys_work_rcnt = GetRCnt(0xF2000001);
    sys_work_vblanks = sys_frame_vblanks;
    VSync(D_800B7D38);
    sys_frame_vblanks = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);

    if (D_800B7E7C == 1) {
        s0 = (int)D_800BC6F0;
        SetDefDispEnv((DISPENV *)s0, D_800B833C >> 8, D_800B8348 >> 8, 0x140, 0xF0);
        PutDispEnv((DISPENV *)s0);
    } else {
        PutDispEnv((DISPENV *)sys_draw_ctx);
    }

    if (*(int *)(disp_slots + 0x6AC) & 2) {
        disp_slot_draw(disp_slots + 0x6A8);
    }
    if (*(int *)(disp_slots + 0x13FC) & 2) {
        disp_slot_draw(disp_slots + 0x13F8);
    }
    if (*(int *)(disp_slots + 0xD54) & 2) {
        disp_slot_draw(disp_slots + 0xD50);
    }

    for (s0 = dbg_win_count - 1; s0 >= 0; s0--) {
        if (*(int *)((u8 *)dbg_win_list[s0] + 4) & 2) {
            disp_slot_draw((void *)dbg_win_list[s0]);
        }
    }

    if (*(int *)(disp_slots + 4) & 2) {
        disp_slot_draw(disp_slots);
    }

    s4 = 0;
    s5 = 1;
    v0 = *(volatile int *)&disp_buf ^ 1; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    v1 = *(volatile int *)&D_800B82D4;
    s3 = 0;
    D_800B82D4 = 0;
    disp_buf = v0;
    D_800B8360 = v1;

    do {
        s1 = disp_slots + s3;

        if (*(int *)(s1 + 4) & 0x102) {
            ClearOTagR((void *)*(u32 *)(s1 + disp_buf * 4 + 0x178),
                          *(int *)(s1 + 0xC));

            if (*(int *)(s1 + 4) & 4) {
                s2 = 0;
                s0 = 0;
                do {
                    p = (u32 *)(s0 + *(int *)(s1 + disp_buf * 4 + 0x180));
                    if (*p == s5) {
                        ClearOTagR((void *)(p + 4), 2);
                        *(int *)(s0 + *(int *)(s1 + disp_buf * 4 + 0x180)) = 0;
                    }
                    s2++;
                    s0 += 0x1C;
                } while (s2 <= 0);
            }

            if (*(int *)(s1 + 4) & 8) {
                ClearOTagR((void *)(s1 + (disp_buf * 4 + 0x568)), 1);
            }

            v1 = *(int *)(s1 + 0x3C);
            *(int *)v1 = *(int *)(v1 + 8);
            v1 = *(int *)(s1 + 0x3C);
            *(int *)(v1 + 4) = *(int *)(v1 + 0xC);

            v1 = *(int *)(s1 + 4);
            if (v1 & 0x100) {
                *(int *)(s1 + 4) = v1 & ~0x100;
            }
        }

        v1 = *(int *)(s1 + 4);
        if (v1 & 0x200) {
            i = dbg_win_count;
            *(int *)(s1 + 4) = (v1 & ~0x200) | 3;
            if (i > 0) {
                p = (u32 *)((i << 2) + (int)dbg_win_list);
                do {
                    t = p[-1];
                    i--;
                    *p = t;
                    *(int *)(t + 8) += 1;
                    p--;
                } while (i > 0);
            }
            dbg_win_list[0] = (u32)s1;
            v1 = dbg_win_list[0];
            dbg_win_count = dbg_win_count + 1;
            *(int *)(v1 + 8) = 0;
        }

        s4++;
        s3 += 0x6A8;
    } while (s4 < 8);

    D_800B85A8 = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    D_800B8624 = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;

    j = disp_buf;

    sys_draw_ctx = (int)(D_800BC250 + j * 24);
    *(char **)prim_ft3_next = prim_ft3_buf[j];
    prim_ft4_next = prim_ft4_buf[j];
    prim_gt3_next = prim_gt3_buf[j];
    prim_gt4_next = prim_gt4_buf[j];

    ((void (*)(void *, void *))DrawSyncCallback)((void *)sys_drawsync_cb,
                                              (void *)D_800BC250);
}

// name?: menu_frame_hook (empty; called by menu_frame before the frame counter)
void func_8007D594(void) {
}

/* Scratchpad word i (0x1F800000 + i * 4). */
#define SPW(i) (*(int *)(0x1F800000 + (i) * 4))

/* Copies scratchpad words 0-6 and 8-18 to the buffer scratch_save_buf points to. */
#define SP_SAVE() \
    { \
        ScratchSave *save = (ScratchSave *)scratch_save_buf; \
        save->w[0] = SPW(0); \
        save->w[1] = SPW(1); \
        save->w[2] = SPW(2); \
        save->w[3] = SPW(3); \
        save->w[4] = SPW(4); \
        save->w[5] = SPW(5); \
        save->w[6] = SPW(6); \
        save->w[8] = SPW(8); \
        save->w[9] = SPW(9); \
        save->w[10] = SPW(10); \
        save->w[11] = SPW(11); \
        save->w[12] = SPW(12); \
        save->w[13] = SPW(13); \
        save->w[14] = SPW(14); \
        save->w[15] = SPW(15); \
        save->w[16] = SPW(16); \
        save->w[17] = SPW(17); \
        save->w[18] = SPW(18); \
    }

/* Swaps the scratchpad words through the buffers of slots 1, 3 and 2 (each
   slot's pointer at +0x3C), running menu_update with slot 3's and
   dbg_menu_update with slot 2's; before each load the current words go to
   scratch_save_buf, and each load sets D_800B8008 to the slot. */
void menu_update_slots(void) {
    SP_SAVE();
    {
        int *src = *(int **)(disp_slots + 0x6A8 + 0x3C);

        SPW(0) = src[0];
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        D_800B8008 = (int)(disp_slots + 0x6A8);
        scratch_save_buf = (int)src;
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    SP_SAVE();
    {
        int *src = *(int **)(disp_slots + 0x13F8 + 0x3C);

        SPW(0) = src[0];
        D_800B8008 = (int)(disp_slots + 0x13F8);
        scratch_save_buf = (int)src;
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    menu_update();
    SP_SAVE();
    {
        int *src = *(int **)(disp_slots + 0xD50 + 0x3C);

        SPW(0) = src[0];
        SPW(1) = src[1];
        SPW(2) = src[2];
        SPW(3) = src[3];
        SPW(4) = src[4];
        SPW(5) = src[5];
        SPW(6) = src[6];
        SPW(7) = src[7];
        SPW(8) = src[8];
        SPW(9) = src[9];
        SPW(10) = src[10];
        SPW(11) = src[11];
        SPW(12) = src[12];
        D_800B8008 = (int)(disp_slots + 0xD50);
        scratch_save_buf = (int)src;
        SPW(13) = src[13];
        SPW(14) = src[14];
        SPW(15) = src[15];
        SPW(16) = src[16];
        SPW(17) = src[17];
        SPW(18) = src[18];
    }
    dbg_menu_update();
}

/* Set-up of game state 3, the briefing and hangar menus: resets the display
   globals, allocates the 0x9000-byte buffer D_800B83D0, then, by the previous
   state (sys_prev_mode) and the game state's flags, loads the scene in the
   foreground (menu_init_sync) or the background (menu_init_async), records a
   result for missions 0x12-0x14 and calls sys_exec_load_and_run, or ends the state at
   once (next state 2); then puts the draw and display environments. */
void menu_init(void)
{
    int off;

    menu_init_globals();
    menu_init_gfx();
    D_800B83D0 = (u8 *)sys_heap_alloc(0x9000);

    if (sys_prev_mode == 4) {
        if (game_state->ok == 0) {
            if (game_state->stage == 0x13 && (game_state->events & 2)) {
                debrief_add_time();
                game_state->ending = 1;
                sys_exec_load_and_run();
            } else if (game_state->flags & 0x400) {
                sys_mode_done = 1;
                sys_next_mode = 2;
                return;
            } else if (game_state->end_hp >= 0) {
                menu_init_sync();
            } else {
                menu_init_async();
            }
        } else if (game_state->stage == 0x12 && !(game_state->events & 1)) {
            debrief_tally_log();
            game_state->ending = 2;
            sys_exec_load_and_run();
        } else if (game_state->stage == 0x14) {
            debrief_tally_log();
            game_state->ending = 3;
            sys_exec_load_and_run();
        } else {
            menu_init_async();
        }
    } else {
        menu_init_sync();
    }

    off = disp_buf * 0x5C + 0x40;
    PutDrawEnv(D_800B8008 + off);
    PutDispEnv((DISPENV *)sys_draw_ctx);
    SetDispMask(1);
}

/* Builds the five-word argument block for cdq_set_stream_list from a table and the two selector bytes, then calls it and cdq_stream_ctl. */
typedef struct { int x[33]; } MenuMissionTracks;
void menu_init_music(void)
{
    MenuMissionTracks t;
    int a[5];

    t = *(MenuMissionTracks *)menu_mission_tracks;
    a[0] = 0x15;
    if (D_800B83E8 > 0x1C)
        a[1] = 0x21;
    else
        a[1] = 0x20;
    a[2] = 0x11;
    a[3] = t.x[D_800B83E8];
    a[4] = t.x[D_800B83E9[0]];
    cdq_set_stream_list(a, 5);
    cdq_stream_ctl(0, 0xB40, 0x100);
}

/* Loads the scene's two CD entries behind the loading screen
   (sys_load_mode), then sets up the slots, the menu state and the music. */
void menu_init_sync(void) {
    menu_alloc_prims();
    sys_load_mode();
    sys_reset_state();
    func_8007E6AC();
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
    func_8007E6AC();
    disp_init_slots(disp_w, disp_h, 8, 0);
    menu_init_slots();
    disp_slots_setup();
    menu_load_done = 0;
    menu_heap_mark = sys_heap_used;
    cdq_set_load_area(sys_heap_used + (int)sys_heap, 0, 0x100000, 0);
    if (game_state->ok == 0) {
        menu_entry_ids(&o1, &o2, 0);
    } else {
        menu_entry_ids(&o1, &o2, 1);
    }
    menu_entry_ac = o2;
    menu_entry_mission[0] = o1;
    cdq_load_list(&menu_entry_ac, 2, (int)menu_load_done_cb);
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
   offset tables of both into D_800BC0F0[0..8] and moves sys_heap_used by the
   part of the first buffer before D_800BC10C[0]. */
// name?: menu_link_parts_ids (never referenced; menu_link_parts on the entry numbers menu_entry_ids returns, read as addresses)
void menu_link_parts_by_ids(void)
{
    int o1, o2;
    int i;
    int b;

    menu_entry_ids(&o1, &o2, 0);
    {
        int a[2];

        a[0] = o2;
        a[1] = o1;
        b = a[0];
        for (i = 0; i < 2; i++) {
            D_800BC0F0[i] = (char *)(b + ((int *)b)[2 + i]);
        }
        for (i = 2, b = a[1]; i < 9; i++) {
            D_800BC0F0[i] = (char *)(b + ((int *)b)[i]);
        }
        sys_heap_used += (int)D_800BC10C[0] - a[0];
    }
}

/* Points D_800BC0F0[0..8] at the parts of the two loaded entries (the
   aircraft set's two, then the mission's seven) and moves the heap
   sys_heap_used to the mission's part 5 (D_800BC10C). */
void menu_link_parts(void) {
    int i;
    int b = menu_entry_ac;
    for (i = 0; i < 2; i++) {
        D_800BC0F0[i] = (char *)(b + ((int *)b)[2 + i]);
    }
    b = menu_entry_mission[0];
    for (i = 2; i < 9; i++) {
        D_800BC0F0[i] = (char *)(b + ((int *)b)[i]);
    }
    sys_heap_used += (int)D_800BC10C[0] - menu_entry_ac;
}

/* Display globals of state 3: 320x480, interlaced (disp_interlace), and the heap
   reset to sys_heap_mark; flt_init_globals sets the same for the flight at
   320x240. */
void menu_init_globals(void) { disp_interlace = 1; disp_w = 0x140; D_800B82F4 = 0; D_800B82F0 = 0; D_800B82E4 = 0; D_800B82DC = 0; D_800B82D0 = 0; D_800B82C4 = 0; disp_h = 0x1E0; sys_heap_used = sys_heap_mark; }

/* Uploads every TIM of the two packs D_800BC10C and D_800BC110 (the
   mission's parts 5 and 6). */
void menu_upload_tims(void) {
    int i, n;
    u32 *p;
    n = *D_800BC10C[0];
    for (i = 0, p = D_800BC10C[0] + 1; i < n; i++, p++) {
        sys_load_tim((int *)(*p + (u32)D_800BC10C[0]));
    }
    i = 0;
    n = *D_800BC110[0];
    for (p = D_800BC110[0] + 1; i < n; i++, p++) {
        sys_load_tim((int *)(*p + (u32)D_800BC110[0]));
    }
}

/* Sets the two display environments (both at 0,0 and interlaced when
   disp_interlace is set, as menu_init_globals leaves it), the screen offset, the
   geometry offset and the projection. */
void menu_init_gfx(void) {
    SetDefDispEnv((DISPENV *)(D_800BC250 + 0x18), 0, 0, disp_w, disp_h);
    if (disp_interlace == 0) {
        SetDefDispEnv((DISPENV *)D_800BC250, disp_h, 0, disp_w, disp_h);
    } else {
        SetDefDispEnv((DISPENV *)D_800BC250, 0, 0, disp_w, disp_h);
        D_800BC250[0x28] = 1;
        D_800BC250[0x10] = 1;
    }
    opt_apply_screen_offset();
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
}

/* Allocates the two 0x6000-byte packet areas (D_800BC250 + 0x14) and, per
   frame buffer, 512 POLY_GT3 and 512 POLY_GT4 packets with their tag lengths
   and codes set. */
void menu_alloc_prims(void)
{
    int i;
    int k;
    int j;
    int off;
    int c1;
    int c2;
    int c3;
    int c4;
    char *p;
    char **pp;
    char **qq;
    char **rr;

    i = 0;
    p = D_800BC250;
    D_800B85A8 = 0;
    do {
        *(char **)(p + 0x14) = sys_heap_alloc(0x6000);
        i++;
        p += 0x18;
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
            *(char *)(off + (int)*pp + 3) = c1;
            *(char *)(off + (int)*pp + 7) = c2;
        }

        j = 0;
        rr = qq;
        c3 = 0xC;
        c4 = 0x3C;
        for (off = 0; j < 0x200; j++, off += 0x34) {
            *(char *)(off + (int)*rr + 3) = c3;
            *(char *)(off + (int)*rr + 7) = c4;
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
    D_800B85A8 = 0;
    for (i = 0, p = D_800BC250; i < 2; i++, p += 0x18) {
        *(char **)(p + 0x14) = sys_heap_alloc(0x1000);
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

// name?: menu_init_hook (empty; called by menu_init_sync and menu_init_async after sys_reset_state)
void func_8007E6AC(void) {
}

/* Fill a 0x4C-byte record from its source entry, then copy it to the
   scratchpad at 0x14. */
#define FILLREC(r) \
        r->f1C = ((int *)r->src->d)[6]; \
        r->f20 = r->src->c; \
        r->glyph_set = ((int *)r->src->d)[5]; \
        r->alt_glyph_set = ((int *)r->src->e)[5]; \
        r->f28 = ((int *)r->src->d)[2]; \
        r->f3C = ((int *)r->src->e)[2]; \
        r->f2C = ((int *)r->src->d)[3]; \
        r->f30 = ((int *)r->src->d)[4]; \
        r->f34 = r->src->a; \
        r->f40 = ((int *)r->src->e)[3]; \
        r->f44 = ((int *)r->src->e)[4]; \
        r->f48 = r->src->b;
#define TOSCR(r) \
        *(Ent24 **)0x1F800014 = r->src; \
        *(int *)0x1F800018 = r->font_no; \
        *(int *)0x1F80001C = r->f1C; \
        *(int *)0x1F800024 = r->glyph_set; \
        *(int *)0x1F800028 = r->f28; \
        *(int *)0x1F800020 = r->f20; \
        *(int *)0x1F80002C = r->f2C; \
        *(int *)0x1F800030 = r->f30; \
        *(int *)0x1F800034 = r->f34; \
        *(int *)0x1F800038 = r->alt_glyph_set; \
        *(int *)0x1F80003C = r->f3C; \
        *(int *)0x1F800040 = r->f40; \
        *(int *)0x1F800044 = r->f44; \
        *(int *)0x1F800048 = r->f48;

/* Sets up the positions, sizes and flags of slots 0 to 5 at disp_slots,
   fills the records of slots 3, 2 and 5 and copies each to the scratchpad,
   and clears the colour of the tile packets of slots 4 and 5. */
void menu_init_slots(void)
{
    Slot6A8 *s;
    Rec4C *r;
    int i;

    s = (Slot6A8 *)disp_slots;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (int)r;

    s = (Slot6A8 *)disp_slots + 1;
    D_800B8008 = (int)s;
    s->flags = 3;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (int)r;
    *(int *)0x1F80001C = 0x7A88;

    s = (Slot6A8 *)disp_slots + 3;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (int)r;
    r->src = font_table + 3;
    r->font_no = 3;
    FILLREC(r)
    TOSCR(r)
    *(int *)0x1F800010 = 0;
    *(int *)0x1F80001C = 0x7A88;

    s = (Slot6A8 *)disp_slots + 2;
    D_800B8008 = (int)s;
    s->flags = 7;
    s->x = 0;
    s->y = 0;
    s->w = disp_w;
    s->h = disp_h;
    r = s->rec;
    scratch_save_buf = (int)r;
    r->src = font_table + 3;
    r->font_no = 3;
    FILLREC(r)
    TOSCR(r)
    s = (Slot6A8 *)disp_slots + 4;
    D_800B8008 = (int)s;
    *(int *)0x1F80001C = 0x7A88;
    *(int *)0x1F800010 = 1;

    r = s->rec;
    scratch_save_buf = (int)r;
    s->flags = 0xC;
    s->w = 0x50;
    s->h = 0x60;
    s->x = 2;
    s->y = 4;
    s->draw_fn = (int)dbg_info_toggle_format;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        ((u8 *)s->tile[i])[4] = 0;
        ((u8 *)s->tile[i])[5] = 0;
        ((u8 *)s->tile[i])[6] = 0;
        SetSemiTrans(s->tile[i], 1);
    }

    s = (Slot6A8 *)disp_slots + 5;
    D_800B8008 = (int)s;
    s->flags = 0xC;
    s->x = 0xA0;
    s->y = 0x78;
    s->w = 0x48;
    s->h = dbg_menu_count * 12;
    r = s->rec;
    scratch_save_buf = (int)r;
    r->src = font_table + 1;
    r->font_no = 1;
    FILLREC(r)
    TOSCR(r)
    *(int *)0x1F80001C = 0x7A88;
    s->flags |= 0x40;
    for (i = 0; i < 2; i++) {
        ((u8 *)s->tile[i])[4] = 0;
        ((u8 *)s->tile[i])[5] = 0;
        ((u8 *)s->tile[i])[6] = 0;
    }
}

/* Picks the scene's two CD entries from the slot record save_slot_rec: o2 the
   aircraft set (record[1] + 4), o1 the mission's (record[2] + n + 6, or + 13
   for missions 14-16 when word 1 is 1). */
void menu_entry_ids(int *o1, int *o2, int n, int unused) {
    int m = save_slot_rec->stage;
    int t = m + n;
    *o1 = t + 6;
    if (save_slot_rec->alt_route == 1 && (unsigned)(t - 0xE) < 3) {
        *o1 = t + 0xD;
    }
    *o2 = save_slot_rec->ac_set + 4;
}

// name?: title_init_hook (empty; called only by title_init_once)
void func_8007EE0C(void) {
}

// name?: menu_set_continue (sets msel_state to 1 and the state's +0x5C, with which menu_init_async asks for the next mission; called before state 3 is entered from the title menus; what +0x5C stands for is not pinned)
void func_8007EE14(void) { GameState *p = game_state; msel_state = 1; p->ok = 1; }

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
}

/* Starts the menus on page 3 (msel_frame): resets the page state, sets up
   the shared graphics and tables, notes the heap in D_800B84CC and clamps a
   mission number above 0x14 to 0. */
void menu_init_state(void) {
    char *p;
    int v;
    menu_page = 3;
    D_800B8620 = 1;
    menu_tick = 0;
    msel_state = 1;
    D_800B864C = 1;
    menu_page_switching = 0;
    menu_page_step = 0;
    D_800B86A4 = 0;
    menu_init_common();
    menu_init_data();
    menu_snd_reset();
    p = (char *)game_state;
    v = *(int *)(p + 0x28); /* FAKE(expr): GameState.stage, raw: the field form changes the assembly */
    D_800B84CC = sys_heap_used;
    if (v > 0x14) {
        *(int *)(p + 0x28) = 0; /* FAKE(expr): GameState.stage, as above */
    }
}

/* menu_init_state's resets for the background-load route; also sets up the
   ranking graphics. */
void menu_init_state_async(void) { msel_state = 1; D_800B864C = 1; menu_page_switching = 0; menu_page_step = 0; D_800B86A4 = 0; menu_init_data(); rank_init_prims(); D_800B84CC = sys_heap_used; }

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
    D_800B8620 = 1;
    menu_tick = 0;
    D_800B864C = 1;
    menu_page_switching = 0;
    menu_page_step = 0;
    D_800B86A4 = 0;
    debrief_init_prims();
    menu_snd_reset();
}

/* Copy the three words at D_800BC0F8 and fields of the record at save_slot_rec
   into the game state, look up the record's entries with msel_stage_missions and set bit 0
   of each listed byte of save_sys_rec. */
void menu_init_mission(void) {
    int v[3];
    SaveSlot *p;
    int i;

    D_800B8478 = D_800BC0F8[0];
    D_800B8040[0] = (int)D_800BC0F8[1];
    D_800B8040[1] = (int)D_800BC0F8[2];
    p = save_slot_rec;
    game_state->stage = p->stage;
    game_state->alt_route = p->alt_route;
    msel_branch = p->branch;
    msel_stage_missions(p->stage, v);
    msel_choice_count = v[0];
    D_800B83E8 = v[1];
    D_800B83E9[0] = v[2];
    for (i = 0; i < msel_choice_count; i++) {
        SaveSys *b = save_sys_rec;

        b->missions[(&D_800B83E8)[i]] |= 1;
    }
}

/* Writes the checksum of a 0x21C-byte record: the sum of its first 0x218
   bytes into the word that follows them. The first value of n is never
   read. */
void save_slot_set_sum(SaveSlot *data) {
    int n = 0;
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
    i = 0x15;
    q1 = (char *)p + 0x54;
    for (; i >= 0; i--) {
        *(int *)(q1 + 0x1C0) = 0;
        q1 -= 4;
    }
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

    q = &save_sys_rec->ac_flown[((u8 *)menu_ac_types)[0]];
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
    int n = 0; /* FAKE(dead): the first value of n is never read */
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
        *(char *)(p + 0x1B8) = 0;
        i--;
        p--;
    } while (i >= 0);

    v = -2;
    i = 0x17;
    p = (char *)a + 0x2E;
    a->kills = 0;
    a->losses = 0;
    do {
        *(short *)(p + 0x1D0) = v;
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

    keycfg_record_defaults((u8 *)a);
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
        D_800B8620 = 0;
    }

    if (menu_page < 3)
        menu_text_begin(1);
    else
        menu_text_begin(0);

    if (menu_page < 0)
        menu_page = 3;
    if (menu_page >= 7)
        menu_page = 6;

    D_800B8170 = 0;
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
                D_800B8620 = 1;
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
