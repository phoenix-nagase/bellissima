#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"
extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);

extern void callback(void);

/* The save file's title, as the card menu shows it: "ACECOMBAT2" in
   full-width Shift-JIS. The first thing in this unit's read-only data; the
   header writer below still reaches it by name. */
const char save_title[] = "\x82\x60\x82\x62\x82\x64\x82\x62\x82\x6E"
                          "\x82\x6C\x82\x61\x82\x60\x82\x73\x82\x51";

/* Callees still in assembly. Signatures come from the registers each call site
   sets, not from a declaration anywhere, so they are provisional. */
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];

/* Copies a block of the given size; the two callers below pass the sizes of a
   drawing environment (92) and a display environment (20). */
extern void memcpy(int arg, void *src, int size);

extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);

/* BIOS calls, by table and number: TestEvent (B 0x0B), format (B 0x41),
   firstfile (B 0x42) and nextfile (B 0x43). */
extern int TestEvent(int event);
extern int format(char *name);
extern DIRENTRY *firstfile(char *name, DIRENTRY *dir);
extern DIRENTRY *nextfile(DIRENTRY *dir);
/* sprintf-shaped: a buffer, a format, then the values. */
extern int sprintf(char *buf, char *fmt, ...);
extern void _card_info(int chan);
extern int card_wait_sw_event(void);
extern int card_wait_hw_event(void);
extern void card_clear_hw_events(void);
/* More BIOS calls: CloseEvent (B 0x09), ExitCriticalSection (syscall 2),
   and the file calls open, read, write and close (B 0x32, 0x34-0x36). */
extern int CloseEvent(int event);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern int open(char *name, int mode);
extern int read(int fd, void *buf, int n);
extern int write(int fd, void *buf, int n);
extern int close(int fd);
extern void _card_clear(int chan);
extern void _card_load(int chan);
extern void StopCARD(void);
extern int card_load_dir(int port, int slot);
extern void card_clear_sw_events(void);
extern int card_test_sw_event(void);
/* _bu_init (A 0x70), OpenEvent (B 0x08), EnableEvent (B 0x0C) and
   ChangeClearPad (B 0x5B); the card driver's init and start. */
extern void _bu_init(void);
extern int OpenEvent(u32 desc, int spec, int mode, void *handler);
extern int EnableEvent(int event);
extern void ChangeClearPAD(int mode);
extern void InitCARD(int pad);
extern void StartCARD(void);
/* The save is read into a buffer past the end of the module, then copied out
   in three parts: the first 0x200 bytes with no alignment assumed, the other
   two as words. */
typedef struct { char data[0x200]; } SaveBytes200;
typedef struct { int data[0x360 / 4]; } SaveWords360;
/* save_card's .bss, 0x801DF7E8-0x801E13A8. */
static u8 save_buf[0x1BC0];
extern int save_read_file(u8 *save);
extern int save_sys_check_sum(u8 *data);
extern int save_read_card(void);
typedef struct { char data[32]; } SaveBytes20;
typedef struct { char data[0x80]; } SaveBytes80;
extern int card_dir_has_file(int count, char *name);
extern int save_open(void);
extern int card_dir_count(int port, int slot);
extern int card_read_file(int port, int slot, char *name, void *buf, int blocks);

/* Name tables with a shared fallback string used when the id is out of range. */
extern char *CD_comstr[];
extern char *CD_intstr[];

extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int arg);
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void DrawOTag(void *table);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern void SetPatchPad(void);
extern void _patch_pad(void);
extern void ChangeClearPAD(int);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);
extern void PAD_init2(int, int, int, int);

extern void StopCARD2(void);
extern void _patch_card2(void);
extern void _ExitCard(void);
extern void DeliverEvent(unsigned int, int);
extern void StopPAD2(void);
extern void DesablePAD(void);

/* Callees of the thin wrappers below, still in assembly. Declared with no
   arguments because the wrappers pass none; their real signatures are
   whatever these turn out to take when they are converted. */
extern void card_init(int pad);
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);
extern void StopPAD(void);

/* save_card's .data, 0x801DCB74-0x801DCD18. */
/* Pieces of the save file's header: the colour table and three icon frames. */
char save_icon_clut[32] = {
    -1, -1, 0x1D, 0x80, 0x7B, 0xEF, 0x39, 0xE7,
    0xB5, 0xD6, 0xD3, 0x98, 0x13, 0x80, 0x31, 0xC6,
    0x0C, 0x80, 0x4A, 0xA9, 0xC6, 0x98, 6, 0x80,
    0, 0, 0, 0x88, 0, 0x80, 0, 0x88,
};
/* The icon's first and third frames: the European releases have them the
   other way round. */
#define SAVE_ICON_FRAME_A { \
    0xCC, 0xCC, 0x2A, 0x22, 0x22, 0x22, 0xCC, 0xCC, \
    0xCC, 0x2C, 0x12, 0x11, 0x11, 0x11, 0xD7, 0xCC, \
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x11, 0x71, 0xCD, \
    0x2C, 0x11, 0x11, 0x11, 0x11, 0x71, 0x11, 0xD7, \
    0xCC, 0x12, 0x11, 0x11, 0x11, 0x17, 0x17, 0xD7, \
    0xCC, 0x2C, 0x11, 0x51, 0x51, 0x51, 0x71, 0x71, \
    0xCC, 0x12, 0x66, 0x16, 0x25, 0x15, 0x75, 0x75, \
    0x2C, 0x61, 0xAA, 0x6A, 0x61, 0x62, 0x76, 0x75, \
    0xCC, 0xD4, 0xDD, 0x3D, 0x66, 0x25, 0x76, 0x77, \
    0x2C, 0xA7, 0xCD, 0x3C, 0x66, 0x26, 0x36, 0xA7, \
    0x82, 0x83, 0xCA, 0x3C, 0x68, 0x38, 0x38, 0xD7, \
    0x34, 0x38, 0x77, 0x83, 0x86, 0x96, 0x77, 0xDA, \
    0x84, 0x73, 0xB3, 0x88, 0x88, 0x98, 0xA7, 0xCD, \
    0x7D, 0x88, 0x88, 0x88, 0x88, 0x99, 0xDA, 0xCC, \
    0xDC, 0xB7, 0xBB, 0xBB, 0x99, 0xDD, 0xCD, 0xCC, \
    0xCC, 0x7D, 0x77, 0x99, 0xDD, 0xCC, 0xCC, 0xCC, \
}
#define SAVE_ICON_FRAME_C { \
    0xCC, 0xCC, 0x2A, 0x22, 0x22, 0x22, 0xCC, 0xCC, \
    0xCC, 0x2C, 0x12, 0x11, 0x11, 0x11, 0xD7, 0xCC, \
    0xCC, 0x12, 0x11, 0x11, 0x11, 0xDD, 0xDD, 0xCD, \
    0x2C, 0x11, 0x11, 0x11, 0xD1, 2, 0x20, 0xDD, \
    0xCC, 0x12, 0x11, 0x11, 0x0D, 0x33, 0x43, 0xD2, \
    0xCC, 0x2C, 0x11, 0xD1, 0x30, 0xA7, 0x37, 0xD7, \
    0xCC, 0x12, 0x66, 0xD6, 0x32, 0xDA, 0x34, 0xD7, \
    0x2C, 0x61, 0xAA, 0xDA, 0xDD, 0x2D, 0x73, 0x7D, \
    0xCC, 0xD4, 0xDD, 0x3D, 0xD6, 0x32, 0xD7, 0x77, \
    0x2C, 0xA7, 0xCD, 0x3C, 0x0D, 0x73, 0x3D, 0xA7, \
    0x82, 0x83, 0xCA, 0xDC, 0x30, 0xD7, 0x38, 0xD7, \
    0x34, 0x38, 0x77, 0x0D, 0x73, 0xDD, 0x7D, 0xDA, \
    0x84, 0x73, 0xD3, 0x34, 0x33, 0x33, 0xD7, 0xCD, \
    0x7D, 0x88, 0xD8, 0x33, 0x33, 0x73, 0xDD, 0xCC, \
    0xDC, 0xB7, 0xDB, 0x77, 0x77, 0xD7, 0xCD, 0xCC, \
    0xCC, 0x7D, 0xD7, 0xDD, 0xDD, 0xDD, 0xCC, 0xCC, \
}
#ifdef REGION_EUROPE
#define SAVE_ICON_FIRST SAVE_ICON_FRAME_C
#define SAVE_ICON_THIRD SAVE_ICON_FRAME_A
#else
#define SAVE_ICON_FIRST SAVE_ICON_FRAME_A
#define SAVE_ICON_THIRD SAVE_ICON_FRAME_C
#endif
char save_icon_0[128] = SAVE_ICON_FIRST;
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
char save_icon_2[128] = SAVE_ICON_THIRD;
/* Points at 0x80010000, the start of overlay RAM; the resident code reaches
   overlay data through it at offsets such as 0x8AC and 0xE30. */
unsigned char *sys_data = (unsigned char *)0x80010000;

/* save_card's uninitialised data: commons, which the linker places. */
int card_ev_sw_ioe;
int card_ev_sw_error;
int card_ev_sw_timeout;
int card_ev_sw_new;
int save_status;
int card_ev_hw_ioe;
int card_ev_hw_error;
int card_ev_hw_timeout;
int card_ev_hw_new;
DIRENTRY card_dir[15];

/* Builds a two-field record on the stack and hands it over. The frame is
   larger than the two fields need, so the local is wider than it is used.
   It is cdld_request_count's frame count for entry arg of file table 1,
   discarded; the same function is in the other two programs. */
// name?: cdld_file_frames (the result is discarded and nothing calls it; purpose unknown)
void cdld_file_frames(int arg) {
    int record[4]; /* FAKE(pad): wider than the two fields used; sizes the frame */

    record[0] = filetab_entry(1, arg);
    record[1] = 1;
    cdld_request_count(record);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches card_init untouched, in the same register. sys_init_files
   calls it with 1, where the game program's sys_init_hw calls its save_init,
   which opens the card events the same way. Declared int, with no return
   value (see sys_init_files). */
int save_init(int pad) {
    card_init(pad);
}

/* Build the save file in the game's buffer: the 0x200-byte header at 0xE30
   (magic, title, colour table, three icon frames; the third byte, the
   icon's frame count, says one in Europe), then load the card's copy
   of the save over it. Of the two stored copies of the data, takes the first
   whose checksum is good, repairing the other from it. Returns 0, or -1 if the
   card would not load or neither copy is good. */
int save_boot_load(void) {
    u8 *buf = sys_data;
    u8 *hdr = buf + 0xE30;
    int i;
    int ret;

    hdr[0] = 0x53;
    hdr[1] = 0x43;
#ifdef REGION_EUROPE
    hdr[2] = 0x11;
#else
    hdr[2] = 0x13;
#endif
    hdr[3] = 1;
    *(SaveTitle *)(hdr + 4) = *(SaveTitle *)save_title;
    {
        u8 *p = buf + 0xE4B;
        for (i = 0x1B; i >= 0; i--) {
            p[0x44] = 0;
            p--;
        }
    }
    *(SaveBytes20 *)(hdr + 0x60) = *(SaveBytes20 *)save_icon_clut;
    *(SaveBytes80 *)(hdr + 0x80) = *(SaveBytes80 *)save_icon_0;
    *(SaveBytes80 *)(hdr + 0x100) = *(SaveBytes80 *)save_icon_1;
    *(SaveBytes80 *)(hdr + 0x180) = *(SaveBytes80 *)save_icon_2;
    *(int *)(sys_data + 0x8AC) = 0;
    *(short *)(sys_data + 0xABE) = 0x4FFF;
    save_read_card();
    if (save_status != 0) {
        return -1;
    }
    if (save_sys_check_sum(sys_data + 0x1030) == 1) {
        *(SaveWords360 *)(sys_data + 0x8B4) = *(SaveWords360 *)(sys_data + 0x1030);
        ret = 0;
    } else {
        if (save_sys_check_sum(sys_data + 0x2470) != 1) {
            return -1;
        }
        *(SaveWords360 *)(sys_data + 0x1030) = *(SaveWords360 *)(sys_data + 0x2470);
        *(SaveWords360 *)(sys_data + 0x8B4) = *(SaveWords360 *)(sys_data + 0x2470);
        ret = 0;
    }
    *(int *)(sys_data + 0x8AC) = 2;
    return ret;
}

/* Load the save from the card in port 0 and, if that worked, copy its three
   parts into the game's data. Returns save_read_file's status, also kept in
   save_status. */
int save_read_card(void) {
    u8 *save = save_buf;

    save_status = save_read_file(save);
    if (save_status == 0) {
        *(SaveBytes200 *)(sys_data + 0xE30) = *(SaveBytes200 *)save;
        *(SaveWords360 *)(sys_data + 0x1030) = *(SaveWords360 *)(save + 0x200);
        *(SaveWords360 *)(sys_data + 0x2470) = *(SaveWords360 *)(save + 0x1640);
    }
    return save_status;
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

/* Find the save file on the card in port 0 and read its one block, trying
   three times. 0 on success, 7 if there is no save, 8 if it would not read,
   otherwise the card's status from save_open. */
int save_read_file(u8 *save) {
#if defined(REGION_FRA)
    char name[21] = "BESCES-00901ACECMBT2";
#elif defined(REGION_GER)
    char name[21] = "BESCES-00902ACECMBT2";
#elif defined(REGION_EUR)
    char name[21] = "BESCES-00699ACECMBT2";
#elif defined(REGION_JAPAN)
    char name[21] = "BISLPS-00830ACECMBT2";
#else
    char name[21] = "BASLUS-00404ACECMBT2";
#endif
    int status;
    int i;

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

/* Whether a save block's checksum holds: the sum of its first 0x35C bytes
   against the word that follows them. Returns 1 if so. */
int save_sys_check_sum(u8 *data) {
    int sum = 0;
    u8 *p = data;
    int i = 0;
    int n = 0x35C;

    while (i < n) {
        i++;
        sum += *p++;
    }
    return sum == *(int *)(data + 0x35C);
}

/* Start card handling: initialise the card driver, passing on whether the
   pads are to keep running, then open and enable the eight card events, four
   for the software driver (descriptor 0xF4000001) and four for the hardware
   (0xF0000011): done, error, timeout and new card. */
void card_init(int pad) {
    InitCARD(pad);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    EnterCriticalSection();
    card_ev_sw_ioe = OpenEvent(0xF4000001, 0x0004, 0x2000, 0);
    card_ev_sw_error = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    card_ev_sw_timeout = OpenEvent(0xF4000001, 0x0100, 0x2000, 0);
    card_ev_sw_new = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    card_ev_hw_ioe = OpenEvent(0xF0000011, 0x0004, 0x2000, 0);
    card_ev_hw_error = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    card_ev_hw_timeout = OpenEvent(0xF0000011, 0x0100, 0x2000, 0);
    card_ev_hw_new = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    ExitCriticalSection();
    EnableEvent(card_ev_sw_ioe);
    EnableEvent(card_ev_sw_error);
    EnableEvent(card_ev_sw_timeout);
    EnableEvent(card_ev_sw_new);
    EnableEvent(card_ev_hw_ioe);
    EnableEvent(card_ev_hw_error);
    EnableEvent(card_ev_hw_timeout);
    EnableEvent(card_ev_hw_new);
}

/* Shut down card handling: close all eight events with interrupts off, then
   stop the card driver. */
void card_stop(void) {
    EnterCriticalSection();
    CloseEvent(card_ev_sw_ioe);
    CloseEvent(card_ev_sw_error);
    CloseEvent(card_ev_sw_timeout);
    CloseEvent(card_ev_sw_new);
    CloseEvent(card_ev_hw_ioe);
    CloseEvent(card_ev_hw_error);
    CloseEvent(card_ev_hw_timeout);
    CloseEvent(card_ev_hw_new);
    ExitCriticalSection();
    StopCARD();
}

/* Wait for the software card driver to finish: 1 done, 2 error, 3 timeout,
   4 new card. */
int card_wait_sw_event(void) {
    while (1) {
        if (TestEvent(card_ev_sw_ioe) == 1) return 1;
        if (TestEvent(card_ev_sw_error) == 1) return 2;
        if (TestEvent(card_ev_sw_timeout) == 1) return 3;
        if (TestEvent(card_ev_sw_new) == 1) return 4;
    }
}

/* The same test without waiting: 0 while the driver is still busy. */
int card_test_sw_event(void) {
    if (TestEvent(card_ev_sw_ioe) == 1) return 1;
    if (TestEvent(card_ev_sw_error) == 1) return 2;
    if (TestEvent(card_ev_sw_timeout) == 1) return 3;
    if (TestEvent(card_ev_sw_new) == 1) return 4;
    return 0;
}

/* Clear the software card events by testing each once. */
void card_clear_sw_events(void) {
    TestEvent(card_ev_sw_ioe);
    TestEvent(card_ev_sw_error);
    TestEvent(card_ev_sw_timeout);
    TestEvent(card_ev_sw_new);
}

/* Wait for the hardware card driver to finish: 1 done, 2 error, 3 timeout,
   4 new card. */
int card_wait_hw_event(void) {
    while (1) {
        if (TestEvent(card_ev_hw_ioe) == 1) return 1;
        if (TestEvent(card_ev_hw_error) == 1) return 2;
        if (TestEvent(card_ev_hw_timeout) == 1) return 3;
        if (TestEvent(card_ev_hw_new) == 1) return 4;
    }
}

/* Clear the hardware card events by testing each once. */
void card_clear_hw_events(void) {
    TestEvent(card_ev_hw_ioe);
    TestEvent(card_ev_hw_error);
    TestEvent(card_ev_hw_timeout);
    TestEvent(card_ev_hw_new);
}

/* List a card's files into the directory table; returns how many there are. */
int card_dir_count(int port, int slot) {
    char path[32];
    DIRENTRY *dir;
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
#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
int card_free_blocks(int count) {
    int i;
    int used = 0;

    for (i = 0; i < count; i++) {
        used += (card_dir + i)->size;
    }
    used = used / 8192;
    return 15 - used;
}
#endif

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

/* Read a file from a card, a whole number of 8 KB blocks; 0 on success. The
   open is asynchronous, so completion comes back through the card events. */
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

/* Write a file to a card, creating it with the given number of blocks first
   if asked; 0 on success. */
#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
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
#endif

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

/* Format a card: 1 on success, -1 on timeout, -3 otherwise. */
#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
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
#endif

/* Check a card: 1 present, 2 newly inserted, -1 timeout (none), -3 error. */
#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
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
#endif

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", InitHeap); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", Exec); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", FlushCache); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", _bu_init); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", SystemError); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", OpenEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", CloseEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", TestEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", EnableEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", ChangeTh); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", EnterCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", ExitCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", open); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", read); /* HASM: hand-written assembly */

#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", write); /* HASM: hand-written assembly */
#endif

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", close); /* HASM: hand-written assembly */

#if !defined(REGION_EUROPE) && !defined(REGION_JAPAN)
INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", format); /* HASM: hand-written assembly */
#endif

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", firstfile); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", nextfile); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/save_card", ChangeClearPAD); /* HASM: hand-written assembly */

