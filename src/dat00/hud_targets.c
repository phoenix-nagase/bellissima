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

/* Used by this file alone; defined in another (a common in commons.c). */
/* ALIAS: cam_obj's m.pos.vz under its own symbol, for the accesses that only
   match that way (cam.h has the fields other units name too) */
PART_NAME(int, cam_obj_pos_z, &cam_obj.m.pos.vz);
/* ALIAS: words 3 to 9 of hud_msg4_frames under their own symbols, as
   hud_update_alerts and hud_update_targets name them */
PART_NAME(int, hud_seek_frames, &hud_msg4_frames[3]);
PART_NAME(int, hud_seek_msg_target, &hud_msg4_frames[4]);
PART_NAME(int, hud_call_bits, &hud_msg4_frames[5]);
PART_NAME(int, hud_call_timer, &hud_msg4_frames[6]);
PART_NAME(int, hud_msg7_frames, &hud_msg4_frames[7]);
PART_NAME(int, hud_msg8_frames, &hud_msg4_frames[8]);
PART_NAME(int, hud_msg9_frames, &hud_msg4_frames[9]);

/* hud_targets's .data, 0x800AB200-0x800AB3F4. */
/* The name tag beside a marker, by the target's icon: 84 pairs of
   (u | v << 8, width) on the HUD page, 6 texels high. In order they read
   A4, F4, KFC7, A6, F16, X29, A10, MiG29, F14, F117A, RM01, EF2000, F/A18E,
   Su35, YF23A, F22, MiG21, SF35, Su25, TNDF3, MiG31, SF39, F15S, XFA27,
   B52B, A7, SF37, Mr2000, JF2A, F15E, F20, XF3, AV8, YAK141, F/A18D, SR71,
   Su37, ADF01, B1, B2, B52, XB70, XB10, B10, E767, C5, C17, C130, AH64,
   RAH66, MiL24, CH47, STORAGE, OIL TANK, HANGAR, GAS TANK, TANKER, GRND,
   VEHICLE, HIGHWAY, TOWER, SILO, GUN, BRIDGE, CRANE, TANK, BASE, DUCT, SLBM,
   DOCK YARD, SHIP, EXHAUST, POW.PLANT, HQ, LAB, FORTRESS, MSSL, SUBMARINE,
   CARRIER, RADARSITE, OIL FIELD, TRANSPORT, WARSHIP, CONTAINER. */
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
/* The second tag, by the marker's type, as hud_icon_tex_tbl: none, FRND,
   NUR, N.TGT, TGT, then GOOSE, HANGMEN, TALLMAN, JIAN,
   F.F.F., Z.O.E., D.R.2000, M.SPHERE, MAX, D.COWBOY, RICOCHET, DAO, XIAO,
   SUPERFLY, STALKER, RAZORBACK. */
u16 hud_label_tex_tbl[42] = {
    0, 0, 0x4774, 0x0012, 0x7D62, 0x0010, 0x6B68, 0x0016,
    0x6B5A, 0x000E, 0x4174, 0x0018, 0x4712, 0x0022, 0x4D12, 0x0024,
    0x4D58, 0x0014, 0x4D6E, 0x0012, 0x4D80, 0x0014, 0x5336, 0x0022,
    0x5912, 0x0026, 0x597E, 0x0010, 0x5F12, 0x0026, 0x5F38, 0x0028,
    0x5F74, 0x0010, 0x6562, 0x0014, 0x6B32, 0x0028, 0x713E, 0x0024,
    0x7712, 0x002C,
};
int hud_targets_zero_trans_matrix[8] = { 0x1000, 0, 0x1000, 0, 0x1000 };
short hud_arrow_shape[18] = {
    -8, -9, 0, -15, 8, -9, -8, -2,
    0, -8, 8, -2, -8, 5, 0, -1,
    8, 5,
};
short hud_ring_ptr_shape[6] = { -5, -8, 0, 0, 5, -8 };

/* The message hud_update_targets posts for each of the seven warning bits. */
const HudWarnMsgs hud_warn_msg_ids = { { 0x1A, 0x1B, 0x18, 0x19, 0x17, 0x1C, 0x1D } };

/* hud_targets's .sbss, 0x800B79D0-0x800B79F8: its statics, in this order. */
static struct {
    short x, y;
} hud_seeker; /* the seeker's offset */
static int hud_target_lost_timer;
static int hud_target;
static int hud_lock_target;
static HudMarkerPrims *hud_marker_prims[2]; /* one per display buffer */
static int hud_lock_timer;
static int hud_seek_tone;
static int hud_seek_tone_prev;
static int hud_seek_tone_timer;

/* hud_targets's .sdata, 0x800B70F8-0x800B7100. */
HudTargetNode *hud_target_nodes = SCRATCH->hud.nodes;
HudMarker *hud_markers = SCRATCH->markers;

/* Allocates the two 0x5F0-byte display blocks (hud_marker_prims) and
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

    hud_seeker.x = 0;
    hud_seeker.y = 0;
    hud_target_lost_timer = 0;
    hud_lock_target = -1;
    hud_target = -1;
    hud_seek_tone = 0;
    hud_seek_tone_prev = 0;
    hud_seek_tone_timer = 0;

    hud_marker_prims[0] = (HudMarkerPrims *)sys_heap_alloc(0xBE0);
    hud_marker_prims[1] = hud_marker_prims[0] + 1;

    for (i = 0; i < 2; i++) {
        sp = hud_marker_prims[i];

        s = &sp->seeker[0];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->u0 = 0xCA;
        s->v0 = 0;
        s->w = 0xF;
        s->h = 0xF;

        s = &sp->seeker[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->u0 = 0xA6;
        s->v0 = 0x32;
        s->w = 0xF;
        s->h = 0xF;

        for (j = 0; j < 14; j++) {
            s = &sp->marker[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0xF;
            s->h = 0xF;

            s = &sp->icon[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;

            s = &sp->label[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 0;
            s->h = 6;
        }

        for (j = 0; j < 4; j++) {
            s = &sp->range[j];
            SetSprt(s);
            SetSemiTrans(s, 1);
            s->r0 = 0x40;
            s->g0 = 0x40;
            s->b0 = 0x40;
            s->u0 = 0;
            s->v0 = 0;
            s->w = 4;
            s->h = 6;
            if (j != 0) {
                CatPrim((int *)(s - 1), (void *)s);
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
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x22;
        s->w = 0x23;
        s->h = 6;

        s = &sp->msg[1];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x29;
        s->w = 0x1A;
        s->h = 6;

        s = &sp->msg[2];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
        s->u0 = 0xCC;
        s->v0 = 0x30;
        s->w = 0x23;
        s->h = 6;

        s = &sp->msg[3];
        SetSprt(s);
        SetSemiTrans(s, 1);
        s->r0 = 0x40;
        s->g0 = 0x40;
        s->b0 = 0x40;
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
            line->r0 = c1;
            line->g0 = c2;
            line->b0 = c1;
            CatPrim((int *)(line - 1), (void *)line);
        }

        line = sp->lock[1];
        for (j = 0; j < 8; j++, line++) {
            int c2 = 0xC0 >> (j / 2);
            SetLineF3(line);
            SetSemiTrans(line, 1);
            line->r0 = c2;
            line->g0 = 0;
            line->b0 = 0;
            CatPrim((int *)(line - 1), (void *)line);
        }
    }

    hud_lock_timer = 0x14;
}

/* Steps the counter hud_lock_timer down (unless sys_paused holds it) and, while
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

    /* PERFRAME(timer): hud_lock_timer: the lock marks close in over 0x14
       frames, counted down while not paused. */
    n = hud_lock_timer - 1;
    if (n < 0)
        return 1;

    if (sys_paused == 0)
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
   a1[2] about a point above the hud_center_x/hud_center_y centre, unless the
   scaled position in a1 is within a box around the centre. The box, 0x8D
   by 0x5B of the bearing times 0.618, ends about 7 angle units inside the
   screen's sides (where hud_update_targets' 0x91 falls) and about 14 rows
   inside its top and bottom, so a target just inside the edges of
   hud_update_targets' window has both its box and the arrow. Triangle k is
   left out while bit k of 1 << ((sys_frame_count >> 2) & 3) is set (the phase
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
    t3 = hud_center_x - ((x * sin) >> 12);
    t2 = hud_center_y + ((x * cos) >> 12);

    src = hud_arrow_shape;
    dst = out;
    for (x = 0; x < 9; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t3 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t2 + (((ax * sin) + (ay * cos)) >> 12);
    }

    if (a1[4] > 0)
        /* PERFRAME(every): the arrow's pieces light in turn, one every 4
           steps of the mode's count. */
        x = 1 << ((3 - (sys_frame_count >> 2)) & 3);
    else
        x = 1 << ((sys_frame_count >> 2) & 3);

    *(unsigned int *)&obj->arrow[0].r0 = hud_color | 0x22000000;
    *(unsigned int *)&obj->arrow[0].x0 = *(unsigned int *)&out[0];
    *(unsigned int *)&obj->arrow[0].x1 = *(unsigned int *)&out[2];
    *(unsigned int *)&obj->arrow[0].x2 = *(unsigned int *)&out[4];
    p = (P_TAG *)&obj->arrow[0];
    if (!(x & 1))
        addPrim(hud_ot, p);

    *(unsigned int *)&obj->arrow[1].r0 = hud_color | 0x22000000;
    *(unsigned int *)&obj->arrow[1].x0 = *(unsigned int *)&out[6];
    *(unsigned int *)&obj->arrow[1].x1 = *(unsigned int *)&out[8];
    *(unsigned int *)&obj->arrow[1].x2 = *(unsigned int *)&out[10];
    p = (P_TAG *)&obj->arrow[1];
    if (!(x & 2))
        addPrim(hud_ot, p);

    *(unsigned int *)&obj->arrow[2].r0 = hud_color | 0x22000000;
    *(unsigned int *)&obj->arrow[2].x0 = *(unsigned int *)&out[12];
    *(unsigned int *)&obj->arrow[2].x1 = *(unsigned int *)&out[14];
    *(unsigned int *)&obj->arrow[2].x2 = *(unsigned int *)&out[16];
    p = (P_TAG *)&obj->arrow[2];
    if (!(x & 4))
        addPrim(hud_ot, p);
}

/* Draws one flat triangle from the three points of hud_ring_ptr_shape, turned to
   angle a0 + 0x800 on the ring of radius f50 + 1 around the HUD centre
   (hud_center_x, hud_center_y). hud_update_targets passes hdg_diff of the player's
   tgt_records record: the attitude difference to the target, not a bearing.
   tgt_update_player computed it at the end of the last frame's hud_update.
   While the HUD draws, hud_update has cleared the player's target
   (tgt_clear_player_target; tgt_records->target is -1) and sets it after
   hud_update_targets returns, so this function's target is hud_target and
   hdg_diff is of the one chosen the frame before. */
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
    t2 = hud_center_x - ((x * sin) >> 12);
    t1 = hud_center_y + ((x * cos) >> 12);

    dst = out;
    src = hud_ring_ptr_shape;
    for (x = 0; x < 3; x++, src += 2, dst += 2) {
        int ax = src[0];
        int ay = src[1];

        dst[0] = t2 + (((ax * cos) - (ay * sin)) >> 12);
        dst[1] = t1 + (((ax * sin) + (ay * cos)) >> 12);
    }

    *(unsigned int *)&obj->ring_ptr.r0 = hud_color | 0x4A000000;
    *(unsigned int *)&obj->ring_ptr.x0 = *(unsigned int *)&out[0];
    *(unsigned int *)&obj->ring_ptr.x1 = *(unsigned int *)&out[2];
    *(unsigned int *)&obj->ring_ptr.x2 = *(unsigned int *)&out[4];

    addPrim(hud_ot, &obj->ring_ptr);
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
   hud_seeker pair (the seeker's circle advances once for each frame
   drawn, here, and not in the game's update), returns 1 when the offset is within a3 / 16 + 1 on
   both axes, and links a sprite at the clamped position. */
int hud_draw_seeker(int a0, int *a1, intptr_t a2, int a3, int arg5)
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
    v[0] = p0 - hud_seeker.x / 16;
    v[1] = p1 - hud_seeker.y / 16;
    vec_scale_major(q, q + 4, a3);
    /* PERFRAME(step): the seeker moves toward the target by a3 (the
       weapon's f78, in 16ths of a pixel) each frame drawn while not paused,
       and locks when it arrives: the time a lock takes. It runs from the
       HUD, so per frame drawn, not per game step (the same on the console).
       The lock it ends in is the player's target (plr_actor->target, set
       at the end of the HUD's target pass), which the other aircraft read
       in the game's step: a port that draws more often than it steps
       locks faster in real time unless this is counted in steps. */
    if (sys_paused != 1) {
        hud_seeker.x = (unsigned short)hud_seeker.x + (unsigned short)v[4];
        hud_seeker.y = (unsigned short)hud_seeker.y + (unsigned short)v[5];
    }
    if (hud_seeker.x < -0x6E0)
        hud_seeker.x = -0x6E0;
    if (hud_seeker.x >= 0x6E1)
        hud_seeker.x = 0x6E0;
    if (hud_seeker.y < -0x5A0)
        hud_seeker.y = -0x5A0;
    if (hud_seeker.y >= 0x5A1)
        hud_seeker.y = 0x5A0;
    v[4] = (unsigned short)hud_center_x + hud_seeker.x / 16 - 7;
    v[5] = (unsigned short)hud_center_y + hud_seeker.y / 16 - 7;
    if (abs(v[0]) < a3 / 16 + 1 && abs(v[1]) < a3 / 16 + 1)
        s1 = 1;
    if ((hud_data->flags & 2) && (cam_mode == 1 || cam_mode == 5)) {
        base = hud_marker_prims[disp_buf];
        if (arg5 != 0)
            p = &base->seeker[0];
        else
            p = &base->seeker[1];
        *(u32 *)&p->x0 = *(u32 *)&v[4];
        p->clut = hud_clut;
        addPrim(hud_ot, p);
    }
    hud_seek_tone = 3;
    return s1;
}

/* Links one marker sprite per record of r (hud_markers), its texture chosen
   by the selected (1), locked (2) and other flag bits, with the lock-on
   corner marks (hud_draw_lock_marks), a four-digit range readout for the
   selected target, an icon and a type label coloured by type. The boxes sit
   at hud_update_targets' projection (the camera's whole angles, not
   cam_obj.mat as the scene), so they step against their targets. */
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
                    if (sys_paused == 0 && hud_lock_timer != 0)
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
                    if (sys_paused == 0 && hud_lock_timer != 0)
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

        code |= hud_clut << 16;
        *(u32 *)&s->x0 = *(u32 *)&r->x;
        *(u32 *)&s->u0 = code;
        /* PERFRAME(every): a marker of this kind shows on odd steps only. */
        if ((r->flags & 3) != 2 || (sys_frame_count & 1))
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
                hi = hud_clut << 16;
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
            code |= hud_clut << 16;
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
                    /* PERFRAME(every): the colour swings 14 a step by the
                       mode's step count. */
                    c = sys_frame_count * 14;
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
                    s->clut = hud_clut;
                    break;
                }
            }
            s->r0 = c;
            s->g0 = c;
            s->b0 = c;
            addPrim(hud_ot, s);
        }
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

/* FAKE(expr): obj_table[i] as a shifted integer sum in hud_update_targets, so
   no table-address register is shared with its obj_table[0] reads (frame
   size). The shift is a pointer's size only on the console. */
#ifdef PSX_BUILD
#define OBJ_SUM(i) (*(int **)((intptr_t)obj_table + ((i) << 2)))
#else
#define OBJ_SUM(i) ((int *)obj_table[i])
#endif

/* Builds the list of on-screen targets sorted by distance, picks or cycles
   the selected target (mode 1 next, 2 previous), fills the HUD marker
   records, runs the lock-on test and the related voice and tone cues.
   Returns the selected object index.
   A target is on the screen by its own projection, not the scene's: the
   rotation from the camera's angles negated (gte_matrix_yxz), no
   translation, and the target's place less the camera's in half units
   (>> 11; in two-unit steps when over 0x7FFF away) through RotTransPers.
   It counts when ahead and within 0x91 pixels of the screen's middle
   across and 0x69 up or down (145 of 160 and 105 of 120: all but 15
   pixels at each edge of the 320 by 240 screen); its marker's corner is
   that pixel less 7 each way. The matrix is built from the camera's whole angles, a step of
   which is 0.59 px at H = 384, while the scene uses cam_obj.mat, so the
   boxes (hud_draw_markers) step against their targets even before the
   pixel rounding. The two matrices can differ by up to about 1.9 px.

   The player's target (hud_target, this file's static) changes without a
   press (mode 0) in three ways only; mission events, the wingman and the AI
   only read it, through tgt_records->target, which hud_update clears and
   sets from hud_target each frame (tgt_clear_player_target,
   tgt_set_player_target).
   Gone: the target fails (f & 0x1D0) == 0x1D0, has no 0x60000 side bit, or
   has hp <= 0 (death clears 0x890 in ai_air.c; ai_sink_step clears 0x100);
   it is dropped at once, with the lock and the seeker.
   Lost: still valid but not in the on-screen list while an enemy (0x20040)
   is. The list excludes targets behind, outside 0x91 by 0x69 pixels of the
   middle, past 0x88B8 away, or with flag 0x20 and past tgt_detect_range.
   After 0x1F frames of this it is dropped. hud_target_lost_timer counts
   only while not paused and an enemy is on screen, and is reset only by a
   frame with the target on screen.
   Picked: with no target and an enemy (0x20040) on screen, mode is forced
   to 1, taking the head's next node: the nearest on-screen target with 0x10
   by plr_dist (possibly a third-side target).
   Presses: with nothing on screen, next (mode 1) takes best, the nearest
   off-screen enemy with 0x10 and 0x40 not hidden, or -1; mode 2 then does
   nothing. With no target a press does nothing. Losing the seeker cone
   (0xF0) or range drops hud_lock_target only. */
int hud_update_targets(int mode, int *outIdx, int *outFlag)
{
    short ang[4];
    int pad20[4];  /* FAKE(pad): frame size; retail leaves sp+0x20..0x2F unused */
    int mat[8];
    HudTargetProj a;
    HudTargetProj b;
    short sv[4];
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
    /* FAKE(expr): stores to plain objects (MEMBER_VAL); as member stores they let the hud_seek_tone store sink below them */
    MEMBER_VAL(sel, HudTargetNode, prev) = sel;
    MEMBER_VAL(sel, HudTargetNode, next) = sel;
    MEMBER_VAL(sel, HudTargetNode, key) = 0;
    MEMBER_VAL(sel, HudTargetNode, idx) = -1;
    ang[2] = -cam_obj.m.rot.roll;
    ang[0] = -cam_obj.m.rot.pitch;
    ang[1] = -cam_obj.m.rot.yaw;
    gte_matrix_yxz(ang, (Blk32 *)mat);
    SetRotMatrix((MATRIX *)mat);
    nd = sel + 1;
    SetTransMatrix((MATRIX *)hud_targets_zero_trans_matrix);

    for (i = 2; i < flt_placement_count + 1; i++) {
        int f;
        int d;
        int rr;
        if (n + nOther >= 0xE)
            break;
        o = (int *)obj_table[i];
        f = o[0];
        if ((f & 0x180) != 0x180)
            continue;
        if (o[6] <= 0)
            continue;
        if ((f & 0x10020) == 0x20 && o[3] > tgt_detect_range)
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
        z = (o[11] - cam_obj_pos_z[0]) >> 11;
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
        if (RotTransPers((SVECTOR *)sv, (int *)sxy, (long *)&pf[0], (long *)&pf[1]) <= 0)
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
            /* A slip in the original: s is the last pick's distance, not
               (ex, ey)'s, and min2 is 0 after the first, so best2 is the
               first enemy on the screen in table order, not the one
               nearest the middle (hud_target_screen_dist). */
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
        int *t = (int *)obj_table[hud_target];
        int f = t[0];
        if ((f & 0x1D0) == 0x1D0 && (f & 0x60000) && t[6] > 0) {
            sel = hud_target_nodes;
            sel->key = t[3];
            sel->idx = hud_target;
            /* PERFRAME(timer): the target is dropped after 0x1F frames (1
               s) of this, counted while not paused. */
            if (lock != 0 && sys_paused == 0)
                hud_target_lost_timer++;
            if (hud_target_lost_timer >= 0x1F) {
                hud_target = -1;
                hud_lock_target = -1;
                hud_seeker.x = 0;
                hud_seeker.y = 0;
                hud_target_lost_timer = 0;
            }
        } else {
            hud_target = -1;
            hud_lock_target = -1;
            hud_seeker.x = 0;
            hud_seeker.y = 0;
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
            hud_seeker.x = 0;
            hud_seeker.y = 0;
        }
    } else if (hud_target >= 0 && hud_target != best && mode == 1) {
        hud_target = best;
        hud_seeker.x = 0;
        hud_seeker.y = 0;
    }
    if (hud_target >= 0)
        side = obj_table[hud_target]->flags & 1;

    out = hud_markers;
    /* FAKE(var): nx reused as the node cursor; its use here keeps nx, not pv, the register read by nx->next in the insertion loop */
    nx = hud_target_nodes + 1;
    for (i = 0; i < n + nOther; i++, out++, nx++) {
        int k = nx->idx;
        int *t = (int *)obj_table[k];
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
        int *pl = (int *)obj_table[0];
        int *t = (int *)obj_table[hud_target];
        int lim;
        int *q;
        if (side != 0)
            lim = hud_data->fA8;
        else
            lim = hud_data->fAC;
        q = OBJ_SUM(hud_target) + 9;
        vec_bearing(&obj_table[0]->m.pos.vx, q, &a);
        if (cam_mode == 1 || cam_mode == 5)
            b = a;
        else
            vec_bearing(&cam_obj.m.pos.vx, q, &b);
        if (side != 0 && (cam_mode == 1 || cam_mode == 5)) {
            int dd = t[3];
            if (dd <= 0xFFFF && (hud_data->flags & 2) && (tgt_records->flags & 1) && (!(t[0] & 0x20) || dd < tgt_detect_range))
                hud_draw_ring_pointer(tgt_records->hdg_diff);
        }
        if (found == 0 && side != 0) {
            int dd = t[3];
            if (dd <= 0xFFFE && (hud_data->flags & 2) && (!(t[0] & 0x20) || dd < tgt_detect_range))
                hud_draw_target_arrow(b.w);
        }
        if (hud_lock_target < 0) {
            int lm = hud_data->seeker_half;
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < lm && abs(a.w[1]) < lm;
            if (ok != 0 && pl[0x138 / 4] != 0 && !(t[0] & 4)) {
                int rng = hud_data->f78; /* FAKE(var): loaded before the fifth argument is stored, which leaves that store for the delay slot */
                if (hud_draw_seeker(hud_target, a.w, (intptr_t)(b.w), rng, side) != 0) {
                    hud_lock_timer = 0x14;
                    hud_lock_target = hud_target;
                }
            } else {
                hud_seeker.x = 0;
                hud_seeker.y = 0;
            }
        } else {
            hud_seeker.x = 0;
            hud_seeker.y = 0;
        }
        if (hud_lock_target >= 0) {
            int ok = a.w[4] >= 0xB && a.w[4] < lim && abs(a.w[0]) < 0xF0 && abs(a.w[1]) < 0xF0;
            if (ok == 0) {
                hud_lock_target = -1;
                hud_seeker.x = 0;
                hud_seeker.y = 0;
            } else {
                r[0] = a.w[1] * 0x26A / 1000;
                r[1] = -a.w[0] * 0x26A / 1000;
                hud_seeker.x = r[0] * 16;
                hud_seeker.y = r[1] * 16;
            }
        }
    } else if (best >= 0 && n == 0 && side2 != 0) {
        int *t = OBJ_SUM(best);
        int *q;
        if (t[3] <= 0xFFFE) {
            q = t + 9;
            vec_bearing(&obj_table[0]->m.pos.vx, q, &a);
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
        /* A slip in the original: i is where the marker loop stopped, not
           alt, so the flag is an unrelated slot's. */
        *outFlag = obj_table[i]->flags & 1;
    }

    if (cam_mode != 2 && (hud_data->flags & 2)) {
        HudMarkerPrims *s = hud_marker_prims[disp_buf];
        if (hud_alert_mask & 0x400) {
            p = &s->msg[1];
            p->clut = 0x7900;
            *(int *)&s->msg[1].x0 = ((hud_center_x + 0x29) & 0xFFFF) | ((hud_center_y + 0x49) << 16);
            addPrim(hud_ot, p);
        } else if (hud_alert_mask & 0x800) {
            p = &s->msg[2];
            p->clut = 0x7900;
            *(int *)&s->msg[2].x0 = ((hud_center_x + 0x29) & 0xFFFF) | ((hud_center_y + 0x49) << 16);
            addPrim(hud_ot, p);
        /* PERFRAME(every): blinks 2 steps on, 2 off. */
        } else if (hud_lock_target >= 0 && (obj_table[hud_lock_target]->flags & 0x20000) && (sys_frame_count & 2)) {
            int c = 0x78C0;
            *(int *)&s->msg[0].x0 = ((hud_center_x + 0x29) & 0xFFFF) | ((hud_center_y + 0x49) << 16);
            p = &s->msg[0];
            if (hud_flags & 0x20000000)
                c = 0x7907;
            s->msg[0].clut = c;
            addPrim(hud_ot, p);
        }
        if (found != 0 && hud_target >= 0) {
            int *t = (int *)obj_table[hud_target];
            if (tgt_range_band(t[3]) < 2 && !(t[0] & 4)) {
                int c;
                p = &s->msg[3];
                *(int *)&s->msg[3].x0 = ((hud_center_x + 0x29) & 0xFFFF) | ((hud_center_y + 0x41) << 16);
                c = 0x7900;
                if (hud_flags & 0x20000000)
                    c = 0x7908;
                s->msg[3].clut = c;
                addPrim(hud_ot, p);
            }
        }
    }

    if (sys_paused == 0) {
        if (hud_seek_tone == 1) {
            if (obj_table[0]->missiles_out == 0) {
                if (*(short *)((char *)obj_table[hud_target] + 0x90) == 3) {
                    if (hud_seek_frames[0] == 5)
                        hud_banner_post(0xB);
                } else {
                    if (hud_seek_frames[0] == 0x14 && hud_seek_msg_target[0] != hud_target) {
                        hud_msg_post(0xB);
                        hud_seek_frames[1] = hud_target; /* FAKE(expr): hud_seek_msg_target[0]; only matches as the word after hud_seek_frames */
                    }
                    if (hud_seek_frames[0] == 0x6E && (obj_table[hud_target]->flags & 1))
                        hud_msg_post(0xC);
                }
            }
            hud_seek_frames[0]++;
        } else {
            hud_seek_frames[0] = 0;
            if (hud_call_timer[0] == 0) {
                if (side != 0 && found == 0 && hud_target >= 0) {
                    int *t = (int *)obj_table[hud_target];
                    int dd = t[3];
                    int bits = 0;
                    if (!(t[0] & 0x20) && dd <= 0xD2EF) {
                        int ra = abs(obj_table[0]->m.rot.roll);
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
                        if (bits != 0 && hud_call_bits[0] != bits) {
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
                            hud_call_bits[0] = bits;
                            /* PERFRAME(timer): 0x32 frames (1.7 s) to the
                               follow-up call. */
                            hud_call_timer[0] = 0x32;
                        }
                    }
                }
            }
            if (hud_call_timer[0] != 0 && --hud_call_timer[0] == 0 && (hud_call_bits[0] & 0x1F)) {
                if (hud_call_bits[0] & 0x20)
                    hud_msg_post(0x1C);
                if (hud_seek_msg_target[1] & 0x40) /* FAKE(expr): hud_call_bits[0]; only matches as the word after hud_seek_msg_target */
                    hud_msg_post(0x1D);
            }
        }
        if (n118 == 0) {
            hud_msg7_frames[0]++;
        } else {
            if (hud_msg7_frames[0] >= 0x1C3)
                hud_msg_post(7);
            hud_msg7_frames[0] = 0;
        }
        if (n120 == 0) {
            hud_msg9_frames[0] = 0;
            hud_msg8_frames[0]++;
        } else {
            if (hud_msg8_frames[0] >= 0x97)
                hud_msg_post(8);
            hud_msg8_frames[0] = 0;
            /* PERFRAME(timer): from step 0x3D (2 s) of the phase. */
            if ((hud_data->event_flags & 2) && flt_phase_time >= 0x3D) {
                hud_banner_post(4);
                hud_data->event_flags &= ~2;
            }
            if (n128 != 0 && abs(tgt_records->hdg_diff) < 0x31C) {
                if (++hud_msg9_frames[0] == 0x5A)
                    hud_msg_post(9);
                if (hud_msg9_frames[0] == 0xD2)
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
            /* PERFRAME(timer): the seeker's tone: on and off on alternate
               frames while seeking, on 2 frames in 5 when nearly locked;
               hud_seek_tone_timer counts frames while not paused; snd_play
               is called while the timer stands, so on the console, paused,
               the tone restarts on every frame drawn. */
            hud_seek_tone_timer = 1;
        if (hud_seek_tone_timer == 1)
            snd_play(0x23, 0x48, 0x48);
        if (hud_seek_tone_timer == 0)
            snd_stop(0x23);
        if (sys_paused == 0) {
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
        if (sys_paused == 0) {
            if (--hud_seek_tone_timer < 0)
                hud_seek_tone_timer = 4;
        }
        break;
    }
    hud_seek_tone_prev = hud_seek_tone;
    if (best2 >= 0)
        hud_target_screen_dist = SquareRoot0(dx * dx + dy * dy);
    else
        hud_target_screen_dist = 0x400;
    return hud_target;
}
