/* Controller setup and decoding (pad_*); also obj_deactivate_marked, obj_ai_off_2_3 and obj_wake_all. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/flt.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern short pad_buttons_new[8];

/* This file's .bss, 0x800B8BC0-0x800B8C46: its statics, in this order. Each
   buffer is the two ports' (the second's follows the first's with no
   padding between). */
static short pad_buttons_prev[8];
static char pad_recv_buf[2 * 0x22];
static unsigned char pad_send_buf[2][25];

/* This file's uninitialised data: commons, which the linker places. */
unsigned char pad_multitap;

// name?: obj_clear_marked_active (clears the active flag 0x100 of placed objects with 0x20001 set, at the start of the landing; what 0x20001 marks is unknown)
void obj_deactivate_marked(void) {
    unsigned i;
    unsigned n = flt_placement_count;
    for (i = 2; i < n + 1; i++) {
        int *p = (int *)obj_table[i];
        if (p[0] & 0x20001) {
            p[0] &= ~0x100;
        }
    }
}

/* For obj_table entries 2 and 3 with flag 0x100: clears flag 0x200 (awake,
   see obj_wake_all) and byte 0x88 (Actor c88), with which ai_update runs no
   AI for them. Mission 0x18 only (hud_msg), when the player comes near
   object 2. The argument (obj_table[2] at the one call) is not read. */
void obj_ai_off_2_3(int *unused) {
    int i;
    for (i = 2; i < 4; i++) {
        int *p = (int *)obj_table[i];
        if (p[0] & 0x100) {
            p[0] &= ~0x200;
            *((char *)p + 0x88) = 0;
        }
    }
}

/* Sets flag 0x200 on every active (flag 0x100) placed object. 0x200 is the
   awake flag: plr_flight's object loop calls ai_update only for objects
   that have it, ai_update clears it beyond the object's range, and
   flt_main sets it on objects within 0x10000 of the player. Mission 0x18
   only (hud_msg). The argument (obj_table[0] at the one call) is not read. */
void obj_wake_all(int *unused) {
    unsigned i;
    unsigned n = flt_placement_count;
    for (i = 2; i < n + 1; i++) {
        int *p = (int *)obj_table[i];
        if (p[0] & 0x100) {
            p[0] |= 0x200;
        }
    }
}

/* Clears the two send buffers, registers the receive and send buffers with
   the pad driver, starts it, and clears the per-port button and analog state. */
void pad_init(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 24; j >= 0; j--) pad_send_buf[i][j] = 0;
    }
    InitPAD((char *)pad_recv_buf, 0x22, (char *)(pad_recv_buf + 0x22), 0x22);
    SendPAD((char *)pad_send_buf, 7, (char *)pad_send_buf + 0x19, 7);
    StartPAD();
    pad_multitap = 0;
    for (i = 0; i < 8; i++) {
        pad_buttons_prev[i] = 0;
        pad_buttons_new[i] = 0;
        pad_buttons[i] = 0;
        pad_ids[i] = 0;
        for (j = 3; j >= 0; j--) pad_analog[i][j] = 0;
    }
}

/* A wrapper that adds nothing but a frame: calls StopPAD. */
void pad_stop(void) {
    StopPAD();
}

/* Decodes the record at p into the tables for slot idx: a nonzero low byte in
   the first word clears the slot; otherwise its high byte (the command) and
   the complement of the second word are stored, with the bits newly set in
   it, and the command fills the slot's four halfwords (analog types 0x23,
   0x53, 0x73 store the sticks; the mouse, 0x12, adds its signed deltas to a
   position; digital, 0x41, clears them). */
void pad_decode(unsigned short *p, int idx)
{
    unsigned short *q;
    unsigned short *dst;
    unsigned short first;
    unsigned short second;
    unsigned short old;
    int m;
    unsigned short n;
    unsigned short fourth;
    unsigned char c[2];

    first = *p;
    p++;
    dst = (unsigned short *)pad_analog[idx];

    if ((first & 0xFF) == 0) {
        first >>= 8;
        pad_ids[idx] = first;
        second = *p;
        p++;
        m = ~second;
        n = m;
        pad_buttons[idx] = n;
        old = pad_buttons_prev[idx];
        pad_buttons_new[idx] = m & ~old;
        pad_buttons_prev[idx] = n;

        switch (first) {
        case 0x23:
        case 0x53:
        case 0x73:
            n = *p;
            fourth = p[1];
            dst[0] = n >> 8;
            dst[1] = n & 0xFF;
            dst[2] = fourth >> 8;
            dst[3] = fourth & 0xFF;
            break;
        case 0x12:
            n = *p;
            c[0] = n >> 8;
            c[1] = n;
            dst[0] = (signed char)c[0];
            dst[1] = (signed char)c[1];
            dst[2] = dst[2] + dst[0];
            dst[3] = dst[3] + dst[1];
            break;
        case 0x41:
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0;
            dst[3] = 0;
            break;
        }
    } else {
        pad_ids[idx] = 0;
        pad_buttons[idx] = 0;
        pad_buttons_new[idx] = 0;
        dst[0] = 0;
        dst[1] = 0;
        dst[2] = 0;
        dst[3] = 0;
    }
}

/* Decodes both receive buffers into ports 0-7: four ports each when a
   multitap answers (id 0x80, flagged in pad_multitap), else one port and three
   cleared ones. */
void pad_decode_all(void) {
    char *p;
    unsigned short v;
    int i;

    p = pad_recv_buf;
    v = *(unsigned short *)p;
    pad_multitap = 0;
    i = 0;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        pad_multitap = 1;
        p += 2;
        do {
            pad_decode((unsigned short *)p, i++);
            p += 8;
        } while (i < 4);
    } else {
        pad_decode((unsigned short *)p, i++);
        while (i < 4) {
            p += 8;
            *(unsigned short *)p = 0xFFFF;
            pad_decode((unsigned short *)p, i++);
        }
    }

    p = pad_recv_buf + 0x22;
    v = *(unsigned short *)p;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        pad_multitap |= 2;
        if (i < 8) {
            p += 2;
            do {
                pad_decode((unsigned short *)p, i++);
                p += 8;
            } while (i < 8);
        }
    } else {
        pad_decode((unsigned short *)p, i++);
        if (i < 8) {
            p += 8;
            do {
                *(unsigned short *)p = 0xFFFF;
                pad_decode((unsigned short *)p, i++);
                p += 8;
            } while (i < 8);
        }
    }
}

/* Each arm is written out in full; the two are merged into one tail. */
#define F1C4_PUT(buf)       \
    do {                    \
        b = (buf);          \
        t = 1;              \
        *b = t;             \
        t = port * 6;       \
        b++;                \
        q = t + b;          \
        *q++ = v;           \
        v >>= 8;            \
        *q++ = v;           \
        v >>= 8;            \
        *q++ = v;           \
        v >>= 8;            \
        *q = v;             \
    } while (0)

/* Marks one of the two pad_send_buf send buffers (ports below 4 use the first)
   and stores the four actuator (vibration) bytes of v, low first, at
   1 + port * 6. */
void pad_set_act(int port, unsigned int v)
{
    unsigned char *q;
    unsigned char *b;
    int t;

    if (port < 4)
        F1C4_PUT(pad_send_buf[0]);
    else
        F1C4_PUT(pad_send_buf[1]);
}
