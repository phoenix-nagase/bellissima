#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "sdk_variables.h"
#include "sdk_internal.h"
#include "dat01/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern unsigned char st_back_loc[];
extern int st_back_frame;
extern volatile unsigned short *st_sector_hdr;
extern int st_frame_no;
extern short st_sector_no;
extern int st_mode;
/* ? */ /* CdRead2 clears it with mode bit 0x20; StCdInterrupt reads the sector position only when it is 0, and StGetBackloc returns -1 otherwise. */
extern int st_no_loc;
extern int st_func1;
extern int st_func2;
extern int st_channel_next;
extern int st_start_frame;
extern int st_channel;
extern int st_frame_done;
extern int st_mem_sector;
extern volatile int st_ring_idx_put;
extern int st_ring_idx_frame;
extern int st_ring_idx_get;
extern intptr_t st_mem_src;
extern int st_end_frame;
extern int st_mask;
extern intptr_t st_sector_data;

/* libcd_stream's .data, 0x8018108C-0x8018115C. */
unsigned int st_cd_reg_tbl[4] = { 0x1F801800, 0x1F801801, 0x1F801802, 0x1F801803 }; /* no symbol: nothing refers to these bytes */
volatile unsigned char *st_ring_cd_reg0 = (unsigned char *)0x1F801800;
unsigned int st_ring_cd_reg1_2[2] = { 0x1F801801, 0x1F801802 }; /* no symbol: nothing refers to these bytes */
volatile unsigned char *st_ring_cd_reg3 = (unsigned char *)0x1F801803;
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
unsigned int st_unused_dma_regs[3] = { 0x1F801090, 0x1F8010A8, 0x1F8010A0 }; /* DMA 1 and 2 register addresses; nothing refers to these bytes */
volatile unsigned int *st_cd_dma_chcr_reg = (volatile unsigned int *)0x1F8010B8;
unsigned int st_unused_dma_intr_regs[5] = { 0x1F8010B0, 0x1F8010D8, 0x1F8010D0, 0x1F801070, 0x1F801074 }; /* DMA 3 and 5 and interrupt register addresses; nothing refers to these bytes */
int st_intr_exit_code = 0;
unsigned int st_unused_word = 0; /* nothing refers to these bytes */

int CdRead2(int arg)
{
    char buf; /* at $sp+0x10 */

    buf = arg;
    CdControl(0xE, (unsigned char *)&buf, 0);
    if (arg & 0x100) {
        if (arg & 0x20) {
            st_no_loc = 0;
        } else {
            st_no_loc = 1;
        }
        CdDataCallback((void (*)())data_ready_callback);
        CdReadyCallback((CdlCB)StCdInterrupt2);
    }
    return CdControl(0x1B, 0, 0);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void StCdInterrupt2(void) {
    StCdInterrupt();
}

void StClearRing(void)
{
    st_ring_idx_get = 0;
    st_ring_idx_frame = 0;
    st_ring_idx_put = 0;
    st_frame_done = 0;
    init_ring_status(0, st_ring_size);
    StCdIntrFlag = 0;
    st_sector_no = 0;
    st_frame_no = 0;
}

void StUnSetRing(void)
{
    EnterCriticalSection();
    CdDataCallback(0);
    CdReadyCallback(0);
    *st_ring_cd_reg0 = 0;
    *st_ring_cd_reg3 = 0;
    ExitCriticalSection();
}

void data_ready_callback(void)
{
    Obj *p;
    int v;
    int w;
    void (*fn)();

    p = (Obj *)(st_ring_addr + (st_ring_idx_frame << 5));
    p->type = 2;
    *(CdlLOC *)st_back_loc = *(CdlLOC *)((char *)p + 0x1C);
    v = p->val;
    w = st_ring_idx_put;
    fn = (void (*)())st_func1;
    st_back_frame = v;
    st_ring_idx_frame = w;
    if (fn != 0)
        fn();
    st_frame_done = 0;
}

int StGetBackloc(CdlLOC *a0) {
    int ret;

    if (st_no_loc == 0) {
        CdIntToPos(CdPosToInt((CdlLOC *)st_back_loc) + 1, a0);
        ret = st_back_frame;
    } else {
        ret = -1;
    }
    return ret;
}

void StSetStream(u_int a0, u_int a1, u_int a2, void (*a3)(), void (*a4)()) {
    int s0 = a0;
    int s1 = (int)a3;
    int s2 = (int)a4;
    StSetMask(1, a1, a2);
    s0 = s0 & 1;
    st_mem_src = 0;
    st_func1 = s1;
    st_mode = s0;
    st_channel = 0;
    st_channel_next = 0;
    st_sector_no = 0;
    st_frame_no = 0;
    st_func2 = s2;
}

/* Psy-Q StFreeRing: frees the ring sectors of the frame whose data starts at
   base; returns 1 if that slot does not hold a frame start, else 0. */
u_int StFreeRing(u_int *base)
{
    int idx;
    int i;
    short n;
    short *p;
    short *q;

    idx = (base - (u_int *)(st_ring_addr + st_ring_size * 32)) / 504;
    p = (short *)(st_ring_addr + idx * 32);
    n = p[3];
    if (p[0] != 4)
        return 1;
    for (i = 0; i < n; i++) {
        q = (short *)(st_ring_addr + (i + idx) * 32);
        *q = 0;
    }
    st_ring_idx_get = i + idx;
    return 0;
}

void init_ring_status(unsigned int a0, unsigned int a1)
{
    int pad[2]; /* FAKE(pad): frame size */
    unsigned int i = 0;

    if (a1 == 0)
        return;

    do {
        *(int *)(st_ring_addr + ((i + a0) << 5)) = 0;
        i++;
    } while (i < a1);
}

u_int StGetNext(u_int **a0, u_int **a1)
{
    volatile unsigned short *p;
    u_int *q;

    p = (unsigned short *)(st_ring_addr + st_ring_idx_get * 32);
    if (*p == 1) {
        st_ring_idx_get = 0;
        if (st_end_frame) {
            *p = 0;
        }
        p = (unsigned short *)(st_ring_addr + st_ring_idx_get * 32);
    }

    if (*p == 2) {
        *p = 4;
        q = (u_int *)(st_ring_addr + st_ring_size * 32 + st_ring_idx_get * 2016);
        *a0 = q;
        *a1 = (u_int *)p;
        return 0;
    }
    return 1;
}

/* Sets the stream's mask flag and its start and end frames, which
   StCdInterrupt checks; StSetStream calls it first with 1 and its own start
   and end frames, as libcd's StSetStream calls StSetMask, and a library
   signature agrees. */
void StSetMask(u_int a0, u_int a1, u_int a2)
{
    st_mask = a0;
    st_start_frame = a1;
    st_end_frame = a2;
}

/* libcd's stream data-ready handler: reads the sector header into the next
   ring slot (by DMA from the drive, or from memory when st_mem_src is set),
   checks it against the frame in progress, then starts the transfer of the
   sector's data. st_intr_exit_code records how it ended. */
void StCdInterrupt(void)
{
    volatile unsigned short st0; /* FAKE(pad): unused: places the others in the frame */
    volatile unsigned short st;
    volatile unsigned short st1;
    CdlLOC loc UNSET_INIT({0});
    unsigned char result[8];
    unsigned char *p;
    unsigned int *src;
    unsigned int *dst;
    unsigned int chcr;
    unsigned int i;

    if (st_frame_done == 1)
        return;

    if (st_mode != 0 && (*st_mdec_out_chcr_reg & 0x1000000)) {
        StCdIntrFlag = 1;
        if (st_mem_src != 0)
            st_mem_sector++;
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

    st_sector_hdr = (unsigned short *)(st_ring_addr + (st_ring_idx_put << 5));
    if (st_sector_hdr[0] != 0) {
        if (st_mem_src != 0)
            st_mem_sector++;
        st_intr_exit_code = 4;
        return;
    }

    *st_cd_reg0 = 0;
    *st_cd_reg3 = 0;
    *st_cd_reg0 = 0;
    *st_cd_reg3 = 0x80;
    *st_cd_rom_delay_reg = 0x20943;
    *st_com_delay_reg = 0x1323;

    if (st_no_loc == 0) {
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
    if (st_mem_src != 0)
        mem2mem(st_sector_hdr, st_mem_src + (st_mem_sector << 11), 8, 0);
    else
        dma_execute(3, st_sector_hdr, 0, 8, chcr, 0, 0);

    while (*st_cd_dma_chcr_reg & 0x1000000)
        ;

    ((StHEADER *)st_sector_hdr)->loc = loc;
    *st_cd_rom_delay_reg = 0x20843;
    *st_com_delay_reg = 0x1325;

    if (st_mask == 1 && st_start_frame != 0) {
        if (st_start_frame != st_sector_hdr[4]) {
            st_sector_hdr[0] = 0;
            if (st_mem_src != 0)
                st_mem_sector++;
            return;
        }
        st_mask = 0;
    }

    if (st_sector_hdr[0] != 0x160 || ((st_sector_hdr[1] >> 10) & 0x1F) != st_channel) {
        if (st_mem_src != 0)
            st_mem_sector = 0;
        else
            (void)st_sector_hdr[0]; /* FAKE(expr): discarded read of a volatile; kept from the matched draft */
        st_intr_exit_code = 5;
        st_sector_hdr[0] = 0;
        return;
    }

    if (st_sector_no != st_sector_hdr[2]
        || (st_frame_no != 0 && st_frame_no != st_sector_hdr[4])) {
        st_frame_no = 0;
        st_sector_no = 0;
        init_ring_status(st_ring_idx_frame, st_ring_idx_put - st_ring_idx_frame);
        st_ring_idx_put = st_ring_idx_frame;
        st_sector_hdr[0] = 0;
        if (st_mem_src != 0)
            st_mem_sector++;
        st_intr_exit_code = 6;
        return;
    }

    if (st_sector_hdr[2] == 0) {
        st_sector_no = 0;
        st_frame_no = st_sector_hdr[4];
        if (st_end_frame != 0 && (unsigned int)st_frame_no >= (unsigned int)st_end_frame) {
            st_frame_no = 0;
            st_sector_no = 0;
            init_ring_status(st_ring_idx_frame, st_ring_idx_put - st_ring_idx_frame);
            st_ring_idx_put = st_ring_idx_frame;
            st_sector_hdr[0] = 0;
            st_mask = 1;
            if (st_func2 != 0)
                ((void (*)(void))st_func2)();
            if (st_mem_src != 0)
                st_mem_sector++;
            st_intr_exit_code = 7;
            return;
        }
        if ((unsigned int)(st_ring_size - st_ring_idx_put - 1) < st_sector_hdr[3]) {
            if (st_end_frame == 0) {
                st_sector_hdr[0] = 1;
                st_mask = 1;
                if (st_func2 != 0)
                    ((void (*)(void))st_func2)();
                if (st_mem_src != 0)
                    st_mem_sector++;
                st_intr_exit_code = 8;
                return;
            }
            if (*(short *)st_ring_addr != 0) {
                st_sector_hdr[0] = 0;
                if (st_mem_src != 0)
                    st_mem_sector++;
                st_intr_exit_code = 9;
                return;
            }
            st_sector_hdr[0] = 1;
            dst = (unsigned int *)st_ring_addr;
            src = (unsigned int *)st_sector_hdr;
            st_ring_idx_put = 0;
            i = 0;
            do {
                *dst = *src;
                src++;
                i++;
                dst++;
            } while (i < 8);
            st_sector_hdr = (unsigned short *)st_ring_addr;
        }
        st_ring_idx_frame = st_ring_idx_put;
    }
    st_intr_exit_code = 10;

    st_sector_no++;
    st_sector_data = st_ring_addr + (st_ring_size << 5) + st_ring_idx_put * 2016;

    if (st_mode != 0) {
        chcr = 0x11000000;
        *st_cd_rom_delay_reg = 0x20943;
        *st_com_delay_reg = 0x1323;
    } else {
        *st_cd_rom_delay_reg = 0x21020843;
        chcr = 0x11400100;
    }

    if (st_sector_hdr[3] - 1 == st_sector_hdr[2]) {
        st_frame_done = 1;
        if (st_mem_src != 0) {
            mem2mem(st_sector_data, st_mem_src + (st_mem_sector << 11) + 0x20, 0x1F8, 1);
            st_mem_sector++;
        } else {
            dma_execute(3, st_sector_data, 0, 0x1F8, chcr, 1, 0);
        }
        st_sector_no = 0;
        st_frame_no = 0;
        st_channel = st_channel_next;
    } else {
        if (st_mem_src != 0) {
            mem2mem(st_sector_data, st_mem_src + (st_mem_sector << 11) + 0x20, 0x1F8, 0);
            st_mem_sector++;
        } else {
            dma_execute(3, st_sector_data, 0, 0x1F8, chcr, 0, 0);
        }
    }

    *st_com_delay_reg = 0x1325;
    st_sector_hdr[0] = 3;
    st_ring_idx_put += 1;
    if (st_mem_src != 0 && st_frame_done != 0)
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

#define DMA_CH ((DmaChannel *)0x1F801080)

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

    for (i = 0; DMA_CH[ch].chcr & 0x01000000; i++) {
        if (i == 0x10000) {
            printf("DMA STATUS ERROR %x\n", DMA_CH[ch].chcr);
            break;
        }
    }
    /* FAKE(expr): the DICR byte is read and written without volatile; a
       volatile read stops reorg merging the arms' 1 << ch into one slot insn */
    if (flag == 1) {
        b = ((DmaDicrBytes *)st_dicr_reg)->enable;
        b |= 1 << ch;
        ((DmaDicrBytes *)st_dicr_reg)->enable = b;
        dummy = *st_dicr_reg;
    } else {
        b = ((DmaDicrBytes *)st_dicr_reg)->enable;
        b &= ~(1 << ch);
        ((DmaDicrBytes *)st_dicr_reg)->enable = b;
        dummy = *st_dicr_reg;
    }
    /* FAKE(var): sh holds the shift count and then the control register
       value; both it and en are set in two steps */
    sh = ch << 2;
    sh += 3;
    en = 1;
    en <<= sh;
    p = &DMA_CH[ch].madr;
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
