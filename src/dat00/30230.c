#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Clears the state shorts below depth d, the second set at 0xE4 and the three
   words at 0x114. */
#define RESET(d) { int j; for (j = (d) + 1; j < 6; j++) self->h[j] = 0; \
    for (j = 3; j >= 0; j--) self->h4[j] = 0; \
    self->f114 = 0; self->f118 = 0; self->f11C = 0; }

/* RESET for a function that takes an Actor. */
#define RESETA(d) { int j; for (j = (d) + 1; j < 6; j++) self->a[j] = 0; \
    for (j = 3; j >= 0; j--) self->st[j] = 0; \
    self->f114 = 0; self->f118 = 0; self->f11C = 0; }

/* Steps an actor through its start-up states (the short at 0xA8): state 0
   does the one-time setup, then each of states 1 to 3 runs the step its
   8-byte entry in D_800B817C names and moves on once that step reports done.
   Returns 1 when all are done, 0 while waiting. */
int func_80048230(Actor *self)
{
    int r = 1;
    int i = 0;
    unsigned char *e = (unsigned char *)D_800B817C + self->s9C * 8;
    S58 *t;
    int a, b;

    switch (self->a[i]) {
    case 0:
        t = (S58 *)D_800B7F24 + self->s8C;
        if (t->f[1] >= 0)
            func_8005AD9C((char *)self);
        func_8005C718(self);
        if (D_800B86DC >= 0 && t->f[3] == D_800B86DC
            && ((S58 *)D_800B7F24)->f[1] != self->s8C) {
            func_8003641C(0x20);
        } else if ((self->flags & 0x22000) == 0x22000 && self->c8B != 5) {
            if (self->flags & 1) {
                if (self->s90 >= 5) {
                    b = 0x10;
                    a = 6;
                } else {
                    Three x = *(Three *)D_800184E4;
                    Three y = *(Three *)D_800184F0;
                    short k = self->s8C % 3;
                    b = x.v[k];
                    a = y.v[k];
                }
            } else {
                int c[4];
                c[0] = 0x10;
                c[1] = 0x11;
                c[2] = 6;
                c[3] = 6;
                b = c[self->s8C & 1];
                a = c[(self->s8C & 1) + 2];
            }
            func_80036170(a);
            func_80036190(b);
        }
        if (self->s8C == D_800B86DC)
            func_8003641C(0x22);
        if (self->s8C == D_800B86FC && (D_800B820C & 1)) {
            *(int *)(D_800B71A8 + 0x58) |= 1;
            if (D_800B8690 == 0x1F)
                D_800BC8BC[0] = 0;
        }
        if (self->s96 >= 0)
            func_8005E1A4(self->s96);
        { int s = 1;
        self->flags &= ~0x890;
        self->a[i] = s; }
        RESETA(i);
    case 1:
        switch (e[0]) {
        case 1:
            r = func_80053E40(self, e[1]);
            break;
        case 2:
            r = func_80053B18(self, e[1]);
            break;
        case 3:
            r = func_80053868(self, e[1]);
            break;
        case 4:
            r = func_800535A0(self, e[1]);
            break;
        }
        if (r == 0)
            break;
        if (e[3] != 0xFF && self->f4 != e[3]) {
            self->f4 = e[3];
            self->fA0 |= 8;
        }
        { int s = 2;
        self->flags |= 0x100000;
        self->a[i] = s; }
        RESETA(i);
    case 2:
        switch (e[2]) {
        case 1:
            switch (self->c8B) {
            case 1:
                r = func_80047F14(self, 1);
                break;
            case 2:
            case 3:
            case 4:
                r = func_80048040(self, 1);
                break;
            case 5:
                r = func_80052D58(self);
                break;
            default:
                r = func_80051084(self, 0);
                break;
            }
            break;
        case 2:
            r = func_80053080(self);
            break;
        }
        if (r == 0)
            break;
        self->c88 = 3;
        { int s = 3;
        self->flags |= 0x4000000;
        self->a[i] = s; }
        RESETA(i);
    case 3:
        if (e[4] != 0)
            r = func_80053330((char *)self, *(unsigned short *)(e + 6), e[5], e[4]);
        if (r == 0)
            break;
        { int s = 4;
        self->a[i] = s; }
        RESETA(i);
    case 4:
        if (r == 0)
            break;
        if (self->fA0 & 8)
            break;
        if (self->flags & 0x200000)
            self->fB4 = D_800B84E0;
        else
            self->fB4 = 0x7FFFFFFF;
        self->flags &= ~0x300;
        return 1;
    }
    if (self->f154 != 0 && D_800B84D4 == 0) {
        if (--self->f154 <= 0)
            self->flags |= 0x4000000;
    }
    return 0;
}

/* Inserts the actor into the sorted tables D_800BCEC8 and D_800BCE88, keyed
   by the word at +0x54 of its D_800B7F24 record, when it is within range. */
int func_800488E8(Actor *p, int a)
{
    char *e;
    int f;
    int s0;
    char *b;
    int found;
    int i;

    e = D_800B7F24 + *(short *)((char *)p + 0x8C) * 88;
    f = *(int *)e;
    f &= 4;
    *(int *)e = f;
    if (f == 0)
        return;

    s0 = *(int *)(e + 0x54);
    b = (char *)D_800BC790[0];
    found = 0;

    if (s0 <= 0) {
        if ((a & 2) && s0 > D_800B8048) {
            int d = *(int *)(e + 0x44);
            if (d < 0)
                d = -d;
            if (d < 0x200) {
                d = *(int *)(e + 0x48);
                if (d < 0)
                    d = -d;
                if (d >= 0x601) {
                    d = func_8005AE78((int *)((char *)p + 0x34), (int *)(b + 0x34));
                    if (d < 0)
                        d = -d;
                    if (d < 0x271) {
                        D_800B826C = *(short *)((char *)p + 0x8C);
                        D_800B8048 = s0;
                        found = 1;
                    }
                }
            }
        }
    } else {
        if (a & 1) {
            int d = *(int *)(e + 0x44);
            if (d < 0)
                d = -d;
            if (d < 0x1B0) {
                d = *(int *)(e + 0x48);
                if (d < 0)
                    d = -d;
                if (d < 0x1B0) {
                    d = func_8005AE78((int *)((char *)p + 0x34), (int *)(b + 0x34));
                    if (d < 0)
                        d = -d;
                    if (d < 0x3C7) {
                        int k = 0;
                        if (found < D_800B8284) {
                            for (; k < D_800B8284; k++) {
                                if (s0 < D_800BC8F0[k]) {
                                    int j;
                                    for (j = D_800B8284 - 1; j > k; j--)
                                        D_800BCEC8[j] = D_800BCEC8[j - 1];
                                    D_800BCEC8[k] = *(short *)((char *)p + 0x8C);
                                    D_800BC8F0[k] = s0;
                                    found = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (found == 0 && (a & 1)) {
        int av;
        for (i = 0; i < D_800B8284; i++) {
            av = abs(s0);
            if (av < D_800BC770[i]) {
                int j;
                for (j = D_800B8284 - 1; j > i; j--)
                    D_800BCE88[j] = D_800BCE88[j - 1];
                D_800BCE88[i] = *(short *)((char *)p + 0x8C);
                D_800BC770[i] = av;
                break;
            }
        }
    }
}

/* Picks the actor's next top-level state from func_80059B70's target and
   func_8005A148: 3 or 2 (with fB4 from its D_800B8208 entry and
   func_8005ACD4), or 7 with no target. Returns 0 if the actor is already in
   that state, otherwise enters it and returns 1. */
int func_80048BCC(Actor *self)
{
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->s92 * 28);
    int r;
    int st;

    if ((unsigned short)(self->a[0] - 2) < 2)
        func_8005AD9C((char *)self);

    if (self->flags & 0x10000) {
        r = func_80059B70(self, 0xEA60, 1, 0x40000);
    } else {
        if (func_8005A0F8((char *)self) != 0)
            r = 0;
        else
            r = func_80059B70(self, 0xEA60, 1, 0);
    }

    if (r < 0 || (self->flags & 0x40000))
        st = 2;
    else
        st = func_8005A148(self, r);

    if (!(self->flags & 0x10000) && self->fA0 < 0)
        st = 2;

    switch (st) {
    case 0: {
        int s;
        self->fB4 = tbl[11];
        func_8005ACD4((char *)self, r);
        s = 3;
        if (self->a[0] == s)
            return 0;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    case 1: {
        int s;
        self->fB4 = tbl[12];
        func_8005ACD4((char *)self, r);
        s = 2;
        if (self->a[0] == s)
            return 0;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    case 2: {
        int s = 7;
        self->fB4 = 0x5A;
        if (self->a[0] == s)
            return 0;
        self->c8A = 1;
        self->f108 = 0x1000;
        self->a[0] = s;
        RESETA(0);
        break;
    }
    }
    return 1;
}

/* Steps an actor's top-level state (the short at 0xA8): func_80059D74's result
   selects state 5 or 6, states 2, 3, 4 and 6 with a negative 0xA0 enter 7, a
   count at 0xC8 past the type's limit enters 4, and each of states 1 to 7 hands
   over to func_80048BCC when its step reports done. */
void func_80048E3C(Actor *self)
{
    int i = 0;
    S58 *t = (S58 *)D_800B7F24 + self->s8C;
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->s92 * 28);
    int f = t->f[1];
    int r;

    if (self->fA0 & 1)
        goto dec; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    if (self->a[0] != 0 && self->fA0 >= 0) {
        switch (func_80059D74((char *)self)) {
        case 0: {
            int s = 5;
            if (self->a[0] == s)
                break;
            if ((unsigned short)(self->a[0] - 2) < 2)
                func_8005AD9C((char *)self);
            self->f20 = -1;
            self->a[0] = s;
            RESETA(0);
            break;
        }
        case 1:
            break;
        case 2: {
            int s = 6;
            if (self->a[0] == s)
                break;
            if (self->a[0] == 4)
                break;
            if (!(self->flags & 0x20000))
                break;
            if (func_8005B614((char *)self) > tbl[0]) {
                int v;
                if ((unsigned short)(self->a[0] - 2) < 2)
                    func_8005AD9C((char *)self);
                self->f20 = -1;
                v = tbl[1];
                self->a[0] = s;
                self->fB4 = v;
                RESETA(0);
            }
            break;
        }
        }
    }
    if (((unsigned short)(self->a[i] - 2) < 2 || self->a[i] == 4 || self->a[i] == 6)
        && self->fA0 < 0) {
        if ((unsigned short)(self->a[i] - 2) < 2)
            func_8005AD9C((char *)self);
        self->f20 = -1;
        self->fB4 = 0x5A;
        self->c8A = 1;
        self->f108 = 0x1000;
        self->a[0] = 7;
        RESETA(0);
        goto dec;
    }
    if (self->flags & 0x20000) {
        unsigned short st = self->a[i];
        if ((unsigned short)(st - 4) >= 2 && st != 0 && !(self->fA0 & 0x40000000)) {
            if (func_8005A2AC(self) >= 0) {
                if (++self->fC8 > tbl[3]) {
                    if ((unsigned short)(self->a[i] - 2) < 2)
                        func_8005AD9C((char *)self);
                    self->f20 = -1;
                    self->fB4 = tbl[4];
                    self->a[i] = 4;
                    RESETA(i);
                }
            } else {
                self->fC8 = 0;
            }
        }
    }
dec:
    if (self->fB4 != 0)
        self->fB4--;
    switch (self->a[i]) {
    case 0:
        { int s = 1; self->a[i] = s; }
        RESETA(i);
        break;
    case 1:
        goto next;
    case 3:
        r = func_8005A9E0((char *)self);
        if (r == 0 || (D_800B84E0 & 0xF) == 0)
            r = func_8005AAC0((S8005AAC0 *)((char *)self), 1);
        if (r != 0 && self->fD4 != 0)
            self->fD4--;
        func_8005D940((char *)self, i + 1, f);
        if (self->fB4 % 10 == 0)
            func_8005AFA8((char *)self, 10, 1);
        if (self->fA0 & 1)
            break;
        if (self->fB4 == 0)
            goto next;
        if (func_80059B2C(f) == 0)
            goto next;
        if (f != 0)
            break;
        if (func_8005A0F8((char *)self) == 1)
            break;
        goto next;
    case 2:
        func_8005D940((char *)self, i + 1, f);
        func_8005A9E0((char *)self);
        if (self->fB4 % 20 == 0)
            func_8005AFA8((char *)self, 20, 1);
        if (self->fA0 & 1)
            break;
        if (self->fB4 == 0)
            goto next;
        if (func_80059B2C(f) == 0)
            goto next;
        if (func_8005AC88((char *)self) != 0)
            goto next;
        if (f != 0)
            break;
        if (func_8005A0F8((char *)self) == 1)
            goto next;
        break;
    case 4:
        func_8005CFEC((char *)self, i + 1);
        if (self->fA0 & 1)
            break;
        if (self->fB4 != 0) {
            if (!(self->flags & 0x20000))
                break;
            if (t->f[3] != 0)
                break;
            if (func_8005A0F8((char *)self) == 0)
                break;
            if (t->f[21] <= 0)
                break;
        }
        self->fC8 = 0;
        goto next;
    case 6:
        func_8005D3FC((char *)self, i + 1, 0);
        if (self->fB4 != 0)
            break;
    chk:
        if (self->fA0 & 1)
            break;
        goto next;
    case 5:
        if (func_8005D3FC((char *)self, i + 1, 1) == 0)
            break;
        goto chk;
    case 7:
        func_8005406C((char *)self, (int)((char *)self + 0xF8));
        if (self->fA0 & 1)
            break;
        if (self->fB4 != 0) {
            if (!(self->flags & 0x20000))
                break;
            if (func_8005A0F8((char *)self) == 0)
                break;
        }
    next:
        func_80048BCC(self);
        break;
    }
}

/* Steps the actor's top-level state (the short at 0xA8): func_80059D74's result
   selects state 5 or 6, state 6 with a negative 0xA0 enters 7, the timer at
   0xB4 counts down, and each state resets itself and the deeper state shorts
   when its condition is met. */
void func_800495DC(Unk800495DC *self)
{
    u16 *tbl;
    int i = 0;

    tbl = (u16 *)(D_800B8208 + self->f92 * 28);

    if (self->h[0] != 0) {
        switch (func_80059D74((char *)self)) {
        case 0: {
            int s = 5;
            if (self->h[0] != s) {
                self->f20 = -1;
                self->h[0] = s;
                RESET(0);
            }
            break;
        }
        case 1:
            break;
        case 2: {
            int s = 6;
            if (self->h[0] == s) goto state6; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; break instead differs (the h[i] == 6 test is not threaded) */
            if (self->fA0 < 0) break;
            if (!(self->flags & 0x20000)) break;
            if (func_8005B614((char *)self) > tbl[0]) {
                int t = tbl[1];
                self->f20 = -1;
                self->h[0] = s;
                self->fB4 = t;
                RESET(0);
            }
            break;
        }
        }
    }

    if (self->h[i] == 6) {
state6:
        if (self->fA0 < 0) {
            self->f20 = -1;
            self->fB4 = 0x5A;
            self->f8A = 1;
            self->f108 = 0x1000;
            self->h[0] = 7;
            RESET(0);
        }
    }

    if (self->fB4 != 0)
        self->fB4 = self->fB4 - 1;

    switch (self->h[i]) {
    case 0:
        self->fB4 = 0x5A;
        self->f8A = 1;
        self->f108 = 0x1000;
        self->h[i] = 7;
        RESET(i);
        break;
    case 6:
        func_8005D3FC((char *)self, i + 1, 0);
        if (self->fB4 != 0) break;
        if (self->fA0 & 1) break;
        self->h[i] = 0;
        RESET(i);
        break;
    case 5:
        if (func_8005D3FC((char *)self, i + 1, 1) == 0) break;
        if (self->fA0 & 1) break;
        self->h[i] = 0;
        RESET(i);
        break;
    case 7:
        func_8005406C((char *)self, (int)((char *)self + 0xF8));
        if (self->fB4 != 0) break;
        self->h[i] = 0;
        RESET(i);
        break;
    }
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_800543B8 untouched, in the same register. */
void func_80049A24(int pad) {
    func_800543B8(pad);
}

/* State machine of an actor (states in self->a[]); the constant 4 is a
   block local at each a[i] = 4 store, and the last one sits in
   do { } while (0), which gives i the register order of the original. */
int func_80049A44(Actor *self)
{
    int i = 0;
    S58 *t = (S58 *)D_800B7F24 + self->s8C;
    int f = t->f[1];
    unsigned short *tbl = (unsigned short *)(D_800B8208 + self->s92 * 28);

    if (self->fA0 & 1)
        goto dec; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    if (self->a[0] != 0) {
        switch (func_80059D74((char *)self)) {
        case 0: {
            int s = 2;
            if (self->a[0] == s)
                break;
            if (f >= 0) {
                func_8005AD9C((char *)self);
                f = -1;
            }
            self->f20 = -1;
            self->a[0] = s;
            self->fA0 |= 0x10;
            RESETA(0);
            break;
        }
        case 1:
            break;
        case 2: {
            int s = 3;
            if (self->a[0] == s)
                goto state3;
            if (self->a[0] == 1)
                break;
            if (self->fA0 < 0)
                break;
            if (!(self->flags & 0x20000))
                break;
            if (func_8005B614((char *)self) > tbl[0]) {
                if (f >= 0) {
                    func_8005AD9C((char *)self);
                    f = -1;
                }
                self->f20 = -1;
                self->fB4 = tbl[1];
                self->a[0] = s;
                self->fA0 |= 0x10;
                RESETA(0);
            }
            break;
        }
        }
    }
    if (self->a[i] == 3 || self->a[i] == 1) {
state3:
        if (self->fA0 < 0) {
            if (f >= 0)
                func_8005AD9C((char *)self);
            self->f20 = -1;
            self->c8A = 1;
            self->f108 = 0x1000;
            self->fB4 = 0;
            self->fC0 = 0;
            self->a[0] = 4;
            RESETA(0);
            goto dec;
        }
    }
    if (self->flags & 0x20000) {
        int c = self->c8B;
        if (c == 1) {
        unsigned short st = self->a[i];
        if ((unsigned short)(st - 1) >= 2 && st != 0 && !(self->fA0 & 0x40000000)) {
            if (func_8005A2AC(self) >= 0) {
                if (++self->fC8 > tbl[3]) {
                if (f >= 0)
                    func_8005AD9C((char *)self);
                self->f20 = -1;
                self->fB4 = tbl[4];
                self->fA0 |= 0x10;
                self->a[i] = c;
                RESETA(i);
                }
            } else {
                self->fC8 = 0;
            }
        }
        }
    }
dec:
    if (self->fB4 != 0)
        self->fB4--;
    switch (self->a[i]) {
    case 0:
        self->fC0 = 0;
        { int s4 = 4; self->a[i] = s4; }
        RESETA(i);
        break;
    case 1: {
        int k = i + 1;
        func_8005CFEC((char *)self, k);
        if (self->fA0 & 1)
            return 0;
        if (self->fB4 != 0) {
            if (!(self->flags & 0x20000))
                return 0;
            if (t->f[3] != 0)
                return 0;
            if (func_8005A0F8((char *)self) == 0)
                return 0;
            if (t->f[21] <= 0)
                return 0;
        }
        self->fC8 = 0;
        { int four = 4; self->a[i] = four; }
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->f114 = 0; self->f118 = 0; self->f11C = 0; }
        break;
    }
    case 3: {
        int k = i + 1;
        int r = func_8005D3FC((char *)self, k, 0);
        if (self->fA0 & 1)
            break;
        if (self->fB4 != 0 && r == 0)
            return 0;
        { int four = 4; self->a[i] = four; }
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->f114 = 0; self->f118 = 0; self->f11C = 0; }
        break;
    }
    case 2: {
        int k = i + 1;
        if (func_8005D3FC((char *)self, k, 1) == 0)
            return 0;
        if (self->fA0 & 1)
            return 0;
        do { int four = 4; self->a[i] = four; } while (0); /* FAKE(block): the last constant 4 store sits in this do-while (0), which gives i the register order of the original */
        { int j; for (j = k; j < 6; j++) self->a[j] = 0;
    for (j = 3; j >= 0; j--) self->st[j] = 0;
    self->f114 = 0; self->f118 = 0; self->f11C = 0; }
        break;
    }
    case 4:
        self->fC0++;
        return func_8005EA68((T47C60 *)self, 1);
    }
    return 0;
}

int func_8004A10C(Actor *p, int r) {
    switch (*(unsigned char *)((char *)p + 0x8B)) {
    case 1:
        if (p->flags & 0x20000) {
            S58 *e = (S58 *)D_800B7F24 + *(short *)((char *)p + 0x8C);
            if (e->f[1] == 0) {
                func_800488E8(p, 3);
            } else {
                func_800488E8(p, 2);
            }
        }
        r = func_80049A44(p);
        break;
    case 3:
    case 4:
        if (*(unsigned char *)((char *)p + 0x8B) == 4) {
            V16 v = *(V16 *)D_800184FC;
            v.w[0] += (D_800B84E0 + *(short *)((char *)p + 0x8C)) % 6 < 3 ? 0x96 : -0x96;
            func_8005A6B0(p, &v);
        } else {
            V16 v = *(V16 *)D_800184FC;
            func_8005A6B0(p, &v);
        }
        r = func_80049A44(p);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
        r = func_80049A44(p);
        break;
    }
    return r;
}

/* Per-frame update of an actor: sets bits 30 and 31 of 0xA0 when its position
   leaves two boxes, puts it in mode 1 (the byte at 0x89) with its states
   cleared when the word at 0x18 is not positive or y >> 11 exceeds 0x4E20,
   runs the step of its mode and of its kind (0x8B), then applies the
   position and heading updates that the bits of 0xA0 request. */
void func_8004A2AC(void *arg)
{
    Actor *self = arg;
    int x, y, z, w, s, k;

    func_80060690(&self->vx);
    x = self->vx >> 11;
    z = self->vz >> 11;
    y = self->vy >> 11;
    w = self->f1C >> 11;
    if ((unsigned)(x + 0x66666) > 0xCCCCC || (unsigned)(z + 0x66666) > 0xCCCCC
        || (unsigned)(y + 0x88B8) >= 0x7725 || w - 0xBB8 < y) {
        self->fA0 |= 0x40000000;
        if ((unsigned)(x + 0x70A3D) > 0xE147A || (unsigned)(z + 0x70A3D) > 0xE147A
            || (unsigned)(y + 0x9C40) > 0x8E30 || w < y)
            self->fA0 |= 0x80000000;
    }

    k = 1;
    if (self->c89 != k) {
        if (self->f18 <= 0 || y > 0x4E20) {
            self->c89 = k;
            RESETA(-1);
        } else if ((self->flags & 0x2000) && self->c8B < 5) {
            int pos[3];
            pos[0] = self->vx + ((rand() / 512 % 64 - 32) << 11);
            pos[1] = self->vy + ((rand() / 512 % 64 - 32) << 11);
            pos[2] = self->vz + ((rand() / 512 % 64 - 32) << 11);
            func_80031C9C(pos, 0, 0, 0x50000118);
        } else if (self->flags & 0x1000) {
            if (self->s8C == D_800B86DC)
                func_8003641C(0x21);
            func_80050B44((int *)self);
        }
    }

    switch (self->c89) {
    case 0:
        if (self->s98 < 0) {
            self->c89 = 2;
            RESETA(-1);
        } else {
            self->c89 = 3;
            RESETA(-1);
        }
        break;
    case 1:
        func_80048230(self);
        break;
    case 2:
        switch (self->c8B) {
        case 1:
            if (self->flags & 0x20000)
                func_800488E8(self, 3);
            func_80048E3C(self);
            break;
        case 3:
        case 4:
            if (self->c8B == 4) {
                V16 v = *(V16 *)D_800184FC;
                v.w[0] += (D_800B84E0 + self->s8C) % 6 < 3 ? 0x96 : -0x96;
                func_8005A6B0(self, &v);
            } else {
                V16 v = *(V16 *)D_800184FC;
                func_8005A6B0(self, &v);
            }
        case 2:
            func_800495DC((Unk800495DC *)self);
            break;
        case 5:
            func_8004AF00(self);
            func_800543B8((int)self);
            break;
        }
        break;
    case 3:
        s = 2;
        /* PROTO: called with the actor alone; its second parameter is unset. */
        if (((int (*)(Actor *))func_8004A10C)(self) != 0) {
            self->c89 = s;
            RESETA(-1);
        }
        break;
    }

    func_8005B7C0(self);
    if (self->fA0 & 0x80000) {
        V16 save;
        func_800602DC((int *)self + 0x68 / 4, (int *)self + 0x78 / 4);
        save = *(V16 *)&self->f34;
        *(V16 *)&self->f34 = *(V16 *)((int *)self + 0x68 / 4);
        func_8006059C(&self->vx);
        *(V16 *)&self->f34 = save;
        func_800602DC(&self->f34, &self->f44);
        self->fA4 = 0;
        self->fA0 = (self->fA0 | 2) & ~0x70000;
    } else {
        self->fA0 &= ~2;
    }

    if (self->fA0 & 0x40000) {
        self->f38 += self->fA4;
        if (self->f38 < -0x800)
            self->f38 += 0x1000;
        else if (self->f38 >= 0x800)
            self->f38 -= 0x1000;
    } else if (D_800B84E0 & 1) {
        int v = self->fA4;
        if (v != 0) {
            if (v < 0)
                v++;
            else
                v--;
            self->fA4 = v;
            self->f38 += v;
        }
    }
    if (self->fA0 & 0x20000)
        func_800602DC(&self->f34, &self->f44);
    if (self->fA0 & 0x10000)
        func_8006059C(&self->vx);
}
