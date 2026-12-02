#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* Builds a two-field record on the stack and hands it over. The frame is
   larger than the two fields need, so the local is wider than it is used. */
void func_80163D5C(int arg) {
    int record[4]; /* FAKE(pad): wider than the two fields used; sizes the frame */

    record[0] = (int)filetab_entry(1, arg);
    record[1] = 1;
    cdld_request_count((PosSource *)record);
}

/* Pad setup: clears the two 25-byte send buffers, registers the receive
   and send buffers with the pad driver, starts it, and clears the per-port
   button and analog state. */
void func_80163D94(void)
{
    int i;
    int j;
    u8 *p;

    for (i = 0; i < 2; i++) {
        p = D_801E9074 + i * 25;
        for (j = 0x18; j >= 0; j--) {
            p[j] = 0;
        }
    }
    InitPAD((int)D_801E9030, 0x22, (int)((u8 *)D_801E9030 + 0x22), 0x22);
    SendPAD(D_801E9074, 7, D_801E9074 + 0x19, 7);
    StartPAD();
    ChangeClearPAD(0);
    D_801EB70C = 0;
    for (i = 0; i < 8; i++) {
        D_801E9020[i] = 0;
        D_801EB650[i] = 0;
        D_801EB670[i] = 0;
        D_801EB700[i] = 0;
        for (j = 3; j >= 0; j--) {
            D_801EB6A8[i][j] = 0;
        }
    }
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void func_80163E98(void) {
    func_8016456C();
}

/* Decodes one port's pad receive buffer: on a good status byte stores the
   controller type, the inverted button word, the newly pressed buttons and
   the previous word, then the analog sticks (types 0x23, 0x53, 0x73) or the
   mouse deltas added to its position (type 0x12); otherwise clears them. */
void func_80163EB8(u16 *p, int i)
{
    u16 w;
    u16 *s;
    u16 t;
    u16 v;
    signed char d[2];

    w = *p;
    s = D_801EB6A8[i];
    p++;
    if ((w & 0xFF) == 0) {
        w >>= 8;
        D_801EB700[i] = w;
        t = ~*p;
        D_801EB670[i] = t;
        D_801EB650[i] = t & ~D_801E9020[i];
        D_801E9020[i] = t;
        p++;
        switch (w) {
        case 0x41:
            break;
        case 0x23:
        case 0x53:
        case 0x73:
            t = p[0];
            v = p[1];
            s[0] = t >> 8;
            s[1] = t & 0xFF;
            s[2] = v >> 8;
            s[3] = v & 0xFF;
            return;
        case 0x12:
            t = p[0];
            d[0] = t >> 8;
            d[1] = t;
            s[0] = d[0];
            s[1] = d[1];
            s[2] += s[0];
            s[3] += s[1];
            return;
        default:
            return;
        }
    } else {
        D_801EB700[i] = 0;
        D_801EB670[i] = 0;
        D_801EB650[i] = 0;
    }
    s[0] = 0;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
}

void func_8016403C(void)
{
    int i;
    u16 *p;
    u32 v;

    i = 0;
    p = D_801E9030;
    v = *p;
    D_801EB70C = 0;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        D_801EB70C = 1;
        p++;
        while (i < 4) {
            func_80163EB8(p, i++);
            p += 4;
        }
    } else {
        func_80163EB8(p, i++);
        p += 4;
        while (i < 4) {
            *p = 0xFFFF;
            func_80163EB8(p, i++);
            p += 4;
        }
    }

    p = D_801E9052;
    v = *p;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        D_801EB70C |= 2;
        p++;
        while (i < 8) {
            func_80163EB8(p, i++);
            p += 4;
        }
    } else {
        func_80163EB8(p, i++);
        p += 4;
        while (i < 8) {
            *p = 0xFFFF;
            func_80163EB8(p, i++);
            p += 4;
        }
    }
}

/* Sets the flag byte of one of the two pad send buffers (D_801E9074 for
   a0 < 4, D_801E908D otherwise) and writes a1 as four little-endian bytes
   at entry a0 (6 bytes each) after it. */
void func_801641C0(int a0, unsigned int a1)
{
    u8 *p;
    u8 *q;
    int i;

    if (a0 < 4) {
        q = D_801E9074;
        p = q;
    } else {
        p = D_801E908D;
    }
    i = 1;
    *p = i;
    i = a0 * 3;
    i <<= 1;
    p++;
    q = (u8 *)(i + (int)p);
    *q++ = a1;
    a1 >>= 8;
    *q++ = a1;
    a1 >>= 8;
    *q = a1;
    a1 >>= 8;
    q[1] = a1;
}
