#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"
#include "sdk_internal.h"

/* As in src/libcd_getintr.c. */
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

/* libcd_bios's .bss, 0x801E9208-0x801E922C: three 8-byte results and the
   timeout alarm. */
static char cd_result_sync[8];
static char cd_result_ready[8];
static char cd_result_end[8];
static CdAlarm cd_alarm;

/* libcd_bios's .data, 0x80180D40-0x80181054. */
/* The library's "Ps" stamp: the first bytes of this object's data. */
unsigned int cd_bios_ps_stamp[2] = { 0x0C047350, 0x003799DA };
int CD_cbsync = 0;
int CD_cbready = 0;
unsigned int D_80180D50 = 0; /* no symbol: nothing refers to these bytes */
int CD_debug = 0;
WordByte CD_status = { 0 };
int CD_status1 = 0;
int CD_nopen = 0;
unsigned char CD_pos = 2;
unsigned char cd_pos_second = 0; /* no symbol: nothing refers to these bytes */
unsigned char cd_pos_sector = 0; /* no symbol: nothing refers to these bytes */
unsigned char cd_pos_track = 0; /* no symbol: nothing refers to these bytes */
unsigned char CD_mode = 0;
unsigned char CD_com = 0;
char *CD_comstr[32] = {
    "CdlSync", "CdlNop", "CdlSetloc", "CdlPlay",
    "CdlForward", "CdlBackword", "CdlReadN", "CdlStandby",
    "CdlStop", "CdlPause", "CdlReset", "CdlMute",
    "CdlDemute", "CdlSetfilter", "CdlSetmode", "?",
    "CdlGetlocL", "CdlGetlocP", "?", "CdlGetTN",
    "CdlGetTD", "CdlSeekL", "CdlSeekP", "?",
    "?", "?", "?", "CdlReadS",
    "?", "?", "?", "?",
};
char *CD_intstr[8] = {
    "NoIntr", "DataReady", "Complete", "Acknowledge",
    "DataEnd", "DiskError", "?", "?",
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
unsigned int D_80180FF4[6] = { 0 }; /* no symbol: nothing refers to these bytes */
volatile unsigned char *cd_reg0 = (volatile unsigned char *)0x1F801800;
volatile unsigned char *cd_reg1 = (volatile unsigned char *)0x1F801801;
volatile unsigned char *cd_reg2 = (volatile unsigned char *)0x1F801802;
volatile unsigned char *cd_reg3 = (volatile unsigned char *)0x1F801803;
volatile unsigned int *cd_com_delay_reg = (volatile unsigned int *)0x1F801020;
volatile unsigned short *cd_spu_regs = (volatile unsigned short *)0x1F801C00;
volatile unsigned char cd_intr_status[1] = { 0 };
volatile unsigned char D_80181025 = 0;
volatile unsigned char D_80181026 = 0;

/* libcd's timeout alarm, inlined where it is used: armed for 960 VSyncs,
   it reports the stalled command and resets the drive when it expires. */
static __inline__ void cd_set_alarm(char *name)
{
    cd_alarm.time = VSync(-1) + 960;
    cd_alarm.count = 0;
    cd_alarm.name = name;
}

static __inline__ int cd_get_alarm(void)
{
    if (VSync(-1) > cd_alarm.time || cd_alarm.count++ > 0x3C0000) {
        puts("CD timeout: ");
        printf("%s:(%s) Sync=%s, Ready=%s\n", cd_alarm.name, CD_comstr[CD_com],
               CD_intstr[cd_intr_status[0]], CD_intstr[cd_intr_status[1]]);
        CD_flush();
        return -1;
    }
    return 0;
}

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
            COPY8((unsigned char *)&cd_result_sync, res);
            return 2;
        }
        if (cd_com_complete_tbl[CD_com]) {
            cd_intr_status[0] = 3;
            COPY8((unsigned char *)&cd_result_sync, res);
            return 1;
        }
        cd_intr_status[0] = 2;
        COPY8((unsigned char *)&cd_result_sync, res);
        return 2;
    case 2:
        cd_intr_status[0] = err ? 5 : 2;
        COPY8((unsigned char *)&cd_result_sync, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        cd_intr_status[1] = err ? 5 : 1;
        COPY8((unsigned char *)&cd_result_ready, res);
        *cd_reg0 = 0;
        *cd_reg3 = 0;
        return 4;
    case 4:
        cd_intr_status[1] = cd_intr_status[2] = 4;
        COPY8(cd_result_end, res);
        COPY8((unsigned char *)&cd_result_ready, res);
        return 4;
    case 5:
        cd_intr_status[0] = cd_intr_status[1] = 5;
        COPY8((unsigned char *)&cd_result_sync, res);
        COPY8((unsigned char *)&cd_result_ready, res);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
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

    cd_set_alarm("CD_sync");
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *cd_reg0 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], cd_result_ready);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], cd_result_sync);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[0];
        if (st == 2 || st == 5) {
            cd_intr_status[0] = 2;
            cd_memcpy(result, (unsigned char *)cd_result_sync, 8);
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

    cd_set_alarm("CD_ready");
    while (1) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            old = *cd_reg0 & 3;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], cd_result_ready);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], cd_result_sync);
            }
            *cd_reg0 = old;
        }
        st = cd_intr_status[2];
        if (st) {
            cd_intr_status[2] = 0;
            cd_memcpy(result, (unsigned char *)cd_result_end, 8);
            return st;
        }
        st = cd_intr_status[1];
        if (st) {
            cd_intr_status[1] = 0;
            cd_memcpy(result, (unsigned char *)cd_result_ready, 8);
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
        printf("%s...\n", CD_comstr[com]);
    if (cd_com_parm_num_tbl[com] && param == 0) {
        if (CD_debug > 0)
            printf("%s: no param\n", CD_comstr[com]);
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
    cd_set_alarm("CD_cw");
    while (cd_intr_status[0] == 0) {
        if (cd_get_alarm())
            return -1;
        if (CheckCallback()) {
            unsigned char old = *cd_reg0 & 3;
            int ret;
            while ((ret = getintr()) != 0) {
                if ((ret & 4) && CD_cbready)
                    ((void (*)(int, char *))CD_cbready)(cd_intr_status[1], cd_result_ready);
                if ((ret & 2) && CD_cbsync)
                    ((void (*)(int, char *))CD_cbsync)(cd_intr_status[0], cd_result_sync);
            }
            *cd_reg0 = old;
        }
    }
    cd_memcpy(result, (unsigned char *)cd_result_sync, 8);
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

int cd_debug_addrs[6] = {
    (int)cd_intr_status, (int)cd_result_sync, (int)&CD_com, (int)&CD_status,
    (int)&CD_pos, (int)"$Id: bios.c,v 1.81 1996/12/16 06:24:14 makoto Exp $",
};
volatile unsigned int *cd_rom_delay_reg = (volatile unsigned int *)0x1F801018;
volatile unsigned int *cd_dpcr_reg = (volatile unsigned int *)0x1F8010F0;
volatile unsigned int *cd_dma3_madr_reg = (volatile unsigned int *)0x1F8010B0;
volatile unsigned int *cd_dma3_bcr_reg = (volatile unsigned int *)0x1F8010B4;
volatile unsigned int *cd_dma3_chcr_reg = (volatile unsigned int *)0x1F8010B8;

/* Initialises libcd: clears its state, installs the CD-ROM interrupt
   callback, resets the controller (CD_flush's steps, inline) and sends the
   reset and init commands; -1 on failure. */
int CD_init(void)
{
    puts("CD_init:");
    printf("addr=%08x\n", cd_debug_addrs);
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
    cd_set_alarm("CD_datasync");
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
                ((void(*)(unsigned char, int))CD_cbready)(*p, (int)&cd_result_ready);
            }
        }
        if (result & 2) {
            if (CD_cbsync) {
                ((void(*)(unsigned char, int))CD_cbsync)(*q, (int)&cd_result_sync);
            }
        }
    }

    *cd_reg0 = mask;
}
