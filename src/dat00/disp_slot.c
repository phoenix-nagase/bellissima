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
            dbg_win_list[n] = (char *)p;
            p->idx = n;
            dbg_win_count = n + 1;
        }
    }

    base = (u8 *)disp_slots;
    q = (u32 *)((DispSlot *)base)->rec;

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
    DispSlot *p = arg;
    char *prim;
    int *rec;
    char *head;
    char *t2;
    int i, d, code;

    prim = (char *)p->ot[disp_buf] + 8;

    if (p->flags & 4) {
        for (i = 0; i < 1; i++) {
            rec = (int *)((intptr_t)p->mode[disp_buf] + i * 0x1C);
            if (*rec == 1) {
                head = (char *)p->ot[disp_buf];
                setaddr(rec[6], getaddr(head + 4));
                setaddr(head + 4, (char *)rec + 0x10);
                addPrim(head + 4, (char *)rec + 4);
            }
        }
    }

    if (p->flags & 0x10)
        addPrim(prim, &p->ft[disp_buf]);

    if (p->flags & 0x40)
        addPrim(prim, p->tile[disp_buf]);

    addPrim(prim, p->drenv[disp_buf]);
    DrawOTag((u_long *)((int *)p->ot[disp_buf] + p->depth - 1));

    if (p->flags & 8) {
        code = 0x7842;
        d = disp_buf;
        t2 = (char *)&p->ot1[d];
        if (p->id == dbg_win_hover)
            code = 0x7843;
        for (i = 0; i < 11; i++) {
            p->digit[d][i].uv0.b.c = code;
            addPrim(t2, (char *)p + 0x1F8 + d * 440 + i * 40);
        }
        addPrim(t2, p->drenv2[disp_buf]);
        DrawOTag((u_long *)t2);
    }
}

#define W(o) (*(int *)((char *)p + (o)))
#define H(o) (*(short *)((char *)p + (o)))
#define QW(o) (*(int *)(q + (o)))
#define QH(o) (*(short *)(q + (o)))

/* Clamps the slot's size (+0x18, +0x1C) to 16..640 x 16..480, sets up its two
   draw environments (+0x40, +0x9C) from the position (+0x10, +0x14) and size,
   and with flag 8 a second, larger pair (+0x570, +0x5CC) and the vertex
   coordinates in the two 0x1B8-byte blocks from +0x200. */
void disp_slot_set_envs(void *arg) {
    DispSlot *p = arg;
    int x0, y0, cx, cy, x1, y1, w, h, v;
    int wb, hb;
    int i;
    char *q;

    if (p->w < 0x10)
        p->w = 0x10;
    else if (p->w > 0x280)
        p->w = 0x280;
    if (p->h < 0x10)
        p->h = 0x10;
    else if (p->h > 0x1E0)
        p->h = 0x1E0;

    cx = p->x;
    if (p->flags & 8)
        cx += 2;
    x0 = cx;
    if (x0 < 0)
        cx = 0;
    else if (x0 >= disp_w)
        cx = disp_w - 1;

    cy = p->y;
    if (p->flags & 8)
        cy += 8;
    y0 = cy;
    if (y0 < 0)
        cy = 0;
    else if (y0 >= disp_h)
        cy = disp_h - 1;

    x1 = x0 + p->w;
    if (x1 < 0)
        x1 = 0;
    else if (x1 >= disp_w)
        x1 = disp_w - 1;
    y1 = y0 + p->h;
    if (y1 < 0)
        y1 = 0;
    else if (y1 >= disp_h)
        y1 = disp_h - 1;

    w = x1 - cx + 1;
    h = y1 - cy + 1;
    SetDefDrawEnv(&p->env[0], cx, cy, w, h);
    if (disp_interlace == 0) {
        SetDefDrawEnv(&p->env[1], cx, disp_h + cy, w, h);
        p->env[1].ofs[1] = y0 + disp_h;
    } else {
        SetDefDrawEnv(&p->env[1], cx, cy, w, h);
        p->env[1].ofs[1] = y0;
    }
    p->env[0].ofs[0] = x0;
    p->env[0].ofs[1] = y0;
    p->env[1].ofs[0] = x0;
    if (p->flags & 0x40) {
        H(0x194) = p->w;
        H(0x196) = p->h;
        H(0x1A4) = p->w;
        H(0x1A6) = p->h;
    } else if (p->flags & 0x80) {
        v = 1 | (p->r << 8) | (p->g << 16) | (p->b << 24);
        p->bg = v;
        *(int *)&p->env[1].isbg = v;
        *(int *)&p->env[0].isbg = v;
    }
    SetDrawEnv((DR_ENV *)p->drenv[0], &p->env[0]);
    SetDrawEnv((DR_ENV *)p->drenv[1], &p->env[1]);

    if (p->flags & 0x10) {
        W(0x1B0) = 0;
        W(0x1B8) = p->w;
        W(0x1C0) = p->h << 16;
        W(0x1C8) = (p->h << 16) + p->w;
        W(0x1D8) = 0;
        W(0x1E0) = p->w;
        W(0x1E8) = p->h << 16;
        W(0x1F0) = (p->h << 16) + p->w;
    }

    if (p->flags & 8) {
        x0 = p->x;
        cx = x0;
        if (x0 < 0)
            cx = 0;
        else if (x0 >= disp_w)
            cx = disp_w - 1;
        y0 = p->y;
        cy = y0;
        if (y0 < 0)
            cy = 0;
        else if (y0 >= disp_h)
            cy = disp_h - 1;
        x1 = x0 + p->w + 4;
        if (x1 < 0)
            x1 = 0;
        if (x1 >= disp_w)
            x1 = disp_w - 1;
        y1 = y0 + p->h + 10;
        if (y1 < 0)
            y1 = 0;
        if (y1 >= disp_h)
            y1 = disp_h - 1;
        wb = x1 - cx + 1;
        hb = y1 - cy + 1;
        SetDefDrawEnv(&p->env2[0], cx, cy, wb, hb);
        if (disp_interlace == 0) {
            SetDefDrawEnv(&p->env2[1], cx, disp_h + cy, wb, hb);
            p->env2[1].ofs[1] = y0 + disp_h;
        } else {
            SetDefDrawEnv(&p->env2[1], cx, cy, wb, hb);
            p->env2[1].ofs[1] = y0;
        }
        p->env2[0].ofs[0] = x0;
        p->env2[0].ofs[1] = y0;
        p->env2[1].ofs[0] = x0;
        SetDrawEnv((DR_ENV *)p->drenv2[0], &p->env2[0]);
        SetDrawEnv((DR_ENV *)p->drenv2[1], &p->env2[1]);
        for (i = 0; i < 2; i++) {
            q = (char *)p + i * 0x1B8;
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
            QH(0x230) = p->w - 4;
            QH(0x232) = 2;
            QH(0x238) = 8;
            QH(0x23A) = 8;
            QH(0x240) = p->w - 4;
            QH(0x242) = 8;
            QH(0x250) = p->w - 4;
            QH(0x252) = 2;
            QH(0x258) = p->w + 2;
            QH(0x25A) = 2;
            QH(0x260) = p->w - 4;
            QH(0x262) = 8;
            QH(0x268) = p->w + 2;
            QH(0x26A) = 8;
            QW(0x278) = 0;
            QW(0x280) = 8;
            QW(0x288) = 0x80000;
            QW(0x290) = 0x80008;
            QH(0x2A0) = 8;
            QH(0x2A2) = 0;
            QH(0x2A8) = p->w - 4;
            QH(0x2AA) = 0;
            QH(0x2B0) = 8;
            QH(0x2B2) = 8;
            QH(0x2B8) = p->w - 4;
            QH(0x2BA) = 8;
            QH(0x2C8) = p->w - 4;
            QH(0x2CA) = 0;
            QH(0x2D0) = p->w + 4;
            QH(0x2D2) = 0;
            QH(0x2D8) = p->w - 4;
            QH(0x2DA) = 8;
            QH(0x2E0) = p->w + 4;
            QH(0x2E2) = 8;
            QH(0x2F0) = 0;
            QH(0x2F2) = 8;
            QH(0x2F8) = 8;
            QH(0x2FA) = 8;
            QH(0x300) = 0;
            QH(0x302) = p->h + 2;
            QH(0x308) = 8;
            QH(0x30A) = p->h + 2;
            QH(0x318) = p->w - 4;
            QH(0x31A) = 8;
            QH(0x320) = p->w + 4;
            QH(0x322) = 8;
            QH(0x328) = p->w - 4;
            QH(0x32A) = p->h + 2;
            QH(0x330) = p->w + 4;
            QH(0x332) = p->h + 2;
            QH(0x340) = 0;
            QH(0x342) = p->h + 2;
            QH(0x348) = 8;
            QH(0x34A) = p->h + 2;
            QH(0x350) = 0;
            QH(0x352) = p->h + 10;
            QH(0x358) = 8;
            QH(0x35A) = p->h + 10;
            QH(0x368) = 8;
            QH(0x36A) = p->h + 2;
            QH(0x370) = p->w - 4;
            QH(0x372) = p->h + 2;
            QH(0x378) = 8;
            QH(0x37A) = p->h + 10;
            QH(0x380) = p->w - 4;
            QH(0x382) = p->h + 10;
            QH(0x390) = p->w - 4;
            QH(0x392) = p->h + 2;
            QH(0x398) = p->w + 4;
            QH(0x39A) = p->h + 2;
            QH(0x3A0) = p->w - 4;
            QH(0x3A2) = p->h + 10;
            QH(0x3A8) = p->w + 4;
            QH(0x3AA) = p->h + 10;
        }
    }
}

#undef W
#undef H
#undef QW
#undef QH

void disp_slot_close(DispSlot *p)
{
    int flags;
    int arg;
    int idx;
    int i;
    int j;
    int n;
    int end;
    int *t;
    DispSlot *r;
    int *rec;
    DispSlot **q;

    flags = p->flags;
    arg = p->depth;
    flags &= ~3;
    idx = disp_buf;
    p->flags = flags | 0x100;
    t = (int *)p->ot[idx];
    ClearOTagR((u_long *)t, arg);

    if (p->flags & 4) {
        for (i = 0; i < 1; i++) {
            rec = (int *)((intptr_t)p->mode[disp_buf] + i * 0x1C);
            if (*rec == 1) {
                ClearOTagR((u_long *)((char *)rec + 0x10), 2);
                *rec = 0;
            }
        }
    }

    if (p->flags & 8)
        ClearOTagR((void *)(&p->ot1[disp_buf]), 1);

    j = p->order;
    if (j >= 0) {
        i = j;
        n = dbg_win_count - 1;
        if (i < n) {
            end = n;
            q = (DispSlot **)((i << 2) + (intptr_t)dbg_win_list);
            do {
                r = q[1];
                q[0] = r;
                r->order = r->order - 1;
                i++;
                q++;
            } while (i < end);
        }
        dbg_win_count = dbg_win_count - 1;
    }
}
