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
extern int intr_dma_callbacks[];
extern void trapIntrDMA(void);
extern char fmt_dma_bus_error[];
extern char fmt_dma_madr[];
extern void trapIntrVSync(void);
extern void *setIntrDMA(int index, void *func);
extern void setIntrVSync(int i, unsigned int v);
extern void intr_vsync_memclr(int *p, int n);
extern void intr_dma_memclr(int *p, int n);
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
extern unsigned short intr_env[];
void PAD_init(); /* PROTO: defined with 4 arguments; the caller passes 2 */

extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);
extern void callback(void);
extern unsigned char fmt_gpu_dump_clut[];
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
extern unsigned char gpu_env_drawenv[];
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *CD_comstr[];
extern char *CD_intstr[];
extern char str_cd_none[];
extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int a);
extern unsigned short D_801DE48A[];
void SpuStart(void);
extern void _spu_FsetRXX(int i, unsigned int v, int shr);
extern int _spu_init(int);
extern char str_spu_wait_reset[];
extern char spu_init_blank_block[];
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
extern char str_vsync_timeout[];
extern void puts(char *s);
extern void ChangeClearRCnt(int, int);
extern unsigned char D_801E3138[];
extern unsigned char D_801E31C4[];
extern char str_cd_newmedia_pvd_read_error[];
extern char str_cd001[];
extern char str_cd_newmedia_format_error[];
extern char fmt_cd_newmedia_pt_read_error[];
extern char str_cd_newmedia_searching[];
extern char fmt_cd_newmedia_dir_entry[];
extern char fmt_cd_newmedia_dir_count[];
extern void printf(char *fmt, ...);
extern int cd_read(int a, int b, int c);
extern void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n);
extern char fmt_spu_timeout[];
extern char str_spu_wait_wrdy[];
extern char str_spu_wait_dmaf_clear[];

extern char fmt_cdsearch_path_level_error[];
extern char fmt_cdsearch_dir_not_found[];
extern char str_cdsearch_disc_error[];
extern char fmt_cdsearch_searching[];
extern char fmt_cdsearch_found[];
extern char fmt_cdsearch_not_found[];
extern int CD_debug;
extern int CD_nopen;
extern int cd_search_nopen;
extern unsigned short D_801DD35A;
extern int intr_env_saved_dpcr;
extern unsigned char intr_stack[];
extern void (**intr_callbacks_ptr)(void);
extern volatile unsigned short *intr_i_stat_reg;
extern volatile unsigned short *intr_i_mask_reg;
extern volatile unsigned int *intr_dpcr_reg;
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
extern char str_cd_sync[];
extern char str_cd_ready[];
extern char fmt_cd_cw_com[];
extern char fmt_cd_cw_no_param[];
extern char str_cd_cw[];
extern char str_cd_init[];
extern char fmt_cd_init_addr[];
extern char str_cd_datasync[];
extern char str_cd_cachefile_read_error[];
extern char str_cd_cachefile_searching[];
extern char fmt_cd_cachefile_entry[];
extern char fmt_cd_cachefile_file_count[];
extern int D_801E1B14[];
extern char str_cdread_shell_open[];
extern char str_cdread_retry[];
extern int CdControlF(unsigned char com, unsigned char *param);
extern void CdFlush(void);
extern int CdMode(void);
extern unsigned char *CdLastPos(void);
extern int CdPosToInt(unsigned char *p);
extern void cb_read(unsigned char intr, unsigned char *result);
extern int CdGetSector(void *madr, int size);
extern char str_cdread_sector_error[];
extern char D_801DD2A0[];
extern char D_801E1520[];
extern char str_cd_timeout[];
extern char fmt_cd_timeout_status[];
extern char fmt_intr_unexpected[];
extern char fmt_intr_timeout[];

#define intrEnv (*(IntrEnv *)intr_env)
extern void intr_memclr(int *p, int n);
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
        puts(str_cd_timeout);
        printf(fmt_cd_timeout_status, D_801E1528.name, CD_comstr[CD_com],
               CD_intstr[cd_intr_status[0]], CD_intstr[cd_intr_status[1]]);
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

    cd_set_alarm(str_cd_sync);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *cd_reg0 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E1518);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E1510);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[0];
        if (st == 2 || st == 5) {
            cd_intr_status[0] = 2;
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

    cd_set_alarm(str_cd_ready);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *cd_reg0 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E1518);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E1510);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[2];
        if (st) {
            cd_intr_status[2] = 0;
            cd_memcpy(result, (unsigned char *)D_801E1520, 8);
            return st;
        }
        st = cd_intr_status[1];
        if (st) {
            cd_intr_status[1] = 0;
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

    if (CD_debug > 1)
        printf(fmt_cd_cw_com, CD_comstr[com]);
    if (cd_com_parm_num_tbl[com] && param == 0) {
        if (CD_debug > 0)
            printf(fmt_cd_cw_no_param, CD_comstr[com]);
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2)
        for (i = 0; i < 4; i++)
            (&CD_pos)[i] = param[i];
    if (com == 14)
        CD_mode = param[0];
    cd_intr_status[0] = 0;
    if (cd_com_ready_reset_tbl[com])
        cd_intr_status[1] = 0;
    *cd_reg0 = 0;
    for (i = 0; i < cd_com_ready_reset_tbl[com + 64]; i++)
        *cd_reg2 = param[i];
    CD_com = com;
    *cd_reg1 = com;
    if (mode)
        return 0;
    cd_set_alarm(str_cd_cw);
    while (cd_intr_status[0] == 0) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            unsigned char old = *cd_reg0 & 3;
            int ret;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E1518);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E1510);
            }
            *cd_reg0 = old;
        }
    }
    cd_memcpy(result, (unsigned char *)D_801E1510, 8);
    return -(cd_intr_status[0] == 5);
}

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *cd_reg0 = 2;
    *cd_reg2 = a[0];
    *cd_reg3 = a[1];
    *cd_reg0 = 3;
    *cd_reg1 = a[2];
    *cd_reg2 = a[3];
    *cd_reg3 = 0x20;
    return 0;
}

/* Resets the CD-ROM controller: acknowledges pending interrupts and clears the stored status bytes and the request registers. */
void CD_flush(void)
{
    *cd_reg0 = 1;
    while ((*cd_reg3 & 7) != 0) {
        *cd_reg0 = 1;
        *cd_reg3 = 7;
        *cd_reg2 = 7;
    }
    cd_intr_status[2] = 0;
    cd_intr_status[1] = cd_intr_status[2];
    cd_intr_status[0] = 2;
    *cd_reg0 = 0;
    *cd_reg3 = 0;
    *cd_com_delay_reg = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (cd_spu_regs[0xDC] == 0) {
        if (cd_spu_regs[0xDD] == 0) {
            cd_spu_regs[0xC0] = 0x3FFF;
            cd_spu_regs[0xC1] = 0x3FFF;
        }
    }
    cd_spu_regs[0xD8] = 0x3FFF;
    cd_spu_regs[0xD9] = 0x3FFF;
    cd_spu_regs[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    cd_reg0[0] = 2;
    cd_reg2[0] = data[0];
    cd_reg3[0] = data[1];

    cd_reg0[0] = 3;
    cd_reg1[0] = data[2];
    cd_reg2[0] = data[3];
    cd_reg3[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status.word = 0;
    ResetCallback();
    InterruptCallback(2, (int) &callback);
}

/* Initialises libcd: clears its state, installs the CD-ROM interrupt
   callback, resets the controller (CD_flush's steps, inline) and sends the
   reset and init commands; -1 on failure. */
int CD_init(void)
{
    puts(str_cd_init);
    printf(fmt_cd_init_addr, D_801DD2A0);
    CD_com = 0;
    CD_mode = 0;
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status.word = 0;
    ResetCallback();
    InterruptCallback(2, (int)callback);
    *cd_reg0 = 1;
    while ((*cd_reg3 & 7) != 0) {
        *cd_reg0 = 1;
        *cd_reg3 = 7;
        *cd_reg2 = 7;
    }
    cd_intr_status[2] = 0;
    cd_intr_status[1] = cd_intr_status[2];
    cd_intr_status[0] = 2;
    *cd_reg0 = 0;
    *cd_reg3 = 0;
    *cd_com_delay_reg = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (CD_status.word & 0x10)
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
    cd_set_alarm(str_cd_datasync);
    while (!cd_get_alarm()) {
        if (!(*cd_dma3_chcr_reg & 0x1000000))
            return 0;
        if (mode)
            return 1;
    }
    return -1;
}

int CD_getsector(int a0, int a1)
{
    *cd_reg0 = 0;
    *cd_reg3 = 0x80;
    *cd_rom_delay_reg = 0x20943;
    *cd_com_delay_reg = 0x1323;
    *cd_dpcr_reg |= 0x8000;
    *cd_dma3_madr_reg = a0;
    *cd_dma3_bcr_reg = a1 | 0x10000;
    while ((*cd_reg0 & 0x40) == 0)
        ;
    *cd_dma3_chcr_reg = 0x11000000;
    while (*cd_dma3_chcr_reg & 0x1000000)
        ;
    *cd_com_delay_reg = 0x1325;
    return 0;
}

void CD_set_test_parmnum(int value) {
    cd_test_parmnum = value;
}

void callback(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &cd_intr_status[1];
    prev = p - 1;
    status = *cd_reg0 & 3;

    for (;;) {
        result = getintr();
        if (result == 0) {
            break;
        }

        if (result & 4) {
            if (CD_cbready != 0) {
                ((void (*)(unsigned char, char *))CD_cbready)(
                    *p, D_801E1518);
            }
        }

        if (!(result & 2)) {
            continue;
        }
        if (CD_cbsync == 0) {
            continue;
        }

        ((void (*)(unsigned char, char *))CD_cbsync)(
            *prev, D_801E1510);
    }

    *cd_reg0 = status;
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

    if (cd_search_nopen != CD_nopen) {
        if (CD_newmedia() == 0)
            return 0;
        cd_search_nopen = CD_nopen;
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
        if (CD_debug > 0)
            printf(fmt_cdsearch_path_level_error, name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (CD_debug > 0)
            printf(fmt_cdsearch_dir_not_found, name);
        return 0;
    }

    *q = 0;
    if (CD_cachefile() == 0) {
        if (CD_debug > 0)
            printf(str_cdsearch_disc_error);
        return 0;
    }

    if (CD_debug >= 2)
        printf(fmt_cdsearch_searching, dir);

    i = 0;
    base = D_801E1540;
    dp = (CdlFILE *)(base - 8);
    np = base;
    off = 0;

    for (; i < 0x40; i++, off += 0x18) {
        if (D_801E1540[off] == 0)
            break;
        if (_cmp((int)np, (int)dir) != 0) {
            if (CD_debug >= 2)
                printf(fmt_cdsearch_found, dir);
            *(CdlFILE *)fpp = *dp;
            return dp;
        }
        dp++;
        np += 0x18;
    }

    if (CD_debug > 0)
        printf(fmt_cdsearch_not_found, dir);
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
        if (CD_debug > 0)
            printf(str_cd_newmedia_pvd_read_error);
        return 0;
    }

    if (strncmp(D_801E3138 + 1, str_cd001, 5) != 0) {
        if (CD_debug > 0)
            printf(str_cd_newmedia_format_error);
        return 0;
    }

    lba = *(B4 *)D_801E31C4;
    if (cd_read(1, *(int *)&lba, (int)D_801E3138) != ret) {
        if (CD_debug > 0)
            printf(fmt_cd_newmedia_pt_read_error, *(int *)&lba);
        return 0;
    }

    if (CD_debug >= 2)
        printf(str_cd_newmedia_searching);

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

            cd_iso_memcpy(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (CD_debug >= 2)
                printf(fmt_cd_newmedia_dir_entry,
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

    cd_cached_dir = 0;
    if (CD_debug >= 2)
        printf(fmt_cd_newmedia_dir_count, i);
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

    if (dir == cd_cached_dir)
        return 1;
    if (cd_read(1, D_801E1B14[dir * 11], (int)D_801E3138) != 1) {
        if (CD_debug > 0)
            printf(str_cd_cachefile_read_error);
        return -1;
    }
    if (CD_debug > 1)
        printf(str_cd_cachefile_searching);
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
                __builtin_memcpy(D_801E1538[0].name, &str_dot, 2);
                break;
            case 1:
                __builtin_memcpy(D_801E1538[1].name, &str_dotdot, 3);
                break;
            default:
                cd_iso_memcpy((unsigned char *)D_801E1538[i].name, p + 33, p[32]);
                D_801E1538[i].name[p[32]] = 0;
                break;
            }
            if (CD_debug > 1)
                printf(fmt_cd_cachefile_entry, D_801E1538[i].pos.minute, D_801E1538[i].pos.second,
                       D_801E1538[i].pos.sector, D_801E1538[i].size, D_801E1538[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= D_801E3138 + 0x800)
                break;
        }
    }
    cd_cached_dir = dir;
    if (i < 64)
        D_801E1538[i].name[0] = 0;
    if (CD_debug > 1)
        printf(fmt_cd_cachefile_file_count, i);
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
void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n) {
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
        if (cd_read_state.remain > 0) {
            if (cd_read_state.sectsize == 0x200) {
                CdGetSector(p, 3);
                if (CdPosToInt((unsigned char *)p) != cd_read_state.pos) {
                    puts(str_cdread_sector_error);
                    cd_read_state.remain = -1;
                }
            }
            CdGetSector((void *)cd_read_state.buf, cd_read_state.sectsize);
            cd_read_state.buf += cd_read_state.sectsize * 4;
            --cd_read_state.remain;
            ++cd_read_state.pos;
        }
    } else {
        cd_read_state.remain = -1;
    }
    cd_read_state.ltime = VSync(-1);
    if (cd_read_state.remain < 0)
        cd_read_retry(1);
    if (VSync(-1) > cd_read_state.start + 1200)
        cd_read_state.remain = -1;
    if (cd_read_state.remain == 0 || VSync(-1) > cd_read_state.start + 1200) {
        CdSyncCallback(cd_read_state.oldsync);
        CdReadyCallback(cd_read_state.oldready);
        CdControl(9, 0, 0);
        if (cd_read_callback)
            ((void (*)(int, unsigned char *))cd_read_callback)(cd_read_state.remain == 0 ? 2 : 5, result);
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
            puts(str_cdread_shell_open);
        CdControlF(1, 0);
        cd_read_state.start = VSync(-1);
        cd_read_state.remain = -1;
        return cd_read_state.remain;
    }
    if (mode) {
        puts(str_cdread_retry);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            cd_read_state.remain = -1;
            return cd_read_state.remain;
        }
    }
    CdFlush();
    m = cd_read_state.mode;
    param[0] = m;
    if (m != CdMode() || mode) {
        if (CdControl(14, param, 0) == 0) {
            cd_read_state.remain = -1;
            return cd_read_state.remain;
        }
    }
    cd_read_state.pos = CdPosToInt(CdLastPos());
    CdReadyCallback((int)cb_read);
    cd_read_state.buf = cd_read_state.addr;
    CdControlF(6, 0);
    cd_read_state.remain = cd_read_state.nsector;
    cd_read_state.ltime = VSync(-1);
    return cd_read_state.remain;
}

/* Stops a CdRead: no sectors left, the callbacks it replaced restored, and Pause sent. */
void CdReadBreak(void) {
    cd_read_state.remain = 0;
    CdSyncCallback(cd_read_state.oldsync);
    CdReadyCallback(cd_read_state.oldready);
    CdControl(9, 0, 0);
}

/* Stores the CD mode c and derives the timing word from its speed bits, records a and b, and reads the clocks; returns whether cd_read_retry reports success. */
int CdRead(int a, int b, int c) {
    int m;
    cd_read_state.mode = c;
    m = cd_read_state.mode & 0x30;
    switch (m) {
    case 0:
        cd_read_state.sectsize = 0x200;
        break;
    case 0x20:
        cd_read_state.sectsize = 0x249;
        break;
    default:
        cd_read_state.sectsize = 0x246;
        break;
    }
    cd_read_state.mode |= 0x20;
    cd_read_state.addr = b;
    cd_read_state.nsector = a;
    cd_read_state.oldsync = CdSyncCallback(0);
    cd_read_state.oldready = CdReadyCallback(0);
    cd_read_state.start = VSync(-1);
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
        if (VSync(-1) <= cd_read_state.start + 0x4B0) {
            if (cd_read_state.remain < 0 || VSync(-1) > cd_read_state.ltime + 0x3C) {
                cd_read_retry(1);
                r = cd_read_state.nsector;
            } else {
                r = cd_read_state.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
}

int CdReadCallback(int value) {
    int previous = cd_read_callback;

    cd_read_callback = value;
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

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", PAD_dr); /* HASM: hand-written assembly */

/* Sets the flag ReadInitPadFlag returns. */
void SetInitPadFlag(int value) {
    init_pad_flag = value;
}

int ReadInitPadFlag(void) {
    return init_pad_flag;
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
    init_pad_flag = 1;
}

void InitPAD(int a, int b, int c, int d) {
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(a, b, c, d);
    init_pad_flag = 1;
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

    pad_patch_port_regs[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int _IsVSync(void) {
    volatile unsigned int *p = pad_patch_intr_regs;

    if (p[1] & 1) {
        if (p[0] & 1)
            goto pending; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; both-tests-return and r-variable forms become a store-flag) */
    }
    return 0;
pending:
    return 1;
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", InitPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", StartPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", StopPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", PAD_init2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", SysEnqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", SysDeqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", EnablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", DesablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", _patch_pad); /* HASM: hand-written assembly */

/* Waits for vertical blank: a < 0 returns the vertical-blank count, 1
   returns the time since the last call, 0 waits for the next blank and n > 1
   for n blanks after the last; returns the horizontal-blank count since the
   last call. */
int VSync(int a)
{
    int s0;
    int s1;

    s0 = *vsync_gpu_stat_reg;
    s1 = (*vsync_hcount_reg - vsync_last_hcount) & 0xFFFF;

    if (a < 0)
        return Vcount;

    if (a == 1)
        return s1;


    v_wait(vsync_last_vcount + (a > 0 ? a - 1 : 0), a > 0 ? a - 1 : 0);

    s0 = *vsync_gpu_stat_reg;
    v_wait(Vcount + 1, 1);

    if (s0 & 0x400000) {
        if ((s0 ^ *vsync_gpu_stat_reg) >= 0) {
            do {
            } while (!((s0 ^ *vsync_gpu_stat_reg) & 0x80000000));
        }
    }

    vsync_last_vcount = Vcount;
    vsync_last_hcount = *vsync_hcount_reg;

    return s1;
}

void v_wait(int a0, int a1) {
    volatile int counter;

    counter = a1 << 15;

    if (Vcount < a0) {
        do {
            counter = counter - 1;
            if (counter == -1) {
                puts(str_vsync_timeout);
                ChangeClearPAD(0);
                ChangeClearRCnt(3, 0);
                return;
            }
        } while (Vcount < a0);
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", ChangeClearRCnt); /* HASM: hand-written assembly */

void ResetCallback(void) {
    intr_callbacks_ptr[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) intr_callbacks_ptr[2])(a, b);
}

/* Each of these six forwards to one entry of the table at intr_callbacks_ptr. */
/* Its five call sites all set two argument registers, so the arguments are
   forwarded explicitly here. The other entries in this family are left taking
   none: their call sites disagree about arity, which is what a thunk relying on
   register pass-through looks like. */
void DMACallback(int a, int b) {
    ((void (*)(int, int))intr_callbacks_ptr[1])(a, b);
}

void VSyncCallback(int a) {
    ((void (*)(int, int))intr_callbacks_ptr[5])(4, a);
}

void VSyncCallbacks(void) {
    intr_callbacks_ptr[5]();
}

void StopCallback(void) {
    intr_callbacks_ptr[4]();
}

void RestartCallback(void) {
    intr_callbacks_ptr[6]();
}

int CheckCallback(void) {
    return D_801DD32A;
}

unsigned short GetIntrMask(void) {
    return *intr_i_mask_reg;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *intr_i_mask_reg;
    *intr_i_mask_reg = value;
    return previous;
}

unsigned short *startIntr(void)
{
    volatile unsigned short *p0;
    volatile unsigned short *p1;

    if (intr_env[0] != 0)
        return 0;

    p0 = intr_i_stat_reg;
    p1 = intr_i_mask_reg;
    *p1 = 0;
    *p0 = *p1;
    *intr_dpcr_reg = 0x33333333;

    intr_memclr((int *)intr_env, 0x41A);
    if (setjmp(intr_env + 0x1C))
        trapIntr();

    *(unsigned int *)intr_stack = (unsigned int)(intr_stack + 0xFDC);
    HookEntryInt((unsigned short *)(intr_stack - 4));

    *(unsigned short *)(intr_stack - 0x3C) = 1;
    ((int *)intr_callbacks_ptr)[5] = (int)(startIntrVSync());
    ((int *)intr_callbacks_ptr)[1] = (int)(startIntrDMA());
    _96_remove((void *)intr_callbacks_ptr);
    ExitCriticalSection();

    return (unsigned short *)(intr_stack - 0x3C);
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
        printf(fmt_intr_unexpected, *intr_i_stat_reg);
        ReturnFromException();
    }
    intrEnv.inInterrupt = 1;
    while ((mask = intrEnv.enMask & *intr_i_stat_reg & *intr_i_mask_reg) != 0) {
        for (i = 0; mask && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *intr_i_stat_reg = ~(1 << i);
                if ((&intrEnv.handlers[0])[i])
                    (&intrEnv.handlers[0])[i]();
            }
        }
    }
    if (*intr_i_stat_reg & *intr_i_mask_reg) {
        if (intr_stuck_count++ > 0x800) {
            printf(fmt_intr_timeout, *intr_i_stat_reg, *intr_i_mask_reg);
            intr_stuck_count = 0;
            *intr_i_stat_reg = 0;
        }
    } else {
        intr_stuck_count = 0;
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
        mask = *intr_i_mask_reg;
        *intr_i_mask_reg = 0;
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
        *intr_i_mask_reg = mask;
    }
    return prev;
}

unsigned short *stopIntr(void)
{
    unsigned short *q;
    volatile unsigned short *p;
    volatile unsigned short *r;
    int t;

    q = intr_env;
    if (q[0] == 0)
        return 0;

    EnterCriticalSection();

    p = intr_i_mask_reg;
    D_801DD35A = *p;
    t = *intr_dpcr_reg;
    r = intr_i_stat_reg;
    intr_env_saved_dpcr = t;
    *p = 0;
    *r = *p;
    *intr_dpcr_reg = *intr_dpcr_reg & 0x77777777;

    ResetEntryInt();

    q[0] = 0;
    return q;
}

/* One-shot init of the intr_env block; returns it, or 0 when already initialised. */
unsigned short *restartIntr(void) {
    unsigned short *p = intr_env;
    unsigned short *r;
    if (p[0] == 0) {
        HookEntryInt(p + 0x1C);
        p[0] = 1;
        *intr_i_mask_reg = D_801DD35A;
        *intr_dpcr_reg = intr_env_saved_dpcr;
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
void intr_memclr(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", func_801DB7A4); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", longjmp); /* HASM: hand-written assembly */

/* Sets the timer-1 mode word, clears the intr_vsync_callbacks table, registers trapIntrVSync for
   slot 0, and returns setIntrVSync. */
void *startIntrVSync(void) {
    *intr_vsync_rcnt_mode_reg = 0x107;
    Vcount = 0;
    intr_vsync_memclr(intr_vsync_callbacks, 8);
    InterruptCallback(0, (int) trapIntrVSync);
    return (void *) setIntrVSync;
}

/* Bumps the tick counter and calls every non-null callback in the intr_vsync_callbacks table. */
void trapIntrVSync(void) {
    int i;
    int *p;
    Vcount++;
    for (i = 0, p = intr_vsync_callbacks; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

void setIntrVSync(int i, unsigned int v) {
    if (v != intr_vsync_callbacks[i]) {
        intr_vsync_callbacks[i] = v;
    }
}

/* Clears n words forward from p: intr_vb's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void intr_vsync_memclr(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

/* Clears the table at intr_dma_callbacks and the DMA word intr_dicr_reg points at, registers
   trapIntrDMA for slot 3, and returns setIntrDMA. */
void *startIntrDMA(void) {
    intr_dma_memclr(intr_dma_callbacks, 8);
    *intr_dicr_reg = 0;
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

    while ((mask = (*intr_dicr_reg >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *intr_dicr_reg &= 0xFFFFFF | (1 << (i + 24));
                if (((void (**)(void))intr_dma_callbacks)[i])
                    ((void (**)(void))intr_dma_callbacks)[i]();
            }
        }
    }
    if ((*intr_dicr_reg & 0xFF000000) == 0x80000000 || (*intr_dicr_reg & 0x8000)) {
        printf(fmt_dma_bus_error, *intr_dicr_reg);
        for (i = 0; i < 7; i++)
            printf(fmt_dma_madr, i, intr_dma_madr_regs[i * 4]);
    }
}

/* Installs func as the callback of DMA channel index, enabling or disabling
   the channel's interrupt; returns the previous callback. */
void *setIntrDMA(int index, void *func)
{
    void *prev = (void *)intr_dma_callbacks[index];

    if (func != prev) {
        if (func) {
            intr_dma_callbacks[index] = (int)func;
            *intr_dicr_reg = (*intr_dicr_reg & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            intr_dma_callbacks[index] = 0;
            *intr_dicr_reg = ((*intr_dicr_reg & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* Clears n words forward from p: intr_dma's copy of the memclr static. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void intr_dma_memclr(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

int SetVideoMode(int value) {
    int previous = video_mode;

    video_mode = value;
    return previous;
}

int GetVideoMode(void) {
    return video_mode;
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
    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr_mode = 0;
    _spu_rev_attr_depth_left = 0;
    D_801DE44A = 0;
    _spu_rev_attr_delay = 0;
    _spu_rev_attr_feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr;
    _spu_FsetRXX(0xD1, _spu_rev_startaddr, 0);
    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = 0;
    _spu_trans_mode = 0;
    _spu_transMode = 0;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in _spu_EVdma. */
void SpuStart(void) {
    if (_spu_isCalled == 0) {
        _spu_isCalled = 1;
        EnterCriticalSection();
        _SpuDataCallback((int)_spu_FiDMA);
        _spu_EVdma = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(_spu_EVdma);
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

    *_spu_sys_pcr |= 0xB0000;

    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_RXX[0xC0] = 0;
    _spu_RXX[0xC1] = 0;
    _spu_RXX[0xD5] = 0;
    _spu_FwaitFs();

    _spu_RXX[0xC0] = 0;
    _spu_RXX[0xC1] = 0;
    if ((_spu_RXX[0xD7] & 0x7FF) != 0) {
        wait = 0;
        do {
            wait++;
            if (wait >= 0xF01) {
                printf(fmt_spu_timeout, str_spu_wait_reset);
                break;
            }
        } while ((_spu_RXX[0xD7] & 0x7FF) != 0);
    }

    i = 0;
    q = D_801F7CB0;

    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX[0xD6] = 4;
    _spu_RXX[0xC2] = 0;
    _spu_RXX[0xC3] = 0;
    _spu_RXX[0xC6] = 0xFFFF;
    _spu_RXX[0xC7] = 0xFFFF;
    _spu_RXX[0xCC] = 0;
    _spu_RXX[0xCD] = 0;

lp:
    *q = 0;
    i++;
    q++;
    if (i < 10) goto lp; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while over the ten clears is 4 bytes shorter (loop-optimised)) */

    if (arg0 == 0) {
        _spu_tsa = 0x200;
        _spu_RXX[0xC8] = 0;
        _spu_RXX[0xC9] = 0;
        _spu_RXX[0xCA] = 0;
        _spu_RXX[0xCB] = 0;
        _spu_RXX[0xD8] = 0;
        _spu_RXX[0xD9] = 0;
        _spu_RXX[0xDA] = 0;
        _spu_RXX[0xDB] = 0;
        _spu_writeByIO((unsigned short *)spu_init_blank_block, 0x10);

        p = _spu_RXX;
        for (i = 0; i < 0x18; i++) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x3FFF;
            p[3] = 0x200;
            p[4] = 0;
            p[5] = 0;
            p += 8;
        }

        _spu_RXX[0xC4] = 0xFFFF;
        _spu_RXX[0xC5] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_RXX[0xC6] = 0xFFFF;
        _spu_RXX[0xC7] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }

    _spu_inTransfer = 1;
    _spu_RXX[0xD5] = 0xC000;
    _spu_transferCallback = 0;
    _spu_IRQCallback = 0;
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

    s3 = _spu_RXX[0xD7] & 0x7FF;
    _spu_RXX[0xD3] = _spu_tsa;
    p = src;
    _spu_FwaitFs();

    if (n != 0) {
        do {
            chunk = 0x40;
            if (n < 0x41)
                chunk = n;

            for (i = 0; i < chunk; i += 2)
                _spu_RXX[0xD4] = *p++;

            v = _spu_RXX[0xD5];
            v = (v & 0xFFCF) | 0x10;
            _spu_RXX[0xD5] = v;

            _spu_FwaitFs();

            wi = 0;
            if (_spu_RXX[0xD7] & 0x400) {
                do {
                    wi = wi + 1;
                    if (wi >= 0xF01) {
                        printf(fmt_spu_timeout, str_spu_wait_wrdy);
                        break;
                    }
                } while (_spu_RXX[0xD7] & 0x400);
            }

            _spu_FwaitFs();
            n -= chunk;
            _spu_FwaitFs();
        } while (n != 0);
    }

    v = _spu_RXX[0xD5];
    wi = 0;
    v = v & 0xFFCF;
    _spu_RXX[0xD5] = v;

    if ((_spu_RXX[0xD7] & 0x7FF) != (unsigned short)s3) {
        do {
            wi = wi + 1;
            if (wi >= 0xF01) {
                printf(fmt_spu_timeout, str_spu_wait_dmaf_clear);
                break;
            }
        } while ((_spu_RXX[0xD7] & 0x7FF) != (unsigned short)s3);
    }
}

/* Sound-chip interrupt handler: waits for the status bits to clear, then calls the _spu_transferCallback callback or DeliverEvent. */
void _spu_FiDMA(void) {
    unsigned n;
    volatile unsigned short *r;
    if (_spu_dma_mode == 0) {
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    r = _spu_RXX;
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
    _spu_RXX[0xD3] = b;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_RXX[0xD5] |= 0x30;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_FsetDelayR();
    *_spu_madr = a;
    *_spu_bcr = (c << 16) | 0x10;
    _spu_dma_mode = 1;
    *_spu_chcr = 0x1000200;
}

/* va_arg for the stack-passed arguments, as in src/libc_sprintf.c. */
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
        _spu_RXX[0xD3] = _spu_tsa = v >> _spu_mem_mode_plus;
        break;
    case 1:
        _spu_dma_mode = 0;
        i = 0;
        while (_spu_RXX[0xD3] != _spu_tsa) {
            if (++i > 0xF00)
                return -2;
        }
        f = _spu_RXX[0xD5];
        f &= ~0x30;
        f |= 0x20;
        _spu_RXX[0xD5] = f;
        break;
    case 0:
        _spu_dma_mode = 1;
        i = 0;
        while (_spu_RXX[0xD3] != _spu_tsa) {
            if (++i > 0xF00)
                return -2;
        }
        f = _spu_RXX[0xD5];
        f |= 0x30;
        _spu_RXX[0xD5] = f;
        break;
    case 3:
        f = _spu_dma_mode == 1 ? 0x30 : 0x20;
        i = 0;
        while ((_spu_RXX[0xD5] & 0x30) != f) {
            if (++i > 0xF00)
                return -2;
        }
        if (_spu_dma_mode == 1)
            _spu_FsetDelayR();
        else
            _spu_FsetDelayW();
        v = va_arg(ap, unsigned int);
        _spu_transfer_startaddr = v;
        v = va_arg(ap, unsigned int);
        t = v >> 6;
        t += (v & 0x3F) != 0;
        _spu_transfer_time = t;
        *_spu_madr = _spu_transfer_startaddr;
        *_spu_bcr = (_spu_transfer_time << 16) | 0x10;
        chcr = 0x1000201;
        if (_spu_dma_mode == 1)
            chcr = 0x1000200;
        *_spu_chcr = chcr;
        break;
    }
    return 0;
}

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to _spu_writeByIO when _spu_transMode is set; returns b. */
int _spu_write(int a, int b) {
    if (_spu_transMode == 0) {
        _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        _spu_writeByIO((unsigned short *)a, b);
    }
    return b;
}

int _spu_read(int a, int b) {
    _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by _spu_mem_mode_plus. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        _spu_RXX[i] = v;
    } else {
        _spu_RXX[i] = v >> _spu_mem_mode_plus;
    }
}

/* Rounds an SPU address up to the transfer unit when one is set and scales
   it to the register's units: flag -2 returns the rounded address, -1 the
   scaled value, and a register index stores the scaled value there. */
int _spu_FsetRXXa(int flag, unsigned int addr)
{
    unsigned int v;

    if (_spu_mem_mode != 0 && addr % _spu_mem_mode_unit != 0) {
        addr += _spu_mem_mode_unit;
        addr &= ~_spu_mem_mode_unitM;
    }
    v = addr >> _spu_mem_mode_plus;
    switch (flag) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    }
    _spu_RXX[flag] = v;
    return addr;
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by _spu_mem_mode_plus. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = _spu_RXX[i];
    if (shift == -1) {
        return v;
    }
    return v << _spu_mem_mode_plus;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *_spu_sys_pcr &= 0xFFF8FFFF;
    if (flag) {
        *_spu_sys_pcr |= 0x30000;
    } else {
        *_spu_sys_pcr |= 0x50000;
    }
}

void _spu_FsetDelayW(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x22000000;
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
    if (_spu_isCalled == 1) {
        _spu_isCalled = 0;
        EnterCriticalSection();
        _spu_transferCallback = 0;
        _spu_IRQCallback = 0;
        _SpuDataCallback(0);
        CloseEvent(_spu_EVdma);
        DisableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libcd", DisableEvent); /* HASM: hand-written assembly */

/* Clamps size to 0x7EFF0 and passes it on; _spu_inTransfer is cleared when _spu_transferCallback is 0. */
unsigned int SpuWrite(int a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_write(a, size);
    if (_spu_transferCallback == 0) {
        _spu_inTransfer = 0;
    }
    return size;
}

/* Sets the SPU transfer start address; returns it shifted, or 0 when out of range. */
unsigned int SpuSetTransferStartAddr(unsigned int addr) {
    if (addr - 0x1010 > 0x7EFE8) {
        return 0;
    }
    _spu_tsa = _spu_FsetRXXa(-1, addr);
    return _spu_tsa << _spu_mem_mode_plus;
}

/* Sets the callback _spu_FiDMA calls when an SPU transfer completes (it
   delivers an event when there is none), as libspu's SpuSetTransferCallback;
   a library signature agrees. */
void SpuSetTransferCallback(int value) {
    if (value != _spu_transferCallback) {
        _spu_transferCallback = value;
    }
}
