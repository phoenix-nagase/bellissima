#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

void ResetCallback(void);
void StopPAD(void);
int RemovePatchPad(void);
extern void trapIntrDMA(void);
extern void trapIntrVSync(void);
extern void *setIntrDMA(int index, void *func);
extern void setIntrVSync(int i, unsigned int v);
extern void intr_vsync_memclr(int *p, int n);
extern void intr_dma_memclr(int *p, int n);
extern int _IsVSync(void);
extern int _Pad1(void);
extern void SysDeqIntRP(int, void *);
extern void SysEnqIntRP(int, void *);
extern void HookEntryInt(unsigned short *);
void PAD_init(); /* PROTO: defined with 4 arguments; the caller passes 2 */
extern void SysDeqIntRP(int arg, void *p);
extern int D_801E3940;
extern int D_801E3944;
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern int SetPatchPad(void);
extern void _patch_pad(void);
extern void ChangeClearPAD(int);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);
extern void PAD_init2(int, int, int, int);
extern void StopPAD2(void);
extern void DesablePAD(void);
extern void puts(char *s);
extern void ChangeClearRCnt(int, int);
extern void printf(char *fmt, ...);
extern void trapIntr(void);
extern void ReturnFromException(void);
extern void intr_memclr(int *p, int n);
extern void _96_remove(void *);
extern void ResetEntryInt(void);
extern int setjmp(unsigned short *);
extern void *startIntrVSync(void);
extern void *startIntrDMA(void);
extern void v_wait(int a0, int a1);

#define intrEnv (*(IntrEnv *)intr_env)

/* libetc's .data, 0x801DD304-0x801DE418. */
unsigned short *restartIntr(void);
void *setIntr(int, void *);
unsigned short *startIntr(void);
unsigned short *stopIntr(void);
int init_pad_flag = 0;
volatile unsigned short *pad_patch_port_regs = (volatile unsigned short *)0x1F801040;  /* 0x1F801040  controller/serial port base */
volatile unsigned int *pad_patch_intr_regs = (volatile unsigned int *)0x1F801070;    /* 0x1F801070  interrupt status, mask after */
/* The library's "Ps" stamp: the first bytes of VSYNC.OBJ's data. */
unsigned int vsync_ps_stamp[2] = { 0x0C067350, 0x00379BDA };
volatile int *vsync_gpu_stat_reg = (volatile int *)0x1F801814;             /* 0x1F801814  GPU status/control (GP1) */
volatile int *vsync_hcount_reg = (volatile int *)0x1F801110;             /* 0x1F801110  timer 1 counter */
int vsync_last_hcount = 0;
int vsync_last_vcount = 0;
extern unsigned short intr_env[1];
extern volatile int Vcount;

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

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", PAD_dr); /* HASM: hand-written assembly */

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

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", InitPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", StartPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", StopPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", PAD_init2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", SysEnqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", SysDeqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", EnablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", DesablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", _patch_pad); /* HASM: hand-written assembly */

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
                puts("VSync: timeout\n");
                ChangeClearPAD(0);
                ChangeClearRCnt(3, 0);
                return;
            }
        } while (Vcount < a0);
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", ChangeClearRCnt); /* HASM: hand-written assembly */

/* The rest of libetc's .data, from INTR.OBJ's on, defined here because
   intr.c's version string falls between the literals of v_wait and trapIntr. */
unsigned short intr_env[1] = { 0 };
unsigned short D_801DD32A = 0;
unsigned int intr_handlers[11] = { 0 };
unsigned char intr_en_mask[2] = { 0 };
unsigned short D_801DD35A = 0;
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
volatile unsigned short *intr_i_stat_reg = (volatile unsigned short *)0x1F801070;  /* 0x1F801070  interrupt status */
/* Reached as volatile: stores through these must not be moved into a branch
   delay slot, which is how the retail code behaves. */
volatile unsigned short *intr_i_mask_reg = (volatile unsigned short *)0x1F801074;
volatile unsigned int *intr_dpcr_reg = (volatile unsigned int *)0x1F8010F0;    /* 0x1F8010F0  DMA control */
int intr_stuck_count = 0;
int intr_vsync_callbacks[8] = { 0 };
volatile int Vcount = 0;
volatile unsigned int *intr_vsync_rcnt_mode_reg = (volatile unsigned int *)0x1F801114;    /* 0x1F801114  timer 1 mode */
volatile unsigned int *intr_dicr_reg = (volatile unsigned int *)0x1F8010F4;    /* 0x1F8010F4  DMA interrupt */
int intr_dma_callbacks[8] = { 0 };
volatile int *intr_dma_madr_regs = (volatile int *)0x1F801080;              /* 0x1F801080  DMA channel registers */
int video_mode = 0;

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

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", func_801DB7A4); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", _96_remove); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", ReturnFromException); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", ResetEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", HookEntryInt); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", setjmp); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libetc", longjmp); /* HASM: hand-written assembly */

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

int SetVideoMode(int value) {
    int previous = video_mode;

    video_mode = value;
    return previous;
}

int GetVideoMode(void) {
    return video_mode;
}
