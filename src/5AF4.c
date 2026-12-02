#include "common.h"
#include "variables.h"

/* Two parallel four-entry tables reached through $gp: one of limits, one of
   base pointers. See the reader at 0x801CDD98, which bounds-checks an index
   against the first and returns an element address from the second. Named by
   address until their purpose is established. */
extern int *D_801DECC8;
extern int *D_801DECCC;
extern void func_801CF7FC(void);
extern int CdReady(int mode, unsigned char *result);
extern char D_801CA82C[];
extern char D_801CA838[];
extern char D_801CA84C[];
extern char D_801CA85C[];
extern char D_801CA86C[];
extern void *CdSearchFile(void *fpp, unsigned char *name);
extern int printf(char *fmt, ...);
extern void SystemError(int, int);
extern void ChangeTh(int);
extern void exit(int);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
typedef struct {
    int a;
    int sector;
} SectorEnt;
typedef struct {
    int a;
    int b;
    int c;
} Triple;
typedef struct {
    unsigned int len : 28;
    unsigned int type : 3;
} FileEnt;

void func_801CDAF4(int *p) {
    D_801DECC8 = p;
    D_801DECCC = p + 3;
}

extern int CdSync(int a, int b);
extern int CdControlF(unsigned char com, unsigned char *param);
extern int CdReadyCallback(int value);
extern int CdSyncCallback(int value);
extern void func_801CEBF4(int a);
extern int CdGetSector(int a, int b);
extern int CdPosToInt(int a);
extern void func_801CD520(int a);
extern int CdMix(unsigned char *p);
extern int abs(int);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern void puts(char *s);
extern int CdRead(int a, int b, int c);
extern int CdReadSync(int a, int b);
extern int CdIntToPos(int a, void *b);
extern void func_801CE7CC(short track);
extern void VSyncCallback(int callback);
extern void func_801CE06C(void);
void func_801CE780(short value);
void func_801CED74(unsigned char mode);
extern int func_801CE304(void *p);
extern unsigned char D_801DED08[];
void func_801CED3C(short level);

/* Finds three files on the disc, reads the headers of the first two into buf
   (growing the read until a header fits), fills the two tables at
   D_801DECC8/D_801DECCC with each header's entry count and entries, and turns
   each entry's sector offset into an absolute disc position (relative to the
   first and third file). Returns the address past the second header. */
int *func_801CDB08(int *buf, char *a, char *b, char *c)
{
    char *names[3];
    struct CdlLOC loc[3];
    struct CdlFILE file;
    int pos;
    int *p;
    int *q;
    SectorEnt *e;
    int i;
    int j;
    int n;
    int sectors;
    int size;
    int base;

    D_801DECC8 = buf;
    D_801DECCC = buf + 3;
    p = buf + 6;
    names[0] = a;
    names[1] = b;
    names[2] = c;
    for (i = 0; i < 3;) {
        switch ((int)CdSearchFile(&file, (unsigned char *)names[i])) {
        case -1:
            puts(D_801CA82C);
            break;
        case 0:
            printf(D_801CA838, names[i]);
            SystemError(0x43, 2);
            ChangeTh(0);
            exit(0);
        default:
            loc[i] = file.pos;
            i++;
        }
    }

    sectors = 1;
    for (i = 0; i < 2;) {
        while (CdControlB(2, (unsigned char *)&loc[i], 0) == 0) {
            puts(D_801CA84C);
        }
        while (CdRead(sectors, (int)p, 0x80) == 0) {
            puts(D_801CA85C);
        }
        if (CdReadSync(0, 0) != 0) {
            puts(D_801CA86C);
            continue;
        }
        size = ((unsigned int)(p[1] << 3) >> 11) + 1;
        if (sectors < size) {
            sectors = size;
            continue;
        }
        D_801DECC8[i] = p[1];
        D_801DECCC[i] = (int)(p + 2);
        i++;
        p += p[1] * 2 + 2;
    }
    D_801DECC8[2] = 0;
    D_801DECCC[2] = p[2];

    for (i = 0; i < 2; i++) {
        n = D_801DECC8[i];
        if (i == 0) {
            base = CdPosToInt((int)&loc[0]);
        } else {
            base = CdPosToInt((int)&loc[2]);
        }
        e = (SectorEnt *)D_801DECCC[i];
        for (j = 0; j < n; j++) {
            q = &e->sector;
            CdIntToPos(q[j * 2] + base, &pos);
            q[j * 2] = pos;
        }
    }
    return p;
}

/* The address of entry idx of table type (0 to 3, 8 bytes an entry), or null
   when either is out of range. */
int *func_801CDD98(unsigned int type, unsigned int idx) {
    unsigned int off;

    if (type < 4) {
        off = idx * 8;
        if (idx < D_801DECC8[type]) {
            return (int *)(D_801DECCC[type] + off);
        }
    }
    return 0;
}

/* Resets the loader's state and installs func_801CE06C as its callback. The
   second store re-reads the variable the first just cleared, because both are
   volatile. */
void func_801CDDE8(void) {
    D_801DEC24 = 0;
    D_801DEC20 = 0;
    D_801DEC1C = 0;
    D_801DEC3C = 0;
    D_801DEC38 = D_801DEC3C;
    D_801DEC40 = 0;
    func_801CE780(D_801DEBF4);
    func_801CE7CC(0);
    func_801CED3C(0x1000);
    D_801DEC4C = 1;
    VSyncCallback((int) func_801CE06C);
}

/* Handles a loader event. Event 5, once, resets the sequence and issues
   command 1. Event 2 advances D_801DEC20 one step through the sequence
   selected by D_801DEC1C, issuing one command per step. */
void func_801CDE58(unsigned char ev) {
    unsigned char arg;
    if (ev == 5 && !(D_801DEC24 & 1)) {
        D_801DEC20 = 0;
        D_801DEC24 |= 1;
        D_801DEC30 = 0;
        CdSyncCallback(0);
        CdControlF(1, 0);
        return;
    }
    if (ev != 2) {
        return;
    }
    switch (D_801DEC1C) {
    case 0:
        switch (D_801DEC20) {
        case 1:
            arg = 0xA0;
            CdControlF(0xE, (unsigned char *)&arg);
            D_801DEC20 = 2;
            break;
        case 2:
            D_801DEC44 = 0;
            CdReadyCallback((int) func_801CED74);
            CdControlF(6, 0);
            D_801DEC20 = 3;
            break;
        case 3:
            D_801DEC30 = 0;
            D_801DEC34 = 0;
            D_801DEC20 = 4;
            break;
        case 4:
            if (D_801DEC28 == 0) {
                D_801DEC20 = 5;
                CdSyncCallback(0);
            } else {
                D_801DEC20 = 0;
                func_801CE304(D_801DED08);
            }
            break;
        }
        break;
    case 1:
        switch (D_801DEC20) {
        case 1:
            CdControlF(0xD, (unsigned char *)&D_801DEC4C);
            D_801DEC20 = 2;
            break;
        case 2:
            arg = 0xC8;
            CdControlF(0xE, (unsigned char *)&arg);
            D_801DEC20 = 3;
            break;
        case 3:
            CdControlF(6, 0);
            D_801DEC20 = 4;
            break;
        case 4:
            func_801CEBF4(0);
            D_801DEC30 = 0;
            D_801DEC20 = 5;
            break;
        case 5:
            D_801DEC20 = 6;
            break;
        }
        break;
    case 2:
        break;
    }
}

void func_801CE06C(void)
{
    int pad[2]; /* FAKE(pad): frame size */
    int result;

    pad[0] = 0;
    pad[1] = 0;

    if (D_801DEC24 & 1) {
        int flag;

        D_801DEC30++;
        if ((D_801DEC30 & 7) != 0) {
            return;
        }

        result = CdSync(1, (int)pad);

        switch (D_801DEC20) {
        case 0:
            if (result != 2) {
                flag = 0;
            } else if (*(unsigned char *)pad & 0x10) {
                CdControlF(1, 0);
                flag = 0;
            } else {
                CdControlF(0x13, 0);
                D_801DEC20 = 1;
                flag = 0;
            }
            break;

        case 1:
            if (result == 2) {
                flag = 1;
            } else if (result == 5) {
                CdControlF(1, 0);
                D_801DEC20 = 0;
                flag = 0;
            } else {
                flag = 0;
            }
            break;

        default:
            flag = 0;
            break;
        }

        if (flag != 0) {
            D_801DEC40 = 0;
            D_801DEC20 = 0;
            D_801DEC24 = D_801DEC24 & -2;
            func_801CE304(D_801DED08);
        }
        return;
    }

    CdReady(1, (unsigned char *)pad);
    D_801DEC38 = pad[0];
    D_801DEC3C = pad[1];

    if (D_801DEC40 < 0 && (pad[0] & 0x20)) {
        D_801DEC40 = 1;
    }

    func_801CF7FC();

    if (D_801DEC20 == 0) {
        return;
    }

    switch (D_801DEC1C) {
    case 0:
        if (D_801DEC20 != 4) {
            return;
        }
        if (D_801DEC34 != 0) {
            return;
        }
        D_801DEC30 = D_801DEC30 + 1;
        if (D_801DEC30 < 0xB5) {
            return;
        }
        CdControlF(9, 0);
        return;

    case 1:
        if (D_801DEC20 != 5) {
            return;
        }
        if (D_801DEC40 > 0) {
            if (D_801DEC28 > 0) {
                D_801DEC28--;
                return;
            }
            func_801CEBF4(1);
            CdControlF(9, 0);
            D_801DEC40 = 0;
            return;
        }

        D_801DEC30 = D_801DEC30 + 1;
        if (D_801DEC30 < 0x97) {
            return;
        }
        CdSyncCallback(0);
        D_801DEC20 = 0;
        func_801CE304(D_801DED08);
        return;

    case 2:
        break;
    }
}

/* Starts a read request (an entry pointer, a mode, a value) when the loader
   is idle and the drive is ready: mode 0 takes the entry's length in
   2048-byte sectors and stores the value in D_801DEC48; mode 1 takes
   length * 48 / 15 * 50 / 60 and the entry's 3-bit type, and calls
   func_801CEBF4(1). It then copies the request to D_801DED08, installs
   func_801CDE58 as the sync callback and sends CdlSetloc with the entry's
   position. Returns 1 if started, 0 if busy. */
int func_801CE304(void *p) {
    Triple *q = p;
    int n;
    int pos;
    unsigned int len;

    if (D_801DEC20 != 0 || CdSync(1, 0) != 2) {
        return 0;
    }
    n = q->b;
    if (n != 1) {
        if (n == 0) {
            D_801DEC48 = q->c;
            len = ((((unsigned int)((FileEnt *)q->a)->len << 2) - 1) >> 11) + 1;
            D_801DEC28 = len;
            D_801DEC20 = 1;
        }
    } else {
        len = ((FileEnt *)q->a)->len * 48 / 15;
        len = len * 50 / 60;
        D_801DEC28 = len;
        D_801DEC4D = ((FileEnt *)q->a)->type;
        func_801CEBF4(1);
        D_801DEC50 = D_801DEC54;
        D_801DEC20 = n;
    }
    D_801DEC3C = 0;
    D_801DEC38 = D_801DEC3C;
    D_801DEC40 = -1;
    *(Triple *)D_801DED08 = *q;
    D_801DEC1C = q->b;
    pos = ((int *)q->a)[1];
    D_801DEC2C = CdPosToInt((int)&pos);
    CdSyncCallback((int)func_801CDE58);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

/* Converts the 28-bit value a request points to into a count, by its mode:
   mode 0 scales by 4 and divides by 2048, rounding up; mode 1 scales by 48/15
   then 50/60. Any other mode gives -1. */
typedef struct {
    int *value;
    int mode;
} PosRequest;

int func_801CE4B8(PosRequest *r) {
    int v = -1;
    switch (r->mode) {
    case 0:
        v = ((unsigned)((*r->value & 0xFFFFFFF) << 2) - 1 >> 11) + 1;
        break;
    case 1:
        v = (*r->value & 0xFFFFFFF) * 48 / 15;
        v = v * 50 / 60;
        break;
    }
    return v;
}

/* Completes the pending operation once the loader's state, the hardware
   status and the current stage agree: returns 1 when nothing is pending or
   when it completed, 0 otherwise. */
int func_801CE578(void) {
    if (D_801DEC20 == 0) {
        return 1;
    }
    if (CdSync(1, 0) == 2) {
        switch (D_801DEC1C) {
        case 0:
            if (D_801DEC20 == 4 && D_801DEC40 >= 0) {
                CdReadyCallback(0);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_801DEC20 = 0;
                D_801DEC40 = 0;
                return 1;
            }
            break;
        case 1:
            if (D_801DEC20 == 5 && D_801DEC40 >= 0) {
                func_801CEBF4(1);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_801DEC20 = 0;
                D_801DEC40 = 0;
                return 1;
            }
            break;
        case 2:
            break;
        }
    }
    return 0;
}

/* Polls the loader: 0 when no operation is pending, 1 when stage 5 (mode 0)
   or 6 (mode 1) was reached and is now cleared, 2 while still waiting. */
int func_801CE65C(void) {
    if (D_801DEC20 == 0) {
        return 0;
    }
    switch (D_801DEC1C) {
    case 0:
        if (D_801DEC20 == 5) {
            D_801DEC40 = 0;
            D_801DEC20 = 0;
            return 1;
        }
        break;
    case 1:
        if (D_801DEC20 == 6) {
            D_801DEC40 = 0;
            D_801DEC20 = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 2;
}

/* A three-word request; the first word points to another word. */
typedef struct {
    u32 *p;
    int b;
    int c;
} Request;

/* Starts a request in mode 1 when the loader is at stage 5: copies it to
   D_801DED08, moves to stage 4 and issues command 13 with bits 28-30 of the
   word the request points to as its parameter. Returns 0 when the hardware status is not 2 or the stage is
   not 5, 1 otherwise. */
int func_801CE6C8(Request *r) {
    if (D_801DEC20 != 0) {
        if (CdSync(1, 0) != 2) {
            return 0;
        }
        if (D_801DEC1C == 1) {
            if (D_801DEC20 != 5) {
                return 0;
            }
            D_801DEC20 = 4;
            *(Request *)D_801DED08 = *r;
            D_801DEC4D = (*r->p >> 28) & 7;
            CdControlF(13, (unsigned char *)&D_801DEC4C);
        }
    }
    return 1;
}

void func_801CE780(short value) {
    D_801DEBF4 = value;
    if (D_801DEC1C == 1 && D_801DEC20 == 5) {
        func_801CE7CC(D_801DEC50);
    }
}

/* Clamps lvl to 0..0x1000, stores it in D_801DEC50 and passes it to CdMix
   scaled to 0..255, as func_801CEBF4 does. */
static inline void set_cd_level(short lvl) {
    unsigned char d[4];
    short v;

    if (lvl < 0) {
        lvl = 0;
    } else if (lvl > 0x1000) {
        lvl = 0x1000;
    }
    D_801DEC50 = lvl;
    if ((short)D_801DEBF4 == 1) {
        short n = lvl * 255 / 0x2000;
        v = n;
        if (n >= 256) {
            v = 255;
        } else if (n < 0) {
            v = 0;
        }
        d[0] = v;
        d[1] = v;
        d[2] = v;
        d[3] = v;
    } else {
        short n = lvl * 255 / 0x1000;
        v = n;
        if (n >= 256) {
            v = 255;
        } else if (n < 0) {
            v = 0;
        }
        d[0] = v;
        d[1] = 0;
        d[2] = v;
        d[3] = 0;
    }
    CdMix(d);
}

/* The level setter: set_cd_level as a function; func_801CE8DC has the same
   body inlined three times. */
void func_801CE7CC(short lvl) {
    set_cd_level(lvl);
}

/* Moves the level D_801DEC50 towards a by at most b: returns 1 once it is
   within b and set to a, 0 after a partial step. */
int func_801CE8DC(short a, short b) {
    short d = D_801DEC50 - a;

    if (abs(d) <= b) {
        set_cd_level(a);
        return 1;
    }
    if (d > 0) {
        set_cd_level(D_801DEC50 - b);
    } else {
        set_cd_level(D_801DEC50 + b);
    }
    return 0;
}

/* With a non-zero argument, passes four zero bytes on; otherwise clamps the
   stored level D_801DEC50 to 0..0x1000 and passes it on as bytes scaled to
   0..255 (all four equal when D_801DEBF4 is 1, otherwise in the first and
   third place only). */
void func_801CEBF4(int a) {
    unsigned char c[4];
    unsigned char d[4];
    if (a != 0) {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
        c[3] = 0;
        func_801CD520(0);
        CdMix(c);
    } else {
        short lvl = D_801DEC50;
        short v;
        if (lvl < 0) {
            lvl = 0;
        } else if (lvl > 0x1000) {
            lvl = 0x1000;
        }
        D_801DEC50 = lvl;
        if ((short) D_801DEBF4 == 1) {
            short n = lvl * 255 / 0x2000;
            v = n;
            if (n >= 256) {
                v = 255;
            } else if (n < 0) {
                v = 0;
            }
            d[0] = v;
            d[1] = v;
            d[2] = v;
            d[3] = v;
        } else {
            short n = lvl * 255 / 0x1000;
            v = n;
            if (n >= 256) {
                v = 255;
            } else if (n < 0) {
                v = 0;
            }
            d[0] = v;
            d[1] = 0;
            d[2] = v;
            d[3] = 0;
        }
        CdMix(d);
        func_801CD520(1);
    }
}

/* Clamps a level to 0x1000; a negative one is taken as the maximum too. */
void func_801CED3C(short level) {
    if (level > 0x1000) {
        level = 0x1000;
    }
    if (level < 0) {
        level = 0x1000;
    }
    D_801DEC54 = level;
}

/* Counts a call in D_801DEC34. For argument 1 it reads three bytes, checks
   the number they give against the previous one (D_801DEC44) or the expected
   D_801DEC2C, then reads 0x200 bytes to D_801DEC48 and counts D_801DEC28
   down; any other argument, or a mismatch, sets the count to -1. Either way a
   finished or failed run ends with the calls to CdReadyCallback and
   CdControlF. */
void func_801CED74(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    D_801DEC34++;
    if (mode == 1) {
        CdGetSector((int) buf, 3);
        r = CdPosToInt((int) buf);
        if (D_801DEC44 == 0) {
            s = D_801DEC2C != r;
        } else if (r != D_801DEC44 + 1) {
            s = 2;
        }
        D_801DEC44 = r;
        CdGetSector(D_801DEC48, 0x200);
        D_801DEC28 = D_801DEC28 - 1;
        D_801DEC48 += 0x800;
        if (D_801DEC28 == 0) {
            CdReadyCallback(0);
            CdControlF(9, 0);
        }
    } else {
        s = 3;
    }
    if (s) {
        D_801DEC28 = -1;
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}

