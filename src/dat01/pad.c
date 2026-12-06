#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* pad's .bss, 0x801E9020-0x801E90A8: its statics, in this order. The two
   ports' buffers are one object each: the second port's follows the first's
   with no padding between. */
static u16 pad_buttons_prev[8];
static u16 pad_recv_buf[2][0x22 / 2];
static u8 pad_send_buf[2][25];

/* pad's uninitialised data: commons, which the linker places. */
u16 pad_analog[8][4];
u8 pad_ids[8];
u8 pad_multitap;

/* Builds a two-field record on the stack and hands it over. The frame is
   larger than the two fields need, so the local is wider than it is used.
   It is cdld_request_count's frame count for entry arg of file table 1,
   discarded; the same function is in the other two programs. */
// name?: cdld_file_frames (the result is discarded and nothing calls it; purpose unknown)
void cdld_file_frames(int arg) {
    int record[4]; /* FAKE(pad): wider than the two fields used; sizes the frame */

    record[0] = (intptr_t)filetab_entry(1, arg);
    record[1] = 1;
    cdld_request_count((CdldRequest *)record);
}

/* Pad setup: clears the two 25-byte send buffers, registers the receive
   and send buffers with the pad driver, starts it, and clears the per-port
   button and analog state. */
void pad_init(void)
{
    int i;
    int j;
    u8 *p;

    for (i = 0; i < 2; i++) {
        p = pad_send_buf[0] + i * 25;
        for (j = 0x18; j >= 0; j--) {
            p[j] = 0;
        }
    }
    InitPAD((char *)pad_recv_buf[0], 0x22, (char *)pad_recv_buf[1], 0x22);
    SendPAD((char *)pad_send_buf[0], 7, (char *)pad_send_buf[1], 7);
    StartPAD();
    ChangeClearPAD(0);
    pad_multitap = 0;
    for (i = 0; i < 8; i++) {
        pad_buttons_prev[i] = 0;
        pad_buttons_new[i] = 0;
        pad_buttons[i] = 0;
        pad_ids[i] = 0;
        for (j = 3; j >= 0; j--) {
            pad_analog[i][j] = 0;
        }
    }
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void pad_stop(void) {
    StopPAD();
}

/* Decodes one port's pad receive buffer: on a good status byte stores the
   controller type, the inverted button word, the newly pressed buttons and
   the previous word, then the analog sticks (types 0x23, 0x53, 0x73) or the
   mouse deltas added to its position (type 0x12); otherwise clears them. */
void pad_decode(u16 *p, int i)
{
    u16 w;
    u16 *s;
    u16 t;
    u16 v;
    signed char d[2];

    w = *p;
    s = pad_analog[i];
    p++;
    if ((w & 0xFF) == 0) {
        w >>= 8;
        pad_ids[i] = w;
        t = ~*p;
        pad_buttons[i] = t;
        pad_buttons_new[i] = t & ~pad_buttons_prev[i];
        pad_buttons_prev[i] = t;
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
        pad_ids[i] = 0;
        pad_buttons[i] = 0;
        pad_buttons_new[i] = 0;
    }
    s[0] = 0;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
}

void pad_decode_all(void)
{
    int i;
    u16 *p;
    u32 v;

    i = 0;
    p = pad_recv_buf[0];
    v = *p;
    pad_multitap = 0;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        pad_multitap = 1;
        p++;
        while (i < 4) {
            pad_decode(p, i++);
            p += 4;
        }
    } else {
        pad_decode(p, i++);
        p += 4;
        while (i < 4) {
            *p = 0xFFFF;
            pad_decode(p, i++);
            p += 4;
        }
    }

    p = pad_recv_buf[1];
    v = *p;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        pad_multitap |= 2;
        p++;
        while (i < 8) {
            pad_decode(p, i++);
            p += 4;
        }
    } else {
        pad_decode(p, i++);
        p += 4;
        while (i < 8) {
            *p = 0xFFFF;
            pad_decode(p, i++);
            p += 4;
        }
    }
}

/* Sets the flag byte of one of the two pad send buffers (pad_send_buf for
   a0 < 4, pad_send_buf2 otherwise) and writes a1 as four little-endian bytes
   at entry a0 (6 bytes each) after it. */
void pad_set_act(int a0, unsigned int a1)
{
    u8 *p;
    u8 *q;
    intptr_t i;

    if (a0 < 4) {
        q = pad_send_buf[0];
        p = q;
    } else {
        p = pad_send_buf[1];
    }
    i = 1;
    *p = i;
    i = a0 * 3;
    i <<= 1;
    p++;
    q = (u8 *)(i + (intptr_t)p);
    *q++ = a1;
    a1 >>= 8;
    *q++ = a1;
    a1 >>= 8;
    *q = a1;
    a1 >>= 8;
    q[1] = a1;
}
