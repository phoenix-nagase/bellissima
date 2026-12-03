#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

/* Defined later in this file and called before that. */
void ResetCallback(void);
void InterruptCallback(int a, int b);
void StopPAD(void);
int RemovePatchPad(void);
extern int CdSyncCallback(int value);
extern int CdReadyCallback(int value);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdIntToPos(int, void *);
extern int CdRead(int, int, int);
extern int CdReadSync(int, int);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void _spu_FiDMA(void);
extern int OpenEvent(int, int, int, int);
extern void EnableEvent(int);
extern void CloseEvent(int);
extern void DisableEvent(int);
extern void _SpuDataCallback(int);
extern int strncmp(unsigned char *a, unsigned char *b, int n);
extern int D_801DE3F0[];
extern void trapIntrDMA(void);
extern char D_801CB598[];
extern char D_801CB5B4[];
extern void trapIntrVSync(void);
extern void *setIntrDMA(int index, void *func);
extern void setIntrVSync(int i, unsigned int v);
extern void func_801DB970(int *p, int n);
extern void func_801DBC18(int *p, int n);
extern int _spu_FsetRXXa(int flag, unsigned int addr);
extern int _spu_write(int, int);
extern int strcmp(int a0, int a1);
extern char D_801E1B44[];
void _spu_FwaitFs(void);
void _spu_FsetDelayR(void);
void _spu_FsetDelayW(void);
extern int _IsVSync(void);
extern int _Pad1(void);
extern void SysDeqIntRP(int, void *);
extern void SysEnqIntRP(int, void *);
extern void HookEntryInt(unsigned short *);
extern int _spu_writeByIO(unsigned short *src, unsigned int size);
extern int _spu_t(int mode, ...);
extern unsigned short D_801DD328[];
void PAD_init(); /* PROTO: defined with 4 arguments; the caller passes 2 */

extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);
extern void callback(void);
extern unsigned char D_801CAC58[];
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern int CD_vol(unsigned char *a);
/* PROTO: defined with 2 arguments; callers pass 0. */
extern int CD_getsector();
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern int D_801E3940;
extern int D_801E3944;
extern void memcpy(int arg, void *src, int size);
extern unsigned char D_801DCE18[];
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *D_801DCFE4[];
extern char *D_801DD064[];
extern char D_801CB094[];
extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int a);
extern unsigned short D_801DE48A[];
void SpuStart(void);
extern void _spu_FsetRXX(int i, unsigned int v, int shr);
extern int _spu_init(int);
extern char D_801CB5D4[];
extern char D_801DE8D4[];
extern unsigned short D_801F7CB0[];
extern int cd_read_retry(int);
extern unsigned char CdStatus(void);
extern int CdControlB(int, int, int);
extern int CdReady(int mode, unsigned char *result);
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void DrawOTag(void *table);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern int SetPatchPad(void);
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
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);
extern unsigned int get_tw(int arg);
extern int getintr(void);
extern char D_801E1518[];
extern char D_801E1510[];
extern char D_801CB51C[];
extern void puts(char *s);
extern void ChangeClearRCnt(int, int);
extern unsigned char D_801E3138[];
extern unsigned char D_801E31C4[];
extern char D_801CB378[];
extern char D_801CB3A4[];
extern char D_801CB3AC[];
extern char D_801CB3DC[];
extern char D_801CB400[];
extern char D_801CB420[];
extern char D_801CB434[];
extern void printf(char *fmt, ...);
extern int cd_read(int a, int b, int c);
extern void func_801DA304(unsigned char *dst, unsigned char *src, int n);
extern char D_801CB5C4[];
extern char D_801CB5E4[];
extern char D_801CB5F8[];

extern char D_801CB2EC[];
extern char D_801CB308[];
extern char D_801CB320[];
extern char D_801CB33C[];
extern char D_801CB35C[];
extern char D_801CB368[];
extern int D_801DCFCC;
extern int D_801DCFD8;
extern int D_801DD2D0;
extern unsigned short D_801DD35A;
extern int D_801DD35C;
extern unsigned char D_801DD364[];
extern void (**D_801DE3B0)(void);
extern volatile unsigned short *D_801DE3B4;
extern volatile unsigned short *D_801DE3B8;
extern volatile unsigned int *D_801DE3BC;
extern unsigned char D_801E1540[];
extern void printf(char *fmt, ...);
extern int _cmp(int a, int b);
extern int CD_newmedia(void);
extern int CD_searchdir(int id, int name);
/* PROTO: CdSearchFile calls it without setting the argument register. */
extern int CD_cachefile();
extern void trapIntr(void);
extern void ReturnFromException(void);
extern int CheckCallback(void);
extern char D_801CB260[];
extern char D_801CB268[];
extern char D_801CB274[];
extern char D_801CB27C[];
extern char D_801CB28C[];
extern char D_801CB2C8[];
extern char D_801CB2D4[];
extern char D_801CB2E0[];
extern char D_801CB458[];
extern char D_801CB478[];
extern char D_801CB49C[];
extern char D_801CB4B8[];
extern int D_801E1B14[];
extern char D_801CB4F0[];
extern char D_801CB508[];
extern int CdControlF(unsigned char com, unsigned char *param);
extern void CdFlush(void);
extern int CdMode(void);
extern unsigned char *CdLastPos(void);
extern int CdPosToInt(unsigned char *p);
extern void cb_read(unsigned char intr, unsigned char *result);
extern int CdGetSector(void *madr, int size);
extern char D_801CB4D8[];
extern char D_801DD2A0[];
extern char D_801E1520[];
extern char D_801CB1D8[];
extern char D_801CB1E8[];
extern char D_801CB560[];
extern char D_801CB57C[];

#define intrEnv (*(IntrEnv *)D_801DD328)
extern void func_801DB778(int *p, int n);
extern void _96_remove(void *);
extern void ResetEntryInt(void);
extern int setjmp(unsigned short *);
extern void *startIntrVSync(void);
extern void *startIntrDMA(void);

extern void v_wait(int a0, int a1);

/* libcd's timeout alarm, inlined where it is used: armed for 960 VSyncs,
   it reports the stalled command and resets the drive when it expires. */
static __inline__ void cd_set_alarm(char *name)
{
    D_801E1528.time = VSync(-1) + 960;
    D_801E1528.count = 0;
    D_801E1528.name = name;
}

static __inline__ int cd_get_alarm(void)
{
    if (VSync(-1) > D_801E1528.time || D_801E1528.count++ > 0x3C0000) {
        puts(D_801CB1D8);
        printf(D_801CB1E8, D_801E1528.name, D_801DCFE4[D_801DCFE1],
               D_801DD064[D_801DD29C[0]], D_801DD064[D_801DD29C[1]]);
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

    cd_set_alarm(D_801CB260);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *D_801DD284 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_801DCFC4)
                    ((void (*)(int, char *))D_801DCFC4)(D_801DD29C[1], D_801E1518);
                if ((ret & 2) && D_801DCFC0)
                    ((void (*)(int, char *))D_801DCFC0)(D_801DD29C[0], D_801E1510);
            }
            *D_801DD284 = old;
        }
        st = D_801DD29C[0];
        if (st == 2 || st == 5) {
            D_801DD29C[0] = 2;
            cd_memcpy(result, (unsigned char *)D_801E1510, 8);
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

    cd_set_alarm(D_801CB268);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *D_801DD284 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_801DCFC4)
                    ((void (*)(int, char *))D_801DCFC4)(D_801DD29C[1], D_801E1518);
                if ((ret & 2) && D_801DCFC0)
                    ((void (*)(int, char *))D_801DCFC0)(D_801DD29C[0], D_801E1510);
            }
            *D_801DD284 = old;
        }
        st = D_801DD29C[2];
        if (st) {
            D_801DD29C[2] = 0;
            cd_memcpy(result, (unsigned char *)D_801E1520, 8);
            return st;
        }
        st = D_801DD29C[1];
        if (st) {
            D_801DD29C[1] = 0;
            cd_memcpy(result, (unsigned char *)D_801E1518, 8);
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

    if (D_801DCFCC > 1)
        printf(D_801CB274, D_801DCFE4[com]);
    if (D_801DD204[com] && param == 0) {
        if (D_801DCFCC > 0)
            printf(D_801CB27C, D_801DCFE4[com]);
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2)
        for (i = 0; i < 4; i++)
            (&D_801DCFDC)[i] = param[i];
    if (com == 14)
        D_801DCFE0 = param[0];
    D_801DD29C[0] = 0;
    if (D_801DD104[com])
        D_801DD29C[1] = 0;
    *D_801DD284 = 0;
    for (i = 0; i < D_801DD104[com + 64]; i++)
        *D_801DD28C = param[i];
    D_801DCFE1 = com;
    *D_801DD288 = com;
    if (mode)
        return 0;
    cd_set_alarm(D_801CB28C);
    while (D_801DD29C[0] == 0) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            unsigned char old = *D_801DD284 & 3;
            int ret;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && D_801DCFC4)
                    ((void (*)(int, char *))D_801DCFC4)(D_801DD29C[1], D_801E1518);
                if ((ret & 2) && D_801DCFC0)
                    ((void (*)(int, char *))D_801DCFC0)(D_801DD29C[0], D_801E1510);
            }
            *D_801DD284 = old;
        }
    }
    cd_memcpy(result, (unsigned char *)D_801E1510, 8);
    return -(D_801DD29C[0] == 5);
}

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *D_801DD284 = 2;
    *D_801DD28C = a[0];
    *D_801DD290 = a[1];
    *D_801DD284 = 3;
    *D_801DD288 = a[2];
    *D_801DD28C = a[3];
    *D_801DD290 = 0x20;
    return 0;
}

/* Resets the CD-ROM controller: acknowledges pending interrupts and clears the stored status bytes and the request registers. */
void CD_flush(void)
{
    *D_801DD284 = 1;
    while ((*D_801DD290 & 7) != 0) {
        *D_801DD284 = 1;
        *D_801DD290 = 7;
        *D_801DD28C = 7;
    }
    D_801DD29C[2] = 0;
    D_801DD29C[1] = D_801DD29C[2];
    D_801DD29C[0] = 2;
    *D_801DD284 = 0;
    *D_801DD290 = 0;
    *D_801DD294 = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (D_801DD298[0xDC] == 0) {
        if (D_801DD298[0xDD] == 0) {
            D_801DD298[0xC0] = 0x3FFF;
            D_801DD298[0xC1] = 0x3FFF;
        }
    }
    D_801DD298[0xD8] = 0x3FFF;
    D_801DD298[0xD9] = 0x3FFF;
    D_801DD298[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    D_801DD284[0] = 2;
    D_801DD28C[0] = data[0];
    D_801DD290[0] = data[1];

    D_801DD284[0] = 3;
    D_801DD288[0] = data[2];
    D_801DD28C[0] = data[3];
    D_801DD290[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    D_801DCFC4 = 0;
    D_801DCFC0 = 0;
    D_801DCFD4 = 0;
    D_801DCFD0.word = 0;
    ResetCallback();
    InterruptCallback(2, (int) &callback);
}

/* Initialises libcd: clears its state, installs the CD-ROM interrupt
   callback, resets the controller (CD_flush's steps, inline) and sends the
   reset and init commands; -1 on failure. */
int CD_init(void)
{
    puts(D_801CB2C8);
    printf(D_801CB2D4, D_801DD2A0);
    D_801DCFE1 = 0;
    D_801DCFE0 = 0;
    D_801DCFC4 = 0;
    D_801DCFC0 = 0;
    D_801DCFD4 = 0;
    D_801DCFD0.word = 0;
    ResetCallback();
    InterruptCallback(2, (int)callback);
    *D_801DD284 = 1;
    while ((*D_801DD290 & 7) != 0) {
        *D_801DD284 = 1;
        *D_801DD290 = 7;
        *D_801DD28C = 7;
    }
    D_801DD29C[2] = 0;
    D_801DD29C[1] = D_801DD29C[2];
    D_801DD29C[0] = 2;
    *D_801DD284 = 0;
    *D_801DD290 = 0;
    *D_801DD294 = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (D_801DCFD0.word & 0x10)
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
    cd_set_alarm(D_801CB2E0);
    while (!cd_get_alarm()) {
        if (!(*D_801DD2C8 & 0x1000000))
            return 0;
        if (mode)
            return 1;
    }
    return -1;
}

int CD_getsector(int a0, int a1)
{
    *D_801DD284 = 0;
    *D_801DD290 = 0x80;
    *D_801DD2B8 = 0x20943;
    *D_801DD294 = 0x1323;
    *D_801DD2BC |= 0x8000;
    *D_801DD2C0 = a0;
    *D_801DD2C4 = a1 | 0x10000;
    while ((*D_801DD284 & 0x40) == 0)
        ;
    *D_801DD2C8 = 0x11000000;
    while (*D_801DD2C8 & 0x1000000)
        ;
    *D_801DD294 = 0x1325;
    return 0;
}

void CD_set_test_parmnum(int value) {
    D_801DD268 = value;
}

void callback(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &D_801DD29C[1];
    prev = p - 1;
    status = *D_801DD284 & 3;

    for (;;) {
        result = getintr();
        if (result == 0) {
            break;
        }

        if (result & 4) {
            if (D_801DCFC4 != 0) {
                ((void (*)(unsigned char, char *))D_801DCFC4)(
                    *p, D_801E1518);
            }
        }

        if (!(result & 2)) {
            continue;
        }
        if (D_801DCFC0 == 0) {
            continue;
        }

        ((void (*)(unsigned char, char *))D_801DCFC0)(
            *prev, D_801E1510);
    }

    *D_801DD284 = status;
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

    if (D_801DD2D0 != D_801DCFD8) {
        if (CD_newmedia() == 0)
            return 0;
        D_801DD2D0 = D_801DCFD8;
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
        if (D_801DCFCC > 0)
            printf(D_801CB2EC, name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (D_801DCFCC > 0)
            printf(D_801CB308, name);
        return 0;
    }

    *q = 0;
    if (CD_cachefile() == 0) {
        if (D_801DCFCC > 0)
            printf(D_801CB320);
        return 0;
    }

    if (D_801DCFCC >= 2)
        printf(D_801CB33C, dir);

    i = 0;
    base = D_801E1540;
    dp = (CdlFILE *)(base - 8);
    np = base;
    off = 0;

    for (; i < 0x40; i++, off += 0x18) {
        if (D_801E1540[off] == 0)
            break;
        if (_cmp((int)np, (int)dir) != 0) {
            if (D_801DCFCC >= 2)
                printf(D_801CB35C, dir);
            *(CdlFILE *)fpp = *dp;
            return dp;
        }
        dp++;
        np += 0x18;
    }

    if (D_801DCFCC > 0)
        printf(D_801CB368, dir);
    return 0;
}

/* Forwards its arguments and adds a third. */
int _cmp(int a, int b) {
    return strncmp((unsigned char *) a, (unsigned char *) b, 0xC) == 0;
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

    ret = cd_read(1, 0x10, (int)D_801E3138);
    if (ret != 1) {
        if (D_801DCFCC > 0)
            printf(D_801CB378);
        return 0;
    }

    if (strncmp(D_801E3138 + 1, D_801CB3A4, 5) != 0) {
        if (D_801DCFCC > 0)
            printf(D_801CB3AC);
        return 0;
    }

    lba = *(B4 *)D_801E31C4;
    if (cd_read(1, *(int *)&lba, (int)D_801E3138) != ret) {
        if (D_801DCFCC > 0)
            printf(D_801CB3DC, *(int *)&lba);
        return 0;
    }

    if (D_801DCFCC >= 2)
        printf(D_801CB400);

    p = D_801E3138;
    i = 0;
    if (p < D_801E3138 + 0x800) {
        while (1) {
            if (*p == 0)
                break;

            off = i * 44;
            *(B4 *)((unsigned char *)D_801E1B40 + off) = *(B4 *)(p + 2);

            name = (unsigned char *)D_801E1B40 + off + 4;
            tmp = p[6];

            *(int *)((unsigned char *)D_801E1B38 + off) = i + 1;
            *(int *)((unsigned char *)D_801E1B3C + off) = tmp;

            func_801DA304(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (D_801DCFCC >= 2)
                printf(D_801CB420,
                    *(int *)((unsigned char *)D_801E1B40 + off),
                    *(int *)((unsigned char *)D_801E1B38 + off),
                    *(int *)((unsigned char *)D_801E1B3C + off),
                    name);

            i++;
            if (i >= 0x80)
                break;
            if (p >= (unsigned char *)&D_801E3938)
                break;
        }
    }

    if (i < 0x80)
        *(int *)((unsigned char *)D_801E1B3C + i * 44) = 0;

    D_801DD2CC = 0;
    if (D_801DCFCC >= 2)
        printf(D_801CB434, i);
    return 1;
}

/* Searches the 0x80-entry table (0x2C bytes each) for an entry whose first word is id and whose name at +8 compares equal; returns its index plus 1, or -1. */
int CD_searchdir(int id, int name) {
    int i;
    int off;
    char *p;
    for (i = 0, p = D_801E1B44, off = 0; i < 0x80; i++, off += 0x2C) {
        int v = *(int *)((char *)D_801E1B3C + off);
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

    if (dir == D_801DD2CC)
        return 1;
    if (cd_read(1, D_801E1B14[dir * 11], (int)D_801E3138) != 1) {
        if (D_801DCFCC > 0)
            printf(D_801CB458);
        return -1;
    }
    if (D_801DCFCC > 1)
        printf(D_801CB478);
    p = D_801E3138;
    i = 0;
    if (p < D_801E3138 + 0x800) {
        while (1) {
            if (*p == 0)
                break;
            lba = *(B4 *)(p + 2);
            CdIntToPos(*(int *)&lba, &D_801E1538[i].pos);
            *(B4 *)&D_801E1538[i].size = *(B4 *)(p + 10);
            switch (i) {
            case 0:
                __builtin_memcpy(D_801E1538[0].name, &D_801CB494, 2);
                break;
            case 1:
                __builtin_memcpy(D_801E1538[1].name, &D_801CB498, 3);
                break;
            default:
                func_801DA304((unsigned char *)D_801E1538[i].name, p + 33, p[32]);
                D_801E1538[i].name[p[32]] = 0;
                break;
            }
            if (D_801DCFCC > 1)
                printf(D_801CB49C, D_801E1538[i].pos.minute, D_801E1538[i].pos.second,
                       D_801E1538[i].pos.sector, D_801E1538[i].size, D_801E1538[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= D_801E3138 + 0x800)
                break;
        }
    }
    D_801DD2CC = dir;
    if (i < 64)
        D_801E1538[i].name[0] = 0;
    if (D_801DCFCC > 1)
        printf(D_801CB4B8, i);
    return 1;
}

/* Reads a record via CdIntToPos, runs CdRead on it with size 0x80, and returns whether CdReadSync reports 0. */
int cd_read(int a, int b, int c) {
    int buf[2];
    CdIntToPos(b, buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(a, c, 0x80);
    return CdReadSync(0, 0) == 0;
}

/* Copies n bytes from src to dst, forward, no overlap handling. */
// name?: libcd's own byte copy (an SDK helper; its PsyQ name is not certain)
void func_801DA304(unsigned char *dst, unsigned char *src, int n) {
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
        if (D_801DD2D8.remain > 0) {
            if (D_801DD2D8.sectsize == 0x200) {
                CdGetSector(p, 3);
                if (CdPosToInt((unsigned char *)p) != D_801DD2D8.pos) {
                    puts(D_801CB4D8);
                    D_801DD2D8.remain = -1;
                }
            }
            CdGetSector((void *)D_801DD2D8.buf, D_801DD2D8.sectsize);
            D_801DD2D8.buf += D_801DD2D8.sectsize * 4;
            --D_801DD2D8.remain;
            ++D_801DD2D8.pos;
        }
    } else {
        D_801DD2D8.remain = -1;
    }
    D_801DD2D8.ltime = VSync(-1);
    if (D_801DD2D8.remain < 0)
        cd_read_retry(1);
    if (VSync(-1) > D_801DD2D8.start + 1200)
        D_801DD2D8.remain = -1;
    if (D_801DD2D8.remain == 0 || VSync(-1) > D_801DD2D8.start + 1200) {
        CdSyncCallback(D_801DD2D8.oldsync);
        CdReadyCallback(D_801DD2D8.oldready);
        CdControl(9, 0, 0);
        if (D_801DD2D4)
            ((void (*)(int, unsigned char *))D_801DD2D4)(D_801DD2D8.remain == 0 ? 2 : 5, result);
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
            puts(D_801CB4F0);
        CdControlF(1, 0);
        D_801DD2D8.start = VSync(-1);
        D_801DD2D8.remain = -1;
        return D_801DD2D8.remain;
    }
    if (mode) {
        puts(D_801CB508);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            D_801DD2D8.remain = -1;
            return D_801DD2D8.remain;
        }
    }
    CdFlush();
    m = D_801DD2D8.mode;
    param[0] = m;
    if (m != CdMode() || mode) {
        if (CdControl(14, param, 0) == 0) {
            D_801DD2D8.remain = -1;
            return D_801DD2D8.remain;
        }
    }
    D_801DD2D8.pos = CdPosToInt(CdLastPos());
    CdReadyCallback((int)cb_read);
    D_801DD2D8.buf = D_801DD2D8.addr;
    CdControlF(6, 0);
    D_801DD2D8.remain = D_801DD2D8.nsector;
    D_801DD2D8.ltime = VSync(-1);
    return D_801DD2D8.remain;
}

/* Stops a CdRead: no sectors left, the callbacks it replaced restored, and Pause sent. */
void CdReadBreak(void) {
    D_801DD2D8.remain = 0;
    CdSyncCallback(D_801DD2D8.oldsync);
    CdReadyCallback(D_801DD2D8.oldready);
    CdControl(9, 0, 0);
}

/* Stores the CD mode c and derives the timing word from its speed bits, records a and b, and reads the clocks; returns whether cd_read_retry reports success. */
int CdRead(int a, int b, int c) {
    int m;
    D_801DD2D8.mode = c;
    m = D_801DD2D8.mode & 0x30;
    switch (m) {
    case 0:
        D_801DD2D8.sectsize = 0x200;
        break;
    case 0x20:
        D_801DD2D8.sectsize = 0x249;
        break;
    default:
        D_801DD2D8.sectsize = 0x246;
        break;
    }
    D_801DD2D8.mode |= 0x20;
    D_801DD2D8.addr = b;
    D_801DD2D8.nsector = a;
    D_801DD2D8.oldsync = CdSyncCallback(0);
    D_801DD2D8.oldready = CdReadyCallback(0);
    D_801DD2D8.start = VSync(-1);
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
        if (VSync(-1) <= D_801DD2D8.start + 0x4B0) {
            if (D_801DD2D8.remain < 0 || VSync(-1) > D_801DD2D8.ltime + 0x3C) {
                cd_read_retry(1);
                r = D_801DD2D8.nsector;
            } else {
                r = D_801DD2D8.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
}

int CdReadCallback(int value) {
    int previous = D_801DD2D4;

    D_801DD2D4 = value;
    return previous;
}

void PadInit(int a) {
    D_801F7D00 = a;
    D_801E3938 = -1;
    ResetCallback();
    PAD_init(0x20000001, &D_801E3938);
    ChangeClearPAD(0);
}

int PadRead(void) {
    PAD_dr();
    return ~D_801E3938;
}

void PadStop(void) {
    StopPAD();
}

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", PAD_dr); /* HASM: hand-written assembly */

/* Sets the flag ReadInitPadFlag returns. */
void SetInitPadFlag(int value) {
    D_801DD304 = value;
}

int ReadInitPadFlag(void) {
    return D_801DD304;
}

/* Brackets its setup in a critical section, then hands its four arguments to
   a handler. The pair differ only in which handler that is. */
void PAD_init(int a, int b, int c, int d) {
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    PAD_init2(a, b, c, d);
    D_801DD304 = 1;
}

void InitPAD(int a, int b, int c, int d) {
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(a, b, c, d);
    D_801DD304 = 1;
}

void StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
}

void StopPAD(void) {
    DesablePAD();
    StopPAD2();
    RemovePatchPad();
}

/* Installs the two handlers in the D_801E3940 block, registers it with SysDeqIntRP and SysEnqIntRP slot 1, and returns 1. */
int SetPatchPad(void) {
    int *q = &D_801E3944;
    int *p = q - 1;
    EnterCriticalSection();
    *q = (int) _Pad1;
    D_801E3948 = (int) _IsVSync;
    D_801E3940 = 0;
    D_801E394C = 0;
    SysDeqIntRP(1, p);
    SysEnqIntRP(1, p);
    ExitCriticalSection();
    return 1;
}

int RemovePatchPad(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_801E3940);
    ExitCriticalSection();
    return 1;
}

/* Clears a halfword of the port block, then spins ten iterations. */
int _Pad1(void) {
    volatile int i;
    int pad[2]; /* FAKE(pad): frame size */

    D_801DD308[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int _IsVSync(void) {
    volatile unsigned int *p = D_801DD30C;

    if (p[1] & 1) {
        if (p[0] & 1)
            goto pending; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; both-tests-return and r-variable forms become a store-flag) */
    }
    return 0;
pending:
    return 1;
}

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", InitPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", StartPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", StopPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", PAD_init2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", SysEnqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", SysDeqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", EnablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", DesablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", _patch_pad); /* HASM: hand-written assembly */

/* Waits for vertical blank: a < 0 returns the vertical-blank count, 1
   returns the time since the last call, 0 waits for the next blank and n > 1
   for n blanks after the last; returns the horizontal-blank count since the
   last call. */
int VSync(int a)
{
    int s0;
    int s1;

    s0 = *D_801DD318;
    s1 = (*D_801DD31C - D_801DD320) & 0xFFFF;

    if (a < 0)
        return D_801DE3E4;

    if (a == 1)
        return s1;


    v_wait(D_801DD324 + (a > 0 ? a - 1 : 0), a > 0 ? a - 1 : 0);

    s0 = *D_801DD318;
    v_wait(D_801DE3E4 + 1, 1);

    if (s0 & 0x400000) {
        if ((s0 ^ *D_801DD318) >= 0) {
            do {
            } while (!((s0 ^ *D_801DD318) & 0x80000000));
        }
    }

    D_801DD324 = D_801DE3E4;
    D_801DD320 = *D_801DD31C;

    return s1;
}

void v_wait(int a0, int a1) {
    volatile int counter;

    counter = a1 << 15;

    if (D_801DE3E4 < a0) {
        do {
            counter = counter - 1;
            if (counter == -1) {
                puts(D_801CB51C);
                ChangeClearPAD(0);
                ChangeClearRCnt(3, 0);
                return;
            }
        } while (D_801DE3E4 < a0);
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", ChangeClearRCnt); /* HASM: hand-written assembly */

void ResetCallback(void) {
    D_801DE3B0[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) D_801DE3B0[2])(a, b);
}

/* Each of these six forwards to one entry of the table at D_801DE3B0. */
/* Its five call sites all set two argument registers, so the arguments are
   forwarded explicitly here. The other entries in this family are left taking
   none: their call sites disagree about arity, which is what a thunk relying on
   register pass-through looks like. */
void DMACallback(int a, int b) {
    ((void (*)(int, int))D_801DE3B0[1])(a, b);
}

void VSyncCallback(int a) {
    ((void (*)(int, int))D_801DE3B0[5])(4, a);
}

void VSyncCallbacks(void) {
    D_801DE3B0[5]();
}

void StopCallback(void) {
    D_801DE3B0[4]();
}

void RestartCallback(void) {
    D_801DE3B0[6]();
}

int CheckCallback(void) {
    return D_801DD32A;
}

unsigned short GetIntrMask(void) {
    return *D_801DE3B8;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *D_801DE3B8;
    *D_801DE3B8 = value;
    return previous;
}

unsigned short *startIntr(void)
{
    volatile unsigned short *p0;
    volatile unsigned short *p1;

    if (D_801DD328[0] != 0)
        return 0;

    p0 = D_801DE3B4;
    p1 = D_801DE3B8;
    *p1 = 0;
    *p0 = *p1;
    *D_801DE3BC = 0x33333333;

    func_801DB778((int *)D_801DD328, 0x41A);
    if (setjmp(D_801DD328 + 0x1C))
        trapIntr();

    *(unsigned int *)D_801DD364 = (unsigned int)(D_801DD364 + 0xFDC);
    HookEntryInt((unsigned short *)(D_801DD364 - 4));

    *(unsigned short *)(D_801DD364 - 0x3C) = 1;
    ((int *)D_801DE3B0)[5] = (int)(startIntrVSync());
    ((int *)D_801DE3B0)[1] = (int)(startIntrDMA());
    _96_remove((void *)D_801DE3B0);
    ExitCriticalSection();

    return (unsigned short *)(D_801DD364 - 0x3C);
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
        printf(D_801CB560, *D_801DE3B4);
        ReturnFromException();
    }
    intrEnv.inInterrupt = 1;
    while ((mask = intrEnv.enMask & *D_801DE3B4 & *D_801DE3B8) != 0) {
        for (i = 0; mask && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *D_801DE3B4 = ~(1 << i);
                if ((&intrEnv.handlers[0])[i])
                    (&intrEnv.handlers[0])[i]();
            }
        }
    }
    if (*D_801DE3B4 & *D_801DE3B8) {
        if (D_801DE3C0++ > 0x800) {
            printf(D_801CB57C, *D_801DE3B4, *D_801DE3B8);
            D_801DE3C0 = 0;
            *D_801DE3B4 = 0;
        }
    } else {
        D_801DE3C0 = 0;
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
        mask = *D_801DE3B8;
        *D_801DE3B8 = 0;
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
        *D_801DE3B8 = mask;
    }
    return prev;
}

unsigned short *stopIntr(void)
{
    unsigned short *q;
    volatile unsigned short *p;
    volatile unsigned short *r;
    int t;

    q = D_801DD328;
    if (q[0] == 0)
        return 0;

    EnterCriticalSection();

    p = D_801DE3B8;
    D_801DD35A = *p;
    t = *D_801DE3BC;
    r = D_801DE3B4;
    D_801DD35C = t;
    *p = 0;
    *r = *p;
    *D_801DE3BC = *D_801DE3BC & 0x77777777;

    ResetEntryInt();

    q[0] = 0;
    return q;
}

/* One-shot init of the D_801DD328 block; returns it, or 0 when already initialised. */
unsigned short *restartIntr(void) {
    unsigned short *p = D_801DD328;
    unsigned short *r;
    if (p[0] == 0) {
        HookEntryInt(p + 0x1C);
        p[0] = 1;
        *D_801DE3B8 = D_801DD35A;
        *D_801DE3BC = D_801DD35C;
        ExitCriticalSection();
        r = p;
    } else {
        r = 0;
    }
    return r;
}

/* Clears n words forward from p. Three identical copies of this helper exist
   in the module (also at 0x801DB970 and 0x801DBC18), which is what a static
   function compiled into several objects looks like once linked. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_801DB778(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", func_801DB7A4); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", longjmp); /* HASM: hand-written assembly */

/* Sets the timer-1 mode word, clears the D_801DE3C4 table, registers trapIntrVSync for
   slot 0, and returns setIntrVSync. */
void *startIntrVSync(void) {
    *D_801DE3E8 = 0x107;
    D_801DE3E4 = 0;
    func_801DB970(D_801DE3C4, 8);
    InterruptCallback(0, (int) trapIntrVSync);
    return (void *) setIntrVSync;
}

/* Bumps the tick counter and calls every non-null callback in the D_801DE3C4 table. */
void trapIntrVSync(void) {
    int i;
    int *p;
    D_801DE3E4++;
    for (i = 0, p = D_801DE3C4; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

void setIntrVSync(int i, unsigned int v) {
    if (v != D_801DE3C4[i]) {
        D_801DE3C4[i] = v;
    }
}

/* Clears n words forward from p: intr_vb's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_801DB970(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

/* Clears the table at D_801DE3F0 and the DMA word D_801DE3EC points at, registers
   trapIntrDMA for slot 3, and returns setIntrDMA. */
void *startIntrDMA(void) {
    func_801DBC18(D_801DE3F0, 8);
    *D_801DE3EC = 0;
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

    while ((mask = (*D_801DE3EC >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_801DE3EC &= 0xFFFFFF | (1 << (i + 24));
                if (((void (**)(void))D_801DE3F0)[i])
                    ((void (**)(void))D_801DE3F0)[i]();
            }
        }
    }
    if ((*D_801DE3EC & 0xFF000000) == 0x80000000 || (*D_801DE3EC & 0x8000)) {
        printf(D_801CB598, *D_801DE3EC);
        for (i = 0; i < 7; i++)
            printf(D_801CB5B4, i, D_801DE410[i * 4]);
    }
}

/* Installs func as the callback of DMA channel index, enabling or disabling
   the channel's interrupt; returns the previous callback. */
void *setIntrDMA(int index, void *func)
{
    void *prev = (void *)D_801DE3F0[index];

    if (func != prev) {
        if (func) {
            D_801DE3F0[index] = (int)func;
            *D_801DE3EC = (*D_801DE3EC & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_801DE3F0[index] = 0;
            *D_801DE3EC = ((*D_801DE3EC & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* Clears n words forward from p: intr_dma's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void func_801DBC18(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

int SetVideoMode(int value) {
    int previous = D_801DE414;

    D_801DE414 = value;
    return previous;
}

int GetVideoMode(void) {
    return D_801DE414;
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
        for (i = 0x17, p = D_801DE48A; i >= 0; i--, p--) {
            *p = c;
        }
    }
    SpuStart();
    D_801DE434 = 0;
    D_801DE438 = 0;
    D_801DE444 = 0;
    D_801DE448 = 0;
    D_801DE44A = 0;
    D_801DE44C = 0;
    D_801DE450 = 0;
    D_801DE43C = D_801DE8FC;
    _spu_FsetRXX(0xD1, D_801DE8FC, 0);
    D_801DE8F0 = 0;
    D_801DE8F4 = 0;
    D_801DE8F8 = 0;
    D_801DE430 = 0;
    D_801DE8B0 = 0;
    D_801DE42C = 0;
    D_801DE458 = 0;
    D_801DE454 = 0;
    D_801DE88C = 0;
}

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in D_801DE428. */
void SpuStart(void) {
    if (D_801DE890 == 0) {
        D_801DE890 = 1;
        EnterCriticalSection();
        _SpuDataCallback((int)_spu_FiDMA);
        D_801DE428 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_801DE428);
        ExitCriticalSection();
    }
}

/* Resets the SPU and the library's state; with mode 0 also clears the
   voices, the reverb work area and the volumes. */
int _spu_init(int arg0) {
    unsigned int wait;
    int i;
    unsigned short *q;
    volatile unsigned short *p;

    *D_801DE8A4 |= 0xB0000;

    D_801DE8B0 = 0;
    D_801DE8B4 = 0;
    D_801DE8AC = 0;
    D_801DE894[0xC0] = 0;
    D_801DE894[0xC1] = 0;
    D_801DE894[0xD5] = 0;
    _spu_FwaitFs();

    D_801DE894[0xC0] = 0;
    D_801DE894[0xC1] = 0;
    if ((D_801DE894[0xD7] & 0x7FF) != 0) {
        wait = 0;
        do {
            wait++;
            if (wait >= 0xF01) {
                printf(D_801CB5C4, D_801CB5D4);
                break;
            }
        } while ((D_801DE894[0xD7] & 0x7FF) != 0);
    }

    i = 0;
    q = D_801F7CB0;

    D_801DE8B8 = 2;
    D_801DE8BC = 3;
    D_801DE8C0 = 8;
    D_801DE8C4 = 7;
    D_801DE894[0xD6] = 4;
    D_801DE894[0xC2] = 0;
    D_801DE894[0xC3] = 0;
    D_801DE894[0xC6] = 0xFFFF;
    D_801DE894[0xC7] = 0xFFFF;
    D_801DE894[0xCC] = 0;
    D_801DE894[0xCD] = 0;

lp:
    *q = 0;
    i++;
    q++;
    if (i < 10) goto lp; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while over the ten clears is 4 bytes shorter (loop-optimised)) */

    if (arg0 == 0) {
        D_801DE8AC = 0x200;
        D_801DE894[0xC8] = 0;
        D_801DE894[0xC9] = 0;
        D_801DE894[0xCA] = 0;
        D_801DE894[0xCB] = 0;
        D_801DE894[0xD8] = 0;
        D_801DE894[0xD9] = 0;
        D_801DE894[0xDA] = 0;
        D_801DE894[0xDB] = 0;
        _spu_writeByIO((unsigned short *)D_801DE8D4, 0x10);

        p = D_801DE894;
        for (i = 0; i < 0x18; i++) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x3FFF;
            p[3] = 0x200;
            p[4] = 0;
            p[5] = 0;
            p += 8;
        }

        D_801DE894[0xC4] = 0xFFFF;
        D_801DE894[0xC5] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        D_801DE894[0xC6] = 0xFFFF;
        D_801DE894[0xC7] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }

    D_801DE8C8 = 1;
    D_801DE894[0xD5] = 0xC000;
    _spu_transferCallback = 0;
    D_801DE8D0 = 0;
    return 0;
}

int _spu_writeByIO(unsigned short *src, unsigned int size)
{
    unsigned int n = size;
    unsigned int wi;
    int s3;
    unsigned short *p;
    int chunk;
    int i;
    unsigned short v;

    s3 = D_801DE894[0xD7] & 0x7FF;
    D_801DE894[0xD3] = D_801DE8AC;
    p = src;
    _spu_FwaitFs();

    if (n != 0) {
        do {
            chunk = 0x40;
            if (n < 0x41)
                chunk = n;

            for (i = 0; i < chunk; i += 2)
                D_801DE894[0xD4] = *p++;

            v = D_801DE894[0xD5];
            v = (v & 0xFFCF) | 0x10;
            D_801DE894[0xD5] = v;

            _spu_FwaitFs();

            wi = 0;
            if (D_801DE894[0xD7] & 0x400) {
                do {
                    wi = wi + 1;
                    if (wi >= 0xF01) {
                        printf(D_801CB5C4, D_801CB5E4);
                        break;
                    }
                } while (D_801DE894[0xD7] & 0x400);
            }

            _spu_FwaitFs();
            n -= chunk;
            _spu_FwaitFs();
        } while (n != 0);
    }

    v = D_801DE894[0xD5];
    wi = 0;
    v = v & 0xFFCF;
    D_801DE894[0xD5] = v;

    if ((D_801DE894[0xD7] & 0x7FF) != (unsigned short)s3) {
        do {
            wi = wi + 1;
            if (wi >= 0xF01) {
                printf(D_801CB5C4, D_801CB5F8);
                break;
            }
        } while ((D_801DE894[0xD7] & 0x7FF) != (unsigned short)s3);
    }
}

/* Sound-chip interrupt handler: waits for the status bits to clear, then calls the _spu_transferCallback callback or DeliverEvent. */
void _spu_FiDMA(void) {
    unsigned n;
    volatile unsigned short *r;
    if (D_801DE8E4 == 0) {
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    r = D_801DE894;
    r[0xD5] &= 0xFFCF;
    n = 0;
    if (r[0xD5] & 0x30) {
        do {
            n++;
        } while (n < 0xF01 && (r[0xD5] & 0x30));
    }
    if (_spu_transferCallback) {
        ((void (*)(void)) _spu_transferCallback)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

/* Programs the SPU registers and DMA 4 for a transfer from a to the SPU, with size c. */
void _spu_r_(int a, int b, int c) {
    D_801DE894[0xD3] = b;
    _spu_FwaitFs();
    _spu_FwaitFs();
    D_801DE894[0xD5] |= 0x30;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_FsetDelayR();
    *D_801DE898 = a;
    *D_801DE89C = (c << 16) | 0x10;
    D_801DE8E4 = 1;
    *D_801DE8A0 = 0x1000200;
}

/* va_arg for the stack-passed arguments, as in src/97B8.c. */
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))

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
        D_801DE894[0xD3] = D_801DE8AC = v >> D_801DE8BC;
        break;
    case 1:
        D_801DE8E4 = 0;
        i = 0;
        while (D_801DE894[0xD3] != D_801DE8AC) {
            if (++i > 0xF00)
                return -2;
        }
        f = D_801DE894[0xD5];
        f &= ~0x30;
        f |= 0x20;
        D_801DE894[0xD5] = f;
        break;
    case 0:
        D_801DE8E4 = 1;
        i = 0;
        while (D_801DE894[0xD3] != D_801DE8AC) {
            if (++i > 0xF00)
                return -2;
        }
        f = D_801DE894[0xD5];
        f |= 0x30;
        D_801DE894[0xD5] = f;
        break;
    case 3:
        f = D_801DE8E4 == 1 ? 0x30 : 0x20;
        i = 0;
        while ((D_801DE894[0xD5] & 0x30) != f) {
            if (++i > 0xF00)
                return -2;
        }
        if (D_801DE8E4 == 1)
            _spu_FsetDelayR();
        else
            _spu_FsetDelayW();
        v = va_arg(ap, unsigned int);
        D_801DE8E8 = v;
        v = va_arg(ap, unsigned int);
        t = v >> 6;
        t += (v & 0x3F) != 0;
        D_801DE8EC = t;
        *D_801DE898 = D_801DE8E8;
        *D_801DE89C = (D_801DE8EC << 16) | 0x10;
        chcr = 0x1000201;
        if (D_801DE8E4 == 1)
            chcr = 0x1000200;
        *D_801DE8A0 = chcr;
        break;
    }
    return 0;
}

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to _spu_writeByIO when D_801DE8B0 is set; returns b. */
int _spu_write(int a, int b) {
    if (D_801DE8B0 == 0) {
        _spu_t(2, D_801DE8AC << D_801DE8BC);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        _spu_writeByIO((unsigned short *)a, b);
    }
    return b;
}

int _spu_read(int a, int b) {
    _spu_t(2, D_801DE8AC << D_801DE8BC);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by D_801DE8BC. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        D_801DE894[i] = v;
    } else {
        D_801DE894[i] = v >> D_801DE8BC;
    }
}

/* Rounds an SPU address up to the transfer unit when one is set and scales
   it to the register's units: flag -2 returns the rounded address, -1 the
   scaled value, and a register index stores the scaled value there. */
int _spu_FsetRXXa(int flag, unsigned int addr)
{
    unsigned int v;

    if (D_801DE8B8 != 0 && addr % D_801DE8C0 != 0) {
        addr += D_801DE8C0;
        addr &= ~D_801DE8C4;
    }
    v = addr >> D_801DE8BC;
    switch (flag) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    }
    D_801DE894[flag] = v;
    return addr;
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by D_801DE8BC. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = D_801DE894[i];
    if (shift == -1) {
        return v;
    }
    return v << D_801DE8BC;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *D_801DE8A4 &= 0xFFF8FFFF;
    if (flag) {
        *D_801DE8A4 |= 0x30000;
    } else {
        *D_801DE8A4 |= 0x50000;
    }
}

void _spu_FsetDelayW(void) {
    *D_801DE8A8 = (*D_801DE8A8 & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
    *D_801DE8A8 = (*D_801DE8A8 & 0xF0FFFFFF) | 0x22000000;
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
    if (D_801DE890 == 1) {
        D_801DE890 = 0;
        EnterCriticalSection();
        _spu_transferCallback = 0;
        D_801DE8D0 = 0;
        _SpuDataCallback(0);
        CloseEvent(D_801DE428);
        DisableEvent(D_801DE428);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/10818", DisableEvent); /* HASM: hand-written assembly */

/* Clamps size to 0x7EFF0 and passes it on; D_801DE8C8 is cleared when _spu_transferCallback is 0. */
unsigned int SpuWrite(int a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_write(a, size);
    if (_spu_transferCallback == 0) {
        D_801DE8C8 = 0;
    }
    return size;
}

/* Sets the SPU transfer start address; returns it shifted, or 0 when out of range. */
unsigned int SpuSetTransferStartAddr(unsigned int addr) {
    if (addr - 0x1010 > 0x7EFE8) {
        return 0;
    }
    D_801DE8AC = _spu_FsetRXXa(-1, addr);
    return D_801DE8AC << D_801DE8BC;
}

/* Sets the callback _spu_FiDMA calls when an SPU transfer completes (it
   delivers an event when there is none), as libspu's SpuSetTransferCallback;
   a library signature agrees. */
void SpuSetTransferCallback(int value) {
    if (value != _spu_transferCallback) {
        _spu_transferCallback = value;
    }
}
