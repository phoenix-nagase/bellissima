#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void func_80067DA8(int *p) {
    D_800B7F58 = p;
    D_800B8654 = p + 3;
}

int func_80067DBC(int base, int a1, int a2, int a3)
{
    int buf[8];
    char tmp[24];
    char rbuf[16];
    char *cp;
    int *p;
    int *q;
    int idx;
    int i;
    int off;
    char *s3p;
    int s3r;
    int v;
    int n;
    int ret;
    int *arr;
    int cnt;
    int *pp;
    int k;
    int tA, tB, z;

    cp = (char *)(base + 0x18);
    p = buf;
    q = p;
    D_800B7F58 = (int *)base;
    D_800B8654 = (int *)(base + 0xC);
    buf[0] = a1;
    buf[1] = a2;
    buf[2] = a3;

top1:
    ret = (int)CdSearchFile(tmp, (unsigned char *)*p);
    switch (ret) {
    case -1:
        puts(D_80018E54);
        goto cont1; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 0:
        printf(D_80018E60, *p);
        SystemError(0x43, 2);
        ChangeTh(0);
        exit(0);
    }
    *(struct S4 *)((char *)p + 0x10) = *(struct S4 *)tmp;
    p++;
cont1:
    if ((int)p < (int)q + 12)
        goto top1;

    idx = 1;
    s3p = (char *)(buf + 4);
    i = 0;
    do {
        off = i;
        while (CdControlB(2, (unsigned char *)(s3p + off), 0) == 0)
            puts(D_80018E74);
        while (CdRead(idx, (int)cp, 0x80) == 0)
            puts(D_80018E84);
        if (CdReadSync(0, 0) != 0) {
            puts(D_80018E94);
            continue;
        }
        v = *(int *)(cp + 4);
        n = (((unsigned)v << 3) >> 11) + 1;
        if (idx < n) {
            idx = n;
        } else {
            tA = (int)D_800B7F58;
            tB = (int)D_800B8654;
            *(int *)(i + tA) = v;
            *(int *)(i + tB) = (int)(cp + 8);
            i += 4;
            cp += (*(int *)(cp + 4) << 3) + 8;
        }
    } while (i < 8);

    tA = (int)D_800B7F58;
    tB = (int)D_800B8654;
    *(int *)(tA + 8) = 0;
    z = *(int *)(cp + 8);
    idx = 0;
    *(int *)(tB + 8) = z;

    do {
        cnt = *(int *)(idx + (int)D_800B7F58);
        if (idx != 0)
            s3r = CdPosToInt((unsigned char *)(buf + 6));
        else
            s3r = CdPosToInt((unsigned char *)(buf + 4));
        i = 0;
        arr = *(int **)(idx + (int)D_800B8654);
        if (cnt > 0) {
            pp = arr + 1;
            do {
                k = *pp;
                CdIntToPos(k + s3r, (unsigned char *)rbuf);
                *pp = *(int *)rbuf;
                i++;
                pp += 2;
            } while (i < cnt);
        }
        idx += 4;
    } while (idx < 8);

    return (int)cp;
}

/* The address of entry idx of table type (0 to 3, 8 bytes an entry), or null
   when either is out of range. */
int *func_8006804C(unsigned int type, unsigned int idx) {
    unsigned int off;

    if (type < 4) {
        off = idx * 8;
        if (idx < D_800B7F58[type]) {
            return (int *)(D_800B8654[type] + off);
        }
    }
    return 0;
}

/* Resets the loader's state and installs func_8006851C as its callback. The
   second store re-reads the variable the first just cleared, because both are
   volatile. */
void func_8006809C(void) {
    D_800B7A38 = 0;
    D_800B7A34 = 0;
    D_800B7A30 = 0;
    D_800B7A50 = 0;
    D_800B7A4C = D_800B7A50;
    D_800B7A54 = 0;
    func_80068B4C(D_800B71AC);
    func_80068B98(0);
    func_80068D90(0x1000);
    D_800B7A60 = 1;
    VSyncCallback((int) func_8006851C);
}

/* State machine step for the request in a: state 0 waits for a == 2, state 1 for 2 (stay) or 5 (release). */
int func_8006810C(int a, unsigned char *p) {
    switch (D_800B7A34) {
    case 0:
        if (a == 2) {
            if (*p & 0x10) {
                CdControlF(1, 0);
            } else {
                CdControlF(0x13, 0);
                D_800B7A34 = 1;
            }
        }
        return 0;
    case 1:
        if (a == 2) {
            return 1;
        }
        if (a == 5) {
            CdControlF(1, 0);
            D_800B7A34 = 0;
        }
        return 0;
    }
    return 0;
}

/* Counts a call in D_800B7A48. For argument 1 it reads three bytes, checks
   the number they give against the previous one (D_800B7A58) or the expected
   D_800B7A40, then reads 0x200 bytes to D_800B7A5C and counts D_800B7A3C
   down; any other argument, or a mismatch, sets the count to -1. Either way a
   finished or failed run ends with the calls to CdReadyCallback and
   CdControlF. */
void func_800681B8(unsigned char mode) {
    int s = 0;
    int r;
    char buf[16];
    D_800B7A48++;
    if (mode == 1) {
        CdGetSector((int) buf, 3);
        r = CdPosToInt((unsigned char *)((int) buf));
        if (D_800B7A58 == 0) {
            s = D_800B7A40 != r;
        } else if (r != D_800B7A58 + 1) {
            s = 2;
        }
        D_800B7A58 = r;
        CdGetSector(D_800B7A5C, 0x200);
        D_800B7A3C = D_800B7A3C - 1;
        D_800B7A5C += 0x800;
        if (D_800B7A3C == 0) {
            CdReadyCallback(0);
            CdControlF(9, 0);
        }
    } else {
        s = 3;
    }
    if (s) {
        D_800B7A3C = -1;
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}

void func_800682C4(void) {
    unsigned char buf[8];
    switch (D_800B7A34) {
    case 1:
        buf[0] = 0xA0;
        CdControlF(0xE, (unsigned char *)buf);
        D_800B7A34 = 2;
        break;
    case 2:
        D_800B7A58 = 0;
        CdReadyCallback((int)func_800681B8);
        CdControlF(6, 0);
        D_800B7A34 = 3;
        break;
    case 3:
        D_800B7A44 = 0;
        D_800B7A48 = 0;
        D_800B7A34 = 4;
        break;
    case 4:
        if (D_800B7A3C == 0) {
            D_800B7A34 = 5;
            CdSyncCallback(0);
        } else {
            D_800B7A34 = 0;
            func_80068724(D_800B8C88);
        }
        break;
    }
}

/* Steps the playback start sequence in D_800B7A34: one CD-ROM command per
   call for steps 1 to 3, then the read start, then done. */
void func_800683C0(void) {
    unsigned char arg;
    switch (D_800B7A34) {
    case 1:
        CdControlF(0xD, (unsigned char *)&D_800B7A60);
        D_800B7A34 = 2;
        break;
    case 2:
        arg = 0xC8;
        CdControlF(0xE, (unsigned char *)&arg);
        D_800B7A34 = 3;
        break;
    case 3:
        CdControlF(6, 0);
        D_800B7A34 = 4;
        break;
    case 4:
        func_80068D30(0);
        D_800B7A44 = 0;
        D_800B7A34 = 5;
        break;
    case 5:
        D_800B7A34 = 6;
        break;
    }
}

/* Event handler: 5 stops playback once; 2 dispatches on the mode in D_800B7A30. */
void func_8006846C(unsigned char c) {
    if (c == 5 && !(D_800B7A38 & 1)) {
        D_800B7A34 = 0;
        D_800B7A38 = D_800B7A38 | 1;
        D_800B7A44 = 0;
        CdSyncCallback(0);
        CdControlF(1, 0);
    } else if (c == 2) {
        switch (D_800B7A30) {
        case 0:
            func_800682C4();
            break;
        case 1:
            func_800683C0();
            break;
        case 2:
            break;
        }
    }
}

void func_8006851C(void) {
    int s[2];

    s[0] = 0;
    s[1] = 0;
    if (D_800B7A38 & 1) {
        D_800B7A44 = D_800B7A44 + 1;
        *(volatile int *)&D_800B7A44; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        if ((D_800B7A44 & 7) == 0) {
            if (func_8006810C(CdSync(1, (int)s), (unsigned char *)s)) {
                D_800B7A54 = 0;
                D_800B7A34 = 0;
                D_800B7A38 = D_800B7A38 & ~1;
                func_80068724(D_800B8C88);
            }
        }
        return;
    }
    CdReady(1, (unsigned char *)s);
    D_800B7A4C = s[0];
    D_800B7A50 = s[1];
    if (D_800B7A54 < 0 && (s[0] & 0x20))
        D_800B7A54 = 1;
    func_80069750();
    if (!D_800B7A34)
        return;
    switch (D_800B7A30) {
    case 0:
        if (D_800B7A34 == 4 && D_800B7A48 == 0) {
            D_800B7A44 = D_800B7A44 + 1;
            if (D_800B7A44 >= 0xB5)
                CdControlF(9, 0);
        }
        break;
    case 1:
        if (D_800B7A34 == 5) {
            if (D_800B7A54 > 0) {
                if (D_800B7A3C > 0) {
                    D_800B7A3C = D_800B7A3C - 1;
                    *(volatile int *)&D_800B7A3C; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
                } else {
                    func_80068D30(1);
                    CdControlF(9, 0);
                    D_800B7A54 = 0;
                }
            } else {
                D_800B7A44 = D_800B7A44 + 1;
                if (D_800B7A44 >= 0xB5) {
                    CdSyncCallback(0);
                    D_800B7A34 = 0;
                    func_80068724(D_800B8C88);
                }
            }
        }
        break;
    case 2:
        break;
    }
}

/* Starts the CD read request p (file entry, mode, destination) when the
   reader is idle: records the length in sectors (mode 0) or as a byte count
   scaled by 48/15 with the entry type (mode 1), copies the request to
   D_800B8C88, installs func_8006846C as the sync callback and sends CdlSetloc
   with the entry's position. Returns 1 if started, 0 if busy. Same as the
   boot module's func_801CE304 without the 50/60 scaling. */
int func_80068724(void *p)
{
    Triple *q = p;
    int n;
    int pos;
    unsigned int len;

    if (D_800B7A34 != 0 || CdSync(1, 0) != 2) {
        return 0;
    }
    n = q->b;
    if (n != 1) {
        if (n == 0) {
            D_800B7A5C = q->c;
            len = ((((unsigned int)((FileEnt *)q->a)->len << 2) - 1) >> 11) + 1;
            D_800B7A3C = len;
            D_800B7A34 = 1;
        }
    } else {
        len = ((FileEnt *)q->a)->len * 48 / 15;
        D_800B7A3C = len;
        D_800B7A61 = ((FileEnt *)q->a)->type;
        func_80068D30(1);
        D_800B7A64 = D_800B7A68;
        D_800B7A34 = n;
    }
    D_800B7A50 = 0;
    D_800B7A4C = D_800B7A50;
    D_800B7A54 = -1;
    *(Triple *)D_800B8C88 = *q;
    D_800B7A30 = q->b;
    pos = ((int *)q->a)[1];
    D_800B7A40 = CdPosToInt((unsigned char *)&pos);
    CdSyncCallback((int)func_8006846C);
    CdControlF(2, (unsigned char *)&pos);
    return 1;
}

int func_800688B0(int *p) {
    int r = -1;

    switch (p[1]) {
    case 0:
        r = ((unsigned int)((*(int *)p[0] & 0xFFFFFFF) * 4) - 1) / 2048 + 1;
        break;
    case 1:
        r = (*(int *)p[0] & 0xFFFFFFF) * 48 / 15;
        break;
    }
    return r;
}

/* Completes the pending operation once the loader's state, the hardware
   status and the current stage agree: returns 1 when nothing is pending or
   when it completed, 0 otherwise. */
int func_80068944(void) {
    if (D_800B7A34 == 0) {
        return 1;
    }
    if (CdSync(1, 0) == 2) {
        switch (D_800B7A30) {
        case 0:
            if (D_800B7A34 == 4 && D_800B7A54 >= 0) {
                CdReadyCallback(0);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_800B7A34 = 0;
                D_800B7A54 = 0;
                return 1;
            }
            break;
        case 1:
            if (D_800B7A34 == 5 && D_800B7A54 >= 0) {
                func_80068D30(1);
                CdSyncCallback(0);
                CdControlF(9, 0);
                D_800B7A34 = 0;
                D_800B7A54 = 0;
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
int func_80068A28(void) {
    if (D_800B7A34 == 0) {
        return 0;
    }
    switch (D_800B7A30) {
    case 0:
        if (D_800B7A34 == 5) {
            D_800B7A54 = 0;
            D_800B7A34 = 0;
            return 1;
        }
        break;
    case 1:
        if (D_800B7A34 == 6) {
            D_800B7A54 = 0;
            D_800B7A34 = 0;
            return 1;
        }
        break;
    case 2:
        break;
    }
    return 2;
}

/* Starts a request in mode 1 when the loader is at stage 5: copies it to
   D_800B8C88, moves to stage 4 and issues command 13 with bits 28-30 of the
   word the request points to as its parameter. Returns 0 when the hardware status is not 2 or the stage is
   not 5, 1 otherwise. */
int func_80068A94(Request *r) {
    if (D_800B7A34 != 0) {
        if (CdSync(1, 0) != 2) {
            return 0;
        }
        if (D_800B7A30 == 1) {
            if (D_800B7A34 != 5) {
                return 0;
            }
            D_800B7A34 = 4;
            *(Request *)D_800B8C88 = *r;
            D_800B7A61 = (*r->p >> 28) & 7;
            CdControlF(13, (unsigned char *)&D_800B7A60);
        }
    }
    return 1;
}

void func_80068B4C(short value) {
    D_800B71AC = value;
    if (D_800B7A30 == 1 && D_800B7A34 == 5) {
        func_80068B98(D_800B7A64);
    }
}

/* Clamps the level to 0..0x1000, stores it in D_800B7A64 and passes it to
   CdMix scaled to 0..255 (both channels, or left and right only when
   D_800B71AC is not 1). The boot module's func_801CE7CC is the same. */
void func_80068B98(short track)
{
    unsigned char d[4];
    short v;

    if (track < 0) {
        track = 0;
    } else if (track > 0x1000) {
        track = 0x1000;
    }
    D_800B7A64 = track;
    if ((short)D_800B71AC == 1) {
        short n = track * 255 / 0x2000;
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
        short n = track * 255 / 0x1000;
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

/* Moves the value in D_800B7A64 towards a by at most b; returns 1 once it
   is reached. */
int func_80068CA8(short a, short b) {
    short d = D_800B7A64 - a;
    if (abs(d) <= b) {
        func_80068B98(a);
        return 1;
    }
    if (d > 0) {
        func_80068B98(D_800B7A64 - b);
    } else {
        func_80068B98(D_800B7A64 + b);
    }
    return 0;
}

void func_80068D30(int a) {
    char v[4];
    if (a != 0) {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
        func_800626F8(0);
        CdMix(v);
    } else {
        func_80068B98(D_800B7A64);
        func_800626F8(1);
    }
}

/* Clamps a level to 0x1000; a negative one is taken as the maximum too. */
void func_80068D90(short level) {
    if (level > 0x1000) {
        level = 0x1000;
    }
    if (level < 0) {
        level = 0x1000;
    }
    D_800B7A68 = level;
}
