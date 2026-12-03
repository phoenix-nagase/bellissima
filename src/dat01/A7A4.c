#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* As in src/10818.c. */
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))

/* As in src/10818.c. */
#define intrEnv (*(IntrEnv *)D_80181174)

/* libcd's timeout alarm, inlined where it is used: armed for 960 VSyncs,
   it reports the stalled command and resets the drive when it expires. */
static __inline__ void cd_set_alarm(char *name)
{
    D_801E9220.time = VSync(-1) + 960;
    D_801E9220.count = 0;
    D_801E9220.name = name;
}

static __inline__ int cd_get_alarm(void)
{
    if (VSync(-1) > D_801E9220.time || D_801E9220.count++ > 0x3C0000) {
        puts(D_80160830);
        printf(D_80160840, D_801E9220.name, D_80180D6C[D_80180D69],
               D_80180DEC[D_80181024[0]], D_80180DEC[D_80181024[1]]);
        CD_flush();
        return -1;
    }
    return 0;
}

static __inline__ void cd_memcpy(unsigned char *d, unsigned char *s, int n)
{
    if (d == 0)
        return;
    while (n--)
        *d++ = *s++;
}

/* Waits for the CD-ROM's command-complete status, running the ready and
   sync callbacks for interrupts that arrive meanwhile; copies the result
   bytes out. With mode set it does not wait. */
int CD_sync(int mode, unsigned char *result)
{
    unsigned char old;
    int st;
    int ret;

    cd_set_alarm(D_801608B8);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *D_8018100C & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_80180D4C)
                    ((void (*)(int, char *))D_80180D4C)(D_80181024[1], D_801E9210);
                if ((ret & 2) && D_80180D48)
                    ((void (*)(int, char *))D_80180D48)(D_80181024[0], D_801E9208);
            }
            *D_8018100C = old;
        }
        st = D_80181024[0];
        if (st == 2 || st == 5) {
            D_80181024[0] = 2;
            cd_memcpy(result, (unsigned char *)D_801E9208, 8);
            return st;
        }
        if (mode)
            return 0;
    }
}

/* Waits for a data-ready or command-complete status from the CD-ROM,
   running the callbacks as CD_sync does; copies the result bytes out. With
   mode set it does not wait. */
int CD_ready(int mode, unsigned char *result)
{
    unsigned char old;
    int st;
    int ret;

    cd_set_alarm(D_801608C0);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *D_8018100C & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_80180D4C)
                    ((void (*)(int, char *))D_80180D4C)(D_80181024[1], D_801E9210);
                if ((ret & 2) && D_80180D48)
                    ((void (*)(int, char *))D_80180D48)(D_80181024[0], D_801E9208);
            }
            *D_8018100C = old;
        }
        st = D_80181024[2];
        if (st) {
            D_80181024[2] = 0;
            cd_memcpy(result, (unsigned char *)D_801E9218, 8);
            return st;
        }
        st = D_80181024[1];
        if (st) {
            D_80181024[1] = 0;
            cd_memcpy(result, (unsigned char *)D_801E9210, 8);
            return st;
        }
        if (mode)
            return 0;
    }
}

/* Issues CD-ROM command com with its parameter bytes and, unless mode is
   set, waits for it to complete and copies the result out; returns -1 on
   an error status. */
int CD_cw(unsigned char com, unsigned char *param, unsigned char *result, int mode)
{
    int i;

    if (D_80180D54 > 1)
        printf(D_801608CC, D_80180D6C[com]);
    if (D_80180F8C[com] && param == 0) {
        if (D_80180D54 > 0)
            printf(D_801608D4, D_80180D6C[com]);
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2)
        for (i = 0; i < 4; i++)
            (&D_80180D64)[i] = param[i];
    if (com == 14)
        D_80180D68 = param[0];
    D_80181024[0] = 0;
    if (D_80180E8C[com])
        D_80181024[1] = 0;
    *D_8018100C = 0;
    for (i = 0; i < D_80180E8C[com + 64]; i++)
        *D_80181014 = param[i];
    D_80180D69 = com;
    *D_80181010 = com;
    if (mode)
        return 0;
    cd_set_alarm(D_801608E4);
    while (D_80181024[0] == 0) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            unsigned char old = *D_8018100C & 3;
            int ret;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_80180D4C)
                    ((void (*)(int, char *))D_80180D4C)(D_80181024[1], D_801E9210);
                if ((ret & 2) && D_80180D48)
                    ((void (*)(int, char *))D_80180D48)(D_80181024[0], D_801E9208);
            }
            *D_8018100C = old;
        }
    }
    cd_memcpy(result, (unsigned char *)D_801E9208, 8);
    return -(D_80181024[0] == 5);
}

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *D_8018100C = 2;
    *D_80181014 = a[0];
    *D_80181018 = a[1];
    *D_8018100C = 3;
    *D_80181010 = a[2];
    *D_80181014 = a[3];
    *D_80181018 = 0x20;
    return 0;
}

/* Resets the CD-ROM controller: acknowledges pending interrupts and clears the stored status bytes and the request registers. */
void CD_flush(void)
{
    *D_8018100C = 1;
    while ((*D_80181018 & 7) != 0) {
        *D_8018100C = 1;
        *D_80181018 = 7;
        *D_80181014 = 7;
    }
    D_80181026 = 0;
    D_80181025 = D_80181026;
    D_80181024[0] = 2;
    *D_8018100C = 0;
    *D_80181018 = 0;
    *D_8018101C = 0x1325;
}

int CD_initvol(void)
{
    volatile unsigned char t[4];

    if (D_80181020[0xDC] == 0) {
        if (D_80181020[0xDD] == 0) {
            D_80181020[0xC0] = 0x3FFF;
            D_80181020[0xC1] = 0x3FFF;
        }
    }
    D_80181020[0xD8] = 0x3FFF;
    D_80181020[0xD9] = 0x3FFF;
    D_80181020[0xD5] = 0xC001;

    t[2] = 0x80;
    t[0] = 0x80;
    t[3] = 0;
    t[1] = 0;

    *D_8018100C = 2;
    *D_80181014 = t[0];
    *D_80181018 = t[1];
    *D_8018100C = 3;
    *D_80181010 = t[2];
    *D_80181014 = t[3];
    *D_80181018 = 0x20;

    return 0;
}

void CD_initintr(void) {
    D_80180D4C = 0;
    D_80180D48 = 0;
    D_80180D5C = 0;
    D_80180D58.word = 0;
    ResetCallback();
    InterruptCallback(2, (int) &callback);
}

/* Initialises libcd: clears its state, installs the CD-ROM interrupt
   callback, resets the controller (CD_flush's steps, inline) and sends the
   reset and init commands; -1 on failure. */
int CD_init(void)
{
    puts(D_80160920);
    printf(D_8016092C, D_80181028);
    D_80180D69 = 0;
    D_80180D68 = 0;
    D_80180D4C = 0;
    D_80180D48 = 0;
    D_80180D5C = 0;
    D_80180D58.word = 0;
    ResetCallback();
    InterruptCallback(2, (int)callback);
    *D_8018100C = 1;
    while ((*D_80181018 & 7) != 0) {
        *D_8018100C = 1;
        *D_80181018 = 7;
        *D_80181014 = 7;
    }
    D_80181024[2] = 0;
    D_80181024[1] = D_80181024[2];
    D_80181024[0] = 2;
    *D_8018100C = 0;
    *D_80181018 = 0;
    *D_8018101C = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (D_80180D58.word & 0x10)
        CD_cw(1, 0, 0, 0);
    if (CD_cw(10, 0, 0, 0))
        return -1;
    if (CD_cw(12, 0, 0, 0))
        return -1;
    return -(CD_sync(0, 0) != 2);
}

/* Waits for the CD-ROM DMA channel to go idle: 0 once it is, 1 if mode
   is set and it is still busy, -1 on timeout. */
int CD_datasync(int mode)
{
    cd_set_alarm(D_80160938);
    while (!cd_get_alarm()) {
        if (!(*D_80181050 & 0x1000000))
            return 0;
        if (mode)
            return 1;
    }
    return -1;
}

int CD_getsector(int a0, int a1)
{
    *D_8018100C = 0;
    *D_80181018 = 0x80;
    *D_80181040 = 0x20943;
    *D_8018101C = 0x1323;
    *D_80181044 |= 0x8000;
    *D_80181048 = a0;
    *D_8018104C = a1 | 0x10000;
    while ((*D_8018100C & 0x40) == 0)
        ;
    *D_80181050 = 0x11000000;
    while (*D_80181050 & 0x1000000)
        ;
    *D_8018101C = 0x1325;
    return 0;
}

void CD_set_test_parmnum(int value) {
    D_80180FF0 = value;
}

void callback(void)
{
    volatile unsigned char *p;
    volatile unsigned char *q;
    unsigned char mask;
    int result;

    p = &D_80181025;
    q = p - 1;
    mask = *D_8018100C & 3;

    for (;;) {
        result = getintr();
        if (result == 0)
            break;
        if (result & 4) {
            if (D_80180D4C) {
                ((void(*)(unsigned char, int))D_80180D4C)(*p, (int)&D_801E9210);
            }
        }
        if (result & 2) {
            if (D_80180D48) {
                ((void(*)(unsigned char, int))D_80180D48)(*q, (int)&D_801E9208);
            }
        }
    }

    *D_8018100C = mask;
}

void *CdSearchFile(void *fpp, unsigned char *name)
{
    unsigned char dir[32];
    unsigned char *p;
    unsigned char *q;
    unsigned char *np;
    unsigned char *base;
    CdlFILE *dp;
    int i;
    int lv;
    int off;

    if (D_80181058 != D_80180D60) {
        if (CD_newmedia() == 0)
            return 0;
        D_80181058 = D_80180D60;
    }

    lv = 1;
    if (name[0] != '\\')
        return 0;

    dir[0] = 0;
    p = name;

    for (i = 0; i < 8; i++) {
        q = dir;
        while (*p != '\\' && *p != 0)
            *q++ = *p++;
        if (*p == 0)
            break;
        p++;
        *q = 0;
        lv = CD_searchdir(lv, (int)dir);
        if (lv == -1) {
            dir[0] = 0;
            break;
        }
    }

    if (i >= 8) {
        if (D_80180D54 > 0)
            printf(D_80160944, name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (D_80180D54 > 0)
            printf(D_80160960, name);
        return 0;
    }

    *q = 0;
    if (CD_cachefile() == 0) {
        if (D_80180D54 > 0)
            printf(D_80160978);
        return 0;
    }

    if (D_80180D54 >= 2)
        printf(D_80160994, dir);

    i = 0;
    base = D_801E9238;
    dp = (CdlFILE *)(base - 8);
    np = base;
    off = 0;

    for (; i < 0x40; i++, off += 0x18) {
        if (D_801E9238[off] == 0)
            break;
        if (_cmp((int)np, (int)dir) != 0) {
            if (D_80180D54 >= 2)
                printf(D_801609B4, dir);
            *(CdlFILE *)fpp = *dp;
            return dp;
        }
        dp++;
        np += 0x18;
    }

    if (D_80180D54 > 0)
        printf(D_801609C0, dir);
    return 0;
}

/* Forwards its arguments and adds a third. */
int _cmp(int a, int b) {
    return strncmp((unsigned char *)a, (unsigned char *)b, 0xC) == 0;
}

int CD_newmedia(void)
{
    int ret;
    int i;
    int off;
    int tmp;
    int c;
    int step;
    unsigned char *p;
    unsigned char *name;
    B4 lba;

    ret = cd_read(1, 0x10, (int)D_801EAE30);
    if (ret != 1) {
        if (D_80180D54 > 0)
            printf(D_801609D0);
        return 0;
    }

    if (strncmp(D_801EAE30 + 1, D_801609FC, 5) != 0) {
        if (D_80180D54 > 0)
            printf(D_80160A04);
        return 0;
    }

    lba = *(B4 *)D_801EAEBC;
    if (cd_read(1, *(int *)&lba, (int)D_801EAE30) != ret) {
        if (D_80180D54 > 0)
            printf(D_80160A34, *(int *)&lba);
        return 0;
    }

    if (D_80180D54 >= 2)
        printf(D_80160A58);

    p = D_801EAE30;
    i = 0;
    if (p < D_801EAE30 + 0x800) {
        while (1) {
            if (*p == 0)
                break;

            off = i * 44;
            *(B4 *)((unsigned char *)D_801E9838 + off) = *(B4 *)(p + 2);

            name = (unsigned char *)D_801E9838 + off + 4;
            tmp = p[6];

            *(int *)((unsigned char *)D_801E9830 + off) = i + 1;
            *(int *)((unsigned char *)D_801E9834 + off) = tmp;

            func_8016C290(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (D_80180D54 >= 2)
                printf(D_80160A78,
                    *(int *)((unsigned char *)D_801E9838 + off),
                    *(int *)((unsigned char *)D_801E9830 + off),
                    *(int *)((unsigned char *)D_801E9834 + off),
                    name);

            i++;
            if (i >= 0x80)
                break;
            if (p >= (unsigned char *)&D_801EB630)
                break;
        }
    }

    if (i < 0x80)
        *(int *)((unsigned char *)D_801E9834 + i * 44) = 0;

    D_80181054 = 0;
    if (D_80180D54 >= 2)
        printf(D_80160A8C, i);
    return 1;
}

/* Searches the 0x80-entry table (0x2C bytes each) for an entry whose first word is id and whose name at +8 compares equal; returns its index plus 1, or -1. */
int CD_searchdir(int id, int name) {
    int i;
    int off;
    char *p;
    for (i = 0, p = D_801E983C, off = 0; i < 0x80; i++, off += 0x2C) {
        int v = *(int *)((char *)D_801E9834 + off);
        if (v == 0) break;
        if (v == id && strcmp(name, (int) p) == 0) return i + 1;
        p += 0x2C;
    }
    return -1;
}

/* Reads directory dir's sector into the file cache unless it is the one
   cached: a CdlFILE per record, "." and ".." for the first two. Returns 1,
   or -1 when the sector cannot be read. The two names are copied from
   their strings as GCC expands strcpy of a literal. */
int CD_cachefile(int dir)
{
    unsigned char *p;
    int i;
    B4 lba;

    if (dir == D_80181054)
        return 1;
    if (cd_read(1, D_801E980C[dir * 11], (int)D_801EAE30) != 1) {
        if (D_80180D54 > 0)
            printf(D_80160AB0);
        return -1;
    }
    if (D_80180D54 > 1)
        printf(D_80160AD0);
    p = D_801EAE30;
    i = 0;
    if (p < D_801EAE30 + 0x800) {
        while (1) {
            if (*p == 0)
                break;
            lba = *(B4 *)(p + 2);
            CdIntToPos(*(int *)&lba, (unsigned char *)&D_801E9230[i].pos);
            *(B4 *)&D_801E9230[i].size = *(B4 *)(p + 10);
            switch (i) {
            case 0:
                __builtin_memcpy(D_801E9230[0].name, &D_80160AEC, 2);
                break;
            case 1:
                __builtin_memcpy(D_801E9230[1].name, &D_80160AF0, 3);
                break;
            default:
                func_8016C290((unsigned char *)D_801E9230[i].name, p + 33, p[32]);
                D_801E9230[i].name[p[32]] = 0;
                break;
            }
            if (D_80180D54 > 1)
                printf(D_80160AF4, D_801E9230[i].pos.minute, D_801E9230[i].pos.second,
                       D_801E9230[i].pos.sector, D_801E9230[i].size, D_801E9230[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= D_801EAE30 + 0x800)
                break;
        }
    }
    D_80181054 = dir;
    if (i < 64)
        D_801E9230[i].name[0] = 0;
    if (D_80180D54 > 1)
        printf(D_80160B10, i);
    return 1;
}

int cd_read(int a, int b, int c)
{
    int local;

    CdIntToPos(b, (unsigned char *)&local);
    CdControl(2, (unsigned char *)&local, 0);
    CdRead(a, c, 0x80);
    return CdReadSync(0, 0) == 0;
}

/* Copies n bytes from src to dst, forward, no overlap handling. */
// name?: libcd's own byte copy (an SDK helper; its PsyQ name is not certain)
void func_8016C290(unsigned char *dst, unsigned char *src, int n) {
    while (n--) {
        *dst++ = *src++;
    }
}

/* Compares two strings; a null pointer sorts first. */
int strcmp(int a0, int a1) {
    unsigned char *a = (unsigned char *)a0;
    unsigned char *b = (unsigned char *)a1;
    if (a == 0 || b == 0) {
        if (a == b) return 0;
        if (a == 0) return -1;
        return 1;
    }
    while (*a == *b++) {
        if (*a++ == 0) return 0;
    }
    return *a - b[-1];
}

/* Compares up to n bytes of two strings (strncmp); a null pointer sorts first. */
int strncmp(unsigned char *a, unsigned char *b, int n) {
    if (a == 0 || b == 0) {
        if (a == b) return 0;
        if (a == 0) return -1;
        return 1;
    }
    n--;
    while (n >= 0) {
        if (*a != *b++) break;
        if (*a++ == 0) return 0;
        n--;
    }
    if (n < 0) return 0;
    return *a - b[-1];
}

/* CdRead's data-ready callback: copies each sector to the buffer, checks
   the sector number when headers are read, restarts the read on an error
   and, when done or timed out, restores the callbacks and reports. */
void cb_read(unsigned char intr, unsigned char *result)
{
    int p[3];

    if (intr == 1) {
        if (D_80181060.remain > 0) {
            if (D_80181060.sectsize == 0x200) {
                CdGetSector(p, 3);
                if (CdPosToInt((unsigned char *)p) != D_80181060.pos) {
                    puts(D_80160B30);
                    D_80181060.remain = -1;
                }
            }
            CdGetSector((void *)D_80181060.buf, D_80181060.sectsize);
            D_80181060.buf += D_80181060.sectsize * 4;
            --D_80181060.remain;
            ++D_80181060.pos;
        }
    } else {
        D_80181060.remain = -1;
    }
    D_80181060.ltime = VSync(-1);
    if (D_80181060.remain < 0)
        cd_read_retry(1);
    if (VSync(-1) > D_80181060.start + 1200)
        D_80181060.remain = -1;
    if (D_80181060.remain == 0 || VSync(-1) > D_80181060.start + 1200) {
        CdSyncCallback(D_80181060.oldsync);
        CdReadyCallback(D_80181060.oldready);
        CdControl(9, 0, 0);
        if (D_8018105C)
            ((void (*)(int, unsigned char *))D_8018105C)(D_80181060.remain == 0 ? 2 : 5, result);
    }
}

/* Starts (or restarts) the read CdRead set up: recovers from a seek error,
   re-seeks to the last position when retrying, sets the drive mode if it
   changed, installs cb_read and issues ReadN. Returns the sectors left, or
   -1. The mode byte is read through its address, as retail's la + lw. */
int cd_read_retry(int mode)
{
    unsigned char param[4];
    unsigned char m;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(D_80160B48);
        CdControlF(1, 0);
        D_80181060.start = VSync(-1);
        D_80181060.remain = -1;
        return D_80181060.remain;
    }
    if (mode) {
        puts(D_80160B60);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            D_80181060.remain = -1;
            return D_80181060.remain;
        }
    }
    CdFlush();
    m = D_80181060.mode;
    param[0] = m;
    if (m != CdMode() || mode) {
        if (CdControl(14, param, 0) == 0) {
            D_80181060.remain = -1;
            return D_80181060.remain;
        }
    }
    D_80181060.pos = CdPosToInt(CdLastPos());
    CdReadyCallback((int)cb_read);
    D_80181060.buf = D_80181060.addr;
    CdControlF(6, 0);
    D_80181060.remain = D_80181060.nsector;
    D_80181060.ltime = VSync(-1);
    return D_80181060.remain;
}

void CdReadBreak(void) {
    D_80181060.remain = 0;
    CdSyncCallback(D_80181060.oldsync);
    CdReadyCallback(D_80181060.oldready);
    CdControl(9, 0, 0);
}

/* Stores the CD mode c and derives the timing word from its speed bits, records a and b, and reads the clocks; returns whether cd_read_retry reports success. */
int CdRead(int a, int b, int c) {
    int m;
    D_80181060.mode = c;
    m = D_80181060.mode & 0x30;
    switch (m) {
    case 0:
        D_80181060.sectsize = 0x200;
        break;
    case 0x20:
        D_80181060.sectsize = 0x249;
        break;
    default:
        D_80181060.sectsize = 0x246;
        break;
    }
    D_80181060.mode |= 0x20;
    D_80181060.addr = b;
    D_80181060.nsector = a;
    D_80181060.oldsync = CdSyncCallback(0);
    D_80181060.oldready = CdReadyCallback(0);
    D_80181060.start = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return cd_read_retry(0) > 0;
}

/* Polls until the CD state settles or times out (always once when a is nonzero); returns the result or -1. */
int CdReadSync(int a, int b) {
    int r;
    do {
        r = -1;
        if (VSync(-1) <= D_80181060.start + 0x4B0) {
            if (D_80181060.remain < 0 || VSync(-1) > D_80181060.ltime + 0x3C) {
                cd_read_retry(1);
                r = D_80181060.nsector;
            } else {
                r = D_80181060.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
}

int CdReadCallback(int value) {
    int previous = D_8018105C;

    D_8018105C = value;
    return previous;
}

int CdRead2(int arg)
{
    char buf; /* at $sp+0x10 */

    buf = arg;
    CdControl(0xE, (unsigned char *)&buf, 0);
    if (arg & 0x100) {
        if (arg & 0x20) {
            D_801EB660 = 0;
        } else {
            D_801EB660 = 1;
        }
        CdDataCallback((int)data_ready_callback);
        CdReadyCallback((int)StCdInterrupt2);
    }
    return CdControl(0x1B, 0, 0);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches StCdInterrupt untouched, in the same register. */
void StCdInterrupt2(int pad) {
    StCdInterrupt(pad);
}

void StClearRing(void)
{
    D_801ECF1C = 0;
    D_801ECF14 = 0;
    D_801ECF10 = 0;
    D_801EB6F0 = 0;
    init_ring_status(0, D_801ECF34);
    StCdIntrFlag = 0;
    D_801EB644 = 0;
    D_801EB640 = 0;
}

void StUnSetRing(void)
{
    EnterCriticalSection();
    CdDataCallback(0);
    CdReadyCallback(0);
    *D_8018109C = 0;
    /* FAKE(expr): volatile keeps the store from being hoisted into the call's delay slot */
    *(volatile char *)D_801810A8 = 0;
    ExitCriticalSection();
}

void data_ready_callback(void)
{
    Obj *p;
    int v;
    int w;
    void (*fn)();

    p = (Obj *)(D_801ECF30 + (D_801ECF14 << 5));
    p->type = 2;
    *(CdlLOC *)D_801EB630 = *(CdlLOC *)((char *)p + 0x1C);
    v = p->val;
    w = D_801ECF10;
    fn = (void (*)())D_801EB664;
    D_801EB634 = v;
    D_801ECF14 = w;
    if (fn != 0)
        fn();
    D_801EB6F0 = 0;
}

int StGetBackloc(unsigned char *a0) {
    int ret;

    if (D_801EB660 == 0) {
        CdIntToPos(CdPosToInt(D_801EB630) + 1, a0);
        ret = D_801EB634;
    } else {
        ret = -1;
    }
    return ret;
}

void StSetStream(int a0, int a1, int a2, int a3, int a4) {
    int s0 = a0;
    int s1 = a3;
    int s2 = a4;
    StSetMask(1);
    s0 = s0 & 1;
    D_801ECF20 = 0;
    D_801EB664 = s1;
    D_801EB648 = s0;
    D_801EB6E8 = 0;
    D_801EB69C = 0;
    D_801EB644 = 0;
    D_801EB640 = 0;
    D_801EB668 = s2;
}

/* Psy-Q StFreeRing: frees the ring sectors of the frame whose data starts at
   base; returns 1 if that slot does not hold a frame start, else 0. */
int StFreeRing(unsigned long *base)
{
    int idx;
    int i;
    short n;
    short *p;
    short *q;

    idx = (base - (unsigned long *)(D_801ECF30 + D_801ECF34 * 32)) / 504;
    p = (short *)(D_801ECF30 + idx * 32);
    n = p[3];
    if (p[0] != 4)
        return 1;
    for (i = 0; i < n; i++) {
        q = (short *)(D_801ECF30 + (i + idx) * 32);
        *q = 0;
    }
    D_801ECF1C = i + idx;
    return 0;
}

void init_ring_status(unsigned int a0, unsigned int a1)
{
    int pad[2]; /* FAKE(pad): frame size */
    unsigned int i = 0;

    if (a1 == 0)
        return;

    do {
        *(int *)(D_801ECF30 + ((i + a0) << 5)) = 0;
        i++;
    } while (i < a1);
}

int StGetNext(unsigned long **a0, unsigned long **a1)
{
    volatile unsigned short *p;
    unsigned long *q;

    p = (volatile unsigned short *)(D_801ECF30 + D_801ECF1C * 32); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    if (*p == 1) {
        D_801ECF1C = 0;
        if (D_801ECF24) {
            *p = 0;
        }
        p = (volatile unsigned short *)(D_801ECF30 + D_801ECF1C * 32); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    }

    if (*p == 2) {
        *p = 4;
        q = (unsigned long *)(D_801ECF30 + D_801ECF34 * 32 + D_801ECF1C * 2016);
        *a0 = q;
        *a1 = (unsigned long *)p;
        return 0;
    }
    return 1;
}

/* Sets the stream's mask flag and its start and end frames, which
   StCdInterrupt checks; StSetStream calls it first with 1 and its own start
   and end frames, as libcd's StSetStream calls StSetMask, and a library
   signature agrees. */
void StSetMask(int a0, int a1, int a2)
{
    D_801ECF28 = a0;
    D_801EB6A0 = a1;
    D_801ECF24 = a2;
}

/* libcd's stream data-ready handler: reads the sector header into the next
   ring slot (by DMA from the drive, or from memory when D_801ECF20 is set),
   checks it against the frame in progress, then starts the transfer of the
   sector's data. D_80181154 records how it ended. */
void StCdInterrupt(int pad)
{
    volatile unsigned short st0; /* FAKE(pad): unused: places the others in the frame */
    volatile unsigned short st;
    volatile unsigned short st1;
    CdlLOC loc;
    unsigned char result[8];
    unsigned char *p;
    unsigned int *src;
    unsigned int *dst;
    unsigned int chcr;
    unsigned int i;

    if (D_801EB6F0 == 1)
        return;

    if (D_801EB648 != 0 && (*D_8018112C & 0x1000000)) {
        StCdIntrFlag = 1;
        if (D_801ECF20 != 0)
            D_801EB6F8++;
        D_80181154 = 1;
        return;
    }

    if (CdReady(1, result) == 5)
        return;

    st = result[0];
    st1 = result[1];
    if (st & 4) {
        D_80181154 = 3;
        return;
    }

    D_801EB638 = (volatile unsigned short *)(D_801ECF30 + (D_801ECF10 << 5)); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    if (D_801EB638[0] != 0) {
        if (D_801ECF20 != 0)
            D_801EB6F8++;
        D_80181154 = 4;
        return;
    }

    *D_8018110C = 0;
    *D_80181118 = 0;
    *D_8018110C = 0;
    *D_80181118 = 0x80;
    *D_8018111C = 0x20943;
    *D_80181120 = 0x1323;

    if (D_801EB660 == 0) {
        p = (unsigned char *)&loc;
        do {
            *p++ = *D_80181114;
        } while (p < (unsigned char *)&loc + 4);
        i = 0;
        do {
            *D_80181114;
        } while (++i < 8);
    }

    chcr = 0x11000000;
    if (D_801ECF20 != 0)
        mem2mem(D_801EB638, D_801ECF20 + (D_801EB6F8 << 11), 8, 0);
    else
        dma_execute(3, D_801EB638, 0, 8, chcr, 0, 0);

    while (*D_8018113C & 0x1000000)
        ;

    *(CdlLOC *)(D_801EB638 + 14) = loc;
    *D_8018111C = 0x20843;
    *D_80181120 = 0x1325;

    if (D_801ECF28 == 1 && D_801EB6A0 != 0) {
        if (D_801EB6A0 != D_801EB638[4]) {
            D_801EB638[0] = 0;
            if (D_801ECF20 != 0)
                D_801EB6F8++;
            return;
        }
        D_801ECF28 = 0;
    }

    if (D_801EB638[0] != 0x160 || ((D_801EB638[1] >> 10) & 0x1F) != D_801EB6E8) {
        if (D_801ECF20 != 0)
            D_801EB6F8 = 0;
        else
            (void)D_801EB638[0]; /* FAKE(expr): discarded read of a volatile; kept from the matched draft */
        D_80181154 = 5;
        D_801EB638[0] = 0;
        return;
    }

    if (D_801EB644 != D_801EB638[2]
        || (D_801EB640 != 0 && D_801EB640 != D_801EB638[4])) {
        D_801EB640 = 0;
        D_801EB644 = 0;
        init_ring_status(D_801ECF14, D_801ECF10 - D_801ECF14);
        D_801ECF10 = D_801ECF14;
        D_801EB638[0] = 0;
        if (D_801ECF20 != 0)
            D_801EB6F8++;
        D_80181154 = 6;
        return;
    }

    if (D_801EB638[2] == 0) {
        D_801EB644 = 0;
        D_801EB640 = D_801EB638[4];
        if (D_801ECF24 != 0 && (unsigned int)D_801EB640 >= (unsigned int)D_801ECF24) {
            D_801EB640 = 0;
            D_801EB644 = 0;
            init_ring_status(D_801ECF14, D_801ECF10 - D_801ECF14);
            D_801ECF10 = D_801ECF14;
            D_801EB638[0] = 0;
            D_801ECF28 = 1;
            if (D_801EB668 != 0)
                ((void (*)(void))D_801EB668)();
            if (D_801ECF20 != 0)
                D_801EB6F8++;
            D_80181154 = 7;
            return;
        }
        if ((unsigned int)(D_801ECF34 - D_801ECF10 - 1) < D_801EB638[3]) {
            if (D_801ECF24 == 0) {
                D_801EB638[0] = 1;
                D_801ECF28 = 1;
                if (D_801EB668 != 0)
                    ((void (*)(void))D_801EB668)();
                if (D_801ECF20 != 0)
                    D_801EB6F8++;
                D_80181154 = 8;
                return;
            }
            if (*(short *)D_801ECF30 != 0) {
                D_801EB638[0] = 0;
                if (D_801ECF20 != 0)
                    D_801EB6F8++;
                D_80181154 = 9;
                return;
            }
            D_801EB638[0] = 1;
            dst = (unsigned int *)D_801ECF30;
            src = (unsigned int *)D_801EB638;
            D_801ECF10 = 0;
            i = 0;
            do {
                *dst = *src;
                src++;
                i++;
                dst++;
            } while (i < 8);
            D_801EB638 = (volatile unsigned short *)D_801ECF30; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
        }
        D_801ECF14 = D_801ECF10;
    }
    D_80181154 = 10;

    D_801EB644++;
    D_801ECF2C = D_801ECF30 + (D_801ECF34 << 5) + D_801ECF10 * 2016;

    if (D_801EB648 != 0) {
        chcr = 0x11000000;
        *D_8018111C = 0x20943;
        *D_80181120 = 0x1323;
    } else {
        *D_8018111C = 0x21020843;
        chcr = 0x11400100;
    }

    if (D_801EB638[3] - 1 == D_801EB638[2]) {
        D_801EB6F0 = 1;
        if (D_801ECF20 != 0) {
            mem2mem(D_801ECF2C, D_801ECF20 + (D_801EB6F8 << 11) + 0x20, 0x1F8, 1);
            D_801EB6F8++;
        } else {
            dma_execute(3, D_801ECF2C, 0, 0x1F8, chcr, 1, 0);
        }
        D_801EB644 = 0;
        D_801EB640 = 0;
        D_801EB6E8 = D_801EB69C;
    } else {
        if (D_801ECF20 != 0) {
            mem2mem(D_801ECF2C, D_801ECF20 + (D_801EB6F8 << 11) + 0x20, 0x1F8, 0);
            D_801EB6F8++;
        } else {
            dma_execute(3, D_801ECF2C, 0, 0x1F8, chcr, 0, 0);
        }
    }

    *D_80181120 = 0x1325;
    D_801EB638[0] = 3;
    D_801ECF10 += 1;
    if (D_801ECF20 != 0 && D_801EB6F0 != 0)
        data_ready_callback();
}

void mem2mem(u32 *dst, u32 *src, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++)
    {
        *dst++ = *src++;
    }
}

/* PROTO: old-style definition, to agree with the unprototyped declaration
   its callers use (6 or 7 arguments, the second a pointer or an int) */
void dma_execute(ch, madr, bs, bc, chcr, flag)
int ch;
unsigned long madr;
int bs;
int bc;
unsigned long chcr;
unsigned char flag;
{
    volatile unsigned long *p;
    volatile unsigned long dummy;
    int i;
    unsigned long en;
    unsigned char b;
    int sh;

    /* FAKE(expr): volatile reads of the channel's control register */
    for (i = 0; *(volatile unsigned long *)(0x1F801088 + (ch << 4)) & 0x01000000; i++) {
        if (i == 0x10000) {
            printf(D_80160B74, *(volatile unsigned long *)(0x1F801088 + (ch << 4)));  /* FAKE(expr): volatile read of the control register */
            break;
        }
    }
    /* FAKE(expr): the DICR byte is read and written without volatile; a
       volatile read stops reorg merging the arms' 1 << ch into one slot insn */
    if (flag == 1) {
        b = ((unsigned char *)D_80181128)[2];
        b |= 1 << ch;
        ((unsigned char *)D_80181128)[2] = b;
        dummy = *D_80181128;
    } else {
        b = ((unsigned char *)D_80181128)[2];
        b &= ~(1 << ch);
        ((unsigned char *)D_80181128)[2] = b;
        dummy = *D_80181128;
    }
    /* FAKE(var): sh holds the shift count and then the control register
       value; both it and en are set in two steps */
    sh = ch << 2;
    sh += 3;
    en = 1;
    en <<= sh;
    p = (volatile unsigned long *)(0x1F801080 + (ch << 4));  /* FAKE(expr): volatile pointer to the channel's registers */
    sh = *D_80181124;
    sh |= en;
    *D_80181124 = sh;
    *p++ = madr;
    *p++ = (bs << 16) | bc;
    while (!(*D_8018110C & 0x40))
        ;
    *p = chcr;
    dummy = *p;
}

/* Waits for vertical blank: a < 0 returns the vertical-blank count, 1
   returns the time since the last call, 0 waits for the next blank and n > 1
   for n blanks after the last; returns the horizontal-blank count since the
   last call. */
int VSync(int a)
{
    int s0;
    int s1;

    s0 = *D_80181164;
    s1 = (*D_80181168 - D_8018116C) & 0xFFFF;

    if (a < 0)
        return D_80182230;

    if (a == 1)
        return s1;


    v_wait(D_80181170 + (a > 0 ? a - 1 : 0), a > 0 ? a - 1 : 0);

    s0 = *D_80181164;
    v_wait(D_80182230 + 1, 1);

    if (s0 & 0x400000) {
        if ((s0 ^ *D_80181164) >= 0) {
            do {
            } while (!((s0 ^ *D_80181164) & 0x80000000));
        }
    }

    D_80181170 = D_80182230;
    D_8018116C = *D_80181168;

    return s1;
}

void v_wait(int a0, int a1) {
    volatile int timeout;

    timeout = a1 << 15;
    while (D_80182230 < a0) {
        timeout = timeout - 1;
        if (timeout == -1) {
            puts(D_80160B8C);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            break;
        }
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", ChangeClearRCnt); /* HASM: hand-written assembly */

void ResetCallback(void) {
    D_801821FC[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) D_801821FC[2])(a, b);
}

/* Its five call sites all set two argument registers, so the arguments are
   forwarded explicitly here. The other entries in this family are left taking
   none: their call sites disagree about arity, which is what a thunk relying on
   register pass-through looks like. */
void DMACallback(int a, int b) {
    ((void (*)(int, int))D_801821FC[1])(a, b);
}

void VSyncCallback(int a) {
    ((void (*)(int, int))D_801821FC[5])(4, a);
}

void VSyncCallbacks(void) {
    D_801821FC[5]();
}

void StopCallback(void) {
    D_801821FC[4]();
}

void RestartCallback(void) {
    D_801821FC[6]();
}

int CheckCallback(void) {
    return D_80181176;
}

unsigned short GetIntrMask(void) {
    return *D_80182204;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *D_80182204;
    *D_80182204 = value;
    return previous;
}

unsigned short *startIntr(void)
{
    volatile unsigned short *p0;
    volatile unsigned short *p1;

    if (D_80181174[0] != 0)
        return 0;

    p0 = D_80182200;
    p1 = D_80182204;
    *p1 = 0;
    *p0 = *p1;
    *D_80182208 = 0x33333333;

    func_8016E290((int *)D_80181174, 0x41A);
    if (setjmp(D_80181174 + 0x1C))
        trapIntr();

    *(unsigned int *)D_801811B0 = (unsigned int)(D_801811B0 + 0xFDC);
    HookEntryInt((unsigned short *)(D_801811B0 - 4));

    *(unsigned short *)(D_801811B0 - 0x3C) = 1;
    ((int *)D_801821FC)[5] = (int)(startIntrVSync());
    ((int *)D_801821FC)[1] = (int)(startIntrDMA());
    _96_remove((void *)D_801821FC);
    ExitCriticalSection();

    return (unsigned short *)(D_801811B0 - 0x3C);
}

/* Interrupt dispatcher: while enabled interrupts are pending, acknowledges
   each and calls its handler; reports an interrupt that stays pending. The
   handlers are indexed through a pointer, not as an array member, so the
   induction pointer starts at &handlers[0] as in retail. */
void trapIntr(void)
{
    int i;
    unsigned short mask;

    if (intrEnv.started == 0) {
        printf(D_80160BD0, *D_80182200);
        ReturnFromException();
    }
    intrEnv.inInterrupt = 1;
    while ((mask = intrEnv.enMask & *D_80182200 & *D_80182204) != 0) {
        for (i = 0; mask && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80182200 = ~(1 << i);
                if ((&intrEnv.handlers[0])[i])
                    (&intrEnv.handlers[0])[i]();
            }
        }
    }
    if (*D_80182200 & *D_80182204) {
        if (D_8018220C++ > 0x800) {
            printf(D_80160BEC, *D_80182200, *D_80182204);
            D_8018220C = 0;
            *D_80182200 = 0;
        }
    } else {
        D_8018220C = 0;
    }
    intrEnv.inInterrupt = 0;
    ReturnFromException();
}

/* Installs func as the handler of interrupt index, enabling or disabling its
   bit in the interrupt mask; returns the previous handler. */
void *setIntr(int index, void *func)
{
    void (**h)(void);
    IntrEnv *env;
    void *prev;
    int mask;

    /* FAKE(asm): hides the handler table's address from cse, so the fields
       stay offsets from its register as in retail */
    __asm__("" : "=r"(h) : "0"(intrEnv.handlers));
    env = (IntrEnv *)((unsigned short *)h - 2);
    prev = h[index];
    if (func != prev && env->started) {
        mask = *D_80182204;
        *D_80182204 = 0;
        if (func) {
            h[index] = func;
            mask |= 1 << index;
            env->enMask |= 1 << index;
        } else {
            h[index] = 0;
            mask &= ~(1 << index);
            intrEnv.enMask &= ~(1 << index);
        }
        if (index == 0) {
            ChangeClearPAD(func == 0);
            ChangeClearRCnt(3, func == 0);
        }
        if (index == 4)
            ChangeClearRCnt(0, func == 0);
        if (index == 5)
            ChangeClearRCnt(1, func == 0);
        if (index == 6)
            ChangeClearRCnt(2, func == 0);
        *D_80182204 = mask;
    }
    return prev;
}

unsigned short *stopIntr(void)
{
    unsigned short *q;
    volatile unsigned short *p;
    volatile unsigned short *r;
    int t;

    q = D_80181174;
    if (q[0] == 0)
        return 0;

    EnterCriticalSection();

    p = D_80182204;
    D_801811A6 = *p;
    t = *D_80182208;
    r = D_80182200;
    D_801811A8 = t;
    *p = 0;
    *r = *p;
    *D_80182208 = *D_80182208 & 0x77777777;

    ResetEntryInt();

    q[0] = 0;
    return q;
}

/* One-shot init of the D_80181174 block; returns it, or 0 when already initialised. */
unsigned short *restartIntr(void) {
    unsigned short *p = D_80181174;
    unsigned short *r;
    if (p[0] == 0) {
        HookEntryInt(p + 0x1C);
        p[0] = 1;
        *D_80182204 = D_801811A6;
        *D_80182208 = D_801811A8;
        ExitCriticalSection();
        r = p;
    } else {
        r = 0;
    }
    return r;
}

/* Clears n words forward from p. Three identical copies of this helper exist
   in the module (also at 0x8016E488 and 0x8016E730), which is what a static
   function compiled into several objects looks like once linked. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_8016E290(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", func_8016E2BC); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", longjmp); /* HASM: hand-written assembly */

/* Sets the timer-1 mode word, clears the D_80182210 table, registers trapIntrVSync for
   slot 0, and returns setIntrVSync. */
void *startIntrVSync(void) {
    *D_80182234 = 0x107;
    D_80182230 = 0;
    func_8016E488(D_80182210, 8);
    InterruptCallback(0, (int) trapIntrVSync);
    return (void *) setIntrVSync;
}

/* Bumps the tick counter and calls every non-null callback in the D_80182210 table. */
void trapIntrVSync(void) {
    int i;
    int *p;
    D_80182230++;
    for (i = 0, p = D_80182210; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

void setIntrVSync(int i, unsigned int v) {
    if (v != D_80182210[i]) {
        D_80182210[i] = v;
    }
}

/* Clears n words forward from p: intr_vb's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_8016E488(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

/* Clears the table at D_8018223C and the DMA word D_80182238 points at, registers
   trapIntrDMA for slot 3, and returns setIntrDMA. */
void *startIntrDMA(void) {
    func_8016E730(D_8018223C, 8);
    *D_80182238 = 0;
    InterruptCallback(3, (int) trapIntrDMA);
    return (void *) setIntrDMA;
}

/* DMA interrupt handler: acknowledges each channel whose interrupt flag is
   set and calls its callback, then reports a DMA bus error with the channel
   addresses. */
void trapIntrDMA(void)
{
    unsigned int mask;
    int i;

    while ((mask = (*D_80182238 >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80182238 &= 0xFFFFFF | (1 << (i + 24));
                if (((void (**)(void))D_8018223C)[i])
                    ((void (**)(void))D_8018223C)[i]();
            }
        }
    }
    if ((*D_80182238 & 0xFF000000) == 0x80000000 || (*D_80182238 & 0x8000)) {
        printf(D_80160C08, *D_80182238);
        for (i = 0; i < 7; i++)
            printf(D_80160C24, i, D_8018225C[i * 4]);
    }
}

/* Installs func as the callback of DMA channel index, enabling or disabling
   the channel's interrupt; returns the previous callback. */
void *setIntrDMA(int index, void *func)
{
    void *prev = (void *)D_8018223C[index];

    if (func != prev) {
        if (func) {
            D_8018223C[index] = (int)func;
            *D_80182238 = (*D_80182238 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_8018223C[index] = 0;
            *D_80182238 = ((*D_80182238 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* Clears n words forward from p: intr_dma's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_8016E730(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

int SetVideoMode(int value) {
    int previous = D_80182260;

    D_80182260 = value;
    return previous;
}

int GetVideoMode(void) {
    return D_80182260;
}

void SpuInit(void) {
    _SpuInit(0);
}

/* Resets the SPU voice state: optionally sets the 24 voice words to 0xC000, restarts SpuStart and clears the transfer state. */
void _SpuInit(int arg) {
    int i;
    unsigned short *p;
    ResetCallback();
    _spu_init(arg);
    if (arg == 0) {
        unsigned short c = 0xC000;
        for (i = 0x17, p = D_801822D6; i >= 0; i--, p--) {
            *p = c;
        }
    }
    SpuStart();
    D_80182280 = 0;
    D_80182284 = 0;
    D_80182290 = 0;
    D_80182294 = 0;
    D_80182296 = 0;
    D_80182298 = 0;
    D_8018229C = 0;
    D_80182288 = D_80182748;
    _spu_FsetRXX(0xD1, D_80182748, 0);
    D_8018273C = 0;
    D_80182740 = 0;
    D_80182744 = 0;
    D_8018227C = 0;
    D_801826FC = 0;
    D_80182278 = 0;
    D_801822A4 = 0;
    D_801822A0 = 0;
    D_801826D8 = 0;
}

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in D_80182274. */
void SpuStart(void) {
    if (D_801826DC == 0) {
        D_801826DC = 1;
        EnterCriticalSection();
        _SpuDataCallback((int)_spu_FiDMA);
        D_80182274 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_80182274);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", OpenEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", EnableEvent); /* HASM: hand-written assembly */

/* Resets the SPU and the library's state; with mode 0 also clears the
   voices, the reverb work area and the volumes. */
int _spu_init(int arg0) {
    unsigned int wait;
    int i;
    unsigned short *q;
    volatile unsigned short *p;

    *D_801826F0 |= 0xB0000;

    D_801826FC = 0;
    D_80182700 = 0;
    D_801826F8 = 0;
    D_801826E0[0xC0] = 0;
    D_801826E0[0xC1] = 0;
    D_801826E0[0xD5] = 0;
    _spu_FwaitFs();

    D_801826E0[0xC0] = 0;
    D_801826E0[0xC1] = 0;
    if ((D_801826E0[0xD7] & 0x7FF) != 0) {
        wait = 0;
        do {
            wait++;
            if (wait >= 0xF01) {
                printf(D_80160C34, D_80160C44);
                break;
            }
        } while ((D_801826E0[0xD7] & 0x7FF) != 0);
    }

    i = 0;
    q = D_801EB688;

    D_80182704 = 2;
    D_80182708 = 3;
    D_8018270C = 8;
    D_80182710 = 7;
    D_801826E0[0xD6] = 4;
    D_801826E0[0xC2] = 0;
    D_801826E0[0xC3] = 0;
    D_801826E0[0xC6] = 0xFFFF;
    D_801826E0[0xC7] = 0xFFFF;
    D_801826E0[0xCC] = 0;
    D_801826E0[0xCD] = 0;

lp:
    *q = 0;
    i++;
    q++;
    if (i < 10) goto lp; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while over the ten clears is 4 bytes shorter (loop-optimised)) */

    if (arg0 == 0) {
        D_801826F8 = 0x200;
        D_801826E0[0xC8] = 0;
        D_801826E0[0xC9] = 0;
        D_801826E0[0xCA] = 0;
        D_801826E0[0xCB] = 0;
        D_801826E0[0xD8] = 0;
        D_801826E0[0xD9] = 0;
        D_801826E0[0xDA] = 0;
        D_801826E0[0xDB] = 0;
        _spu_writeByIO((int)D_80182720, 0x10);

        p = D_801826E0;
        for (i = 0; i < 0x18; i++) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x3FFF;
            p[3] = 0x200;
            p[4] = 0;
            p[5] = 0;
            p += 8;
        }

        D_801826E0[0xC4] = 0xFFFF;
        D_801826E0[0xC5] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        D_801826E0[0xC6] = 0xFFFF;
        D_801826E0[0xC7] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }

    D_80182714 = 1;
    D_801826E0[0xD5] = 0xC000;
    D_80182718 = 0;
    D_8018271C = 0;
    return 0;
}

int _spu_writeByIO(int src, int size)
{
    unsigned short *p;
    unsigned short status;
    unsigned short s3;
    unsigned short ctrl;
    int i;
    int s0;
    unsigned int j;

    status = D_801826E0[0xD7];
    D_801826E0[0xD3] = D_801826F8;
    s3 = status & 0x7FF;
    p = (unsigned short *)src;
    _spu_FwaitFs();

    while (size != 0) {
        if ((unsigned)size < 0x41)
            s0 = size;
        else
            s0 = 0x40;

        for (i = 0; i < s0; i += 2)
            D_801826E0[0xD4] = *p++;

        ctrl = D_801826E0[0xD5];
        ctrl = (ctrl & 0xFFCF) | 0x10;
        D_801826E0[0xD5] = ctrl;
        _spu_FwaitFs();

        j = 0;
        if (D_801826E0[0xD7] & 0x400) {
            do {
                j++;
                if (j >= 0xF01) {
                    printf(D_80160C34, D_80160C54);
                    break;
                }
            } while (D_801826E0[0xD7] & 0x400);
        }

        _spu_FwaitFs();
        size -= s0;
        _spu_FwaitFs();
    }

    ctrl = D_801826E0[0xD5];
    j = 0;
    ctrl = ctrl & 0xFFCF;
    D_801826E0[0xD5] = ctrl;

    if ((D_801826E0[0xD7] & 0x7FF) != s3) {
        do {
            j++;
            if (j >= 0xF01) {
                printf(D_80160C34, D_80160C68);
                break;
            }
        } while ((D_801826E0[0xD7] & 0x7FF) != s3);
    }
}

/* Sound-chip interrupt handler: waits for the status bits to clear, then calls the D_80182718 callback or DeliverEvent. */
void _spu_FiDMA(void) {
    unsigned n;
    volatile unsigned short *r;
    if (D_80182730 == 0) {
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    r = D_801826E0;
    r[0xD5] &= 0xFFCF;
    n = 0;
    if (r[0xD5] & 0x30) {
        do {
            n++;
        } while (n < 0xF01 && (r[0xD5] & 0x30));
    }
    if (D_80182718) {
        ((void (*)(void)) D_80182718)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

/* Programs the SPU registers and DMA 4 for a transfer from a to the SPU, with size c. */
void _spu_r_(int a, int b, int c) {
    D_801826E0[0xD3] = b;
    _spu_FwaitFs();
    _spu_FwaitFs();
    D_801826E0[0xD5] |= 0x30;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_FsetDelayR();
    *D_801826E4 = a;
    *D_801826E8 = (c << 16) | 0x10;
    D_80182730 = 1;
    *D_801826EC = 0x1000200;
}

/* Psy-Q _spu_t: SPU transfer control. Mode 2 sets the transfer address,
   1 and 0 switch the SPU to DMA write or read once the address has latched,
   3 starts DMA channel 4 for (address, size); returns -2 on a timeout. */
int _spu_t(int mode, ...)
{
    char *ap;
    unsigned int i;
    unsigned short f;
    unsigned int v;
    int t;
    int chcr;

    ap = (char *)&mode + 4;
    switch (mode) {
    case 2:
        v = va_arg(ap, unsigned int);
        D_801826E0[0xD3] = D_801826F8 = v >> D_80182708;
        break;
    case 1:
        D_80182730 = 0;
        i = 0;
        while (D_801826E0[0xD3] != D_801826F8) {
            if (++i > 0xF00)
                return -2;
        }
        f = D_801826E0[0xD5];
        f &= ~0x30;
        f |= 0x20;
        D_801826E0[0xD5] = f;
        break;
    case 0:
        D_80182730 = 1;
        i = 0;
        while (D_801826E0[0xD3] != D_801826F8) {
            if (++i > 0xF00)
                return -2;
        }
        f = D_801826E0[0xD5];
        f |= 0x30;
        D_801826E0[0xD5] = f;
        break;
    case 3:
        f = D_80182730 == 1 ? 0x30 : 0x20;
        i = 0;
        while ((D_801826E0[0xD5] & 0x30) != f) {
            if (++i > 0xF00)
                return -2;
        }
        if (D_80182730 == 1)
            _spu_FsetDelayR();
        else
            _spu_FsetDelayW();
        v = va_arg(ap, unsigned int);
        D_80182734 = v;
        v = va_arg(ap, unsigned int);
        t = v >> 6;
        t += (v & 0x3F) != 0;
        D_80182738 = t;
        *D_801826E4 = D_80182734;
        *D_801826E8 = (D_80182738 << 16) | 0x10;
        chcr = 0x1000201;
        if (D_80182730 == 1)
            chcr = 0x1000200;
        *D_801826EC = chcr;
        break;
    }
    return 0;
}

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to _spu_writeByIO when D_801826FC is set; returns b. */
int _spu_write(int a, int b) {
    if (D_801826FC == 0) {
        _spu_t(2, D_801826F8 << D_80182708);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        _spu_writeByIO(a, b);
    }
    return b;
}

int _spu_read(int a, int b) {
    _spu_t(2, D_801826F8 << D_80182708);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by D_80182708. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        D_801826E0[i] = v;
    } else {
        D_801826E0[i] = v >> D_80182708;
    }
}

/* Rounds an SPU address up to the transfer unit when one is set and scales
   it to the register's units: flag -2 returns the rounded address, -1 the
   scaled value, and a register index stores the scaled value there. */
int _spu_FsetRXXa(int flag, unsigned int addr)
{
    unsigned int v;

    if (D_80182704 != 0 && addr % D_8018270C != 0) {
        addr += D_8018270C;
        addr &= ~D_80182710;
    }
    v = addr >> D_80182708;
    switch (flag) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    }
    D_801826E0[flag] = v;
    return addr;
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by D_80182708. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = D_801826E0[i];
    if (shift == -1) {
        return v;
    }
    return v << D_80182708;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *D_801826F0 &= 0xFFF8FFFF;
    if (flag) {
        *D_801826F0 |= 0x30000;
    } else {
        *D_801826F0 |= 0x50000;
    }
}

void _spu_FsetDelayW(void) {
    *D_801826F4 = (*D_801826F4 & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
    *D_801826F4 = (*D_801826F4 & 0xF0FFFFFF) | 0x22000000;
}

/* Busy-wait loop. */
void _spu_FwaitFs(void) {
    volatile int i;
    volatile int v = 13;
    for (i = 0; i < 240; i++) {
        v = v * 3;
    }
}

void _SpuDataCallback(int value) {
    DMACallback(4, value);
}

/* Undoes SpuStart: clears the hook and closes the event. */
void SpuQuit(void) {
    if (D_801826DC == 1) {
        D_801826DC = 0;
        EnterCriticalSection();
        D_80182718 = 0;
        D_8018271C = 0;
        _SpuDataCallback(0);
        CloseEvent(D_80182274);
        DisableEvent(D_80182274);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", CloseEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/A7A4", DisableEvent); /* HASM: hand-written assembly */

