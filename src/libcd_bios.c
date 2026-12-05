#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

/* Copies the eight result bytes, if there is somewhere to put them. */
#define COPY8(dst, src)                             \
    {                                               \
        unsigned char *d = (dst);                   \
        unsigned char *s = (unsigned char *) (src); \
        int n;                                      \
        if (d) {                                    \
            n = 8;                                  \
            while (n--) {                           \
                *d++ = *s++;                        \
            }                                       \
        }                                           \
    }

void ResetCallback(void);
void InterruptCallback(int a, int b);
extern void callback(void);
extern int VSync(int a);
extern void CD_flush(void);
extern char D_801E1518[];
extern char D_801E1510[];
extern void puts(char *s);
extern int CD_debug;
extern int CD_nopen;
extern void printf(char *fmt, ...);
extern int CheckCallback(void);
extern char str_cd_sync[];
extern char str_cd_ready[];
extern char fmt_cd_cw_com[];
extern char fmt_cd_cw_no_param[];
extern char str_cd_cw[];
extern char str_cd_init[];
extern char fmt_cd_init_addr[];
extern char str_cd_datasync[];
extern char D_801E1520[];
extern char str_cd_timeout[];
extern char fmt_cd_timeout_status[];

/* libcd_bios's .data, 0x801DCFB8-0x801DD2CC. */
extern char str_Acknowledge[];
extern char str_CdlBackword[];
extern char str_CdlDemute[];
extern char str_CdlForward[];
extern char str_CdlGetTD[];
extern char str_CdlGetTN[];
extern char str_CdlGetlocL[];
extern char str_CdlGetlocP[];
extern char str_CdlMute[];
extern char str_CdlNop[];
extern char str_CdlPause[];
extern char str_CdlPlay[];
extern char str_CdlReadN[];
extern char str_CdlReadS[];
extern char str_CdlReset[];
extern char str_CdlSeekL[];
extern char str_CdlSeekP[];
extern char str_CdlSetfilter[];
extern char str_CdlSetloc[];
extern char str_CdlSetmode[];
extern char str_CdlStandby[];
extern char str_CdlStop[];
extern char str_CdlSync[];
extern char str_Complete[];
extern char str_DataEnd[];
extern char str_DataReady[];
extern char str_DiskError[];
extern char str_NoIntr[];
extern char str_cd_bios_id[];
extern char str_cd_unknown[];
/* The library's "Ps" stamp: the first bytes of this object's data. */
unsigned int D_801DCFB8[2] = { 0x0C047350, 0x003799DA };
int CD_cbsync = 0;
int CD_cbready = 0;
unsigned int D_801DCFC8 = 0; /* no symbol: nothing refers to these bytes */
int CD_debug = 0;
WordByte CD_status = { 0 };
int CD_status1 = 0;
int CD_nopen = 0;
unsigned char CD_pos = 2;
unsigned char D_801DCFDD = 0; /* no symbol: nothing refers to these bytes */
unsigned char D_801DCFDE = 0; /* no symbol: nothing refers to these bytes */
unsigned char D_801DCFDF = 0; /* no symbol: nothing refers to these bytes */
unsigned char CD_mode = 0;
unsigned char CD_com = 0;
char *CD_comstr[32] = {
    str_CdlSync, str_CdlNop, str_CdlSetloc, str_CdlPlay,
    str_CdlForward, str_CdlBackword, str_CdlReadN, str_CdlStandby,
    str_CdlStop, str_CdlPause, str_CdlReset, str_CdlMute,
    str_CdlDemute, str_CdlSetfilter, str_CdlSetmode, str_cd_unknown,
    str_CdlGetlocL, str_CdlGetlocP, str_cd_unknown, str_CdlGetTN,
    str_CdlGetTD, str_CdlSeekL, str_CdlSeekP, str_cd_unknown,
    str_cd_unknown, str_cd_unknown, str_cd_unknown, str_CdlReadS,
    str_cd_unknown, str_cd_unknown, str_cd_unknown, str_cd_unknown,
};
char *CD_intstr[8] = {
    str_NoIntr, str_DataReady, str_Complete, str_Acknowledge,
    str_DataEnd, str_DiskError, str_cd_unknown, str_cd_unknown,
};
int cd_com_complete_tbl[32] = {
    0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 1, 1, 0,
    0, 0, 1,
};
int cd_com_ready_reset_tbl[32] = {
    0, 0, 0, 1, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0,
    0, 0, 0, 1,
};
int cd_com_ack_status_tbl[32] = {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    0, 0, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
};
int cd_com_parm_num_tbl[25] = {
    0, 0, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 2, 1, 0,
    0, 0, 1, 0, 1,
};
int cd_test_parmnum = 0;
unsigned int D_801DD26C[6] = { 0 }; /* no symbol: nothing refers to these bytes */
/* Hardware register addresses. */
volatile unsigned char *cd_reg0 = (volatile unsigned char *)0x1F801800;   /* 0x1F801800  CD-ROM index/status */
volatile unsigned char *cd_reg1 = (volatile unsigned char *)0x1F801801;   /* 0x1F801801  CD-ROM register 1 */
volatile unsigned char *cd_reg2 = (volatile unsigned char *)0x1F801802;   /* 0x1F801802  CD-ROM register 2 */
volatile unsigned char *cd_reg3 = (volatile unsigned char *)0x1F801803;   /* 0x1F801803  CD-ROM register 3 */
volatile unsigned int *cd_com_delay_reg = (volatile unsigned int *)0x1F801020;    /* 0x1F801020  common delay */
volatile unsigned short *cd_spu_regs = (volatile unsigned short *)0x1F801C00;  /* 0x1F801C00  SPU register base */
/* The CD-ROM library's three status bytes, one array: the interrupt handler
   stores to [0] through its address and to [1] and [2] directly, and reads
   back what it has just stored. */
volatile unsigned char cd_intr_status[3] = { 0 };
int cd_debug_addrs[6] = {
    (int)cd_intr_status, (int)D_801E1510, (int)&CD_com, (int)&CD_status,
    (int)&CD_pos, (int)str_cd_bios_id,
};
volatile unsigned int *cd_rom_delay_reg = (volatile unsigned int *)0x1F801018;    /* 0x1F801018  CD-ROM delay */
volatile unsigned int *cd_dpcr_reg = (volatile unsigned int *)0x1F8010F0;    /* 0x1F8010F0  DMA control */
volatile unsigned int *cd_dma3_madr_reg = (volatile unsigned int *)0x1F8010B0;    /* 0x1F8010B0  DMA 3 (CD-ROM) address */
volatile unsigned int *cd_dma3_bcr_reg = (volatile unsigned int *)0x1F8010B4;    /* 0x1F8010B4  DMA 3 block control */
volatile unsigned int *cd_dma3_chcr_reg = (volatile unsigned int *)0x1F8010B8;    /* 0x1F8010B8  DMA 3 channel control */

/* The CD-ROM interrupt handler's reader (the SDK's getintr): acknowledges the
   pending interrupt, reads up to eight result bytes, updates the drive status
   and the three status bytes in cd_intr_status, copies the result to the sync,
   ready or end-of-data buffers and returns which callbacks are due: 1 an
   acknowledge with more to come, 2 sync, 4 ready, 6 both; 0 when nothing
   was pending. */
int getintr(void) {
    volatile unsigned char intr;
    volatile unsigned char res[8];
    int i;
    int j;
    int err;

    *cd_reg0 = 1;
    intr = *cd_reg3 & 7;
    err = 0;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*cd_reg3 & 7)) {
        intr = *cd_reg3 & 7;
    }
    for (i = 0; i < 8; i++) {
        if ((*cd_reg0 & 0x20) == 0) {
            break;
        }
        res[i] = *cd_reg1;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *cd_reg0 = 1;
    *cd_reg3 = 7;
    *cd_reg2 = 7;
    if (intr != 3 || cd_com_ack_status_tbl[CD_com] != 0) {
        if (!(CD_status.word & 0x10) && (res[0] & 0x10)) {
            CD_nopen++;
        }
        CD_status.word = res[0];
        CD_status1 = res[1];
        err = CD_status.word & 0x1D;
    }
    if (intr == 5) {
        if (CD_debug > 0) {
            printf("DiskError: ");
        }
        if (CD_debug > 0) {
            printf("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com],
                          CD_status.word, CD_status1);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            cd_intr_status[0] = 5;
            COPY8(D_801E1510, res);
            return 2;
        }
        if (cd_com_complete_tbl[CD_com]) {
            cd_intr_status[0] = 3;
            COPY8(D_801E1510, res);
            return 1;
        }
        cd_intr_status[0] = 2;
        COPY8(D_801E1510, res);
        return 2;
    case 2:
        cd_intr_status[0] = err ? 5 : 2;
        COPY8(D_801E1510, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        cd_intr_status[1] = err ? 5 : 1;
        COPY8(D_801E1518, res);
        *cd_reg0 = 0;
        *cd_reg3 = 0;
        return 4;
    case 4:
        cd_intr_status[1] = cd_intr_status[2] = 4;
        COPY8(D_801E1520, res);
        COPY8(D_801E1518, res);
        return 4;
    case 5:
        cd_intr_status[0] = cd_intr_status[1] = 5;
        COPY8(D_801E1510, res);
        COPY8(D_801E1518, res);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}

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
    printf(fmt_cd_init_addr, cd_debug_addrs);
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
