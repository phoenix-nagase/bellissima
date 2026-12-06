#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void disp_slots_setup(void)
{
    int i;
    int n;
    u8 *base;
    u32 *q;
    T0 *p;
    u32 t0, t1, t2, t3, t4, t5, t6, t7, t8;
    u32 t9, t10, t11, t12, t13, t14;
    u32 u0, u1, u2, u3;

    for (i = 0; i < 8; i++) {
        disp_slot_set_envs((u8 *)disp_slots + i * 0x6A8);
    }

    dbg_win_count = 0;
    for (i = 4; i < 8; i++) {
        p = (T0 *)((u8 *)disp_slots + i * 0x6A8);
        if (p->flags & 2) {
            n = dbg_win_count;
            dbg_win_list[n] = (uintptr_t)p;
            p->idx = n;
            dbg_win_count = n + 1;
        }
    }

    base = (u8 *)disp_slots;
    q = *(u32 **)(base + 0x3C);

    t0 = q[0];
    t1 = q[1];
    t2 = q[2];
    t3 = q[3];
    t4 = q[4];
    t5 = q[5];
    t6 = q[6];
    t7 = q[7];
    t8 = q[8];
    t9 = q[9];
    t10 = q[10];
    t11 = q[11];
    t12 = q[12];
    t13 = q[13];
    t14 = q[14];

    disp_cur_slot = (char *)base;
    scratch_save_buf = (char *)q;

    *(u32 *)SCRATCHPAD(0) = t0;
    *(u32 *)SCRATCHPAD(0x4) = t1;
    *(u32 *)SCRATCHPAD(0x8) = t2;
    *(u32 *)SCRATCHPAD(0xC) = t3;
    *(u32 *)SCRATCHPAD(0x10) = t4;
    *(u32 *)SCRATCHPAD(0x14) = t5;
    *(u32 *)SCRATCHPAD(0x18) = t6;
    *(u32 *)SCRATCHPAD(0x1C) = t7;
    *(u32 *)SCRATCHPAD(0x20) = t8;
    *(u32 *)SCRATCHPAD(0x24) = t9;
    *(u32 *)SCRATCHPAD(0x28) = t10;
    *(u32 *)SCRATCHPAD(0x2C) = t11;
    *(u32 *)SCRATCHPAD(0x30) = t12;
    *(u32 *)SCRATCHPAD(0x34) = t13;
    *(u32 *)SCRATCHPAD(0x38) = t14;

    u0 = q[15];
    u1 = q[16];
    u2 = q[17];
    u3 = q[18];

    *(u32 *)SCRATCHPAD(0x3C) = u0;
    *(u32 *)SCRATCHPAD(0x40) = u1;
    *(u32 *)SCRATCHPAD(0x44) = u2;
    *(u32 *)SCRATCHPAD(0x48) = u3;
}

/* Links the display's primitives into its ordering table (the optional record
   at +0x180, the sprites at +0x1A8 and +0x188 by flags 0x10 and 0x40, the
   draw environment at +0xF8), draws it, and with flag 8 also links and draws
   the 11 frame quads at +0x1F8 under the draw environment at +0x628, with
   clut 0x7843 when the display's id is dbg_win_hover. */
void disp_slot_draw(void *arg)
{
    char *p = arg;
    char *prim;
    int *rec;
    char *head;
    char *t2;
    int i, d, code;

    prim = *(char **)(p + 0x178 + disp_buf * 4) + 8;

    if (*(int *)(p + 4) & 4) {
        for (i = 0; i < 1; i++) {
            rec = (int *)(*(int *)(p + 0x180 + disp_buf * 4) + i * 0x1C);
            if (*rec == 1) {
                head = *(char **)(p + 0x178 + disp_buf * 4);
                setaddr(rec[6], getaddr(head + 4));
                setaddr(head + 4, (char *)rec + 0x10);
                addPrim(head + 4, (char *)rec + 4);
            }
        }
    }

    if (*(int *)(p + 4) & 0x10)
        addPrim(prim, p + 0x1A8 + disp_buf * 40);

    if (*(int *)(p + 4) & 0x40)
        addPrim(prim, p + 0x188 + disp_buf * 16);

    addPrim(prim, p + 0xF8 + disp_buf * 64);
    DrawOTag((u_long *)(*(int **)(p + 0x178 + disp_buf * 4) + *(int *)(p + 0xC) - 1));

    if (*(int *)(p + 4) & 8) {
        code = 0x7842;
        d = disp_buf;
        t2 = p + 0x568 + d * 4;
        if (*(int *)p == dbg_win_hover)
            code = 0x7843;
        for (i = 0; i < 11; i++) {
            *(u16 *)(p + (d * 440 + i * 40) + 0x206) = code;
            addPrim(t2, p + 0x1F8 + d * 440 + i * 40);
        }
        addPrim(t2, p + 0x628 + disp_buf * 64);
        DrawOTag((u_long *)t2);
    }
}

#define W(o) (*(int *)(p + (o)))
#define H(o) (*(short *)(p + (o)))
#define QW(o) (*(int *)(q + (o)))
#define QH(o) (*(short *)(q + (o)))

/* Clamps the slot's size (+0x18, +0x1C) to 16..640 x 16..480, sets up its two
   draw environments (+0x40, +0x9C) from the position (+0x10, +0x14) and size,
   and with flag 8 a second, larger pair (+0x570, +0x5CC) and the vertex
   coordinates in the two 0x1B8-byte blocks from +0x200. */
void disp_slot_set_envs(void *arg) {
    char *p = arg;
    int x0, y0, cx, cy, x1, y1, w, h, v;
    int wb, hb;
    int i;
    char *q;

    if (W(0x18) < 0x10)
        W(0x18) = 0x10;
    else if (W(0x18) > 0x280)
        W(0x18) = 0x280;
    if (W(0x1C) < 0x10)
        W(0x1C) = 0x10;
    else if (W(0x1C) > 0x1E0)
        W(0x1C) = 0x1E0;

    cx = W(0x10);
    if (W(4) & 8)
        cx += 2;
    x0 = cx;
    if (x0 < 0)
        cx = 0;
    else if (x0 >= disp_w)
        cx = disp_w - 1;

    cy = W(0x14);
    if (W(4) & 8)
        cy += 8;
    y0 = cy;
    if (y0 < 0)
        cy = 0;
    else if (y0 >= disp_h)
        cy = disp_h - 1;

    x1 = x0 + W(0x18);
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= disp_w)
        x1 = disp_w - 1;
    y1 = y0 + W(0x1C);
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= disp_h)
        y1 = disp_h - 1;

    w = x1 - cx + 1;
    h = y1 - cy + 1;
    SetDefDrawEnv((DRAWENV *)(p + 0x40), cx, cy, w, h);
    if (disp_interlace == 0) {
        SetDefDrawEnv((DRAWENV *)(p + 0x9C), cx, disp_h + cy, w, h);
        H(0xA6) = y0 + disp_h;
    } else {
        SetDefDrawEnv((DRAWENV *)(p + 0x9C), cx, cy, w, h);
        H(0xA6) = y0;
    }
    H(0x48) = x0;
    H(0x4A) = y0;
    H(0xA4) = x0;
    if (W(4) & 0x40) {
        H(0x194) = W(0x18);
        H(0x196) = W(0x1C);
        H(0x1A4) = W(0x18);
        H(0x1A6) = W(0x1C);
    } else if (W(4) & 0x80) {
        v = 1 | (W(0x20) << 8) | (W(0x24) << 16) | (W(0x28) << 24);
        W(0x2C) = v;
        W(0xB4) = v;
        W(0x58) = v;
    }
    SetDrawEnv((DR_ENV *)(p + 0xF8), (DRAWENV *)(p + 0x40));
    SetDrawEnv((DR_ENV *)(p + 0x138), (DRAWENV *)(p + 0x9C));

    if (W(4) & 0x10) {
        W(0x1B0) = 0;
        W(0x1B8) = W(0x18);
        W(0x1C0) = W(0x1C) << 16;
        W(0x1C8) = (W(0x1C) << 16) + W(0x18);
        W(0x1D8) = 0;
        W(0x1E0) = W(0x18);
        W(0x1E8) = W(0x1C) << 16;
        W(0x1F0) = (W(0x1C) << 16) + W(0x18);
    }

    if (W(4) & 8) {
        x0 = W(0x10);
        cx = x0;
        if (x0 < 0)
            cx = 0;
        else if (x0 >= disp_w)
            cx = disp_w - 1;
        y0 = W(0x14);
        cy = y0;
        if (y0 < 0)
            cy = 0;
        else if (y0 >= disp_h)
            cy = disp_h - 1;
        x1 = x0 + W(0x18) + 4;
        if (x1 < 0)
            x1 = 0;
        if (x1 >= disp_w)
            x1 = disp_w - 1;
        y1 = y0 + W(0x1C) + 10;
        if (y1 < 0)
            y1 = 0;
        if (y1 >= disp_h)
            y1 = disp_h - 1;
        wb = x1 - cx + 1;
        hb = y1 - cy + 1;
        SetDefDrawEnv((DRAWENV *)(p + 0x570), cx, cy, wb, hb);
        if (disp_interlace == 0) {
            SetDefDrawEnv((DRAWENV *)(p + 0x5CC), cx, disp_h + cy, wb, hb);
            H(0x5D6) = y0 + disp_h;
        } else {
            SetDefDrawEnv((DRAWENV *)(p + 0x5CC), cx, cy, wb, hb);
            H(0x5D6) = y0;
        }
        H(0x578) = x0;
        H(0x57A) = y0;
        H(0x5D4) = x0;
        SetDrawEnv((DR_ENV *)(p + 0x628), (DRAWENV *)(p + 0x570));
        SetDrawEnv((DR_ENV *)(p + 0x668), (DRAWENV *)(p + 0x5CC));
        for (i = 0; i < 2; i++) {
            q = p + i * 0x1B8;
            QH(0x200) = 2;
            QH(0x202) = 2;
            QH(0x208) = 8;
            QH(0x20A) = 2;
            QH(0x210) = 2;
            QH(0x212) = 8;
            QH(0x218) = 8;
            QH(0x21A) = 8;
            QH(0x228) = 8;
            QH(0x22A) = 2;
            QH(0x230) = W(0x18) - 4;
            QH(0x232) = 2;
            QH(0x238) = 8;
            QH(0x23A) = 8;
            QH(0x240) = W(0x18) - 4;
            QH(0x242) = 8;
            QH(0x250) = W(0x18) - 4;
            QH(0x252) = 2;
            QH(0x258) = W(0x18) + 2;
            QH(0x25A) = 2;
            QH(0x260) = W(0x18) - 4;
            QH(0x262) = 8;
            QH(0x268) = W(0x18) + 2;
            QH(0x26A) = 8;
            QW(0x278) = 0;
            QW(0x280) = 8;
            QW(0x288) = 0x80000;
            QW(0x290) = 0x80008;
            QH(0x2A0) = 8;
            QH(0x2A2) = 0;
            QH(0x2A8) = W(0x18) - 4;
            QH(0x2AA) = 0;
            QH(0x2B0) = 8;
            QH(0x2B2) = 8;
            QH(0x2B8) = W(0x18) - 4;
            QH(0x2BA) = 8;
            QH(0x2C8) = W(0x18) - 4;
            QH(0x2CA) = 0;
            QH(0x2D0) = W(0x18) + 4;
            QH(0x2D2) = 0;
            QH(0x2D8) = W(0x18) - 4;
            QH(0x2DA) = 8;
            QH(0x2E0) = W(0x18) + 4;
            QH(0x2E2) = 8;
            QH(0x2F0) = 0;
            QH(0x2F2) = 8;
            QH(0x2F8) = 8;
            QH(0x2FA) = 8;
            QH(0x300) = 0;
            QH(0x302) = W(0x1C) + 2;
            QH(0x308) = 8;
            QH(0x30A) = W(0x1C) + 2;
            QH(0x318) = W(0x18) - 4;
            QH(0x31A) = 8;
            QH(0x320) = W(0x18) + 4;
            QH(0x322) = 8;
            QH(0x328) = W(0x18) - 4;
            QH(0x32A) = W(0x1C) + 2;
            QH(0x330) = W(0x18) + 4;
            QH(0x332) = W(0x1C) + 2;
            QH(0x340) = 0;
            QH(0x342) = W(0x1C) + 2;
            QH(0x348) = 8;
            QH(0x34A) = W(0x1C) + 2;
            QH(0x350) = 0;
            QH(0x352) = W(0x1C) + 10;
            QH(0x358) = 8;
            QH(0x35A) = W(0x1C) + 10;
            QH(0x368) = 8;
            QH(0x36A) = W(0x1C) + 2;
            QH(0x370) = W(0x18) - 4;
            QH(0x372) = W(0x1C) + 2;
            QH(0x378) = 8;
            QH(0x37A) = W(0x1C) + 10;
            QH(0x380) = W(0x18) - 4;
            QH(0x382) = W(0x1C) + 10;
            QH(0x390) = W(0x18) - 4;
            QH(0x392) = W(0x1C) + 2;
            QH(0x398) = W(0x18) + 4;
            QH(0x39A) = W(0x1C) + 2;
            QH(0x3A0) = W(0x18) - 4;
            QH(0x3A2) = W(0x1C) + 10;
            QH(0x3A8) = W(0x18) + 4;
            QH(0x3AA) = W(0x1C) + 10;
        }
    }
}

#undef W
#undef H
#undef QW
#undef QH

void disp_slot_close(char *p)
{
    int flags;
    int arg;
    int idx;
    int i;
    int j;
    int n;
    int end;
    int *t;
    int *r;
    int *rec;
    int **q;

    flags = *(int *)(p + 4);
    arg = *(int *)(p + 0xC);
    flags &= ~3;
    idx = disp_buf;
    *(int *)(p + 4) = flags | 0x100;
    t = *(int **)(p + 0x178 + idx * 4);
    ClearOTagR((u_long *)t, arg);

    if (*(int *)(p + 4) & 4) {
        for (i = 0; i < 1; i++) {
            rec = (int *)(*(int *)(p + 0x180 + disp_buf * 4) + i * 0x1C);
            if (*rec == 1) {
                ClearOTagR((u_long *)((char *)rec + 0x10), 2);
                *rec = 0;
            }
        }
    }

    if (*(int *)(p + 4) & 8)
        ClearOTagR((void *)(p + 0x568 + disp_buf * 4), 1);

    j = *(int *)(p + 8);
    if (j >= 0) {
        i = j;
        n = dbg_win_count - 1;
        if (i < n) {
            end = n;
            q = (int **)((i << 2) + (intptr_t)dbg_win_list);
            do {
                r = q[1];
                q[0] = r;
                r[2] = r[2] - 1;
                i++;
                q++;
            } while (i < end);
        }
        dbg_win_count = dbg_win_count - 1;
    }
}
