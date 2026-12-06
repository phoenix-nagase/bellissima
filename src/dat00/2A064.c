#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define IN_RANGE(x, lo, hi) ((x) >= (lo) && (x) <= (hi))

/* 2A064's .data, 0x800AB200-0x800AB3F4. */
u16 hud_icon_tex_tbl[168] = {
    0x5F86, 0x000C, 0x418C, 0x000A, 0x6B90, 0x0014, 0x47C0, 0x000C,
    0x59B0, 0x000E, 0x5392, 0x0010, 0x47B2, 0x000E, 0x7D9C, 0x0018,
    0x53BE, 0x000E, 0x8964, 0x0016, 0x6BB8, 0x0014, 0x83AE, 0x001E,
    0x8394, 0x001A, 0x5FA4, 0x0014, 0x897A, 0x001A, 0x59A2, 0x000E,
    0x7D84, 0x0018, 0x65A4, 0x0014, 0x4DB8, 0x0014, 0x7DB4, 0x0018,
    0x7784, 0x0018, 0x65B8, 0x0014, 0x6B7E, 0x0012, 0x4196, 0x001A,
    0x71A4, 0x0014, 0x7186, 0x000A, 0x5FB8, 0x0014, 0x89AE, 0x001E,
    0x9EB8, 0x0014, 0x6592, 0x0012, 0x53B0, 0x000E, 0x5992, 0x0010,
    0x4D9A, 0x0010, 0x41B0, 0x001C, 0x8994, 0x001A, 0x5F92, 0x0012,
    0x98B8, 0x0014, 0x779C, 0x0018, 0x717E, 8, 0x479A, 0x000A,
    0x47A4, 0x000E, 0x6BA4, 0x0014, 0x7772, 0x0012, 0x4DAA, 0x000E,
    0x71B8, 0x0014, 0x6588, 0x000A, 0x53A2, 0x000E, 0x7D72, 0x0012,
    0x8364, 0x0016, 0x837A, 0x001A, 0x77B4, 0x0018, 0x7190, 0x0014,
    0x4112, 0x0022, 0x4134, 0x0022, 0x4156, 0x001E, 0x4734, 0x0022,
    0x4756, 0x001E, 0x4786, 0x0014, 0x4D36, 0x0022, 0x5312, 0x0024,
    0x5358, 0x001A, 0x5372, 0x0012, 0x5384, 0x000E, 0x5938, 0x001C,
    0x5954, 0x0018, 0x596C, 0x0012, 0x5F60, 0x0014, 0x6512, 0x0014,
    0x6526, 0x0014, 0x653A, 0x0028, 0x6576, 0x0012, 0x6B12, 0x0020,
    0x7112, 0x002C, 0x7162, 0x000A, 0x7762, 0x000E, 0x773E, 0x0024,
    0x716C, 0x0012, 0x7D12, 0x002C, 0x7D3E, 0x0024, 0x8312, 0x002C,
    0x833E, 0x0026, 0x8912, 0x002C, 0x893E, 0x0024, 0x37C6, 0x002A,
};
u16 hud_label_tex_tbl[42] = {
    0, 0, 0x4774, 0x0012, 0x7D62, 0x0010, 0x6B68, 0x0016,
    0x6B5A, 0x000E, 0x4174, 0x0018, 0x4712, 0x0022, 0x4D12, 0x0024,
    0x4D58, 0x0014, 0x4D6E, 0x0012, 0x4D80, 0x0014, 0x5336, 0x0022,
    0x5912, 0x0026, 0x597E, 0x0010, 0x5F12, 0x0026, 0x5F38, 0x0028,
    0x5F74, 0x0010, 0x6562, 0x0014, 0x6B32, 0x0028, 0x713E, 0x0024,
    0x7712, 0x002C,
};
int D_800AB3A4[8] = { 0x1000, 0, 0x1000, 0, 0x1000 };
short hud_arrow_shape[18] = {
    -8, -9, 0, -15, 8, -9, -8, -2,
    0, -8, 8, -2, -8, 5, 0, -1,
    8, 5,
};
short hud_ring_ptr_shape[6] = { -5, -8, 0, 0, 5, -8 };

/* 2A064's uninitialised data: commons, which the linker places. */
short hud_seeker_x;
int hud_target_lost_timer;
int hud_target;
int hud_lock_target;
HudMarkerPrims *hud_marker_prims[2];
HudMarkerPrims *hud_marker_prims_1;
int hud_lock_timer;
int hud_seek_tone;
int hud_seek_tone_prev;
int hud_seek_tone_timer;
HudGaugePrims *hud_gauge_prims[2];
char *flt_map_obj_places;
Placement *flt_placements;
int flt_mission_block;
char *flt_points;

/* 2A064's .sdata, 0x800B70F8-0x800B7100. */
HudTargetNode *hud_target_nodes = (HudTargetNode *)0x1F800200;
HudMarker *hud_markers = (HudMarker *)0x1F80032C;

/* Allocates the two 0x5F0-byte display blocks (hud_marker_prims, hud_marker_prims_1) and
   initialises their primitives: 52 sprites in six groups, three triangles
   and seventeen lines, the lines linked in two chains of fading colour. */
void hud_init_markers(void)
{
    int i;
    int j;
    HudMarkerPrims *sp;
    SPRT *s;
    LINE_F3 *line;
    POLY_F3 *f;

    hud_seeker_x = 0;
    hud_seeker_y = 0;
    hud_target_lost_timer = 0;
    hud_lock_target = -1;
    hud_target = -1;
    hud_seek_tone = 0;
    hud_seek_tone_prev = 0;
    hud_seek_tone_timer = 0;

    hud_marker_prims[0] = (HudMarkerPrims *)sys_heap_alloc(0xBE0);
    hud_marker_prims_1 = hud_marker_prims[0] + 1;

    for (i = 0; i < 2; i++) {
        sp = hud_marker_prims[i];

        s = &sp->seeker[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCA;
        s->v0 = 0;
        s->w = 0xF;
        s->h = 0xF;

        s = &sp->seeker[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xA6;
        s->v0 = 0x32;
        s->w = 0xF;
        s->h = 0xF;

        for (j = 0; j < 14; j++) {
            s = &sp->marker[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0xF;
            s->h = 0xF;

            s = &sp->icon[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;

            s = &sp->label[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;
        }

        for (j = 0; j < 4; j++) {
            s = &sp->range[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->tag.r0 = 0x40;
            s->tag.g0 = 0x40;
            s->tag.b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 4;
            s->h = 6;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        for (j = 0, f = sp->arrow; j < 3; j++, f++) {
            SetPolyF3(f);
        }

        line = &sp->ring_ptr;
        SetLineF3(line);
        SetSemiTrans(line, 1);

        s = &sp->msg[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x22;
        s->w = 0x23;
        s->h = 6;

        s = &sp->msg[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x29;
        s->w = 0x1A;
        s->h = 6;

        s = &sp->msg[2];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x30;
        s->w = 0x23;
        s->h = 6;

        s = &sp->msg[3];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->tag.r0 = 0x40;
        s->tag.g0 = 0x40;
        s->tag.b0 = 0x40;
        s->u0 = 0x84;
        s->v0 = 0x98;
        s->w = 0x2F;
        s->h = 6;

        line = sp->lock[0];
        for (j = 0; j < 8; j++, line++) {
            int c1 = 5 >> (j / 2);
            int c2 = 0xC0 >> (j / 2);
            SetLineF3(line);
            SetSemiTrans(line, 1);
            line->tag.r0 = c1;
            line->tag.g0 = c2;
            line->tag.b0 = c1;
            CatPrim((int *)(line - 1), (int)line);
        }

        line = sp->lock[1];
        for (j = 0; j < 8; j++, line++) {
            int c2 = 0xC0 >> (j / 2);
            SetLineF3(line);
            SetSemiTrans(line, 1);
            line->tag.r0 = c2;
            line->tag.g0 = 0;
            line->tag.b0 = 0;
            CatPrim((int *)(line - 1), (int)line);
        }
    }

    hud_lock_timer = 0x14;
}

/* Link two packets that are already chained p0 -> p1 at the head of an
   ordering-table entry (the SDK's addPrims). */
#define addPrims(ot, p0, p1) setaddr(p1, getaddr(ot)), setaddr(ot, p0)

/* Steps the counter hud_lock_timer down (unless D_800B84D4 holds it) and, while
   the display flag is set, links up to four pairs of LINE_F3 corner marks
   around (x, y): on a circle of growing radius for kind 0, on a diagonal
   otherwise. Returns 1 when the counter has run out or is within its last
   four steps. */
int hud_draw_lock_marks(short x, short y, int kind)
{
    int n;
    int lim;
    int cnt;
    int i;
    int rad;
    int dx;
    int dy;
    int tmp;
    int ndx;
    int ndy;
    short t[16];
    LINE_F3 *q;

    n = hud_lock_timer - 1;
    if (n < 0)
        return 1;

    if (D_800B84D4 == 0)
        hud_lock_timer = n;

    /* FAKE(expr): lock[1] or lock[0] as byte offsets; indexing lock, or a
       conditional between the two fields, compiles longer */
    q = (LINE_F3 *)((unsigned char *)hud_marker_prims[disp_buf] +
        ((hud_flags & 0x10000000) ? 0x530 : 0x470));

    n = hud_lock_timer;
    lim = n - 4;
    if (lim < 0)
        lim = 0;

    if ((hud_data->flags & 2) == 0)
        return lim == 0;

    if (n < 4)
        cnt = n + 1;
    else if (n > 0x10)
        cnt = 0x15 - n;
    else
        cnt = 4;

    for (i = 0; i < cnt; i++) {
        if (kind == 0) {
            tmp = lim + i;
            rad = tmp * 4;
            rad += 10;
            tmp = -tmp;
            tmp <<= 6;
            tmp += 0x200;
            dx = (rcos(tmp) * rad) >> 12;
            dy = (rsin(tmp) * rad) >> 12;
        } else {
            tmp = lim + i * 3;
            rad = tmp * 3;
            rad += 12;
            dx = rad >> 1;
            dy = dx;
        }

        ndx = -dx;
        ndy = -dy;
        t[0] = x + dx;
        t[1] = y + dy;
        t[12] = x + ndx;
        t[13] = y + ndy;
        t[4] = x + dy;
        t[5] = y + ndx;
        t[8] = x + ndy;
        t[9] = y + dx;

        *(int *)&q->x0 = *(int *)&t[12];
        *(int *)&q->x1 = *(int *)&t[8];
        *(int *)&q->x2 = *(int *)&t[0];
        q++;
        *(int *)&q->x0 = *(int *)&t[0];
        *(int *)&q->x1 = *(int *)&t[4];
        *(int *)&q->x2 = *(int *)&t[12];

        addPrims(hud_ot, q - 1, q);
        q++;
    }

    return lim == 0;
}

/* Draws three flat triangles from the nine points of hud_arrow_shape, rotated by
   a1[2] about a point above the D_800B8720/D_800B8728 centre, unless the
   scaled position in a1 is within a box around the centre. Triangle k is
   left out while bit k of 1 << ((D_800B84E0 >> 2) & 3) is set (the phase
   counted backwards when a1[4] > 0). */
void hud_draw_target_arrow(int *a1)
{
    short v[4];
    short out[18];
    int p0, p1;
    HudMarkerPrims *obj;
    int cos;
    int sin;
    int x;
    int t3, t2;
    short *src;
    short *dst;
    P_TAG *p;

    p0 = a1[1] * 618 / 1000;
    v[0] = p0;
    p1 = -a1[0] * 618 / 1000;
    v[1] = p1;
    if (abs(v[0]) < 0x8D && abs(v[1]) < 0x5B)
        return;

    obj = hud_marker_prims[disp_buf];
    cos = rcos(a1[2]);
    sin = rsin(a1[2]);
    x = -(hud_data->circle_r + 10);
    t3 = D_800B8720 - ((x * sin) >> 12);
    t2 = D_800B8728 + ((x * cos) >> 12);

    src = hud_arrow_shape;
    dst = out;
    for (x = 0; x < 9; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t3 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t2 + (((ax * sin) + (ay * cos)) >> 12);
    }

    if (a1[4] > 0)
        x = 1 << ((3 - (D_800B84E0 >> 2)) & 3);
    else
        x = 1 << ((D_800B84E0 >> 2) & 3);

    *(unsigned int *)&obj->arrow[0].tag.r0 = D_800B807C | 0x22000000;
    *(unsigned int *)&obj->arrow[0].x0 = *(unsigned int *)&out[0];
    *(unsigned int *)&obj->arrow[0].x1 = *(unsigned int *)&out[2];
    *(unsigned int *)&obj->arrow[0].x2 = *(unsigned int *)&out[4];
    p = &obj->arrow[0].tag;
    if (!(x & 1))
        addPrim(hud_ot, p);

    *(unsigned int *)&obj->arrow[1].tag.r0 = D_800B807C | 0x22000000;
    *(unsigned int *)&obj->arrow[1].x0 = *(unsigned int *)&out[6];
    *(unsigned int *)&obj->arrow[1].x1 = *(unsigned int *)&out[8];
    *(unsigned int *)&obj->arrow[1].x2 = *(unsigned int *)&out[10];
    p = &obj->arrow[1].tag;
    if (!(x & 2))
        addPrim(hud_ot, p);

    *(unsigned int *)&obj->arrow[2].tag.r0 = D_800B807C | 0x22000000;
    *(unsigned int *)&obj->arrow[2].x0 = *(unsigned int *)&out[12];
    *(unsigned int *)&obj->arrow[2].x1 = *(unsigned int *)&out[14];
    *(unsigned int *)&obj->arrow[2].x2 = *(unsigned int *)&out[16];
    p = &obj->arrow[2].tag;
    if (!(x & 4))
        addPrim(hud_ot, p);
}

/* Draws one flat triangle from the three points of hud_ring_ptr_shape, turned to
   angle a0 + 0x800 on the ring of radius f50 + 1 around the HUD centre
   (D_800B8720, D_800B8728). hud_update_targets passes hdg_diff of the player's
   tgt_records record. */
void hud_draw_ring_pointer(int a0)
{
    int x;
    HudMarkerPrims *obj;
    int cos;
    int sin;
    int t2;
    int t1;
    short out[6];
    short *dst;
    short *src;

    x = (a0 + 0x800) & 0xFFF;
    obj = hud_marker_prims[disp_buf];
    cos = rcos(x);
    sin = rsin(x);
    x = ~hud_data->circle_r;
    t2 = D_800B8720 - ((x * sin) >> 12);
    t1 = D_800B8728 + ((x * cos) >> 12);

    dst = out;
    src = hud_ring_ptr_shape;
    for (x = 0; x < 3; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t2 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t1 + (((ax * sin) + (ay * cos)) >> 12);
    }

    *(unsigned int *)&obj->ring_ptr.tag.r0 = D_800B807C | 0x4A000000;
    *(unsigned int *)&obj->ring_ptr.x0 = *(unsigned int *)&out[0];
    *(unsigned int *)&obj->ring_ptr.x1 = *(unsigned int *)&out[2];
    *(unsigned int *)&obj->ring_ptr.x2 = *(unsigned int *)&out[4];

    addPrim(hud_ot, &obj->ring_ptr.tag);
}

/* Scales the vector (a[0], a[1]) into b so that its larger component becomes
   +-c and the other keeps its proportion; zero components stay zero. */
void vec_scale_major(short *a, short *b, short c) {
    int x, y, ax, ay;
    if (a[0] == 0) {
        if (a[1] == 0) {
            b[0] = 0;
            b[1] = 0;
        } else {
            b[0] = 0;
            b[1] = a[1] < 0 ? -c : c;
        }
        return;
    }
    if (a[1] == 0) {
        b[1] = 0;
        b[0] = a[0] < 0 ? -c : c;
        return;
    }
    x = a[0];
    y = a[1];
    ax = abs(x);
    ay = abs(y);
    if (ay < ax) {
        b[1] = y * c / ax;
        b[0] = a[0] < 0 ? -c : c;
    } else {
        b[0] = x * c / ay;
        b[1] = a[1] < 0 ? -c : c;
    }
}

/* Scales a1 by 618/1000 into a screen offset, steps and clamps the
   hud_seeker_x/D2 pair, returns 1 when the offset is within a3 / 16 + 1 on
   both axes, and links a sprite at the clamped position. */
int hud_draw_seeker(int a0, int *a1, int a2, int a3, int arg5)
{
    short v[8];
    short *q;
    int p0, p1;
    int s1;
    HudMarkerPrims *base;
    SPRT *p;

    s1 = 0;
    p0 = a1[1] * 618 / 1000;
    v[0] = p0;
    p1 = -a1[0] * 618 / 1000;
    v[1] = p1;
    q = v;
    v[0] = p0 - hud_seeker_x / 16;
    v[1] = p1 - hud_seeker_y / 16;
    vec_scale_major(q, q + 4, a3);
    if (D_800B84D4 != 1) {
        hud_seeker_x = (unsigned short)hud_seeker_x + (unsigned short)v[4];
        hud_seeker_y = (unsigned short)hud_seeker_y + (unsigned short)v[5];
    }
    if (hud_seeker_x < -0x6E0)
        hud_seeker_x = -0x6E0;
    if (hud_seeker_x >= 0x6E1)
        hud_seeker_x = 0x6E0;
    if (hud_seeker_y < -0x5A0)
        hud_seeker_y = -0x5A0;
    if (hud_seeker_y >= 0x5A1)
        hud_seeker_y = 0x5A0;
    v[4] = (unsigned short)D_800B8720 + hud_seeker_x / 16 - 7;
    v[5] = (unsigned short)D_800B8728 + hud_seeker_y / 16 - 7;
    if (abs(v[0]) < a3 / 16 + 1 && abs(v[1]) < a3 / 16 + 1)
        s1 = 1;
    if ((hud_data->flags & 2) && (cam_mode == 1 || cam_mode == 5)) {
        base = hud_marker_prims[disp_buf];
        if (arg5 != 0)
            p = &base->seeker[0];
        else
            p = &base->seeker[1];
        *(u32 *)&p->x0 = *(u32 *)&v[4];
        p->clut = D_800B81F0;
        addPrim(hud_ot, p);
    }
    hud_seek_tone = 3;
    return s1;
}

/* Links one marker sprite per record of r (hud_markers), its texture chosen
   by the selected (1), locked (2) and other flag bits, with the lock-on
   corner marks (hud_draw_lock_marks), a four-digit range readout for the
   selected target, an icon and a type label coloured by type. */
void hud_draw_markers(HudMarker *r, int count) {
    HudMarkerPrims *base;
    int i;
    int code;
    SPRT *s;
    int st;

    base = hud_marker_prims[disp_buf];
    for (i = 0; i < count; i++, r++) {
        s = &base->marker[i];
        if (r->flags & 0x10) {
            if (r->flags & 1) {
                hud_seek_tone = 1;
                st = cam_mode;
                code = 0x32B6;
                if (st == 2) {
                    if (hud_draw_lock_marks(r->x + 7, r->y + 7, 1) == 0) {
                        hud_seek_tone = st;
                        code = 0x3296;
                    }
                } else {
                    if (D_800B84D4 == 0 && hud_lock_timer != 0)
                        hud_lock_timer--;
                }
            } else {
                code = 0x12DC;
                if (r->flags & 8)
                    code = 0x3296;
            }
        } else {
            if (r->flags & 1) {
                hud_seek_tone = 1;
                st = cam_mode;
                code = 0xDA;
                if (st == 2) {
                    if (hud_draw_lock_marks(r->x + 7, r->y + 7, 0) == 0) {
                        hud_seek_tone = st;
                        code = 0xBA;
                    }
                } else {
                    if (D_800B84D4 == 0 && hud_lock_timer != 0)
                        hud_lock_timer--;
                }
            } else {
                code = 0x12CC;
                if (r->flags & 8)
                    code = 0xBA;
            }
        }
set:
        if (r->flags & 0x20) {
            code = 0xDFF0;
            if (r->flags & 8)
                code = 0xD0F0;
        }
        if (!(hud_data->flags & 2))
            continue;

        code |= D_800B81F0 << 16;
        *(u32 *)&s->x0 = *(u32 *)&r->x;
        *(u32 *)&s->u0 = code;
        if ((r->flags & 3) != 2 || (D_800B84E0 & 1))
            addPrim(hud_ot, s);

        if (r->flags & 2) {
            SPRT *q;
            u32 n, div, d, hi;
            u32 k;
            int x, y;

            x = r->x - 4;
            y = (r->y + 0x10) << 16;
            s = base->range;
            setaddr(&base->range[3], getaddr(hud_ot));
            setaddr(hud_ot, s);
            n = (u16)(r->num / 10);
            div = 1000;
            q = base->range;
            for (k = 0; k < 4;) {
                d = n / div % 10;
                hi = D_800B81F0 << 16;
                if (d != 0 || k >= 3 || div < n)
                    *(u32 *)&q->u0 = (d << 2) | hi;
                else
                    *(u32 *)&q->u0 = hi | 0x30;
                *(u32 *)&q->x0 = x | y;
                k++;
                x += 5;
                q++;
                div /= 10;
            }
        }

        if (r->flags & 0x42) {
            u16 *tp;

            s = &base->icon[i];
            tp = &hud_icon_tex_tbl[r->icon * 2];
            code = tp[0];
            code |= D_800B81F0 << 16;
            s->w = tp[1];
            *(u32 *)&s->u0 = code;
            s->x0 = r->x - (tp[1] + 3);
            s->y0 = r->y;
            addPrim(hud_ot, s);
        }

        if ((r->type != 0 && r->type < 5) || (r->flags & 2)) {
            int c;
            u16 *tp;
            int m;

            tp = &hud_label_tex_tbl[r->type * 2];
            s = &base->label[i];
            *(u16 *)&s->u0 = tp[0];
            m = hud_flags;
            s->w = tp[1];
            s->x0 = r->x - (tp[1] + 3);
            s->y0 = r->y + 8;
            c = 0x40;
            if (m & 0x10000000) {
                if (!(m & 0x20000000))
                    s->clut = 0x78C0;
                else
                    s->clut = 0x7907;
            } else {
                switch (r->type) {
                case 1:
                    if (!(m & 0x20000000))
                        s->clut = 0x7902;
                    else
                        s->clut = 0x790A;
                    break;
                case 2:
                case 3:
                    if (r->flags & 0x10) {
                        if (!(m & 0x20000000))
                            s->clut = 0x7900;
                        else
                            s->clut = 0x7908;
                    } else {
                        if (!(m & 0x20000000))
                            s->clut = 0x7901;
                        else
                            s->clut = 0x7906;
                    }
                    break;
                case 4:
                    c = D_800B84E0 * 14;
                    if (c % 128 < 0x40)
                        c = c % 64 + 0x40;
                    else
                        c = -0x80 - c % 64;
                    if (!(hud_flags & 0x20000000))
                        s->clut = 0x78C0;
                    else
                        s->clut = 0x7907;
                    break;
                default:
                    s->clut = D_800B81F0;
                    break;
                }
            }
            s->tag.r0 = c;
            s->tag.g0 = c;
            s->tag.b0 = c;
            addPrim(hud_ot, s);
        }
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* Builds the list of on-screen targets sorted by distance, picks or cycles
   the selected target (mode 1 next, 2 previous), fills the HUD marker
   records, runs the lock-on test and the related voice and tone cues.
   Returns the selected object index. */
int hud_update_targets(int mode, int *outIdx, int *outFlag)
{
    short ang[3];
    int pad20[4];  /* FAKE(pad): frame size; retail leaves sp+0x20..0x2F unused */
    int mat[8];
    HudTargetProj a;
    HudTargetProj b;
    short sv[3];
    short sxy[2];
    int pf[2];
    short r[2];
    HudWarnMsgs tbl;
    int nOther;
    int lock;
    int minD;
    int best;
    int alt;
    int found;
    int side;
    int side2;
    int n118;
    int n120;
    int n128;
    int best2;
    int dx;
    int dy;
    int min2;
    int n;
    int i;
    int *o;
    HudTargetNode *sel;
    HudTargetNode *nd;
    HudTargetNode *pv;
    HudTargetNode *nx;
    HudMarker *out;
    SPRT *p;
    int x, y, z;

    n = 0;
    minD = 0x7FFFFFFF;
    best = -1;
    alt = -1;
    side = 1;
    side2 = 1;
    sel = hud_target_nodes;
    nOther = 0;
    lock = 0;
    found = 0;
    n118 = 0;
    n120 = 0;
    n128 = 0;
    best2 = -1;
    dx = 0;
    dy = 0;
    min2 = 0x7FFFFFFF;
    hud_seek_tone = 0;
    /* FAKE(expr): plain int stores; as member stores they let the hud_seek_tone store sink below them */
    ((int *)sel)[0] = (int)sel;
    ((int *)sel)[1] = (int)sel;
    ((int *)sel)[2] = 0;
    ((int *)sel)[3] = -1;
    ang[2] = -cam_obj.m.rot.roll;
    ang[0] = -cam_obj.m.rot.pitch;
    ang[1] = -cam_obj.m.rot.yaw;
    gte_matrix_yxz(ang, (Blk32 *)mat);
    SetRotMatrix(mat);
    nd = sel + 1;
    SetTransMatrix(D_800AB3A4);

    for (i = 2; i < flt_placement_count + 1; i++) {
        int f;
        int d;
        int rr;
        if (n + nOther >= 0xE)
            break;
        o = D_800BC790[i];
        f = o[0];
        if ((f & 0x180) != 0x180)
            continue;
        if (o[6] <= 0)
            continue;
        if ((f & 0x10020) == 0x20 && o[3] > D_800B8590)
            continue;
        if ((f & 0x40) && (f & 0x60000)) {
            if (o[3] < minD && !(f & 0x20)) {
                if (f & 0x10) {
                    minD = o[3];
                    best = i;
                    side2 = f & 1;
                } else {
                    alt = i;
                }
            }
            if (o[3] <= 0xFFFF && (o[0] & 0x20021) == 0x20001)
                n118++;
        }
        d = o[3];
        if (d > 0x88B8)
            continue;
        x = (o[9] - cam_obj.m.pos.vx) >> 11;
        y = (o[10] - cam_obj.m.pos.vy) >> 11;
        z = (o[11] - D_800BC138[0]) >> 11;
        if (cam_mode == 1 || cam_mode == 5)
            rr = d;
        else if (abs(x) + abs(y) + abs(z) <= 0xAFFF)
            rr = SquareRoot0(x * x + y * y + z * z);
        else
            rr = 0x100000;
        if (rr > 0x7FFF) {
            sv[0] = x >> 2;
            sv[1] = y >> 2;
            sv[2] = z >> 2;
        } else {
            sv[0] = x;
            sv[1] = y;
            sv[2] = z;
        }
        if (RotTransPers(sv, sxy, &pf[0], &pf[1]) <= 0)
            continue;
        if (ABS(sxy[0] - 0xA0) >= 0x91)
            continue;
        if (ABS(sxy[1] - 0x78) >= 0x69)
            continue;
        f = o[0];
        if (f & 0x10) {
            int k;
            if ((f & 0x20040) == 0x20040)
                lock = 1;
            if (i == hud_target) {
                found = 1;
                sel = nd;
                hud_target_lost_timer = 0;
            }
            pv = hud_target_nodes;
            nx = pv->next;
            for (k = 0; k < n; k++) {
                if (nx->key >= o[3])
                    break;
                pv = nx;
                nx = nx->next;
            }
            nd->prev = pv;
            nd->next = nx;
            pv->next = nd;
            nx->prev = nd;
            nd->key = o[3];
            nd->idx = i;
            nd->sx = sxy[0] - 7;
            nd->sy = sxy[1] - 7;
            nd++;
            n++;
        } else {
            nd->key = o[3];
            nd->idx = i;
            nd->sx = sxy[0] - 7;
            nd->sy = sxy[1] - 7;
            nd++;
            nOther++;
        }
        if (o[0] & 0x20000) {
            int ex = sxy[0] - 0xA0;
            int ey = sxy[1] - 0x78;
            int s = abs(dx) + abs(dy);
            if (s < min2) {
                min2 = s;
                best2 = i;
                dx = ex;
                dy = ey;
            }
            n120++;
            if (o[0] & 1)
                n128++;
        }
    }

    if (mode == 0 && hud_target >= 0 && found == 0) {
        int *t = D_800BC790[hud_target];
        int f = t[0];
        if ((f & 0x1D0) == 0x1D0 && (f & 0x60000) && t[6] > 0) {
            sel = hud_target_nodes;
            sel->key = t[3];
            sel->idx = hud_target;
            if (lock != 0 && D_800B84D4 == 0)
                hud_target_lost_timer++;
            if (hud_target_lost_timer >= 0x1F) {
                hud_target = -1;
                hud_lock_target = -1;
                hud_seeker_x = 0;
                hud_seeker_y = 0;
                hud_target_lost_timer = 0;
            }
        } else {
            hud_target = -1;
            hud_lock_target = -1;
            hud_seeker_x = 0;
            hud_seeker_y = 0;
        }
    }

    if (n != 0) {
        HudTargetNode *h = hud_target_nodes;
        if (h->idx < 0) {
            nx = h->next;
            pv = h->prev;
            nx->prev = pv;
            pv->next = nx;
        }
        if (mode == 0 && hud_target < 0 && lock != 0)
            mode = 1;
        switch (mode) {
        case 1:
            nx = sel->next;
            hud_target = nx->idx;
            found = 1;
            tgt_records->flags &= ~1;
            if (hud_target != hud_lock_target)
                hud_lock_target = -1;
            break;
        case 2:
            pv = sel->prev;
            hud_target = pv->idx;
            found = 1;
            tgt_records->flags &= ~1;
            if (hud_target != hud_lock_target)
                hud_lock_target = -1;
            break;
        }
        if (n >= 2 && mode != 0) {
            hud_seeker_x = 0;
            hud_seeker_y = 0;
        }
    } else if (hud_target >= 0 && hud_target != best && mode == 1) {
        hud_target = best;
        hud_seeker_x = 0;
        hud_seeker_y = 0;
    }
    if (hud_target >= 0)
        side = D_800BC790[hud_target][0] & 1;

    out = hud_markers;
    /* FAKE(var): nx reused as the node cursor; its use here keeps nx, not pv, the register read by nx->next in the insertion loop */
    nx = hud_target_nodes + 1;
    for (i = 0; i < n + nOther; i++, out++, nx++) {
        int k = nx->idx;
        int *t = D_800BC790[k];
        out->x = nx->sx;
        out->y = nx->sy;
        out->type = *(short *)((char *)t + 0x90);
        out->icon = t[2];
        out->flags = 0;
        if (t[0] & 0x10000)
            out->flags = 0x40;
        if (t[0] & 4) {
            int g = out->flags;
            out->flags = g | 0x20;
            if (hud_data->gun_range * 0x6E / 100 >= t[3])
                out->flags = g | 0x28;
        } else {
            int v;
            if (t[0] & 2) {
                out->flags |= 0x10;
                v = hud_data->fAC;
            } else {
                v = hud_data->fA8;
            }
            if (v * 0x78 / 100 >= t[3])
                out->flags |= 8;
        }
        if (k == hud_lock_target)
            out->flags |= 1;
        if (t[0] & 0x800)
            out->flags |= 4;
        if (k == hud_target) {
            out->flags |= 2;
            out->num = t[3];
        }
    }
    hud_draw_markers(hud_markers, n + nOther);

    if (hud_target >= 0) {
        int *pl = D_800BC790[0];
        int *t = D_800BC790[hud_target];
        int lim;
        int *q;
        if (side != 0)
            lim = hud_data->fA8;
        else
            lim = hud_data->fAC;
        /* FAKE(expr): D_800BC790[hud_target] as a shifted integer sum, so no table-address register is shared with the [0] read below (frame size) */
        q = *(int **)((int)D_800BC790 + (hud_target << 2)) + 9;
        vec_bearing(D_800BC790[0] + 9, q, &a);
        if (cam_mode == 1 || cam_mode == 5)
            b = a;
        else
            vec_bearing(&cam_obj.m.pos.vx, q, &b);
        if (side != 0 && (cam_mode == 1 || cam_mode == 5)) {
            int dd = t[3];
            if (dd <= 0xFFFF && (hud_data->flags & 2) && (tgt_records->flags & 1) && (!(t[0] & 0x20) || dd < D_800B8590))
                hud_draw_ring_pointer(tgt_records->hdg_diff);
        }
        if (found == 0 && side != 0) {
            int dd = t[3];
            if (dd <= 0xFFFE && (hud_data->flags & 2) && (!(t[0] & 0x20) || dd < D_800B8590))
                hud_draw_target_arrow(b.w);
        }
        if (hud_lock_target < 0) {
            int lm = hud_data->seeker_half;
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < lm && abs(a.w[1]) < lm;
            if (ok != 0 && pl[0x138 / 4] != 0 && !(t[0] & 4)) {
                int rng = hud_data->f78; /* FAKE(var): loaded before the fifth argument is stored, which leaves that store for the delay slot */
                if (hud_draw_seeker(hud_target, a.w, (int)(b.w), rng, side) != 0) {
                    hud_lock_timer = 0x14;
                    hud_lock_target = hud_target;
                }
            } else {
                hud_seeker_x = 0;
                hud_seeker_y = 0;
            }
        } else {
            hud_seeker_x = 0;
            hud_seeker_y = 0;
        }
        if (hud_lock_target >= 0) {
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < 0xF0 && abs(a.w[1]) < 0xF0;
            if (ok == 0) {
                hud_lock_target = -1;
                hud_seeker_x = 0;
                hud_seeker_y = 0;
            } else {
                r[0] = a.w[1] * 0x26A / 1000;
                r[1] = -a.w[0] * 0x26A / 1000;
                hud_seeker_x = r[0] * 16;
                hud_seeker_y = r[1] * 16;
            }
        }
    } else if (best >= 0 && n == 0 && side2 != 0) {
        /* FAKE(expr): D_800BC790[best] as a shifted integer sum, as above */
        int *t = *(int **)((int)D_800BC790 + (best << 2));
        int *q;
        if (t[3] <= 0xFFFE) {
            q = t + 9;
            vec_bearing(D_800BC790[0] + 9, q, &a);
            if (cam_mode == 1 || cam_mode == 5)
                b = a;
            else
                vec_bearing(&cam_obj.m.pos.vx, q, &b);
            if (hud_data->flags & 2)
                hud_draw_target_arrow(b.w);
        }
    }

    plr_actor->target = hud_lock_target;
    if (best >= 0) {
        *outIdx = best;
        *outFlag = side;
    } else {
        *outIdx = alt;
        *outFlag = D_800BC790[i][0] & 1;
    }

    if (cam_mode != 2 && (hud_data->flags & 2)) {
        HudMarkerPrims *s = hud_marker_prims[disp_buf];
        if (hud_alert_mask & 0x400) {
            p = &s->msg[1];
            p->clut = 0x7900;
            *(int *)&s->msg[1].x0 = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            addPrim(hud_ot, p);
        } else if (hud_alert_mask & 0x800) {
            p = &s->msg[2];
            p->clut = 0x7900;
            *(int *)&s->msg[2].x0 = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            addPrim(hud_ot, p);
        } else if (hud_lock_target >= 0 && (D_800BC790[hud_lock_target][0] & 0x20000) && (D_800B84E0 & 2)) {
            int c = 0x78C0;
            *(int *)&s->msg[0].x0 = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x49) << 16);
            p = &s->msg[0];
            if (hud_flags & 0x20000000)
                c = 0x7907;
            s->msg[0].clut = c;
            addPrim(hud_ot, p);
        }
        if (found != 0 && hud_target >= 0) {
            int *t = D_800BC790[hud_target];
            if (tgt_range_band(t[3]) < 2 && !(t[0] & 4)) {
                int c;
                p = &s->msg[3];
                *(int *)&s->msg[3].x0 = ((D_800B8720 + 0x29) & 0xFFFF) | ((D_800B8728 + 0x41) << 16);
                c = 0x7900;
                if (hud_flags & 0x20000000)
                    c = 0x7908;
                s->msg[3].clut = c;
                addPrim(hud_ot, p);
            }
        }
    }

    if (D_800B84D4 == 0) {
        if (hud_seek_tone == 1) {
            if (D_800BC790[0][5] == 0) {
                if (*(short *)((char *)D_800BC790[hud_target] + 0x90) == 3) {
                    if (D_800BC89C[0] == 5)
                        hud_banner_post(0xB);
                } else {
                    if (D_800BC89C[0] == 0x14 && D_800BC8A0[0] != hud_target) {
                        hud_msg_post(0xB);
                        D_800BC89C[1] = hud_target;
                    }
                    if (D_800BC89C[0] == 0x6E && (D_800BC790[hud_target][0] & 1))
                        hud_msg_post(0xC);
                }
            }
            D_800BC89C[0]++;
        } else {
            D_800BC89C[0] = 0;
            if (D_800BC8A8[0] == 0) {
                if (side != 0 && found == 0 && hud_target >= 0) {
                    int *t = D_800BC790[hud_target];
                    int dd = t[3];
                    int bits = 0;
                    if (!(t[0] & 0x20) && dd <= 0xD2EF) {
                        int ra = abs(D_800BC790[0][15]);
                        int p1 = tgt_records->to_tgt.pitch;
                        int p2 = tgt_records->to_tgt.yaw;
                        int rb;
                        if (ra < 0xE3 && ra < 0xAA) {
                            if (p1 >= 0x2AA)
                                bits = 0x20;
                            else if (p1 < -0x2A9)
                                bits = 0x40;
                        }
                        rb = abs(p2);
                        if (rb < 0xAB) {
                            if (dd >= 0x7530)
                                bits |= 2;
                            else
                                bits |= 1;
                        } else if ((unsigned)(rb - 0x355) < 0x156) {
                            if (p2 > 0)
                                bits |= 8;
                            else
                                bits |= 4;
                        } else if (rb >= 0x755) {
                            bits |= 0x10;
                        }
                        if (bits != 0 && D_800BC8A4[0] != bits) {
                            int snd = 0;
                            int m;
                            tbl = hud_warn_msg_ids;
                            for (i = 0; i < 7; i++) {
                                m = 1 << i;
                                if (bits & m) {
                                    snd = tbl.w[i];
                                    break;
                                }
                            }
                            hud_msg_post(snd);
                            D_800BC8A4[0] = bits;
                            D_800BC8A8[0] = 0x32;
                        }
                    }
                }
                if (D_800BC8A8[0] == 0)
                    goto done8;  /* FAKE(goto): leaves the nested loops for the common exit done8 (pass 2: kept; not tried: skips the following if from inside an earlier if body) */
            }
            if (--D_800BC8A8[0] == 0 && (D_800BC8A4[0] & 0x1F)) {
                if (D_800BC8A4[0] & 0x20)
                    hud_msg_post(0x1C);
                if (D_800BC8A0[1] & 0x40)
                    hud_msg_post(0x1D);
            }
        done8:;
        }
        if (n118 == 0) {
            D_800BC8AC[0]++;
        } else {
            if (D_800BC8AC[0] >= 0x1C3)
                hud_msg_post(7);
            D_800BC8AC[0] = 0;
        }
        if (n120 == 0) {
            D_800BC8B4[0] = 0;
            D_800BC8B0[0]++;
        } else {
            if (D_800BC8B0[0] >= 0x97)
                hud_msg_post(8);
            D_800BC8B0[0] = 0;
            if ((hud_data->event_flags & 2) && flt_phase_time >= 0x3D) {
                hud_banner_post(4);
                hud_data->event_flags &= ~2;
            }
            if (n128 != 0 && abs(tgt_records->hdg_diff) < 0x31C) {
                if (++D_800BC8B4[0] == 0x5A)
                    hud_msg_post(9);
                if (D_800BC8B4[0] == 0xD2)
                    hud_msg_post(0xA);
            }
        }
    }

    if (flt_phase != 1)
        hud_seek_tone = 0;
    switch ((unsigned int)hud_seek_tone) {
    case 0:
        if (hud_seek_tone_prev != 0)
            snd_stop(0x23);
        break;
    case 1:
        if (hud_seek_tone_prev != 1)
            snd_play(0x23, 0x5C, 0x5C);
        break;
    case 2:
        if (hud_seek_tone_prev != 2)
            hud_seek_tone_timer = 1;
        if (hud_seek_tone_timer == 1)
            snd_play(0x23, 0x48, 0x48);
        if (hud_seek_tone_timer == 0)
            snd_stop(0x23);
        if (D_800B84D4 == 0) {
            if (--hud_seek_tone_timer < 0)
                hud_seek_tone_timer = 1;
        }
        break;
    case 3:
        if (hud_seek_tone_prev != 3)
            hud_seek_tone_timer = 4;
        if (hud_seek_tone_timer == 4)
            snd_play(0x23, 0x30, 0x30);
        if (hud_seek_tone_timer == 2)
            snd_stop(0x23);
        if (D_800B84D4 == 0) {
            if (--hud_seek_tone_timer < 0)
                hud_seek_tone_timer = 4;
        }
        break;
    }
    hud_seek_tone_prev = hud_seek_tone;
    if (best2 >= 0)
        D_800B82B8 = SquareRoot0(dx * dx + dy * dy);
    else
        D_800B82B8 = 0x400;
    return hud_target;
}

/* Allocates the two 0x3C0-byte HUD panel prim blocks (hud_gauge_prims and
   hud_gauge_prims_1) and initialises the primitives of both: two F3 lines, an F4
   and an F2 line in the D_800B807C colour, the sprite groups of the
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
    SprtW *s;

    hud_gauge_prims[0] = (HudGaugePrims *)sys_heap_alloc(0x780);
    hud_gauge_prims_1 = hud_gauge_prims[0] + 1;
    c0 = *((u8 *)D_800BC790[0] + 0x2A4);
    c1 = *((u8 *)D_800BC790[0] + 0x2A6);
    for (i = 0; i < 2; i++) {
        h = hud_gauge_prims[i];
        SetLineF3((LINE_F3 *)&h->l0);
        h->l0.rgbc = 0x4A10FF10;
        SetLineF3((LINE_F3 *)&h->l1);
        h->l1.rgbc = 0x4A10FF10;
        CatPrim((int *)&h->l0, (int)&h->l1);
        SetLineF4((LINE_F4 *)&h->l2);
        h->l2.xy0 = 0x1A0019;
        h->l2.xy1 = 0x1C0019;
        h->l2.xy2 = 0x1C0052;
        h->l2.xy3 = 0x1A0052;
        c = D_800B807C;
        c |= 0x4E000000;
        h->l2.rgbc = c;
        SetLineF2((LINE_F2 *)&h->l3);
        h->l3.xy0 = 0x1A0035;
        h->l3.xy1 = 0x1C0035;
        c2 = D_800B807C;
        c2 |= 0x42000000;
        h->l3.rgbc = c2;

        s = &h->s[0];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xE0019;
        s->uv = 0x4FD0;
        s->wh = 0x60020;
        s = &h->s[1];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xE0019;
        s->uv = 0x49D0;
        s->wh = 0x60020;
        s = &h->s[2];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->s[6];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xB100E8;
        s->uv = 0x1862;
        s->wh = 0x60020;
        s = &h->s[7];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xB100E8;
        s->uv = 0x3DD0;
        s->wh = 0x60020;
        s = &h->s[8];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->s[25];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->xy = 0xB800F1;
        c3 = c1 << 8;
        c4 = c0 | 0x79040000;
        s->uv = c3 | c4;
        s->wh = 0x2E002E;
        s = &h->s[21];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            x = hud_gauge_marker_offsets[j].x;
            y = hud_gauge_marker_offsets[j].y;
            s->r0 = 0xFF;
            s->g0 = 0xFF;
            s->b0 = 0xFF;
            x += 0x108;
            y += 0xC0;
            s->xy = (y << 16) | x;
            s->uv = 0x79017D00;
            s->wh = 0x140007;
        }

        s = &h->s[12];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x1100FC;
        s->uv = 0x9278;
        s->wh = 0xC000C;
        s = &h->s[13];
        for (j = 0; j < 4; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0xC000C;
            CatPrim((int *)(s - 1), (int)s);
        }

        s = &h->s[17];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xC900CD;
        s->uv = 0xA4AE;
        s->wh = 0x7001E;
        s = &h->s[18];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0xC900CD;
        s->uv = 0x90AE;
        s->wh = 0x7001E;
        s = &h->s[19];
        for (j = 0; j < 2; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x50;
            s->g0 = 0x50;
            s->b0 = 0x50;
            s->wh = 0xC000C;
            CatPrim((int *)(s - 1), (int)s);
        }

        setlen(&h->tp[0], 1);
        h->tp[0].code = 0xE1000439;
        setlen(&h->tp[1], 1);
        h->tp[1].code = 0xE1000419;
        setlen(&h->tp[2], 1);
        h->tp[2].code = 0xE100041B;

        SetPolyG4((POLY_G4 *)(&h->g));
        h->g.rgbc0 = 0x3A081008;
        h->g.rgbc2 = 0x81008;
        h->g.xy0 = 0x150019;
        h->g.xy1 = 0x150052;
        h->g.xy2 = 0x190019;
        h->g.xy3 = 0x190052;

        s = &h->t[0];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E00F8;
        s->uv = 0xAA50;
        s->wh = 0x60020;
        s = &h->t[1];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E00F8;
        s->uv = 0xA450;
        s->wh = 0x60020;
        s = &h->t[2];
        for (j = 0; j < 5; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }

        s = &h->t[7];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E0028;
        s->uv = 0xAA70;
        s->wh = 0x60020;
        s = &h->t[8];
        SetSprt((SPRT *)s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->xy = 0x6E0028;
        s->uv = 0xA470;
        s->wh = 0x60020;
        s = &h->t[9];
        for (j = 0; j < 5; j++, s++) {
            SetSprt((SPRT *)s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->wh = 0x60004;
            if (j != 0) {
                CatPrim((int *)(s - 1), (int)s);
            }
        }
    }
}

#define LINK2(first, last) setaddr(last, getaddr(hud_ot)), setaddr(hud_ot, first)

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
    int *e = D_800BC790[0];
    HudGaugePrims *base = hud_gauge_prims[disp_buf];
    SprtW *p;
    PolyG4W *q;
    TpageW *d;
    int i;
    int v;
    short h;
    unsigned short clut;

    if (!(hud_flags & 0x80000)) {
        p = &base->s[17];
        if (hud_flags & 0x20000000)
            p = &base->s[18];
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(hud_ot, p);
    }
    p = &base->s[0];
    if (hud_flags & 0x20000000)
        p = &base->s[1];
    ((SPRT *)p)->clut = D_800B81F0;
    addPrim(hud_ot, p);
    p = &base->s[2];
    hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 7, 0xE0041, hud_data->fuel * 100 / 4096);
    LINK2(p, &base->s[5]);

    if (cam_mode == 2) {
        p = &base->t[0];
        if (hud_flags & 0x20000000)
            p = &base->t[1];
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(hud_ot, p);
        p = &base->t[2];
        hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 1, 0x780100, hud_data->alt_readout / 1000);
        LINK2(p, &base->t[6]);
        p = &base->t[7];
        if (hud_flags & 0x20000000)
            p = &base->t[8];
        ((SPRT *)p)->clut = D_800B81F0;
        addPrim(hud_ot, p);
        p = &base->t[9];
        hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 1, 0x780030, hud_data->speed_readout / 1000);
        LINK2(p, &base->t[13]);
    }

    p = &base->s[6];
    if (hud_flags & 0x20000000)
        p = &base->s[7];
    ((SPRT *)p)->clut = D_800B81F0;
    addPrim(hud_ot, p);
    p = &base->s[8];
#ifdef REGION_JPN
    hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 7, 0xB1010C, 100 - hud_data->hp * 100 / 4096);
#else
    hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 7, 0xB1010C, (0x64000 - hud_data->hp * 100) / 4096);
#endif
    LINK2(p, &base->s[11]);

    if (!(hud_flags & 0x80000)) {
        p = &base->s[19];
        hud_fill_readout((NumSprt *)p, D_800B81F0 << 16 | 8, 0xD400D1, e[0x138 / 4]);
        LINK2(p, &base->s[20]);
    }

    if (!(hud_flags & 0x40000)) {
        clut = D_800B81F0;
        p = &base->s[12];
        if (hud_flags & 0x20000) {
            if (D_800B84E0 % 30 < 15) {
                ((SPRT *)&base->s[12])->clut = clut;
                addPrim(hud_ot, p);
            }
            p = &base->s[13];
            hud_fill_readout((NumSprt *)p, clut << 16 | 6, 0x1100E5, hud_data->clock_min);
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
            ((SPRT *)p)->clut = clut;
            p++;
            hud_fill_readout((NumSprt *)p, clut << 16 | 6, 0x1100E5, abs(hud_data->time_left_sec));
            if (!((((u32)(hud_data->time_left_sec - 1) < 20 && !(D_800B84E0 & 4)) || (hud_flags & 0x40000))
                  && (hud_flags & 0x200000))) {
                addPrim(hud_ot, p - 1);
                LINK2(p, p + 3);
            }
        }
    }

    *(int *)&base->l2.rgbc = D_800B807C | 0x4E000000; /* FAKE(expr): through an int pointer; a member store is scheduled differently */
    addPrim(hud_ot, &base->l2);
    *(int *)&base->l3.rgbc = D_800B807C | 0x42000000; /* FAKE(expr): as above */
    addPrim(hud_ot, &base->l3);
    d = base->tp;
    setlen(d, 1);
    d->code = hud_blend_mode << 5 | 0xE1000419;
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
    *(short *)&base->g.xy1 = h;
    *(short *)&base->g.xy3 = h;

    q = &base->g;
    i = Fade(hud_data->fuel, 0xFF, 0x800);
    *(int *)&q->rgbc1 = i; /* FAKE(expr): through an int pointer; a member store compiles shorter */
    *(int *)&q->rgbc3 = i; /* FAKE(expr): as above */
    if (hud_data->fuel >= 0x334 || (D_800B84E0 & 1))
        addPrim(hud_ot, q);
    addPrim(hud_ot, d);
    d++;

    p = &base->s[25];
    i = Fade(hud_data->hp, 0xFF, 0x800);
    *(int *)&p->r0 = i | 0x66000000;
    if (hud_data->hp >= 0x19A || (D_800B84E0 & 1))
        addPrim(hud_ot, p);
    addPrim(hud_ot, d);
}

/* Turns the twelve section offsets of the loaded mission block into pointers
   (once, while its flag is set) and stores each section's count and data
   in globals: the placement records, the points, three type tables, the
   manoeuvre and AI nodes, the event table, the byte table flt_mission_info and
   the map object types and records. Returns the map object count. */
int flt_link_mission(Reloc *arg)
{
    Reloc *t = arg;
    int v;
    char *p;

    if (arg->flag) {
        arg->flag = 0;
        arg->p[0] = (char *)arg + (int)arg->p[0];
        arg->p[1] = (char *)arg + (int)arg->p[1];
        arg->p[2] = (char *)arg + (int)arg->p[2];
        arg->p[3] = (char *)arg + (int)arg->p[3];
        arg->p[4] = (char *)arg + (int)arg->p[4];
        arg->p[5] = (char *)arg + (int)arg->p[5];
        arg->p[6] = (char *)arg + (int)arg->p[6];
        arg->p[7] = (char *)arg + (int)arg->p[7];
        arg->p[8] = (char *)arg + (int)arg->p[8];
        arg->p[9] = (char *)arg + (int)arg->p[9];
        arg->p[10] = (char *)arg + (int)arg->p[10];
        arg->p[11] = (char *)arg + (int)arg->p[11];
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
    D_800B80EC = v;

    v = *(int *)p;
    p += 4;
    D_800B817C = p;
    p = t->p[3];
    D_800B8338 = v;

    v = *(int *)p;
    p += 4;
    D_800B8208 = (int)p;
    p = t->p[4];
    D_800B8408 = v;

    v = *(int *)p;
    p += 4;
    D_800B8214 = p;
    p = t->p[5];
    D_800B840C = v;

    v = *(int *)p;
    p += 4;
    D_800B8138 = (AiAcSpec *)p;
    p = t->p[6];
    D_800B82B4 = v;

    v = *(int *)p;
    p += 4;
    mnv_nodes = (int)p;
    p = t->p[7];
    D_800B8024 = v;

    v = *(int *)p;
    p += 4;
    ai_script_nodes = (int)p;
    p = t->p[8];
    D_800B80A8 = v;

    v = *(int *)p;
    p += 4;
    D_800B8004 = v;
    evt_table = p;

    p = t->p[9];
    flt_mission_info = (unsigned char *)p;

    p = t->p[10];
    v = *(int *)p;
    p += 4;
    flt_map_obj_kinds = p;
    p = t->p[11];
    D_800B805C = v;

    v = *(int *)p;
    p += 4;
    flt_map_obj_places = p;
    D_800B8050 = v;

    return v;
}

/* Builds the D_800B8050 0x48-byte records at map_objs from the 12-byte
   entries at flt_map_obj_places and their rows of the flt_map_obj_kinds table, through
   map_obj_init. An entry whose halfword at +10 is nonzero is tied to object
   D_800BC790[n]: its offset is taken relative to that object. */
void flt_init_map_objs(void)
{
    V16 tmp = { 0, 0, 0, 0 };
    int arg[4];
    int res[4];
    int pad[22]; /* FAKE(pad): frame size */
    unsigned int i;
    int ctrl;
    int t1;
    short v;
    unsigned char flags;
    MapObjPlace *in;
    MapObj *out;
    MapObjKind *t;
    Actor *s0;

    out = (MapObj *)map_objs;
    in = (MapObjPlace *)flt_map_obj_places;

    for (i = 0; i < (unsigned int)D_800B8050; i++, in++, out++) {
        t = (MapObjKind *)(flt_map_obj_kinds + in->kind * 12);
        flags = in->flags;
        ctrl = 0x400;
        if (flags & 1) ctrl = 0x50000400;
        if (flags & 2) ctrl |= 0x30000000;
        if (flags & 4) ctrl |= 0x01000000;
        t1 = t->f0;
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
                int a = t->h30, b = t->h32;
                out->h30 = a;
                out->h32 = b;
            }
            out->h34 = 0;
        } else {
            map_obj_init((char *)out, ctrl | (v & 0xFF),
                0, 0, 0, 0, 0, t1, t->size_x, t->size_z, t->height);
            out->h30 = 0;
            out->h32 = 0;
            out->h34 = 0;
            s0 = (Actor *)D_800BC790[in->parent];
            s0->map_obj = i;
            s0->map_obj_kind = in->kind;
            s0->map_ofs_x = in->x << 11;
            s0->map_ofs_y = in->y << 11;
            s0->map_ofs_z = in->z << 11;
            arg[0] = t->h30;
            arg[1] = t->h32;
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
        int *t = D_800BC790[p->b1];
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

/* Resets tgt_records record i: no target, no pursuer, grade 4. */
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
    *(V16 *)&p->goal_pitch = a;
    *(V16 *)&p->goal_dx = a;

    p->set_speed = 0x18000;
    p->hold_count = 0;
    p->map_obj = -1;
    p->map_obj_kind = 0;

    *(V16 *)&p->map_ofs_x = a;
}

/* The aircraft part of obj_init_placed (flag bit 0): the class byte (+0x8B)
   from the type record D_800B8138[q[0x10]], its speed and the point q[0xA]
   through flt_get_point. */
void obj_init_aircraft(Actor *p, Placement *q) {
    AiAcSpec *e;
    char *f;

    p->weapon = q->weapon;
    p->spec = q->spec;
    e = D_800B8138 + q->spec;
    f = (char *)D_800B8208 + q->weapon * 0x1C;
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
    p->reload = *(unsigned short *)(f + 0x12);
    flt_get_point(q->fA, &p->home_pos[0], &p->m.rot.pitch);
}

/* The surface part of obj_init_placed (flag bit 1): the type q->weapon (0xFF
   none) and its word from D_800B8214, speeds and the velocity cleared. */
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
        S36 *e = (S36 *)D_800B8214 + b;
        p->reload = e->f[7];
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
        obj_place_relative(D_800BC790[p->parent] + 0x24 / 4, &p->m.vel.vx, &p->m.path.pitch, &p->m.pos.vx);
    } else {
        flt_get_point(((Placement *)q)->point, &p->m.pos.vx, &p->m.rot.pitch);
        p->m.path = p->m.rot;
        obj_velocity_from_angles(&p->m.pos.vx);
    }
    p->model = ((Placement *)q)->model;
    if (((Placement *)q)->fB != 0xFF) {
        p->f4 = ((Placement *)q)->fB;
    } else {
        p->f4 = 0;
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
   its word 0x20 to 0..2 into D_800B8398 and sets D_800B8590 from it,
   initialises the entries of D_800BC790, flags the ones the selection in
   game_state names, sets the per-mission words D_800BC890..D_800BC8D0 by
   D_800B8690, then passes a nine-word block (two words from tables indexed
   by D_800B8690) to cdq_set_stream_list and calls cdq_stream_ctl. France
   and Germany number the radio messages differently (see hud_msg_post). */
void flt_init_mission(void)
{
    int i;
    int s6;
    Placement *s3;
    PS *s4;
    int *p;
    int v;

    s6 = D_800B8690;
    game_state->ok = 1;
    for (i = 0; i < 0x40; i++) {
        game_state->killers[i] = 0xFF;
    }
    for (i = 0; (unsigned)i < 0x800; i++) {
        game_state->log[i] = 0xFF;
    }
    D_800B82B8 = 0x400;
    tgt_flyby_obj = 0;
    game_state->end_hp = 0;
    game_state->end_time = 0;
    game_state->events = 0;
    D_800B8398 = game_state->level;
    if (D_800B8398 < 0) {
        D_800B8398 = 0;
    }
    if (D_800B8398 > 2) {
        D_800B8398 = 2;
    }
    D_800B8550 = 0;
    switch (D_800B8398) {
    case 0:
        D_800B8590 = 0xDEA8;
        break;
    case 1:
        D_800B8590 = 0x7530;
        break;
    case 2:
        D_800B8590 = 0x4E20;
        break;
    }
    flt_mission_block = (int)D_800BC100[0];
    flt_link_mission(D_800BC100[0]);
    s3 = flt_placements;
    tgt_records = (TgtRecord *)sys_heap_alloc((flt_placement_count + 2) * sizeof(TgtRecord));
    s4 = plr_actor;
    mat_identity(s4->imat.f, (short *)&s4->mat);
    s4->flags = 0x10741;
    s4->plr_dist = 0;
    s4->f14 = 0;
    s4->target = -1;
    flt_get_point(s3->point, &s4->m.pos.vx, &s4->m.rot.pitch);
    tgt_clear_record(0);
    game_state->killers[0] = 0x80;
    for (i = 2, s3++; i < flt_placement_count + 1; i++, s3++) {
        int *p = D_800BC790[i];
        obj_reset(p);
        obj_init_placed((Actor *)p, s3, i);
        game_state->killers[i - 1] = 0x80;
    }
    {
        int *q = D_800BC790[1];
        q[0] = 0;
        q[5] = 0;
        q[3] = 0;
        q[7] = 0;
        q[8] = -1;
    }
    tgt_clear_record(1);
    flt_init_map_objs();
    tgt_attacker_max = flt_mission_info[0x49];
    D_800B7D70 = flt_mission_info[0x4A];
    D_800B8010 = flt_mission_info[0x4B];
    D_800B8088 = flt_mission_info[0x4C];
    D_800B809C = 1;
    {
    int *t = &s4->model;
    v = *t;
    }
    if (v == 9 || v == 14 || v == 15 || v == 23) {
        s4->flags |= 0x20;
    }
    D_800B86DC = -1;
    if (flt_mission_info[0x42] != 0) {
        for (i = 0; i < flt_mission_info[0x42]; i++) {
            int *p = D_800BC790[flt_mission_info[0x43] + i];
            if (i != game_state->wingman_order) {
                ((Actor *)p)->flags &= ~0x100;
            } else {
                GameState *q;
                int t = D_800B8264;
                ((char *)p)[0x88] = 2;
                ((Actor *)p)->flags |= 0x300;
                ((Actor *)p)->f4 = t;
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
                D_800B86DC = flt_mission_info[0x43] + i;
            }
        }
    }
    D_800B86FC = -1;
    if (flt_mission_info[0x44] != 0) {
        for (i = 0; i < flt_mission_info[0x44]; i++) {
            int *p = D_800BC790[flt_mission_info[0x45] + i];
            if (i != game_state->aces_down) {
                ((Actor *)p)->flags &= ~0x100;
            } else {
                ((char *)p)[0x88] = 2;
                ((Actor *)p)->flags |= 0x300;
                D_800B86FC = flt_mission_info[0x45] + i;
            }
        }
    }
    for (i = 16; i >= 0; i--) {
        (D_800BC8D0 - 16)[i] = 0;
    }
    switch (s6) {
    case 9:
        D_800BC8C4[0] = USA_JPN(USA_FRG(0x48, 0x44), 0x44);
        D_800BC8C8[0] = 3;
        D_800BC8C0[0] = USA_JPN(USA_FRG(0x4B, 0x46), 0x46);
        D_800BC8BC[0] = USA_JPN(USA_FRG(0x4D, 0x48), 0x48);
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 12:
        D_800BC8C4[0] = USA_JPN(USA_FRA_GER(0x3D, 0x3C, 0x3B), 0x3C);
        D_800BC8C8[0] = 4;
        break;
    case 13:
        D_800BC8C4[0] = USA_JPN(USA_FRA_GER(0x3E, 0x3D, 0x3C), 0x3D);
        D_800BC8C8[0] = 1;
        {
        int k = rand() / 1024 % 32 & 7;
        ((short *)D_800BC790[2 + k])[0x4B] = k;
        }
        break;
    case 17:
        D_800BC8C4[0] = USA_JPN(USA_FRG(0x40, 0x3E), 0x3F);
        D_800BC8C8[0] = 4;
        break;
    case 22:
        D_800BC8C4[0] = USA_JPN(USA_FRG(0x51, 0x4B), 0x4B);
        D_800BC8C8[0] = 2;
        D_800BC8C0[0] = USA_JPN(USA_FRG(0x54, 0x4E), 0x4E);
        D_800BC8BC[0] = USA_JPN(USA_FRG(0x57, 0x51), 0x51);
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 25:
        D_800BC790[2][0] |= 4;
        break;
    case 27:
        D_800BC8C4[0] = USA_JPN(USA_FRG(0x5F, 0x59), 0x59);
        D_800BC8C8[0] = 4;
        D_800BC8C0[0] = USA_JPN(USA_FRG(0x62, 0x5C), 0x5C);
        D_800BC8BC[0] = USA_JPN(USA_FRG(0x65, 0x5F), 0x5F);
        D_800BC8CC[0] = 0xC;
        D_800BC8D0[0] = 0xD;
        break;
    case 31:
        D_800BC8BC[0] = USA_JPN(USA_FRA_GER(0x6F, 0x66, 0x69), 0x68);
        break;
    case 32:
        {
        int *q = D_800BC790[2];
        D_800BC8C4[0] = USA_JPN(USA_FRG(0x68, 0x62), 0x62);
        D_800BC8C8[0] = 1;
        D_800BC8D0[0] = 0xE;
        q[13] = 0x3FF;
        ((char *)q)[0x8A] = 9;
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
        D_800BC8C8[0] = 1;
        D_800BC8D0[0] = 0xF;
        D_800BC8BC[0] = USA_JPN_JPN1(USA_FRA_GER(0x78, 0x6F, 0x74), 0x68, 0x70);
        for (i = 3; i < 8; i++) {
            *D_800BC790[i] |= 0x200000;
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
    if (D_800B8690 != 0x21) {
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
