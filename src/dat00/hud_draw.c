#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/obj.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* hud_draw's .data, 0x800AB1BC-0x800AB200. */
MATRIX hud_zero_trans_matrix = {
    {
        { 0x1000 },
        { 0, 0x1000 },
        { 0, 0, 0x1000 },
    },
    { 0 },
};
int hud_map_blip_uvs[9] = {
    0x79020F34, 0x79020F38, 0x79020F3C, 0x78C00F34, 0x78C00F38, 0x78C00F3C, 0x79060F34, 0x79060F38,
    0x79060F3C,
};

/* hud_draw's .sbss, 0x800B79A0-0x800B79D0: its statics, in this order. The
   prim blocks are pairs, one per display buffer. */
static HudGunsightPrims *hud_gunsight_prims[2];
static int hud_lead_len;
static int hud_lead_speed;
static int hud_lead_pos;
// name?: (cleared once; nothing reads it)
static int D_800B79B4;
static HudMapPrims *hud_map_prims[2];
static int hud_map_blip_count;
/* FAKE(pad): four cleared bytes no code reaches, or the end of an object
   whose .sbss is followed by the radar's on a multiple of 8 (docs/dat00.md,
   "Cleared data") */
static int hud_unused;
static RadarPrims *hud_radar_prims[2];

/* hud_draw's .bss, 0x800B8910-0x800B8BC0: its statics, in this order. */
static char hud_lead_points[0x180]; /* one 16-byte entry per frame */
static int hud_map_pts[0x88 / 4];
static int hud_map_cols[0x88 / 4];
static u16 hud_radar_cluts[5]; /* the radar blips' cluts, by kind */
static u32 hud_radar_colors[5]; /* the radar blips' colours, by kind */

/* hud_draw's .sdata, 0x800B70F0-0x800B70F8. */
u16 hud_map_cx = 0x0044;
u16 hud_map_y = 0x00AA;
u32 hud_map_bg_color = 0;

/* hud_draw's uninitialised data: commons, which the linker places. */
Pair2 *hud_circle;
HudPrims *hud_prims[2];

/* Allocates and sets up the main HUD prims (hud_prims, one 0xFD8-byte half
   per frame buffer, drawn by hud_draw_main and hud_draw_alerts) and the
   48 points of hud_circle, a circle of radius hud_data->circle_r. */
void hud_init_prims(void)
{
    int mat[8];
    char *base;
    HudPrims *p;
    SPRT *q;
    TILE *t;
    POLY_FT4 *f;
    char *l;
    POLY_F3 *g3;
    int i;
    int j;
    intptr_t k;

    base = sys_heap_alloc(0x2074);
    __asm__(""); /* FAKE(asm): emits nothing; keeps the stores below the constants that follow the call */
    hud_prims[0] = (HudPrims *)base;
    hud_prims[1] = (HudPrims *)base + 1;
    hud_circle = (Pair2 *)(base + 0x1FB0);

    for (i = 0; i < 2; i++) {
        p = hud_prims[i];

        SetSprt((SPRT *)p);
        SetSemiTrans(p, 1);
        p->alt.strip.r0 = 0x40;
        p->alt.strip.g0 = 0x40;
        p->alt.strip.b0 = 0x40;
        *(int *)&p->alt.strip.w = 0x940006;
        q = &p->alt.strip;
        {
        int u;
        if (hud_flags & 2) {
            u = 0x6CDE;
        } else {
            u = 0xE4;
            if (hud_flags < 0) {
                u = 0xEA;
            }
            u |= 0x6C00;
        }
        *(int *)&p->alt.strip.u0 = u;
        }
        q++;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 3; k++, q++) {
                SetSprt(q);
                SetSemiTrans(q, 1);
                q->r0 = 0x40;
                q->g0 = 0x40;
                q->b0 = 0x40;
                if (k < 2) {
                    *(int *)&q->w = 0x60004;
                } else {
                    *(int *)&q->w = 0x60006;
                }
                if (k != 0) {
                    CatPrim((int *)(q - 1), (void *)q);
                }
            }
        }
        for (j = 0; j < 5; j++, q++) {
            SetSprt(q);
            SetSemiTrans(q, 1);
            q->r0 = 0x40;
            q->g0 = 0x40;
            q->b0 = 0x40;
            *(int *)&q->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 1), (void *)q);
            }
        }
        l = (char *)p->alt.frame;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (void *)l);
            }
            l += 0x18;
        }
        SetLineF2(&p->alt.mark[0]);
        SetLineF2(&p->alt.mark[1]);
        setlen(&p->alt.area, 2);
        {
        int y = i ? 0xF0 : 0;
        p->alt.area.code[0] = 0xE3000000 | (y << 10);
        p->alt.area.code[1] = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        q = &p->spd.strip;

        SetSprt(q);
        SetSemiTrans(q, 1);
        p->spd.strip.r0 = 0x40;
        p->spd.strip.g0 = 0x40;
        p->spd.strip.b0 = 0x40;
        *(int *)&p->spd.strip.w = 0x940006;
 {
        int u;
        if (hud_flags & 2) {
            u = 0x6CCC;
        } else {
            u = 0xD2;
            if (hud_flags < 0) {
                u = 0xD8;
            }
            u |= 0x6C00;
        }
        *(int *)&p->spd.strip.u0 = u;
        }
        q++;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 4; k++, q++) {
                SetSprt(q);
                SetSemiTrans(q, 1);
                q->r0 = 0x40;
                q->g0 = 0x40;
                q->b0 = 0x40;
                *(int *)&q->w = 0x60004;
                if (k != 0) {
                    CatPrim((int *)(q - 1), (void *)q);
                }
            }
        }
        for (j = 0; j < 4; j++, q++) {
            SetSprt(q);
            SetSemiTrans(q, 1);
            q->r0 = 0x40;
            q->g0 = 0x40;
            q->b0 = 0x40;
            *(int *)&q->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 1), (void *)q);
            }
        }
        l = (char *)p->spd.frame;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (void *)l);
            }
            l += 0x18;
        }
        SetLineF2(&p->spd.mark[0]);
        SetLineF2(&p->spd.mark[1]);
        setlen(&p->spd.area, 2);
        {
        int y = i ? 0xF0 : 0;
        p->spd.area.code[0] = 0xE3000000 | (y << 10);
        p->spd.area.code[1] = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        q = &p->hdg.strip;

        SetSprt(q);
        SetSemiTrans(q, 1);
        p->hdg.strip.r0 = 0x40;
        p->hdg.strip.g0 = 0x40;
        p->hdg.strip.b0 = 0x40;
        *(int *)&p->hdg.strip.w = 0x600C5;
        if (hud_flags & 0x400) {
            *(int *)&p->hdg.strip.u0 = 0x2C00;
        } else {
            *(int *)&p->hdg.strip.u0 = 0x2600;
        }
        q++;
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 3; k++, q++) {
                SetSprt(q);
                SetSemiTrans(q, 1);
                q->r0 = 0x40;
                q->g0 = 0x40;
                q->b0 = 0x40;
                if (hud_flags & 0x40000000) {
                    *(int *)&q->w = 0x70010;
                } else {
                    *(int *)&q->w = 0x60004;
                }
                if (k != 0) {
                    CatPrim((int *)(q - 1), (void *)q);
                }
            }
        }
        for (j = 0; j < 3; j++, q++) {
            SetSprt(q);
            SetSemiTrans(q, 1);
            q->r0 = 0x40;
            q->g0 = 0x40;
            q->b0 = 0x40;
            *(int *)&q->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 1), (void *)q);
            }
        }
        l = (char *)p->hdg.frame;
        for (j = 0; j < 2; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j != 0) {
                CatPrim((int *)(l - 0x18), (void *)l);
            }
            l += 0x18;
        }
        SetLineF2(&p->hdg.mark[0]);
        SetLineF2(&p->hdg.mark[1]);
        setlen(&p->hdg.area, 2);
        {
        int y = i ? 0xF0 : 0;
        p->hdg.area.code[0] = 0xE3000000 | (y << 10);
        p->hdg.area.code[1] = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }

        q = p->ladder_num;
        for (j = 0; j < 14; j++, q++) {
            SetSprt(q);
            SetSemiTrans(q, 1);
            q->r0 = 0x40;
            q->g0 = 0x40;
            q->b0 = 0x40;
            *(int *)&q->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(q - 1), (void *)q);
            }
        }
        {
        char *a = (char *)&p->ladder_flat[0];
        k = (intptr_t)&p->ladder_flat[1];
        SetLineF2((LINE_F2 *)a);
        SetLineF2((void *)k);
        CatPrim((int *)a, (void *)k);
        }
        l = (char *)p->ladder;
        for (j = 0; j < 28; j++) {
            SetLineF3((LINE_F3 *)l);
            if (j & 1) {
                CatPrim((int *)(l - 0x18), (void *)l);
            }
            l += 0x18;
        }
        setlen(&p->area, 2);
        {
        int y = i ? 0xF0 : 0;
        p->area.code[0] = 0xE3000000 | (y << 10);
        p->area.code[1] = 0xE4000000 | ((y + 0xEF) << 10) | 0x13F;
        }
        k = (intptr_t)p->sight_wing;
        for (j = 0; j < 2; j++) {
            SetLineF2((void *)k);
            if (j != 0) {
                CatPrim((int *)(k - 0x10), (void *)k);
            }
            k += 0x10;
        }
        l = (char *)p->fAA4;
        for (j = 0; j < 16; j++) {
            SetLineF4((LINE_F4 *)l);
            CatPrim((int *)(l - 0x1C), (void *)l);
            l += 0x1C;
        }
        q = p->alert;
        t = p->alert_bg;
        for (j = 0; j < 10; j++, q++, t++) {
            int uv[10] = {
                0x78C0D000, 0x78C0A000, 0x7900C050, 0x78C0E050, 0x78C0E000,
                0x7900C000, 0x7900B000, 0x7900F000, 0x78C0F050, 0x7900D050,
            };
            SetSprt(q);
            SetTile(t);
            SetSemiTrans(q, 1);
            SetSemiTrans(t, 1);
            q->r0 = 0xBE;
            q->g0 = 0xBE;
            q->b0 = 0xBE;
            t->r0 = 8;
            t->g0 = 0x20;
            t->b0 = 8;
            *(int *)&q->u0 = uv[j];
            *(int *)&t->x0 = 0x900078;
            *(int *)&t->w = 0x100050;
            *(int *)&q->x0 = 0x900078;
            *(int *)&q->w = 0x100050;
        }
        p->alert[1].y0 = 0x50;
        p->alert_bg[1].y0 = 0x50;
        p->alert[2].y0 = 0x50;
        p->alert_bg[2].y0 = 0x50;
        p->alert[3].y0 = 0x50;
        p->alert_bg[3].y0 = 0x50;
        p->alert[3].x0 = 0x70;
        p->alert_bg[3].x0 = 0x70;
        p->alert[3].w = 0x60;
        p->alert_bg[3].w = 0x60;
        p->alert[8].x0 = 0x70;
        p->alert_bg[8].x0 = 0x70;
        p->alert[8].w = 0x60;
        p->alert_bg[8].w = 0x60;
        p->alert[9].x0 = 0x70;
        p->alert_bg[9].x0 = 0x70;
        p->alert[9].w = 0x60;
        p->alert_bg[9].w = 0x60;
        setlen(&p->alert_tpage[0], 1);
        p->alert_tpage[0].code[0] = 0xE1000439;
        setlen(&p->alert_tpage[1], 1);
        p->alert_tpage[1].code[0] = 0xE1000439;
        setlen(&p->alert_tpage[2], 1);
        p->alert_tpage[2].code[0] = 0xE1000419;

        q = &p->tape_label[0];
        SetSprt(q);
        SetSemiTrans(q, 1);
        p->tape_label[0].r0 = 0x40;
        p->tape_label[0].g0 = 0x40;
        p->tape_label[0].b0 = 0x40;
        *(int *)&p->tape_label[0].u0 = 0xA490;
        *(int *)&p->tape_label[0].w = 0x7001E;
        q = &p->tape_label[1];
        SetSprt(q);
        SetSemiTrans(q, 1);
        p->tape_label[1].r0 = 0x40;
        p->tape_label[1].g0 = 0x40;
        p->tape_label[1].b0 = 0x40;
        *(int *)&p->tape_label[1].u0 = 0xAB90;
        *(int *)&p->tape_label[1].w = 0x7001E;
        CatPrim((int *)&p->tape_label[0], (void *)q);
        q = &p->tape_label[2];
        SetSprt(q);
        SetSemiTrans(q, 1);
        p->tape_label[2].r0 = 0x40;
        p->tape_label[2].g0 = 0x40;
        p->tape_label[2].b0 = 0x40;
        *(int *)&p->tape_label[2].u0 = 0x9090;
        *(int *)&p->tape_label[2].w = 0x7001E;
        q = &p->tape_label[3];
        SetSprt(q);
        SetSemiTrans(q, 1);
        p->tape_label[3].r0 = 0x40;
        p->tape_label[3].g0 = 0x40;
        p->tape_label[3].b0 = 0x40;
        *(int *)&p->tape_label[3].u0 = 0xABAE;
        *(int *)&p->tape_label[3].w = 0x7001E;
        CatPrim((int *)&p->tape_label[2], (void *)q);

        t = p->fE34;
        for (j = 0; j < 10; j++, t++) {
            SetTile(t);
            SetSemiTrans(t, 1);
            *(int *)&t->w = 0x10001;
            if (j != 0) {
                CatPrim((int *)(t - 1), (void *)t);
            }
        }
        {
        HudData *g = hud_data;
        p->fE34[0].w = g->circle_r * 2 - 0x25;
        p->fE34[1].h = 5;
        p->fE34[2].h = 5;
        p->fE34[3].h = 3;
        p->fE34[4].h = 3;
        p->fE34[5].h = g->circle_r * 2 - 0x25;
        p->fE34[6].w = 5;
        p->fE34[7].w = 5;
        p->fE34[8].w = 3;
        p->fE34[9].w = 3;
        }

        f = &p->fED4[0];
        SetPolyFT4(f);
        SetSemiTrans(f, 1);
        p->fED4[0].r0 = 0x40;
        p->fED4[0].g0 = 0x40;
        p->fED4[0].b0 = 0x40;
        p->fED4[0].u0 = 0xDE;
        (&p->fED4[0])->tpage = 0x439;
        p->fED4[0].v0 = -0x38 - hud_data->circle_r;
        p->fED4[0].u1 = 0xDF;
        p->fED4[0].v1 = -0x38 - hud_data->circle_r;
        p->fED4[0].u2 = 0xDE;
        p->fED4[0].v2 = hud_data->circle_r - 0x60;
        p->fED4[0].u3 = 0xDF;
        p->fED4[0].v3 = hud_data->circle_r - 0x60;
        f = &p->fED4[1];
        SetPolyFT4(f);
        SetSemiTrans(f, 1);
        p->fED4[1].r0 = 0x40;
        p->fED4[1].g0 = 0x40;
        p->fED4[1].b0 = 0x40;
        p->fED4[1].u0 = 0xE0;
        (&p->fED4[1])->tpage = 0x439;
        p->fED4[1].v0 = -0x38 - hud_data->circle_r;
        p->fED4[1].u1 = 0xE0;
        p->fED4[1].v1 = hud_data->circle_r - 0x60;
        p->fED4[1].u2 = 0xDE;
        p->fED4[1].v2 = -0x38 - hud_data->circle_r;
        p->fED4[1].u3 = 0xDE;
        p->fED4[1].v3 = hud_data->circle_r - 0x60;
        CatPrim((int *)&p->fED4[0], (void *)f);

        g3 = &p->fF24[0];
        SetPolyF3(g3);
        SetSemiTrans(g3, 1);
        g3 = &p->fF24[1];
        SetPolyF3(g3);
        SetSemiTrans(g3, 1);

        q = &p->warn[0];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[0].x0 = 0xC9007D;
        *(int *)&p->warn[0].u0 = 0xB950;
        *(int *)&p->warn[0].w = 0x7004C;
        q = &p->warn[1];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[1].x0 = 0xD40085;
        *(int *)&p->warn[1].u0 = 0xB280;
        *(int *)&p->warn[1].w = 0x70030;
        q = &p->warn[2];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[2].x0 = 0xD400BD;
        *(int *)&p->warn[2].u0 = 0xB250;
        *(int *)&p->warn[2].w = 0x70030;
        q = &p->warn[3];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[3].x0 = 0xD40066;
        *(int *)&p->warn[3].u0 = 0xC2A0;
        *(int *)&p->warn[3].w = 0x7000A;
        q = &p->warn[4];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[4].x0 = 0xD40059;
        *(int *)&p->warn[4].u0 = 0xBBA0;
        *(int *)&p->warn[4].w = 0x7000A;
        q = &p->warn[5];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[5].x0 = 0xD40073;
        *(int *)&p->warn[5].u0 = 0xC9A0;
        *(int *)&p->warn[5].w = 0x7000A;
        q = &p->warn[6];
        SetSprt(q);
        SetSemiTrans(q, 1);
        *(int *)&p->warn[6].x0 = 0xC900CD;
        *(int *)&p->warn[6].u0 = 0x634;
        *(int *)&p->warn[6].w = 0x70020;
    }

    mat[5] = 0;
    mat[6] = 0;
    mat[7] = 0;
    SetTransMatrix((MATRIX *)mat);
    for (i = 0; i < 7; i++) {
        int out[4];
        int rot[2];
        int flag;

        rot[0] = 0;
        ((SVECTOR *)rot)->vz = (i << 8) / 3;
        RotMatrix((SVECTOR *)rot, (MATRIX *)mat);
        SetRotMatrix((MATRIX *)mat);
        rot[0] = -hud_data->circle_r << 16;
        ((SVECTOR *)rot)->vz = 0;
        RotTrans((SVECTOR *)rot, (VECTOR *)out, (long *)&flag);
        hud_circle[i].x = out[0];
        hud_circle[i].y = out[1];
    }
    for (i = 7; i < 13; i++) {
        hud_circle[i].x = -(hud_circle - (i - 12))->y;
        hud_circle[i].y = -(hud_circle - (i - 12))->x;
    }
    for (i = 13; i < 25; i++) {
        hud_circle[i].x = (hud_circle - (i - 24))->x;
        hud_circle[i].y = -(hud_circle - (i - 24))->y;
    }
    for (i = 25; i < 49; i++) {
        hud_circle[i].x = -(hud_circle - (i - 48))->x;
        hud_circle[i].y = (hud_circle - (i - 48))->y;
    }
}

#define LINK(t, p) setaddr(t, getaddr(hud_ot)), setaddr(hud_ot, p)

/* The four line ends of a rung whose value is 0, -18 or 18, as one
   statement in the usual do-while (0) form. The loop notes it leaves weight
   the rung pointer's references so that it is allocated before the sign of
   d % 72; written as bare statements it is not. */
#define RUNG_FLAT(k, y) do { \
    sc[(k) - 5] = ((y) << 16) | 0xFFD4; \
    sc[(k) - 4] = ((y) << 16) | 0xFFF3; \
    sc[(k) - 3] = ((y) << 16) | 0xD; \
    sc[(k) - 2] = ((y) << 16) | 0x2C; \
} while (0)

/* Main cockpit HUD (hud_update calls it unless cam_mode is 2): links this
   frame's primitives from hud_prims[disp_buf], number readouts through
   hud_fill_readout:
   two scrolling tapes (hud_data->f10 and ->f14) with digit sprites and
   draw-area clips, the heading tape from ->f18, the pitch ladder rotated by
   -f20 through the 0x1F800200 scratch, the hud_circle polylines, the
   reticle lines and sprites, and the attitude box with arrow triangles
   copied from a table. hud_flags bits select the variants. The HUD is
   drawn additive, so bright things under it (mission 16's water lines low
   over the river) show through it. */
void hud_draw_main(void)
{
    int *sc;
    char *b;
    char *s4;
    char *s5;
    char *t6;
    char *t7;
    int t5;
    int t8;
    int cx, cy;
    int y;
    int n;
    int i;
    int k, j;
    int top1, top2, top4, top5, top7, top8, top9, top10;
    int h2, h3, h5, h6, h8, h9;
    int spd, hdg, x4;
    SPRT *a3;
    int xx, yy;
    int d;
    int col;
    int dx, dy;

    sc = SCRATCH->hud.w;
    t8 = hud_data->alt_readout / 1000;
    b = (char *)hud_prims[disp_buf];
    if (hud_flags < 0) {
        t5 = hud_data->alt_readout * 3 / 50000;
    } else {
        t5 = hud_data->alt_readout * 3 / 10000;
    }
    t5 &= 0x7FFF;
    s4 = b;
    t7 = (char *)((HudPrims *)b)->alt.mark;
    t6 = (char *)((HudPrims *)b)->alt.frame;
    s5 = (char *)&((HudPrims *)b)->alt.area;
    cy = hud_center_y;
    cx = hud_center_x + hud_data->f48;
    LINK(s5, s5);
    s5 += 0xC;
    if (t5 >= 60) {
        y = t5 % 30 + cy - 0x57;
        n = t5 / 30;
        if (hud_flags < 0) {
            n = n * 5 + 10;
        } else {
            n = n + 2;
        }
    } else {
        y = t5 + cy - 0x93;
        n = 4;
        if (hud_flags < 0) {
            n = 20;
        }
    }
    *(u_long *)&((SPRT *)s4)->x0 = (y << 16) | cx;
    ((SPRT *)s4)->clut = hud_clut;
    LINK(s4, s4);
    s4 += 0x14;
    top1 = cy - 0x37;
    if (disp_buf != 0) {
        top1 = cy + 0xB9;
    }
    setlen(s5, 2);
    ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top1 << 10) | cx;
    ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top1 + 0x6E) << 10) | (cx + 0x1F);
    LINK(s5, s5);
    s5 += 0xC;
    a3 = (SPRT *)s4;
    for (i = 0; i < 5; i++) {
        int val;
        int c, c2;
        if (hud_flags < 0) {
            val = n - i * 5;
        } else {
            val = n - i;
        }
        xx = cx + 9;
        d = val / 100 % 10;
        yy = ((i + 1) * 30 + y - 6) << 16;
        c = hud_clut << 16;
        if (d != 0) {
            *(u32 *)&a3->u0 = (d * 4) | c;
        } else {
            *(u32 *)&a3->u0 = c | 0x30;
        }
        *(u32 *)&a3->x0 = xx | yy;
        if (d != 0) {
            xx += 5;
        }
        a3++;
        d = val / 10 % 10;
        *(u32 *)&a3->u0 = (d * 4) | (hud_clut << 16);
        *(u32 *)&a3->x0 = xx | yy;
        xx += 5;
        a3++;
        d = val % 10;
        *(u32 *)&a3->u0 = (d * 4 + d * 2) | 0x1200 | (hud_clut << 16);
        *(u32 *)&a3->x0 = xx | yy;
        a3++;
    }
    n = 4 - t5 / 30;
    if (n < 3) {
        n = 2;
    }
    for (i = 0; i < n; i++, s4 += 0x3C) {
        LINK(s4 + 0x28, s4);
    }
    if (disp_buf != 0) {
        top2 = cy + 0xB9;
    } else {
        top2 = cy - 0x37;
    }
    h2 = 0x33;
    if (hud_flags & 1) {
        h2 = 0x3F;
    }
    setlen(s5, 2);
    ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top2 << 10) | cx;
    ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top2 + h2 - 1) << 10) | (cx + 0x1F);
    LINK(s5, s5);
    s5 += 0xC;
    for (i = 0; i < 5 - n; i++, s4 += 0x3C) {
        LINK(s4 + 0x28, s4);
    }
    {
        int y0;
        int yb = cy + 0xF6;
        if (disp_buf == 0) {
            yb = cy + 6;
        }
        y0 = yb;
        if (hud_flags & 1) {
            y0 -= 0xC;
        }
        h3 = 0x32;
        if (hud_flags & 1) {
            h3 = 0x3E;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (y0 << 10) | cx;
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((y0 + h3 - 1) << 10) | (cx + 0x1F);
    }
    i = (hud_flags & 0x80000000) ? 0 : 5;
    LINK(s5, s5);
    if (!(hud_flags & 1)) {
        hud_fill_readout((SPRT *)(s4), (hud_clut << 16) | 1, (cx + 8 - i) | ((cy - 2) << 16), t8);
        LINK(s4 + 0x50, s4);
        if (!(hud_flags & 1)) {
            int p0, p1, p2, xa, ya, yb;
            xa = cx + 5;
            ya = cy - 4;
            p1 = cx + 0x22 - i;
            yb = cy + 5;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = xa | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = p1 | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = p1 | (yb << 16);
            t6 += 0x18;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = p1 | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = xa | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = xa | (ya << 16);
            LINK(t6, t6 - 0x18);
        }
    }
    {
        col = hud_color | 0x42000000;
        *(u_long *)&((LINE_F2 *)t7)->r0 = col;
        *(u_long *)&((LINE_F2 *)t7)->x0 = (cx - 5) | (cy << 16);
        *(u_long *)&((LINE_F2 *)t7)->x1 = (cx - 1) | (cy << 16);
        LINK(t7, t7);
        t7 += 0x10;
    }
    if (!(hud_flags & 4)) {
        *(u_long *)&((LINE_F2 *)t7)->x0 = cx | ((cy - 0x37) << 16);
        *(u_long *)&((LINE_F2 *)t7)->r0 = col;
        if (t5 < 0x38) {
            *(u_long *)&((LINE_F2 *)t7)->x1 = cx | ((cy + t5) << 16);
        } else {
            *(u_long *)&((LINE_F2 *)t7)->x1 = cx | ((cy + 0x37) << 16);
        }
        LINK(t7, t7);
    }

    /* second tape: speed (the first, in the altitude tape, is above) */
    spd = hud_data->speed_readout;
    t8 = spd / 1000;
    t5 = 0;
    if (t8 < 0) {
        t8 = 0;
    } else {
        if (hud_flags < 0) {
            t5 = spd * 3 / 5000;
        } else {
            t5 = spd * 3 / 10000;
        }
        t5 &= 0x7FFF;
    }
    s4 = (char *)&((HudPrims *)b)->spd.strip;
    t7 = (char *)((HudPrims *)b)->spd.mark;
    t6 = (char *)((HudPrims *)b)->spd.frame;
    s5 = (char *)&((HudPrims *)b)->spd.area;
    cy = hud_center_y;
    cx = hud_center_x + hud_data->f46;
    LINK(s5, s5);
    s5 += 0xC;
    if (t5 >= 60) {
        y = t5 % 30 + cy - 0x57;
        n = t5 / 30;
        if (hud_flags < 0) {
            n = n * 50 + 100;
        } else {
            n = n * 100 + 200;
        }
    } else {
        y = t5 + cy - 0x93;
        n = 400;
        if (hud_flags < 0) {
            n = 200;
        }
    }
    ((SPRT *)s4)->clut = hud_clut;
    *(u_long *)&((SPRT *)s4)->x0 = (cx - 5) | (y << 16);
    LINK(s4, s4);
    s4 += 0x14;
    top4 = cy - 0x37;
    x4 = cx - 0x1F;
    if (disp_buf != 0) {
        top4 = cy + 0xB9;
    }
    {
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top4 << 10) | x4;
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top4 + 0x6E) << 10) | cx;
        LINK(s5, s5);
        s5 += 0xC;
        for (i = 0; i < 5; i++) {
            SPRT *p = (SPRT *)(s4 + i * 0x50);
            int val;
            if (hud_flags < 0) {
                val = n - i * 50;
            } else {
                val = n - i * 100;
            }
            hud_fill_readout(p, (hud_clut << 16) | 2, (cx - 0x1B) | (((y + i * 30) << 16) + 0x180000), val);
        }
    }
    n = 4 - t5 / 30;
    if (n < 3) {
        n = 2;
    }
    for (i = 0; i < n; i++, s4 += 0x50) {
        LINK(s4 + 0x3C, s4);
    }
    {
        int x0 = cx - 0x1F;
        if (disp_buf != 0) {
            top5 = cy + 0xB9;
        } else {
            top5 = cy - 0x37;
        }
        h5 = 0x33;
        if (hud_flags & 1) {
            h5 = 0x3F;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top5 << 10) | x0;
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top5 + h5 - 1) << 10) | (x0 + 0x1F);
        LINK(s5, s5);
        s5 += 0xC;
    }
    for (i = 0; i < 5 - n; i++, s4 += 0x50) {
        LINK(s4 + 0x3C, s4);
    }
    {
        int y0;
        int yb = cy + 0xF6;
        if (disp_buf == 0) {
            yb = cy + 6;
        }
        y0 = yb;
        if (hud_flags & 1) {
            y0 -= 0xC;
        }
        h6 = 0x32;
        if (hud_flags & 1) {
            h6 = 0x3E;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (y0 << 10) | (cx - 0x1F);
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((y0 + h6 - 1) << 10) | cx;
    }
    LINK(s5, s5);
    if (!(hud_flags & 1)) {
        hud_fill_readout((SPRT *)(s4), (hud_clut << 16) | 2, (cx - 0x1A) | ((cy - 2) << 16), t8);
        LINK(s4 + 0x3C, s4);
        if (!(hud_flags & 1)) {
            int p0, p1, p2, xa, ya, yb;
            xa = cx - 5;
            ya = cy - 4;
            p1 = cx - 0x1D;
            yb = cy + 5;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = xa | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = p1 | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = p1 | (yb << 16);
            t6 += 0x18;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = p1 | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = xa | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = xa | (ya << 16);
            LINK(t6, t6 - 0x18);
        }
    }
    {
        col = hud_color | 0x42000000;
        *(u_long *)&((LINE_F2 *)t7)->r0 = col;
        *(u_long *)&((LINE_F2 *)t7)->x0 = (cx + 5) | (cy << 16);
        *(u_long *)&((LINE_F2 *)t7)->x1 = (cx + 1) | (cy << 16);
        LINK(t7, t7);
        t7 += 0x10;
    }
    if (!(hud_flags & 4)) {
        *(u_long *)&((LINE_F2 *)t7)->x0 = cx | ((cy - 0x37) << 16);
        *(u_long *)&((LINE_F2 *)t7)->r0 = col;
        if (t5 < 0x38) {
            *(u_long *)&((LINE_F2 *)t7)->x1 = cx | ((cy + t5) << 16);
        } else {
            *(u_long *)&((LINE_F2 *)t7)->x1 = cx | ((cy + 0x37) << 16);
        }
        LINK(t7, t7);
    }

    /* heading */
    hdg = hud_data->f18 & 0xFFF;
    hud_data->f18 = hdg;
    t8 = hdg * 360 / 4096;
    t5 = ((hud_flags & 0x40000000) ? hdg * 640 : hdg * 1440) / 4096;
    s4 = (char *)&((HudPrims *)b)->hdg.strip;
    t7 = (char *)((HudPrims *)b)->hdg.mark;
    t6 = (char *)((HudPrims *)b)->hdg.frame;
    s5 = (char *)&((HudPrims *)b)->hdg.area;
    cx = hud_center_x;
    cy = hud_center_y + hud_data->f44;
    LINK(s5, s5);
    s5 += 0xC;
    ((SPRT *)s4)->clut = hud_clut;
    {
        int r = t5 % 40 + 0x50;
        xx = cx - r;
        *(u_long *)&((SPRT *)s4)->x0 = xx | ((cy - 5) << 16);
        top7 = cy - 0x18;
        LINK(s4, s4);
        s4 += 0x14;
        if (disp_buf != 0) {
            top7 = cy + 0xD8;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top7 << 10) | (cx - 0x42);
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top7 + 0x18) << 10) | (cx + 0x42);
        LINK(s5, s5);
        s5 = (char *)&((HudPrims *)b)->hdg.clip[1];
        if (hud_flags & 0x40000000) {
            n = t5 / 40 + 0xE;
        }
        {
            char *q;
            int dx7;
            for (i = 0; i < 5; i++) {
                q = s4 + i * 0x3C;
                dx7 = i * 40 - 7;
                if (hud_flags & 0x40000000) {
                    int m = n + i;
                    int u = (m & 7) * 16 + 0x12;
                    int c2 = hud_clut << 16;
                    if ((m & 0xF) < 8) {
                        int uv = c2 | 0x3300;
                        *(u_long *)&((SPRT *)q)->u0 = u | uv;
                    } else {
                        int uv = c2 | 0x3A00;
                        *(u_long *)&((SPRT *)q)->u0 = u | uv;
                    }
                    *(u_long *)&((SPRT *)q)->x0 = (xx + dx7) | ((cy - 0xE) << 16);
                } else {
                    hud_fill_readout((SPRT *)(q), (hud_clut << 16) | 3, (xx + dx7) | ((cy - 0xD) << 16),
                                  ((t8 + 360) / 10 + i - 2) % 36 * 10);
                }
            }
        }
    }
    for (i = 0; i < 3; i++, s4 += 0x3C) {
        if (hud_flags & 0x40000000) {
            LINK(s4, s4);
        } else {
            LINK(s4 + 0x28, s4);
        }
    }
    top8 = cy - 0x18;
    if (disp_buf != 0) {
        top8 = cy + 0xD8;
    }
    h8 = 0x35;
    if (hud_flags & 0x100) {
        h8 = 0x4E;
    }
    setlen(s5, 2);
    ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top8 << 10) | (cx - 0x42);
    ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top8 + 0x18) << 10) | (h8 + cx - 0x43);
    LINK(s5, s5);
    s5 += 0xC;
    for (i = 0; i < 2; i++, s4 += 0x3C) {
        if (hud_flags & 0x40000000) {
            LINK(s4, s4);
        } else {
            LINK(s4 + 0x28, s4);
        }
    }
    {
        int x0 = cx + 0xD;
        if (hud_flags & 0x100) {
            x0 = cx - 0xC;
        }
        top9 = cy - 0x18;
        if (disp_buf != 0) {
            top9 = cy + 0xD8;
        }
        h9 = 0x36;
        if (hud_flags & 0x100) {
            h9 = 0x4F;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top9 << 10) | x0;
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top9 + 0x18) << 10) | (x0 + h9 - 1);
        LINK(s5, s5);
    }
    if (!(hud_flags & 0x100)) {
        hud_fill_readout((SPRT *)(s4), (hud_clut << 16) | 3, (cx - 7) | ((cy - 0xD) << 16), t8);
        LINK(s4 + 0x28, s4);
        if (!(hud_flags & 0x100)) {
            int p0, p1, p2, xa, ya, yb;
            xa = cx - 0xD;
            ya = cy - 0xF;
            p1 = cx + 0xC;
            yb = cy - 6;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = xa | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = p1 | (ya << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = p1 | (yb << 16);
            t6 += 0x18;
            *(u_long *)&((LINE_F3 *)t6)->r0 = hud_color | 0x4A000000;
            *(u_long *)&((LINE_F3 *)t6)->x0 = p1 | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x1 = xa | (yb << 16);
            *(u_long *)&((LINE_F3 *)t6)->x2 = xa | (ya << 16);
            LINK(t6, t6 - 0x18);
        }
    }
    col = hud_color | 0x42000000;
    *(u_long *)&((LINE_F2 *)t7)->x0 = cx | ((cy + 1) << 16);
    *(u_long *)&((LINE_F2 *)t7)->x1 = cx | ((cy + 5) << 16);
    *(u_long *)&((LINE_F2 *)t7)->r0 = col;
    LINK(t7, t7);
    t7 += 0x10;
    if (!(hud_flags & 0x800)) {
        *(u_long *)&((LINE_F2 *)t7)->x0 = (cx - 0x42) | (cy << 16);
        *(u_long *)&((LINE_F2 *)t7)->r0 = col;
        *(u_long *)&((LINE_F2 *)t7)->x1 = (cx + 0x42) | (cy << 16);
        LINK(t7, t7);
    }

    /* pitch ladder */
    s4 = (char *)((HudPrims *)b)->ladder_num;
    t7 = (char *)((HudPrims *)b)->ladder_flat;
    t6 = (char *)((HudPrims *)b)->ladder;
    s5 = (char *)&((HudPrims *)b)->area;
    cx = hud_center_x;
    LINK(s5, s5);
    n = hud_data->f1C;
    cy = hud_center_y;
    s5 += 0xC;
    {
        int q, s;
        int *pt;
        short *ps2;
        int pv;
        int x, yv;
        if (n >= 0) {
            pv = n * 0x132;
        } else {
            pv = (n + 0x1000) * 0x132;
        }
        { int w = pv / 512 << 16;
        w >>= 16;
        t5 = w; }
        n = t5 / 34;
        n %= 72;
        t5 %= 34;
        pt = sc;
        k = 13;
        for (i = 0; i < 7; i++, t5 += 0x22) {
            int yv;
            int a = n + 0x5D;
            a -= i;
            d = a % 72;
            k += 6;
            yv = t5 - 0x66;
            *pt++ = (yv << 16) | 0x30;
            *pt++ = (yv << 16) | 0xFFD0;
            if (d % 72 < 36) {
                sc[i + 0x3F] = d % 36 - 18;
            } else {
                sc[i + 0x3F] = 18 - d % 36;
            }
            /* three identical arms; cross-jumping merges them into one */
            if (sc[i + 0x3F] == 0) {
                RUNG_FLAT(k, yv);
            } else if (sc[i + 0x3F] == -18) {
                RUNG_FLAT(k, yv);
            } else if (sc[i + 0x3F] == 18) {
                RUNG_FLAT(k, yv);
            } else if (sc[i + 0x3F] > 0) {
                int ys = (short)yv;
                yv = ys + 2;
                sc[k - 5] = (yv << 16) | 0xFFDB;
                sc[k - 4] = ((ys - 3) << 16) | 0xFFDB;
                sc[k - 3] = ((ys - 3) << 16) | 0xFFF3;
                sc[k - 2] = ((ys - 3) << 16) | 0xD;
                sc[k - 1] = ((ys - 3) << 16) | 0x25;
                sc[k] = (yv << 16) | 0x25;
            } else {
                int ys = (short)yv;
                yv = ys - 2;
                sc[k - 5] = (yv << 16) | 0xFFDB;
                sc[k - 4] = ((ys + 3) << 16) | 0xFFDB;
                sc[k - 3] = ((ys + 3) << 16) | 0xFFF3;
                sc[k - 2] = ((ys + 3) << 16) | 0xD;
                sc[k - 1] = ((ys + 3) << 16) | 0x25;
                sc[k] = (yv << 16) | 0x25;
            }
        }
        q = rcos(-hud_data->f20);
        s = rsin(-hud_data->f20);
        pt = sc;
        ps2 = (short *)((char *)sc + 0x38);
        for (i = 0; i < 14; i++) {
            x = ((DVECTOR *)pt)->vx;
            yv = ((DVECTOR *)pt)->vy;
            ((DVECTOR *)pt)->vx = cx + ((x * q - yv * s) >> 12);
            ((DVECTOR *)pt)->vy = cy + ((x * s + yv * q) >> 12);
            pt++;
        }
        for (i = 0; i < 42; i++) {
            x = ps2[0];
            yv = ps2[1];
            ps2[0] = cx + ((x * q - yv * s) >> 12);
            ps2[1] = cy + ((x * s + yv * q) >> 12);
            ps2 += 2;
        }
    }
    {
        for (i = 0; i < 7; i++) {
            hud_fill_readout((SPRT *)(s4 + i * 0x28), (hud_clut << 16) | 4, sc[i * 2], sc[i + 0x3F]);
            hud_fill_readout((SPRT *)(s4 + i * 0x28 + 0x14), (hud_clut << 16) | 4, sc[i * 2 + 1], sc[i + 0x3F]);
        }
    }
    LINK(s4 + 0x104, s4);
    {
        int c;
        for (i = 0; i < 7; i++) {
            if (sc[i + 0x3F] == 0 || sc[i + 0x3F] == -18 || sc[i + 0x3F] == 18) {
                c = hud_color | 0x42000000;
                *(u_long *)&((LINE_F2 *)t7)->r0 = c;
                *(u_long *)&((LINE_F2 *)t7)->x0 = sc[i * 6 + 14];
                *(u_long *)&((LINE_F2 *)t7)->x1 = sc[i * 6 + 15];
                t7 += 0x10;
                *(u_long *)&((LINE_F2 *)t7)->r0 = c;
                *(u_long *)&((LINE_F2 *)t7)->x0 = sc[i * 6 + 16];
                *(u_long *)&((LINE_F2 *)t7)->x1 = sc[i * 6 + 17];
                LINK(t7, t7 - 0x10);
                t7 += 0x10;
            } else {
                c = hud_color | 0x4A000000;
                *(u_long *)&((LINE_F3 *)t6)->r0 = c;
                *(u_long *)&((LINE_F3 *)t6)->x0 = sc[i * 6 + 14];
                *(u_long *)&((LINE_F3 *)t6)->x1 = sc[i * 6 + 15];
                *(u_long *)&((LINE_F3 *)t6)->x2 = sc[i * 6 + 16];
                t6 += 0x18;
                *(u_long *)&((LINE_F3 *)t6)->r0 = c;
                *(u_long *)&((LINE_F3 *)t6)->x0 = sc[i * 6 + 17];
                *(u_long *)&((LINE_F3 *)t6)->x1 = sc[i * 6 + 18];
                *(u_long *)&((LINE_F3 *)t6)->x2 = sc[i * 6 + 19];
                LINK(t6, t6 - 0x18);
                t6 += 0x18;
            }
        }
    }
    top10 = cy - hud_data->f4E / 2;
    {
        int x0 = cx - hud_data->f4C / 2;
        if (disp_buf != 0) {
            top10 += 0xF0;
        }
        setlen(s5, 2);
        ((DR_AREA *)s5)->code[0] = 0xE3000000 | (top10 << 10) | x0;
        ((DR_AREA *)s5)->code[1] = 0xE4000000 | ((top10 + hud_data->f4E) << 10) | ((x0 + hud_data->f4C - 1));
        LINK(s5, s5);
        cx = hud_center_x;
        cy = hud_center_y;
    }
    if (!(hud_flags & 0x8000)) {
        char *q = (char *)((HudPrims *)b)->fAA4;
        Pair2 *p = hud_circle;
        for (i = 0; i < 16; i++, q += 0x1C) {
            *(u_long *)&((LINE_F4 *)q)->r0 = hud_color | 0x4E000000;
            *(u_long *)&((LINE_F4 *)q)->x0 = ((p->x + cx) & 0xFFFF) | ((p->y + cy) << 16);
            p++;
            *(u_long *)&((LINE_F4 *)q)->x1 = ((p->x + cx) & 0xFFFF) | ((p->y + cy) << 16);
            p++;
            *(u_long *)&((LINE_F4 *)q)->x2 = ((p->x + cx) & 0xFFFF) | ((p->y + cy) << 16);
            p++;
            *(u_long *)&((LINE_F4 *)q)->x3 = ((p->x + cx) & 0xFFFF) | ((p->y + cy) << 16);
        }
        LINK(q - 0x1C, q - 0x1C0);
    }
    if (!(hud_flags & 0x4000)) {
        *(u_long *)&((HudPrims *)b)->sight_wing[0].r0 = hud_color | 0x42000000;
        *(u_long *)&((HudPrims *)b)->sight_wing[0].x0 = (cx - hud_data->f52 / 2 - hud_data->f54) | (cy << 16);
        *(u_long *)&((HudPrims *)b)->sight_wing[0].x1 = (cx - hud_data->f52 / 2) | (cy << 16);
        *(u_long *)&((HudPrims *)b)->sight_wing[1].r0 = hud_color | 0x42000000;
        *(u_long *)&((HudPrims *)b)->sight_wing[1].x0 = (cx + hud_data->f52 / 2) | (cy << 16);
        *(u_long *)&((HudPrims *)b)->sight_wing[1].x1 = (cx + hud_data->f52 / 2 + hud_data->f54) | (cy << 16);
        LINK(&((HudPrims *)b)->sight_wing[1], &((HudPrims *)b)->sight_wing[0]);
    }
    cx = hud_center_x + hud_data->f48;
    cy = hud_center_y;
    if (hud_flags & 0x20000000) {
        s4 = (char *)&((HudPrims *)b)->tape_label[2];
    } else {
        s4 = (char *)((HudPrims *)b)->tape_label;
    }
    ((SPRT *)s4)->y0 = cy - 0x40;
    ((SPRT *)s4)->x0 = cx;
    ((SPRT *)s4)->clut = hud_clut;
    s4 += 0x14;
    cx = hud_center_x + hud_data->f46;
    cy = hud_center_y;
    ((SPRT *)s4)->clut = hud_clut;
    ((SPRT *)s4)->x0 = cx - 0x1D;
    ((SPRT *)s4)->y0 = cy - 0x40;
    LINK(s4, s4 - 0x14);
    if (!(hud_flags & 0x200000)) {
        int h, x0, x1, y0, y1;
        char *q;
        HudData *g;
        Pair2 t[12] = {
            { 0, -6 }, { -6, 0 }, { 6, 0 }, { 0, 6 }, { -6, 0 }, { 6, 0 },
            { 0, -6 }, { -6, 0 }, { 0, 6 }, { 0, -6 }, { 6, 0 }, { 0, 6 },
        };
        {
            char *tl = (char *)((HudPrims *)b)->fE34;
            for (i = 0; i < 10; i++) {
                *(u_long *)&((TILE *)tl)->r0 = hud_color | 0x62000000;
                tl += 0x10;
            }
        }
        g = hud_data;
        cx = hud_center_x;
        cy = hud_center_y;
        xx = hud_data->circle_r - 0x14;
        y = xx >> 1;
        y0 = cy - xx;
        j = y0 << 16;
        x0 = cx - xx;
        x1 = cx + xx;
        y1 = (cy + xx) << 16;
        *(u_long *)&((HudPrims *)b)->fE34[0].x0 = j | x0;
        *(u_long *)&((HudPrims *)b)->fE34[1].x0 = ((y0 - 2) << 16) | x0;
        *(u_long *)&((HudPrims *)b)->fE34[2].x0 = ((y0 - 2) << 16) | cx;
        *(u_long *)&((HudPrims *)b)->fE34[3].x0 = ((y0 - 1) << 16) | (x0 + y);
        *(u_long *)&((HudPrims *)b)->fE34[4].x0 = ((y0 - 1) << 16) | (cx + y);
        *(u_long *)&((HudPrims *)b)->fE34[5].x0 = ((y0 - 2) << 16) | x1;
        *(u_long *)&((HudPrims *)b)->fE34[6].x0 = (cy << 16) | (x1 - 2);
        *(u_long *)&((HudPrims *)b)->fE34[7].x0 = y1 | (x1 - 2);
        *(u_long *)&((HudPrims *)b)->fE34[8].x0 = ((cy - y) << 16) | (x1 - 1);
        *(u_long *)&((HudPrims *)b)->fE34[9].x0 = ((cy + y) << 16) | (x1 - 1);
        LINK(&((HudPrims *)b)->fE34[9], ((HudPrims *)b)->fE34);
        dx = -g->ils_lateral * 2;
        dy = -g->ils_vertical * 2;
        if (dx < -0x1000) {
            dx = -0x1000;
        }
        if (dx > 0x1000) {
            dx = 0x1000;
        }
        if (dy < -0x1000) {
            dy = -0x1000;
        }
        if (dy > 0x1000) {
            dy = 0x1000;
        }
        {
        int xa, ya;
        dx = dx * xx;
        dy = dy * xx;
        ((HudPrims *)b)->fED4[0].clut = hud_clut;
        ((HudPrims *)b)->fED4[1].clut = hud_clut;
        dx >>= 12;
        xa = dx + cx;
        *(u_long *)&((HudPrims *)b)->fED4[0].x0 = j | xa;
        *(u_long *)&((HudPrims *)b)->fED4[0].x1 = j | (xa + 1);
        *(u_long *)&((HudPrims *)b)->fED4[0].x2 = y1 | xa;
        *(u_long *)&((HudPrims *)b)->fED4[0].x3 = y1 | (xa + 1);
        dy >>= 12;
        ya = dy + cy;
        *(u_long *)&((HudPrims *)b)->fED4[1].x0 = (ya << 16) | x0;
        *(u_long *)&((HudPrims *)b)->fED4[1].x1 = (ya << 16) | x1;
        *(u_long *)&((HudPrims *)b)->fED4[1].x2 = ((ya + 1) << 16) | x0;
        *(u_long *)&((HudPrims *)b)->fED4[1].x3 = ((ya + 1) << 16) | x1;
        }
        LINK(&((HudPrims *)b)->fED4[1], &((HudPrims *)b)->fED4[0]);
        /* PERFRAME(every): blinks 8 steps on, 8 off, by the mode's step
           count. */
        if (sys_frame_count & 8) {
            if (g->ils_vertical > 0x190) {
                i = 1;
                dx = 0;
                dy = -0x16;
            } else {
                i = 2;
                if (g->ils_vertical < -0x190) {
                    dx = 0;
                    dy = 0x16;
                } else {
                    i = 0;
                }
            }
            if (i != 0) {
                int j;
                i--;
                j = i * 3;
                q = (char *)&((HudPrims *)b)->fF24[0];
                *(u_long *)&((POLY_F3 *)q)->r0 = hud_color | 0x22000000;
                *(u_long *)&((POLY_F3 *)q)->x0 = ((cy + t[j].y + dy) << 16) | (cx + t[j].x + dx);
                *(u_long *)&((POLY_F3 *)q)->x1 = ((cy + t[j + 1].y + dy) << 16) | (cx + t[j + 1].x + dx);
                *(u_long *)&((POLY_F3 *)q)->x2 = ((cy + t[j + 2].y + dy) << 16) | (cx + t[j + 2].x + dx);
                LINK(q, q);
            }
            if (hud_data->ils_lateral > 0x190) {
                i = 1;
                dx = -0x16;
                dy = 0;
            } else {
                i = 2;
                if (hud_data->ils_lateral < -0x190) {
                    dx = 0x16;
                    dy = 0;
                } else {
                    i = 0;
                }
            }
            if (i != 0) {
                int j;
                i++;
                j = i * 3;
                q = (char *)&((HudPrims *)b)->fF24[1];
                *(u_long *)&((POLY_F3 *)q)->r0 = hud_color | 0x22000000;
                *(u_long *)&((POLY_F3 *)q)->x0 = ((cy + t[j].y + dy) << 16) | (cx + t[j].x + dx);
                *(u_long *)&((POLY_F3 *)q)->x1 = ((cy + t[j + 1].y + dy) << 16) | (cx + t[j + 1].x + dx);
                *(u_long *)&((POLY_F3 *)q)->x2 = ((cy + t[j + 2].y + dy) << 16) | (cx + t[j + 2].x + dx);
                LINK(q, q);
            }
        }
    }
}

/* Draws the alert lamps of hud_alert_mask: links the prepared HUD prims of the current buffer into the ordering table:
   seven sprites for flag bits 13..19 (when enabled), a draw-mode prim,
   then two rows of ten prims for flag bits 0..9, each row closed by an 8-byte
   entry. */
void hud_draw_alerts(void)
{
    HudPrims *base;
    DR_TPAGE *ent;
    SPRT *p;
    TILE *p2;
    int i;

    if (hud_alert_mask == 0)
        return;

    base = hud_prims[disp_buf];

    if ((hud_data->flags & 4) && cam_mode != 2) {
        SPRT *q;

        p = base->warn;
        for (i = 0xD; i < 0x14; i++, p++) {
            int m = 1 << i;
            q = p;
            if (hud_alert_mask & m) {
                int c = hud_alert_counts[i];

                q->clut = hud_clut;
                q->r0 = c;
                q->g0 = c;
                q->b0 = c;
                addPrim(hud_ot, q);
            }
        }
    }

    p = base->alert;
    p2 = base->alert_bg;
    ent = &base->alert_tpage[0];

    setlen(ent, 1);
    ent->code[0] = (hud_blend_mode << 5) | 0xE1000419;

    addPrim(hud_ot, ent);
    ent = &base->alert_tpage[1];

    {
        u32 flags = hud_alert_mask;

        for (i = 0; i < 10; i++) {
            int m = 1 << i;
            if (flags & m)
                addPrim(hud_ot, p);
            p++;
        }
    }

    addPrim(hud_ot, ent);
    ent++;

    {
        u32 flags = hud_alert_mask;

        for (i = 0; i < 10; i++) {
            int m = 1 << i;
            if (flags & m)
                addPrim(hud_ot, p2);
            p2++;
        }
    }

    addPrim(hud_ot, ent);
}

/* Fills the sprites of one numeric readout at p and returns the sprite after
   the last one written. mode's low half selects the layout (1 to 3: five,
   four or three digits with blanked leading zeros; 4: one signed glyph;
   5: three digits or a fixed three-glyph text above 100; 6: minutes and
   seconds; 7: 0..100 and a unit glyph; 8: two digits, 0..99), its high half
   is the CLUT. pos holds x in its low half and y in its high half. */
SPRT *hud_fill_readout(SPRT *p, u32 mode, u32 pos, int v)
{
    int x = pos & 0xFFFF;
    u32 clut;
    int i, d, n;

    pos &= 0xFFFF0000;
    clut = mode >> 16;
    switch (mode & 0xFFFF) {
    case 1:
        d = 10000;
        for (i = 0; i < 5; i++, x += 5, p++) {
            n = (v / d) % 10;
            if (n != 0 || i >= 4 || d < v)
                *(u_long *)&p->u0 = (n << 2) | (clut << 16);
            else
                *(u_long *)&p->u0 = (clut << 16) | 0x30;
            *(u_long *)&p->x0 = x | pos;
            d /= 10;
        }
        break;
    case 2:
        d = 1000;
        for (i = 0; i < 4; i++, x += 5, p++) {
            n = (v / d) % 10;
            if (n != 0 || i >= 3 || d < v)
                *(u_long *)&p->u0 = (n << 2) | (clut << 16);
            else
                *(u_long *)&p->u0 = (clut << 16) | 0x30;
            *(u_long *)&p->x0 = x | pos;
            d /= 10;
        }
        break;
    case 3:
        d = 100;
        x -= 5;
        for (i = 0; i < 3; i++, p++) {
            n = (v / d) % 10;
            if (n == 0 && i < 2 && d >= v) {
                *(u_long *)&p->u0 = (clut << 16) | 0x30;
                if (i != 0)
                    x += 2;
                else
                    x += 3;
            } else {
                *(u_long *)&p->u0 = (n << 2) | (clut << 16);
                x += 5;
            }
            *(u_long *)&p->x0 = x | pos;
            d /= 10;
        }
        break;
    case 4:
        i = 0xB8;
        d = 0xB0;
        x -= 4;
        pos += 0xFFFD0000;
        if (v < 0) {
            v = -v;
            *(u_long *)&p->w = 0x6000D;
            x -= 4;
        } else {
            d = 0xB4;
            *(u_long *)&p->w = 0x60009;
        }
        if (v < 2)
            i += 0x3C;
        if (v >= 10) {
            d += 0xE;
            v -= 10;
        }
        i += v * 6;
        *(u_long *)&p->u0 = d | (i << 8) | (clut << 16);
        *(u_long *)&p->x0 = x | pos;
        break;
    case 5:
        if (v < 101) {
                d = 100;
            x -= 5;
            for (i = 0; i < 3; i++, p++) {
                n = (v / d) % 10;
                if (n == 0 && i < 2 && d >= v) {
                    *(u_long *)&p->u0 = (clut << 16) | 0x30;
                } else {
                    *(u_long *)&p->u0 = (n << 2) | (clut << 16);
                    x += 5;
                }
                *(u_long *)&p->x0 = x | pos;
                d /= 10;
            }
        } else {
            *(u_long *)&p->u0 = (clut << 16) | 0x600;
            *(u_long *)&p->x0 = x | pos;
            x += 5;
            p++;
            *(u_long *)&p->u0 = (clut << 16) | 0x614;
            *(u_long *)&p->x0 = x | pos;
            x += 5;
            p++;
            *(u_long *)&p->u0 = (clut << 16) | 0xC18;
            *(u_long *)&p->x0 = x | pos;
            p++;
        }
        break;
    case 6: {
        u32 c;
        d = (v / 60) % 60;
        *(u_long *)&p->x0 = x | pos;
        x += 0xD;
        i = d / 10;
        *(u_long *)&p->u0 = (i * 12) | (c = (clut << 16) | 0x9200); /* FAKE(expr): c is assigned inside the expression; kept from the matched draft */
        p++;
        i = d % 10;
        *(u_long *)&p->u0 = (i * 12) | c;
        *(u_long *)&p->x0 = x | pos;
        x += 0x15;
        p++;
        d = v % 60;
        *(u_long *)&p->x0 = x | pos;
        x += 0xD;
        i = d / 10;
        *(u_long *)&p->u0 = (i * 12) | c;
        p++;
        i = d % 10;
        *(u_long *)&p->u0 = (i * 12) | c;
        *(u_long *)&p->x0 = x | pos;
        p++;
        break;
    }
    case 7:
        if (v > 100)
            v = 100;
        if (v < 0)
            v = 0;
        d = 100;
        x -= 5;
        for (i = 0; i < 3; i++, p++) {
            n = (v / d) % 10;
            if (n == 0 && i < 2 && d >= v)
                *(u_long *)&p->u0 = (clut << 16) | 0x30;
            else
                *(u_long *)&p->u0 = (n << 2) | (clut << 16);
            x += 5;
            *(u_long *)&p->x0 = x | pos;
            d /= 10;
        }
        x += 5;
        *(u_long *)&p->u0 = (clut << 16) | 0x123C;
        *(u_long *)&p->x0 = x | pos;
        break;
    case 8: {
        u32 c;
        if (v >= 100)
            v = 99;
        if (v < 0)
            v = 0;
        *(u_long *)&p->x0 = x | pos;
        x += 0xD;
        i = v / 10;
        *(u_long *)&p->u0 = (i * 12) | (c = (clut << 16) | 0x9200); /* FAKE(expr): c is assigned inside the expression; kept from the matched draft */
        p++;
        i = v % 10;
        *(u_long *)&p->u0 = (i * 12) | c;
        *(u_long *)&p->x0 = x | pos;
        p++;
        break;
    }
    }
    return p;
}

/* Gun lead point: records the point 0x300 ahead of the player in the ring
   hud_lead_points (hud_lead_len entries, one per frame) and projects to v
   (screen offset from the centre) the entry as old as a bullet's flight
   to target idx; returns that target's distance (0x100000 without one).
   The age is the whole number (plr_dist << 4) / hud_lead_speed, from the
   target's plr_dist as the last game step left it, so the age steps by one
   whenever that quotient changes and the mark jumps to the next
   entry of the ring rather than sliding; it is -1 (the oldest entry) past
   hud_lead_len. The ring's entries are one per frame drawn, as the comment
   below says, so the age counts frames drawn. */
int hud_gun_lead(int idx, unsigned short *v)
{
    int pad0[4]; /* FAKE(pad): frame size */
    short pos[4];
    int mat[8];
    int out[2];
    int pad1[8]; /* FAKE(pad): frame size */
    short rot[4];
    int out3;
    Actor **arr;
    PS *obj;
    PS *o;
    int q;
    int ret;
    int t;
    int j;
    int *base;
    int *rec;

    arr = obj_table;
    obj = (PS *)arr[0];

    if (sys_paused != 1) {
        /* PERFRAME(timer): the gun's lead: a ring of hud_lead_len (0x18)
           points, one kept per frame drawn while not paused, read back q
           frames old, the round's flight to the target at hud_lead_speed a
           frame. The ring's length and the age are counts of frames. The
           entry read is pos - 1 - q, q the round's flight in frames; q is -1
           when it passes hud_lead_len (24), and the read then lands on the
           oldest entry, the one about to be overwritten by this call's
           write at pos. Both the advance and the written point are per
           frame drawn, not per game step. */
        hud_lead_pos = hud_lead_pos + 1;
    }
    t = hud_lead_pos % hud_lead_len;

    pos[2] = -obj->m.rot.roll;
    pos[0] = -obj->m.rot.pitch;
    pos[1] = -obj->m.rot.yaw;
    hud_lead_pos = t;

    gte_matrix_yxz(pos, (Blk32 *)mat);
    SetRotMatrix((MATRIX *)mat);
    SetTransMatrix(&hud_zero_trans_matrix);

    if (idx >= 0) {
        Actor *p;
        p = (Actor *)arr[idx];
        q = (p->plr_dist << 4) / hud_lead_speed;
        if (hud_lead_len < q) {
            q = -1;
        }
        ret = p->plr_dist;
    } else {
        q = -1;
        ret = 0x100000;
    }

    j = hud_lead_pos + hud_lead_len;
    j -= 1;
    j -= q;
    j = j % hud_lead_len;

    base = (int *)hud_lead_points;
    rec = (int *)((char *)base + j * 16);

    pos[0] = (rec[0] - obj->m.pos.vx) >> 11;
    pos[1] = (rec[1] - obj->m.pos.vy) >> 11;
    pos[2] = (rec[2] - obj->m.pos.vz) >> 11;
    RotTransPers((SVECTOR *)pos, (int *)v, (long *)&out[0], (long *)&out[1]);

    rec = (int *)((char *)base + hud_lead_pos * 16);
    o = plr_actor;
    SetRotMatrix(&o->mat);
    SetTransMatrix(&hud_zero_trans_matrix);

    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0x300;
    RotTrans((SVECTOR *)rot, (VECTOR *)rec, (long *)&out3);

    rec[0] = rec[0] << 16;
    rec[1] = rec[1] << 16;
    rec[2] = rec[2] << 16;

    rec[0] += o->m.pos.vx;
    rec[1] += o->m.pos.vy;
    rec[2] += o->m.pos.vz;

    v[0] = v[0] - 0xA0;
    v[1] = v[1] - 0x78;
    return ret;
}

/* Allocates the gunsight prims (hud_gunsight_prims, two halves) and fills
   the lead-point ring hud_lead_points with the point ahead of the player. */
void hud_init_gunsight(void)
{
    int i;
    HudGunsightPrims *p;
    char *q;
    int *r;
    char *base;
    int pad[8]; /* FAKE(pad): frame size */
    short v[4];
    int out;

    base = sys_heap_alloc(0x2B0);
    i = 0;
    hud_gunsight_prims[0] = (HudGunsightPrims *)base;
    hud_gunsight_prims[1] = (HudGunsightPrims *)base + 1;

    do {
        p = hud_gunsight_prims[i];
        i++;

        SetSprt(&p->ring);
        SetSemiTrans(p, 1);
        p->ring.r0 = 0x40;
        p->ring.g0 = 0x40;
        p->ring.b0 = 0x40;
        *(int *)&p->ring.u0 = 0x6A;
        *(int *)&p->ring.w = 0x170017;

        q = (char *)&p->ring_fill[0];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->ring_fill[0].r0 = 0x40;
        p->ring_fill[0].g0 = 0x40;
        p->ring_fill[0].b0 = 0x40;
        *(int *)&p->ring_fill[0].u0 = 0xB0;
        *(int *)&p->ring_fill[0].w = 0x110009;

        q = (char *)&p->ring_fill[1];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->ring_fill[1].r0 = 0x40;
        p->ring_fill[1].g0 = 0x40;
        p->ring_fill[1].b0 = 0x40;
        *(int *)&p->ring_fill[1].u0 = 0xA6;
        *(int *)&p->ring_fill[1].w = 0x110009;

        q = (char *)&p->ring_fill[2];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->ring_fill[2].r0 = 0x40;
        p->ring_fill[2].g0 = 0x40;
        p->ring_fill[2].b0 = 0x40;
        *(int *)&p->ring_fill[2].u0 = 0x94;
        *(int *)&p->ring_fill[2].w = 0x110011;

        q = (char *)&p->ring_fill[3];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->ring_fill[3].r0 = 0x40;
        p->ring_fill[3].g0 = 0x40;
        p->ring_fill[3].b0 = 0x40;
        *(int *)&p->ring_fill[3].u0 = 0x82;
        *(int *)&p->ring_fill[3].w = 0x110011;

        q = (char *)&p->lead;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->lead.r0 = 0x40;
        p->lead.g0 = 0x40;
        p->lead.b0 = 0x40;
        *(int *)&p->lead.u0 = 0x5C;
        *(int *)&p->lead.w = 0xD000D;

        q = (char *)&p->bar[0];
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)&p->bar[0].w = 0x10004;

        q = (char *)&p->bar[1];
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)&p->bar[1].w = 0x10004;

        q = (char *)&p->bar[2];
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)&p->bar[2].w = 0x10004;

        q = (char *)&p->bar[3];
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);
        *(int *)&p->bar[3].w = 0x470001;

        q = (char *)&p->bar[4];
        SetTile((TILE *)q);
        SetSemiTrans(q, 1);

        q = (char *)&p->bar_line;
        SetLineF3((LINE_F3 *)q);
        SetSemiTrans(q, 1);

        q = (char *)&p->bar_arrow;
        SetPolyF3((POLY_F3 *)q);
        SetSemiTrans(q, 1);

        q = (char *)&p->far_dot;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->far_dot.r0 = 0x40;
        p->far_dot.g0 = 0x40;
        p->far_dot.b0 = 0x40;
        *(int *)&p->far_dot.u0 = 0x1056;
        *(int *)&p->far_dot.w = 0x50005;

        q = (char *)&p->far_mark;
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->far_mark.r0 = 0x40;
        p->far_mark.g0 = 0x40;
        p->far_mark.b0 = 0x40;
        *(int *)&p->far_mark.u0 = 0x1040;
        *(int *)&p->far_mark.w = 0x80015;

        q = (char *)&p->label[0];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->label[0].r0 = 0x40;
        p->label[0].g0 = 0x40;
        p->label[0].b0 = 0x40;
        *(int *)&p->label[0].x0 = 0xC90059;
        *(int *)&p->label[0].u0 = 0x55D0;
        *(int *)&p->label[0].w = 0x80020;

        q = (char *)&p->label[1];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->label[1].r0 = 0x40;
        p->label[1].g0 = 0x40;
        p->label[1].b0 = 0x40;
        *(int *)&p->label[1].x0 = 0xC90059;
        *(int *)&p->label[1].u0 = 0x5CD0;
        *(int *)&p->label[1].w = 0x80020;

        q = (char *)&p->label[2];
        SetSprt((SPRT *)q);
        SetSemiTrans(q, 1);
        p->label[2].r0 = 0x40;
        p->label[2].g0 = 0x40;
        p->label[2].b0 = 0x40;
        *(int *)&p->label[2].x0 = 0xC90059;
        *(int *)&p->label[2].u0 = 0x63D0;
        *(int *)&p->label[2].w = 0x80020;
    } while (i < 2);

    i = 0;
    hud_lead_len = 0x18;
    hud_lead_speed = 0x1000;
    hud_lead_pos = 0;

    do {
        r = (int *)(hud_lead_points + i * 0x10);
        q = (char *)plr_actor;
        SetRotMatrix(&((PS *)q)->mat);
        SetTransMatrix(&hud_zero_trans_matrix);
        i++;

        v[0] = 0;
        v[1] = 0;
        v[2] = 0x300;
        RotTrans((SVECTOR *)v, (VECTOR *)r, (long *)&out);

        r[0] <<= 16;
        r[1] <<= 16;
        r[2] <<= 16;
        r[0] += ((Actor *)q)->m.pos.vx;
        r[1] += ((Actor *)q)->m.pos.vy;
        r[2] += ((Actor *)q)->m.pos.vz;
    } while (i < 0x18);

    D_800B79B4 = 0;
}

/* Range bar beside the gunsight: links the five tiles of a bar into the ordering table and, while the
   scaled first argument is under 0x49 and the indexed record's bit 2 is
   clear, a three-point marker (line strip or triangle). */
void hud_draw_range_bar(int xy, int flag, int idx)
{
    HudData *g;
    short x, y, h, q;
    HudGunsightPrims *p;
    int x0, x1, y0, y1, y2;
    int n;

    g = hud_data;
    x = *(unsigned short *)&hud_center_x + *(unsigned short *)&g->range_bar_dx;
    y = *(unsigned short *)&hud_center_y - 0x11;
    if (idx < 0)
        return;

    p = hud_gunsight_prims[disp_buf];
    n = 486;
    h = (flag ? g->fA8 : g->fAC) / n;
    q = xy / n;

    if (q < 0x49 && !(obj_table[idx]->flags & 4)) {
        int sx, sy;
        sx = x;
        x0 = sx - 5;
        sy = y;
        { int d = q - 0x44; y0 = sy - d; }
        x1 = sx - 1;
        { int d = q - 0x48; y1 = sy - d; }
        { int d = q - 0x4C; y2 = sy - d; }
        if (hud_flags & 0x1000) {
            int c = hud_color;
            *(int *)&p->bar_line.x0 = (y0 << 16) | x0;
            *(int *)&p->bar_line.x1 = (y1 << 16) | x1;
            *(int *)&p->bar_line.x2 = (y2 << 16) | x0;
            *(int *)&p->bar_line.r0 = c | 0x4A000000;
            addPrim(hud_ot, (u32 *)&p->bar_line);
        } else {
            int c = hud_color;
            *(int *)&p->bar_arrow.x0 = (y0 << 16) | x0;
            *(int *)&p->bar_arrow.x1 = (y1 << 16) | x1;
            *(int *)&p->bar_arrow.x2 = (y2 << 16) | x0;
            *(int *)&p->bar_arrow.r0 = c | 0x22000000;
            addPrim(hud_ot, (u32 *)&p->bar_arrow);
        }
    }

    {
    int sy, xs, ya, color;
    u32 *t;
    sy = y;
    xs = x;
    color = hud_color;
    *(int *)&p->bar[0].x0 = (sy << 16) | xs;
    color |= 0x62000000;
    { int d = h - 0x48; ya = sy - d; }
    *(int *)&p->bar[0].r0 = color;
    t = (u32 *)&p->bar[0];
    addPrim(hud_ot, t);

    *(int *)&p->bar[1].r0 = color;
    *(int *)&p->bar[1].x0 = (ya << 16) | xs;
    t = (u32 *)&p->bar[1];
    addPrim(hud_ot, t);

    *(int *)&p->bar[2].r0 = color;
    *(int *)&p->bar[2].x0 = ((sy + 0x48) << 16) | xs;
    t = (u32 *)&p->bar[2];
    addPrim(hud_ot, t);

    *(int *)&p->bar[3].r0 = color;
    *(int *)&p->bar[3].x0 = ((sy + 1) << 16) | xs;
    t = (u32 *)&p->bar[3];
    addPrim(hud_ot, t);

    *(int *)&p->bar[4].r0 = color;
    *(int *)&p->bar[4].x0 = ((ya + 1) << 16) | (xs + 1);
    *(int *)&p->bar[4].w = ((h - 1) << 16) | 1;
    t = (u32 *)&p->bar[4];
    addPrim(hud_ot, t);
    }
}

/* Gunsight: with the range bar (hud_draw_range_bar), positions and queues sprites of the current buffer (hud_gunsight_prims): two
   when the value from hud_gun_lead exceeds the limit hud_data->gun_range,
   otherwise one chosen by value * 52 / limit (when a1 is set) or a single
   one, then the sprite at +0x130. */
void hud_draw_gunsight(int a0, int a1)
{
    short xy[2];
    short v[4];
    HudGunsightPrims *p;
    SPRT *q;
    int s0;
    int n;
    int code;
    int c; /* FAKE(pad): unused local; purpose unknown */

    s0 = hud_gun_lead(a0, (unsigned short *)v);
    if (!(hud_flags & 0x100000)) {
        hud_draw_range_bar(s0, a1, a0);
    }
    n = hud_data->gun_range;
    p = hud_gunsight_prims[disp_buf];
    if (n < s0) {
        if (hud_flags & 0x2000) {
            q = &p->far_dot;
            *(int *)&p->far_dot.x0 = (hud_center_x - 2) | ((hud_center_y - 2) << 16);
        } else {
            q = &p->far_mark;
            *(int *)&p->far_mark.x0 = (hud_center_x - 0xA) | (hud_center_y << 16);
        }
        q->clut = hud_clut;
        addPrim(hud_ot, q);
        if (flt_phase == 0x100)
            q = &p->label[2];
        else
            q = &p->label[0];
        q->clut = hud_clut;
        addPrim(hud_ot, q);
    } else {
        if (hud_flags & 0x10000000)
            code = 0x78C0;
        else
            code = 0x7880;
        if (a1) {
            n = (s0 * 52) / n - 8;
            if (n < 0)
                n = 0;
            if (n > 0x20)
                n = 0x20;
            q = &p->ring;
            xy[0] = hud_center_x - 0xB + v[0];
            xy[1] = hud_center_y - 0xB + v[1];
            *(int *)&q->x0 = *(int *)xy;
            q->clut = hud_clut;
            addPrim(hud_ot, q);
            if (n <= 0) {
                q += 4;
                xy[0] += 3;
                xy[1] += 3;
                q->clut = code + 1;
                *(int *)&q->x0 = *(int *)xy;
                addPrim(hud_ot, q);
            } else if (n < 0x10) {
                q += 3;
                xy[0] += 3;
                xy[1] += 3;
                q->clut = code - (n - 0x10);
                *(int *)&q->x0 = *(int *)xy;
                addPrim(hud_ot, q);
            } else if (n == 0x10) {
                q += 2;
                xy[0] += 0xB;
                xy[1] += 3;
                q->clut = code + 1;
                *(int *)&q->x0 = *(int *)xy;
                addPrim(hud_ot, q);
            } else if (n < 0x20) {
                q += 1;
                xy[0] += 0xB;
                xy[1] += 3;
                q->clut = code - (n - 0x20);
                *(int *)&q->x0 = *(int *)xy;
                addPrim(hud_ot, q);
            }
        } else {
            q = &p->lead;
            *(int *)&p->lead.x0 = ((hud_center_x - 6 + v[0]) & 0xFFFF) |
                                 ((hud_center_y - 6 + v[1]) << 16);
            q->clut = hud_clut;
            addPrim(hud_ot, q);
        }
        q = &p->label[1];
        q->clut = hud_clut;
        addPrim(hud_ot, q);
    }
}

/* Map display prims: allocates a 0x7B8-byte primitive buffer, splits it into two 0x3DC-byte
 * halves (hud_map_prims) and initialises the polygons, lines,
 * sprites, tile and draw areas in each. */
void hud_init_map(void)
{
    RECT r;
    HudMapPrims *p;
    LINE_F3 *q;
    DR_AREA *s;
    SPRT *t;
    POLY_F3 *u;
    u8 *base;
    int i;
    int j;

    base = (u8 *)sys_heap_alloc(0x7B8);
    hud_map_prims[0] = (HudMapPrims *)base;
    hud_map_prims[1] = (HudMapPrims *)base + 1;
    HUD_ANCHOR(7, base, (HudMapPrims *)base + 2, HUD_ANCHOR_BOTTOM | HUD_ANCHOR_LEFT); /* over the radar */

    for (i = 0; i < 2; i++) {
        p = hud_map_prims[i];

        SetPolyFT4(&p->map);
        SetSemiTrans((void *)p, 1);

        p->map.r0 = 0x94;
        p->map.g0 = 0x94;
        p->map.b0 = 0x94;
        p->map.tpage = 5;
        SetLineF4(&p->north);

        *(u32 *)&p->north.r0 = 0x4EFFFFFF;
        setlen(&p->tpage[0], 1);
        p->tpage[0].code[0] = 0xE1000039;
        setlen(&p->tpage[1], 1);
        p->tpage[1].code[0] = 0xE1000019;
        SetSprt(&p->plr);

        t = p->blip;

        p->plr.u0 = 0x54;
        p->plr.v0 = 6;
        p->plr.w = 7;
        p->plr.h = 9;
        p->plr.r0 = 0x80;
        p->plr.g0 = 0x80;
        p->plr.b0 = 0x80;
        p->plr.clut = 0x7903;
        {
            u16 x = hud_map_cx;
            u16 y = hud_map_y;

            p->plr.x0 = x - 3;
            p->plr.y0 = y - 4;
        }

        for (j = 0; j < 0x22;) {
            SetSprt(t);
            j++;
            t->r0 = 0x80;
            t->g0 = 0x80;
            t->b0 = 0x80;
            t->u0 = 0;
            t->v0 = 0;
            t->w = 3;
            t->h = 3;
            t++;
        }

        u = &p->tgt_arrow;
        SetPolyF3(u);
        p->tgt_arrow.r0 = 0x20;
        p->tgt_arrow.g0 = 0x80;
        p->tgt_arrow.b0 = 0x20;
        SetSemiTrans((void *)u, 1);

        q = &p->frame[0];
        SetLineF3(q);
        q = &p->frame[1];
        *(u32 *)&p->frame[0].r0 = 0x4A10FF30;
        {
            u16 x = hud_map_cx;
            u16 y = hud_map_y;

            p->frame[0].x0 = x - 0x3C;
            p->frame[0].y0 = y - 0x3C;
            p->frame[0].x1 = x + 0x3C;
            p->frame[0].y1 = y - 0x3C;
            p->frame[0].x2 = x + 0x3C;
            p->frame[0].y2 = y + 0x3C;
        }

        SetLineF3(q);
        s = p->area;
        *(u32 *)&p->frame[1].r0 = 0x4A10FF30;
        {
            u16 x = hud_map_cx;
            u16 y = hud_map_y;

            p->frame[1].x0 = x + 0x3C;
            p->frame[1].y0 = y + 0x3C;
            p->frame[1].x1 = x - 0x3C;
            p->frame[1].y1 = y + 0x3C;
            p->frame[1].x2 = x - 0x3C;
            p->frame[1].y2 = y - 0x3C;
        }

        CatPrim((int *)&p->frame[0], (void *)q);

        q = &p->edge[0];
        SetLineF3(q);
        q = &p->edge[1];
        *(u32 *)&p->edge[0].r0 = 0x4A10FF30;
        SetLineF3(q);
        *(u32 *)&p->edge[1].r0 = 0x4A10FF30;
        CatPrim((int *)&p->edge[0], (void *)q);

        q = &p->bound[0];
        SetLineF3(q);
        q = &p->bound[1];
        *(u32 *)&p->bound[0].r0 = 0x4A10FF30;
        SetLineF3(q);
        *(u32 *)&p->bound[1].r0 = 0x4A10FF30;
        CatPrim((int *)&p->bound[0], (void *)q);

        SetTile(&p->bg);
        p->bg.w = 0x77;
        p->bg.h = 0x77;
        *(u32 *)&p->bg.r0 = hud_map_bg_color | 0x62000000;
        {
            u16 x = hud_map_cx;
            u16 y = hud_map_y;

            p->bg.x0 = x - 0x3B;
            p->bg.y0 = y - 0x3B;
        }

        r.x = 0;
        if (i != 0) {
            r.y = 0xF0;
        } else {
            r.y = 0;
        }
        r.w = 0x140;
        r.h = 0xF0;
        SetDrawArea(s, &r);

        s++;
        r.x = hud_map_cx - 0x3B;
        {
            int y = *(s16 *)&hud_map_y;

            if (i != 0) {
                r.y = y + 0xB5;
            } else {
                r.y = y - 0x3B;
            }
        }
        r.w = 0x77;
        r.h = 0x77;
        SetDrawArea(s, &r);
    }
}

/* Map display (hud_data flag 0x10, while pad button 0x1000 is held in flight; it
   replaces the radar): places the view rectangle and the marker of the tracked
   target on the scratchpad, collects a blip (position, colour, shape) for each
   visible object, rotates all the points by the view heading and links the
   radar primitives of this frame. */
void hud_draw_map(void)
{
    short xy[2];
    short off[2];
    int d;
    HudMapPrims *p;
    HudMapScr *s;
    int x;
    int y;
    int k;
    int i;
    int a;
    int a0;
    int c;
    int sn;
    Actor *e;
    int t;
    int *pt;
    int *col;
    short *v;
    SPRT *q;
    DR_AREA *r;
    short *pxy;
    XY16 *w;
    DR_TPAGE *m;

    s = &SCRATCH->hud.map;
    pxy = xy;
    hud_map_blip_count = 0;
    p = hud_map_prims[disp_buf];
    r = &p->area[0];
    addPrim(hud_ot, r);
    r = &p->area[1];
    x = hud_map_center[0];
    y = -hud_map_center[2];
    x >>= 11;
    y >>= 11;
    x += 0x80000;
    y += 0x80000;
    x /= 4096;
    y /= 4096;
    off[0] = 0;
    off[1] = 0;
    if (x < 0x56) {
        off[0] = 0x56 - x;
        x = 0x56;
    } else if (x >= 0xAA) {
        off[0] = 0xA9 - x;
        x = 0xA9;
    }
    if (y < 0x56) {
        off[1] = 0x56 - y;
        y = 0x56;
    } else if (y >= 0xAA) {
        off[1] = 0xA9 - y;
        y = 0xA9;
    }
    if (x & 1) {
        x--;
        off[0]--;
    }
    pxy[0] = x;
    pxy[1] = y;
    s->north[0].x = -4;
    s->north[0].y = -0x31;
    s->north[1].x = 4;
    s->north[1].y = -0x31;
    s->north[2].x = 0;
    s->north[2].y = -0x37;
    s->north[3].x = 0;
    s->north[3].y = -0x25;
    s->edge[0].x = off[0] - 0x56;
    s->edge[0].y = off[1] - 0x56;
    s->edge[1].x = off[0] + 0x56;
    s->edge[1].y = off[1] - 0x56;
    s->edge[2].x = off[0] + 0x56;
    s->edge[2].y = off[1] + 0x56;
    s->edge[3].x = off[0] - 0x56;
    s->edge[3].y = off[1] + 0x56;
    s->bound[0].x = off[0] - 0x66;
    s->bound[0].y = off[1] - 0x66;
    s->bound[1].x = off[0] + 0x66;
    s->bound[1].y = off[1] - 0x66;
    s->bound[2].x = off[0] + 0x66;
    s->bound[2].y = off[1] + 0x66;
    s->bound[3].x = off[0] - 0x66;
    s->bound[3].y = off[1] + 0x66;
    i = tgt_nearest_enemy(3, &d);
    if (i >= 0 && d > 0x33A60) {
        int cx, cy;
        Actor *o;
        int ex;
        Actor *e;
        k = i;
        e = obj_table[k];
        o = obj_table[0];
        ex = e->m.pos.vx;
        a = -ratan2(e->m.pos.vz - o->m.pos.vz, ex - o->m.pos.vx) - hud_map_angle;
        a0 = a;
        if (a > 0x1000)
            a -= 0x1000;
        if (a < 0)
            a += 0x1000;
        c = rcos(a);
        sn = rsin(a);
        cx = (c * 24 >> 12) + *(short *)&hud_map_cx;
        cy = (sn * 24 >> 12) + *(short *)&hud_map_y;
        a = a0 + 0x400;
        c = rcos(a);
        sn = rsin(a);
        /* FAKE(dead): generates no code (the store is dead and the branch around it goes
           with it), but it ends the basic block here: retail allocates cx and
           cy as values that live across blocks, after a, c, p and s. */
        if (sn < 0)
            t = 0;
        s->arrow[0].x = (sn * 8 >> 12) + cx;
        s->arrow[0].y = (-(c * 8) >> 12) + cy;
        s->arrow[1].x = ((-(c * 4) - sn * 8) >> 12) + cx;
        s->arrow[1].y = ((c * 8 - sn * 4) >> 12) + cy;
        s->arrow[2].x = ((c * 4 - sn * 8) >> 12) + cx;
        s->arrow[2].y = ((sn * 4 + c * 8) >> 12) + cy;
    } else
        k = -1;

    v = (short *)s->blip;
    pt = hud_map_pts;
    col = hud_map_cols;
    for (i = 2; i < flt_placement_count + 1; i++) {
        if (hud_map_blip_count >= 0x22)
            break;
        e = obj_table[i];
        if ((e->flags & 0x140) != 0x140)
            continue;
        if (e->plr_dist > 0x40000)
            continue;
        /* PERFRAME(every): a jammed aircraft shows on the map on one step
           in 64 of the mode's count, its own (its number). */
        if ((e->flags & 0x20) && !((sys_frame_count & 0x3F) == e->tgt && tgt_detect_range >= e->plr_dist)
            && (e->flags & 0x60000))
            continue;
        if (e->hp <= 0)
            continue;
        if ((e->flags & 0x20800) != 0x20800 && !(e->flags & 0x10000))
            continue;
        if (e->flags & 0x10800)
            *col = 0x64808080;
        else
            *col = 0x66202020;
        {
            int x, y;
            x = e->m.pos.vx - hud_map_center[0];
            y = hud_map_center[2] - e->m.pos.vz;
            x >>= 11;
            y >>= 11;
            x /= 4096;
            y /= 4096;
            v[0] = x - 1;
            v[1] = y - 1;
        }
        t = (e->flags & 0x20000) ? 3 : 0;
        if (e->flags & 0x40000)
            t = 6;
        else if (e->flags & 2) {
            t++;
            if (e->flags & 4)
                t++;
        }
        v += 2;
        col++;
        *pt = hud_map_blip_uvs[t];
        pt++;
        hud_map_blip_count++;
    }

    {
        int unused[6]; /* FAKE(pad): retail's frame has room for locals the code never touches */
    }
    c = rcos(-hud_map_angle);
    sn = rsin(-hud_map_angle);
    w = (XY16 *)s;
    for (i = 0; i < hud_map_blip_count + 0xC; i++) {
        int x, y;
        x = w[i].x;
        y = w[i].y;
        w[i].x = *(short *)&hud_map_cx + ((x * c - y * sn) >> 12);
        w[i].y = *(short *)&hud_map_y + ((x * sn + y * c) >> 12);
    }

    /* PERFRAME(every): the target's arrow shows 8 steps in 16 and its
       colour runs through 8 values, one a step. */
    if (k >= 0 && (sys_frame_count & 8)) {
        int t;
        t = sys_frame_count & 7;
        p->tgt_arrow.r0 = t * 4;
        p->tgt_arrow.g0 = t << 5;
        p->tgt_arrow.b0 = t * 4;
        *(int *)&p->tgt_arrow.x0 = *(int *)&s->arrow[0];
        *(int *)&p->tgt_arrow.x1 = *(int *)&s->arrow[1];
        *(int *)&p->tgt_arrow.x2 = *(int *)&s->arrow[2];
        addPrim(hud_ot, &p->tgt_arrow);
    }
    *(int *)&p->north.x0 = *(int *)&s->north[0];
    *(int *)&p->north.x1 = *(int *)&s->north[1];
    *(int *)&p->north.x2 = *(int *)&s->north[2];
    *(int *)&p->north.x3 = *(int *)&s->north[3];
    addPrim(hud_ot, &p->north);
    if (hud_data->radar_clear || hud_data->radar_visible) {
        q = p->blip;
        v = (short *)s->blip;
        pt = hud_map_pts;
        col = hud_map_cols;
        for (i = 0; i < hud_map_blip_count; i++, col++, v += 2, pt++, q++) {
            *(u_long *)&q->r0 = *col;
            *(int *)&q->x0 = *(int *)v;
            *(int *)&q->u0 = *pt;
            addPrim(hud_ot, q);
        }
    }
    q = &p->plr;
    addPrim(hud_ot, q);
    m = &p->tpage[0];
    setlen(m, 1);
    m->code[0] = GetTPage(0, hud_blend_mode, 0x240, 0x100) | 0xE1000000;
    addPrim(hud_ot, m);
    *(int *)&p->edge[0].x0 = *(int *)&s->edge[0];
    *(int *)&p->edge[0].x1 = *(int *)&s->edge[1];
    *(int *)&p->edge[0].x2 = *(int *)&s->edge[2];
    *(int *)&p->edge[1].x0 = *(int *)&s->edge[2];
    *(int *)&p->edge[1].x1 = *(int *)&s->edge[3];
    *(int *)&p->edge[1].x2 = *(int *)&s->edge[0];
    setaddr(&p->edge[1], getaddr(hud_ot));
    d = 0xFF;
    setaddr(hud_ot, &p->edge[0]);
    *(int *)&p->bound[0].r0 = 0x480000FF;
    *(int *)&p->bound[0].x0 = *(int *)&s->bound[0];
    *(int *)&p->bound[0].x1 = *(int *)&s->bound[1];
    *(int *)&p->bound[0].x2 = *(int *)&s->bound[2];
    *(int *)&p->bound[1].r0 = 0x480000FF;
    *(int *)&p->bound[1].x0 = *(int *)&s->bound[2];
    *(int *)&p->bound[1].x1 = *(int *)&s->bound[3];
    *(int *)&p->bound[1].x2 = *(int *)&s->bound[0];
    addPrims(hud_ot, &p->bound[0], &p->bound[1]);
    *(short *)&p->map.u0 = (xy[0] - 0x56) | ((xy[1] - 0x56) << 8);
    *(short *)&p->map.u1 = (xy[0] + 0x56) | ((xy[1] - 0x56) << 8);
    *(short *)&p->map.u3 = (xy[0] + 0x56) | ((xy[1] + 0x56) << 8);
    *(short *)&p->map.u2 = (xy[0] - 0x56) | ((xy[1] + 0x56) << 8);
    *(int *)&p->map.x0 = *(int *)&s->edge[0];
    *(int *)&p->map.x1 = *(int *)&s->edge[1];
    *(int *)&p->map.x3 = *(int *)&s->edge[2];
    *(int *)&p->map.x2 = *(int *)&s->edge[3];
    p->map.clut = 0x7B40;
    addPrim(hud_ot, &p->map);
    addPrim(hud_ot, r);
    addPrim(hud_ot, &p->bg);
    addPrims(hud_ot, &p->frame[0], &p->frame[1]);
    m = &p->tpage[1];
    addPrim(hud_ot, m);
}

/* Allocates the two radar primitive buffers (one per frame, 0xC9C bytes each)
   and sets up their fixed primitives. */
void hud_init_radar(void)
{
    int i;
    int j;
    unsigned int a;
    RadarPrims *p;
    char *q;
    SPRT *sp;
    TILE *tp;
    int y;

    hud_radar_prims[0] = (RadarPrims *)sys_heap_alloc(2 * sizeof(RadarPrims));
    hud_radar_prims[1] = hud_radar_prims[0] + 1;
    HUD_ANCHOR(6, hud_radar_prims[0], hud_radar_prims[0] + 2, HUD_ANCHOR_BOTTOM | HUD_ANCHOR_LEFT); /* at the bottom left */
    hud_radar_cluts[0] = 0x7902;
    hud_radar_cluts[2] = 0x7901;
    hud_radar_cluts[1] = 0x7903;
    hud_radar_cluts[3] = 0x78C0;
    hud_radar_cluts[4] = 0x7900;
    hud_radar_colors[0] = 0xF06E00;
    hud_radar_colors[2] = 0xF0F0;
    hud_radar_colors[1] = 0xF0F0F0;
    hud_radar_colors[3] = 0xF0;
    hud_radar_colors[4] = 0xF000F0;

    for (i = 0; i < 2; i++) {
        p = hud_radar_prims[i];
        SetSprt(&p->frame[0][0]);
        SetSemiTrans(p, 1);
        p->frame[0][0].r0 = 0x80;
        p->frame[0][0].g0 = 0x80;
        p->frame[0][0].b0 = 0x80;
        *(unsigned int *)&p->frame[0][0].x0 = 0x220000;
        *(unsigned int *)&p->frame[0][0].u0 = 0x79011C82;
        *(unsigned int *)&p->frame[0][0].w = 0x50049;
        sp = &p->frame[0][1];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[0][1].r0 = 0x80;
        p->frame[0][1].g0 = 0x80;
        p->frame[0][1].b0 = 0x80;
        *(unsigned int *)&p->frame[0][1].x0 = 0x22;
        *(unsigned int *)&p->frame[0][1].u0 = 0x7901330C;
        *(unsigned int *)&p->frame[0][1].w = 0x490005;
        CatPrim((int *)&p->frame[0][0], (void *)sp);
        sp = &p->frame[0][2];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[0][2].r0 = 0x80;
        p->frame[0][2].g0 = 0x80;
        p->frame[0][2].b0 = 0x80;
        *(unsigned int *)&p->frame[0][2].x0 = 0x410001;
        *(unsigned int *)&p->frame[0][2].u0 = 0x79019E94;
        *(unsigned int *)&p->frame[0][2].w = 0x60021;
        CatPrim((int *)&p->frame[0][1], (void *)sp);
        sp = &p->frame[1][0];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[1][0].r0 = 0x80;
        p->frame[1][0].g0 = 0x80;
        p->frame[1][0].b0 = 0x80;
        *(unsigned int *)&p->frame[1][0].x0 = 0x290000;
        *(unsigned int *)&p->frame[1][0].u0 = 0x79011782;
        *(unsigned int *)&p->frame[1][0].w = 0x50049;
        sp = &p->frame[1][1];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[1][1].r0 = 0x80;
        p->frame[1][1].g0 = 0x80;
        p->frame[1][1].b0 = 0x80;
        *(unsigned int *)&p->frame[1][1].x0 = 0x22;
        *(unsigned int *)&p->frame[1][1].u0 = 0x79013306;
        *(unsigned int *)&p->frame[1][1].w = 0x490005;
        CatPrim((int *)&p->frame[1][0], (void *)sp);
        sp = &p->frame[1][2];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[1][2].r0 = 0x80;
        p->frame[1][2].g0 = 0x80;
        p->frame[1][2].b0 = 0x80;
        *(unsigned int *)&p->frame[1][2].x0 = 0x410001;
        *(unsigned int *)&p->frame[1][2].u0 = 0x79019E72;
        *(unsigned int *)&p->frame[1][2].w = 0x60021;
        CatPrim((int *)&p->frame[1][1], (void *)sp);
        sp = &p->frame[2][0];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[2][0].r0 = 0x80;
        p->frame[2][0].g0 = 0x80;
        p->frame[2][0].b0 = 0x80;
        *(unsigned int *)&p->frame[2][0].x0 = 0x300000;
        *(unsigned int *)&p->frame[2][0].u0 = 0x79011282;
        *(unsigned int *)&p->frame[2][0].w = 0x50049;
        sp = &p->frame[2][1];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[2][1].r0 = 0x80;
        p->frame[2][1].g0 = 0x80;
        p->frame[2][1].b0 = 0x80;
        *(unsigned int *)&p->frame[2][1].x0 = 0x22;
        *(unsigned int *)&p->frame[2][1].u0 = 0x79013300;
        *(unsigned int *)&p->frame[2][1].w = 0x490005;
        CatPrim((int *)&p->frame[2][0], (void *)sp);
        sp = &p->frame[2][2];
        SetSprt(sp);
        SetSemiTrans(sp, 1);
        p->frame[2][2].r0 = 0x80;
        p->frame[2][2].g0 = 0x80;
        p->frame[2][2].b0 = 0x80;
        *(unsigned int *)&p->frame[2][2].x0 = 0x410001;
        *(unsigned int *)&p->frame[2][2].u0 = 0x79019E50;
        *(unsigned int *)&p->frame[2][2].w = 0x60021;
        CatPrim((int *)&p->frame[2][1], (void *)sp);
        SetLineF3(&p->fov[0]);
        *(unsigned int *)&p->fov[0].r0 = 0x4A00FF00;
        *(unsigned int *)&p->fov[0].x0 = 0xF;
        *(unsigned int *)&p->fov[0].x1 = 0x240024;
        *(unsigned int *)&p->fov[0].x2 = 0x39;
        SetLineF3(&p->fov[1]);
        *(unsigned int *)&p->fov[1].r0 = 0x4A00FF00;
        *(unsigned int *)&p->fov[1].x0 = 0xA;
        *(unsigned int *)&p->fov[1].x1 = 0x2B0024;
        *(unsigned int *)&p->fov[1].x2 = 0x3E;
        SetLineF3(&p->fov[2]);
        *(unsigned int *)&p->fov[2].r0 = 0x4A00FF00;
        *(unsigned int *)&p->fov[2].x0 = 0x7;
        *(unsigned int *)&p->fov[2].x1 = 0x320024;
        *(unsigned int *)&p->fov[2].x2 = 0x41;
        sp = (SPRT *)&p->arc[0][0];
        SetLineF4((void *)sp);
        *(unsigned int *)&p->arc[0][0].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[0][0].x0 = 0x14001B;
        *(unsigned int *)&p->arc[0][0].x1 = 0x13001D;
        *(unsigned int *)&p->arc[0][0].x2 = 0x12001F;
        *(unsigned int *)&p->arc[0][0].x3 = 0x120024;
        q = (char *)&p->arc[0][1];
        SetLineF4((void *)q);
        *(unsigned int *)&p->arc[0][1].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[0][1].x0 = 0x14002D;
        *(unsigned int *)&p->arc[0][1].x1 = 0x13002B;
        *(unsigned int *)&p->arc[0][1].x2 = 0x120029;
        *(unsigned int *)&p->arc[0][1].x3 = 0x120024;
        CatPrim((int *)sp, (void *)q);
        q = (char *)&p->arc[1][0];
        SetLineF4((void *)q);
        *(unsigned int *)&p->arc[1][0].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[1][0].x0 = 0xC0012;
        *(unsigned int *)&p->arc[1][0].x1 = 0x90017;
        *(unsigned int *)&p->arc[1][0].x2 = 0x8001E;
        *(unsigned int *)&p->arc[1][0].x3 = 0x70024;
        q = (char *)&p->arc[1][1];
        SetLineF4((void *)q);
        *(unsigned int *)&p->arc[1][1].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[1][1].x0 = 0xC0036;
        *(unsigned int *)&p->arc[1][1].x1 = 0x90031;
        *(unsigned int *)&p->arc[1][1].x2 = 0x8002A;
        *(unsigned int *)&p->arc[1][1].x3 = 0x70024;
        CatPrim((int *)&p->arc[1][0], (void *)q);
        q = (char *)&p->arc[2][0];
        SetLineF4((void *)q);
        *(unsigned int *)&p->arc[2][0].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[2][0].x0 = 0x5000A;
        *(unsigned int *)&p->arc[2][0].x1 = 0x3000E;
        *(unsigned int *)&p->arc[2][0].x2 = 0x10012;
        *(unsigned int *)&p->arc[2][0].x3 = 0x17;
        q = (char *)&p->arc[2][1];
        SetLineF4((void *)q);
        *(unsigned int *)&p->arc[2][1].r0 = 0x4E00FF00;
        *(unsigned int *)&p->arc[2][1].x0 = 0x5003E;
        *(unsigned int *)&p->arc[2][1].x1 = 0x3003A;
        *(unsigned int *)&p->arc[2][1].x2 = 0x10036;
        *(unsigned int *)&p->arc[2][1].x3 = 0x31;
        CatPrim((int *)&p->arc[2][0], (void *)q);
        /* The radar's frame is two LINE_F3 corners, (8,156)-(82,156)-(82,230)
           and (82,230)-(8,230)-(8,156) (fixed values, drawn under the
           frame's own offset, y adding this frame buffer's base a), around
           the 73x73 background TILE at (0,0) under ofs[1]'s drawing offset
           (9, 157 + a). The tile covers 9..81 on x and 157..229 on y, so the
           frame's lines sit just outside it on every side. A port that draws
           the lines thinner or thicker than one console pixel must keep them
           outside the tile. */
        q = (char *)&p->box[0];
        SetTile(&p->bg);
        *(unsigned int *)&p->bg.r0 = 0x62000200;
        *(unsigned int *)&p->bg.x0 = 0x0;
        *(unsigned int *)&p->bg.w = 0x490049;
        SetLineF3((void *)q);
        *(unsigned int *)&p->box[0].r0 = 0x4A00FF00;
        *(unsigned int *)&p->box[0].x0 = 0x9C0008;
        *(unsigned int *)&p->box[0].x1 = 0x9C0052;
        *(unsigned int *)&p->box[0].x2 = 0xE60052;
        sp = (SPRT *)&p->box[1];
        SetLineF3((void *)sp);
        *(unsigned int *)&p->box[1].r0 = 0x4A00FF00;
        *(unsigned int *)&p->box[1].x0 = 0xE60052;
        *(unsigned int *)&p->box[1].x1 = 0xE60008;
        *(unsigned int *)&p->box[1].x2 = 0x9C0008;
        CatPrim((int *)q, (void *)sp);
        a = (i != 0) ? 0xF0 : 0;
        setlen(&p->area[0], 2);
        y = a;
        p->area[0].code[0] = (y << 10) | 0xE3000000;
        p->area[0].code[1] = ((y + 0xEF) << 10) | 0xE400013F;
        setlen(&p->area[1], 2);
        y = a + 0x9D;
        p->area[1].code[0] = (y << 10) | 0xE3000009;
        p->area[1].code[1] = ((y + 0x48) << 10) | 0xE4000051;
        setlen(&p->ofs[0], 1);
        y = a;
        p->ofs[0].code[0] = (y << 11) | 0xE5000000;
        setlen(&p->ofs[1], 1);
        y = a + 0x9D;
        p->ofs[1].code[0] = (y << 11) | 0xE5000009;
        setlen(&p->tpage[0], 1);
        p->tpage[0].code[0] = 0xE1000439;
        setlen(&p->tpage[1], 1);
        p->tpage[1].code[0] = 0xE1000419;
        setlen(&p->tpage[2], 1);
        p->tpage[2].code[0] = 0xE1000439;
        setlen(&p->tpage[3], 1);
        p->tpage[3].code[0] = 0xE1000419;
        sp = p->blip;
        for (j = 0; j < 0x20; j++, sp++) {
            SetSprt(sp);
            SetSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
        }
        tp = p->dot;
        for (j = 0; j < 0x20; j++, tp++) {
            SetTile(tp);
            *(unsigned int *)&tp->w = 0x30003;
        }
        tp = p->msl;
        for (j = 0; j < 0x10; j++, tp++) {
            SetTile(tp);
            *(u_long *)&tp->r0 = 0x60D0D080;
            *(unsigned int *)&tp->w = 0x20002;
        }
        sp = p->mark;
        for (j = 0; j < 0x20; j++, sp++) {
            SetSprt(sp);
            SetSemiTrans(sp, 1);
            sp->r0 = 0x80;
            sp->g0 = 0x80;
            sp->b0 = 0x80;
            *(unsigned int *)&sp->u0 = 0xF3C;
            *(unsigned int *)&sp->w = 0x30003;
        }
        SetLineF2(&p->la);
        *(unsigned int *)&p->la.r0 = 0x40F06E00;
        SetLineF2(&p->lb);
        p->lb.r0 = 0xFF;
        p->lb.g0 = 0;
        p->lb.b0 = 0;
        SetLineF3(&p->lc);
        p->lc.r0 = 0xFF;
        p->lc.g0 = 0;
        p->lc.b0 = 0;
        tp = p->noise;
        for (j = 0; j < 0x23; j++, tp++) {
            SetTile(tp);
            *(u_long *)&tp->r0 = 0x6000FF00;
            if (j % 7) {
                *(unsigned int *)&tp->w = 0x10001;
            } else {
                *(unsigned int *)&tp->w = 0x10003;
            }
            if (j != 0) {
                CatPrim((int *)(tp - 1), (void *)tp);
            }
        }
    }
}

/* Radar display: links this frame's primitives from hud_radar_prims[disp_buf]
   for scale `mode` (0..2), projects fixed points into line primitives,
   collects up to 42 blips (12-byte records at 0x1F800200) from the
   obj_table actors and the wpn_missiles entries flagged 0x100, rotated by
   -hud_map_angle, and links a sprite or tile per blip by its type. The blips
   of actors `tgt`, `lock` and `sel` are marked. Jammed, it scatters noise
   tiles by rand; paused, it seeds rand from sys_frame_count first, so a
   paused frame's noise holds still, and the game's random numbers start
   again from that seed when it goes on. */
void hud_draw_radar(int mode, int tgt, int lock, int sel)
{
    RadarPt pt[2];
    RadarPt pt4[4];
    DR_AREA *A;
    RadarEnv2 *B;
    DR_TPAGE *T;
    unsigned int n;
    int uu UNSET_INIT(0), vv UNSET_INIT(0), w UNSET_INIT(0), h UNSET_INIT(0);
    RadarPrims *p;
    LINE_F3 *q;
    int c, s;
    int cy;
    int i;
    int x, y, z;
    Actor *e;
    int fl;
    int ang;
    RadarBlip *b;
    Missile *m;
    SPRT *spr;
    SPRT *s16;
    TILE *tile;
    TILE *t8;
    LINE_F2 *ln;
    LINE_F3 *ln3;
    int type;
    unsigned char col;
    int v;
    int clut;
    int X UNSET_INIT(0), Y UNSET_INIT(0);

    n = 0;
    b = SCRATCH->hud.blips;
    p = hud_radar_prims[disp_buf];
    T = &p->tpage[0];
    setlen(T, 1);
    T->code[0] = (hud_blend_mode << 5) | 0xE1000419;
    addPrim(hud_ot, T);
    q = &p->box[0];
    setaddr(&p->box[1], getaddr(hud_ot)), setaddr(hud_ot, q);
    A = &p->area[0];
    B = &p->ofs[0];
    addPrim(hud_ot, B);
    T = &p->tpage[1];
    addPrim(hud_ot, A);
    B = &p->ofs[1];
    A = &p->area[1];
    if (hud_data->radar_clear == 0 && hud_data->jam_noise != 0) {
        tile = p->noise;
        setaddr(&p->noise[0x22], getaddr(hud_ot)), setaddr(hud_ot, tile);
        if (sys_paused != 0) {
            srand(sys_frame_count * 5 - 1);
        }
        i = 0;
        do {
            int r;
            i++;
            r = rand() / 442 % 73 + 1;
            *(int *)&tile->x0 = ((rand() / 442 % 73 + 1) << 16) | r;
            tile++;
        } while (i < 0x23);
    }
    c = rcos(-hud_map_angle);
    s = rsin(-hud_map_angle);
    if (mode != 0) {
        cy = 0x2B;
        if (mode == 2) {
            cy = 0x32;
        }
    } else {
        cy = 0x24;
    }
    ln = &p->la;
    if (flt_phase == 0x100) {
        type = (land_rect.x0 + land_rect.x1) >> 1;
        pt[0].y = land_rect.z0;
        pt[0].x = type;
        pt[1].x = type;
        pt[1].y = land_rect.z1;
        if (plr_land_flags & 0x10000000) {
            int t = type + 0x42000;
            pt[0].x = t;
            pt[1].x = t;
        }
        for (i = 0; i < 2; i++) {
            int x, y;
            x = ((pt[i].x - hud_map_center[0]) >> 11) / (0x71D >> mode);
            y = ((hud_map_center[2] - pt[i].y) >> 11) / (0x71D >> mode);
            pt[i].x = ((x * c - y * s) >> 12) + 0x24;
            pt[i].y = cy + ((x * s + y * c) >> 12);
            pt[i].x = (unsigned short)pt[i].x;
            pt[i].y = (unsigned short)pt[i].y;
        }
        *(int *)&ln->x0 = (pt[0].y << 16) | pt[0].x;
        *(int *)&ln->x1 = (pt[1].y << 16) | pt[1].x;
        addPrim(hud_ot, ln);
    }
    if (hud_data->event_flags & 8) {
        LINE_F2 *q = &p->lb;
        /* PERFRAME(every): blinks 16 steps on, 16 off, by the mode's step
           count. */
        if (sys_frame_count & 0x10) {
            ln3 = &p->lc;
            if (flt_mission == 0x19) {
                pt4[0].x = 0x073FE800;
                pt4[0].y = 0xFC950000;
                pt4[1].x = 0x073FE800;
                pt4[1].y = 0xFA240000;
                pt4[2].x = 0x077E6800;
                pt4[2].y = 0xFAA10000;
                pt4[3].x = 0x07016800;
                pt4[3].y = 0xFAA10000;
            } else {
                pt4[0].x = 0xFA41F800;
                pt4[0].y = 0x01D4C000;
                pt4[1].x = 0xFA41F800;
                pt4[1].y = 0x0445C000;
                pt4[2].x = 0xFA807800;
                pt4[2].y = 0x03C8C000;
                pt4[3].x = 0xFA037800;
                pt4[3].y = 0x03C8C000;
            }
            for (i = 0; i < 4; i++) {
                int x, y;
                x = ((pt4[i].x - hud_map_center[0]) >> 11) / (0x71D >> mode);
                y = ((hud_map_center[2] - pt4[i].y) >> 11) / (0x71D >> mode);
                pt4[i].x = ((x * c - y * s) >> 12) + 0x24;
                pt4[i].y = cy + ((x * s + y * c) >> 12);
                pt4[i].x = (unsigned short)pt4[i].x;
                pt4[i].y = (unsigned short)pt4[i].y;
            }
            *(int *)&q->x0 = (pt4[0].y << 16) | pt4[0].x;
            *(int *)&q->x1 = (pt4[1].y << 16) | pt4[1].x;
            *(int *)&ln3->x0 = (pt4[2].y << 16) | pt4[2].x;
            *(int *)&ln3->x1 = (pt4[1].y << 16) | pt4[1].x;
            *(int *)&ln3->x2 = (pt4[3].y << 16) | pt4[3].x;
            addPrim(hud_ot, q);
            addPrim(hud_ot, ln3);
        }
    }
    for (i = 2; i < flt_placement_count + 1; i++) {
        if (n >= 0x2A)
            break;
        e = obj_table[i];
        fl = e->flags;
        if ((fl & 0x140) != 0x140)
            continue;
        if (e->hp <= 0)
            continue;
        if (e->plr_dist > 0x16A09)
            continue;
        if ((fl & 0x20) && tgt_detect_range < e->plr_dist && (fl & 0x60000))
            continue;
        x = (e->m.pos.vx - hud_map_center[0]) >> 11;
        x /= 0x71D >> mode;
        z = (e->m.pos.vy - hud_map_center[1]) >> 11;
        y = (hud_map_center[2] - e->m.pos.vz) >> 11;
        if ((unsigned int)(x + 0x3A) >= 0x75)
            continue;
        y /= 0x71D >> mode;
        if ((unsigned int)(y + 0x3A) >= 0x75)
            continue;
        ang = (e->m.rot.yaw - hud_map_angle + 0x2080) & 0xFFF;
        ang >>= 8;
        if (z < -0xFA0)
            z = 2;
        else
            z = z < 0xFA1;
        b->x = ((x * c - y * s) >> 12) + 0x24;
        b->y = cy + ((x * s + y * c) >> 12);
        if (e->flags & 0x10000)
            b->kind = 0;
        else if ((unsigned short)(e->s90 - 2) < 2)
            b->kind = 2;
        else
            b->kind = 1;
        {
            int f = e->flags;
            if (f & 1) {
                if ((f & 0x20) && e->missiles_out == 0 && !(f & 0x10000))
                    b->type = 2;
                else
                    b->type = 1;
            } else if (f & 4)
                b->type = 0x10;
            else
                b->type = 4;
        }
        if (i == tgt)
            b->type |= 0x80;
        if (i == lock && !(e->flags & 0x20))
            b->type |= 0x40;
        if (i == sel)
            b->kind = 4;
        if (e->flags & 0x800)
            b->kind = 3;
        b->zc = z;
        b->ang = ang;
        b->d = e->plr_dist;
        b++;
        n++;
    }
    for (i = 0; i < 16; i++) {
        int y;
        if (n >= 0x2A)
            break;
        m = &wpn_missiles[i];
        if (!(m->flags & 0x100))
            continue;
        x = ((m->pos.vx - hud_map_center[0]) >> 11) / (0x71D >> mode);
        y = (hud_map_center[2] - m->pos.vz) >> 11;
        if ((unsigned int)(x + 0x3A) >= 0x75)
            continue;
        y /= 0x71D >> mode;
        if ((unsigned int)(y + 0x3A) >= 0x75)
            continue;
        n++;
        b->x = ((x * c - y * s) >> 12) + 0x24;
        b->y = cy + ((x * s + y * c) >> 12);
        b->type = 8;
        b++;
    }
    spr = p->frame[mode];
    q = &p->fov[mode];
    setaddr(spr + 2, getaddr(hud_ot)), setaddr(hud_ot, spr);
    addPrim(hud_ot, q);
    if (mode != 2) {
        LINE_F4 *r = p->arc[mode];
        setaddr(r + 1, getaddr(hud_ot)), setaddr(hud_ot, r);
    }
    b = SCRATCH->hud.blips;
    spr = p->blip;
    s16 = p->mark;
    tile = p->dot;
    t8 = p->msl;
    addPrim(hud_ot, T);
    T++;
    if (hud_data->radar_clear != 0 || hud_data->radar_visible != 0) {
        for (i = 0; i < (int)n; i++, b++) {
            type = b->type;
            col = 0x80;
            /* PERFRAME(every): a blip of this type shows on odd steps; a
               marked one's colour swings 8 a step, 16 steps there and back. */
            if ((type & 0x80) && (sys_frame_count & 1))
                continue;
            switch (type & 0x1F) {
            case 1:
                clut = hud_radar_cluts[b->kind];
                if (type & 0x40) {
                    if (sys_frame_count * 8 % 128 < 0x40)
                        col = sys_frame_count * 8 % 64 + 0x40;
                    else
                        col = 0x80 - sys_frame_count * 8 % 64;
                }
                spr->r0 = col;
                spr->g0 = col;
                spr->b0 = col;
                switch (b->zc) {
                case 0:
                    vv = 0x22;
                    w = 4;
                    h = 4;
                    X = (b->x - 2) & 0xFFFF;
                    Y = b->y - 2;
                    uu = b->ang * 4 + 0x80;
                    break;
                case 1:
                    vv = 0x18;
                    w = 6;
                    h = 6;
                    X = (b->x - 3) & 0xFFFF;
                    Y = b->y - 3;
                    uu = b->ang * 6;
                    break;
                case 2:
                    vv = 0x1E;
                    w = 8;
                    h = 8;
                    X = (b->x - 4) & 0xFFFF;
                    Y = b->y - 4;
                    uu = b->ang * 8;
                    break;
                }
                *(int *)&spr->x0 = (Y << 16) | X;
                *(int *)&spr->u0 = (clut << 16) | (vv << 8) | uu;
                *(int *)&spr->w = (h << 16) | w;
                addPrim(hud_ot, spr);
                spr++;
                break;
            case 2:
                v = 0x100 - (b->d << 8) / tgt_detect_range;
                clut = hud_radar_cluts[b->kind];
                if (v < 0)
                    v = 0;
                if (v > 0x80)
                    v = 0x80;
                spr->r0 = v;
                spr->g0 = v;
                spr->b0 = v;
                switch (b->zc) {
                case 0:
                    vv = 0x22;
                    w = 4;
                    h = 4;
                    X = (b->x - 2) & 0xFFFF;
                    Y = b->y - 2;
                    uu = b->ang * 4 + 0x80;
                    break;
                case 1:
                    vv = 0x18;
                    w = 6;
                    h = 6;
                    X = (b->x - 3) & 0xFFFF;
                    Y = b->y - 3;
                    uu = b->ang * 6;
                    break;
                case 2:
                    vv = 0x1E;
                    w = 8;
                    h = 8;
                    X = (b->x - 4) & 0xFFFF;
                    Y = b->y - 4;
                    uu = b->ang * 8;
                    break;
                }
                *(int *)&spr->x0 = (Y << 16) | X;
                *(int *)&spr->u0 = (clut << 16) | (vv << 8) | uu;
                *(int *)&spr->w = (h << 16) | w;
                addPrim(hud_ot, spr);
                spr++;
                break;
            case 4:
                *(u_long *)&tile->r0 = hud_radar_colors[b->kind] | 0x60000000;
                X = (b->x - 1) & 0xFFFF;
                Y = b->y - 1;
                *(int *)&tile->x0 = (Y << 16) | X;
                addPrim(hud_ot, tile);
                tile++;
                break;
            case 8:
                *(int *)&t8->x0 = *(int *)&b->x;
                addPrim(hud_ot, t8);
                t8++;
                break;
            case 16:
                clut = hud_radar_cluts[b->kind];
                X = (b->x - 1) & 0xFFFF;
                Y = b->y - 1;
                *(int *)&s16->x0 = (Y << 16) | X;
                s16->clut = clut;
                addPrim(hud_ot, s16);
                s16++;
                break;
            }
        }
    }
    addPrim(hud_ot, T);
    tile = &p->bg;
    addPrim(hud_ot, tile);
    addPrim(hud_ot, B);
    addPrim(hud_ot, A);
    T++;
    addPrim(hud_ot, T);
}

