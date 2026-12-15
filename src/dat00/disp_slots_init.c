#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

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
    POLY_FT4 *p;
    int *depth = (int *)d;

    tpage = GetTPage(0, 0, 0x100, 0x100);
    disp_slots = (DispSlot *)sys_heap_alloc(n * sizeof(DispSlot));
    dbg_win_list = (char **)sys_heap_alloc(n * sizeof(char *));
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
        r = (FontState *)(font_states + font_state_count * sizeof(FontState));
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
        r->alt_glyph_set = FONT_ALT(r->src, page);
        r->row_w = r->src->set->row_w;
        r->alt_row_w = FONT_ALT(r->src, row_w);
        r->u = r->src->set->u;
        r->v = r->src->set->v;
        r->cell_w = r->src->cell_w;
        r->alt_u = FONT_ALT(r->src, u);
        r->alt_v = FONT_ALT(r->src, v);
        r->wide_w = r->src->wide_w;
        FONT_VAL(src) = r->src;
        FONT_VAL(font_no) = r->font_no;
        FONT_VAL(clut) = r->clut;
        FONT_VAL(glyph_set) = r->glyph_set;
        FONT_VAL(row_w) = r->row_w;
        FONT_VAL(cell_h) = r->cell_h;
        FONT_VAL(u) = r->u;
        FONT_VAL(v) = r->v;
        FONT_VAL(cell_w) = r->cell_w;
        FONT_VAL(alt_glyph_set) = r->alt_glyph_set;
        FONT_VAL(alt_row_w) = r->alt_row_w;
        FONT_VAL(alt_u) = r->alt_u;
        FONT_VAL(alt_v) = r->alt_v;
        FONT_VAL(wide_w) = r->wide_w;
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
        SetDrawEnv(&SL->drenv[0], &SL->env[0]);
        SetDrawEnv(&SL->drenv[1], &SL->env[1]);
        SL->ot[0] = (u32 *)sys_heap_alloc(SL->depth * 4);
        SL->ot[1] = (u32 *)sys_heap_alloc(SL->depth * 4);
        ClearOTagR((u_long *)SL->ot[0], SL->depth);
        ClearOTagR((u_long *)SL->ot[1], SL->depth);
        for (j = 0; j < 2; j++) {
            SL->mode[j] = (FontTextList *)sys_heap_alloc(sizeof(FontTextList));
            for (k = 0; k < 1; k++) {
                SL->mode[j][k].used = 0;
                ClearOTagR((u_long *)SL->mode[j][k].ot, 2);
                SetDrawMode(&SL->mode[j][k].dm, 0, 0, k + 0x15, 0);
            }
        }
        for (j = 0; j < 2; j++) {
            TILE *t = &SL->tile[j];
            setTagLen(t, 3);
            *(u_long *)&t->r0 = 0x60000000;
            *(u_long *)&t->x0 = 0;
        }
        for (j = 0; j < 2; j++) {
            POLY_FT4 *f = &SL->ft[j];
            setTagLen(f, 9);
            *(u_long *)&f->r0 = 0x2C808080;
            *(u_long *)&f->x0 = 0;
            *(u_long *)&f->x1 = 0x10;
            *(u_long *)&f->x2 = 0x100000;
            *(u_long *)&f->x3 = 0x100010;
            *(u_long *)&f->u0 = 0;
            *(u_long *)&f->u1 = 0xF;
            *(u_long *)&f->u2 = 0xF0000;
            *(u_long *)&f->u3 = 0xF000F;
            f->clut = 0x7800;
            f->tpage = 5;
        }
        j = 0;
        ofs = 0;
        top = 0x90;
        mid = 0x98;
        low = 0x9E;
        bot = 0x97;
        for (; j < 2; j++) {
            for (k = 0; k < 11; k++) {
                p = &SL->digit[j][k];
                setTagLen(p, 9);
                *(u_long *)&p->x1 = 8;
                *(u_long *)&p->x2 = 0x80000;
                p->clut = 0x7842;
                *(u_long *)&p->r0 = 0x2C808080;
                p->tpage = 0x15;
                *(u_long *)&p->x0 = 0;
                *(u_long *)&p->x3 = 0x80008;
                switch (k) {
                case 0:
                case 1:
                case 2:
                    setUV4(p, k * 8, mid, k * 8 + 6, mid, k * 8, low, k * 8 + 6, low);
                    break;
                case 4:
                case 9:
                    setUV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 7, top, (k - 3) * 8 + ofs, mid, (k - 3) * 8 + ofs + 7, mid);
                    break;
                case 6:
                case 7:
                    setUV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 8, top, (k - 3) * 8 + ofs, bot, (k - 3) * 8 + ofs + 8, bot);
                    break;
                default:
                    setUV4(p, (k - 3) * 8 + ofs, top, (k - 3) * 8 + ofs + 8, top, (k - 3) * 8 + ofs, mid, (k - 3) * 8 + ofs + 8, mid);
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
        SetDrawEnv(&SL->drenv2[0], &SL->env2[0]);
        SetDrawEnv(&SL->drenv2[1], &SL->env2[1]);
    }
    FELL_OFF(0);
}
