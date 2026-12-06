#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* libcd_stream's .data, 0x8018108C-0x8018115C. */
unsigned int st_cd_reg_tbl[4] = { 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803 }; /* no symbol: nothing refers to these bytes */
char *st_ring_cd_reg0 = (char *)0x1F801800;
unsigned int st_ring_cd_reg1_2[2] = { 0x1F801801, 0x1F801802 }; /* no symbol: nothing refers to these bytes */
char *st_ring_cd_reg3 = (char *)0x1F801803;
unsigned int st_cd_reg_sets[24] = {
    0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803, 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803,
    0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803, 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803,
    0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803, 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803,
}; /* no symbol: nothing refers to these bytes */
volatile unsigned char *st_cd_reg0 = (volatile unsigned char *)0x1F801800;
unsigned int st_cd_reg1 = 0x1F801801; /* no symbol: nothing refers to these bytes */
volatile unsigned char *st_cd_reg2 = (volatile unsigned char *)0x1F801802;
volatile unsigned char *st_cd_reg3 = (volatile unsigned char *)0x1F801803;
volatile unsigned int *st_cd_rom_delay_reg = (volatile unsigned int *)0x1F801018;
volatile unsigned int *st_com_delay_reg = (volatile unsigned int *)0x1F801020;
volatile unsigned long *st_dpcr_reg = (volatile unsigned long *)0x1F8010F0;
volatile unsigned long *st_dicr_reg = (volatile unsigned long *)0x1F8010F4;
volatile unsigned int *st_mdec_out_chcr_reg = (volatile unsigned int *)0x1F801098;
unsigned int D_80181130[3] = { 0x1F801090, 0x1F8010A8, 0x1F8010A0 }; /* no symbol: nothing refers to these bytes */
volatile unsigned int *st_cd_dma_chcr_reg = (volatile unsigned int *)0x1F8010B8;
unsigned int D_80181140[5] = { 0x1F8010B0, 0x1F8010D8, 0x1F8010D0, 0x1F801070, 0x1F801074 }; /* no symbol: nothing refers to these bytes */
int st_intr_exit_code = 0;
unsigned int D_80181158 = 0; /* no symbol: nothing refers to these bytes */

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
    *st_ring_cd_reg0 = 0;
    /* FAKE(expr): volatile keeps the store from being hoisted into the call's delay slot */
    *(volatile char *)st_ring_cd_reg3 = 0;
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

    if (D_801EB648 != 0 && (*st_mdec_out_chcr_reg & 0x1000000)) {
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
            printf("DMA STATUS ERROR %x\n", *(volatile unsigned long *)(0x1F801088 + (ch << 4)));  /* FAKE(expr): volatile read of the control register */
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
