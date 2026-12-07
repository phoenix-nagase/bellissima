#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

void disp_slots_setup(void)
{
    int i;
    int n;
    u8 *base;
    FontState *q;
    T0 *p;
    u32 t0, t1, t2, t3, t4, t6, t7, t8;
    FontEntry *t5;
    u32 t9, t10, t11, t12, t13, t14;
    u32 u0, u1, u2, u3;

    for (i = 0; i < 8; i++) {
        disp_slot_set_envs((u8 *)disp_slots + i * sizeof(DispSlot));
    }

    dbg_win_count = 0;
    for (i = 4; i < 8; i++) {
        p = (T0 *)((u8 *)disp_slots + i * sizeof(DispSlot));
        if (p->flags & 2) {
            n = dbg_win_count;
            dbg_win_list[n] = (char *)p;
            p->idx = n;
            dbg_win_count = n + 1;
        }
    }

    base = (u8 *)disp_slots;
    q = ((DispSlot *)base)->rec;

    t0 = q->x;
    t1 = q->y;
    t2 = q->home_x;
    t3 = q->home_y;
    t4 = q->color;
    t5 = q->src;
    t6 = q->font_no;
    t7 = q->clut;
    t8 = q->cell_h;
    t9 = q->glyph_set;
    t10 = q->row_w;
    t11 = q->u;
    t12 = q->v;
    t13 = q->cell_w;
    t14 = q->alt_glyph_set;

    disp_cur_slot = (char *)base;
    scratch_save_buf = (char *)q;

    FONT_CUR->x = t0;
    FONT_CUR->y = t1;
    FONT_CUR->home_x = t2;
    FONT_CUR->home_y = t3;
    FONT_CUR->color = t4;
    FONT_CUR->src = t5;
    FONT_CUR->font_no = t6;
    FONT_CUR->clut = t7;
    FONT_CUR->cell_h = t8;
    FONT_CUR->glyph_set = t9;
    FONT_CUR->row_w = t10;
    FONT_CUR->u = t11;
    FONT_CUR->v = t12;
    FONT_CUR->cell_w = t13;
    FONT_CUR->alt_glyph_set = t14;

    u0 = q->alt_row_w;
    u1 = q->alt_u;
    u2 = q->alt_v;
    u3 = q->wide_w;

    FONT_CUR->alt_row_w = u0;
    FONT_CUR->alt_u = u1;
    FONT_CUR->alt_v = u2;
    FONT_CUR->wide_w = u3;
}

/* Links the display's primitives into its ordering table (the optional record
   at +0x180, the sprites at +0x1A8 and +0x188 by flags 0x10 and 0x40, the
   draw environment at +0xF8), draws it, and with flag 8 also links and draws
   the 11 frame quads at +0x1F8 under the draw environment at +0x628, with
   clut 0x7843 when the display's id is dbg_win_hover. */
void disp_slot_draw(void *arg)
{
    DispSlot *p = arg;
    u32 *prim;
    FontTextList *rec;
    u32 *head;
    char *t2;
    int i, d, code;

    prim = p->ot[disp_buf] + 2;

    if (p->flags & 4) {
        for (i = 0; i < 1; i++) {
            rec = (FontTextList *)((intptr_t)p->mode[disp_buf] + i * sizeof(FontTextList));
            if (rec->used == 1) {
                head = p->ot[disp_buf];
                setaddr(rec->first, getaddr(head + 1));
                setaddr(head + 1, &rec->ot[0]);
                addPrim(head + 1, &rec->dm);
            }
        }
    }

    if (p->flags & 0x10)
        addPrim(prim, &p->ft[disp_buf]);

    if (p->flags & 0x40)
        addPrim(prim, &p->tile[disp_buf]);

    addPrim(prim, &p->drenv[disp_buf]);
    DrawOTag((u_long *)((int *)p->ot[disp_buf] + p->depth - 1));

    if (p->flags & 8) {
        code = 0x7842;
        d = disp_buf;
        t2 = (char *)&p->ot1[d];
        if (p->id == dbg_win_hover)
            code = 0x7843;
        for (i = 0; i < 11; i++) {
            p->digit[d][i].clut = code;
            addPrim(t2, &p->digit[d][i]);
        }
        addPrim(t2, &p->drenv2[disp_buf]);
        DrawOTag((u_long *)t2);
    }
}


/* Clamps the slot's size (+0x18, +0x1C) to 16..640 x 16..480, sets up its two
   draw environments (+0x40, +0x9C) from the position (+0x10, +0x14) and size,
   and with flag 8 a second, larger pair (+0x570, +0x5CC) and the vertex
   coordinates in the two 0x1B8-byte blocks from +0x200. */
void disp_slot_set_envs(void *arg) {
    DispSlot *p = arg;
    int x0, y0, cx, cy, x1, y1, w, h, v;
    int wb, hb;
    int i;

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
        p->tile[0].w = p->w;
        p->tile[0].h = p->h;
        p->tile[1].w = p->w;
        p->tile[1].h = p->h;
    } else if (p->flags & 0x80) {
        v = 1 | (p->r << 8) | (p->g << 16) | (p->b << 24);
        p->bg = v;
        *(int *)&p->env[1].isbg = v;
        *(int *)&p->env[0].isbg = v;
    }
    SetDrawEnv(&p->drenv[0], &p->env[0]);
    SetDrawEnv(&p->drenv[1], &p->env[1]);

    if (p->flags & 0x10) {
        *(u_long *)&p->ft[0].x0 = 0;
        *(u_long *)&p->ft[0].x1 = p->w;
        *(u_long *)&p->ft[0].x2 = p->h << 16;
        *(u_long *)&p->ft[0].x3 = (p->h << 16) + p->w;
        *(u_long *)&p->ft[1].x0 = 0;
        *(u_long *)&p->ft[1].x1 = p->w;
        *(u_long *)&p->ft[1].x2 = p->h << 16;
        *(u_long *)&p->ft[1].x3 = (p->h << 16) + p->w;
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
        SetDrawEnv(&p->drenv2[0], &p->env2[0]);
        SetDrawEnv(&p->drenv2[1], &p->env2[1]);
        for (i = 0; i < 2; i++) {
            p->digit[i][0].x0 = 2;
            p->digit[i][0].y0 = 2;
            p->digit[i][0].x1 = 8;
            p->digit[i][0].y1 = 2;
            p->digit[i][0].x2 = 2;
            p->digit[i][0].y2 = 8;
            p->digit[i][0].x3 = 8;
            p->digit[i][0].y3 = 8;
            p->digit[i][1].x0 = 8;
            p->digit[i][1].y0 = 2;
            p->digit[i][1].x1 = p->w - 4;
            p->digit[i][1].y1 = 2;
            p->digit[i][1].x2 = 8;
            p->digit[i][1].y2 = 8;
            p->digit[i][1].x3 = p->w - 4;
            p->digit[i][1].y3 = 8;
            p->digit[i][2].x0 = p->w - 4;
            p->digit[i][2].y0 = 2;
            p->digit[i][2].x1 = p->w + 2;
            p->digit[i][2].y1 = 2;
            p->digit[i][2].x2 = p->w - 4;
            p->digit[i][2].y2 = 8;
            p->digit[i][2].x3 = p->w + 2;
            p->digit[i][2].y3 = 8;
            *(u_long *)&p->digit[i][3].x0 = 0;
            *(u_long *)&p->digit[i][3].x1 = 8;
            *(u_long *)&p->digit[i][3].x2 = 0x80000;
            *(u_long *)&p->digit[i][3].x3 = 0x80008;
            p->digit[i][4].x0 = 8;
            p->digit[i][4].y0 = 0;
            p->digit[i][4].x1 = p->w - 4;
            p->digit[i][4].y1 = 0;
            p->digit[i][4].x2 = 8;
            p->digit[i][4].y2 = 8;
            p->digit[i][4].x3 = p->w - 4;
            p->digit[i][4].y3 = 8;
            p->digit[i][5].x0 = p->w - 4;
            p->digit[i][5].y0 = 0;
            p->digit[i][5].x1 = p->w + 4;
            p->digit[i][5].y1 = 0;
            p->digit[i][5].x2 = p->w - 4;
            p->digit[i][5].y2 = 8;
            p->digit[i][5].x3 = p->w + 4;
            p->digit[i][5].y3 = 8;
            p->digit[i][6].x0 = 0;
            p->digit[i][6].y0 = 8;
            p->digit[i][6].x1 = 8;
            p->digit[i][6].y1 = 8;
            p->digit[i][6].x2 = 0;
            p->digit[i][6].y2 = p->h + 2;
            p->digit[i][6].x3 = 8;
            p->digit[i][6].y3 = p->h + 2;
            p->digit[i][7].x0 = p->w - 4;
            p->digit[i][7].y0 = 8;
            p->digit[i][7].x1 = p->w + 4;
            p->digit[i][7].y1 = 8;
            p->digit[i][7].x2 = p->w - 4;
            p->digit[i][7].y2 = p->h + 2;
            p->digit[i][7].x3 = p->w + 4;
            p->digit[i][7].y3 = p->h + 2;
            p->digit[i][8].x0 = 0;
            p->digit[i][8].y0 = p->h + 2;
            p->digit[i][8].x1 = 8;
            p->digit[i][8].y1 = p->h + 2;
            p->digit[i][8].x2 = 0;
            p->digit[i][8].y2 = p->h + 10;
            p->digit[i][8].x3 = 8;
            p->digit[i][8].y3 = p->h + 10;
            p->digit[i][9].x0 = 8;
            p->digit[i][9].y0 = p->h + 2;
            p->digit[i][9].x1 = p->w - 4;
            p->digit[i][9].y1 = p->h + 2;
            p->digit[i][9].x2 = 8;
            p->digit[i][9].y2 = p->h + 10;
            p->digit[i][9].x3 = p->w - 4;
            p->digit[i][9].y3 = p->h + 10;
            p->digit[i][10].x0 = p->w - 4;
            p->digit[i][10].y0 = p->h + 2;
            p->digit[i][10].x1 = p->w + 4;
            p->digit[i][10].y1 = p->h + 2;
            p->digit[i][10].x2 = p->w - 4;
            p->digit[i][10].y2 = p->h + 10;
            p->digit[i][10].x3 = p->w + 4;
            p->digit[i][10].y3 = p->h + 10;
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
            rec = (int *)((intptr_t)p->mode[disp_buf] + i * sizeof(FontTextList));
            if (*rec == 1) {
                ClearOTagR((u_long *)((FontTextList *)rec)->ot, 2);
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
            q = (DispSlot **)(i * sizeof(DispSlot *) + (intptr_t)dbg_win_list);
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
