#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/functions.h"

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/* Binary to BCD, as in src/libcd_sys.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)

/* libapi's .bss, 0x800B9930-0x800B9948: the handler block SetPatchPad
   registers with SysEnqIntRP, then rand's seed. */
static int pad_patch_chain;
static int pad_patch_chain_func2;
static int pad_patch_chain_func1;
static int pad_patch_chain_pad;
static int rand_seed;
static int libapi_bss_pad; /* FAKE(pad): four cleared bytes no code reaches, where the next object's run starts on a multiple of 8 */

/* libapi's .data, 0x800AFCB8-0x800AFCDC. */
u32 *rcnt_intr_reg_base = (u32 *)0x1F801070;
RCntRegs *rcnt_reg_base = (RCntRegs *)0x1F801100;
u32 rcnt_intr_mask_tbl[4] = { 0x10, 0x20, 0x40, 1 };
int pad_init_flag = 0;
volatile unsigned short *pad1_port_regs = (volatile unsigned short *)0x1F801040;
volatile unsigned int *isvsync_intr_regs = (volatile unsigned int *)0x1F801070;

/* crt0's, in the first Japanese release linked with _start (libetc.c). */
#ifndef REGION_JPN
INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", InitHeap); /* HASM: hand-written assembly */
#endif

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", Exec); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", FlushCache); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", _bu_init); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", SystemError); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", OpenEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", CloseEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", TestEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", EnableEvent); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", ChangeTh); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", EnterCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", ExitCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", open); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", read); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", write); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", close); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", format); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", firstfile); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", nextfile); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", Krom2RawAdd); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", ChangeClearPAD); /* HASM: hand-written assembly */

int SetRCnt(int a0, unsigned short a1, int a2) {
    int a3;
    int t;
    int c;
    RCntRegs *p;

    a3 = 0x48;
    t = a0 & 0xFFFF;
    if (t >= 3) {
        return 0;
    }

    p = (RCntRegs *)((t << 4) + (int)rcnt_reg_base);
    c = (unsigned)t < 2;

    p->mode = 0;
    p->target = a1;

    if (c) {
        if (a2 & 0x10) {
            a3 = 0x49;
        }
        if (!(a2 & 0x1)) {
            a3 |= 0x100;
        }
    } else if (t == 2) {
        if (!(a2 & 0x1)) {
            a3 = 0x248;
        }
    }

    if (a2 & 0x1000) {
        a3 |= 0x10;
    }

    ((RCntRegs *)((t << 4) + (int)rcnt_reg_base))->mode = a3;
    return 1;
}

/* Returns the count of root counter spec (0 to 2), or 0 for another. */
int GetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    return *(volatile unsigned short *)((i << 4) + (int)rcnt_reg_base);
}

int StartRCnt(int a0)
{
    int t = a0 & 0xFFFF;
    u32 *p = rcnt_intr_reg_base;
    *(volatile u32 *)&p[1] = p[1] | rcnt_intr_mask_tbl[t];
    return t < 3;
}

int StopRCnt(int idx)
{
    *(volatile u32 *)&rcnt_intr_reg_base[1] &= ~rcnt_intr_mask_tbl[idx & 0xFFFF];
    return 1;
}

/* Zeroes the count of root counter spec; returns 0 for an invalid one. */
int ResetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    *(volatile unsigned short *)((i << 4) + (int)rcnt_reg_base) = 0;
    return 1;
}

void SetInitPadFlag(int value) {
    pad_init_flag = value;
}

int ReadInitPadFlag(void) {
    return pad_init_flag;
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
    pad_init_flag = 1;
}

/* Brackets its setup in a critical section, then hands its four arguments to
   a handler. The pair differ only in which handler that is. */
int InitPAD(char *a, int b, char *c, int d) {
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2((int)a, b, (int)c, d);
    pad_init_flag = 1;
    FELL_OFF(0);
}

int StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    FELL_OFF(0);
}

void StopPAD(void) {
    DesablePAD();
    StopPAD2();
    RemovePatchPad();
}

/* Installs the two handlers in the pad_patch_chain block, registers it with SysDeqIntRP and SysEnqIntRP slot 1, and returns 1. */
int SetPatchPad(void) {
    int *q = &pad_patch_chain_func2;
    int *p = q - 1;
    EnterCriticalSection();
    *q = (int) _Pad1;
    pad_patch_chain_func1 = (int) _IsVSync;
    pad_patch_chain = 0;
    pad_patch_chain_pad = 0;
    SysDeqIntRP(1, p);
    SysEnqIntRP(1, p);
    ExitCriticalSection();
    return 1;
}

int RemovePatchPad(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &pad_patch_chain);
    ExitCriticalSection();
    return 1;
}

/* Clears a halfword of the port block, then spins ten iterations. */
int _Pad1(void) {
    volatile int i;
    int pad[2]; /* FAKE(pad): frame size */

    pad1_port_regs[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int _IsVSync(void) {
    if ((isvsync_intr_regs[1] & 1) == 0 || (isvsync_intr_regs[0] & 1) == 0)
        return 0;
    return 1;
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", InitPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", StartPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", StopPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", PAD_init2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", SysEnqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", SysDeqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", EnablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", DesablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", _patch_pad); /* HASM: hand-written assembly */

void SendPAD(char *a, int b, char *c, int d)
{
    void *p = a;
    int n = b;
    void *q = c;
    int m = d;

    _send_pad(p, n, q, m);
    _SendPAD(p, n, q, m);
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", _SendPAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", _send_pad); /* HASM: hand-written assembly */

/* The instruction _send_pad writes into the kernel's pad code (at two places,
   0x3D8 and 0x4E0 past the function the B0 table's entry 0x5B points at):
   `and $v0, $v0, $s5` and three nops, to the label after it. */
INCLUDE_ASM("asm/usa/dat00/nonmatchings/libapi", send_pad_patch); /* HASM: data in the code, not a function */

int rand(void)
{
    rand_seed = rand_seed * 0x41C64E6D + 0x3039;
    return ((unsigned int)rand_seed >> 16) & 0x7FFF;
}

void srand(unsigned int value) {
    rand_seed = value;
}

u8 *strcat(u8 *dst, u8 *src)
{
    u8 *ret;

    if (dst == 0)
        return 0;
    if (src == 0)
        return 0;
    if (dst + strlen(dst) != src + strlen(src)) {
        ret = dst;
        while (*dst++)
            ;
        dst--;
        while ((*dst++ = *src++))
            ;
        return ret;
    }
    return 0;
}

#if defined(REGION_FRA_GER) || defined(REGION_JAPAN)
/* France, Germany and Japan only. */
char *strcpy(char *dst, char *src)
{
    char *ret;

    if (dst == 0)
        return 0;
    if (src == 0)
        return 0;
    ret = dst;
    while ((*dst++ = *src++))
        ;
    return ret;
}
#endif

/* strlen */
int strlen(char *s) {
    int n = 0;
    if (s == 0) {
        return 0;
    }
    while (*s++) {
        n++;
    }
    return n;
}

