#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define W(o) (*(int *)((char *)p + (o)))
#define STATE (*(short *)(idx * 2 + (int)p + 0xE4))

int func_8004A96C(int *p, int a1, int a2, int a3, int arg5)
{
    int idx;
    int *q;
    int d;
    int e;
    int pad[6]; /* FAKE(pad): frame size */

    if ((p[0] & 0x10000) != 0) {
        idx = func_80059B70(p, 0xEA60, 1, 0x40000);
    } else if (p[3] < arg5 && *(int *)((char *)D_800BC790[0] + 0x18) > 0) {
        idx = 0;
    } else {
        idx = func_80059B70(p, 0xEA60, 3, 0);
    }

    if (idx < 0)
        return -1;

    q = (int *)(D_800B7F24 + 88 * (int)*(short *)((char *)p + 0x8C));
    func_8004BBE8((int *)((char *)p + 0x24),
                  (int *)((char *)D_800BC790[idx] + 0x24),
                  q + 7);

    e = abs(q[11]);
    if (arg5 < e)
        return -1;

    d = abs(q[7]);
    if (d < a3)
        return -1;
    if (a2 < d)
        return -1;

    d = abs(q[8]);
    if (a1 < d)
        return -1;

    return idx;
}

int func_8004AAEC(u8 *a0, int a1, int a2, int a3, int a4)
{
    int pad[6]; /* FAKE(pad): frame size */
    int s1;
    u8 *rec;
    int dy;

    if (*(int *)a0 & 0x10000) {
        s1 = func_80059B70(a0, 0xEA60, 3, 0x40000);
    } else if (a4 > *(int *)(a0 + 0xC) &&
               *(int *)((u8 *)D_800BC790[0] + 0x18) > 0) {
        s1 = 0;
    } else {
        s1 = func_80059B70(a0, 0xEA60, 3, 0);
    }

    if (s1 < 0)
        return -1;

    rec = (u8 *)(D_800B7F24 + *(s16 *)(a0 + 0x8C) * 88);
    func_8004BBE8(a0 + 0x24, (u8 *)D_800BC790[s1] + 0x24, rec + 0x1C);

    if (abs(*(int *)(rec + 0x2C)) > a4)
        return -1;

    dy = abs(*(int *)(rec + 0x1C));
    if (a3 > dy)
        return -1;
    if (dy > a2)
        return -1;

    if (abs(*(int *)(rec + 0x20)) > a1)
        return -1;

    return s1;
}

void func_8004AC6C(char *p)
{
    int pad[6]; /* FAKE(pad): frame size */
    char *s1;
    char *s3;
    int s2;
    int a1;
    int s4, s5, s6, s7, fp;
    int t, adx;

    if (D_800B820C != 1)
        return;
    if (*(short *)(p + 0x92) < 0)
        return;

    s3 = D_800B8214 + *(short *)(p + 0x92) * 36;

    s4 = *(int *)(s3 + 0x0);
    fp = *(int *)(s3 + 0xC);
    s7 = *(int *)(s3 + 0x14);
    s6 = *(int *)(s3 + 0x10);
    s5 = *(int *)(s3 + 0x18);

    if (*(int *)p & 0x10000) {
        s2 = func_80059B70(p, 0xEA60, 1, 0x40000);
    } else if (*(int *)(p + 0xC) < s5 && D_800BC790[0][6] > 0) {
        s2 = 0;
    } else {
        s2 = func_80059B70(p, 0xEA60, 3, 0);
    }

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = D_800B7F24 + *(short *)(p + 0x8C) * 88;
        func_8004BBE8(p + 0x24, (char *)D_800BC790[s2] + 0x24, s1 + 0x1C);

        t = *(int *)(s1 + 0x2C);
        if (t < 0)
            t = -t;

        a1 = -1;
        if (s5 >= t) {
            adx = abs(*(int *)(s1 + 0x1C));

            if (adx >= s6 && s7 >= adx) {
                t = *(int *)(s1 + 0x20);
                if (t < 0)
                    t = -t;

                if (fp < t)
                    a1 = -1;
                else
                    a1 = s2;
            }
        }
    }

    if (a1 >= 0) {
        if (s4 < 2) {
            int v;

            v = *(int *)(p + 0xCC) - 1;
            *(int *)(p + 0xCC) = v;
            if (v < 0)
                *(int *)(p + 0xCC) = 0x2D;

            if (*(unsigned int *)(p + 0xCC) % (*(unsigned int *)(s3 + 0x20) + 1) == 0
                && *(unsigned int *)(p + 0xCC) < *(unsigned int *)(s3 + 0x1C))
                func_8005A39C(p, a1, s4);
        } else {
            *(int *)(p + 0x20) = a1;

            if (*(int *)(p + 0x14) < 2) {
                if (*(int *)(p + 0xD0) != 0) {
                    *(int *)(p + 0xD0) = *(int *)(p + 0xD0) - 1;
                } else {
                    if (s4 < 5)
                        func_8005A4F4(p, a1, s4 - 2);
                    else
                        func_8005A5C8(p, a1);

                    *(int *)(p + 0xD0) = *(int *)(s3 + 0x20);
                }
            }
        }
    } else {
        *(int *)(p + 0x20) = -1;
        *(int *)(p + 0xD0) = *(int *)(s3 + 0x1C);
    }
}

/* When D_800B820C is 1, looks for a target with func_80059B70 (or takes entry 0 of
   D_800BC790) and keeps it only if its offset from the actor, as computed by
   func_8004BBE8, is within limits; then counts the actor's two timers
   (+0xCC, +0xD0/+0xD4) and sets or clears the target index at +0x20. */
void func_8004AF00(Actor *p) {
    char *s0 = (char *)p;
    char *s3;
    char *s4;
    char *s6;
    char *s1;
    int s2;
    int a1;
    int lim1;
    int lim2;
    int lim3;
    int t;
    unsigned char *ub;
    int pad[6]; /* FAKE(pad): frame size */

    if (D_800B820C != 1)
        return;

    lim1 = 0xE3;
    lim2 = 0xE3;

    s3 = D_800B7F24 + *(short *)(s0 + 0x8C) * 88;
    s6 = D_800B8138 + *(short *)(s0 + 0x94) * 52;
    s4 = (char *)D_800B8208 + *(short *)(s0 + 0x92) * 28;

    lim3 = 0x8000;

    if (*(int *)(s0 + 0x0) & 0x10000)
        s2 = func_80059B70(s0, 0xEA60, 3, 0x40000);
    else if (*(int *)(s0 + 0xC) < lim3
             && *(int *)((char *)D_800BC790[0] + 0x18) > 0)
        s2 = 0;
    else
        s2 = func_80059B70(s0, 0xEA60, 3, 0);

    if (s2 < 0) {
        a1 = -1;
    } else {
        s1 = D_800B7F24 + *(short *)(s0 + 0x8C) * 88;
        func_8004BBE8(s0 + 0x24, (char *)D_800BC790[s2] + 0x24, s1 + 0x1C);

        a1 = -1;
        t = abs(*(int *)(s1 + 0x2C));
        if (t > lim3)
            goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        t = abs(*(int *)(s1 + 0x1C));
        if (t < 0 || t > lim2)
            goto fail;
        t = abs(*(int *)(s1 + 0x20));
        if (t > lim1)
            a1 = -1;
        else
            a1 = s2;
    }
fail:
    if (a1 >= 0) {
        if (*(int *)(s3 + 0x2C) < 0x1A00) {
            if (--*(int *)(s0 + 0xCC) < 0)
                *(int *)(s0 + 0xCC) = 0x2D;
            if ((*(int *)(s0 + 0xCC) & 1) == 0 && *(int *)(s0 + 0xCC) < 0xA)
                func_8005A39C(s0, a1, 0);
        } else {
            *(int *)(s0 + 0x20) = a1;
            if (*(int *)(s0 + 0xD4) != 0) {
                if (*(int *)(s3 + 0x2C) < 0x3800) {
                    if (*(int *)(s0 + 0xD0) == 0) {
                        func_8005A4F4(s0, a1, *(int *)(s6 + 0x30));
                        *(int *)(s0 + 0xD4) = *(int *)(s0 + 0xD4) - 1;
                        *(int *)(s0 + 0xD0) = *(unsigned short *)(s4 + 0x14);
                    } else {
                        *(int *)(s0 + 0xD0) = *(int *)(s0 + 0xD0) - 1;
                    }
                }
            }
        }
    } else {
        *(int *)(s0 + 0x20) = -1;
        *(int *)(s0 + 0xD0) = *(unsigned short *)(s4 + 0x12);
        *(int *)(s3 + 0x4) = -1;
    }

    if (*(int *)(s0 + 0x14) == 0) {
        ub = (unsigned char *)D_800B8208 + *(short *)(s0 + 0x92) * 28;
        *(int *)(s0 + 0xD4) = ub[0x11];
    }
}

/* Copy of func_80047CC0: moves the position at p by its x and z velocity,
   snaps y to the ground when flag is set, and slows the speed at p[0x30 / 4]. */
static inline void move_xz(int *p, int flag) {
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

/* As func_80047D40, with the position passed in. */
static inline void rec_offset(int *p, int *pos) {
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

/* Copy of func_80047E08: velocity from heading and speed, then rec_offset(). */
static inline void set_vel(int *p) {
    int ang = p[0x38 / 4];
    int s = p[0x54 / 4] >> 5;
    int x, z;
    int *pos = p + 0x24 / 4;
    x = rsin(ang) * s >> 6;
    z = rcos(ang) * s >> 6;
    p[0x58 / 4] = x;
    p[0x60 / 4] = z;
    rec_offset(p, pos);
}

/* Copy of func_80047C60. */
static inline void set_sub(T47C60 *p, int i, int v) {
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

/* Sub-state step of state 3: returns func_8005EA68's result in sub-state 4. */
static inline int step(Obj4B200 *p) {
    switch (p->arrA8[0]) {
    case 0:
        p->unkC0 = 0;
        set_sub((T47C60 *)p, 0, 4);
        break;
    case 4:
        p->unkC0++;
        return func_8005EA68((T47C60 *)p, 1);
    }
    return 0;
}

/* Enters state s and clears the sub-states. */
static inline void set_state(Obj4B200 *p, int s) {
    int i;

    p->state = s;
    for (i = 5; i >= 0; i--)
        p->arrA8[i] = 0;
    for (i = 3; i >= 0; i--)
        p->arrE4[i] = 0;
    p->unk114 = 0;
    p->unk118 = 0;
    p->unk11C = 0;
}

/* Per-frame update of an object: state machine on byte 0x89, then either
   follows the D_800BC790 record it is attached to or moves by its own
   velocity. */
void func_8004B200(void *arg) {
    Obj4B200 *p = (Obj4B200 *)arg;
    if (p->state != 1 && p->unk18 <= 0) {
        set_state(p, 1);
    } else if (p->flags & 0x1000) {
        func_80050D08((int *)p);
    }

    switch (p->state) {
    case 0:
        set_state(p, 3);
        break;
    case 1:
        func_80048230((Actor *)p);
        break;
    case 2:
        func_8004AC6C((char *)p);
        break;
    case 3:
        func_8004AC6C((char *)p);
        if (p->unkB4 != 0)
            p->unkB4 = p->unkB4 - 1;

        if (step(p)) {
            set_state(p, 2);
        }
        break;
    }

    if (p->index != 0) {
        int *s = D_800BC790[p->index];
        func_8004BEB4((int *)((char *)s + 0x24), &p->unk58, &p->unk68, &p->x);
        if (s[0] & 0x100) {
            if (*(int *)((char *)s + 0x18) <= 0)
                p->unk18 = *(int *)((char *)s + 0x18);
            if (!(s[0] & 0x400))
                p->flags &= ~0x400;
        }
    } else {
        if (p->unk54 != 0) {
            move_xz(&p->x, p->flags2 & 4);
            p->flags2 = p->flags2 | 0x10000;
        }
        if (p->flags2 & 0x10000) {
            set_vel((int *)p);
        }
    }
}

int func_8004B634(char *obj)
{
    int idx;
    int time;
    int f;
    int flags;
    int v;
    char *rec;
    unsigned short tmp;

    if (*(unsigned char *)(obj + 0x88) != 0) {
        if (*(unsigned char *)(obj + 0x88) == 1
            && *(int *)(obj + 0xC) > 0xFFFF) {
            *(int *)obj &= ~0x200;
            return;
        }
        if (*(unsigned char *)(obj + 0x88) == 3
            && *(int *)(obj + 0xC) > 0x88B8) {
            *(int *)obj &= ~0x200;
            return;
        }

        idx = *(short *)(obj + 0x8C);
        tmp = *(unsigned short *)(obj + 0xA0);
        time = *(int *)(obj + 0xC);
        *(int *)(obj + 0xA0) = tmp;
        rec = D_800B7F24 + idx * 0x58;

        if (time <= 0x8FFFF && (*(int *)obj & 0x20000)) {
            v = *(volatile int *)&D_800B84E0; /* FAKE(expr): volatile cast; kept from the matched draft; purpose unknown */
            f = *(int *)rec;
            flags = f | 4;
            *(int *)rec = flags;
            if (v % 16 == *(short *)(obj + 0x8C) / 4) {
                func_8004BBE8(obj + 0x24,
                              (char *)D_800BC790[0] + 0x24,
                              rec + 0x44);
                *(int *)rec |= 2;
            } else {
                *(int *)rec = flags & ~2;
            }
        } else {
            *(int *)rec &= ~6;
        }

        if (*(int *)obj & 1)
            func_8004A2AC(obj);
        else
            func_8004B200(obj);
    } else {
        if (*(unsigned char *)(obj + 0x89) != 1
            && *(int *)(obj + 0x18) <= 0) {
            *(unsigned char *)(obj + 0x88) = 2;
        }
    }
}

/* Angles from point a to point b (12-bit fixed point coordinates >> 11):
   out[0] the elevation, out[1] the heading, out[2] 0. */
void func_8004B7E8(void *va, int *b, int *out) {
    int *a = va;
    int x0 = a[0] >> 11;
    int dx;
    int dz;
    int dy;
    int d;
    int r;
    dx = (b[0] >> 11) - x0;
    dz = (a[2] >> 11) - (b[2] >> 11);
    dy = (a[1] >> 11) - (b[1] >> 11);
    d = SquareRoot0(dx * dx + dz * dz);
    if (d == 0)
        d = 1;
    out[0] = catan((dy << 12) / d);
    if (dz == 0)
        dz = 1;
    r = -catan((dx << 12) / dz);
    out[1] = r;
    if (dz >= 0) {
        /* FAKE(block): a do-while (0) block, as a macro expands: dx gets the register order */
        do {
            if (dx >= 0)
                r += 0x800;
            else
                r -= 0x800;
        } while (0);
        out[1] = r;
    }
    out[2] = 0;
}

void func_8004B8E0(S8004B8E0 *a, S8004B8E0 *b, T8004B8E0 *o)
{
    int m[4];
    short rot[3];
    Blk32 mat;
    int mag;
    int dx, dy, dz;
    int ax, ay, az; /* FAKE(pad): unused local; purpose unknown */
    int scale;

    rot[2] = 0;
    rot[0] = -a->rx;
    rot[1] = -a->ry;
    RotMatrix(rot, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&D_800AB3F4);

    dx = (a->x >> 11) - (b->x >> 11);
    dy = (a->y >> 11) - (b->y >> 11);
    dz = (a->z >> 11) - (b->z >> 11);

    ax = abs(dx) + abs(dy) + abs(dz);

    if (ax > 0xAFFF)
        scale = 0x100000;
    else
        scale = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (scale > 0x7FFF) {
        rot[0] = dx >> 8;
        rot[1] = dy >> 8;
        rot[2] = dz >> 8;
    } else {
        rot[0] = dx;
        rot[1] = dy;
        rot[2] = dz;
    }

    RotTrans(rot, m, &mag);

    dx = -m[0];
    dz = m[2];
    dy = m[1];

    mag = SquareRoot0(dx * dx + dz * dz);
    if (mag == 0) mag = 1;

    o->a = ratan2(dy, mag);

    if (dz == 0) dz = 1;

    az = -catan((dx << 12) / dz);
    o->b = az;
    if (dz >= 0) {
        if (dx >= 0) az = az + 0x800;
        else az = az - 0x800;
        o->b = az;
    }

    o->d = scale;
    if (dz > 0) o->d = -scale;

    if (dx == 0) dx = 1;

    dz = -ratan2(dy, dx);
    dz += 0x400;
    if (dz >= 0x800) dz -= 0x1000;
    if (dz < -0x800) dz += 0x1000;

    o->c = dz;
}

/* Loads the 32-byte matrix template D_800AB3F4 into m, then applies the three rotations in angles (indices 1, 0, 2). */
inline void func_8004BB4C(short *angles, Blk32 *m) {
    *m = D_800AB3F4;
    RotMatrixY(angles[1], m);
    RotMatrixX(angles[0], m);
    RotMatrixZ(angles[2], m);
}

/* Camera-style look-at: from the position a (and its three rotation angles) to b, writes elevation, heading,
   roll and distance to o, like func_8004B8E0 with a third rotation axis. */
void func_8004BBE8(void *pa, void *pb, void *po)
{
    S8004BBE8 *a = (S8004BBE8 *)pa;
    S8004BBE8 *b = (S8004BBE8 *)pb;
    T8004B8E0 *o = (T8004B8E0 *)po;
    int m[4];
    short rot[3];
    Blk32 mat;
    int pad[8]; /* FAKE(pad): frame size */
    int mag;
    int dx, dy, dz;
    int ax, az;
    int scale;

    rot[2] = -a->rz;
    rot[0] = -a->rx;
    rot[1] = -a->ry;
    func_8004BB4C(rot, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&D_800AB3F4);

    dx = (a->x >> 11) - (b->x >> 11);
    dy = (a->y >> 11) - (b->y >> 11);
    dz = (a->z >> 11) - (b->z >> 11);

    ax = abs(dx) + abs(dy) + abs(dz);

    if (ax > 0xAFFF)
        scale = 0x100000;
    else
        scale = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (scale > 0x7FFF) {
        rot[0] = dx >> 8;
        rot[1] = dy >> 8;
        rot[2] = dz >> 8;
    } else {
        rot[0] = dx;
        rot[1] = dy;
        rot[2] = dz;
    }

    RotTrans(rot, m, &mag);

    dx = -m[0];
    dz = m[2];
    dy = m[1];

    mag = SquareRoot0(dx * dx + dz * dz);
    if (mag == 0) mag = 1;

    o->a = ratan2(dy, mag);

    if (dz == 0) dz = 1;

    az = -catan((dx << 12) / dz);
    o->b = az;
    if (dz >= 0) {
        if (dx >= 0) az = az + 0x800;
        else az = az - 0x800;
        o->b = az;
    }

    o->d = scale;
    if (dz > 0) o->d = -scale;

    if (dx == 0) dx = 1;

    dz = -ratan2(dy, dx);
    dz += 0x400;
    if (dz >= 0x800) dz -= 0x1000;
    if (dz < -0x800) dz += 0x1000;

    o->c = dz;
}


void func_8004BEB4(int *a, int *b, int *c, int *d) {
    int pad[26]; /* FAKE(pad): frame size */
    int v3[4];
    short sv[4];
    int mat[8];
    int out[2];

    sv[0] = a[4];
    sv[1] = a[5];
    sv[2] = a[6];
    RotMatrixYXZ(sv, mat);

    SetRotMatrix(mat);
    mat[7] = 0;
    mat[6] = 0;
    mat[5] = 0;
    SetTransMatrix(mat);

    sv[0] = b[0] >> 11;
    sv[1] = b[1] >> 11;
    sv[2] = b[2] >> 11;
    RotTrans(sv, v3, out);

    d[0] = a[0] + (v3[0] << 11);
    d[1] = a[1] + (v3[1] << 11);
    d[2] = a[2] + (v3[2] << 11);

    *(V4 *)&d[4] = *(V4 *)&a[4];

    d[6] = d[6] + c[2];
    if (d[6] < -0x800)
        d[6] = d[6] + 0x1000;
    else if (d[6] >= 0x800)
        d[6] = d[6] - 0x1000;

    d[5] = d[5] + c[1];
    if (d[5] < -0x800)
        d[5] = d[5] + 0x1000;
    else if (d[5] >= 0x800)
        d[5] = d[5] - 0x1000;

    d[4] = d[4] + c[0];
    func_8004C064(&d[4]);
}

void func_8004C064(int *a) {
    if (a[0] >= 0x400) {
        a[0] = 0x800 - a[0];
        a[1] += 0x800;
        if (a[1] < -0x800) a[1] += 0x1000;
        else if (a[1] >= 0x800) a[1] -= 0x1000;
        a[2] += 0x800;
        if (a[2] < -0x800) a[2] += 0x1000;
        else if (a[2] >= 0x800) a[2] -= 0x1000;
    }
    if (a[0] < -0x400) {
        a[0] = -0x800 - a[0];
        a[1] += 0x800;
        if (a[1] < -0x800) a[1] += 0x1000;
        else if (a[1] >= 0x800) a[1] -= 0x1000;
        a[2] += 0x800;
        if (a[2] < -0x800) a[2] += 0x1000;
        else if (a[2] >= 0x800) a[2] -= 0x1000;
    }
}

#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* State 0 clears the rates at 0x44, 0x48 and 0x4C and enters 1; state 1 moves each rate by at most 2 toward a target derived from b and the limits, adds it to 0x34, 0x38 or 0x3C (angles wrapped) and flags 0x10000 at 0xA0 while turning. Returns the sign bit of b[4]. */
int func_8004C160(Actor *p, int a, void *b, int c, int d, int e, int f, int g, int h)
{
    int t, v, w0, w1, w2, w3, w4, w5, w6;

    switch (p->st[a]) {
    case 0:
        ((int *)p)[17] = 0;
        ((int *)p)[18] = 0;
        p->f4C = 0;
        p->st[a] = 1;
        break;
    case 1:
        t = ((int *)b)[1];
        if (ABS(t) >= 0x1C8) {
            if (t < 0)
                w0 = -g;
            else
                w0 = g;
        } else {
            w0 = g * t / 455;
            if (ABS(w0) < 0x22) {
                w0 = 0x22;
                if (t < 0)
                    w0 = -0x22;
            }
            if (ABS(((int *)b)[1]) < 0xB)
                w0 = 0;
        }
        w0 -= p->f3C;
        if (w0 < 0)
            h = -h;
        w0 = ABS(w0);
        if (h * h / 4 >= w0) {
            if (w0 < 3)
                h = 0;
            else if (h < 0)
                h = -2;
            else
                h = 2;
        }
        v = p->f4C;
        w1 = v - h;
        if (ABS(w1) < 2)
            p->f4C = h;
        else if (w1 >= 0)
            p->f4C = v - 2;
        else
            p->f4C = v + 2;
        v = p->f3C + p->f4C;
        p->f3C = v;
        if (v < -0x800)
            p->f3C = v + 0x1000;
        else if (v >= 0x800)
            p->f3C = v - 0x1000;

        v = p->f3C;
        t = f * v / 1024;
        if (t == 0) {
            t = 1;
            if (v < 0)
                t = -1;
        }
        w2 = ABS(((int *)b)[1]);
        if (t * t / 4 >= w2)
            t = 0;
        v = ((int *)p)[18];
        w3 = v - t;
        if (ABS(w3) < 2)
            ((int *)p)[18] = t;
        else if (w3 >= 0)
            ((int *)p)[18] = v - 2;
        else
            ((int *)p)[18] = v + 2;
        v = p->f38 + ((int *)p)[18];
        p->f38 = v;
        if (v < -0x800)
            p->f38 = v + 0x1000;
        else if (v >= 0x800)
            p->f38 = v - 0x1000;

        v = ABS(c >> 11);
        if (v < 12000)
            v = d * v / 12000;
        else
            v = d;
        if (c > 0)
            v = -v;
        w4 = p->f3C;
        if (ABS(w4) > 0x400)
            t = e * ABS(0x800 - w4) / 1024;
        else
            t = e * ABS(0x400 - w4) / 1024;
        if (t == 0)
            t = 1;
        v -= p->f34;
        if (v < 0)
            t = -t;
        w5 = ABS(v);
        if (w5 < t * t / 4) {
            if (w5 >= 3)
                t = (v < 0) ? -2 : 2;
            else
                t = 0;
        }
        v = ((int *)p)[17];
        w6 = v - t;
        if (ABS(w6) < 2)
            ((int *)p)[17] = t;
        else if (w6 >= 0)
            ((int *)p)[17] = v - 2;
        else
            ((int *)p)[17] = v + 2;
        p->f34 = p->f34 + ((int *)p)[17];
        func_8004C064(&p->f34);
        if (p->f4C != 0 || ((int *)p)[18] != 0)
            p->fA0 |= 0x10000;
        break;
    }
    return ((unsigned int *)b)[4] >> 31;
}

/* Speed ramp in state slot a: steps f44 by 2 toward a speed scaled by c,
   adds it to f34 and to the distance f114, then eases f44 to +-2 and
   returns 1 once f114 reaches f134. */
int func_8004C5E4(Actor *p, int a, int b, int c)
{
    int fc;
    int spd;
    int prod; /* FAKE(pad): unused local; purpose unknown */
    int d;
    int t;
    int cond;
    int stv;


    fc = p->f3C;
    if (abs(fc) >= 0x401) {
        t = 0x800 - fc;
        if (t < 0)
            t = fc - 0x800;
    } else {
        t = 0x400 - fc;
        if (t < 0)
            t = fc - 0x400;
    }
    spd = c * t / 1024;
    if (spd == 0)
        spd = 1;
    if (p->f134 < 0)
        spd = -spd;

    stv = p->st[a];
    switch (stv) {
    case 0:
        p->f44 = 0;
        p->f114 = 0;
        p->st[a] = 1;
        break;
    case 1: {
        int d1 = p->f44 - spd;
        if (abs(d1) < 2) {
            p->f44 = spd;
        } else if (d1 >= 0) {
            p->f44 = p->f44 - 2;
        } else {
            p->f44 = p->f44 + 2;
        }

        p->f34 = p->f34 + p->f44;
        func_8004C064(&p->f34);
        p->fA0 |= 0x10000;
        p->f114 = p->f114 + p->f44;

        if (p->f134 > 0)
            cond = p->f114 < p->f134 - spd * spd / 4;
        else
            cond = p->f134 + spd * spd / 4 < p->f114;

        if (!cond) {
            p->st[a] = 2;
        } else if (abs(p->f34) > b - spd * spd / 4) {
            p->f114 = p->f134;
            p->st[a] = 2;
        }
        break;
    }
    case 2:
        if (spd < 0) {
            int k = -2;
            int e = p->f44 - k;

            if (abs(e) <= 0) {
                p->f44 = k;
            } else if (e < 0) {
                p->f44 = p->f44 + 1;
            } else {
                p->f44 = p->f44 - 1;
            }
            d = e;
        } else {
            int e = p->f44 - 2;

            if (abs(e) <= 0) {
                p->f44 = stv;
            } else if (e >= 0) {
                p->f44 = p->f44 - 1;
            } else {
                p->f44 = p->f44 + 1;
            }
            d = e;
        }

        if (p->f134 > 0) {
            if (d != 0 || p->f114 < p->f134)
                goto integrate; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        } else {
            if (d != 0 || p->f134 < p->f114)
                goto integrate;
        }
        p->st[a] = 0;
        return 1;
    integrate:
        p->f34 = p->f34 + p->f44;
        func_8004C064(&p->f34);
        p->fA0 |= 0x10000;
        p->f114 = p->f114 + p->f44;
        break;
    }
    return 0;
}

#define STEP(x, t) { int w_ = (x) - (t); if (abs(w_) < 1) (x) = (t); else if (w_ < 0) (x) = (x) + 1; else (x) = (x) - 1; }

/* Slot i of p. State 0 clears 0x44 and 0x128 and enters 1, unless 0x148
   is 0 (returns 1). State 1 slows rate by steps as the distance from 0x128
   to 0x148 shrinks, sets the target 0x134 from sp, moves the rate at 0x44
   by one toward what reaches it, adds that to the angle at 0x34 (wrapped)
   and advances 0x128 by 0x5C; it enters 2 once the remaining distance is
   within reach. State 2 advances 0x128 and returns 1, back in state 0,
   when func_8004D13C(p, rate) does. */
int func_8004C940(Actor *p, int i, int sp, int rate)
{
    int d, ad, v, w, lim, ang, t3; /* FAKE(pad): unused local; purpose unknown */

    switch (p->st[i]) {
    case 0:
        p->f44 = 0;
        p->f128 = 0;
        if (p->f148 == 0)
            return 1;
        p->st[i] = 1;
    case 1:
        d = p->f148 - p->f128;
        if (d > 0)
            sp = -sp;
        ad = abs(d);
        if (ad < 0x9C4000) rate = rate * 75 / 100;
        if (ad < 0x7D0000) rate = rate * 75 / 100;
        if (ad < 0x5DC000) rate = rate * 75 / 100;
        if (ad < 0x3E8000) rate = rate * 75 / 100;
        if (ad < 0x1F4000) rate = rate * 75 / 100;
        if (ad < 0xFA000) rate = rate * 75 / 100;
        if (ad < 0x64000) rate = rate * 75 / 100;
        if (rate == 0)
            rate = 1;
        ang = p->f3C;
        t3 = p->f34;
        if (rate != 0)
            v = abs(p->f5C * t3 / rate);
        else
            v = abs(p->f5C * t3);
        if (v != 0)
            lim = (ABS(p->f148 - p->f128) << 7) / v;
        else
            lim = ABS(p->f148 - p->f128) << 7;
        if (lim < 0)
            lim = 0x7FFFFFFF;
        v = abs((p->f34 << 7) / rate);
        if (v >= lim && v != 0)
            p->f134 = sp * lim / v;
        else
            p->f134 = sp;
        ang = abs(ang);
        if (ang > 0x400)
            ang = 0x800 - ang;
        ang = 0x400 - ang;
        rate = rate * ang / 1024;
        if (rate <= 0)
            rate = 1;
        sp = p->f134;
        if (t3 - sp > 0)
            rate = -rate;
        if (rate * rate / 2 < ABS(t3 - sp)) {
            STEP(p->f44, rate);
        } else if (rate < 0) {
            int t = -1;
            STEP(p->f44, t);
        } else {
            int t = 1;
            STEP(p->f44, t);
        }
        v = p->f34 + p->f44;
        p->f34 = v;
        if (v < -0x800)
            p->f34 = v + 0x1000;
        else if (v >= 0x800)
            p->f34 = v - 0x1000;
        p->fA0 |= 0x10000;
        p->f128 = p->f128 + p->f5C;
        if (p->f148 >= 0 && t3 <= 0) {
            if (p->f148 - abs(p->f5C * p->f34 / rate) < p->f128) {
                p->f44 = 0;
                p->st[i] = 2;
            }
        } else if (p->f148 <= 0 && t3 >= 0) {
            if (p->f128 < p->f148 + abs(p->f5C * p->f34 / rate)) {
                p->f44 = 0;
                p->st[i] = 2;
            }
        }
        break;
    case 2:
        p->f128 = p->f128 + p->f5C;
        if (func_8004D13C((int)p, rate)) {
            p->st[i] = 0;
            return 1;
        }
        break;
    }
    return 0;
}

int func_8004CF84(int a, int b, int c) { int x = func_8004CFD0(a, c); return x & func_8004D13C(a, b); }

/* Moves the angle at +0x3C by the rate at +0x4C, which is stepped toward a1
   (or toward +-3 when the angle is near zero), and wraps the angle to
   +-0x800. Returns 1 and clears both when the angle is within 3 of zero. */
int func_8004CFD0(int a0, int a1)
{
    int apos;
    int pos;
    int q;

    pos = *(int *)(a0 + 0x3C);
    apos = abs(pos);

    if (apos < 4) {
        *(int *)(a0 + 0x4C) = 0;
        *(int *)(a0 + 0x3C) = 0;
        return 1;
    }

    if (pos > 0)
        a1 = -a1;

    q = a1 * a1;
    q = q / 6;

    if (q < apos) {
        int m;
        pos = *(int *)(a0 + 0x4C);
        apos = pos - a1;
        m = abs(apos);
        if (m < 5)
            *(int *)(a0 + 0x4C) = a1;
        else if (apos < 0)
            *(int *)(a0 + 0x4C) = pos + 5;
        else
            *(int *)(a0 + 0x4C) = pos - 5;
    } else if (a1 < 0) {
        int m;
        a1 = *(int *)(a0 + 0x4C);
        pos = a1 + 3;
        apos = -3;
        m = abs(pos);
        if (m < 3) {
            *(int *)(a0 + 0x4C) = apos;
        } else if (pos >= 0)
            *(int *)(a0 + 0x4C) = a1 - 3;
        else
            *(int *)(a0 + 0x4C) = pos;
    } else {
        int m;
        a1 = *(int *)(a0 + 0x4C);
        pos = a1 - 3;
        apos = 3;
        m = abs(pos);
        if (m < 3) {
            *(int *)(a0 + 0x4C) = apos;
        } else if (pos < 0)
            *(int *)(a0 + 0x4C) = a1 + 3;
        else
            *(int *)(a0 + 0x4C) = pos;
    }

    pos = *(int *)(a0 + 0x3C) + *(int *)(a0 + 0x4C);
    *(int *)(a0 + 0x3C) = pos;
    if (pos < -0x800)
        *(int *)(a0 + 0x3C) = pos + 0x1000;
    else if (pos >= 0x800)
        *(int *)(a0 + 0x3C) = pos - 0x1000;

    return 0;
}

/* Moves the value at +0x34 by the rate at +0x44, which is stepped toward a1
   scaled by the angle at +0x3C (or toward +-2 when a1 is small), and wraps the
   value to +-0x800. Sets bit 0x10000 in +0xA0; returns 1 and clears both when
   the value is within 3 of zero. */
int func_8004D13C(int a0, int a1)
{
    int apos;
    int pos;
    int ang;
    int q;

    pos = *(int *)(a0 + 0x34);
    ang = *(int *)(a0 + 0x3C);
    apos = abs(pos);

    if (apos < 4) {
        *(int *)(a0 + 0x44) = 0;
        *(int *)(a0 + 0x34) = 0;
        *(int *)(a0 + 0xA0) |= 0x10000;
        return 1;
    } else {
        ang = abs(ang);
        if (ang > 0x400)
            ang = 0x800 - ang;
        ang = 0x400 - ang;
        a1 = a1 * ang / 1024;
        if (a1 <= 0)
            a1 = 1;
        if (pos > 0)
            a1 = -a1;
        q = a1 * a1 / 4;
        if (q < apos) {
            pos = *(int *)(a0 + 0x44);
            ang = pos - a1;
            if (abs(ang) < 4)
                *(int *)(a0 + 0x44) = a1;
            else if (ang < 0)
                *(int *)(a0 + 0x44) = pos + 4;
            else
                *(int *)(a0 + 0x44) = pos - 4;
        } else if (a1 < 0) {
            pos = *(int *)(a0 + 0x44);
            a1 = pos + 2;
            ang = -2;
            if (abs(a1) < 2)
                *(int *)(a0 + 0x44) = ang;
            else if (a1 >= 0)
                *(int *)(a0 + 0x44) = pos - 2;
            else
                *(int *)(a0 + 0x44) = a1;
        } else {
            pos = *(int *)(a0 + 0x44);
            a1 = pos - 2;
            ang = 2;
            if (abs(a1) < 2)
                *(int *)(a0 + 0x44) = ang;
            else if (a1 < 0)
                *(int *)(a0 + 0x44) = pos + 2;
            else
                *(int *)(a0 + 0x44) = a1;
        }
        a1 = *(int *)(a0 + 0x34) + *(int *)(a0 + 0x44);
        *(int *)(a0 + 0x34) = a1;
        if (a1 < -0x800)
            *(int *)(a0 + 0x34) = a1 + 0x1000;
        else if (a1 >= 0x800)
            *(int *)(a0 + 0x34) = a1 - 0x1000;
    }
    *(int *)(a0 + 0xA0) |= 0x10000;
    return 0;
}

/* Slot i of p. State 0 clears 0x48, 0x118, 0x4C and 0x11C and enters 1.
   State 1 moves the rate at 0x48 by up to 2 toward sp (scaled by 0x3C),
   adds it to the angle at 0x38 (wrapped) and to 0x118, and enters 2 near
   0x138; state 2 eases the rate to +-2 and returns 1, back in state 0, once
   0x118 reaches 0x138. Then the rate at 0x4C is moved toward a value from
   tgt and the distance left, and added to 0x3C (wrapped) and 0x11C. */
int func_8004D300(Actor *p, int i, int sp, int tgt, int acc)
{
    int b;
    int d;
    int x;
    int v;
    int dist;
    int h;
    int k;

    b = p->f3C;
    sp = sp * b / 1024;
    if (sp == 0) {
        sp = 1;
        if (b < 0)
            sp = -1;
    }

    switch (p->st[i]) {
    case 0:
        p->f48 = 0;
        p->f118 = 0;
        p->f4C = 0;
        p->f11C = 0;
        p->st[i] = 1;
        break;

    case 1:
        v = p->f48;
        d = v - sp;
        x = d >= 0 ? d : -d;
        if (x < 2) {
            p->f48 = sp;
        } else if (d >= 0) {
            p->f48 = v - 2;
        } else {
            p->f48 = v + 2;
        }

        v = p->f38 + p->f48;
        p->f38 = v;
        if (v < -0x800)
            p->f38 = v + 0x1000;
        else if (v >= 0x800)
            p->f38 = v - 0x1000;

        p->fA0 = p->fA0 | 0x10000;
        p->f118 = p->f118 + p->f48;

        if (p->f138 > 0) {
            if (p->f118 >= p->f138 - sp * sp / 4)
                p->st[i] = 2;
        } else {
            if (p->f138 + sp * sp / 4 >= p->f118)
                p->st[i] = 2;
        }
        break;

    case 2:
        if (sp < 0) {
            h = -2;
            d = p->f48 - h;
            x = d >= 0 ? d : -d;
            if (x <= 0) {
                p->f48 = h;
            } else if (d < 0) {
                p->f48 = p->f48 + 1;
            } else {
                p->f48 = p->f48 - 1;
            }
            dist = d;
        } else {
            sp = p->f48 - 2;
            x = sp >= 0 ? sp : -sp;
            if (x <= 0) {
                p->f48 = 2;
            } else if (sp >= 0) {
                p->f48 = p->f48 - 1;
            } else {
                p->f48 = p->f48 + 1;
            }
            dist = sp;
        }

        if (p->f138 > 0) {
            if (dist != 0)
                goto move; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
            if (p->f118 < p->f138)
                goto move;
        } else {
            if (dist != 0)
                goto move;
            if (p->f138 < p->f118)
                goto move;
        }
        p->st[i] = 0;
        return 1;

    move:
        v = p->f38 + p->f48;
        p->f38 = v;
        if (v < -0x800)
            p->f38 = v + 0x1000;
        else if (v >= 0x800)
            p->f38 = v - 0x1000;
        p->fA0 = p->fA0 | 0x10000;
        p->f118 = p->f118 + p->f48;
        break;
    }

    if (((p->f138 - p->f118) >= 0 ? (p->f138 - p->f118) : -(p->f138 - p->f118)) >= 0x2AB) {
        if (p->f138 < 0)
            tgt = -tgt;
    } else {
        tgt = tgt * (p->f138 - p->f118) / 682;
        if ((tgt >= 0 ? tgt : -tgt) < 0xAA) {
            tgt = 0xAA;
            if (p->f138 < 0)
                tgt = -0xAA;
        }
    }
    v = tgt - p->f3C;
    p->f13C = tgt;
    if (v < 0)
        acc = -acc;
    v = (v >= 0 ? v : -v);
    if (acc * acc / 4 < v) {
        v = p->f4C;
        d = v - acc;
        x = d >= 0 ? d : -d;
        if (x < 2) {
            p->f4C = acc;
        } else if (d >= 0) {
            p->f4C = v - 2;
        } else {
            p->f4C = v + 2;
        }
        v = p->f3C + p->f4C;
        p->f3C = v;
        if (v < -0x800)
            p->f3C = v + 0x1000;
        else if (v >= 0x800)
            p->f3C = v - 0x1000;
        p->f11C = p->f11C + p->f4C;
    } else {
        if (acc < 0) {
            k = -2;
            d = p->f4C;
            v = d - k;
            x = v >= 0 ? v : -v;
            if (x < 2) {
                p->f4C = k;
            } else if (v < 0) {
                p->f4C = d + 2;
            } else {
                p->f4C = d - 2;
            }
        } else {
            k = 2;
            d = p->f4C;
            v = d - k;
            x = v >= 0 ? v : -v;
            if (x < 2) {
                p->f4C = k;
            } else if (v < 0) {
                p->f4C = d + 2;
            } else {
                p->f4C = d - 2;
            }
        }
        v = p->f3C + p->f4C;
        p->f3C = v;
        if (v < -0x800)
            p->f3C = v + 0x1000;
        else if (v >= 0x800)
            p->f3C = v - 0x1000;
        p->f11C = p->f11C + p->f4C;
    }
    return 0;
}

/* Three-state ramp of W(0x48) toward dir for state slot idx, added to W(0x38) (wrapped to +-0x800) and W(0x118); returns 1 when state 2 finishes. */
int func_8004D7E0(Actor *p, int idx, int dir)
{
    int cur, d, t, x, np, c;

    if (dir == 0)
        dir = 1;
    if (W(0x138) < 0)
        dir = -dir;

    switch (STATE) {
    case 0:
        W(0x48) = 0;
        W(0x118) = 0;
        STATE = 1;
        break;

    case 1:
        cur = W(0x48);
        d = cur - dir;
        if (abs(d) <= 0) {
            W(0x48) = dir;
        } else {
            t = cur - 1;
            if (d < 0)
                t = cur + 1;
            W(0x48) = t;
        }

        np = W(0x38) + W(0x48);
        W(0x38) = np;
        if (np < -0x800)
            W(0x38) = np + 0x1000;
        else if (np >= 0x800)
            W(0x38) = np - 0x1000;

        W(0xA0) |= 0x10000;
        {
            int s = W(0x118) + W(0x48);
            int e;
            W(0x118) = s;
            e = W(0x138);
            if (e > 0 ? s < e - dir * dir / 4 : e + dir * dir / 4 < s)
                return 0;
        }
        STATE = 2;
        break;

    case 2:
        if (dir < 0) {
            c = W(0x48);
            x = c + 1;
            if (abs(x) <= 0) {
                dir = -1;
                goto set; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
            } else if (x < 0) {
                W(0x48) = x;
            } else {
                W(0x48) = c - 1;
            }
        } else {
            c = W(0x48);
            x = c - 1;
            if (abs(x) <= 0) {
                dir = 1;
            set:
                W(0x48) = dir;
            } else if (x < 0) {
                W(0x48) = c + 1;
            } else {
                W(0x48) = x;
            }
        }

        t = x;
        x = W(0x138);
        if (x > 0) {
            if (t != 0 || W(0x118) < x)
                goto update;
        } else {
            if (t != 0 || x < W(0x118))
                goto update;
        }
        STATE = 0;
        return 1;

    update:
        np = W(0x38) + W(0x48);
        W(0x38) = np;
        if (np < -0x800)
            W(0x38) = np + 0x1000;
        else if (np >= 0x800)
            W(0x38) = np - 0x1000;

        W(0xA0) |= 0x10000;
        W(0x118) += W(0x48);
        break;
    }

    return 0;
}

/* Three-state step of the record at base (state short at 0xE4 + index * 2):
   state 0 wraps and clamps the target at 0x13C; 1 eases 0x4C towards speed
   while 0x11C moves to the target, eases 0x44 towards a rate scaled by the
   remaining distance while 0x114 moves to 0x134, sets 0x48 and 0xA4 from the
   angle at 0x3C, and counts 0x154 down before moving to state 2; state 2
   resets and returns 1. */
int func_8004DA70(char *base, int index, int rate, int speed)
{
    char *p;
    int t;
    int d;
    int k;
    int w3C;
    int a, b;

    p = (char *)(index * 2 + (u32)base);
    switch (*(short *)(p + 0xE4)) {
    case 0:
        t = *(int *)(base + 0x13C) - *(int *)(base + 0x3C);
        *(int *)(base + 0x44) = 0;
        *(int *)(base + 0x48) = 0;
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0xA4) = 0;
        *(int *)(base + 0x114) = 0;
        *(int *)(base + 0x11C) = 0;
        *(int *)(base + 0x13C) = t;
        if (t < -0x800)
            *(int *)(base + 0x13C) = t + 0x1000;
        else if (t >= 0x800)
            *(int *)(base + 0x13C) = t - 0x1000;
        t = *(int *)(base + 0x13C);
        if (abs(t) > 0x400) {
            if (t < 0)
                *(int *)(base + 0x13C) = -0x400;
            else
                *(int *)(base + 0x13C) = 0x400;
        }
        *(short *)(index * 2 + base + 0xE4) = 1;
        break;

    case 1:
        {
        int t1 = *(int *)(base + 0x11C);
        if (t1 != 0) {
            if (abs(t1) >= abs(*(int *)(base + 0x13C)) - speed * speed / 4)
                speed = 0;
        }
        }
        if (*(int *)(base + 0x13C) < 0)
            speed = -speed;
        {
        int d4C = *(int *)(base + 0x4C) - speed;
        if (abs(d4C) < 2) {
            *(int *)(base + 0x4C) = speed;
        } else if (d4C < 0) {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) + 2;
        } else {
            *(int *)(base + 0x4C) = *(int *)(base + 0x4C) - 2;
        }
        }
        *(int *)(base + 0x11C) += *(int *)(base + 0x4C);
        d = *(int *)(base + 0x13C) - *(int *)(base + 0x11C);
        if (d < 0)
            d = *(int *)(base + 0x11C) - *(int *)(base + 0x13C);
        if (d < 0x200)
            k = (0x200 - d) * 8;
        else
            k = 0;
        rate *= k;
        rate /= 0x1000;
        if (rate == 0)
            rate = 1;

        {
        int t2 = *(int *)(base + 0x114);
        if (t2 != 0) {
            if (abs(t2) >= abs(*(int *)(base + 0x134)) - rate * rate / 4)
                rate = 0;
        }
        }
        if (*(int *)(base + 0x134) < 0)
            rate = -rate;
        {
        int d44 = *(int *)(base + 0x44) - rate;
        if (abs(d44) < 2) {
            *(int *)(base + 0x44) = rate;
        } else if (d44 < 0) {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) + 2;
        } else {
            *(int *)(base + 0x44) = *(int *)(base + 0x44) - 2;
        }
        }
        *(int *)(base + 0x114) += *(int *)(base + 0x44);
        w3C = *(int *)(base + 0x3C);
        a = abs(w3C);
        if (a > 0x400)
            a = 0x800 - a;
        b = a;
        a = b * (0x1000 - k);
        a /= 0x1000;
        b = b * (0x800 - abs(*(int *)(base + 0x34)));
        b /= 0x800;
        if (w3C < 0) {
            a = -a;
            b = -b;
        }
        *(int *)(base + 0x48) = a / 256;
        *(int *)(base + 0xA4) = b / 128;
        *(int *)(base + 0xA0) |= 0x70000;
        if (*(int *)(base + 0x44) != 0)
            break;
        if (*(int *)(base + 0x4C) != 0)
            return 0;
        if (*(int *)(base + 0x154) == 0)
            *(short *)(index * 2 + base + 0xE4) = 2;
        else
            *(int *)(base + 0x154) = *(int *)(base + 0x154) - 1;
        break;

    case 2:
        *(short *)(p + 0xE4) = 0;
        return 1;
    }
    return 0;
}

int func_8004DE20(int base, int idx, int power, int dir)
{
    int t, spd, vel, ang, accel, diff, adiff, angle;

    switch (*(short *)(base + idx * 2 + 0xE4)) {
    case 0:
        *(int *)(base + 0x4C) = 0;
        *(int *)(base + 0x11C) = 0;
        *(short *)(base + idx * 2 + 0xE4) = 1;
        break;

    case 1:
        spd = power * power;

        t = *(int *)(base + 0x11C);
        vel = (t >= 0) ? t : -t;

        t = dir << 12;
        ang = (t >= 0) ? t : -t;

        if (vel >= ang - spd / 4)
            power = 0;

        if (dir < 0)
            power = -power;

        accel = *(int *)(base + 0x4C);
        diff = accel - power;
        adiff = (diff >= 0) ? diff : -diff;

        if (adiff < 2)
            *(int *)(base + 0x4C) = power;
        else if (diff >= 0)
            *(int *)(base + 0x4C) = accel - 2;
        else
            *(int *)(base + 0x4C) = accel + 2;

        *(int *)(base + 0x11C) = *(int *)(base + 0x11C) + *(int *)(base + 0x4C);
        angle = *(int *)(base + 0x3C) + *(int *)(base + 0x4C);
        *(int *)(base + 0x3C) = angle;
        if (angle < -0x800)
            *(int *)(base + 0x3C) = angle + 0x1000;
        else if (angle >= 0x800)
            *(int *)(base + 0x3C) = angle - 0x1000;

        if (power == 0 && *(int *)(base + 0x4C) == 0)
            *(short *)(base + idx * 2 + 0xE4) = 2;
        break;

    case 2:
        *(short *)(base + idx * 2 + 0xE4) = 0;
        return 1;
    }

    return 0;
}
