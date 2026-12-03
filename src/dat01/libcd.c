#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* As in src/libcd.c. */
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))

/* As in src/libcd.c. */
#define intrEnv (*(IntrEnv *)intr_env)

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
        puts(str_cd_timeout);
        printf(fmt_cd_timeout_status, D_801E9220.name, CD_comstr[CD_com],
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
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E9210);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E9208);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[0];
        if (st == 2 || st == 5) {
            cd_intr_status[0] = 2;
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

    cd_set_alarm(str_cd_ready);
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *cd_reg0 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E9210);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E9208);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[2];
        if (st) {
            cd_intr_status[2] = 0;
            cd_memcpy(result, (unsigned char *)D_801E9218, 8);
            return st;
        }
        st = cd_intr_status[1];
        if (st) {
            cd_intr_status[1] = 0;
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
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], D_801E9210);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], D_801E9208);
            }
            *cd_reg0 = old;
        }
    }
    cd_memcpy(result, (unsigned char *)D_801E9208, 8);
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
    D_80181026 = 0;
    D_80181025 = D_80181026;
    cd_intr_status[0] = 2;
    *cd_reg0 = 0;
    *cd_reg3 = 0;
    *cd_com_delay_reg = 0x1325;
}

int CD_initvol(void)
{
    volatile unsigned char t[4];

    if (cd_spu_regs[0xDC] == 0) {
        if (cd_spu_regs[0xDD] == 0) {
            cd_spu_regs[0xC0] = 0x3FFF;
            cd_spu_regs[0xC1] = 0x3FFF;
        }
    }
    cd_spu_regs[0xD8] = 0x3FFF;
    cd_spu_regs[0xD9] = 0x3FFF;
    cd_spu_regs[0xD5] = 0xC001;

    t[2] = 0x80;
    t[0] = 0x80;
    t[3] = 0;
    t[1] = 0;

    *cd_reg0 = 2;
    *cd_reg2 = t[0];
    *cd_reg3 = t[1];
    *cd_reg0 = 3;
    *cd_reg1 = t[2];
    *cd_reg2 = t[3];
    *cd_reg3 = 0x20;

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
    printf(fmt_cd_init_addr, D_80181028);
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
    volatile unsigned char *p;
    volatile unsigned char *q;
    unsigned char mask;
    int result;

    p = &D_80181025;
    q = p - 1;
    mask = *cd_reg0 & 3;

    for (;;) {
        result = getintr();
        if (result == 0)
            break;
        if (result & 4) {
            if (CD_cbready) {
                ((void(*)(unsigned char, int))CD_cbready)(*p, (int)&D_801E9210);
            }
        }
        if (result & 2) {
            if (CD_cbsync) {
                ((void(*)(unsigned char, int))CD_cbsync)(*q, (int)&D_801E9208);
            }
        }
    }

    *cd_reg0 = mask;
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
    base = D_801E9238;
    dp = (CdlFILE *)(base - 8);
    np = base;
    off = 0;

    for (; i < 0x40; i++, off += 0x18) {
        if (D_801E9238[off] == 0)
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
        if (CD_debug > 0)
            printf(str_cd_newmedia_pvd_read_error);
        return 0;
    }

    if (strncmp(D_801EAE30 + 1, str_cd001, 5) != 0) {
        if (CD_debug > 0)
            printf(str_cd_newmedia_format_error);
        return 0;
    }

    lba = *(B4 *)D_801EAEBC;
    if (cd_read(1, *(int *)&lba, (int)D_801EAE30) != ret) {
        if (CD_debug > 0)
            printf(fmt_cd_newmedia_pt_read_error, *(int *)&lba);
        return 0;
    }

    if (CD_debug >= 2)
        printf(str_cd_newmedia_searching);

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

            cd_iso_memcpy(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (CD_debug >= 2)
                printf(fmt_cd_newmedia_dir_entry,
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

    if (dir == cd_cached_dir)
        return 1;
    if (cd_read(1, D_801E980C[dir * 11], (int)D_801EAE30) != 1) {
        if (CD_debug > 0)
            printf(str_cd_cachefile_read_error);
        return -1;
    }
    if (CD_debug > 1)
        printf(str_cd_cachefile_searching);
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
                __builtin_memcpy(D_801E9230[0].name, &str_dot, 2);
                break;
            case 1:
                __builtin_memcpy(D_801E9230[1].name, &str_dotdot, 3);
                break;
            default:
                cd_iso_memcpy((unsigned char *)D_801E9230[i].name, p + 33, p[32]);
                D_801E9230[i].name[p[32]] = 0;
                break;
            }
            if (CD_debug > 1)
                printf(fmt_cd_cachefile_entry, D_801E9230[i].pos.minute, D_801E9230[i].pos.second,
                       D_801E9230[i].pos.sector, D_801E9230[i].size, D_801E9230[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= D_801EAE30 + 0x800)
                break;
        }
    }
    cd_cached_dir = dir;
    if (i < 64)
        D_801E9230[i].name[0] = 0;
    if (CD_debug > 1)
        printf(fmt_cd_cachefile_file_count, i);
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
   sector's data. st_intr_exit_code records how it ended. */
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
        st_intr_exit_code = 1;
        return;
    }

    if (CdReady(1, result) == 5)
        return;

    st = result[0];
    st1 = result[1];
    if (st & 4) {
        st_intr_exit_code = 3;
        return;
    }

    D_801EB638 = (volatile unsigned short *)(D_801ECF30 + (D_801ECF10 << 5)); /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
    if (D_801EB638[0] != 0) {
        if (D_801ECF20 != 0)
            D_801EB6F8++;
        st_intr_exit_code = 4;
        return;
    }

    *st_cd_reg0 = 0;
    *st_cd_reg3 = 0;
    *st_cd_reg0 = 0;
    *st_cd_reg3 = 0x80;
    *st_cd_rom_delay_reg = 0x20943;
    *st_com_delay_reg = 0x1323;

    if (D_801EB660 == 0) {
        p = (unsigned char *)&loc;
        do {
            *p++ = *st_cd_reg2;
        } while (p < (unsigned char *)&loc + 4);
        i = 0;
        do {
            *st_cd_reg2;
        } while (++i < 8);
    }

    chcr = 0x11000000;
    if (D_801ECF20 != 0)
        mem2mem(D_801EB638, D_801ECF20 + (D_801EB6F8 << 11), 8, 0);
    else
        dma_execute(3, D_801EB638, 0, 8, chcr, 0, 0);

    while (*st_cd_dma_chcr_reg & 0x1000000)
        ;

    *(CdlLOC *)(D_801EB638 + 14) = loc;
    *st_cd_rom_delay_reg = 0x20843;
    *st_com_delay_reg = 0x1325;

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
        st_intr_exit_code = 5;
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
        st_intr_exit_code = 6;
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
            st_intr_exit_code = 7;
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
                st_intr_exit_code = 8;
                return;
            }
            if (*(short *)D_801ECF30 != 0) {
                D_801EB638[0] = 0;
                if (D_801ECF20 != 0)
                    D_801EB6F8++;
                st_intr_exit_code = 9;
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
    st_intr_exit_code = 10;

    D_801EB644++;
    D_801ECF2C = D_801ECF30 + (D_801ECF34 << 5) + D_801ECF10 * 2016;

    if (D_801EB648 != 0) {
        chcr = 0x11000000;
        *st_cd_rom_delay_reg = 0x20943;
        *st_com_delay_reg = 0x1323;
    } else {
        *st_cd_rom_delay_reg = 0x21020843;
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

    *st_com_delay_reg = 0x1325;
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
            printf(fmt_st_dma_status_error, *(volatile unsigned long *)(0x1F801088 + (ch << 4)));  /* FAKE(expr): volatile read of the control register */
            break;
        }
    }
    /* FAKE(expr): the DICR byte is read and written without volatile; a
       volatile read stops reorg merging the arms' 1 << ch into one slot insn */
    if (flag == 1) {
        b = ((unsigned char *)st_dicr_reg)[2];
        b |= 1 << ch;
        ((unsigned char *)st_dicr_reg)[2] = b;
        dummy = *st_dicr_reg;
    } else {
        b = ((unsigned char *)st_dicr_reg)[2];
        b &= ~(1 << ch);
        ((unsigned char *)st_dicr_reg)[2] = b;
        dummy = *st_dicr_reg;
    }
    /* FAKE(var): sh holds the shift count and then the control register
       value; both it and en are set in two steps */
    sh = ch << 2;
    sh += 3;
    en = 1;
    en <<= sh;
    p = (volatile unsigned long *)(0x1F801080 + (ch << 4));  /* FAKE(expr): volatile pointer to the channel's registers */
    sh = *st_dpcr_reg;
    sh |= en;
    *st_dpcr_reg = sh;
    *p++ = madr;
    *p++ = (bs << 16) | bc;
    while (!(*st_cd_reg0 & 0x40))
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
    volatile int timeout;

    timeout = a1 << 15;
    while (Vcount < a0) {
        timeout = timeout - 1;
        if (timeout == -1) {
            puts(str_vsync_timeout);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            break;
        }
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", ChangeClearRCnt); /* HASM: hand-written assembly */

void ResetCallback(void) {
    intr_callbacks_ptr[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) intr_callbacks_ptr[2])(a, b);
}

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
    return D_80181176;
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
    D_801811A6 = *p;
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
        *intr_i_mask_reg = D_801811A6;
        *intr_dpcr_reg = intr_env_saved_dpcr;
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
void intr_memclr(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", func_8016E2BC); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", longjmp); /* HASM: hand-written assembly */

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
        for (i = 0x17, p = D_801822D6; i >= 0; i--, p--) {
            *p = c;
        }
    }
    SpuStart();
    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr_mode = 0;
    _spu_rev_attr_depth_left = 0;
    D_80182296 = 0;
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

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", OpenEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", EnableEvent); /* HASM: hand-written assembly */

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
    q = D_801EB688;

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
        _spu_writeByIO((int)D_80182720, 0x10);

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
    D_80182718 = 0;
    _spu_IRQCallback = 0;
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

    status = _spu_RXX[0xD7];
    _spu_RXX[0xD3] = _spu_tsa;
    s3 = status & 0x7FF;
    p = (unsigned short *)src;
    _spu_FwaitFs();

    while (size != 0) {
        if ((unsigned)size < 0x41)
            s0 = size;
        else
            s0 = 0x40;

        for (i = 0; i < s0; i += 2)
            _spu_RXX[0xD4] = *p++;

        ctrl = _spu_RXX[0xD5];
        ctrl = (ctrl & 0xFFCF) | 0x10;
        _spu_RXX[0xD5] = ctrl;
        _spu_FwaitFs();

        j = 0;
        if (_spu_RXX[0xD7] & 0x400) {
            do {
                j++;
                if (j >= 0xF01) {
                    printf(fmt_spu_timeout, str_spu_wait_wrdy);
                    break;
                }
            } while (_spu_RXX[0xD7] & 0x400);
        }

        _spu_FwaitFs();
        size -= s0;
        _spu_FwaitFs();
    }

    ctrl = _spu_RXX[0xD5];
    j = 0;
    ctrl = ctrl & 0xFFCF;
    _spu_RXX[0xD5] = ctrl;

    if ((_spu_RXX[0xD7] & 0x7FF) != s3) {
        do {
            j++;
            if (j >= 0xF01) {
                printf(fmt_spu_timeout, str_spu_wait_dmaf_clear);
                break;
            }
        } while ((_spu_RXX[0xD7] & 0x7FF) != s3);
    }
}

/* Sound-chip interrupt handler: waits for the status bits to clear, then calls the D_80182718 callback or DeliverEvent. */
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
    if (D_80182718) {
        ((void (*)(void)) D_80182718)();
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
        _spu_writeByIO(a, b);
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
        D_80182718 = 0;
        _spu_IRQCallback = 0;
        _SpuDataCallback(0);
        CloseEvent(_spu_EVdma);
        DisableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", CloseEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libcd", DisableEvent); /* HASM: hand-written assembly */

