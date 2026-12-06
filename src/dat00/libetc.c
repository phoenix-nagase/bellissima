#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* As in src/libetc.c. */
#define intrEnv (*(IntrEnv *)intr_env)

extern volatile int Vcount; /* defined below, with INTR.OBJ's data */

/* libetc's .data, 0x800B5620-0x800B6728: VSYNC.OBJ's here, the rest below. */
unsigned short *restartIntr(void);
unsigned short *startIntr(void);
unsigned short *stopIntr(void);
/* The library's "Ps" stamp: the first bytes of VSYNC.OBJ's data. */
unsigned int vsync_ps_stamp[2] = { 0x0C067350, 0x00379BDA };
volatile int *vsync_gpu_stat_reg = (volatile int *)0x1F801814;
volatile int *vsync_hcount_reg = (volatile int *)0x1F801110;
int vsync_last_hcount = 0;
int vsync_last_vcount = 0;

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
    while (Vcount < a0) {
        counter = counter - 1;
        if (counter == -1) {
            puts("VSync: timeout\n");
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", ChangeClearRCnt); /* HASM: hand-written assembly */

/* INTR.OBJ's data on, defined where its version string falls among the
   literals of the functions around it. */
unsigned short intr_env[1] = { 0 };
unsigned short D_800B563A = 0;
unsigned int intr_handlers[11] = { 0 };
unsigned char intr_en_mask[2] = { 0 };
unsigned short D_800B566A = 0;
int intr_env_saved_dpcr = 0;
unsigned int intr_jmpbuf = 0;
unsigned char intr_stack[4140] = { 0 };
/* The interrupt module's table: its version string, entry points and
   environment. */
unsigned int intr_callbacks[8] = {
    (int)"$Id: intr.c,v 1.74 1996/12/04 07:30:16 makoto Exp $", 0, (int)setIntr, (int)startIntr,
    (int)stopIntr, 0, (int)restartIntr, (int)intr_env,
};
/* Six thin wrappers below each call one entry of the table through this. */
void (**intr_callbacks_ptr)(void) = (void (**)(void))intr_callbacks;
volatile unsigned short *intr_i_stat_reg = (volatile unsigned short *)0x1F801070;
volatile unsigned short *intr_i_mask_reg = (volatile unsigned short *)0x1F801074;
volatile unsigned int *intr_dpcr_reg = (volatile unsigned int *)0x1F8010F0;
int intr_stuck_count = 0;
int intr_vsync_callbacks[8] = { 0 };
volatile int Vcount = 0;
volatile unsigned int *intr_vsync_rcnt_mode_reg = (volatile unsigned int *)0x1F801114;
volatile unsigned int *intr_dicr_reg = (volatile unsigned int *)0x1F8010F4;
int intr_dma_callbacks[8] = { 0 };
volatile int *intr_dma_madr_regs = (volatile int *)0x1F801080;
int video_mode = 0;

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
    return D_800B563A;
}

unsigned short GetIntrMask(void) {
    return *intr_i_mask_reg;
}

int SetIntrMask(int value) {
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
        printf("unexpected interrupt(%04x)\n", *intr_i_stat_reg);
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
            printf("intr timeout(%04x:%04x)\n", *intr_i_stat_reg, *intr_i_mask_reg);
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
    D_800B566A = *p;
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
        *intr_i_mask_reg = D_800B566A;
        *intr_dpcr_reg = intr_env_saved_dpcr;
        ExitCriticalSection();
        r = p;
    } else {
        r = 0;
    }
    return r;
}

/* Clears n words forward from p. Three identical copies of this helper exist
   in the module (also at 0x800A85B8 and 0x800A8860), which is what a static
   function compiled into several objects looks like once linked. */
// name?: memclr (libetc's static, one copy per object; the copies cannot share the name)
void intr_memclr(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

// name?: none (8 bytes before _96_remove that do not decode as a function)
INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", func_800A83EC); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libetc", longjmp); /* HASM: hand-written assembly */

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
        printf("DMA bus error: code=%08x\n", *intr_dicr_reg);
        for (i = 0; i < 7; i++)
            printf("MADR[%d]=%08x\n", i, intr_dma_madr_regs[i * 4]);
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

/* libetc: sets the video mode word and returns the previous one. */
int SetVideoMode(int value) {
    int previous = video_mode;

    video_mode = value;
    return previous;
}

/* libetc: returns the video mode word. */
int GetVideoMode(void) {
    return video_mode;
}

/* The first Japanese release links crt0 here, where the others link it
   first (flt_main.c, and InitHeap first in libapi.c). */
#ifdef REGION_JPN
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/libetc", _start); /* HASM: hand-written assembly */
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/libetc", __main); /* HASM: hand-written assembly (constructor table runner) */
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/libetc", func_800AA418); /* HASM: hand-written assembly (the second table runner) */
INCLUDE_REGION_ASM("asm/jpn/dat00/nonmatchings/libetc", InitHeap); /* HASM: hand-written assembly */
#endif
