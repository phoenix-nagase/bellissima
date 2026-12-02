#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Copies of func_8005E634, func_8005E6A8 and func_8005E6F4 (441E4): retail
   has them expanded in func_8005EA68. */
static inline int lk634(int a, int b) {
    S2D *p = (S2D *)((char *)D_800B7F08 + a * 24);
    int v;
    switch (p->a) {
    case 0: return a;
    case 1:
        if (b >= p->n) v = -1; else v = p->d[b];
        if (v >= 0) return lk634(v, b);
        return -1;
    }
}

static inline int lk6A8(int a, int b) { S2D *p = (S2D *)((char *)D_800B7F08 + a * 24); if (p->a != 1) return -1; b++; { int v; if (b >= p->n) v = -1; else v = p->d[b]; return v; } }

static inline short lk6F4(char *p) { return *(short*)(p+0x98); }

/* Steps the state of slot i of p (states 0-3): follows the event chain from
   the node at p + 0x98, runs the event entry when func_8005E700 reports 1,
   and returns 1 when the node at p + 0x98 is negative or the chain has no
   next entry, else 0. */
int func_8005EA68(T47C60 *p, int i)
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
        func_80047C60(p, i, 1);
        return 0;
    case 1:
        t = lk634(lk6F4((char *)p), *(int *)((char *)p + 0xBC));
        *(int *)((char *)p + 0xB8) = t;
        func_80047C60(p, i, 2);
        return 0;
    case 2:
        {
        int r = func_8005E700(p, i + 1);
        if (r == 0)
            return 0;
        if (r == 1) {
            S2D *q = (S2D *)((char *)D_800B7F08 + *(int *)((char *)p + 0xB8) * 24);
            t = *(short *)&q->d[0];
            if (t != 0xFF)
                func_8005E1A4(t);
        }
        }
        func_80047C60(p, i, 3);
        return 0;
    case 3:
        *(int *)((char *)p + 0xC0) = 0;
        if (lk6A8(lk6F4((char *)p), *(int *)((char *)p + 0xBC)) < 0) {
            func_80047C60(p, i, 0);
            return 1;
        }
        *(int *)((char *)p + 0xBC) = *(int *)((char *)p + 0xBC) + 1;
        func_80047C60(p, i, 1);
        return 0;
    }
    return 0;
}

void func_8005ECA4(void) {
    unsigned i;
    unsigned n = D_800B80AC;
    for (i = 2; i < n + 1; i++) {
        int *p = D_800BC790[i];
        if (p[0] & 0x20001) {
            p[0] &= ~0x100;
        }
    }
}

/* For D_800BC790 entries 2 and 3 with flag 0x100: clears flag 0x200 and the byte at +0x88. */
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

void func_8005ED58(void) {
    unsigned i;
    unsigned n = D_800B80AC;
    for (i = 2; i < n + 1; i++) {
        int *p = D_800BC790[i];
        if (p[0] & 0x100) {
            p[0] |= 0x200;
        }
    }
}

void func_8005EDB4(void) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 24; j >= 0; j--) D_800B8C14[i][j] = 0;
    }
    InitPAD((int)D_800B8BD0, 0x22, (int)(D_800B8BD0 + 0x22), 0x22);
    SendPAD(D_800B8C14, 7, (char *)D_800B8C14 + 0x19, 7);
    StartPAD();
    D_800B85FC = 0;
    for (i = 0; i < 8; i++) {
        D_800B8BC0[i] = 0;
        D_800BC220[i] = 0;
        D_800BC760[i] = 0;
        D_800B85E8[i] = 0;
        for (j = 3; j >= 0; j--) D_800BCE28[i][j] = 0;
    }
}

/* A wrapper that adds nothing but a frame: calls StopPAD. */
void func_8005EEAC(void) {
    StopPAD();
}

/* Decodes the record at p into the tables for slot idx: a nonzero low byte in
   the first word clears the slot; otherwise its high byte (the command) and
   the complement of the second word are stored, with the bits newly set in
   it, and the command fills the slot's four halfwords (0x12 accumulates a
   signed pair, 0x41 clears them). */
void func_8005EECC(char *p, int idx)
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
    dst = (unsigned short *)D_800BCE28[idx];

    if ((first & 0xFF) == 0) {
        first >>= 8;
        D_800B85E8[idx] = first;
        second = *(unsigned short *)p;
        p += 2;
        m = ~second;
        n = m;
        D_800BC760[idx] = n;
        old = D_800B8BC0[idx];
        D_800BC220[idx] = m & ~old;
        D_800B8BC0[idx] = n;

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
        D_800B85E8[idx] = 0;
        D_800BC760[idx] = 0;
        D_800BC220[idx] = 0;
        dst[0] = 0;
        dst[1] = 0;
        dst[2] = 0;
        dst[3] = 0;
    }
}

void func_8005F050(void) {
    char *p;
    unsigned short v;
    int i;

    p = D_800B8BD0;
    v = *(unsigned short *)p;
    D_800B85FC = 0;
    i = 0;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        D_800B85FC = 1;
        p += 2;
        do {
            func_8005EECC(p, i++);
            p += 8;
        } while (i < 4);
    } else {
        func_8005EECC(p, i++);
        while (i < 4) {
            p += 8;
            *(unsigned short *)p = 0xFFFF;
            func_8005EECC(p, i++);
        }
    }

    p = D_800B8BF2;
    v = *(unsigned short *)p;

    if ((v & 0xFF) == 0 && (v >> 8) == 0x80) {
        D_800B85FC |= 2;
        if (i < 8) {
            p += 2;
            do {
                func_8005EECC(p, i++);
                p += 8;
            } while (i < 8);
        }
    } else {
        func_8005EECC(p, i++);
        if (i < 8) {
            p += 8;
            do {
                *(unsigned short *)p = 0xFFFF;
                func_8005EECC(p, i++);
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

/* Marks one of the two D_800B8C14 send buffers (ports below 4 use the first)
   and stores the four bytes of v, low first, at 1 + port * 6. */
void func_8005F1C4(int port, unsigned int v)
{
    unsigned char *q;
    unsigned char *b;
    int t;

    if (port < 4)
        F1C4_PUT(D_800B8C14[0]);
    else
        F1C4_PUT(D_800B8C14[1]);
}
