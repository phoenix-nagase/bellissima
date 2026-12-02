#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

void func_80161CA4(int *p) {
    D_80182AF0 = p;
    D_80182AF4 = p + 3;
}

/* Loads the two file tables: looks up three files on the disc, reads the
 * first two into the buffer after `tab` (retrying, and re-reading with more
 * sectors when the entry count says the table is longer), records counts and
 * entry pointers in D_80182AF0/D_80182AF4, then turns each entry's sector
 * offset into an absolute disc position. Returns the end of the tables. */
int *func_80161CB8(int *tab, unsigned char *n0, unsigned char *n1, unsigned char *n2) {
    unsigned char *names[4];
    CdlLOC pos[4];
    CdlFILE file;
    int tmp;
    int *buf;
    int i, k, n, cnt, base;
    int *e;

    buf = tab + 6;
    D_80182AF0 = tab;
    D_80182AF4 = tab + 3;
    names[0] = n0;
    names[1] = n1;
    names[2] = n2;
    for (i = 0; i < 3;) {
        switch ((int)CdSearchFile(&file, names[i])) {
        case -1:
            puts(D_80160040);
            break;
        case 0:
            printf(D_8016004C, names[i]);
            SystemError(0x43, 2);
            ChangeTh(0);
            exit(0);
        default:
            pos[i] = file.pos;
            i++;
            break;
        }
    }
    n = 1;
    for (i = 0; i < 2;) {
        while (CdControlB(2, (unsigned char *)&pos[i], 0) == 0) {
            puts(D_80160060);
        }
        while (CdRead(n, (int)buf, 0x80) == 0) {
            puts(D_80160070);
        }
        if (CdReadSync(0, 0) != 0) {
            puts(D_80160080);
        } else {
            int k = ((unsigned int)(buf[1] << 3) >> 11) + 1;
            if (n < k) {
                n = k;
            } else {
                D_80182AF0[i] = buf[1];
                D_80182AF4[i] = (int)(buf + 2);
                i++;
                buf += buf[1] * 2 + 2;
            }
        }
    }
    D_80182AF0[2] = 0;
    D_80182AF4[2] = buf[2];
    for (i = 0; i < 8; i += 4) {
        cnt = *(int *)(i + (int)D_80182AF0);
        if (i == 0) {
            base = CdPosToInt((unsigned char *)&pos[0]);
        } else {
            base = CdPosToInt((unsigned char *)&pos[2]);
        }
        e = *(int **)(i + (int)D_80182AF4);
        for (k = 0; k < cnt; k++) {
            int *q = e + 1;
            CdIntToPos(q[k * 2] + base, (unsigned char *)&tmp);
            q[k * 2] = tmp;
        }
    }
    return buf;
}

/* The address of entry idx of table type (0 to 3, 8 bytes an entry), or null
   when either is out of range. */
int *func_80161F48(unsigned int type, unsigned int idx) {
    unsigned int off;

    if (type < 4) {
        off = idx * 8;
        if (idx < D_80182AF0[type]) {
            return (int *)(D_80182AF4[type] + off);
        }
    }
    return 0;
}

/* Resets the loader's state and installs func_8016221C as its callback. The
   second store re-reads the variable the first just cleared, because both are
   volatile. */
void func_80161F98(void) {
    D_80182A6C = 0;
    D_80182A68 = 0;
    D_80182A64 = 0;
    D_80182A84 = 0;
    D_80182A80 = D_80182A84;
    D_80182A88 = 0;
    func_801628DC(D_80182A40);
    func_80162928(0);
    func_80162E98(0x1000);
    D_80182A94 = 1;
    VSyncCallback((int) func_8016221C);
}

/* Handles a loader event. Event 5, once, resets the sequence and issues
   command 1. Event 2 advances D_80182A68 one step through the sequence
   selected by D_80182A64, issuing one command per step. */
void func_80162008(unsigned char ev) {
    unsigned char arg;
    if (ev == 5 && !(D_80182A6C & 1)) {
        D_80182A68 = 0;
        D_80182A6C |= 1;
        D_80182A78 = 0;
        CdSyncCallback(0);
        CdControlF(1, 0);
        return;
    }
    if (ev != 2) {
        return;
    }
    switch (D_80182A64) {
    case 0:
        switch (D_80182A68) {
        case 1:
            arg = 0xA0;
            CdControlF(0xE, (unsigned char *)&arg);
            D_80182A68 = 2;
            break;
        case 2:
            D_80182A8C = 0;
            CdReadyCallback((int) func_80162ED0);
            CdControlF(6, 0);
            D_80182A68 = 3;
            break;
        case 3:
            D_80182A78 = 0;
            D_80182A7C = 0;
            D_80182A68 = 4;
            break;
        case 4:
            if (D_80182A70 == 0) {
                D_80182A68 = 5;
                CdSyncCallback(0);
            } else {
                D_80182A68 = 0;
                func_801624B4(D_801E8540);
            }
            break;
        }
        break;
    case 1:
        switch (D_80182A68) {
        case 1:
            CdControlF(0xD, (unsigned char *)&D_80182A94);
            D_80182A68 = 2;
            break;
        case 2:
            arg = 0xC8;
            CdControlF(0xE, (unsigned char *)&arg);
            D_80182A68 = 3;
            break;
        case 3:
            CdControlF(6, 0);
            D_80182A68 = 4;
            break;
        case 4:
            func_80162D50(0);
            D_80182A78 = 0;
            D_80182A68 = 5;
            break;
        case 5:
            D_80182A68 = 6;
            break;
        }
        break;
    case 2:
        break;
    }
}

/* One step of a two-command handshake, on the CdSync result r: in state 0 a
   completed command (2) is followed by CdlNop when status bit 0x10 is set,
   else by command 0x13 and state 1; in state 1 completion returns 1 and an
   error (5) sends CdlNop and goes back to state 0. */
static inline int loader_sync_step(int r, unsigned char *res) {
    switch (D_80182A68) {
    case 0:
        if (r == 2) {
            if (res[0] & 0x10) {
                CdControlF(1, 0);
                return 0;
            }
            CdControlF(0x13, 0);
            D_80182A68 = 1;
            return 0;
        }
        return 0;
    case 1:
        if (r == 2) {
            return 1;
        }
        if (r == 5) {
            CdControlF(1, 0);
            D_80182A68 = 0;
            return 0;
        }
        return 0;
    }
    return 0;
}

/* The loader's vertical-blank callback. While D_80182A6C bit 0 is set it
   runs the handshake above every eighth call and, once it completes,
   clears the bit and restarts the request in D_801E8540. Otherwise it
   records the drive status, and in sequence 0 at step 4 sends CdlPause
   after 180 idle calls; in sequence 1 at step 5 it counts down
   D_80182A70 (then calls func_80162D50(1) and pauses) or, after 180 calls
   without data, drops the callback and restarts the request. */
void func_8016221C(void) {
    int res[2];

    res[0] = 0;
    res[1] = 0;
    if (D_80182A6C & 1) {
        ++D_80182A78;
        if (D_80182A78 & 7) {
            return;
        }
        if (loader_sync_step(CdSync(1, (int)res), (unsigned char *)res)) {
            D_80182A88 = 0;
            D_80182A68 = 0;
            D_80182A6C &= ~1;
            func_801624B4(D_801E8540);
        }
        return;
    }
    CdReady(1, (unsigned char *)res);
    D_80182A80 = res[0];
    D_80182A84 = res[1];
    if (D_80182A88 < 0 && (res[0] & 0x20)) {
        D_80182A88 = 1;
    }
    func_80163958();
    if (D_80182A68 == 0) {
        return;
    }
    switch (D_80182A64) {
    case 0:
        if (D_80182A68 == 4 && D_80182A7C == 0 && ++D_80182A78 > 180) {
            CdControlF(9, 0);
        }
        break;
    case 1:
        if (D_80182A68 == 5) {
            if (D_80182A88 > 0) {
                if (D_80182A70 > 0) {
                    --D_80182A70;
                } else {
                    func_80162D50(1);
                    CdControlF(9, 0);
                    D_80182A88 = 0;
                }
            } else if (++D_80182A78 > 180) {
                CdSyncCallback(0);
                D_80182A68 = 0;
                func_801624B4(D_801E8540);
            }
        }
        break;
    case 2:
        break;
    }
}

/* Starts a read request (an entry pointer, a mode, a value) when the loader
   is idle and the drive is ready: mode 0 takes the entry's length in
   2048-byte sectors and stores the value in D_80182A90; mode 1 takes
   length * 48 / 15 and the entry's 3-bit type, and calls func_80162D50(1).
   It then copies the request to D_801E8540, installs func_80162008 as the
   sync callback and sends CdlSetloc with the entry's position. Returns 1 if started,
   0 if busy. */
int func_801624B4(void *p) {
    Triple *q = p;
    int n;
    int pos;
    int len;

    if (D_80182A68 != 0 || CdSync(1, 0) != 2) {
        return 0;
    }
    n = q->b;
    if (n != 1) {
        if (n == 0) {
            D_80182A90 = q->c;
            len = ((((unsigned int)((FileEnt *)q->a)->len << 2) - 1) >> 11) + 1;
            D_80182A70 = len;
            D_80182A68 = 1;
        }
    } else {
        len = ((FileEnt *)q->a)->len * 48 / 15;
        D_80182A70 = len;
        D_80182A95 = ((FileEnt *)q->a)->type;
        func_80162D50(1);
        D_80182A98 = D_80182A9C;
        D_80182A68 = n;
    }
    D_80182A84 = 0;
    D_80182A80 = D_80182A84;
    D_80182A88 = -1;
    *(Triple *)D_801E8540 = *q;
    D_80182A64 = q->b;
    pos = ((int *)q->a)[1];
    D_80182A74 = CdPosToInt((unsigned char *)&pos);
    CdSyncCallback((int)func_80162008);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

/* Converts the position word the source points at to a sector count: mode 0
   rounds up to 2048-byte units, mode 1 scales by 48/15; -1 for any other
   mode. */
int func_80162640(PosSource *p) {
    int r = -1;
    switch (p->mode) {
    case 0:
        r = ((((*p->ptr & 0xFFFFFFF) << 2) - 1) >> 11) + 1;
        break;
    case 1:
        r = (int) ((*p->ptr & 0xFFFFFFF) * 48) / 15;
        break;
    }
    return r;
}

/* Completes the pending operation once the loader's state, the hardware
   status and the current stage agree: returns 1 when nothing is pending or
   when it completed, 0 otherwise. */
int func_801626D4(void) {
    if (D_80182A68 == 0) {
        return 1;
    }
    if (CdSync(1, 0) == 2) {
        switch (D_80182A64) {
        case 0:
            if (D_80182A68 == 4 && D_80182A88 >= 0) {
                CdReadyCallback(0);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_80182A68 = 0;
                D_80182A88 = 0;
                return 1;
            }
            break;
        case 1:
            if (D_80182A68 == 5 && D_80182A88 >= 0) {
                func_80162D50(1);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_80182A68 = 0;
                D_80182A88 = 0;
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
int func_801627B8(void) {
    if (D_80182A68 == 0) {
        return 0;
    }
    switch (D_80182A64) {
    case 0:
        if (D_80182A68 == 5) {
            D_80182A88 = 0;
            D_80182A68 = 0;
            return 1;
        }
        break;
    case 1:
        if (D_80182A68 == 6) {
            D_80182A88 = 0;
            D_80182A68 = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 2;
}

/* Starts a request in mode 1 when the loader is at stage 5: copies it to
   D_801E8540, moves to stage 4 and issues command 13 with bits 28-30 of the
   word the request points to as its parameter. Returns 0 when the hardware status is not 2 or the stage is
   not 5, 1 otherwise. */
int func_80162824(Request *r) {
    if (D_80182A68 != 0) {
        if (CdSync(1, 0) != 2) {
            return 0;
        }
        if (D_80182A64 == 1) {
            if (D_80182A68 != 5) {
                return 0;
            }
            D_80182A68 = 4;
            *(Request *)D_801E8540 = *r;
            D_80182A95 = (*r->p >> 28) & 7;
            CdControlF(13, (unsigned char *)&D_80182A94);
        }
    }
    return 1;
}

void func_801628DC(short value) {
    D_80182A40 = value;
    if (D_80182A64 == 1 && D_80182A68 == 5) {
        func_80162928(D_80182A98);
    }
}

/* Clamps lvl to 0..0x1000, stores it in D_80182A98 and passes it to CdMix
   scaled to 0..255, as func_80162D50 does. */
static inline void set_cd_level(short lvl) {
    unsigned char d[4];
    short v;

    if (lvl < 0) {
        lvl = 0;
    } else if (lvl > 0x1000) {
        lvl = 0x1000;
    }
    D_80182A98 = lvl;
    if ((short)D_80182A40 == 1) {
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

/* The level setter: set_cd_level as a function; the level-step function
   below has the same body inlined three times. */
void func_80162928(short lvl) {
    set_cd_level(lvl);
}

/* Moves the level D_80182A98 towards a by at most b: returns 1 once it is
   within b and set to a, 0 after a partial step. */
int func_80162A38(short a, short b) {
    short d = D_80182A98 - a;

    if (abs(d) <= b) {
        set_cd_level(a);
        return 1;
    }
    if (d > 0) {
        set_cd_level(D_80182A98 - b);
    } else {
        set_cd_level(D_80182A98 + b);
    }
    return 0;
}

/* With a non-zero argument, passes four zero bytes on; otherwise clamps the
   stored level D_80182A98 to 0..0x1000 and passes it on as bytes scaled to
   0..255 (all four equal when D_80182A40 is 1, otherwise in the first and
   third place only). */
void func_80162D50(int a) {
    unsigned char c[4];
    unsigned char d[4];
    if (a != 0) {
        c[0] = 0;
        c[1] = 0;
        c[2] = 0;
        c[3] = 0;
        func_801614D8(0);
        CdMix(c);
    } else {
        short lvl = D_80182A98;
        short v;
        if (lvl < 0) {
            lvl = 0;
        } else if (lvl > 0x1000) {
            lvl = 0x1000;
        }
        D_80182A98 = lvl;
        if ((short) D_80182A40 == 1) {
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
        func_801614D8(1);
    }
}

/* Clamps a level to 0x1000; a negative one is taken as the maximum too. */
void func_80162E98(short level) {
    if (level > 0x1000) {
        level = 0x1000;
    }
    if (level < 0) {
        level = 0x1000;
    }
    D_80182A9C = level;
}

/* Counts a call in D_80182A7C. For argument 1 it reads three bytes, checks
   the number they give against the previous one (D_80182A8C) or the expected
   D_80182A74, then reads 0x200 bytes to D_80182A90 and counts D_80182A70
   down; any other argument, or a mismatch, sets the count to -1. Either way a
   finished or failed run ends with the calls to CdReadyCallback and
   CdControlF. */
void func_80162ED0(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    D_80182A7C++;
    if (mode == 1) {
        CdGetSector((int) buf, 3);
        r = CdPosToInt((unsigned char *) buf);
        if (D_80182A8C == 0) {
            s = D_80182A74 != r;
        } else if (r != D_80182A8C + 1) {
            s = 2;
        }
        D_80182A8C = r;
        CdGetSector(D_80182A90, 0x200);
        D_80182A70 = D_80182A70 - 1;
        D_80182A90 += 0x800;
        if (D_80182A70 == 0) {
            CdReadyCallback(0);
            CdControlF(9, 0);
        }
    } else {
        s = 3;
    }
    if (s) {
        D_80182A70 = -1;
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}
