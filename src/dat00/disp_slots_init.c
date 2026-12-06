#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define UV4(p, a, b, c, d, e, f, g, h) \
    ((p)[0xC] = (a), (p)[0xD] = (b), (p)[0x14] = (c), (p)[0x15] = (d), \
     (p)[0x1C] = (e), (p)[0x1D] = (f), (p)[0x24] = (g), (p)[0x25] = (h))
#define SL ((DispSlot *)disp_cur_slot)

/* Allocates the slots at disp_slots (n of them; the first eight are set up)
   with their ordering-table depths from d (a default list when 0), and sets
   up each slot's record, draw environments, ordering tables and packets.
   Declared int: the exit keeps v0 live, though nothing is returned. */
/* PROTO: declared int although it returns no value; the exit keeps v0 live */
int disp_init_slots(int w, int h, int n, intptr_t d)
{
    int tpage;
    int i, j, k;
    int ofs, top, mid, low, bot;
    DispSlot *s;
    FontState *r;
    unsigned char *p;
    int *depth = (int *)d;

    tpage = GetTPage(0, 0, 0x100, 0x100);
    disp_slots = (DispSlot *)sys_heap_alloc(n * 0x6A8);
    dbg_win_list = (char **)sys_heap_alloc(n * 4);
    if (depth == 0) {
        depth = (int *)sys_heap_alloc(n * 4);
        depth[0] = 3;
        depth[1] = 3;
        depth[2] = 3;
        depth[3] = 0x800;
        depth[4] = 3;
        depth[5] = 3;
        depth[6] = 3;
        depth[7] = 3;
    }
    for (i = 0; i < n; i++) {
        disp_slots[i].depth = depth[i];
    }
    font_state_count = 0;
    for (i = 0; i < 8; i++) {
        s = disp_slots + i;
        s->order = -1;
        s->w = 0xA0;
        s->h = 0x78;
        s->fn = disp_slot_close;
        r = (FontState *)(font_states + font_state_count * 0x4C);
        s->id = i;
        s->flags = 0;
        s->y = 0;
        s->x = 0;
        s->b = 0;
        s->g = 0;
        s->r = 0;
        s->draw_fn = 0;
        s->f38 = 0;
        s->rec = r;
        r->src = font_table + 2;
        r->color = 7;
        r->y = 0;
        r->x = 0;
        r->home_y = 0;
        r->home_x = 0;
        r->font_no = 2;
        r->clut = r->src->set->clut;
        disp_cur_slot = (char *)s;
        font_state_count++;
        scratch_save_buf = (char *)r;
        r->cell_h = r->src->cell_h;
        r->glyph_set = r->src->set->page;
        r->alt_glyph_set = r->src->alt_set->page;
        r->row_w = r->src->set->row_w;
        r->alt_row_w = r->src->alt_set->row_w;
        r->u = r->src->set->u;
        r->v = r->src->set->v;
        r->cell_w = r->src->cell_w;
        r->alt_u = r->src->alt_set->u;
        r->alt_v = r->src->alt_set->v;
        r->wide_w = r->src->wide_w;
        *(FontEntry **)SCRATCHPAD(0x14) = r->src;
        *(int *)SCRATCHPAD(0x18) = r->font_no;
        *(int *)SCRATCHPAD(0x1C) = r->clut;
        *(int *)SCRATCHPAD(0x24) = r->glyph_set;
        *(int *)SCRATCHPAD(0x28) = r->row_w;
        *(int *)SCRATCHPAD(0x20) = r->cell_h;
        *(int *)SCRATCHPAD(0x2C) = r->u;
        *(int *)SCRATCHPAD(0x30) = r->v;
        *(int *)SCRATCHPAD(0x34) = r->cell_w;
        *(int *)SCRATCHPAD(0x38) = r->alt_glyph_set;
        *(int *)SCRATCHPAD(0x3C) = r->alt_row_w;
        *(int *)SCRATCHPAD(0x40) = r->alt_u;
        *(int *)SCRATCHPAD(0x44) = r->alt_v;
        *(int *)SCRATCHPAD(0x48) = r->wide_w;
        SetDefDrawEnv(&s->env[0], 0, 0, w, h);
        if (disp_interlace == 0) {
            SetDefDrawEnv(&SL->env[1], 0, h, w, h);
        } else {
            SetDefDrawEnv(&SL->env[1], 0, 0, w, h);
        }
        {
            DispSlot *q = SL;
            q->env[1].isbg = 0;
            q->env[0].isbg = 0;
            q->env[0].tpage = q->env[1].tpage = tpage;
        }
        SL->env[0].r0 = SL->r;
        SL->env[0].g0 = SL->g;
        SL->env[0].b0 = SL->b;
        SL->env[1].r0 = SL->r;
        SL->env[1].g0 = SL->g;
        SL->env[1].b0 = SL->b;
        SetDrawEnv((DR_ENV *)SL->drenv[0], &SL->env[0]);
        SetDrawEnv((DR_ENV *)SL->drenv[1], &SL->env[1]);
        SL->ot[0] = (u32 *)sys_heap_alloc(SL->depth * 4);
        SL->ot[1] = (u32 *)sys_heap_alloc(SL->depth * 4);
        ClearOTagR((u_long *)SL->ot[0], SL->depth);
        ClearOTagR((u_long *)SL->ot[1], SL->depth);
        for (j = 0; j < 2; j++) {
            SL->mode[j] = (Mode1C *)sys_heap_alloc(0x1C);
            for (k = 0; k < 1; k++) {
                SL->mode[j][k].flag = 0;
                ClearOTagR((u_long *)SL->mode[j][k].ot, 2);
                SetDrawMode(&SL->mode[j][k].dm, 0, 0, k + 0x15, 0);
            }
        }
        for (j = 0; j < 2; j++) {
            u32 *t = SL->tile[j];
            t[0] = 0x03000000;
            t[1] = 0x60000000;
            t[2] = 0;
        }
        for (j = 0; j < 2; j++) {
            u32 *f = (u32 *)&SL->ft[j];
            f[0] = 0x09000000;
            f[1] = 0x2C808080;
            f[2] = 0;
            f[4] = 0x10;
            f[6] = 0x100000;
            f[8] = 0x100010;
            f[3] = 0;
            f[5] = 0xF;
            f[7] = 0xF0000;
            f[9] = 0xF000F;
            ((u16 *)f)[7] = 0x7800;
            ((u16 *)f)[11] = 5;
        }
        j = 0;
        ofs = 0;
        top = 0x90;
        mid = 0x98;
        low = 0x9E;
        bot = 0x97;
        for (; j < 2; j++) {
            for (k = 0; k < 11; k++) {
                p = (unsigned char *)&SL->digit[j][k];
                *(int *)(p + 0) = 0x09000000;
                *(int *)(p + 0x10) = 8;
                *(int *)(p + 0x18) = 0x80000;
                *(short *)(p + 0xE) = 0x7842;
                *(int *)(p + 4) = 0x2C808080;
                *(short *)(p + 0x16) = 0x15;
                *(int *)(p + 8) = 0;
                *(int *)(p + 0x20) = 0x80008;
                switch (k) {
                case 0:
                case 1:
                case 2:
                    UV4(p, k * 8, mid, k * 8 + 6, mid, k * 8, low, k * 8 + 6, low);
                    break;
                case 4:
                case 9:
                    UV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 7, top, (k - 3) * 8 + ofs, mid, (k - 3) * 8 + ofs + 7, mid);
                    break;
                case 6:
                case 7:
                    UV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 8, top, (k - 3) * 8 + ofs, bot, (k - 3) * 8 + ofs + 8, bot);
                    break;
                default:
                    UV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 8, top, (k - 3) * 8 + ofs, mid, (k - 3) * 8 + ofs + 8, mid);
                    break;
                }
            }
        }
        ClearOTagR((u_long *)&SL->ot1[0], 1);
        ClearOTagR((u_long *)&SL->ot1[1], 1);
        SetDefDrawEnv(&SL->env2[0], 0, 0, w, h);
        if (disp_interlace == 0) {
            SetDefDrawEnv(&SL->env2[1], 0, h, w, h);
        } else {
            SetDefDrawEnv(&SL->env2[1], 0, 0, w, h);
        }
        SetDrawEnv((DR_ENV *)SL->drenv2[0], &SL->env2[0]);
        SetDrawEnv((DR_ENV *)SL->drenv2[1], &SL->env2[1]);
    }
}
