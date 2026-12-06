#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* 46A68's .bss, 0x800B8BC0-0x800B8C46: its statics, in this order. Each
   buffer is the two ports' (the second's follows the first's with no
   padding between). */
static short pad_buttons_prev[8];
static char pad_recv_buf[2 * 0x22];
static unsigned char pad_send_buf[2][25];

/* 46A68's uninitialised data: commons, which the linker places. */
unsigned char pad_multitap;

/* Copies of ai_script_leaf, ai_script_next and ai_script_head (441E4): retail
   has them expanded in ai_script_step. */
static inline int lk634(int a, int b) {
    S2D *p = (S2D *)((char *)ai_script_nodes + a * 24);
    int v;
    switch (p->a) {
    case 0: return a;
    case 1:
        if (b >= p->n) v = -1; else v = p->d[b];
        if (v >= 0) return lk634(v, b);
        return -1;
    }
}

static inline int lk6A8(int a, int b) { S2D *p = (S2D *)((char *)ai_script_nodes + a * 24); if (p->a != 1) return -1; b++; { int v; if (b >= p->n) v = -1; else v = p->d[b]; return v; } }

static inline short lk6F4(char *p) { return *(short*)(p+0x98); }

/* Steps the state of slot i of p (states 0-3): follows the event chain from
   the node at p + 0x98, runs the event entry when ai_run_op reports 1,
   and returns 1 when the node at p + 0x98 is negative or the chain has no
   next entry, else 0. */
int ai_script_step(Actor *p, int i)
{
    int v, t;

    switch (p->a[i]) {
    case 0:
        if (lk6F4((char *)p) < 0)
            return 1;
        v = *(int *)((char *)p + 0xA0);
        if (v & 0x10)
            *(int *)((char *)p + 0xA0) = v & ~0x10;
        else
            *(int *)((char *)p + 0xBC) = 0;
        ai_set_state(p, i, 1);
        return 0;
    case 1:
        t = lk634(lk6F4((char *)p), *(int *)((char *)p + 0xBC));
        *(int *)((char *)p + 0xB8) = t;
        ai_set_state(p, i, 2);
        return 0;
    case 2:
        {
        int r = ai_run_op(p, i + 1);
        if (r == 0)
            return 0;
        if (r == 1) {
            S2D *q = (S2D *)((char *)ai_script_nodes + *(int *)((char *)p + 0xB8) * 24);
            t = *(short *)&q->d[0];
            if (t != 0xFF)
                evt_run(t);
        }
        }
        ai_set_state(p, i, 3);
        return 0;
    case 3:
        *(int *)((char *)p + 0xC0) = 0;
        if (lk6A8(lk6F4((char *)p), *(int *)((char *)p + 0xBC)) < 0) {
            ai_set_state(p, i, 0);
            return 1;
        }
        *(int *)((char *)p + 0xBC) = *(int *)((char *)p + 0xBC) + 1;
        ai_set_state(p, i, 1);
        return 0;
    }
    return 0;
}

// name?: obj_clear_marked_active (clears the active flag 0x100 of placed objects with 0x20001 set, at the start of the landing; what 0x20001 marks is unknown)
void obj_deactivate_marked(void) {
    unsigned i;
    unsigned n = flt_placement_count;
    for (i = 2; i < n + 1; i++) {
        int *p = D_800BC790[i];
        if (p[0] & 0x20001) {
            p[0] &= ~0x100;
        }
    }
}

/* For D_800BC790 entries 2 and 3 with flag 0x100: clears flag 0x200 and the byte at +0x88. */
// name?: obj_release_pair (stage 0x18 only; what flag 0x200 means is unknown)
void func_8005ED0C(void) {
    int i;
    for (i = 2; i < 4; i++) {
        int *p = D_800BC790[i];
        if (p[0] & 0x100) {
            p[0] &= ~0x200;
            *((char *)p + 0x88) = 0;
        }
    }
}

/* Sets flag 0x200 on every active (flag 0x100) placed object. */
// name?: obj_hold_all (stage 0x18 only; what flag 0x200 means is unknown)
void func_8005ED58(void) {
    unsigned i;
    unsigned n = flt_placement_count;
    for (i = 2; i < n + 1; i++) {
        int *p = D_800BC790[i];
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
    InitPAD((int)pad_recv_buf, 0x22, (int)(pad_recv_buf + 0x22), 0x22);
    SendPAD(pad_send_buf, 7, (char *)pad_send_buf + 0x19, 7);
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
void pad_decode(char *p, int idx)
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

    first = *(unsigned short *)p;
    p += 2;
    dst = (unsigned short *)pad_analog[idx];

    if ((first & 0xFF) == 0) {
        first >>= 8;
        pad_ids[idx] = first;
        second = *(unsigned short *)p;
        p += 2;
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
            n = *(unsigned short *)p;
            fourth = ((unsigned short *)p)[1];
            dst[0] = n >> 8;
            dst[1] = n & 0xFF;
            dst[2] = fourth >> 8;
            dst[3] = fourth & 0xFF;
            break;
        case 0x12:
            n = *(unsigned short *)p;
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
            pad_decode(p, i++);
            p += 8;
        } while (i < 4);
    } else {
        pad_decode(p, i++);
        while (i < 4) {
            p += 8;
            *(unsigned short *)p = 0xFFFF;
            pad_decode(p, i++);
        }
    }

    p = pad_recv_buf + 0x22;
    v = *(unsigned short *)p;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        pad_multitap |= 2;
        if (i < 8) {
            p += 2;
            do {
                pad_decode(p, i++);
                p += 8;
            } while (i < 8);
        }
    } else {
        pad_decode(p, i++);
        if (i < 8) {
            p += 8;
            do {
                *(unsigned short *)p = 0xFFFF;
                pad_decode(p, i++);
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
