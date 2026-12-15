/* Memory card and save file access (card_*, save_*); also the model viewer, the sound test and the menu loop (menu_run, menu_frame). */
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/opt.h"
#include "dat00/pad.h"
#include "dat00/prim.h"
#include "dat00/save.h"
#include "dat00/snd.h"
#include "dat00/sys.h"
#include "dat00/title.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern int *viewer_models[];
extern struct DIRENTRY card_dir[];


/* save_card's .data, 0x800AE97C-0x800AEC74 in USA. */
char save_icon_clut[32] = {
    -1, -1, 0x1D, 0x80, 0x7B, 0xEF, 0x39, 0xE7,
    0xB5, 0xD6, 0xD3, 0x98, 0x13, 0x80, 0x31, 0xC6,
    0x0C, 0x80, 0x4A, 0xA9, 0xC6, 0x98, 6, 0x80,
    0, 0, 0, 0x88, 0, 0x80, 0, 0x88,
};
#if defined(REGION_EUROPE)
char save_icon_0[128] = {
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
#else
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
#endif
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
#if defined(REGION_EUROPE)
char save_icon_2[128] = {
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
#else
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
#endif

/* save_card's .sbss, 0x800B7B90-0x800B7BC0: its statics, in this order. */
static int sndtest_track;
static int sndtest_cursor;
static int sndtest_playing;
static int sndtest_heap_save;
static char *sndtest_wave_buf;
static int sndtest_wave_half;
static int *sndtest_peak_l[2]; /* left and right */
static char *sndtest_lines[2]; /* one per display buffer */
static int sndtest_line_count;
static int sndtest_view;

/* save_card's uninitialised data: commons, which the linker places. */
intptr_t viewer_entry;
char *viewer_text;
char *viewer_mdl;
POLY_FT4 *viewer_bg;
char *viewer_buf;
int viewer_model_count;
int save_status;
short viewer_rot[3];
int viewer_load_delay;
int viewer_rot_x;
int viewer_mode;

/* Number of files on the card in port, slot: reads the directory
   (firstfile/nextfile on "bu%1d%1d:*") into card_dir. */
int card_dir_count(int port, int slot) {
    char path[32];
    struct DIRENTRY *dir;
    int count = 0;

    sprintf(path, "bu%1d%1d:*", port, slot);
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

    sprintf(path, "bu%1d%1d:%s", port, slot, name);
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

    sprintf(path, "bu%1d%1d:%s", port, slot, name);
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

    sprintf(path, "bu%1d%1d:", port, slot);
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
   one frame, in Europe), one block, the title (ACECOMBAT2 in full-width letters), and the icon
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

    ((GameState *)p)->file.head.magic[0] = 0x53;
    ((GameState *)p)->file.head.magic[1] = 0x43;
#ifdef REGION_EUROPE
    ((GameState *)p)->file.head.icon_flag = 0x11;
#else
    ((GameState *)p)->file.head.icon_flag = 0x13;
#endif
    ((GameState *)p)->file.head.blocks = 0x01;

    /* FAKE(expr): the file header (SaveHead) title, palette and icon frames through char pointers, so the inline copies do not assume them aligned */
    memcpy(p + 0xE34, "\202`\202b\202d\202b\202n\202l\202a\202`\202s\202Q", 0x15);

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
        memcpy((char *)((intptr_t)game_state + 0xE30), p, 0x200); /* FAKE(expr): file.head through an int, so the inline copy does not assume it aligned */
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

/* The save file's name on the card: the product code and ACECMBT2. Japan
   and its Rev 1 have the same code, so either reads the other's save;
   France's and Germany's saves are the same as each other's but for the
   name. */
#if defined(REGION_FRA)
#define SAVE_FILE_NAME "BESCES-00901ACECMBT2"
#elif defined(REGION_GER)
#define SAVE_FILE_NAME "BESCES-00902ACECMBT2"
#elif defined(REGION_EUR)
#define SAVE_FILE_NAME "BESCES-00699ACECMBT2"
#elif defined(REGION_JAPAN)
#define SAVE_FILE_NAME "BISLPS-00830ACECMBT2"
#else
#define SAVE_FILE_NAME "BASLUS-00404ACECMBT2"
#endif

/* Sets save_status to 4 (card full) when the card has no free block and no
   save file; returns save_status. */
int save_check_space(void) {
    SaveTitle buf;
    int a;
    int b;
    int c;

    buf = *(SaveTitle *)SAVE_FILE_NAME;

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
    int r UNSET_INIT(0);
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
    FELL_OFF(ret < 0 ? -1 : 1);
}

/* Reads the one-block save file SAVE_FILE_NAME into buf (three tries):
   0 read, 7 no save file, 8 read failed, or save_open's status. */
int save_read_file(char *save) {
    char name[21];
    int status;
    int i;

    *(SaveTitle *)name = *(SaveTitle *)SAVE_FILE_NAME;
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

/* Writes p as the one-block save file SAVE_FILE_NAME (three tries), creating
   it when absent: 0 written, 4 no free block, 6 write failed, or save_open's
   status. */
int save_write_file(char *p) {
    char name[21] = SAVE_FILE_NAME;
    int id;
    int slot;
    int ret;
    int i;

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

/* The save statuses' messages and, in France, Germany and Japan, their
   captions; the viewer's object list and selection. */
#if defined(REGION_FRA)
char *D_800B0E54[12] = {
    "",
    "Pas de carte m\351moire",
    "Carte m\351moire non format\351e",
    "Erreur de la carte m\351moire",
    "Espace disponible insuffisant",
    "",
    "Erreur de la carte m\351moire",
    "Aucun fichier sur cette carte m\351moire",
    "Erreur de la carte m\351moire",
    "Erreur de la carte m\351moire",
    "Erreur de la carte m\351moire",
    "Erreur de donn\351es",
}; /* captions of the save statuses (save_status_msgs) */
#elif defined(REGION_GER)
char *D_800B0E54[12] = {
    "",
    "Keine Memory Card",
    "Unformatierte Memory Card",
    "Memory Card-Fehler",
    "Zu wenig Speicher verf\374gbar",
    "",
    "Memory Card-Fehler",
    "Keine Datei auf dieser Memory Card",
    "Memory Card-Fehler",
    "Memory Card-Fehler",
    "Memory Card-Fehler",
    "Datenfehler",
}; /* captions of the save statuses (save_status_msgs) */
#elif defined(REGION_JAPAN)
char *D_800B0E54[12] = {
    "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\202\240\202\350\202\334\202\271\202\361\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\217\211\212\372\211\273\202\263\202\352\202\304\202\242\202\334\202\271\202\361\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\203G\203\211\201[\202\305\202\267\201B",
    "\213\363\202\253\203u\203\215\203b\203N\202\252\221\253\202\350\202\334\202\271\202\361\201B",
    "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\203G\203\211\201[\202\305\202\267\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203t\203@\203C\203\213\202\252\202\240\202\350\202\334\202\271\202\361\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\203G\203\211\201[\202\305\202\267\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\203G\203\211\201[\202\305\202\267\201B",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\203G\203\211\201[\202\305\202\267\201B",
    "\203f\201[\203^\202\252\211\363\202\352\202\304\202\242\202\334\202\267\201B",
}; /* captions of the save statuses (save_status_msgs) */
#endif
char *save_status_msgs[11] = {
    "NO ERROR",
    USA_JPN("No Memory card.\nPlease insert a Memory card into slot 1.", "No Memory card.\nPlease insert a Memory card slot 1."),
    "Unformatted Memory card.",
    "Memory card error.",
    "Insufficient space in Memory card.",
    "",
    "Memory card error.",
    "No file on this Memory card.",
    "Memory card error.",
    "Memory card error.",
    "Data error.",
};
int viewer_obj_ids[47] = {
    0, 3, 0x19, 0x21, 6, 1, 8, 0x1D,
    0x16, 4, 9, 0xC, 0x23, 0xF, 0xE, 5,
    0x10, 7, 0x14, 0x12, 0xD, 0x20, 0x22, 0x11,
    0x1A, 0x15, 0x13, 2, 0xA, 0x18, 0x1B, 0xB,
    0x1C, 0x17, 0x24, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
    0x2F, 0x35, 0x30, 0x31, 0x26, 0x27, 0x28,
};
int viewer_sel = 0;
int viewer_model = 0;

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
   France and Germany first show its caption (caption_print_boxed). */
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
        setTagLen(p, 9);
        *(u_long *)&p->r0 = 0x2C505860;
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
    ViewerFile *p;
    int i;

    cdq_set_load_area((intptr_t)viewer_buf, 0, 0x100000, 0);
    menu_load_done = 0;
    viewer_entry = viewer_sel + 0xB3;
    cdq_load_list(&viewer_entry, 1, (intptr_t)menu_load_done_cb);
    /* The flag is set by the callback; read it on every pass. A busy wait:
       the read finishes under the CD's and the vertical blank's interrupts
       while this loop spins, so a host without them must yield here. */
    while (menu_load_done == 0) {
    }
    sys_load_tim((int *)(viewer_buf + ((ViewerFile *)viewer_buf)->tim));
    p = (ViewerFile *)viewer_buf;
    viewer_model_count = p->count - 1;
    for (i = 0; i < viewer_model_count; i++) {
        viewer_models[i] = (int *)(viewer_buf + p->models[i]);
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

    viewer_text = (char *)viewer_models[idx] + viewer_models[idx][1];
    viewer_rot_x = h;
    viewer_mdl = (char *)viewer_models[idx] + viewer_models[idx][2];

    for (i = 2, q = viewer_models[idx] + 3; i < viewer_models[idx][0]; i++, q++)
        sys_load_tim((int *)(*q + (intptr_t)viewer_models[idx]));
}

/* Title-menu state 4, the model viewer: allocates on the first frame, then
   runs the list or the view. */
void viewer_update(void) { if (opt_screen_new == 1) { opt_screen_new = 0; viewer_alloc(); } if (viewer_mode == 0) viewer_list_update(); else viewer_view_update(); }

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
            menu_print(menu_obj_names[viewer_obj_ids[i]],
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
    menu_print((char *)buf, 0x108, 0x1A0);
    menu_print("/", 0x118, 0x1A0);
    fmt_int_right(viewer_model_count, buf, 3);
    menu_print((char *)buf, 0x120, 0x1A0);

    viewer_draw_model();
}

/* Links this frame's viewer_bg quad at ordering-table entry 0x7FF, sets the
   projection (SetGeomScreen(0x180), offset 160,240), resets the cam_view
   matrix, applies the viewer_rot rotation with a zero vector and draws the
   viewer_mdl model. */
void viewer_draw_model(void) {
    int v[3];
    POLY_FT4 *p;
    u32 *ot;
    u32 a;
    intptr_t t;

    /* FAKE(var): one variable holds the frame index * 4, then the ordering
       table slot's base, then the table pointer; all three share a register */
    ot = (u32 *)(intptr_t)(disp_buf << 2);
    /* FAKE(var): t holds the quad's byte offset and then disp_cur_slot, which
       keeps that load below the quad's address */
    t = (intptr_t)ot + disp_buf;
    t <<= 3;
    p = (POLY_FT4 *)((char *)viewer_bg + t);
    t = (intptr_t)disp_cur_slot;
#ifdef PSX_BUILD
    ot = (u32 *)((char *)ot + t);
    setaddr(p, getaddr(((DispSlot *)ot)->ot[0] + 0x7FF));
    ot = ((DispSlot *)ot)->ot[0];
#else /* ot holds disp_buf * 4, a pointer's size only on the console */
    ot = ((DispSlot *)t)->ot[disp_buf];
    setaddr(p, getaddr(ot + 0x7FF));
#endif
    a = (uintptr_t)p & 0xFFFFFF;
    do { } while (0); /* FAKE(block): the tag word is read after the pointer and the masked address; purpose unknown */
    ot[0x7FF] = (ot[0x7FF] & 0xFF000000) | a;
    do { /* FAKE(block): keeps the store and the call's argument below the link; purpose unknown */
        v[1] = 0;
    } while (0);
    SetGeomScreen(0x180);
    SetGeomOffset(0xA0, 0xF0);
    cam_apply(&cam_view, (intptr_t)&cam_view.eye);
    v[2] = 0;
    v[0] = 0;
    cam_model_matrix_local(&cam_view, v, viewer_rot);
    mmdl_render_gt(viewer_mdl);
}

/* The sound test's track names. */
char *sndtest_track_names[28] = {
    "Title",
    "Lightning Speed",
    "Dystopia",
    "Invoke",
    "Briefing",
    "Lode Stone",
    "Aim High",
    "El Dorado",
    "Fire Away",
    "Bear Tracks",
    "Rising High",
    "On The Sly",
    "Dead End",
    "Warning Line",
    "Melt Down",
    "Fire Youngman",
    "Elemental Particle",
    "Blow Away",
    "Aerial Hawk",
    "Into The GEO",
    "Night And Day",
    "Sunset Glow",
    "Dynapolis",
    "Completion",
    "Failure",
    "A Fresh Youngster",
    "Hangar",
    "Ending Atract",
};

/* The sound test's list of 28 streams for cdq_set_stream_list. */
const int sndtest_streams[28] = {
    0x1C, 0x18, 0xD, 0x15, 0x20, 0x11, 0x12, 5,
    0xB, 1, 0xF, 8, 0xC, 0, 6, 0xA,
    4, 3, 2, 0x14, 9, 7, 0xE, 0x1E,
    0x1F, 0x16, 0x21, 0x1B,
};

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
        sndtest_peak_l[i] = (int *)sys_heap_alloc(8);
        for (j = 0; j < 2; j++)
            sndtest_peak_l[i][j] = 0;
    }

    for (i = 0; i < 2; i++) {
        sndtest_lines[i] = sys_heap_alloc(0x2800);
        for (j = 0; j < 0x280; j++) {
            LINE_F2 *r = (LINE_F2 *)(sndtest_lines[i] + j * 16);
            setTagLen(r, 3);
            *(u_long *)&r->r0 = 0x40000000;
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

    sndtest_wave_buf = (char *)sys_heap_alloc(0);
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

    if (opt_screen_new == s1) {
        opt_screen_new = 0;
        sndtest_init();
    }

    if (title_wipe != 0) {
        pad_pressed = 0;
    }

    sndtest_wave_half = SpuReadDecodedData((SpuDecodedData *)sndtest_wave_buf, 5);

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
    intptr_t off;

    menu_font_clut = 0;
    menu_font = 0;
    sndtest_line_count = 0;
    off = (sndtest_wave_half == 0) << 9;
    s6 = (short *)(sndtest_wave_buf + 0x400 + off);
    s5 = (short *)(sndtest_wave_buf + off);
    ot = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
    if (snd_mono == 1)
        s6 = s5;
    if (sndtest_view < 2) menu_title = 0x13; else menu_title = -1;
    if (sndtest_view < 2 || sndtest_playing == 0) {
        menu_print((char *)sndtest_track_names[sndtest_track], 0x1F, 0x3C);
        if (sndtest_cursor == 1) menu_font_clut = 0; else menu_font_clut = 7;
        if (sndtest_playing == 1)
            menu_print("STOP", 0x21, 0x1A4);
        else
            menu_print("PLAY", 0x22, 0x1A4);
        if (sndtest_cursor == 3) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print("<<", 0x10, 0x1A4);
        if (sndtest_cursor == 2) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print(">>", 0x40, 0x1A4);
        if (sndtest_cursor == 4) menu_font_clut = 0; else menu_font_clut = 7;
        menu_print("EXIT", 0x23, 0x1B8);
        menu_font_clut = 0;
        fmt_int_right(sndtest_track + 1, buf, 4);
        menu_print((char *)buf, 0x24, 0x190);
        if (sndtest_playing == 1)
            menu_print("ON", 0x98, 0x50);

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
        sndtest_peak_l[0][0] = sndtest_peak_l[0][1];
        sndtest_peak_l[1][0] = sndtest_peak_l[1][1];
        sndtest_peak_l[0][1] = mxa >> 8;
        sndtest_peak_l[1][1] = mxb >> 8;
        sndtest_peak_l[0][1] = (sndtest_peak_l[0][1] >> 3) + 1;
        sndtest_peak_l[1][1] = (sndtest_peak_l[1][1] >> 3) + 1;

        w = sndtest_peak_l[0];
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
        w = sndtest_peak_l[1];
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
                t->code &= 0xFD;
                t->x0 = x;
                t->y0 = 0x190 - i * 8;
                t->w = 6;
                t->h = 4;
                if (i >= 9)
                    t->r0 = 0xC0;
                else
                    t->r0 = 0;
                t->g0 = 0x80;
                t->b0 = 0;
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
                l->r0 = 0;
                l->g0 = 0xC0;
                l->b0 = 0;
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
            ot = ((Disp8008 *)disp_cur_slot)->ot[disp_buf];
            for (j = 0; j < 2; j++) {
                if (j == 1)
                    a = b;
                c0 = (a * sa) / 56 >> 16;
                l->g0 = (a & 0x3E0) >> 2;
                l->r0 = 0;
                c1 = (a * sb) / 56 >> 16;
                v = c0 + 0xA0;
                l->x0 = v;
                l->x1 = v;
                l->y0 = c1 + 0xF0;
                l->y1 = c1 + 0xF1;
                l->b0 = (a & 0x7C00) >> 7;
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
    FELL_OFF(0);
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
        dbg_input_hook();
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
    intptr_t s0;
    int s2;
    int s3;
    int s4;
    int s5;
    intptr_t v1;
    int i;
    int j;
    u32 *p;
    intptr_t t;

    dbg_win_pick();
    dbg_win_drag();
    sys_paused = 0;
    menu_frame_hook();
    sys_frame_count = sys_frame_count + 1;
    menu_update_slots();

    s1 = dbg_win_resized();
    font_kanji_upload((KanjiCache *)font_kanji_cache);
    font_kanji_upload((KanjiCache *)(font_kanji_cache + sizeof(KanjiCache)));

    if (disp_slots[4].flags & 2) {
        dbg_info_draw();
    }

    DrawSync(0);

    if (s1) {
        disp_slot_set_envs(s1);
    }

    sys_frame_total = sys_frame_total + 1;
    sys_work_rcnt = GetRCnt(0xF2000001);
    sys_work_vblanks = sys_frame_vblanks;
    VSync(sys_vsync_mode);
    sys_frame_vblanks = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);

    if (disp_ofs_on == 1) {
        s0 = (intptr_t)disp_ofs_env;
        SetDefDispEnv((DISPENV *)s0, disp_ofs_x >> 8, disp_ofs_y >> 8, 0x140, 0xF0);
        PutDispEnv((DISPENV *)s0);
    } else {
        PutDispEnv((DISPENV *)sys_draw_ctx);
    }

    if (disp_slots[1].flags & 2) {
        disp_slot_draw(&disp_slots[1]);
    }
    if (disp_slots[3].flags & 2) {
        disp_slot_draw(&disp_slots[3]);
    }
    if (disp_slots[2].flags & 2) {
        disp_slot_draw(&disp_slots[2]);
    }

    for (s0 = dbg_win_count - 1; s0 >= 0; s0--) {
        if (((DispSlot *)dbg_win_list[s0])->flags & 2) {
            disp_slot_draw((void *)dbg_win_list[s0]);
        }
    }

    if (disp_slots[0].flags & 2) {
        disp_slot_draw(disp_slots);
    }

    s4 = 0;
    s5 = 1;
    s3 = 0;
    disp_buf ^= 1;
    sys_frame_ticks = sys_vblank_count;
    sys_vblank_count = 0;

    do {
        s1 = (u8 *)disp_slots + s3;

        if (((DispSlot *)s1)->flags & 0x102) {
            ClearOTagR((void *)((DispSlot *)s1)->ot[disp_buf],
                          ((DispSlot *)s1)->depth);

            if (((DispSlot *)s1)->flags & 4) {
                s2 = 0;
                s0 = 0;
                do {
                    p = (u32 *)(s0 + (intptr_t)((DispSlot *)s1)->mode[disp_buf]);
                    if (*p == s5) {
                        ClearOTagR((void *)((FontTextList *)p)->ot, 2);
                        *(int *)(s0 + (intptr_t)((DispSlot *)s1)->mode[disp_buf]) = 0;
                    }
                    s2++;
                    s0 += sizeof(FontTextList);
                } while (s2 <= 0);
            }

            if (((DispSlot *)s1)->flags & 8) {
                ClearOTagR((u_long *)&((DispSlot *)s1)->ot1[disp_buf], 1);
            }

            v1 = (intptr_t)((DispSlot *)s1)->rec;
            ((FontState *)v1)->x = ((FontState *)v1)->home_x;
            v1 = (intptr_t)((DispSlot *)s1)->rec;
            ((FontState *)v1)->y = ((FontState *)v1)->home_y;

            v1 = ((DispSlot *)s1)->flags;
            if (v1 & 0x100) {
                ((DispSlot *)s1)->flags = v1 & ~0x100;
            }
        }

        v1 = ((DispSlot *)s1)->flags;
        if (v1 & 0x200) {
            i = dbg_win_count;
            ((DispSlot *)s1)->flags = (v1 & ~0x200) | 3;
            if (i > 0) {
                do {
                    t = (intptr_t)dbg_win_list[i - 1];
                    dbg_win_list[i] = (char *)t;
                    i--;
                    ((DispSlot *)t)->order += 1;
                } while (i > 0);
            }
            dbg_win_list[0] = (char *)s1;
            v1 = (intptr_t)dbg_win_list[0];
            dbg_win_count = dbg_win_count + 1;
            ((DispSlot *)v1)->order = 0;
        }

        s4++;
        s3 += sizeof(DispSlot);
    } while (s4 < 8);

    sys_prim_ofs = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    dbg_sp_count = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;

    j = disp_buf;

    sys_draw_ctx = (char *)&sys_draw_ctxs[j];
    *(char **)prim_ft3_next = prim_ft3_buf[j];
    prim_ft4_next = prim_ft4_buf[j];
    prim_gt3_next = prim_gt3_buf[j];
    prim_gt4_next = prim_gt4_buf[j];

    ((void (*)(void *, void *))DrawSyncCallback)((void *)sys_drawsync_cb,
                                              (void *)sys_draw_ctxs);
}

/* Empty; called by menu_frame before the frame counter. */
void menu_frame_hook(void) {
}


/* Copies scratchpad words 0-6 and 8-18 to the buffer scratch_save_buf points to. */
#define SP_SAVE() \
    { \
        FontState *save = (FontState *)scratch_save_buf; \
        save->x = FONT_VAL(x); \
        save->y = FONT_VAL(y); \
        save->home_x = FONT_VAL(home_x); \
        save->home_y = FONT_VAL(home_y); \
        save->color = FONT_VAL(color); \
        save->src = FONT_VAL(src); \
        save->font_no = FONT_VAL(font_no); \
        save->cell_h = FONT_VAL(cell_h); \
        save->glyph_set = FONT_VAL(glyph_set); \
        save->row_w = FONT_VAL(row_w); \
        save->u = FONT_VAL(u); \
        save->v = FONT_VAL(v); \
        save->cell_w = FONT_VAL(cell_w); \
        save->alt_glyph_set = FONT_VAL(alt_glyph_set); \
        save->alt_row_w = FONT_VAL(alt_row_w); \
        save->alt_u = FONT_VAL(alt_u); \
        save->alt_v = FONT_VAL(alt_v); \
        save->wide_w = FONT_VAL(wide_w); \
    }

/* Swaps the scratchpad words through the buffers of slots 1, 3 and 2 (each
   slot's pointer at +0x3C), running menu_update with slot 3's and
   dbg_menu_update with slot 2's; before each load the current words go to
   scratch_save_buf, and each load sets disp_cur_slot to the slot. */
void menu_update_slots(void) {
    SP_SAVE();
    {
        FontState *src = (FontState *)disp_slots[1].rec;

        FONT_VAL(x) = src->x;
        FONT_VAL(y) = src->y;
        FONT_VAL(home_x) = src->home_x;
        FONT_VAL(home_y) = src->home_y;
        FONT_VAL(color) = src->color;
        FONT_VAL(src) = src->src;
        FONT_VAL(font_no) = src->font_no;
        FONT_VAL(clut) = src->clut;
        FONT_VAL(cell_h) = src->cell_h;
        FONT_VAL(glyph_set) = src->glyph_set;
        FONT_VAL(row_w) = src->row_w;
        FONT_VAL(u) = src->u;
        FONT_VAL(v) = src->v;
        disp_cur_slot = (char *)&disp_slots[1];
        scratch_save_buf = (char *)src;
        FONT_VAL(cell_w) = src->cell_w;
        FONT_VAL(alt_glyph_set) = src->alt_glyph_set;
        FONT_VAL(alt_row_w) = src->alt_row_w;
        FONT_VAL(alt_u) = src->alt_u;
        FONT_VAL(alt_v) = src->alt_v;
        FONT_VAL(wide_w) = src->wide_w;
    }
    SP_SAVE();
    {
        FontState *src = (FontState *)disp_slots[3].rec;

        FONT_CUR->x = src->x;
        disp_cur_slot = (char *)&disp_slots[3];
        scratch_save_buf = (char *)src;
        FONT_CUR->y = src->y;
        FONT_CUR->home_x = src->home_x;
        FONT_CUR->home_y = src->home_y;
        FONT_CUR->color = src->color;
        FONT_CUR->src = src->src;
        FONT_CUR->font_no = src->font_no;
        FONT_CUR->clut = src->clut;
        FONT_CUR->cell_h = src->cell_h;
        FONT_CUR->glyph_set = src->glyph_set;
        FONT_CUR->row_w = src->row_w;
        FONT_CUR->u = src->u;
        FONT_CUR->v = src->v;
        FONT_CUR->cell_w = src->cell_w;
        FONT_CUR->alt_glyph_set = src->alt_glyph_set;
        FONT_CUR->alt_row_w = src->alt_row_w;
        FONT_CUR->alt_u = src->alt_u;
        FONT_CUR->alt_v = src->alt_v;
        FONT_CUR->wide_w = src->wide_w;
    }
    menu_update();
    SP_SAVE();
    {
        FontState *src = (FontState *)disp_slots[2].rec;

        FONT_CUR->x = src->x;
        FONT_CUR->y = src->y;
        FONT_CUR->home_x = src->home_x;
        FONT_CUR->home_y = src->home_y;
        FONT_CUR->color = src->color;
        FONT_CUR->src = src->src;
        FONT_CUR->font_no = src->font_no;
        FONT_CUR->clut = src->clut;
        FONT_CUR->cell_h = src->cell_h;
        FONT_CUR->glyph_set = src->glyph_set;
        FONT_CUR->row_w = src->row_w;
        FONT_CUR->u = src->u;
        FONT_CUR->v = src->v;
        disp_cur_slot = (char *)&disp_slots[2];
        scratch_save_buf = (char *)src;
        FONT_CUR->cell_w = src->cell_w;
        FONT_CUR->alt_glyph_set = src->alt_glyph_set;
        FONT_CUR->alt_row_w = src->alt_row_w;
        FONT_CUR->alt_u = src->alt_u;
        FONT_CUR->alt_v = src->alt_v;
        FONT_CUR->wide_w = src->wide_w;
    }
    dbg_menu_update();
}

/* Set-up of game state 3, the briefing and hangar menus: resets the display
   globals, allocates the 0x9000-byte buffer hgr_unpack_buf, then, by the previous
   state (sys_prev_mode) and the game state's flags, loads the scene in the
   foreground (menu_init_sync) or the background (menu_init_async), records a
   result for missions 0x12-0x14 and calls sys_exec_load_and_run, or ends the state at
   once (next state 2); then puts the draw and display environments. */
void menu_init(void)
{

    menu_init_globals();
    menu_init_gfx();
    hgr_unpack_buf = (u8 *)sys_heap_alloc(0x9000);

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

    PutDrawEnv(&((DispSlot *)disp_cur_slot)->env[disp_buf]);
    PutDispEnv((DISPENV *)sys_draw_ctx);
    SetDispMask(1);
}

/* Builds the five-word argument block for cdq_set_stream_list from a table and the two selector bytes, then calls it and cdq_stream_ctl. */
void menu_init_music(void)
{
    int t[33] = {
        0x3F, 0x3D, 0x32, 0x28, 0x24, 0x26, 0x34, 0x36,
        0x3A, 0x38, 0x2E, 0x2F, 0x2A, 0x3F, 0x39, 0x27,
        0x29, 0x3F, 0x22, 0x3F, 0x25, 0x31, 0x2D, 0x2C,
        0x23, 0x3B, 0x2B, 0x35, 0x30, 0x3C, 0x37, 0x3E,
        0x33,
    };
    int a[5];

    a[0] = 0x15;
    if (msel_choice_missions[0] > 0x1C)
        a[1] = 0x21;
    else
        a[1] = 0x20;
    a[2] = 0x11;
    a[3] = t[msel_choice_missions[0]];
    a[4] = t[msel_choice_missions[1]];
    cdq_set_stream_list(a, 5);
    cdq_stream_ctl(0, 0xB40, 0x100);
}
