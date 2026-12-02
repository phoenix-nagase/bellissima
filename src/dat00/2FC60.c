#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void func_80047C60(T47C60 *p, int i, int v) {
    p->a[i] = v;
    for (i++; i < 6; i++) {
        p->a[i] = 0;
    }
    for (i = 3; i >= 0; i--) {
        p->b[i] = 0;
    }
    p->x = 0;
    p->y = 0;
    p->z = 0;
}

void func_80047CC0(int *p, int flag) {
    p[0] += p[0x34 / 4];
    p[2] += p[0x3C / 4];
    if (flag != 0) {
        p[1] = func_80026EA8(p) + 0x16800;
    }
    if (p[0x30 / 4] > 0x80) {
        p[0x30 / 4] -= 0x80;
    } else {
        p[0x30 / 4] = 0;
    }
}

/* Stores in the record for object p the offset between its transformed point and the object position. */
void func_80047D40(int *p) {
    int a[3];
    int b[26];
    char *e;
    char *t;
    int id = p[0x15C / 4];
    if (id >= 0) {
        t = D_800B7ED0 + p[0x160 / 4] * 12;
        e = D_800B7DF4 + id * 72;
        a[0] = *(short *)(t + 8);
        a[1] = *(short *)(t + 0xA);
        a[2] = 0;
        func_8004BEB4(p + 0x24 / 4, p + 0x164 / 4, a, b);
        *(int *)(e + 0x38) = b[0] - p[0x24 / 4];
        *(int *)(e + 0x3C) = b[1] - p[0x28 / 4];
        *(int *)(e + 0x40) = b[2] - p[0x2C / 4];
    }
}

static inline void tail(int *p, int *pos) {
    int a[3];
    int b[26];
    char *e;
    char *t;
    int id = p[0x15C / 4];
    if (id >= 0) {
        t = D_800B7ED0 + p[0x160 / 4] * 12;
        e = D_800B7DF4 + id * 72;
        a[0] = *(short *)(t + 8);
        a[1] = *(short *)(t + 0xA);
        a[2] = 0;
        func_8004BEB4(pos, p + 0x164 / 4, a, b);
        *(int *)(e + 0x38) = b[0] - p[0x24 / 4];
        *(int *)(e + 0x3C) = b[1] - p[0x28 / 4];
        *(int *)(e + 0x40) = b[2] - p[0x2C / 4];
    }
}

/* Sets the x and z velocity of object p from its heading (f38) and speed (f54 >> 5), then stores the offset to its transformed point as func_80047D40 does. */
void func_80047E08(int *p) {
    int ang = p[0x38 / 4];
    int s = p[0x54 / 4] >> 5;
    int x, z;
    int *pos = p + 0x24 / 4;
    x = rsin(ang) * s >> 6;
    z = rcos(ang) * s >> 6;
    p[0x58 / 4] = x;
    p[0x60 / 4] = z;
    tail(p, pos);
}

/* Like func_80048040 with four states: when state a[a] of p is 0, picks
   1..4 from D_800B8230 (2 when f18 is 0) and clears the later states; then
   runs the handler of that state. Returns 1 for a state without one. */
int func_80047F14(Actor *p, int a)
{
    int i;

    if (p->a[a] == 0) {
        p->a[a] = (D_800B8230 & 3) + 1;

        for (i = a + 1; i < 6; i++)
            p->a[i] = 0;

        for (i = 3; i >= 0; i--)
            p->st[i] = 0;

        p->f114 = 0;
        p->f118 = 0;
        p->f11C = 0;

        if (p->f18 == 0)
            p->a[a] = 2;
    }

    switch (p->a[a]) {
    case 1:
        func_8005134C(p);
        break;
    case 2:
        func_80051760(p);
        break;
    case 3:
        func_80051BB8(p);
        break;
    case 4:
        func_80051084(p, 0);
        break;
    default:
        return 1;
    }
}

int func_80048040(Actor *p, int a) {
    int i;

    if (p->a[a] == 0) {
        p->a[a] = D_800B8230 % 3 + 1;

        for (i = a + 1; i < 6; i++)
            p->a[i] = 0;

        for (i = 3; i >= 0; i--)
            p->st[i] = 0;

        p->f114 = 0;
        p->f118 = 0;
        p->f11C = 0;

        if (p->flags & 0x2000)
            p->a[a] = 3;

        p->a[a + 1] = -1;

        if (*(int *)((char *)p + 8) == 0x28)
            p->a[a + 1] = 0;
        if (*(int *)((char *)p + 8) == 0x26)
            p->a[a + 1] = 1;
        if (*(int *)((char *)p + 8) == 0x2E)
            p->a[a + 1] = 2;
        if (*(int *)((char *)p + 8) == 0x2C)
            p->a[a + 1] = 3;
        if (*(int *)((char *)p + 8) == 0x2F)
            p->a[a + 1] = 4;
        if (*(int *)((char *)p + 8) == 0x27)
            p->a[a + 1] = 5;

        if (p->a[a + 1] < 0)
            p->a[a] = (D_800B8230 & 1) + 1;
    }

    switch (p->a[a]) {
    case 1:
        func_80051084(p, 1);
        break;
    case 2:
        func_80051F30(p);
        break;
    case 3:
        func_80052498(p, p->a[a + 1]);
        break;
    default:
        return 1;
    }
}
