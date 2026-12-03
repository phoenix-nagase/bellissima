#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", InitHeap); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", Exec); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", FlushCache); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", SystemError); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", ChangeTh); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", EnterCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", ChangeClearPAD); /* HASM: hand-written assembly */

int SetRCnt(int a0, short a1, int a2) {
    int a3;
    int t;
    int c;
    RCntRegs *p;

    a3 = 0x48;
    t = a0 & 0xFFFF;
    if (t >= 3) {
        return 0;
    }

    p = (RCntRegs *)((t << 4) + (int)D_8016F950);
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

    ((RCntRegs *)((t << 4) + (int)D_8016F950))->mode = a3;
    return 1;
}

/* Returns the count of root counter spec (0 to 2), or 0 for another. */
int GetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    return *(volatile unsigned short *)((i << 4) + (int)D_8016F950);
}

/* Sets the mask bit of root counter a0 (0 to 2 are valid) in the interrupt
   mask register; returns whether a0 is below 3. */
int StartRCnt(int a0)
{
    int t = a0 & 0xFFFF;
    u32 *p = D_8016F94C;
    *(volatile u32 *)&p[1] = p[1] | D_8016F954[t];
    return t < 3;
}

/* Clears the mask bit of root counter idx in the interrupt mask register. */
int StopRCnt(unsigned int idx)
{
    *(volatile u32 *)&D_8016F94C[1] &= ~D_8016F954[idx & 0xFFFF];
    return 1;
}

/* Zeroes the count of root counter spec; returns 0 for an invalid one. */
int ResetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    *(volatile unsigned short *)((i << 4) + (int)D_8016F950) = 0;
    return 1;
}

void SetInitPadFlag(int value) {
    D_8016F964 = value;
}

int ReadInitPadFlag(void) {
    return D_8016F964;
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
    D_8016F964 = 1;
}

/* Brackets its setup in a critical section, then hands its four arguments to
   a handler. The pair differ only in which handler that is. */
void InitPAD(int a, int b, int c, int d) {
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(a, b, c, d);
    D_8016F964 = 1;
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

/* Installs the two handlers in the D_801E90A8 block, registers it with SysDeqIntRP and SysEnqIntRP slot 1, and returns 1. */
int SetPatchPad(void) {
    int *q = &D_801E90AC;
    int *p = q - 1;
    EnterCriticalSection();
    *q = (int) _Pad1;
    D_801E90B0 = (int) _IsVSync;
    D_801E90A8 = 0;
    D_801E90B4 = 0;
    SysDeqIntRP(1, p);
    SysEnqIntRP(1, p);
    ExitCriticalSection();
    return 1;
}

int RemovePatchPad(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_801E90A8);
    ExitCriticalSection();
    return 1;
}

/* Clears a halfword of the port block, then spins ten iterations. */
int _Pad1(void) {
    volatile int i;
    int pad[2]; /* FAKE(pad): frame size */

    D_8016F968[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int _IsVSync(void) {
    volatile unsigned int *p = D_8016F96C;

    if (p[1] & 1) {
        if (p[0] & 1)
            goto pending; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; both-tests-return and r-variable forms become a store-flag) */
    }
    return 0;
pending:
    return 1;
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", InitPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", StartPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", StopPAD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", PAD_init2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", ExitCriticalSection); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", SysEnqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", SysDeqIntRP); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", EnablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", DesablePAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", _patch_pad); /* HASM: hand-written assembly */

/* Runs _send_pad, then _SendPAD with the same four arguments. */
void SendPAD(void *a, int b, void *c, int d)
{
    void *p = a;
    int n = b;
    void *q = c;
    int m = d;

    _send_pad(p, n, q, m);
    _SendPAD(p, n, q, m);
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", _SendPAD); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", _send_pad); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/421C", func_80164900); /* HASM: data in the code, not a function */
