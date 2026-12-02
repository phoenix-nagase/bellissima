#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Resets the D_800B7A00 record stream into D_800B71A8 + 0x64 with a first
   word for actor 0, and the five four-entry tables. */
void func_8005C1E4(void)
{
    int i;
    Actor *a;
    Rec7A00 *r;
    int x, z;

    D_800B7A08 = 0x1FF;
    D_800B7A0C = 0;
    D_800B7A10 = 0;
    D_800B7A14 = 0;
    D_800B7A08--;
    a = (Actor *)D_800BC790[0];
    D_800B7A04 = D_800B71A8 + 0x864;
    D_800B7A00 = D_800B71A8 + 0x64;
    x = a->vx >> 11;
    z = -a->vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;
    r = (Rec7A00 *)D_800B7A00;
    r->t = 0;
    r->x = x;
    ((Rec7A00 *)D_800B7A00)->z = z;
    D_800B826C = -1;
    D_800B8048 = 0x80000000;
    r = (Rec7A00 *)D_800B7A00;
    r->f17 = 0;
    r->h = 0;
    r->f16 = 1;
    for (i = 0; i < 4; i++) {
        D_800BCEC8[i] = -1;
        D_800BCE88[i] = -1;
        D_800BC8F0[i] = 0x7FFFFFFF;
        D_800BC770[i] = 0x7FFFFFFF;
        D_801F7FA8[i] = -1;
    }
    D_800B86E0 = -1;
}

void func_8005C320(void)
{
    int best;
    int bestval;
    int i;
    int count;
    int v;

    best = 0;
    bestval = 0x2000;
    for (i = 2; i < D_800B80AC + 1; i++) {
        int *obj = D_800BC798[i - 2];
        if ((obj[0] & 0x101) == 0x101 && obj[6] > 0 && obj[3] < bestval) {
            best = i;
            bestval = obj[3];
        }
    }
    D_800B84AC = best;

    if ((D_800B820C & 0x18) && !(D_800B7E18 & 0x1000000) && !D_800B8550)
        *(int *)(D_800B71A8 + 0x5C) = 0;

    if (D_800B7A08 && D_800B84E0 == D_800B84E0 / 120 * 120
        && D_800B820C == 1 && D_800B84D4 == 0)
        func_8005C5EC();

    count = 0;
    i = 0;
    for (; count < D_800B8284; count++) {
        v = D_800BCEC8[count];
        if (i >= D_800B8284)
            break;
        if (v < 0)
            break;
        D_801F7FA8[i] = v;
        i++;
    }

    count = 0;
    for (; count < D_800B8284; count++) {
        v = D_800BCE88[count];
        if (i >= D_800B8284)
            break;
        if (v < 0)
            break;
        D_801F7FA8[i] = v;
        i++;
    }

    if (D_800B803C[6] <= 0)
        i = 0;
    for (; i < D_800B8284; i++)
        D_801F7FA8[i] = -1;

    {
        int old = D_800B826C;
        D_800B826C = -1;
        D_800B8048 = 0x80000000;
        D_800B86E0 = old;
    }

    for (i = 0; i < 4; i++) {
        D_800BCEC8[i] = -1;
        D_800BCE88[i] = -1;
        D_800BC8F0[i] = 0x7FFFFFFF;
        D_800BC770[i] = 0x7FFFFFFF;
    }
}

/* While D_800B7A08 counts down, appends a two-word entry to the stream at
   D_800B7A00 with the position of the first actor scaled to 0..255 and
   D_800B8230 / 30. */
void func_8005C5EC(void)
{
    Actor *p;
    int x;
    int z;
    int q;
    Rec7A00 *r;
    Rec7A00 *n;

    if (D_800B7A08 == 0)
        return;

    D_800B7A08--;
    p = (Actor *)D_800BC790[0];

    x = p->vx >> 11;
    z = -p->vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;

    if (x >= 0x100)
        x = 0xFF;
    if (z >= 0x100)
        z = 0xFF;
    if (x < 0)
        x = 0;
    if (z < 0)
        z = 0;

    q = D_800B8230 / 30;

    r = (Rec7A00 *)D_800B7A00;
    D_800B7A00 = (char *)(r + 1);
    r->f16 = 0;
    r[1].t = q % 32;
    r[1].x = x;
    ((Rec7A00 *)D_800B7A00)->z = z;
    n = (Rec7A00 *)D_800B7A00;
    n->f16 = 1;
    n->f17 = 0;
    n->h = 0;
}

/* Appends an entry for p: a byte to D_800B7A04 from its D_800B7F24 record,
   and two words to the stream at D_800B7A00 with its position scaled to
   0..255, D_800B8230 / 30 and s8E. */
void func_8005C718(Actor *p)
{
    int rec;
    S58 *base;
    S58 *t;
    int x;
    int z;
    int q;
    Rec7A00 *r;
    Rec7A00 *n;

    if (D_800B7A0C >= 0x40)
        return;
    if (D_800B7A08 == 0)
        return;

    D_800B7A08--;
    rec = p->s8C;
    base = (S58 *)D_800B7F24;
    t = base + rec;
    x = t->f[3];
    if (base->f[1] == rec)
        x = 0;

    if (x < 0) {
        x = (p->flags & 0x60000) ? 0 : 0x7F;
    } else if (x > 0 && (*D_800BC790[x] & 0x10000)) {
        x = 0x80;
    } else if (x != 0) {
        x = x - 1;
    }

    D_800B7A04[D_800B7A0C++] = x;

    x = p->vx >> 11;
    z = -p->vz >> 11;
    x += 0x80000;
    z += 0x80000;
    x >>= 12;
    z >>= 12;

    if (x >= 0x100)
        x = 0xFF;
    if (z >= 0x100)
        z = 0xFF;
    if (x < 0)
        x = 0;
    if (z < 0)
        z = 0;

    q = D_800B8230 / 30;

    r = (Rec7A00 *)D_800B7A00;
    D_800B7A00 = (char *)(r + 1);
    r->f16 = 0;
    r[1].t = q % 32;
    r[1].x = x;
    ((Rec7A00 *)D_800B7A00)->z = z;
    n = (Rec7A00 *)D_800B7A00;
    n->f17 = 1;
    n->h = p->s8E;
    n->f16 = 1;
}

int func_8005C910(Actor *p) {
    int idx;
    char *rec;

    idx = *(int *)((char *)p + 0xD8);
    rec = (char *)D_800B7EAC + idx * 28;

    switch (*(unsigned char *)(rec + 1)) {
    case 0:
        return func_80054B1C((char *)p, *(int *)(rec + 8));
    case 1:
        return func_80054C6C(p,
                             *(int *)(rec + 8),
                             *(int *)(rec + 0xC),
                             *(int *)(rec + 0x10),
                             *(int *)(rec + 0x14),
                             *(int *)(rec + 0x18));
    case 2:
        return func_80054FA4((u8 *)p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 3:
        return func_80055118(p, *(int *)(rec + 8));
    case 4:
        return func_80055324(p, 1, *(int *)(rec + 8));
    case 5:
        return func_80055324(p, 0, *(int *)(rec + 8));
    case 6:
        return func_800555D0(p, *(int *)(rec + 8));
    case 7:
        return func_80055A14(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 8:
        return func_80055CF8((char *)p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 9:
        return func_80055EE0(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 10:
        return func_800561BC(p, *(int *)(rec + 8), *(int *)(rec + 0xC));
    case 11:
        return func_80055864((Ent55864 *)p);
    case 12:
        return func_80059788(p, *(int *)(rec + 8));
    case 13:
        return func_800599DC((Obj599 *)p, *(int *)(rec + 8));
    }

    return 0;
}

/* Returns res[i] for the first of the n thresholds that the low byte of
   D_800B84E0 does not exceed, or res[n] when none. */
int func_8005CABC(S8005CABC *p) {
    int i;
    int t = *(unsigned char *)&D_800B84E0;
    for (i = 0; i < p->n; i++) {
        if (p->thr[i] >= t)
            break;
    }
    return p->res[i];
}

int func_8005CB10(S2C *p, int i) { int r; if (i < p->n) r = p->d[i]; else r = -1; return r; }

inline int func_8005CB3C(int a, int b) {
    unsigned char *n;
    int i, x, cnt, thr; /* FAKE(pad): unused local; purpose unknown */
top:
    n = (unsigned char *)D_800B7EAC + a * 28;
    switch (n[0]) {
    case 0:
        return a;
    case 1:
        if (!(b < n[1])) x = -1; else x = (n + b)[2];
        if (x < 0) return -1;
        a = x;
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 2:
        thr = *(unsigned char *)&D_800B84E0;
        for (i = 0; i < n[1]; i++) {
            if (!((n + i)[0xF] < thr)) break;
        }
        a = (n + i)[2];
        goto top;
    }
}

int func_8005CC24(int a, int b) { S2D *p = (S2D *)((char *)D_800B7EAC + a * 28); if (p->a != 1) return -1; b++; if (b < p->n) return p->d[b]; return -1; }

int func_8005CC70(char *p) {
    int s = *(short *)(p + 0x92);
    int k = *(int *)(p + 0xC);
    unsigned char *e = (unsigned char *)D_800B8208 + s * 28;
    int i, thr;
    unsigned char *n;
    if (k < 0x1000) k = 0;
    else if (k < 0x3000) k = 1;
    else k = 2;
    switch (k) {
    case 0: k = e[0xC]; break;
    case 1: k = e[0xB]; break;
    default: k = e[0xA]; break;
    }
    n = (unsigned char *)D_800B7EAC + k * 28;
    if (n[0] != 2) return k;
    thr = *(unsigned char *)&D_800B84E0;
    for (i = 0; i < n[1]; i++) {
        if (!((n + i)[0xF] < thr)) break;
    }
    return (n + i)[2];
}

/* Entry index for the object at a, resolved through the kind-2 table entry for the current threshold. */
inline int func_8005CD5C(char *a) {
    int id = *(short *)(a + 0x92);
    unsigned char *s = (unsigned char *)D_800B8208 + id * 28;
    int i = s[0xD];
    unsigned char *e = (unsigned char *)D_800B7EAC + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&D_800B84E0;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Entry index selected for the object at a, resolved through the kind-2 table entry for the current threshold. */
inline int func_8005CDFC(char *a) {
    S58 *b = (S58 *)D_800B7F24 + *(short *)(a + 0x8C);
    unsigned char *s = (unsigned char *)D_800B8208 + *(short *)(a + 0x92) * 28;
    int i;
    unsigned char *e;
    int thr;
    int k;
    if (b->f[3] == 0) {
        i = s[0xE];
    } else {
        i = s[0xF];
    }
    e = (unsigned char *)D_800B7EAC + i * 28;
    if (e[0] == 2) {
        thr = *(unsigned char *)&D_800B84E0;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Entry index for the object at a, resolved through the kind-2 table entry for the current threshold. */
inline int func_8005CECC(char *a) {
    int id = *(short *)(a + 0x92);
    unsigned char *s = (unsigned char *)D_800B8208 + id * 28;
    int i = s[4];
    unsigned char *e = (unsigned char *)D_800B7EAC + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&D_800B84E0;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

inline int func_8005CF6C(int i) {
    unsigned char *e = (unsigned char *)D_800B7EAC + i * 28;
    int thr;
    int k;
    if (e[0] == 2) {
        thr = *(unsigned char *)&D_800B84E0;
        for (k = 0; k < e[1]; k++) {
            if ((e + k)[0xF] >= thr) {
                break;
            }
        }
        return (e + k)[2];
    }
    return i;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-4),
   moving it on with func_80047C60; returns 1 when state 4 finds no next
   entry in the D_800B7EAC table, else 0. The two helpers it uses are
   declared inline above: retail has them expanded here. */
int func_8005CFEC(char *p, int i)
{
    unsigned char *n;
    unsigned char *s; /* FAKE(pad): unused local; purpose unknown */
    int a, b, x, k, thr, s2; /* FAKE(pad): unused local; purpose unknown */
    unsigned short *e;
    unsigned int *q;
    unsigned int u, v;

    switch (*(short *)(p + i * 2 + 0xA8)) {
    case 0:
        *(int *)(p + 0xDC) = 0;
        {S58 *b = (S58 *)D_800B7F24 + *(short *)(p + 0x8C);
        if (b->f[3] == 0) {
            *(short *)(p + 0x9A) = func_8005CC70(p);
        } else {
            *(short *)(p + 0x9A) = func_8005CD5C(p);
        }}
        func_80047C60((T47C60 *)p, i, 1);
        break;
    case 1:
        *(char *)(p + 0x8A) = 6;
        s2 = func_8005CB3C(*(short *)(p + 0x9A), *(int *)(p + 0xDC));
        e = (unsigned short *)((char *)D_800B7EAC + s2 * 28);
        *(int *)(p + 0xD8) = s2;
        *(int *)(p + 0x108) = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        *(int *)(p + 0xE0) = e[2] + s2;
        *(int *)(p + 0x44) = 0;
        *(int *)(p + 0x4C) = 0;
        func_80047C60((T47C60 *)p, i, 2);
        break;
    case 2:
        q = (unsigned int *)(D_800B8138 + *(short *)(p + 0x94) * 52);
        u = q[6] * 2 / 3;
        v = q[8] * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        func_8004CF84((int)p, u, v);
        if (*(int *)(p + 0xE0) == 0) {
            func_80047C60((T47C60 *)p, i, 3);
        } else {
            *(int *)(p + 0xE0) -= 1;
        }
        break;
    case 3:
        if (func_8005C910((Actor *)p))
            func_80047C60((T47C60 *)p, i, 4);
        break;
    case 4:
        if (!func_80054988(p))
            return 0;
        {
            int aa = *(short *)(p + 0x9A);
            int bb = *(int *)(p + 0xDC);
            S2C *q2 = (S2C *)((char *)D_800B7EAC + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
        }
        if (x < 0) {
            func_80047C60((T47C60 *)p, i, 0);
            return 1;
        }
        *(int *)(p + 0xDC) += 1;
        func_80047C60((T47C60 *)p, i, 1);
        break;
    }
    return 0;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-5),
   moving it on with func_80047C60; k chooses the entry source in state 0
   and the value stored at p + 0x8A in state 3. Returns 1 when state 5 finds
   no next entry in the D_800B7EAC table, else 0. func_8005CDFC,
   func_8005CECC and func_8005CB3C are declared inline above: retail has
   them expanded here. */
int func_8005D3FC(char *p, int i, int k)
{
    int x, s2;
    unsigned short *e;
    unsigned int *q;
    unsigned int u, v;

    switch (*(short *)(p + i * 2 + 0xA8)) {
    case 0:
        ((Actor *)p)->fDC = 0;
        {S58 *b = (S58 *)D_800B7F24 + *(short *)(p + 0x8C); /* FAKE(var): unused: the inlined helper reuses its loads */
        if (k) {
            *(short *)(p + 0x9A) = func_8005CDFC(p);
        } else {
            *(short *)(p + 0x9A) = func_8005CECC(p);
        }}
        if (abs(*(int *)(p + 0x3C)) >= 0x31D || abs(*(int *)(p + 0x34)) >= 0xE4) {
            *(int *)(p + 0x44) = 0;
            *(int *)(p + 0x4C) = 0;
            func_80047C60((T47C60 *)p, i, 1);
        } else {
            func_80047C60((T47C60 *)p, i, 2);
        }
        break;
    case 1:
        q = (unsigned int *)(D_800B8138 + *(short *)(p + 0x94) * 52);
        if (func_8004CF84((int)p, q[6], q[8]))
            func_80047C60((T47C60 *)p, i, 2);
        break;
    case 2:
        *(char *)(p + 0x8A) = 0;
        s2 = func_8005CB3C(*(short *)(p + 0x9A), *(int *)(p + 0xDC));
        e = (unsigned short *)((char *)D_800B7EAC + s2 * 28);
        *(int *)(p + 0xD8) = s2;
        *(int *)(p + 0x108) = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        *(int *)(p + 0xE0) = e[2] + s2;
        *(int *)(p + 0x44) = 0;
        *(int *)(p + 0x4C) = 0;
        func_80047C60((T47C60 *)p, i, 3);
        break;
    case 3:
        q = (unsigned int *)(D_800B8138 + *(short *)(p + 0x94) * 52);
        u = q[6] * 2 / 3;
        v = q[8] * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        func_8004CF84((int)p, u, v);
        if (*(int *)(p + 0xE0) == 0) {
            *(char *)(p + 0x8A) = k ? 8 : 7;
            func_80047C60((T47C60 *)p, i, 4);
        } else {
            *(int *)(p + 0xE0) -= 1;
        }
        break;
    case 4:
        if (func_8005C910((Actor *)p))
            func_80047C60((T47C60 *)p, i, 5);
        break;
    case 5:
        if (!func_80054988(p))
            return 0;
        {
            int aa = *(short *)(p + 0x9A);
            int bb = *(int *)(p + 0xDC);
            S2C *q2 = (S2C *)((char *)D_800B7EAC + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
        }
        if (x < 0) {
            func_80047C60((T47C60 *)p, i, 0);
            return 1;
        }
        *(int *)(p + 0xDC) += 1;
        func_80047C60((T47C60 *)p, i, 2);
        break;
    }
    return 0;
}

/* Steps the state of slot i of p (the short at p + 0xA8 + 2i, states 0-7),
   moving it on with func_80047C60; returns 1 when state 7 finds no next
   entry in the D_800B7EAC table. func_8005CF6C and func_8005CB3C are
   declared inline above: retail has them expanded here. */
int func_8005D940(char *p, int i, int k)
{
    unsigned char *s = (unsigned char *)D_800B8208 + *(short *)(p + 0x92) * 28;
    int x, s2;
    unsigned short *e;
    unsigned int *q;
    unsigned int u, v;

    switch (*(short *)(p + i * 2 + 0xA8)) {
    case 0:
        *(char *)(p + 0x8A) = 5;
        *(int *)(p + 0x108) = 0x1000;
        *(int *)(p + 0xD4) = s[0x11];
        if (rand() / 128 % 255 + 1 > s[0x1A]) {
            func_80047C60((T47C60 *)p, i, 2);
        } else {
            func_80047C60((T47C60 *)p, i, 1);
        }
        break;
    case 2:
        func_80054840((Actor *)p);
        goto tail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 1:
        func_800545A4(p, k);
    tail:
        if (*(int *)(p + 0xD4) <= 0) {
            func_80047C60((T47C60 *)p, i, 3);
        }
        break;
    case 3:
        *(int *)(p + 0xDC) = 0;
        *(short *)(p + 0x9A) = func_8005CF6C(s[5]);
        func_80047C60((T47C60 *)p, i, 4);
        break;
    case 4:
        *(char *)(p + 0x8A) = 5;
        s2 = func_8005CB3C(*(short *)(p + 0x9A), *(int *)(p + 0xDC));
        e = (unsigned short *)((char *)D_800B7EAC + s2 * 28);
        *(int *)(p + 0xD8) = s2;
        *(int *)(p + 0x108) = e[1];
        s2 = e[3] + 1;
        s2 = rand() / (0x8000 / s2) % s2;
        *(int *)(p + 0xE0) = e[2] + s2;
        *(int *)(p + 0x44) = 0;
        *(int *)(p + 0x4C) = 0;
        func_80047C60((T47C60 *)p, i, 5);
        break;
    case 5:
        q = (unsigned int *)(D_800B8138 + *(short *)(p + 0x94) * 52);
        u = q[6] * 2 / 3;
        v = q[8] * 3 / 2;
        if (u == 0)
            u = 1;
        if (v == 0)
            v = 1;
        func_8004CF84((int)p, u, v);
        if (*(int *)(p + 0xE0) == 0) {
            func_80047C60((T47C60 *)p, i, 6);
        } else {
            *(int *)(p + 0xE0) -= 1;
        }
        break;
    case 6:
        if (func_8005C910((Actor *)p))
            func_80047C60((T47C60 *)p, i, 7);
        break;
    case 7:
        if (func_80054988(p)) {
            int aa = *(short *)(p + 0x9A);
            int bb = *(int *)(p + 0xDC);
            S2C *q2 = (S2C *)((char *)D_800B7EAC + aa * 28);
            if (q2->a != 1) {
                x = -1;
            } else {
                int ii = bb + 1;
                int r;
                if (!(ii < q2->n))
                    r = -1;
                else
                    r = q2->d[ii];
                x = r;
            }
            if (x >= 0) {
                *(int *)(p + 0xDC) += 1;
                func_80047C60((T47C60 *)p, i, 4);
            } else {
                func_80047C60((T47C60 *)p, i, 0);
                return 1;
            }
        }
        break;
    }
}

inline void func_8005DE00(int i) { int *p = D_800BC790[i]; if (p[6] > 0) { *(char*)((char*)p + 0x88) = 2; p[0] |= 0x300; } }

inline void func_8005DE3C(int i) { *((char *)D_800BC790[i] + 0x88) = 0; }

inline void func_8005DE54(int i, int n) {
    int *p = D_800BC790[i];
    if (p[6] > 0) {
        p[6] -= n;
    }
}

inline void func_8005DE84(int side, unsigned m) {
    int n;
    int i;
    if (side == 0) {
        n = 0;
        m = D_800B7A10 = D_800B7A10 | m;
        for (i = 0; i < 32; i++) {
            if (m & (1 << i)) n++;
        }
        if (n >= D_800B7F64[0x47]) {
            D_800B839C = 1;
            D_800B820C = 0x10;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
            ((Work71A8 *)D_800B71A8)->w[0x5C / 4] = 0;
        }
    } else {
        n = 0;
        m = D_800B7A14 = D_800B7A14 | m;
        for (i = 0; i < 32; i++) {
            if (m & (1 << i)) n++;
        }
        if (n >= D_800B7F64[0x46]) {
            D_800B820C = 4;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
        }
    }
}

inline void func_8005DF7C(int a) {
    Work71A8 *p;
    if (a) {
        D_800B820C = 4;
    } else {
        p = (Work71A8 *)D_800B71A8;
        D_800B839C = 1;
        D_800B820C = 0x10;
        p->w[23] = 0;
        if (D_800B8690 == 0x20 && (p->w[22] & 2)) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            p->w[21] = ((int *)D_800B8074)[15];
            p->w[20] = D_800B84E0;
        }
    }
    D_800B7DE4 = 0; D_800B7DB0 = 0; D_800B8230 = 0;
}

inline void func_8005E000(int i) {
    int *p = D_800BC790[i];
    p[0] &= ~0x800;
    if (*(short *)((char *)p + 0x90) == 4) {
        *(short *)((char *)p + 0x90) = 0;
    }
}

/* Copies entry j of the rectangle table (flags, extents, offsets) into record i. */
void func_8005E040(int i, int j) {
    Rect12 *p = (Rect12 *)(D_800B7ED0 + j * 12);
    int *q = (int *)(D_800B7DF4 + i * 72);
    int f;
    if (p->a == 0) {
        f = 0x100;
        q[0] = q[0] & ~0x500;
    } else {
        f = p->a;
        q[0] = q[0] | 0x400;
    }
    q[5] = f;
    q[8] = (p->b >> 1) + 0x14;
    q[9] = (p->d >> 1) + 0x14;
    q[11] = q[10] - ((p->c + 0x14) << 11);
    {
        int x = p->x, y = p->y;
        ((short *)q)[0x34 / 2] = 0;
        ((short *)q)[0x30 / 2] = x;
        ((short *)q)[0x32 / 2] = y;
    }
}

inline void func_8005E0F4(void) {
    int r;
    if (D_800BC8C8[0] != 0) {
        func_80036190(D_800BC8C4[0]);
        D_800BC8C8[0] = D_800BC8C8[0] - 1;
        if (D_800BC8C8[0] != 0) {
            r = D_800BC8CC[0];
        } else {
            r = D_800BC8D0[0];
        }
        if (r != 0) {
            func_80036170(r);
        }
    }
}

inline void func_8005E17C(void) { func_80068DD4(1,1,1); }

/* Runs event a: a group entry runs each listed sub-event; otherwise performs the action given by its kind. */
void func_8005E1A4(int a)
{
    unsigned char *e;
    int i;

    e = (unsigned char *)D_800B7E88 + a * 12;
    if (D_800B820C & ~0x83)
        return;
    if (e[0] == 0) {
    switch (e[1]) {
    case 0:
        func_8005DE00(((int *)e)[1]);
        break;
    case 1:
        func_8005DE3C(((int *)e)[1]);
        break;
    case 2:
        func_8005DE54(((int *)e)[1], ((int *)e)[2]);
        break;
    case 3:
        func_8005DE84(1, ((int *)e)[1]);
        break;
    case 4:
        func_8005DE84(0, ((int *)e)[1]);
        break;
    case 5:
        func_8005DF7C(1);
        break;
    case 6:
        func_8005DF7C(0);
        break;
    case 7:
        func_80036190(0x3C);
        ((int *)D_800B8074)[0x7C / 4] = 1;
        break;
    case 8:
        func_8005E000(((int *)e)[1]);
        break;
    case 9:
        {
    Rect12 *p;
    int *q;
    int f;
    p = (Rect12 *)(D_800B7ED0 + ((int *)e)[2] * 12);
    f = p->a;
    q = (int *)(D_800B7DF4 + ((int *)e)[1] * 72);
    if (f == 0) {
        f = 0x100;
        q[0] = q[0] & ~0x500;
    } else {
        f = p->a;
        q[0] = q[0] | 0x400;
    }
    q[5] = f;
    q[8] = (p->b >> 1) + 0x14;
    q[9] = (p->d >> 1) + 0x14;
    q[11] = q[10] - ((p->c + 0x14) << 11);
    {
        int x = p->x, y = p->y;
        ((short *)q)[0x34 / 2] = 0;
        ((short *)q)[0x30 / 2] = x;
        ((short *)q)[0x32 / 2] = y;
    }
        }
        break;
    case 10:
        func_8005E0F4();
        break;
    case 11:
        func_8005E17C();
        break;
    }
    } else {
        unsigned char *q = e;
        for (i = 0; i < q[1]; i++)
            func_8005E1A4((q + i)[2]);
    }
}

int func_8005E608(S2C *p, int i) { int r; if (i < p->n) r = p->d[i]; else r = -1; return r; }

/* Follows the chain of links from node a while the entries are of kind 1; returns the node of kind 0 reached, or -1. */
int func_8005E634(int a, int b) {
    S2D *p = (S2D *)((char *)D_800B7F08 + a * 24);
    int v;
    switch (p->a) {
    case 0: return a;
    case 1:
        if (b >= p->n) v = -1; else v = p->d[b];
        if (v >= 0) return func_8005E634(v, b);
        return -1;
    }
}

int func_8005E6A8(int a, int b) { S2D *p = (S2D *)((char *)D_800B7F08 + a * 24); if (p->a != 1) return -1; b++; if (b < p->n) return p->d[b]; return -1; }

short func_8005E6F4(char *p) { return *(short*)(p+0x98); }

typedef struct {
    u8 f0;
    u8 state;
    u8 pad[2];
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;
} D00Entry;

typedef struct {
    char pad0[4];
    int f4;
    char pad1[0x50];
} D00Entry88;

extern int func_800593FC(Actor *p, int a, int b, int c, int d, int e, int f);
extern int func_80058420(Actor *p, int a, int *b);
extern int func_8005810C(Actor *p, int a, int b);
extern int func_80058758(Actor *p, int a, int *b);
extern int func_80058814(Actor *p, int a, int *b);
extern int func_8005773C(Actor *p, int a, int b);
extern int func_8005795C(Actor *p, int a, int *b);
extern int func_80058CE4(Actor *p, int a);
extern int func_8005909C(Actor *p);
extern int func_800593DC(Actor *p);
extern int func_80058BEC(Actor *p);
extern int func_800586F0(Actor *p, int a, int *b);
extern int func_8005973C(Actor *p);

int func_8005E700(T47C60 *pp, int arg1)
{
    Actor *p = (Actor *)pp;
    D00Entry *e;
    int f;
    int s2;

    e = (D00Entry *)(D_800B7F08 + *(int *)((char *)p + 0xB8) * 24);

    switch (e->state) {
    case 0:
        f = p->fA0 | 1;
        p->fA0 = f;
        s2 = 0;
        if (e->v0 < *(unsigned int *)((char *)p + 0xC0)) {
            s2 = 1;
            p->fA0 = f & ~1;
        }
        break;
    case 1:
        s2 = func_800593FC(p, arg1, e->v0, e->v1, e->v2, e->v3, e->v4);
        break;
    case 2:
        func_80058420(p, arg1, &e->v0);
        s2 = *(unsigned int *)((char *)p + 0xC0) > e->v3;
        goto L_check; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 3:
        s2 = func_8005810C(p, arg1, e->v0);
        if (s2 != 0)
            goto L_tail;
        if (*(unsigned int *)((char *)p + 0xC0) > e->v1)
            s2 = 1;
        goto L_check;
    case 4:
        s2 = func_80058758(p, arg1, &e->v0);
        goto L_minus;
    case 5:
        s2 = func_80058814(p, arg1, &e->v0);
        goto L_minus;
    case 6:
        s2 = func_800570E8(p, arg1, e->v0);
        goto L67;
    case 7:
        s2 = func_8005773C(p, arg1, e->v0);
    L67:
        if (s2 != 0)
            goto L_tail;
        if (*(unsigned int *)((char *)p + 0xC0) > e->v1)
            s2 = -1;
        goto L_check;
    L_check:
        if (s2 == 0)
            break;
    L_tail:
        {
            int *q = (int *)(D_800B7F24 + p->s8C * 0x58);

            if (q[1] >= 0)
                func_8005AD9C((char *)p);
        }
        return s2;
    case 8:
        s2 = func_8005795C(p, arg1, &e->v0);
    L_minus:
        if (s2 == 0) {
            if (*(unsigned int *)((char *)p + 0xC0) > e->v3)
                s2 = -1;
        }
        break;
    case 9:
        s2 = func_80058CE4(p, 0);
        break;
    case 10:
        s2 = func_80058CE4(p, 2);
        break;
    case 11:
        s2 = func_8005909C(p);
        break;
    case 12:
        s2 = func_800593DC(p);
        break;
    case 13:
        p->fA0 |= 4;
        s2 = func_80058A8C(p, &e->v0, e->v3, e->v4);
        break;
    case 14:
        s2 = func_80058BEC(p);
        break;
    case 15:
        func_800586F0(p, arg1, &e->v0);
        s2 = *(unsigned int *)((char *)p + 0xC0) > e->v3;
        break;
    case 16:
        f = p->fA0 | 1;
        p->fA0 = f;
        s2 = 0;
        if (e->v0 < *(unsigned int *)((char *)p + 0xC0)) {
            s2 = 1;
            p->fA0 = f & ~1;
        } else {
            p->c8A = 9;
            *(int *)((char *)p + 0x58) = 0;
            *(int *)((char *)p + 0x5C) = 0;
            *(int *)((char *)p + 0x60) = 0;
            *(int *)((char *)p + 0x54) = 0;
            *(int *)((char *)p + 0x10C) = 0;
            p->f110 = 0x800;
            p->f158 = 0;
        }
        break;
    case 17:
        p->fA0 &= ~4;
        s2 = func_80058A8C(p, &e->v0, e->v3, e->v4);
        break;
    case 18:
        s2 = func_8005973C(p);
        break;
    }
    return s2;
}
