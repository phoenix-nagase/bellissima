/* Mission setup: flt_init_mission and the object initialisers; also the HUD gauges' setup and drawing. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/ai.h"
#include "dat00/cam.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/hud.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */

#define IN_RANGE(x, lo, hi) ((x) >= (lo) && (x) <= (hi))
#define LINK2(first, last) setaddr(last, getaddr(hud_ot)), setaddr(hud_ot, first)

/* flt_init's .sbss, 0x800B79F8-0x800B7A00: the two HUD panel prim blocks, one
   per display buffer. */
static HudGaugePrims *hud_gauge_prims[2];

/* flt_init's uninitialised data: commons, which the linker places. */
char *flt_map_obj_places;
Placement *flt_placements;
char *flt_mission_block;
char *flt_points;
int evt_count;
int mnv_node_count;
int flt_map_obj_place_count;
int flt_map_obj_kind_count;
int ai_script_node_count;
int flt_point_count;
int ai_ac_spec_count;
int death_spec_count;
int ai_pilot_spec_count;
int ai_surface_spec_count;

/* Allocates the two 0x3C0-byte HUD panel prim blocks (hud_gauge_prims) and
   initialises the primitives of both: two F3 lines, an F4
   and an F2 line in the hud_color colour, the sprite groups of the
   readouts (each a pair of fixed sprites and a chain of digit sprites), four
   marker sprites placed from hud_gauge_marker_offsets, a G4 quad and three tpage words. */
const Point16 hud_gauge_marker_offsets[4] = { { 16, 0 }, { -23, 0 }, { 10, -5 }, { -17, -5 } };

void hud_init_gauges(void) {
    int i;
    u8 c0;
    u8 c1;
    int j;
    int c, c2, c3, c4;
    int x, y;
    int pad[2]; /* FAKE(pad): unused; the frame is 8 bytes larger than the locals need */
    HudGaugePrims *h;
    SPRT *s;

    hud_gauge_prims[0] = (HudGaugePrims *)sys_heap_alloc(0x780);
    hud_gauge_prims[1] = hud_gauge_prims[0] + 1;
    /* The aircraft's silhouette (the damage display, s[25]) is its ground
       shadow's texture: the low bytes of shadow_u and shadow_v. */
    c0 = *(u8 *)&((PS *)obj_table[0])->shadow_u;
    c1 = *(u8 *)&((PS *)obj_table[0])->shadow_v;
    for (i = 0; i < 2; i++) {
        h = hud_gauge_prims[i];
        /* The fuel and its bar (g) at the top left; the damage display,
           the missiles and the time at the bottom right; the cockpit's
           speed and altitude (t) in the middle. */
        HUD_ANCHOR(i * 3, &h->l0, &h->s[6], HUD_ANCHOR_TOP | HUD_ANCHOR_LEFT);
        HUD_ANCHOR(i * 3 + 1, &h->s[6], &h->g, HUD_ANCHOR_BOTTOM | HUD_ANCHOR_RIGHT);
        HUD_ANCHOR(i * 3 + 2, &h->g, &h->t[0], HUD_ANCHOR_TOP | HUD_ANCHOR_LEFT);
        SetLineF3(&h->l0);
        *(u_long *)&h->l0.r0 = 0x4A10FF10;
        SetLineF3(&h->l1);
        *(u_long *)&h->l1.r0 = 0x4A10FF10;
        CatPrim((int *)&h->l0, (void *)&h->l1);
        SetLineF4(&h->l2);
        c = hud_color;
        *(u_long *)&h->l2.x0 = 0x1A0019;
        *(u_long *)&h->l2.x1 = 0x1C0019;
        *(u_long *)&h->l2.x2 = 0x1C0052;
        *(u_long *)&h->l2.x3 = 0x1A0052;
        c |= 0x4E000000;
        *(u_long *)&h->l2.r0 = c;
        SetLineF2(&h->l3);
        c2 = hud_color;
        *(u_long *)&h->l3.x0 = 0x1A0035;
        *(u_long *)&h->l3.x1 = 0x1C0035;
        c2 |= 0x42000000;
        *(u_long *)&h->l3.r0 = c2;

        s = &h->s[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xE0019;
        *(u_long *)&s->u0 = 0x4FD0;
        *(u_long *)&s->w = 0x60020;
        s = &h->s[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xE0019;
        *(u_long *)&s->u0 = 0x49D0;
        *(u_long *)&s->w = 0x60020;
        s = &h->s[2];
        for (j = 0; j < 4; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            *(u_long *)&s->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (void *)s);
            }
        }

        s = &h->s[6];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xB100E8;
        *(u_long *)&s->u0 = 0x1862;
        *(u_long *)&s->w = 0x60020;
        s = &h->s[7];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xB100E8;
        *(u_long *)&s->u0 = 0x3DD0;
        *(u_long *)&s->w = 0x60020;
        s = &h->s[8];
        for (j = 0; j < 4; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            *(u_long *)&s->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (void *)s);
            }
        }

        s = &h->s[25];
        SetSprt(s);
        SetSemiTrans(s, 1);
        *(u_long *)&s->x0 = 0xB800F1;
        c3 = c1 << 8;
        c4 = c0 | 0x79040000;
        *(u_long *)&s->u0 = c3 | c4;
        *(u_long *)&s->w = 0x2E002E;
        s = &h->s[21];
        for (j = 0; j < 4; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            x = hud_gauge_marker_offsets[j].x;
            y = hud_gauge_marker_offsets[j].y;
            s->r0 = 0xFF;
            s->g0 = 0xFF;
            s->b0 = 0xFF;
            x += 0x108;
            y += 0xC0;
            *(u_long *)&s->x0 = (y << 16) | x;
            *(u_long *)&s->u0 = 0x79017D00;
            *(u_long *)&s->w = 0x140007;
        }

        s = &h->s[12];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0x1100FC;
        *(u_long *)&s->u0 = 0x9278;
        *(u_long *)&s->w = 0xC000C;
        s = &h->s[13];
        for (j = 0; j < 4; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            *(u_long *)&s->w = 0xC000C;
            CatPrim((int *)(s - 1), (void *)s);
        }

        s = &h->s[17];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xC900CD;
        *(u_long *)&s->u0 = 0xA4AE;
        *(u_long *)&s->w = 0x7001E;
        s = &h->s[18];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0xC900CD;
        *(u_long *)&s->u0 = 0x90AE;
        *(u_long *)&s->w = 0x7001E;
        s = &h->s[19];
        for (j = 0; j < 2; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            *(u_long *)&s->w = 0xC000C;
            CatPrim((int *)(s - 1), (void *)s);
        }

        setlen(&h->tp[0], 1);
        h->tp[0].code[0] = 0xE1000439;
        setlen(&h->tp[1], 1);
        h->tp[1].code[0] = 0xE1000419;
        setlen(&h->tp[2], 1);
        h->tp[2].code[0] = 0xE100041B;

        SetPolyG4(&h->g);
        *(u_long *)&h->g.r0 = 0x3A081008;
        *(u_long *)&h->g.r2 = 0x81008;
        *(u_long *)&h->g.x0 = 0x150019;
        *(u_long *)&h->g.x1 = 0x150052;
        *(u_long *)&h->g.x2 = 0x190019;
        *(u_long *)&h->g.x3 = 0x190052;

        s = &h->t[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0x6E00F8;
        *(u_long *)&s->u0 = 0xAA50;
        *(u_long *)&s->w = 0x60020;
        s = &h->t[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0x6E00F8;
        *(u_long *)&s->u0 = 0xA450;
        *(u_long *)&s->w = 0x60020;
        s = &h->t[2];
        for (j = 0; j < 5; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            *(u_long *)&s->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (void *)s);
            }
        }

        s = &h->t[7];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0x6E0028;
        *(u_long *)&s->u0 = 0xAA70;
        *(u_long *)&s->w = 0x60020;
        s = &h->t[8];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        *(u_long *)&s->x0 = 0x6E0028;
        *(u_long *)&s->u0 = 0xA470;
        *(u_long *)&s->w = 0x60020;
        s = &h->t[9];
        for (j = 0; j < 5; j++, s++) {
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            *(u_long *)&s->w = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (void *)s);
            }
        }
    }
}

/* Two-sided ramp: a rises to m at half, b falls from m above half. */
static inline int Fade(int v, int m, int half)
{
    int a, b;

    if (v > 0x1000)
        v = 0x1000;
    if (v < 0)
        v = 0;
    if (v < half)
        a = v * m / half;
    else
        a = m;
    if (v > half)
        b = m * (0x1000 - v) / (0x1000 - half);
    else
        b = m;
    return b | a << 8;
}

/* Links the HUD gauge primitives of the current display block into the
   ordering table: number readouts through hud_fill_readout, sprite cluts
   chosen by the hud_flags flags, and a gauge whose width and colour fade
   from hud_data->f24 and f3C. The first Japanese release rounds the damage
   percentage the other way. */
void hud_draw_gauges(void)
{
    int *e = (int *)obj_table[0];
    HudGaugePrims *base = hud_gauge_prims[disp_buf];
    SPRT *p;
    POLY_G4 *q;
    DR_TPAGE *d;
    int i;
    int v;
    short h;
    unsigned short clut;

    if (!(hud_flags & 0x80000)) {
        p = &base->s[17];
        if (hud_flags & 0x20000000)
            p = &base->s[18];
        p->clut = hud_clut;
        addPrim(hud_ot, p);
    }
    p = &base->s[0];
    if (hud_flags & 0x20000000)
        p = &base->s[1];
    p->clut = hud_clut;
    addPrim(hud_ot, p);
    p = &base->s[2];
    hud_fill_readout(p, hud_clut << 16 | 7, 0xE0041, hud_data->fuel * 100 / 4096);
    LINK2(p, &base->s[5]);

    if (cam_mode == 2) {
        p = &base->t[0];
        if (hud_flags & 0x20000000)
            p = &base->t[1];
        p->clut = hud_clut;
        addPrim(hud_ot, p);
        p = &base->t[2];
        hud_fill_readout(p, hud_clut << 16 | 1, 0x780100, hud_data->alt_readout / 1000);
        LINK2(p, &base->t[6]);
        p = &base->t[7];
        if (hud_flags & 0x20000000)
            p = &base->t[8];
        p->clut = hud_clut;
        addPrim(hud_ot, p);
        p = &base->t[9];
        hud_fill_readout(p, hud_clut << 16 | 1, 0x780030, hud_data->speed_readout / 1000);
        LINK2(p, &base->t[13]);
    }

    p = &base->s[6];
    if (hud_flags & 0x20000000)
        p = &base->s[7];
    p->clut = hud_clut;
    addPrim(hud_ot, p);
    p = &base->s[8];
#ifdef REGION_JPN
    hud_fill_readout(p, hud_clut << 16 | 7, 0xB1010C, 100 - hud_data->hp * 100 / 4096);
#else
    hud_fill_readout(p, hud_clut << 16 | 7, 0xB1010C, (0x64000 - hud_data->hp * 100) / 4096);
#endif
    LINK2(p, &base->s[11]);

    if (!(hud_flags & 0x80000)) {
        p = &base->s[19];
        hud_fill_readout(p, hud_clut << 16 | 8, 0xD400D1, e[0x138 / 4]);
        LINK2(p, &base->s[20]);
    }

    if (!(hud_flags & 0x40000)) {
        clut = hud_clut;
        p = &base->s[12];
        if (hud_flags & 0x20000) {
            /* PERFRAME(every): blinks half of every 30 steps of the mode's
               count: once a second (in the PAL releases too, where 30 steps
               are 1.2 s). */
            if (sys_frame_count % 30 < 15) {
                base->s[12].clut = clut;
                addPrim(hud_ot, p);
            }
            p = &base->s[13];
            hud_fill_readout(p, clut << 16 | 6, 0x1100E5, hud_data->clock_min);
            LINK2(p, &base->s[16]);
        } else {
            v = hud_data->time_left_sec;
            if (v < 11) {
                if (hud_flags & 0x20000000)
                    clut = 0x7907;
                else
                    clut = 0x78C0;
            } else if (v < 31 && (hud_flags & 0x200000)) {
                if (hud_flags & 0x20000000)
                    clut = 0x7908;
                else
                    clut = 0x7900;
            }
            p->clut = clut;
            p++;
            hud_fill_readout(p, clut << 16 | 6, 0x1100E5, abs(hud_data->time_left_sec));
            /* PERFRAME(every): the last 20 seconds blink 4 steps on, 4 off. */
            if (!((((u32)(hud_data->time_left_sec - 1) < 20 && !(sys_frame_count & 4)) || (hud_flags & 0x40000))
                  && (hud_flags & 0x200000))) {
                addPrim(hud_ot, p - 1);
                LINK2(p, p + 3);
            }
        }
    }

    *(u_long *)&base->l2.r0 = hud_color | 0x4E000000;
    addPrim(hud_ot, &base->l2);
    *(u_long *)&base->l3.r0 = hud_color | 0x42000000;
    addPrim(hud_ot, &base->l3);
    d = base->tp;
    setlen(d, 1);
    d->code[0] = hud_blend_mode << 5 | 0xE1000419;
    addPrim(hud_ot, d);
    d++;
    p = &base->s[21];
    for (i = 0; i < hud_data->msl_icon_n; i++) {
        addPrim(hud_ot, p);
        p++;
    }

    i = hud_data->fuel;
    if (i > 0x1000)
        i = 0x1000;
    if (i < 0)
        i = 0;
    h = i * 57 / 4096 + 0x19;
    base->g.x1 = h;
    base->g.x3 = h;

    q = &base->g;
    i = Fade(hud_data->fuel, 0xFF, 0x800);
    *(u_long *)&q->r1 = i;
    *(u_long *)&q->r3 = i;
    /* PERFRAME(every): low fuel and (below) low damage gauges show on odd
       steps only. */
    if (hud_data->fuel >= 0x334 || (sys_frame_count & 1))
        addPrim(hud_ot, q);
    addPrim(hud_ot, d);
    d++;

    p = &base->s[25];
    i = Fade(hud_data->hp, 0xFF, 0x800);
    *(u_long *)&p->r0 = i | 0x66000000;
    if (hud_data->hp >= 0x19A || (sys_frame_count & 1))
        addPrim(hud_ot, p);
    addPrim(hud_ot, d);
}

/* Turns the twelve section offsets of the loaded mission block into pointers
   (once, while its flag is set) and stores each section's count and data
   in globals: the placement records, the points, three type tables, the
   manoeuvre and AI nodes, the event table, the settings block flt_mission_info and
   the map object types and records. Returns the map object count. */
int flt_link_mission(Reloc *arg)
{
    Reloc *t = arg;
    int v;
    char *p;

    if (arg->flag) {
        arg->flag = 0;
        arg->p[0] = (char *)arg + (intptr_t)arg->p[0];
        arg->p[1] = (char *)arg + (intptr_t)arg->p[1];
        arg->p[2] = (char *)arg + (intptr_t)arg->p[2];
        arg->p[3] = (char *)arg + (intptr_t)arg->p[3];
        arg->p[4] = (char *)arg + (intptr_t)arg->p[4];
        arg->p[5] = (char *)arg + (intptr_t)arg->p[5];
        arg->p[6] = (char *)arg + (intptr_t)arg->p[6];
        arg->p[7] = (char *)arg + (intptr_t)arg->p[7];
        arg->p[8] = (char *)arg + (intptr_t)arg->p[8];
        arg->p[9] = (char *)arg + (intptr_t)arg->p[9];
        arg->p[10] = (char *)arg + (intptr_t)arg->p[10];
        arg->p[11] = (char *)arg + (intptr_t)arg->p[11];
    }

    p = t->p[0];
    v = *(int *)p;
    p += 4;
    flt_placements = (Placement *)p;
    p = t->p[1];
    flt_placement_count = v;

    v = *(int *)p;
    p += 4;
    flt_points = p;
    p = t->p[2];
    flt_point_count = v;

    v = *(int *)p;
    p += 4;
    death_specs = p;
    p = t->p[3];
    death_spec_count = v;

    v = *(int *)p;
    p += 4;
    ai_pilot_specs = (AiPilotSpec *)p;
    p = t->p[4];
    ai_pilot_spec_count = v;

    v = *(int *)p;
    p += 4;
    ai_surface_specs = (AiSurfaceSpec *)p;
    p = t->p[5];
    ai_surface_spec_count = v;

    v = *(int *)p;
    p += 4;
    ai_ac_specs = (AiAcSpec *)p;
    p = t->p[6];
    ai_ac_spec_count = v;

    v = *(int *)p;
    p += 4;
    mnv_nodes = (MnvNode *)p;
    p = t->p[7];
    mnv_node_count = v;

    v = *(int *)p;
    p += 4;
    ai_script_nodes = (char *)p;
    p = t->p[8];
    ai_script_node_count = v;

    v = *(int *)p;
    p += 4;
    evt_count = v;
    evt_table = (EvtEntry *)p;

    p = t->p[9];
    flt_mission_info = (MissionInfo *)p;

    p = t->p[10];
    v = *(int *)p;
    p += 4;
    flt_map_obj_kinds = (MapObjKind *)p;
    p = t->p[11];
    flt_map_obj_kind_count = v;

    v = *(int *)p;
    p += 4;
    flt_map_obj_places = p;
    flt_map_obj_place_count = v;

    return v;
}

/* Builds the flt_map_obj_place_count 0x48-byte records at map_objs from the 12-byte
   entries at flt_map_obj_places and their rows of the flt_map_obj_kinds table, through
   map_obj_init. An entry whose halfword at +10 is nonzero is tied to object
   obj_table[n]: its offset is taken relative to that object. */
void flt_init_map_objs(void)
{
    V16 tmp = { 0, 0, 0, 0 };
    int arg[4];
    int res[8]; /* obj_place_relative writes eight words */
    int pad[18]; /* FAKE(pad): frame size */
    unsigned int i;
    int ctrl;
    int t1;
    short v;
    unsigned char flags;
    MapObjPlace *in;
    MapObj *out;
    MapObjKind *t;
    Actor *s0;

    out = map_objs;
    in = (MapObjPlace *)flt_map_obj_places;

    for (i = 0; i < (unsigned int)flt_map_obj_place_count; i++, in++, out++) {
        t = flt_map_obj_kinds + in->kind;
        flags = in->flags;
        ctrl = 0x400;
        if (flags & 1) ctrl = 0x50000400;
        if (flags & 2) ctrl |= 0x30000000;
        if (flags & 4) ctrl |= 0x01000000;
        t1 = t->model;
        if (t1 == 0) {
            t1 = 0x100;
            ctrl &= ~0x400;
        }

        v = in->parent;
        if (v == 0) {
            if (flags & 8) ctrl |= 0x04000000;
            out->ofs = tmp;
            map_obj_init((char *)out, ctrl,
                in->f2, in->f3,
                in->x, in->z, in->y,
                t1, t->size_x, t->size_z, t->height);
            {
                int a = t->rot_x, b = t->rot_y;
                out->rot_x = a;
                out->rot_y = b;
            }
            out->rot_z = 0;
        } else {
            map_obj_init((char *)out, ctrl | (v & 0xFF),
                0, 0, 0, 0, 0, t1, t->size_x, t->size_z, t->height);
            out->rot_x = 0;
            out->rot_y = 0;
            out->rot_z = 0;
            s0 = obj_table[in->parent];
            s0->map_obj = i;
            s0->map_obj_kind = in->kind;
            s0->map_ofs_x = in->x << 11;
            s0->map_ofs_y = in->y << 11;
            s0->map_ofs_z = in->z << 11;
            arg[0] = t->rot_x;
            arg[1] = t->rot_y;
            arg[2] = 0;
            obj_place_relative(&s0->m.pos.vx, &s0->map_ofs_x, arg, res);
            out->ofs.w[0] = res[0] - s0->m.pos.vx;
            out->ofs.w[1] = res[1] - s0->m.pos.vy;
            out->ofs.w[2] = res[2] - s0->m.pos.vz;
        }
    }
}

/* Copies entry idx of flt_points (position << 11 into s1, angles into s2),
   first filling its wC from map_ground_height for kind 0. Kinds above 2 copy
   nothing. */
void flt_get_point(int idx, int *s1, int *s2)
{
    FltPoint *p = &((FltPoint *)flt_points)[idx];
    int buf[4];

    switch (p->b0) {
    case 0:
        if (p->wC == 0) {
            buf[0] = p->w8 << 11;
            buf[2] = p->w10 << 11;
            p->wC = (map_ground_height(buf) >> 11) + 0x1E;
        }
        break;
    case 1: {
        int *t = (int *)obj_table[p->b1];
        int v;
        s1[0] += t[9];
        s1[1] += t[10];
        s1[2] += t[11];
        v = s2[1] + t[14];
        s2[1] = v;
        if (v < -0x800) {
            s2[1] = v + 0x1000;
        } else if (v >= 0x800) {
            s2[1] = v - 0x1000;
        }
        break;
    }
    case 2:
        break;
    default:
        return;
    }

    s1[0] = p->w8 << 11;
    s1[1] = p->wC << 11;
    s1[2] = p->w10 << 11;
    s2[0] = p->h2;
    s2[1] = p->h4;
    s2[2] = p->h6;
}

/* Resets tgt_records record i: no target, no pursuer, grade 4. The heading
   difference and the bearings are left as they were: ai_update_speed's
   mode 5 reads hdg_diff in the step an actor first takes a target, before
   tgt_update has written it (mission 10's close enemy at step 101), and the
   AI's first steps with a target read to_tgt's yaw and distance before
   they are written too (a port's flight matched the console's in mission 4
   only with those three words carried from it), so there the console's
   game reads what the memory held before: after the menus, words of their
   last drawing (on a host that starts from zeroed memory, 0). */
void tgt_clear_record(int i) { TgtRecord *p = tgt_records + i; p->target = -1; p->pursuer = -1; p->flags = 0; p->lock_time = 0; p->pursuers = 0; p->grade = 4; }

/* Resets the state fields of actor arg0 to their defaults, with its
   distance (+0xC) taken from plr_actor. */
void obj_reset(int *arg0)
{
    Actor *p = (Actor *)arg0;
    V16 a = { 0, 0, 0, 0 };
    V16 b = { 0, 0xFEF66000, 0, 0 };
    PS *r;
    int *q;
    int i;

    r = plr_actor;
    q = &p->m.pos.vx;
    p->missiles_out = 0;
    p->plr_dist = vec_distance(&r->m.pos.vx, q);
    p->ground_y = 0;
    p->target = -1;

    *(V16 *)&p->m.rot_rate.pitch = a;
    *(V16 *)&p->m.path_rate.pitch = a;

    p->m.speed = 0;
    p->c8A = 1;
    p->base_speed = 0;
    p->bank_yaw_rate = 0;
    p->mode = 0;

    for (i = 5; i >= 0; i--)
        (&p->a[0])[i] = 0;
    for (i = 3; i >= 0; i--)
        (&p->st[0])[i] = 0;

    p->state_timer = 0;
    p->flags2 = 0;
    p->tailed_time = 0;
    p->gun_timer = 0;
    p->reload = 0;

    *(V16 *)&p->home_pos[0] = b;

    p->speed_scale_fx = 0x1000;
    p->accel = 0x800;
    p->step_timer = 0;
    p->step_flags = 0;
    p->fF4 = 0;
    p->mnv_node = 0;
    p->script = 0;

    *(V16 *)&p->turned_pitch = a;
    *(V16 *)&p->f124 = a;
    *(V16 *)&p->goal.pitch = a;
    *(V16 *)&p->goal_dx = a;

    p->set_speed = 0x18000;
    p->hold_count = 0;
    p->map_obj = -1;
    p->map_obj_kind = 0;

    *(V16 *)&p->map_ofs_x = a;
}

/* The aircraft part of obj_init_placed (flag bit 0): the class byte (+0x8B)
   from the type record ai_ac_specs[q[0x10]], its speed and the point q[0xA]
   through flt_get_point. */
void obj_init_aircraft(Actor *p, Placement *q) {
    AiAcSpec *e;
    AiPilotSpec *f;

    p->weapon = q->weapon;
    p->spec = q->spec;
    e = ai_ac_specs + q->spec;
    f = ai_pilot_specs + q->weapon;
    if (e->kind == 2 || e->kind == 4) {
        p->flags |= 0x20;
    }
    switch (e->kind) {
    case 0:
        p->ai_kind = 0;
        break;
    case 1:
    case 2:
        p->ai_kind = 1;
        break;
    case 3:
    case 4:
        p->ai_kind = 2;
        break;
    case 5:
        p->ai_kind = 3;
        break;
    case 6:
        p->ai_kind = 4;
        break;
    case 7:
        p->ai_kind = 5;
        break;
    case 8:
        p->ai_kind = 6;
        break;
    case 9:
        p->ai_kind = 7;
        break;
    }
    if ((unsigned char)p->ai_kind == 5 || (unsigned char)p->ai_kind == 8) {
        p->c8A = 9;
        p->m.speed = 0;
        p->base_speed = 0;
        p->accel = 0x200;
        p->set_speed = 0;
    } else {
        p->m.speed = e->spd_cruise;
        p->base_speed = e->spd_cruise;
    }
    p->reload = f->reload_idle;
    flt_get_point(q->fA, &p->home_pos[0], &p->m.rot.pitch);
}

/* The surface part of obj_init_placed (flag bit 1): the type q->weapon (0xFF
   none) and its word from ai_surface_specs, speeds and the velocity cleared. */
void obj_init_surface(Actor *p, Placement *q) {
    unsigned char b = q->weapon;
    if (b != 0xFF) {
        p->weapon = b;
    } else {
        p->weapon = -1;
    }
    p->spec = 0;
    b = q->weapon;
    if (b != 0xFF) {
        {
        AiSurfaceSpec *e = ai_surface_specs + b;
        p->reload = e->burst;
    }
    } else {
        p->gun_timer = 0;
        p->reload = 0;
    }
    p->m.speed = 0;
    p->base_speed = 0;
    p->home_pos[0] = 0;
    p->home_pos[1] = 0;
    p->home_pos[2] = 0;
}

/* Fills in an actor from its 20-byte placement record q: the flag word from
   the kind (q[8]) and behaviour (q[0xF]) bytes, the kind-specific fields
   (obj_init_aircraft or obj_init_surface), position and heading from point q[9],
   then the remaining bytes and words of the record. i is the actor's index. */
void obj_init_placed(Actor *p, Placement *q, int i)
{
    int t;
    unsigned char b;

    p->flags = 0x7D0;
    if (IN_RANGE(q->kind, 0, 1) || ((Placement *)q)->kind == 4 || ((Placement *)q)->kind == 7) {
        p->flags |= 1;
    }
    if (((Placement *)q)->kind == 2 || ((Placement *)q)->kind == 5 || ((Placement *)q)->kind == 8 || ((Placement *)q)->kind == 3 || ((Placement *)q)->kind == 6 || ((Placement *)q)->kind == 9) {
        p->flags |= 2;
    }
    if (IN_RANGE(q->kind, 0, 1) || IN_RANGE(q->kind, 2, 3)) {
        p->flags &= ~0x10;
        t = 0x10000;
    } else if (IN_RANGE(q->kind, 7, 8) || IN_RANGE(q->kind, 9, 10) || IN_RANGE(q->kind, 11, 12)) {
        t = 0x20000;
    } else {
        t = 0x40000;
    }
    p->flags |= t;
    if (((Placement *)q)->fF == 4 || ((Placement *)q)->fF == 9 || ((Placement *)q)->fF == 0xE || ((Placement *)q)->fF == 0x13) {
        p->flags |= 0x800;
    }
    if (IN_RANGE(q->fF, 5, 6) || IN_RANGE(q->fF, 7, 8) || ((Placement *)q)->fF == 9) {
        p->flags &= ~0xC0;
    }
    if (IN_RANGE(q->fF, 10, 11) || IN_RANGE(q->fF, 12, 13) || ((Placement *)q)->fF == 14) {
        p->flags &= ~0x10;
    }
    if (IN_RANGE(q->fF, 15, 16) || IN_RANGE(q->fF, 17, 18) || ((Placement *)q)->fF == 19) {
        p->flags |= 4;
    }
    if (p->flags & 1) {
        obj_init_aircraft(p, q);
    }
    if (p->flags & 2) {
        p->flags |= 0x1000000;
        obj_init_surface(p, q);
    }
    p->s9C = ((Placement *)q)->fD;
    p->parent = ((Placement *)q)->parent;
    if ((p->flags & 2) && ((Placement *)q)->parent != 0) {
        V16 v = { 0, 0, 0, 0 }; /* FAKE(pad): unused local; purpose unknown */
        flt_get_point(((Placement *)q)->point, &p->m.pos.vx, &p->m.rot.pitch);
        p->m.path = p->m.rot;
        p->m.vel = p->m.pos;
        obj_place_relative(&obj_table[p->parent]->m.pos.vx, &p->m.vel.vx, &p->m.path.pitch, &p->m.pos.vx);
    } else {
        flt_get_point(((Placement *)q)->point, &p->m.pos.vx, &p->m.rot.pitch);
        p->m.path = p->m.rot;
        obj_velocity_from_angles(&p->m.pos.vx);
    }
    p->model = ((Placement *)q)->model;
    if (((Placement *)q)->fB != 0xFF) {
        p->lod_slot = ((Placement *)q)->fB;
    } else {
        p->lod_slot = 0;
        p->flags &= ~0x400;
    }
    {
        unsigned char c = ((Placement *)q)->fF;
        if (c < 20) {
            p->s90 = c % 5;
        } else {
            p->s90 = c - 15;
        }
    }
    p->s8E = ((Placement *)q)->s8E;
    p->hp = ((Placement *)q)->hp;
    b = ((Placement *)q)->evt;
    if (b != 0xFF) {
        p->evt = b;
    } else {
        p->evt = -1;
    }
    b = ((Placement *)q)->f12;
    if (b != 0xFF) {
        p->s98 = b;
    } else {
        p->s98 = -1;
    }
    switch (((Placement *)q)->f13) {
    case 0:
        p->c88 = 0;
        p->flags &= ~0x300;
        break;
    case 1:
        p->c88 = 0;
        p->flags &= ~0x200;
        break;
    case 2:
        p->c88 = 1;
        p->flags &= ~0x200;
        break;
    case 3:
        p->c88 = 2;
        p->flags &= ~0x200;
        break;
    case 5:
        p->c88 = 3;
        p->flags &= ~0x200;
        break;
    default:
        p->c88 = 2;
        break;
    }
    switch (((Placement *)q)->f2) {
    case 0:
        break;
    case 1:
        p->flags |= 0x4000;
        break;
    case 2:
        p->flags |= 0x8000;
        break;
    case 3:
        p->flags |= 0xC000;
        break;
    case 4:
        p->flags |= 0x8000000;
        break;
    case 5:
        p->flags |= 0x8004000;
        break;
    case 6:
        p->flags |= 0x8008000;
        break;
    case 7:
        p->flags |= 0x800C000;
        break;
    }
    p->tgt = i;
    tgt_clear_record(i);
}

/* Re-creates actor p from its own placement record at position src with
   heading arg, and sets its byte at 0x863 of game_state to 0x80 again. */
void obj_respawn(Actor *p, char *src, int arg) {
    int i = p->tgt;
    Placement *e = flt_placements + i;
    obj_reset((int *)p);
    obj_init_placed(p, e, i);
    p->m.pos = *(VECTOR *)src;
    p->m.rot.pitch = 0;
    p->m.rot.yaw = arg;
    p->m.rot.roll = 0;
    p->m.path = p->m.rot;
    obj_velocity_from_angles(&p->m.pos.vx);
    game_state->killers[i - 1] = 0x80;
    p->flags |= 0x200000;
}

/* Start-of-mission setup: fills two tables in game_state with 0xFF, clamps
   its word 0x20 to 0..2 into flt_level and sets tgt_detect_range from it,
   initialises the entries of obj_table, flags the ones the selection in
   game_state names, sets the per-mission words hud_msg4_frames..evt_radio_cue_last by
   flt_mission, then passes a nine-word block (two words from tables indexed
   by flt_mission) to cdq_set_stream_list and calls cdq_stream_ctl. France
   and Germany number the radio messages differently (see hud_msg_post).
   Both callers pass 0, which it does not read. */
void flt_init_mission(int arg)
{
    int i;
    int s6;
    Placement *s3;
    PS *s4;
    int *p;
    int v;

    s6 = flt_mission;
    game_state->ok = 1;
    for (i = 0; i < 0x40; i++) {
        game_state->killers[i] = 0xFF;
    }
    for (i = 0; (unsigned)i < 0x800; i++) {
        game_state->log[i] = 0xFF;
    }
    hud_target_screen_dist = 0x400;
    tgt_flyby_obj = 0;
    /* The debriefing's words end_hp and end_time, the events and the log
       (above) start each flight cleared; the end phase's first step sets
       end_hp and end_time (hud_msg.c; evt_end_mission for mission 0x20). */
    game_state->end_hp = 0;
    game_state->end_time = 0;
    game_state->events = 0;
    flt_level = game_state->level;
    if (flt_level < 0) {
        flt_level = 0;
    }
    if (flt_level > 2) {
        flt_level = 2;
    }
    flt_end_phase = 0;
    switch (flt_level) {
    case 0:
        tgt_detect_range = 0xDEA8;
        break;
    case 1:
        tgt_detect_range = 0x7530;
        break;
    case 2:
        tgt_detect_range = 0x4E20;
        break;
    }
    flt_mission_block = (char *)sys_parts[4];
    flt_link_mission((Reloc *)sys_parts[4]);
    s3 = flt_placements;
    tgt_records = (TgtRecord *)sys_heap_alloc((flt_placement_count + 2) * sizeof(TgtRecord));
    s4 = plr_actor;
    mat_identity(s4->imat.f, (short *)&s4->mat);
    s4->flags = 0x10741;
    s4->plr_dist = 0;
    s4->missiles_out = 0;
    s4->target = -1;
    flt_get_point(s3->point, &s4->m.pos.vx, &s4->m.rot.pitch);
    tgt_clear_record(0);
    game_state->killers[0] = 0x80;
    for (i = 2, s3++; i < flt_placement_count + 1; i++, s3++) {
        int *p = (int *)obj_table[i];
        obj_reset(p);
        obj_init_placed((Actor *)p, s3, i);
        game_state->killers[i - 1] = 0x80;
    }
    {
        int *q = (int *)obj_table[1];
        q[0] = 0;
        q[5] = 0;
        q[3] = 0;
        q[7] = 0;
        q[8] = -1;
    }
    tgt_clear_record(1);
    flt_init_map_objs();
    tgt_attacker_max = flt_mission_info->attacker_max;
    tgt_attacker_cap_10000 = flt_mission_info->attacker_cap[0];
    tgt_attacker_cap_20000 = flt_mission_info->attacker_cap[1];
    tgt_attacker_cap_40000 = flt_mission_info->attacker_cap[2];
    tgt_attacker_cap_default = 1;
    {
    int *t = &s4->model;
    v = *t;
    }
    if (v == 9 || v == 14 || v == 15 || v == 23) {
        s4->flags |= 0x20;
    }
    flt_wingman_obj = -1;
    if (flt_mission_info->wingman_count != 0) {
        for (i = 0; i < flt_mission_info->wingman_count; i++) {
            int *p = (int *)obj_table[flt_mission_info->wingman_first + i];
            if (i != game_state->wingman_order) {
                ((Actor *)p)->flags &= ~0x100;
            } else {
                GameState *q;
                int t = obj_wingman_model_lod;
                ((Actor *)p)->c88 = 2;
                ((Actor *)p)->flags |= 0x300;
                ((Actor *)p)->lod_slot = t;
                q = game_state;
                if (q->wingman_ac >= 0) {
                    p[2] = q->wingman_ac;
                    v = q->wingman_ac;
                    if (v == 9 || v == 14 || v == 15 || v == 23) {
                        p[0] |= 0x20;
                    } else {
                        p[0] &= ~0x20;
                    }
                }
                flt_wingman_obj = flt_mission_info->wingman_first + i;
            }
        }
    }
    flt_ace_obj = -1;
    if (flt_mission_info->ace_count != 0) {
        for (i = 0; i < flt_mission_info->ace_count; i++) {
            int *p = (int *)obj_table[flt_mission_info->ace_first + i];
            if (i != game_state->aces_down) {
                ((Actor *)p)->flags &= ~0x100;
            } else {
                ((Actor *)p)->c88 = 2;
                ((Actor *)p)->flags |= 0x300;
                flt_ace_obj = flt_mission_info->ace_first + i;
            }
        }
    }
    for (i = 16; i >= 0; i--) {
        hud_msg4_frames[i] = 0;
    }
    switch (s6) {
    case 9:
        evt_radio_msg_id[0] = USA_JPN(USA_FRG(0x48, 0x44), 0x44);
        evt_radio_msg_count[0] = 3;
        evt_msg_phase10[0] = USA_JPN(USA_FRG(0x4B, 0x46), 0x46);
        evt_msg_accomplished[0] = USA_JPN(USA_FRG(0x4D, 0x48), 0x48);
        evt_radio_cue[0] = 0xC;
        evt_radio_cue_last[0] = 0xD;
        break;
    case 12:
        evt_radio_msg_id[0] = USA_JPN(USA_FRA_GER(0x3D, 0x3C, 0x3B), 0x3C);
        evt_radio_msg_count[0] = 4;
        break;
    case 13:
        evt_radio_msg_id[0] = USA_JPN(USA_FRA_GER(0x3E, 0x3D, 0x3C), 0x3D);
        evt_radio_msg_count[0] = 1;
        {
        int k = rand() / 1024 % 32 & 7;
        ((short *)obj_table[2 + k])[0x4B] = k;
        }
        break;
    case 17:
        evt_radio_msg_id[0] = USA_JPN(USA_FRG(0x40, 0x3E), 0x3F);
        evt_radio_msg_count[0] = 4;
        break;
    case 22:
        evt_radio_msg_id[0] = USA_JPN(USA_FRG(0x51, 0x4B), 0x4B);
        evt_radio_msg_count[0] = 2;
        evt_msg_phase10[0] = USA_JPN(USA_FRG(0x54, 0x4E), 0x4E);
        evt_msg_accomplished[0] = USA_JPN(USA_FRG(0x57, 0x51), 0x51);
        evt_radio_cue[0] = 0xC;
        evt_radio_cue_last[0] = 0xD;
        break;
    case 25:
        obj_table[2]->flags |= 4;
        break;
    case 27:
        evt_radio_msg_id[0] = USA_JPN(USA_FRG(0x5F, 0x59), 0x59);
        evt_radio_msg_count[0] = 4;
        evt_msg_phase10[0] = USA_JPN(USA_FRG(0x62, 0x5C), 0x5C);
        evt_msg_accomplished[0] = USA_JPN(USA_FRG(0x65, 0x5F), 0x5F);
        evt_radio_cue[0] = 0xC;
        evt_radio_cue_last[0] = 0xD;
        break;
    case 31:
        evt_msg_accomplished[0] = USA_JPN(USA_FRA_GER(0x6F, 0x66, 0x69), 0x68);
        break;
    case 32:
        {
        int *q = (int *)obj_table[2];
        evt_radio_msg_id[0] = USA_JPN(USA_FRG(0x68, 0x62), 0x62);
        evt_radio_msg_count[0] = 1;
        evt_radio_cue_last[0] = 0xE;
        q[13] = 0x3FF;
        ((Actor *)q)->c8A = 9;
        q[22] = 0;
        q[23] = 0;
        q[24] = 0;
        q[21] = 0;
        q[67] = 0;
        q[86] = 0;
        q[0] |= 0x100000;
        }
        break;
    case 33:
        evt_radio_msg_count[0] = 1;
        evt_radio_cue_last[0] = 0xF;
        evt_msg_accomplished[0] = USA_JPN_JPN1(USA_FRA_GER(0x78, 0x6F, 0x74), 0x68, 0x70);
        for (i = 3; i < 8; i++) {
            obj_table[i]->flags |= 0x200000;
        }
        break;
    }
    {
    short a[34] = {
        15, 18, 5, 15, 0, 1, 4, 12, 9, 15, 11, 18, 6, 8, 15, 10, 14,
        1, 15, 5, 15, 4, 9, 0, 12, 2, 15, 11, 0, 5, 14, 7, 12, 13,
    };
    short b[34] = {
        15, 18, 5, 11, 1, 15, 8, 12, 0, 15, 11, 18, 6, 8, 15, 10, 5,
        15, 15, 5, 15, 4, 1, 0, 3, 20, 11, 4, 0, 5, 9, 7, 20, 3,
    };
    int c[9] = { 15, 15, 30, 31, 22, 30, 31, 25, 26 };
    if ((unsigned)(s6 - 1) < 33) {
        c[0] = a[s6];
        c[1] = b[s6];
    }
    if (cdq_set_stream_list(c, 9) == 0) {
        printf("Can't make trk");
    }
    }
    if (flt_mission != 0x21) {
        cdq_stream_ctl(0, 0xBB8, 0x40);
    } else {
        cdq_stream_ctl(0, 0x800, 0x40);
    }
    if (sys_mode == 4) {
        cdq_stream_ctl(1, 1, 0);
    } else if (game_state->flags & 0x1000) {
        cdq_stream_ctl(1, 0, 4);
    }
}
