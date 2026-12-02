#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"
extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);

extern void callback(void);
extern unsigned char D_801CAC58[];

/* The save file's title, as the card menu shows it: "ACECOMBAT2" in
   full-width Shift-JIS. The first thing in this unit's read-only data; the
   header writer below still reaches it by name. */
const char D_801CA8F4[] = "\x82\x60\x82\x62\x82\x64\x82\x62\x82\x6E"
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
extern unsigned char D_801DCE18[];

extern int func_801CDD98(int, int);
extern void func_801CE4B8(int *record);

/* BIOS calls, by table and number: TestEvent (B 0x0B), format (B 0x41),
   firstfile (B 0x42) and nextfile (B 0x43). */
extern int TestEvent(int event);
extern int format(char *name);
extern DIRENTRY *firstfile(char *name, DIRENTRY *dir);
extern DIRENTRY *nextfile(DIRENTRY *dir);
/* sprintf-shaped: a buffer, a format, then the values. */
extern int sprintf(char *buf, char *fmt, ...);
extern void _card_info(int chan);
extern int func_801D069C(void);
extern int func_801D07FC(void);
extern void func_801D0880(void);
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
extern int func_801D0C0C(int port, int slot);
extern void func_801D07A4(void);
extern int func_801D0720(void);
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
extern u8 D_801DF7E8[];
extern int func_801D02D4(u8 *save);
extern int func_801D03E4(u8 *data);
extern int func_801D00C0(void);
/* Pieces of the save file's header: the colour table and three icon frames. */
extern char D_801DCB74[];
extern char D_801DCB94[];
extern char D_801DCC14[];
extern char D_801DCC94[];
typedef struct { char data[21]; } SaveTitle;
typedef struct { char data[32]; } SaveBytes20;
typedef struct { char data[0x80]; } SaveBytes80;
extern int func_801D09AC(int count, char *name);
extern int func_801D0230(void);
extern int func_801D08D8(int port, int slot);
extern int func_801D0A38(int port, int slot, char *name, void *buf, int blocks);

/* Name tables with a shared fallback string used when the id is out of range. */
extern char *D_801DCFE4[];
extern char *D_801DD064[];
extern char D_801CB094[];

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
extern void func_801D0424(int pad);
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);
extern void StopPAD(void);

/* Builds a two-field record on the stack and hands it over. The frame is
   larger than the two fields need, so the local is wider than it is used. */
void func_801CFC00(int arg) {
    int record[4]; /* FAKE(pad): wider than the two fields used; sizes the frame */

    record[0] = func_801CDD98(1, arg);
    record[1] = 1;
    func_801CE4B8(record);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_801D0424 untouched, in the same register. */
void func_801CFC38(int pad) {
    func_801D0424(pad);
}

/* Build the save file in the game's buffer: the 0x200-byte header at 0xE30
   (magic, title, colour table, three icon frames), then load the card's copy
   of the save over it. Of the two stored copies of the data, takes the first
   whose checksum is good, repairing the other from it. Returns 0, or -1 if the
   card would not load or neither copy is good. */
int func_801CFC58(void) {
    u8 *buf = D_801DCD14;
    u8 *hdr = buf + 0xE30;
    int i;
    int ret;

    hdr[0] = 0x53;
    hdr[1] = 0x43;
    hdr[2] = 0x13;
    hdr[3] = 1;
    *(SaveTitle *)(hdr + 4) = *(SaveTitle *)D_801CA8F4;
    {
        u8 *p = buf + 0xE4B;
        for (i = 0x1B; i >= 0; i--) {
            p[0x44] = 0;
            p--;
        }
    }
    *(SaveBytes20 *)(hdr + 0x60) = *(SaveBytes20 *)D_801DCB74;
    *(SaveBytes80 *)(hdr + 0x80) = *(SaveBytes80 *)D_801DCB94;
    *(SaveBytes80 *)(hdr + 0x100) = *(SaveBytes80 *)D_801DCC14;
    *(SaveBytes80 *)(hdr + 0x180) = *(SaveBytes80 *)D_801DCC94;
    *(int *)(D_801DCD14 + 0x8AC) = 0;
    *(short *)(D_801DCD14 + 0xABE) = 0x4FFF;
    func_801D00C0();
    if (D_801F7D08 != 0) {
        return -1;
    }
    if (func_801D03E4(D_801DCD14 + 0x1030) == 1) {
        *(SaveWords360 *)(D_801DCD14 + 0x8B4) = *(SaveWords360 *)(D_801DCD14 + 0x1030);
        ret = 0;
    } else {
        if (func_801D03E4(D_801DCD14 + 0x2470) != 1) {
            return -1;
        }
        *(SaveWords360 *)(D_801DCD14 + 0x1030) = *(SaveWords360 *)(D_801DCD14 + 0x2470);
        *(SaveWords360 *)(D_801DCD14 + 0x8B4) = *(SaveWords360 *)(D_801DCD14 + 0x2470);
        ret = 0;
    }
    *(int *)(D_801DCD14 + 0x8AC) = 2;
    return ret;
}

/* Load the save from the card in port 0 and, if that worked, copy its three
   parts into the game's data. Returns func_801D02D4's status, also kept in
   D_801F7D08. */
int func_801D00C0(void) {
    u8 *save = D_801DF7E8;

    D_801F7D08 = func_801D02D4(save);
    if (D_801F7D08 == 0) {
        *(SaveBytes200 *)(D_801DCD14 + 0xE30) = *(SaveBytes200 *)save;
        *(SaveWords360 *)(D_801DCD14 + 0x1030) = *(SaveWords360 *)(save + 0x200);
        *(SaveWords360 *)(D_801DCD14 + 0x2470) = *(SaveWords360 *)(save + 0x1640);
    }
    return D_801F7D08;
}

/* Check the card in port 0, slot 0, retrying while it reports an error, and
   turn the answer into a status: 1 none, 2 unformatted, 3 error, 9 new card,
   0 ready. */
int func_801D0230(void) {
    int i;
    int ret;

    i = 0;
    do {
        ret = func_801D0C0C(0, 0);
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
   otherwise the card's status from func_801D0230. */
int func_801D02D4(u8 *save) {
    char name[21] = "BASLUS-00404ACECMBT2";
    int status;
    int i;

    status = func_801D0230();
    if (status != 0 && status != 9) {
        return status;
    }
    if (func_801D09AC(func_801D08D8(0, 0), name) == 0) {
        return 7;
    }
    for (i = 0; i < 3; i++) {
        if (func_801D0A38(0, 0, name, save, 1) >= 0) {
            return 0;
        }
    }
    return 8;
}

/* Whether a save block's checksum holds: the sum of its first 0x35C bytes
   against the word that follows them. Returns 1 if so. */
int func_801D03E4(u8 *data) {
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
void func_801D0424(int pad) {
    InitCARD(pad);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    EnterCriticalSection();
    D_801F7CEC = OpenEvent(0xF4000001, 0x0004, 0x2000, 0);
    D_801F7CF0 = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    D_801F7CF4 = OpenEvent(0xF4000001, 0x0100, 0x2000, 0);
    D_801F7CF8 = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    D_801F7D0C = OpenEvent(0xF0000011, 0x0004, 0x2000, 0);
    D_801F7D10 = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    D_801F7D14 = OpenEvent(0xF0000011, 0x0100, 0x2000, 0);
    D_801F7D18 = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    ExitCriticalSection();
    EnableEvent(D_801F7CEC);
    EnableEvent(D_801F7CF0);
    EnableEvent(D_801F7CF4);
    EnableEvent(D_801F7CF8);
    EnableEvent(D_801F7D0C);
    EnableEvent(D_801F7D10);
    EnableEvent(D_801F7D14);
    EnableEvent(D_801F7D18);
}

/* Shut down card handling: close all eight events with interrupts off, then
   stop the card driver. */
void func_801D05EC(void) {
    EnterCriticalSection();
    CloseEvent(D_801F7CEC);
    CloseEvent(D_801F7CF0);
    CloseEvent(D_801F7CF4);
    CloseEvent(D_801F7CF8);
    CloseEvent(D_801F7D0C);
    CloseEvent(D_801F7D10);
    CloseEvent(D_801F7D14);
    CloseEvent(D_801F7D18);
    ExitCriticalSection();
    StopCARD();
}

/* Wait for the software card driver to finish: 1 done, 2 error, 3 timeout,
   4 new card. */
int func_801D069C(void) {
    while (1) {
        if (TestEvent(D_801F7CEC) == 1) return 1;
        if (TestEvent(D_801F7CF0) == 1) return 2;
        if (TestEvent(D_801F7CF4) == 1) return 3;
        if (TestEvent(D_801F7CF8) == 1) return 4;
    }
}

/* The same test without waiting: 0 while the driver is still busy. */
int func_801D0720(void) {
    if (TestEvent(D_801F7CEC) == 1) return 1;
    if (TestEvent(D_801F7CF0) == 1) return 2;
    if (TestEvent(D_801F7CF4) == 1) return 3;
    if (TestEvent(D_801F7CF8) == 1) return 4;
    return 0;
}

/* Clear the software card events by testing each once. */
void func_801D07A4(void) {
    TestEvent(D_801F7CEC);
    TestEvent(D_801F7CF0);
    TestEvent(D_801F7CF4);
    TestEvent(D_801F7CF8);
}

/* Wait for the hardware card driver to finish: 1 done, 2 error, 3 timeout,
   4 new card. */
int func_801D07FC(void) {
    while (1) {
        if (TestEvent(D_801F7D0C) == 1) return 1;
        if (TestEvent(D_801F7D10) == 1) return 2;
        if (TestEvent(D_801F7D14) == 1) return 3;
        if (TestEvent(D_801F7D18) == 1) return 4;
    }
}

/* Clear the hardware card events by testing each once. */
void func_801D0880(void) {
    TestEvent(D_801F7D0C);
    TestEvent(D_801F7D10);
    TestEvent(D_801F7D14);
    TestEvent(D_801F7D18);
}

/* List a card's files into the directory table; returns how many there are. */
int func_801D08D8(int port, int slot) {
    char path[32];
    DIRENTRY *dir;
    int count = 0;

    sprintf(path, "bu%1d%1d:*", port, slot);
    dir = D_801F7978;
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
int func_801D0958(int count) {
    int unused; /* FAKE(pad): unused local; purpose unknown */
    int i;
    int used = 0;

    for (i = 0; i < count; i++) {
        used += (D_801F7978 + i)->size;
    }
    used = used / 8192;
    return 15 - used;
}

/* Whether the directory's first count entries include the named file. Names
   are compared up to the end of the one given, at most 21 characters. */
int func_801D09AC(int count, char *name) {
    int unused; /* FAKE(pad): unused local; purpose unknown */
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
            if (name[j] != D_801F7978[i].name[j]) {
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
int func_801D0A38(int port, int slot, char *name, void *buf, int blocks) {
    char path[32];
    int fd;
    int ret;
    int size;

    
    sprintf(path, "bu%1d%1d:%s", port, slot, name);
    size = blocks * 8192;
    fd = open(path, 0x8001);
    if (fd != -1) {
        func_801D07A4();
        read(fd, buf, size);
        while ((ret = func_801D0720()) == 0) {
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
int func_801D0B04(int port, int slot, char *name, void *buf, int blocks, int create) {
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
        func_801D07A4();
        write(fd, buf, size);
        while ((ret = func_801D0720()) == 0) {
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
int func_801D0C0C(int port, int slot) {
    int chan = port * 16 + slot;
    int ret;

    _card_info(chan);
    switch (func_801D069C()) {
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
        func_801D0880();
        _card_clear(chan);
        func_801D07FC();
        break;
    default:
        ret = -3;
        break;
    }
    if (ret == -1 || ret == -3) {
        return ret;
    }
    func_801D07A4();
    _card_load(chan);
    switch (func_801D069C()) {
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
int func_801D0D3C(int port, int slot) {
    char path[8];
    int ret;

    sprintf(path, "bu%1d%1d:", port, slot);
    func_801D0880();
    format(path);
    ret = func_801D07FC();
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
int func_801D0DA4(int port, int slot) {
    _card_info(port * 16 + slot);
    switch (func_801D069C()) {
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

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", InitHeap);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", Exec);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", FlushCache);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", _bu_init);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", SystemError);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", OpenEvent);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", CloseEvent);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", TestEvent);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", EnableEvent);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", ChangeTh);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", EnterCriticalSection);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", ExitCriticalSection);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", open);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", read);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", write);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", close);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", format);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", firstfile);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", nextfile);

INCLUDE_ASM("asm/usa/main/nonmatchings/7C00", ChangeClearPAD);

