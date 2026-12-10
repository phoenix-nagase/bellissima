#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/inline_c.h"
#include "dat00/structs.h"
#include "dat00/cam.h"
#include "dat00/dbg.h"
#include "dat00/demo.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/font.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern unsigned char map_high_cells[];
extern POLY_FT4 *sky_body_quads[];
/* ? */ /* Two DR_TPAGE set up in sky_init beside the fade and exhaust ones; no reader found. */
extern POLY_FT4 *sky_horizon_quads[];

/* ALIAS: cam_obj's m.pos.vy under its own symbol, for the accesses that only
   match that way (cam.h has the fields other units name too) */
PART_NAME(int, cam_obj_pos_y, &cam_obj.m.pos.vy);

#define MID(k, p, q) \
    m->v[k].vx = (((SVECTOR *)(p))->vx + ((SVECTOR *)(q))->vx) >> 1; \
    m->v[k].vy = (((SVECTOR *)(p))->vy + ((SVECTOR *)(q))->vy) >> 1; \
    m->v[k].vz = (((SVECTOR *)(p))->vz + ((SVECTOR *)(q))->vz) >> 1
#define VIS(f) ((s1 & (f)) != (f) && (s1 & ((f) << 16)) != ((f) << 16) && \
                (s2 & (f)) != (f) && (s2 & ((f) << 16)) != ((f) << 16))

/* FAKE(expr): packet words stored through PrimWords; the same stores as
   setTagLen and *(u_long *)&p->r0 compile to different code in sky_init */
#define PRIM_W(p, o) (((PrimWords *)(p))->w[(o) / 4])

/* flt_main's .data, 0x800AA874-0x800AAA50. */
u32 sky_high_colors[8][4] = {
    { 0x00FF8000, 0, 0x00101010, 0xBBBBBB01 },
    { 0x009D3C21, 0x00E97452, 0x00FFDFA6, 0xC3C5B401 },
    { 0x00110E07, 0x00232726, 0x0026365E, 0x35353F01 },
    { 0x00170802, 0x00182502, 0x002D3424, 0x2D372601 },
    { 0x00AE543B, 0x008E7B63, 0x00C8C8AA, 0xC3C5B401 },
    { 0x009B7C58, 0x00A2A28E, 0x00C3C8C2, 0xB6B4AC01 },
    { 0x00343433, 0x0043463A, 0x003E525A, 0x5A574C01 },
    { 0x00070101, 0x00202310, 0x002C2D24, 0x38332901 },
};
u32 sky_body_colors[6] = { 0x00606060, 0x00202020, 0x00303030, 0x00303030, 0x00303030, 0x00303030 };
u32 sky_body_uv0[6] = { 0x7A014000, 0x7A024000, 0x7A024000, 0x7A014000, 0x7A024000, 0x7A014000 };
int sky_body_sizes[6] = { 0x40, 0x80, 0x10, 0x18, 0x28, 0x40 };
int sky_body_offsets[6] = { 0x60, 0x90, 0xB4, 0xF0, 0x12C, 0x180 };
int plr_ac_flags_tbl[24] = {
    0x20202000, 0x30200000, 0x20200100, 0x20302000, 0x00300100, 0x20200000, 0x32402100, 0x00300100,
    0x00301100, 0x30302100, 0x10300100, 0x10200000, 0x30301100, 0x10302200, 0x30300200, 0x00303100,
    0x30200000, 0x10300000, 0x32402100, 0x20301100, 0x10501200, 0x00200100, 0x10402200, 0x31303200,
};
int mission_flags_tbl[34] = {
    0, 0, 0, 4, 0x000C0807, 0, 0x00809400, 0x00180803,
    1, 4, 4, 0, 4, 0, 0, 0x00080B07,
    0x00AC9C00, 4, 0, 0x00080802, 0, 0, 0x00080803, 0x00018005,
    0x1104, 0x00084807, 0x300, 4, 0x00080807, 5, 0x000C0907, 0x00488806,
    0x000C0807, 1,
};
char flt_str_replay[] = { 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0 }; /* the terminator is the padding that follows on the console */
/* ? */ /* Custom-glyph string printed only while cam_mode is 3; which view that is, is not pinned. */
char flt_cam3_label[12] = {
    0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A,
    0x9B,
};

/* flt_main's uninitialised data: commons, which the linker places. */
/* a 64x64 textured quad per buffer that sky_draw centres in high-altitude mode; what it shows is not pinned */
POLY_FT4 *sky_high_quad;
POLY_F4 *sky_flash_f4;
POLY_G4 *sky_flash_g4;
POLY_G4 *sky_flash_g4_fog;
char *plr_exhaust_tpages[2];
SkyStar *sky_stars;
int flt_clear_b;
int flt_clear_g;
int flt_clear_r;
int flt_stage_model_y_ofs_copy; /* set with flt_stage_model_y_ofs to the same value; nothing reads it */
int col_tile_kind1_end;
int flt_start_pad_type;
int col_tile_kind2_end;
int sky_mid_b;
int sky_mid_g;
int sky_mid_r;
int fog_b;
int fog_g;
POLY_F4 *sky_low_f4;
POLY_G4 *sky_low_g4;
int fog_r;
POLY_F4 *sky_high_f4;
POLY_G4 *sky_high_g4;
int sky_top_b;
int sky_top_g;
POLY_F4 *pause_box;
int sky_top_r;
POLY_G4 *sky_low_g4_fog;
POLY_G4 *sky_high_g4_fog;
/* The storms' timers (sky_draw): they count the frames sky_draw draws, not
   the game's updates. */
int sky_thunder_timer;
int sky_flash_timer;

/* crt0. The first Japanese release links it after the game code. */
#ifndef REGION_JPN
void __main(void) {
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/flt_main", _start); /* HASM: hand-written assembly */
#endif

/* Takes n bytes from the POLY_FT3 packet pointer prim_ft3_next. */
static inline unsigned char *GetPrimFT3(int n)
{
    unsigned char *p = *(unsigned char **)prim_ft3_next;
    *(unsigned char **)prim_ft3_next = p + n;
    return p;
}

/* Draws the record list a (n records of 0x24 bytes) as textured triangles:
   skips faces whose three vertices all share a bit in one of the clip masks
   at w + 0x3C8..0x3D4, culls by the GTE normal clip, takes the farthest
   vertex depth from w and links the packet into the ordering table at
   w + 0x3B8. Record word 8 bit 30 picks the second UV set; faces past depth
   0x780 get a neutral colour and a CLUT chosen by depth. */
void map_draw_tris(MapFaceT *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    int k;
    POLY_FT3 *prim;
    int d;

    for (i = n - 1; i >= 0; i--, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2);
        if (m != 0) {
            if ((w->clip_l & m) == m)
                continue;
            if ((w->clip_r & m) == m)
                continue;
            if ((w->top.mask & m) == m)
                continue;
            if ((w->clip_b & m) == m)
                continue;
        }
        gte_ldsxy3(w->s.map.sxy[i0], w->s.map.sxy[i1], w->s.map.sxy[i2]);
        gte_nclip();
        if (w->s.map.sz[i1] < w->s.map.sz[i0]) m = w->s.map.sz[i0]; else m = w->s.map.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.map.sz[i2])
            m = (u32)w->s.map.sz[i2];
        m >>= 4;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = (POLY_FT3 *)GetPrimFT3(0x20);
        /* FAKE(expr): k is the word index (2 or 5) of the chosen UV set; a->uv[set][j]
           adds a multiply by the set size */
        k = 2;
        if (a->flags & 0x40000000)
            k = 5;
        if (m > 0x780) {
            d = m - 0x780;
            if (d >= 0x100)
                continue;
            *(u_long *)&prim->r0 = 0x24808080;
            *(int *)&prim->u0 = ((int *)a)[k] + ((d << 12) & 0xF0000);
        } else {
            *(u_long *)&prim->r0 = a->col;
            *(int *)&prim->u0 = ((int *)a)[k];
        }
        *(int *)&prim->u1 = ((int *)a)[k + 1];
        *(int *)&prim->u2 = ((int *)a)[k + 2];
        *(int *)&prim->x0 = w->s.map.sxy[i0];
        *(int *)&prim->x1 = w->s.map.sxy[i1];
        *(int *)&prim->x2 = w->s.map.sxy[i2];
        addPrim(w->ot + m, prim);
    }
}

/* Grid-row drawer like map_draw_rows_high with a different cell lookup: the
   row and column are folded into 0..0xFF, the byte at map_cells[row << 8
   | column] picks model map_models[byte] (0 is an empty cell), and models
   may have up to 64 vertices, the first 32 clip-tested. Bit 0x400 of
   flt_mission_flags turns off the small offset applied to the cell position.
   That offset is the earth's curve: the cell's middle, less the camera's
   place, (dx, h, dz), is drawn at (dx - dx/128, h + dist/128, dz - dz/128),
   dist its distance, four times that for a near cell (dist up to 0x1000),
   whose model's vertices are at four times the scale. Each cell is bent as
   a whole, by its middle's distance, so two cells place a corner they
   share a fraction of a pixel apart. The cells' offsets are whole: dx
   and dz count from the camera's place rounded to 4 * 2048 of the
   world's across, h from it rounded to 8192 in height (map_draw), so the
   ground steps by up to a pixel as the camera moves. The vertices are in
   half the middle's units (the translation is twice the rotated middle). */
void map_draw_rows(Scratch3F24 *w, int y, int idx, int h)
{
    int i, j, k, b;
    int n;
    int x, s;
    MapModel *m;
    unsigned char *v;
    unsigned char *a;

    for (; y <= w->s.map.area.box.z1; y++, idx++) {
        i = w->s.map.area.box.x0;
        j = 0;
        for (; i <= w->s.map.area.box.x1; i++, j++) {
            int b = 1 << j;
            if (w->s.map.area.box.rows[idx] & b)
                goto found; /* FAKE(goto): jumps past the re-test below; a break runs it again after the loop (2 words, a reload of the mask) */
        }
        {
            int b = 1 << j;
            if (!(w->s.map.area.box.rows[idx] & b))
                continue;
        }
    found:
        x = w->s.map.area.box.rows[idx];
        for (k = 0x16; k >= 0; k--) {
            if (x & (b = 1 << k))
                break;
        }
        if (k < 0)
            return;
        j = 0;
        i = w->s.map.area.box.x0;
        k = w->s.map.area.box.x1 - i;
        w->view.c.dz = (w->cz - ((y - 0x81) << 12) - 0x800) >> 2;
        if (y < 0)
            w->view.c.row = y & 7;
        else if (y >= 0x100)
            w->view.c.row = (y & 7) + 0xF8;
        else
            w->view.c.row = y;
        for (; j <= k; i++, j++) {
            {
                int x = (w->cx - ((0x80 - i) << 12) + 0x800) >> 2;
                w->view.c.dx = x;
                w->dist = x * x + h * h + w->view.c.dz * w->view.c.dz;
            }
            if (w->dist > 0x120F7800)
                continue;
            w->dist = SquareRoot0(w->dist);
            w->sv[0] = w->view.c.dx;
            w->sv[1] = h;
            w->sv[2] = w->view.c.dz;
            if (!(flt_mission_flags & 0x400)) {
                w->sv[0] = (u16)w->sv[0] - (w->view.c.dx >> 7);
                w->sv[1] = (u16)w->sv[1] + (w->dist >> 7);
                w->sv[2] = (u16)w->sv[2] - (w->view.c.dz >> 7);
            }
            if (w->dist < 0x1001) {
                w->sv[0] = (u16)w->sv[0] << 2;
                w->sv[1] = (u16)w->sv[1] << 2;
                w->sv[2] = (u16)w->sv[2] << 2;
            }
            gte_ldv0(w->sv);
            gte_rtv0();
            gte_stlvnl(w->view.c.v);
            w->s.map.cell_m.t[0] = w->view.c.v[0] << 1;
            w->s.map.cell_m.t[1] = w->view.c.v[1] << 1;
            w->s.map.cell_m.t[2] = w->view.c.v[2] << 1;
            gte_SetTransMatrix(&w->s.map.cell_m);
            if (i < 0)
                w->view.c.col = i & 7;
            else if (i >= 0x100)
                w->view.c.col = (i & 7) + 0xF8;
            else
                w->view.c.col = i;
            s = map_cells[(w->view.c.row << 8) | w->view.c.col];
            if (s == 0)
                continue;
            m = (MapModel *)map_models[s];
            if (m->tag != 0x5907) {
                dbg_error++;
                continue;
            }
            if (m->nvert > 0x40) {
                dbg_error |= 1;
                continue;
            }
            w->top.mask = 0;
            w->clip_b = 0;
            w->clip_l = 0;
            w->clip_r = 0;
            if (w->dist > 0x1000)
                v = (unsigned char *)(m + 1);
            else
                v = (unsigned char *)m + (m->nvert * 8 + 0x10);
            n = m->nvert;
            for (s = 0; s < n;) {
                gte_ldv3c(v + s * 8);
                gte_rtpt();
                s += 3;
                gte_stsxy3c(&w->s.map.sxy[s - 3]);
                gte_stsz3c(&w->s.map.sz[s - 3]);
            }
            for (s = 0; s < n; s++) {
                int x, z;
                if (s >= 0x20)
                    break;
                x = (short)w->s.map.sxy[s];
                if (x < DISP_CLIP_LEFT)
                    w->clip_l |= 1 << s;
                else if (x >= DISP_CLIP_RIGHT)
                    w->clip_r |= 1 << s;
                z = w->s.map.sxy[s] & 0xFFFF0000;
                if (DISP_CLIP_ABOVE(z))
                    w->top.mask |= 1 << s;
                else if (DISP_CLIP_BELOW(z))
                    w->clip_b |= 1 << s;
            }
            if (n < 0x20) {
                s = (1 << n) - 1;
                w->otz.z = s;
                if (w->clip_l == s)
                    continue;
                if (w->clip_r == s)
                    continue;
                if (w->top.mask == s)
                    continue;
                if (w->clip_b == s)
                    continue;
            }
            a = (unsigned char *)m + m->faces;
            if (w->dist > 0x1000) {
                if (m->ntri)
                    map_draw_tris((MapFaceT *)a, m->ntri, w);
                if (m->nquad)
                    map_draw_quads((MapFaceQ *)(a + m->ntri * 0x24), m->nquad, w);
            } else {
                if (m->ntri)
                    map_draw_tris_near((MapFaceT *)a, v, m->ntri, w);
                if (m->nquad)
                    map_draw_quads_near((MapFaceQ *)(a + m->ntri * 0x24), v, m->nquad, w);
            }
        }
    }
}

/* Draws the record list a (n records of 0x2C bytes) as textured
   quadrilaterals: skips faces clipped by the masks at w + 0x3C8..0x3D4, culls
   by the GTE normal clip and takes the farthest vertex depth. Record word 10
   bit 30 picks the second UV set; past depth 0x780 a face of type 4 is handed
   to map_draw_quad_fan, others get a neutral colour and a CLUT chosen by depth.
   Each POLY_FT4 is linked into the ordering table at w + 0x3B8. */
void map_draw_quads(MapFaceQ *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    int k;
    POLY_FT4 *prim;
    int d;

    for (i = n - 1; i >= 0; i--, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = (m >> 24) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20) || ((m >> 24) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2) | (1 << i3);
        if (m != 0) {
            if ((w->clip_l & m) == m)
                continue;
            if ((w->clip_r & m) == m)
                continue;
            if ((w->top.mask & m) == m)
                continue;
            if ((w->clip_b & m) == m)
                continue;
        }
        gte_ldsxy3(w->s.map.sxy[i0], w->s.map.sxy[i1], w->s.map.sxy[i2]);
        gte_nclip();
        if (w->s.map.sz[i1] < w->s.map.sz[i0])
            m = w->s.map.sz[i0];
        else
            m = w->s.map.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.map.sz[i2])
            m = (u32)w->s.map.sz[i2];
        if (m < (u32)w->s.map.sz[i3])
            m = (u32)w->s.map.sz[i3];
        m >>= 4;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = (POLY_FT4 *)prim_ft4_next;
        /* FAKE(expr): k is the word index (2 or 6) of the chosen UV set; a->uv[set][j]
           adds a multiply by the set size */
        k = 2;
        if (a->flags & 0x40000000)
            k = 6;
        if (m > 0x780) {
            if ((a->flags & 0xFF) == 4) {
                w->otz.face = (u32 *)a;
                w->s.map.sub_ot = w->ot + m;
                map_draw_quad_fan(i0, i1, i2, i3);
                continue;
            }
            d = m - 0x780;
            if (d >= 0x100)
                continue;
            *(u_long *)&prim->r0 = 0x2C808080;
            *(int *)&prim->u0 = ((int *)a)[k] + ((d << 12) & 0xF0000);
        } else {
            *(u_long *)&prim->r0 = a->col;
            *(int *)&prim->u0 = ((int *)a)[k];
        }
        *(int *)&prim->u1 = ((int *)a)[k + 1];
        *(int *)&prim->u2 = ((int *)a)[k + 2];
        *(int *)&prim->u3 = ((int *)a)[k + 3];
        *(int *)&prim->x0 = w->s.map.sxy[i0];
        *(int *)&prim->x1 = w->s.map.sxy[i1];
        *(int *)&prim->x2 = w->s.map.sxy[i2];
        *(int *)&prim->x3 = w->s.map.sxy[i3];
        addPrim(w->ot + m, prim);
        prim_ft4_next += 0x28;
    }
}

/* Draws the far terrain quad whose record is at scratchpad 0x3B4 (corners
   a b c d) as four POLY_FT3 around the midpoint of b and c, each with its own
   depth CLUT, linked at the ordering-table entry stored at 0x228. */
void map_draw_quad_fan(int a, int b, int c, int d)
{
    Scratch3F24 *s = FLT_SCRATCH;
    u32 *P;
    u32 *p;

    P = s->otz.face;
    s->s.map.sub[0] = ((s->s.map.sxy[b] + s->s.map.sxy[c]) & 0xFFFEFFFE) >> 1;
    s->s.map.sub_clut = (((P[2] & 0xFEFE) >> 1) + ((P[5] & 0xFEFE) >> 1)) | (P[2] & 0xFFFF0000);
    s->s.map.sub_tpage = P[3] & 0xFFFF0000;
    s->s.map.sub[4] = (s->s.map.sz[a] + s->s.map.sz[b] + s->s.map.sz[c] + s->s.map.sz[d]) >> 2;

    {
        int m, n;
        m = s->s.map.sz[a];
        n = s->s.map.sz[b];
        if (m < n)
            m = n;
        s->s.map.sub_code = m;
        if (s->s.map.sub_code < s->s.map.sub[4])
            s->s.map.sub_code = s->s.map.sub[4];
        if (s->s.map.sub_code <= 0x7800)
            s->s.map.sub_code = 0;
        else
            s->s.map.sub_code = (s->s.map.sub_code >> 4) - 0x780;
    }
    if (s->s.map.sub_code < 0x100) {
        p = (u32 *)prim_ft3_next[0]++;
        p[1] = 0x24808080;
        p[3] = P[2] + ((s->s.map.sub_code << 12) & 0xF0000);
        p[5] = P[3];
        p[7] = s->s.map.sub_clut;
        p[2] = s->s.map.sxy[a];
        p[4] = s->s.map.sxy[b];
        p[6] = s->s.map.sub[0];
        addPrim(s->s.map.sub_ot, p);
    }
    {
        int m, n;
        m = s->s.map.sz[b];
        n = s->s.map.sz[d];
        if (m < n)
            m = n;
        s->s.map.sub_code = m;
        if (s->s.map.sub_code < s->s.map.sub[4])
            s->s.map.sub_code = s->s.map.sub[4];
        if (s->s.map.sub_code <= 0x7800)
            s->s.map.sub_code = 0;
        else
            s->s.map.sub_code = (s->s.map.sub_code >> 4) - 0x780;
    }
    if (s->s.map.sub_code < 0x100) {
        p = (u32 *)prim_ft3_next[0]++;
        p[1] = 0x24808080;
        p[3] = s->s.map.sub_clut | ((s->s.map.sub_code << 12) & 0xF0000);
        p[5] = P[3];
        p[7] = P[5];
        p[2] = s->s.map.sub[0];
        p[4] = s->s.map.sxy[b];
        p[6] = s->s.map.sxy[d];
        addPrim(s->s.map.sub_ot, p);
    }
    {
        int m, n;
        m = s->s.map.sz[d];
        n = s->s.map.sz[c];
        if (m < n)
            m = n;
        s->s.map.sub_code = m;
        if (s->s.map.sub_code < s->s.map.sub[4])
            s->s.map.sub_code = s->s.map.sub[4];
        if (s->s.map.sub_code <= 0x7800)
            s->s.map.sub_code = 0;
        else
            s->s.map.sub_code = (s->s.map.sub_code >> 4) - 0x780;
    }
    if (s->s.map.sub_code < 0x100) {
        p = (u32 *)prim_ft3_next[0]++;
        p[1] = 0x24808080;
        p[3] = s->s.map.sub_clut | ((s->s.map.sub_code << 12) & 0xF0000);
        p[5] = P[5] | s->s.map.sub_tpage;
        p[7] = P[4];
        p[2] = s->s.map.sub[0];
        p[4] = s->s.map.sxy[d];
        p[6] = s->s.map.sxy[c];
        addPrim(s->s.map.sub_ot, p);
    }
    {
        int m, n;
        m = s->s.map.sz[a];
        n = s->s.map.sz[c];
        if (m < n)
            m = n;
        s->s.map.sub_code = m;
        if (s->s.map.sub_code < s->s.map.sub[4])
            s->s.map.sub_code = s->s.map.sub[4];
        if (s->s.map.sub_code <= 0x7800)
            s->s.map.sub_code = 0;
        else
            s->s.map.sub_code = (s->s.map.sub_code >> 4) - 0x780;
    }
    if (s->s.map.sub_code < 0x100) {
        p = (u32 *)prim_ft3_next[0]++;
        p[1] = 0x24808080;
        p[3] = s->s.map.sub_clut | ((s->s.map.sub_code << 12) & 0xF0000);
        p[5] = P[4] | s->s.map.sub_tpage;
        p[7] = P[2];
        p[2] = s->s.map.sub[0];
        p[4] = s->s.map.sxy[c];
        p[6] = s->s.map.sxy[a];
        addPrim(s->s.map.sub_ot, p);
    }
}

/* Quadrilateral twin of map_draw_tris_near for the record list a (n records of
   0x2C bytes, vertex normals in u): a face whose record level (word 10 & 7)
   exceeds w[0x3BC] >> 10 is handed to map_subdiv_quad for subdivision, with
   w + 0x224 pointing at the work block for the levels left; others become a
   POLY_FT4 linked into the ordering table at w + 0x3B8. Record word 10's low
   byte set keeps back-facing faces. */
void map_draw_quads_near(MapFaceQ *a, unsigned char *u, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    POLY_FT4 *prim;

    for (i = n - 1; i >= 0; i--, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = (m >> 24) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20) || ((m >> 24) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2) | (1 << i3);
        if (m != 0) {
            if ((w->clip_l & m) == m)
                continue;
            if ((w->clip_r & m) == m)
                continue;
            if ((w->top.mask & m) == m)
                continue;
            if ((w->clip_b & m) == m)
                continue;
        }
        gte_ldsxy3(w->s.map.sxy[i0], w->s.map.sxy[i1], w->s.map.sxy[i2]);
        gte_nclip();
        if (w->s.map.sz[i1] < w->s.map.sz[i0])
            m = w->s.map.sz[i0];
        else
            m = w->s.map.sz[i1];
        gte_stopz(&w->otz.z);
        if (!(a->flags & 0xFF) && w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.map.sz[i2])
            m = (u32)w->s.map.sz[i2];
        if (m < (u32)w->s.map.sz[i3])
            m = (u32)w->s.map.sz[i3];
        m >>= 6;
        if (m == 0)
            continue;
        if ((a->flags & 7) > (u32)(w->dist >> 10)) {
            w->s.map.sub_ot = w->ot + m;
            w->s.map.sub_code = a->col;
            w->s.map.sub_clut = a->uv[0][0] & 0xFFFF0000;
            w->s.map.sub_tpage = a->uv[0][1] & 0xFFFF0000;
            w->s.map.sub_last = (unsigned char *)(((a->flags & 7) - (w->dist >> 10)) * sizeof(SubQuad) + (intptr_t)w) + (OFFSET_OF(Scratch3F24, s.map.lv) - sizeof(SubQuad));
            map_subdiv_quad(u + i0 * 8, u + i1 * 8, u + i2 * 8, u + i3 * 8,
                          a->uv[0][0], a->uv[0][1], a->uv[0][2], a->uv[0][3], w->s.map.lv);
            continue;
        }
        if (w->otz.z <= 0)
            continue;
        prim = (POLY_FT4 *)prim_ft4_next;
        prim_ft4_next = (char *)(prim + 1);
        *(u_long *)&prim->r0 = a->col;
        *(int *)&prim->u0 = a->uv[0][0];
        *(int *)&prim->u1 = a->uv[0][1];
        *(int *)&prim->u2 = a->uv[0][2];
        *(int *)&prim->u3 = a->uv[0][3];
        *(int *)&prim->x0 = w->s.map.sxy[i0];
        *(int *)&prim->x1 = w->s.map.sxy[i1];
        *(int *)&prim->x2 = w->s.map.sxy[i2];
        *(int *)&prim->x3 = w->s.map.sxy[i3];
        addPrim(w->ot + m, prim);
    }
}

/* Splits the quad a b c d (corners in that order, texture words ta..td)
   into four by edge and centre midpoints written to mv, projects the nine
   points to 0x1F800100, and either recurses into each sub-quad that is not
   wholly off one screen edge (with mv + 0x34 as the next level's buffer) or,
   at the depth whose buffer is the one at 0x1F800224, adds a front-facing
   POLY_FT4 per visible sub-quad at prim_ft4_next. */
void map_subdiv_quad(void *a, void *b, void *c, void *d, u32 ta, u32 tb, u32 tc, u32 td, void *mv)
{
    SubQuad *m = mv;
    Scratch3F24 *s = FLT_SCRATCH;
    u32 *ot = s->s.map.sub_ot;
    int s1, s2;
    int i;
    int ha, hb, hc, hd;

    MID(0, a, b);
    MID(1, a, c);
    MID(2, a, d);
    MID(3, b, d);
    s1 = 0;
    s2 = 0;
    MID(4, c, d);

    gte_ldv3(a, &m->v[0], b);
    gte_rtpt();
    ha = (ta & 0xFEFE) >> 1;
    hb = (tb & 0xFEFE) >> 1;
    m->uv[0] = ha + hb;
    hc = (tc & 0xFEFE) >> 1;
    m->uv[1] = ha + hc;
    gte_stsxy3c(&s->s.map.sub[0]);
    gte_ldv3c(&m->v[1]);
    gte_rtpt();
    hd = (td & 0xFEFE) >> 1;
    m->uv[2] = ha + hd;
    m->uv[3] = hb + hd;
    gte_stsxy3c(&s->s.map.sub[3]);
    gte_ldv3(c, &m->v[4], d);
    gte_rtpt();
    m->uv[4] = hc + hd;
    gte_stsxy3c(&s->s.map.sub[6]);

    for (i = 8; i >= 0; i--) {
        if ((short)s->s.map.sub[i] < DISP_CLIP_LEFT)
            s1 |= 1 << i;
        else if ((short)s->s.map.sub[i] >= DISP_CLIP_RIGHT)
            s1 |= 1 << (i + 16);
        if (DISP_CLIP_ABOVE(s->s.map.sub[i] & 0xFFFF0000))
            s2 |= 1 << i;
        else if (DISP_CLIP_BELOW(s->s.map.sub[i] & 0xFFFF0000))
            s2 |= 1 << (i + 16);
    }

    if ((unsigned char *)m == s->s.map.sub_last) {
        POLY_FT4 *p = (POLY_FT4 *)prim_ft4_next;
        gte_ldsxy3(s->s.map.sub[0], s->s.map.sub[1], s->s.map.sub[3]);
        gte_nclip();
        if (VIS(0x1B)) {
            gte_stopz(&s->otz.z);
            if (s->otz.z > 0) {
                *(u_long *)&p->r0 = s->s.map.sub_code;
                *(u32 *)&p->u0 = ta | s->s.map.sub_clut;
                *(u32 *)&p->u1 = m->uv[0] | s->s.map.sub_tpage;
                *(u32 *)&p->u2 = m->uv[1];
                *(u32 *)&p->u3 = m->uv[2];
                *(u32 *)&p->x0 = s->s.map.sub[0];
                *(u32 *)&p->x1 = s->s.map.sub[1];
                *(u32 *)&p->x2 = s->s.map.sub[3];
                *(u32 *)&p->x3 = s->s.map.sub[4];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s->s.map.sub[1], s->s.map.sub[2], s->s.map.sub[4]);
        gte_nclip();
        if (VIS(0x36)) {
            gte_stopz(&s->otz.z);
            if (s->otz.z > 0) {
                *(u_long *)&p->r0 = s->s.map.sub_code;
                *(u32 *)&p->u0 = m->uv[0] | s->s.map.sub_clut;
                *(u32 *)&p->u1 = tb | s->s.map.sub_tpage;
                *(u32 *)&p->u2 = m->uv[2];
                *(u32 *)&p->u3 = m->uv[3];
                *(u32 *)&p->x0 = s->s.map.sub[1];
                *(u32 *)&p->x1 = s->s.map.sub[2];
                *(u32 *)&p->x2 = s->s.map.sub[4];
                *(u32 *)&p->x3 = s->s.map.sub[5];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s->s.map.sub[3], s->s.map.sub[4], s->s.map.sub[6]);
        gte_nclip();
        if (VIS(0xD8)) {
            gte_stopz(&s->otz.z);
            if (s->otz.z > 0) {
                *(u_long *)&p->r0 = s->s.map.sub_code;
                *(u32 *)&p->u0 = m->uv[1] | s->s.map.sub_clut;
                *(u32 *)&p->u1 = m->uv[2] | s->s.map.sub_tpage;
                *(u32 *)&p->u2 = tc;
                *(u32 *)&p->u3 = m->uv[4];
                *(u32 *)&p->x0 = s->s.map.sub[3];
                *(u32 *)&p->x1 = s->s.map.sub[4];
                *(u32 *)&p->x2 = s->s.map.sub[6];
                *(u32 *)&p->x3 = s->s.map.sub[7];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s->s.map.sub[4], s->s.map.sub[5], s->s.map.sub[7]);
        gte_nclip();
        if (VIS(0x1B0)) {
            gte_stopz(&s->otz.z);
            if (s->otz.z > 0) {
                *(u_long *)&p->r0 = s->s.map.sub_code;
                *(u32 *)&p->u0 = m->uv[2] | s->s.map.sub_clut;
                *(u32 *)&p->u1 = m->uv[3] | s->s.map.sub_tpage;
                *(u32 *)&p->u2 = m->uv[4];
                *(u32 *)&p->u3 = td;
                *(u32 *)&p->x0 = s->s.map.sub[4];
                *(u32 *)&p->x1 = s->s.map.sub[5];
                *(u32 *)&p->x2 = s->s.map.sub[7];
                *(u32 *)&p->x3 = s->s.map.sub[8];
                addPrim(ot, p);
                p++;
            }
        }
        prim_ft4_next = (char *)p;
        return;
    }
    if (VIS(0x1B))
        map_subdiv_quad(a, &m->v[0], &m->v[1], &m->v[2], ta, m->uv[0], m->uv[1], m->uv[2], m + 1);
    if (VIS(0x36))
        map_subdiv_quad(&m->v[0], b, &m->v[2], &m->v[3], m->uv[0], tb, m->uv[2], m->uv[3], m + 1);
    if (VIS(0xD8))
        map_subdiv_quad(&m->v[1], &m->v[2], c, &m->v[4], m->uv[1], m->uv[2], tc, m->uv[4], m + 1);
    if (VIS(0x1B0))
        map_subdiv_quad(&m->v[2], &m->v[3], &m->v[4], d, m->uv[2], m->uv[3], m->uv[4], td, m + 1);
}

/* Draws the record list a (n records of 0x24 bytes, vertex normals in u):
   skips faces clipped by the masks at w + 0x3C8..0x3D4, culls by the GTE
   normal clip unless record byte 0x20 is set, and takes the farthest vertex
   depth. A face whose record level (word 8 & 7) exceeds w[0x3BC] >> 10 is
   handed to map_subdiv_tri for subdivision; others become a POLY_FT3 linked
   into the ordering table at w + 0x3B8. */
void map_draw_tris_near(MapFaceT *a, unsigned char *u, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    POLY_FT3 *prim;

    for (i = n - 1; i >= 0; i--, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2);
        if (m != 0) {
            if ((w->clip_l & m) == m)
                continue;
            if ((w->clip_r & m) == m)
                continue;
            if ((w->top.mask & m) == m)
                continue;
            if ((w->clip_b & m) == m)
                continue;
        }
        gte_ldsxy3(w->s.map.sxy[i0], w->s.map.sxy[i1], w->s.map.sxy[i2]);
        gte_nclip();
        if (w->s.map.sz[i1] < w->s.map.sz[i0])
            m = w->s.map.sz[i0];
        else
            m = w->s.map.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0 && *(unsigned char *)&a->flags == 0) /* low byte set: keep back faces */
            continue;
        if (m < (u32)w->s.map.sz[i2])
            m = (u32)w->s.map.sz[i2];
        m >>= 6;
        if (m == 0)
            continue;
        if ((a->flags & 7) > (u32)(w->dist >> 10)) {
            w->s.map.sub_ot = w->ot + m;
            w->s.map.sub_code = a->col;
            w->s.map.sub_clut = a->uv[0][0] & 0xFFFF0000;
            w->s.map.sub_tpage = a->uv[0][1] & 0xFFFF0000;
            map_subdiv_tri(u + i0 * 8, u + i1 * 8, u + i2 * 8, a->uv[0][0], a->uv[0][1], a->uv[0][2],
                          ((u32)a->flags >> (w->dist >> 10)) & 0xF0F0F0, w->s.map.lv);
            continue;
        }
        if (w->otz.z <= 0)
            continue;
        prim = (POLY_FT3 *)GetPrimFT3(0x20);
        *(u_long *)&prim->r0 = a->col;
        *(int *)&prim->u0 = a->uv[0][0];
        *(int *)&prim->u1 = a->uv[0][1];
        *(int *)&prim->u2 = a->uv[0][2];
        *(int *)&prim->x0 = w->s.map.sxy[i0];
        *(int *)&prim->x1 = w->s.map.sxy[i1];
        *(int *)&prim->x2 = w->s.map.sxy[i2];
        addPrim(w->ot + m, prim);
    }
}

/* Splits the triangle a b c (texture words ta..tc) at its edge midpoints,
   written to mv with their texture coordinates at mv + 0x18, and projects
   the six points to 0x1F800100. At level 0 it instead adds the projected
   triangle as a front-facing POLY_FT3 at prim_ft3_next. Otherwise the number
   of non-zero nibble groups in lvl (0xF0, 0xF000, 0xF00000) picks a split
   into four, three or two sub-triangles; each one not wholly off one
   screen edge recurses with lvl halved and mv + 0x20 as its buffer. */
void map_subdiv_tri(void *a, void *b, void *c, u32 ta, u32 tb, u32 tc, u32 lvl, void *mv)
{
    SubTri *m = mv;
    Scratch3F24 *s = FLT_SCRATCH;
    int s1, s2;
    int i, j;
    int k;
    int ha, hb, hc;

    gte_ldv3(a, b, c);
    gte_rtpt();
    s2 = 0;
    s1 = 0;
    ha = (ta & 0xFEFE) >> 1;
    hb = (tb & 0xFEFE) >> 1;
    m->uv[0] = ha + hb;
    gte_stsxy3c(&s->s.map.sub[0]);
    if (lvl == 0) {
        u32 *p;
        gte_ldsxy3(s->s.map.sub[0], s->s.map.sub[1], s->s.map.sub[2]);
        gte_nclip();
        p = (u32 *)prim_ft3_next[0];
        gte_stopz(&s->otz.z);
        if (s->otz.z <= 0)
            return;
        p[1] = s->s.map.sub_code;
        p[3] = ta | s->s.map.sub_clut;
        p[5] = tb | s->s.map.sub_tpage;
        p[7] = tc;
        p[2] = s->s.map.sub[0];
        p[4] = s->s.map.sub[1];
        p[6] = s->s.map.sub[2];
        p[0] = (p[0] & 0xFF000000) | (*s->s.map.sub_ot & 0xFFFFFF);
        setaddr(s->s.map.sub_ot, p);
        *(unsigned char **)prim_ft3_next += 0x20;
        return;
    }
    MID(0, a, b);
    MID(1, b, c);
    MID(2, a, c);
    gte_ldv3c(m->v);
    gte_rtpt();
    hc = (tc & 0xFEFE) >> 1;
    m->uv[1] = hb + hc;
    m->uv[2] = ha + hc;
    gte_stsxy3c(&s->s.map.sub[3]);

    for (i = 5; i >= 0; i--) {
        if ((short)s->s.map.sub[i] < DISP_CLIP_LEFT)
            s1 |= 1 << i;
        else if ((short)s->s.map.sub[i] >= DISP_CLIP_RIGHT)
            s1 |= 1 << (i + 16);
        if (DISP_CLIP_ABOVE(s->s.map.sub[i] & 0xFFFF0000))
            s2 |= 1 << i;
        else if (DISP_CLIP_BELOW(s->s.map.sub[i] & 0xFFFF0000))
            s2 |= 1 << (i + 16);
    }

    k = 0;
    if (lvl & 0xF0)
        k++;
    if (lvl & 0xF000)
        k++;
    if (lvl & 0xF00000)
        k++;
    j = lvl;
    lvl = (lvl >> 1) & 0xF0F0F0;
    if (k == 3) {
        if (VIS(0x29))
            map_subdiv_tri(a, &m->v[0], &m->v[2], ta, m->uv[0], m->uv[2], lvl, m + 1);
        if (VIS(0x1A))
            map_subdiv_tri(&m->v[0], b, &m->v[1], m->uv[0], tb, m->uv[1], lvl, m + 1);
        if (VIS(0x34))
            map_subdiv_tri(&m->v[2], &m->v[1], c, m->uv[2], m->uv[1], tc, lvl, m + 1);
        if (VIS(0x380))
            map_subdiv_tri(&m->v[1], &m->v[2], &m->v[0], m->uv[1], m->uv[2], m->uv[0], lvl, m + 1);
    } else if (k == 2) {
        if (VIS(0x29))
            map_subdiv_tri(a, &m->v[0], &m->v[2], ta, m->uv[0], m->uv[2], lvl, m + 1);
        if (VIS(0xE))
            map_subdiv_tri(&m->v[0], b, c, m->uv[0], tb, tc, lvl, m + 1);
        if (VIS(0x2C))
            map_subdiv_tri(c, &m->v[2], &m->v[0], tc, m->uv[2], m->uv[0], lvl, m + 1);
    } else if (j & 0xF0) {
        if (VIS(0xE))
            map_subdiv_tri(&m->v[0], b, c, m->uv[0], tb, tc, lvl, m + 1);
        if (VIS(0xD))
            map_subdiv_tri(a, &m->v[0], c, ta, m->uv[0], tc, lvl, m + 1);
    } else {
        if (VIS(0x23))
            map_subdiv_tri(a, b, &m->v[2], ta, tb, m->uv[2], lvl, m + 1);
        if (VIS(0x26))
            map_subdiv_tri(&m->v[2], b, c, m->uv[2], tb, tc, lvl, m + 1);
    }
}

/* Draws the terrain. Unless arg0 is 0xFC568000: prepares the scratchpad
   work area for the position cam_obj, loads the transposed matrix
   cam_obj.mat and calls the grid-row drawer chosen by map_high (set while the
   camera height cam_obj.m.pos.vy is above -0x3A98000): the tiled pattern of
   map_draw_rows_high, or map_draw_objs and the map_cells grid of
   map_draw_rows. */
void map_draw(int arg0)
{
    int *s2;
    Scratch3F24 *s1;
    unsigned char *s0;

    if (arg0 == (int)0xFC568000)
        return;

    s2 = &cam_obj.m.pos.vx;
    (FLT_SCRATCH)->ot = ((DispSlot *)disp_cur_slot)->ot[disp_buf];

    s1 = FLT_SCRATCH;
    if (map_high)
        map_find_rows_high(FLT_SCRATCH);
    else
        map_find_rows(FLT_SCRATCH);

    s0 = (unsigned char *)&s1->s.map.cell_m;
    TransposeMatrix((MATRIX *)&cam_obj.mat, (MATRIX *)s0);
    SetRotMatrix((MATRIX *)s0);

    if (map_high) {
        int a;
        int t;

        t = map_scroll_x;
        a = ((-s2[0]) >> 11) + t % 4096;
        t = map_scroll_z;
        s1->cx = a;
        s1->cz = ((-s2[2]) >> 11) + t % 4096;
        map_draw_rows_high(s1, s1->s.map.area.box.z0, 0,
                      ((int)0xFC568000 - s2[1]) >> 13);
    } else {
        s1->cx = (-s2[0]) >> 11;
        s1->cz = (-s2[2]) >> 11;
        if (map_obj_count)
            map_draw_objs(s2, s1);
        SetRotMatrix((MATRIX *)s0);
        map_draw_rows(s1, s1->s.map.area.box.z0, 0,
                      (-s2[1]) >> 13);
    }
}


#define QUAD(k, ha, hb, lb) \
    gte_ldv0(w->sv); \
    gte_rtv0tr(); \
    gte_stlvnl(&w->view); \
    { \
        int z = w->view.c.v[1]; \
        int t = g[1] >> 12; \
        if (z + t >= 0) { \
            w->s.find.px[(k) * 2] = w->view.c.v[0] * -t / z >> 11; \
            f |= ha; \
            w->s.find.pz[(k) * 2] = -(w->view.c.v[2] * -(g[1] >> 12) / w->view.c.v[1] >> 11); \
        } \
    } \
    { \
        int t = g[1] >> 12; \
        if (g[1] <= -0xBB8000) { \
            int z = w->view.c.v[1]; \
            if (z + t >= -0xBB8) { \
                w->s.find.px[(k) * 2 + 1] = w->view.c.v[0] * (-0xBB8 - t) / z >> 11; \
                f |= hb; \
                w->s.find.pz[(k) * 2 + 1] = -(w->view.c.v[2] * (-0xBB8 - (g[1] >> 12)) / w->view.c.v[1] >> 11); \
            } \
        } else { \
            int z = w->view.c.v[1]; \
            if (z + t < -0xBB8) { \
                w->s.find.px[(k) * 2 + 1] = w->view.c.v[0] * (-0xBB8 - t) / z >> 11; \
                f |= lb; \
                w->s.find.pz[(k) * 2 + 1] = -(w->view.c.v[2] * (-0xBB8 - (g[1] >> 12)) / w->view.c.v[1] >> 11); \
            } \
        } \
    }

#define DXY(a, b) \
    dx = w->s.find.ox[a] - w->s.find.ox[b]; \
    dy = w->s.find.oz[a] - w->s.find.oz[b];

#define ANG() \
    if (dy != 0) \
        a = -catan((dx << 24) / (dy << 12)); \
    else { \
        a = -0x400; \
        if (dx >= 0) \
            a = 0x400; \
    } \
    if (dy > 0) { \
        if (dx >= 0) \
            a += 0x800; \
        else \
            a -= 0x800; \
    }

#define NEG(k) { int t = w->sv[k]; w->sv[k] = -t; }

/* Variant of map_find_rows_high with eight corner points: clears the row
   masks at w + 0x318, rotates the corner directions by the matrix at
   cam_obj.mat and projects each onto the plane at height 0 and onto
   the one at -0xBB8, setting a bit in a mask for each that reaches it. If
   any does, builds five outline points at w + 0x40 (x) and w + 0x60 (z),
   passes the outline's edges to map_mark_line and stores their bounding
   box, offset by the camera position, at w + 0x308 to w + 0x314; otherwise
   that box is cleared. */
void map_find_rows(Scratch3F24 *w)
{
    int i;
    int f;
    int s;
    int m;
    int a;
    int dx, dy;
    int *g;

    f = 0;
    for (dy = 0x16; dy >= 0; dy--) {
        if (w->s.map.area.box.rows[dy])
            w->s.map.area.box.rows[dy] = 0;
    }
    w->s.map.zero_m.t[2] = 0;
    w->s.map.zero_m.t[1] = 0;
    w->s.map.zero_m.t[0] = 0;
    SetTransMatrix(&w->s.map.zero_m);
    g = &cam_obj.m.pos.vx;
    SetRotMatrix((MATRIX *)(g + 0x2B));
    for (i = 7; i >= 0; i--) {
        w->s.find.pz[i] = 0x200;
        w->s.find.px[i] = 0x200;
    }
    w->sv[0] = -MAP_VIEW_X;
    w->sv[1] = -MAP_VIEW_Y;
    w->sv[2] = MAP_VIEW_Z;
    QUAD(0, 0x1000000, 0x2000000, 0x4000000)
    NEG(0)
    QUAD(1, 0x10000, 0x20000, 0x40000)
    NEG(0)
    NEG(1)
    QUAD(2, 0x100, 0x200, 0x400)
    NEG(0)
    QUAD(3, 1, 2, 4)
    w->s.map.area.box.z0 = 0xFF;
    w->s.map.area.box.x0 = 0xFF;
    w->s.map.area.box.z1 = -0xFF;
    w->s.map.area.box.x1 = -0xFF;
    if (f != 0) {
        w->sv[0] = 0;
        w->sv[1] = cam_obj.m.rot.yaw;
        w->sv[2] = 0;
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.zero_m);
        SetRotMatrix(&w->s.map.zero_m);
        w->sv[1] = 0;
        s = g[1] >> 13;
        {
            short r = SquareRoot0(0x13237401 - s * s);
            w->sv[2] = r;
            s = r;
        }
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = MAP_VIEW_YAW;
        w->sv[2] = 0;
        w->s.find.ox[0] = w->view.c.v[0] >> 10;
        w->s.find.oz[0] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = -MAP_VIEW_YAW;
        w->sv[2] = 0;
        w->s.find.ox[1] = w->view.c.v[0] >> 10;
        w->s.find.oz[1] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = 0x600;
        w->sv[2] = 0;
        w->s.find.ox[2] = w->view.c.v[0] >> 10;
        w->s.find.oz[2] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        if (g[1] > -0x800000)
            s = 0x5AA;
        else if (g[1] <= -0x2800000)
            s = 0x16A8;
        else
            s = (0x16A8 - ((((g[1] >> 23) - 1) >> 1) + 1) * 0x16A8) >> 2;
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = -0x600;
        w->sv[2] = 0;
        w->s.find.ox[3] = w->view.c.v[0] >> 10;
        w->s.find.oz[3] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        i = 0;
        if (f & 0xFF000000)
            i++;
        w->s.find.ox[4] = w->view.c.v[0] >> 10;
        w->s.find.oz[4] = -(w->view.c.v[2] >> 10);
        if (f & 0xFF0000)
            i++;
        if (f & 0xFF00)
            i++;
        if (f & 0xFF)
            i++;
        if (i != 4) {
            for (i = 0; i < 8; i++) {
                if (w->s.find.px[i] != 0x200) {
                    dx = abs(w->s.find.px[i]);
                    dy = abs(w->s.find.pz[i]);
                    i++;
                    m = dx * dx + dy * dy;
                    break;
                }
            }
            for (; i < 8; i++) {
                if (w->s.find.px[i] != 0x200) {
                    s = w->s.find.px[i] * w->s.find.px[i] + w->s.find.pz[i] * w->s.find.pz[i];
                    if (s < m)
                        m = s;
                }
            }
            m = SquareRoot0(m);
            DXY(1, 3)
            ANG()
            w->sv[1] = a;
            w->sv[2] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
            SetRotMatrix(&w->s.map.cell_m);
            w->sv[1] = 0;
            w->sv[2] = m << 10;
            gte_ldv0(w->sv);
            gte_rtv0tr();
            gte_stlvnl(&w->view);
            DXY(2, 4)
            w->s.find.ox[3] += w->view.c.v[0] >> 10;
            w->s.find.oz[3] -= w->view.c.v[2] >> 10;
            ANG()
            w->sv[1] = a;
            w->sv[2] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
            SetRotMatrix(&w->s.map.cell_m);
            w->sv[1] = 0;
            w->sv[2] = m << 10;
            gte_ldv0(w->sv);
            gte_rtv0tr();
            gte_stlvnl(&w->view);
            w->s.find.ox[4] += w->view.c.v[0] >> 10;
            w->s.find.oz[4] -= w->view.c.v[2] >> 10;
        }
        for (i = 4; i >= 0; i--) {
            if (w->s.map.area.box.x0 > w->s.find.ox[i])
                w->s.map.area.box.x0 = w->s.find.ox[i];
            if (w->s.map.area.box.x1 < w->s.find.ox[i])
                w->s.map.area.box.x1 = w->s.find.ox[i];
            if (w->s.map.area.box.z0 > w->s.find.oz[i])
                w->s.map.area.box.z0 = w->s.find.oz[i];
            if (w->s.map.area.box.z1 < w->s.find.oz[i])
                w->s.map.area.box.z1 = w->s.find.oz[i];
        }
        map_mark_line(w->s.find.ox[0], w->s.find.oz[0], w->s.find.ox[1], w->s.find.oz[1]);
        map_mark_line(w->s.find.ox[0], w->s.find.oz[0], w->s.find.ox[2], w->s.find.oz[2]);
        map_mark_line(w->s.find.ox[1], w->s.find.oz[1], w->s.find.ox[3], w->s.find.oz[3]);
        map_mark_line(w->s.find.ox[3], w->s.find.oz[3], w->s.find.ox[4], w->s.find.oz[4]);
        map_mark_line(w->s.find.ox[4], w->s.find.oz[4], w->s.find.ox[2], w->s.find.oz[2]);
        s = ((g[0] >> 11) + 0x80800) >> 12;
        w->s.map.area.box.x0 += s;
        w->s.map.area.box.x1 += s;
        s = (0x80800 - (g[2] >> 11)) >> 12;
        w->s.map.area.box.z0 += s;
        w->s.map.area.box.z1 += s;
    } else {
        w->s.map.area.box.z1 = 0;
        w->s.map.area.box.x1 = 0;
        w->s.map.area.box.z0 = 0;
        w->s.map.area.box.x0 = 0;
    }
}

#undef QUAD
#undef DXY
#undef ANG
#undef NEG


/* Sets up the line marking from (x, z) to (x1, z1): the absolute deltas and
   the x and z steps (+1 or -1) to scratchpad 0x80..0x8C, both ends made
   relative to the origin at 0x308/0x30C, then runs the x-major or the
   z-major half. */
void map_mark_line(int x, int z, int x1, int z1)
{
    Scratch3F24 *w = FLT_SCRATCH;

    w->s.find.dx = abs(x1 - x);
    w->s.find.dz = abs(z1 - z);
    x -= w->s.map.area.box.x0;
    z -= w->s.map.area.box.z0;
    x1 -= w->s.map.area.box.x0;
    z1 -= w->s.map.area.box.z0;
    w->s.find.step_x = x1 < x ? -1 : 1;
    w->s.find.step_z = z1 < z ? -1 : 1;
    if (w->s.find.dx >= w->s.find.dz)
        map_mark_line_x(x, z, x1, z1);
    else
        map_mark_line_z(x, z, x1, z1);
}

/* Marks the cells of a line from (x, z) towards x1 in the row masks at
   scratchpad 0x318, stepping x each time (the x-major half of
   map_mark_line); the deltas and steps are in scratchpad 0x80..0x8C. */
void map_mark_line_x(int x, int z, int x1, int z1)
{
    Scratch3F24 *w = FLT_SCRATCH;
    int d2 = w->s.find.dz * 2;
    int e = d2 - w->s.find.dx;
    int d = d2 - w->s.find.dx * 2;

    while (w->s.find.step_x >= 0 ? x <= x1 : x >= x1) {
        w->s.map.area.box.rows[z] |= 1 << x;
        if (e >= 0) {
            e += d;
            z += w->s.find.step_z;
        } else {
            e += d2;
        }
        x += w->s.find.step_x;
    }
}

/* The z-major half of the same line marking: steps z towards z1. */
void map_mark_line_z(int x, int z, int x1, int z1)
{
    Scratch3F24 *w = FLT_SCRATCH;
    int d2 = w->s.find.dx * 2;
    int e = d2 - w->s.find.dz;
    int d = d2 - w->s.find.dz * 2;

    while (w->s.find.step_z >= 0 ? z <= z1 : z >= z1) {
        w->s.map.area.box.rows[z] |= 1 << x;
        if (e >= 0) {
            e += d;
            x += w->s.find.step_x;
        } else {
            e += d2;
        }
        z += w->s.find.step_z;
    }
}


/* Draws the record list a (n records of 0x14 bytes) as textured triangles:
   culls each face by its GTE normal clip, takes the farthest vertex depth
   from w and links the packet into the ordering table at w + 0x3B8. Returns
   the end of the list. */
unsigned char *mdl_draw_ft3(MdlFaceFT3 *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    POLY_FT3 *prim;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        m >>= 3;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = prim_ft3_next[0];
        *(unsigned char **)prim_ft3_next = (unsigned char *)(prim + 1);
        *(u_long *)&prim->r0 = a->col;
        *(int *)&prim->u0 = a->uv[0];
        *(int *)&prim->u1 = a->uv[1];
        *(int *)&prim->u2 = a->uv[2];
        *(int *)&prim->x0 = w->s.mdl.sxy[i0];
        *(int *)&prim->x1 = w->s.mdl.sxy[i1];
        *(int *)&prim->x2 = w->s.mdl.sxy[i2];
        addPrim(w->ot + m, prim);
    }
    return (unsigned char *)a;
}

/* Draws a model of format 0x5920: checks the tag, projects its vertex
   triples through the GTE into the work area w (depth words halved), then
   draws its triangle list (mdl_draw_ft3) and quad list (mdl_draw_ft4). */
void mdl_draw_ft(unsigned char *a, Scratch3F24 *w)
{
    MdlHead *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *src;

    p = (MdlHead *)a;
    if (p->tag != 0x5920) {
        dbg_error++;
    } else {
        n = p->nvert;
        if (n >= 0x9F) {
            dbg_error = 1;
        } else {
            src = (unsigned char *)(p + 1);
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(&w->s.mdl.sxy[i]);
                gte_stsz3c(&w->clip_r);
                w->s.mdl.sz[i] = w->clip_r >> 1;
                w->s.mdl.sz[i + 1] = w->clip_l >> 1;
                w->s.mdl.sz[i + 2] = w->clip_b >> 1;
            }
            t = a + p->faces;
            if (p->ntri != 0)
                t = mdl_draw_ft3((MdlFaceFT3 *)t, p->ntri, w);
            if (p->nquad != 0)
                mdl_draw_ft4((MdlFaceFT4 *)t, p->nquad, w);
        }
    }
}

/* Draws the record list a (n records of 0x18 bytes) as textured
   quadrilaterals: culls each face by its GTE normal clip, takes the farthest
   vertex depth from w and links the packet into the ordering table at
   w + 0x3B8. Returns the end of the list. */
unsigned char *mdl_draw_ft4(MdlFaceFT4 *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    POLY_FT4 *prim;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        if (m < (u32)w->s.mdl.sz[i3])
            m = w->s.mdl.sz[i3];
        m >>= 3;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = (POLY_FT4 *)prim_ft4_next;
        prim_ft4_next = (char *)(prim + 1);
        *(u_long *)&prim->r0 = a->col;
        *(int *)&prim->u0 = a->uv[0];
        *(int *)&prim->u1 = a->uv[1];
        *(int *)&prim->u2 = a->uv[2];
        *(int *)&prim->u3 = a->uv[3];
        *(int *)&prim->x0 = w->s.mdl.sxy[i0];
        *(int *)&prim->x1 = w->s.mdl.sxy[i1];
        *(int *)&prim->x2 = w->s.mdl.sxy[i2];
        *(int *)&prim->x3 = w->s.mdl.sxy[i3];
        addPrim(w->ot + m, prim);
    }
    return (unsigned char *)a;
}

/* Draws the record list a (n records of 0x1C bytes) as gouraud-shaded,
   textured triangles: culls each face by its GTE normal clip, takes the
   farthest vertex depth from w and links the packet into the ordering table
   at w + 0x3B8. Returns the end of the list. */
unsigned char *mdl_draw_gt3(MdlFaceGT3 *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    POLY_GT3 *prim;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = (POLY_GT3 *)prim_gt3_next;
        prim_gt3_next = (char *)(prim + 1);
        *(u_long *)&prim->r0 = a->col[0];
        *(int *)&prim->r1 = a->col[1];
        *(int *)&prim->r2 = a->col[2];
        *(int *)&prim->u0 = a->uv[0];
        *(int *)&prim->u1 = a->uv[1];
        *(int *)&prim->u2 = a->uv[2];
        *(int *)&prim->x0 = w->s.mdl.sxy[i0];
        *(int *)&prim->x1 = w->s.mdl.sxy[i1];
        *(int *)&prim->x2 = w->s.mdl.sxy[i2];
        addPrim(w->ot + m, prim);
    }
    return (unsigned char *)a;
}

/* Draws a model of format 0x5930 (the near level of detail): checks the tag,
   projects its vertex triples through the GTE into the work area w, then
   draws its triangle list (mdl_draw_gt3) and quad list (mdl_draw_gt4). */
void mdl_draw_gt(unsigned char *a, Scratch3F24 *w)
{
    MdlHead *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *src;

    p = (MdlHead *)a;
    if (p->tag != 0x5930) {
        dbg_error++;
    } else {
        n = p->nvert;
        if (n >= 0x9F) {
            dbg_error = 1;
        } else {
            src = (unsigned char *)(p + 1);
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(&w->s.mdl.sxy[i]);
                gte_stsz3c(&w->clip_r);
                w->s.mdl.sz[i] = w->clip_r;
                w->s.mdl.sz[i + 1] = w->clip_l;
                w->s.mdl.sz[i + 2] = w->clip_b;
            }
            t = a + p->faces;
            if (p->ntri != 0)
                t = mdl_draw_gt3((MdlFaceGT3 *)t, p->ntri, w);
            if (p->nquad != 0)
                mdl_draw_gt4((MdlFaceGT4 *)t, p->nquad, w);
        }
    }
}

/* Draws the record list a (n records of 0x24 bytes) as gouraud-shaded,
   textured quadrilaterals (POLY_GT4): culls each face by its GTE normal clip,
   takes the farthest vertex depth from w and links the packet into the
   ordering table at w + 0x3B8. Returns the end of the list. */
unsigned char *mdl_draw_gt4(MdlFaceGT4 *a, int n, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    POLY_GT4 *prim;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        if (m < (u32)w->s.mdl.sz[i3])
            m = w->s.mdl.sz[i3];
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = (POLY_GT4 *)prim_gt4_next;
        prim_gt4_next = (char *)(prim + 1);
        *(u_long *)&prim->r0 = a->col[0];
        *(int *)&prim->r1 = a->col[1];
        *(int *)&prim->r2 = a->col[2];
        *(int *)&prim->r3 = a->col[3];
        *(int *)&prim->u0 = a->uv[0];
        *(int *)&prim->u1 = a->uv[1];
        *(int *)&prim->u2 = a->uv[2];
        *(int *)&prim->u3 = a->uv[3];
        *(int *)&prim->x0 = w->s.mdl.sxy[i0];
        *(int *)&prim->x1 = w->s.mdl.sxy[i1];
        *(int *)&prim->x2 = w->s.mdl.sxy[i2];
        *(int *)&prim->x3 = w->s.mdl.sxy[i3];
        addPrim(w->ot + m, prim);
    }
    return (unsigned char *)a;
}

/* Draws the record list a (n records of 0x14 bytes) as lit, textured triangles:
   culls each face by its GTE normal clip, takes the farthest vertex depth
   from w, lights the three vertex normals in u and links the packet into the
   ordering table at w + 0x3B8. Returns the end of the list. */
unsigned char *mdl_draw_lit_gt3(MdlFaceLT3 *a, int n, unsigned char *u, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    POLY_GT3 *prim;
    int code;
    int nv;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        code = 0x34808080;
        prim = (POLY_GT3 *)prim_gt3_next;
        prim_gt3_next = (char *)(prim + 1);
        gte_ldrgb(&code);
        nv = a->nv;
        gte_ldv3(u + (nv & 0xFF) * 8, u + ((nv >> 5) & 0x7F8), u + ((nv >> 13) & 0x7F8));
        gte_nct();
        *(int *)&prim->u0 = a->uv[0];
        *(int *)&prim->u1 = a->uv[1];
        gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
        *(int *)&prim->u2 = a->uv[2];
        *(int *)&prim->x0 = w->s.mdl.sxy[i0];
        *(int *)&prim->x1 = w->s.mdl.sxy[i1];
        *(int *)&prim->x2 = w->s.mdl.sxy[i2];
        addPrim(w->ot + m, prim);
    }
    return (unsigned char *)a;
}

/* Draws a model of format 0x5940 (the player aircraft's parts): checks the
   tag, projects its vertex triples through the GTE into the work area w, then
   draws its lit triangle list (mdl_draw_lit_gt3) and quad list
   (mdl_draw_lit_quads). */
void mdl_draw_lit(unsigned char *a, Scratch3F24 *w)
{
    MdlHeadLit *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *u, *src;

    p = (MdlHeadLit *)a;
    if (p->tag != 0x5940) {
        dbg_error++;
    } else {
        n = p->nvert;
        if (n >= 0x9F) {
            dbg_error = 1;
        } else {
            src = (unsigned char *)(p + 1);
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(&w->s.mdl.sxy[i]);
                gte_stsz3c(&w->clip_r);
                w->s.mdl.sz[i] = w->clip_r;
                w->s.mdl.sz[i + 1] = w->clip_l;
                w->s.mdl.sz[i + 2] = w->clip_b;
            }
            t = a + p->faces;
            u = a + p->normals;
            if (p->ntri != 0)
                t = mdl_draw_lit_gt3((MdlFaceLT3 *)t, p->ntri, u, w);
            if (p->nquad != 0)
                mdl_draw_lit_quads((MdlFaceLT4 *)t, p->nquad, u, w);
        }
    }
}

/* Draws the record list a (n records of 0x18 bytes) as quadrilaterals:
   culls each face by its GTE normal clip and takes the farthest vertex depth
   from w. A record with word 4 bit 25 set becomes a lit, textured POLY_GT4
   (vertex normals in u), any other a flat POLY_F4; each is linked into the
   ordering table at w + 0x3B8. Returns the end of the list. */
unsigned char *mdl_draw_lit_quads(MdlFaceLT4 *a, int n, unsigned char *u, Scratch3F24 *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;

    for (i = 0; i < n; i++, a++) {
        m = a->idx;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(w->s.mdl.sxy[i0], w->s.mdl.sxy[i1], w->s.mdl.sxy[i2]);
        gte_nclip();
        if (w->s.mdl.sz[i0] > w->s.mdl.sz[i1])
            m = w->s.mdl.sz[i0];
        else
            m = w->s.mdl.sz[i1];
        gte_stopz(&w->otz.z);
        if (w->otz.z <= 0)
            continue;
        if (m < (u32)w->s.mdl.sz[i2])
            m = w->s.mdl.sz[i2];
        if (m < (u32)w->s.mdl.sz[i3])
            m = w->s.mdl.sz[i3];
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        if (a->uv[2] & 0x2000000) {
            POLY_GT4 *prim;
            int code;
            int nv;

            code = 0x3C808080;
            prim = (POLY_GT4 *)prim_gt4_next;
            prim_gt4_next = (char *)(prim + 1);
            gte_ldrgb(&code);
            nv = a->nv;
            gte_ldv3(u + (nv & 0xFF) * 8, u + ((nv >> 5) & 0x7F8), u + ((nv >> 13) & 0x7F8));
            gte_nct();
            *(int *)&prim->u0 = a->uv[0];
            *(int *)&prim->u1 = a->uv[1];
            gte_strgb3(&prim->r0, &prim->r1, &prim->r2);
            gte_ldv0(u + ((u32)nv >> 24) * 8);
            gte_ncs();
            *(int *)&prim->u2 = a->uv[2];
            *(int *)&prim->u3 = a->uv[3];
            gte_strgb(&prim->r3);
            *(int *)&prim->x0 = w->s.mdl.sxy[i0];
            *(int *)&prim->x1 = w->s.mdl.sxy[i1];
            *(int *)&prim->x2 = w->s.mdl.sxy[i2];
            *(int *)&prim->x3 = w->s.mdl.sxy[i3];
            addPrim(w->ot + m, prim);
        } else {
            POLY_F4 *prim;

            prim = (POLY_F4 *)prim_f4_next;
            prim_f4_next = (char *)(prim + 1);
            *(u_long *)&prim->r0 = a->nv;
            *(int *)&prim->x0 = w->s.mdl.sxy[i0];
            *(int *)&prim->x1 = w->s.mdl.sxy[i1];
            *(int *)&prim->x2 = w->s.mdl.sxy[i2];
            *(int *)&prim->x3 = w->s.mdl.sxy[i3];
            addPrim(w->ot + m, prim);
        }
    }
    return (unsigned char *)a;
}

/* Draws the objects near the camera: the 16 entries of wpn_missiles, the
   player object obj_table[0] part by part, the other entries of
   obj_table, and the plr_muzzle_flash, sky_rain, sky_stars and fx_debris
   primitives. */
void obj_draw_all(void)
{
    int m[8];
    int pad[4]; /* FAKE(pad): frame size */
    int m2[8];
    int m3[8];
    int sz[6];
    int sz2[3];
    Scratch3F24 *w;
    int i, k, cnt;
    int lim;
    int x, y, z, d;
    PS *ob;

    w = FLT_SCRATCH;
    w->ot = ((DispSlot *)disp_cur_slot)->ot[disp_buf];
    w->top.pos = &cam_obj.m.pos.vx;
    w->sv[1] = 0;
    w->sv[0] = 0;
    w->sv[2] = cam_obj.m.rot.roll;
    RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)w->view.m);
    TransposeMatrix((MATRIX *)w->view.m, (MATRIX *)m);
    TransposeMatrix((MATRIX *)&cam_obj.mat, (MATRIX *)w->view.m);
    obj_draw_lines(w);
    obj_draw_sprites((FxSprite *)fx_sprites, m, w);
    i = 0;
    lim = 0xF423F;
    for (; i < 0x10; i++) {
        if (wpn_missiles[i].flags & 0x100) {
            Missile *b = &wpn_missiles[i];
            x = (b->pos.vx - w->top.pos[0]) >> 12;
            y = (b->pos.vy - w->top.pos[1]) >> 12;
            z = (b->pos.vz - w->top.pos[2]) >> 12;
            if (abs(x) + abs(y) + abs(z) <= 0xAFFF) {
                w->dist = x * x + y * y + z * z;
                if (w->dist <= 0x120F7800) {
                    SetRotMatrix((MATRIX *)w->view.m);
                    if (w->dist <= lim) {
                        w->sv[0] = x << 2;
                        w->sv[1] = y << 2;
                        w->sv[2] = z << 2;
                    } else {
                        w->sv[0] = x;
                        w->sv[1] = y;
                        w->sv[2] = z;
                    }
                    gte_ldv0(w->sv);
                    gte_rtv0();
                    gte_stlvnl(&w->view.m[5]);
                    gte_SetTransMatrix(w->view.m);
                    w->sv[0] = b->rot.pitch;
                    w->sv[1] = b->rot.yaw;
                    w->sv[2] = b->rot.roll;
                    RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m);
                    SetMulMatrix((MATRIX *)w->view.m, (MATRIX *)m);
                    if (w->dist <= lim)
                        mdl_draw_gt(wpn_missile_model_near, w);
                    else
                        mdl_draw_ft(wpn_missile_model_far, w);
                }
            }
        }
    }
    if (cam_mode == 2 && cam_target == 0 && (obj_table[0]->flags & 0x700) == 0x700) {
        ob = (PS *)obj_table[0];
        m2[7] = 0;
        m2[6] = 0;
        m2[5] = 0;
        MulMatrix0((MATRIX *)gte_light_matrix, &ob->mat, (MATRIX *)m);
        SetLightMatrix((MATRIX *)m);
        w->sv[0] = ob->pitch_defl;
        w->sv[1] = ob->yaw_defl;
        w->sv[2] = ob->roll_defl;
        RotMatrix((SVECTOR *)w->sv, (MATRIX *)m);
        SetRotMatrix((MATRIX *)m);
        m[5] = 0;
        m[6] = ob->part_ofs[0][1];
        m[7] = ob->part_ofs[0][2];
        SetTransMatrix((MATRIX *)m);
        if (ob->engines != 0)
            obj_draw_exhaust(ob, 0, w);
        if (ob->engines >= 2)
            obj_draw_exhaust(ob, 1, w);
        if (ob->parts[1] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[1], m);
            mdl_draw_lit(ob->parts[1], w);
        }
        if (ob->parts[2] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[2], m);
            if (ob->brake != 0) {
                if (ob->model == 0) {
                    w->sv[1] = ob->brake;
                    w->sv[0] = 0;
                } else {
                    w->sv[0] = -ob->brake;
                    w->sv[1] = 0;
                }
                w->sv[2] = 0;
                RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
                SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
                mdl_draw_lit(ob->parts[2], w);
                SetRotMatrix((MATRIX *)m);
            } else {
                mdl_draw_lit(ob->parts[2], w);
            }
        }
        if (ob->parts[11] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[11], m);
            if (ob->brake != 0) {
                if (ob->model == 0) {
                    w->sv[1] = -ob->brake;
                    w->sv[0] = 0;
                } else {
                    w->sv[0] = ob->brake;
                    w->sv[1] = 0;
                }
                w->sv[2] = 0;
                RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
                SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
                mdl_draw_lit(ob->parts[11], w);
                SetRotMatrix((MATRIX *)m);
            } else {
                mdl_draw_lit(ob->parts[11], w);
            }
        }
        if (ob->parts[5] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[5], m);
            w->sv[1] = -ob->yaw_defl * 2;
            w->sv[2] = 0;
            w->sv[0] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            w->sv[0] = ob->part_rot[2][0];
            w->sv[1] = ob->part_rot[2][1];
            w->sv[2] = ob->part_rot[2][2];
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m3);
            MulMatrix((MATRIX *)m3, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m3);
            mdl_draw_lit(ob->parts[5], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[6] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[6], m);
            w->sv[1] = -ob->yaw_defl * 2;
            w->sv[2] = 0;
            w->sv[0] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            w->sv[0] = ob->part_rot[3][0];
            w->sv[1] = ob->part_rot[3][1];
            w->sv[2] = ob->part_rot[3][2];
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m3);
            MulMatrix((MATRIX *)m3, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m3);
            mdl_draw_lit(ob->parts[6], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[7] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[7], m);
            w->sv[0] = ob->roll_defl >> 1;
            if (game_state->expert_ctrl == 1)
                w->sv[0] = w->sv[0] >> 2;
            w->sv[2] = 0;
            w->sv[1] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
            mdl_draw_lit(ob->parts[7], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[8] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[8], m);
            w->sv[0] = -ob->roll_defl >> 1;
            if (game_state->expert_ctrl == 1)
                w->sv[0] = w->sv[0] >> 2;
            w->sv[2] = 0;
            w->sv[1] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
            mdl_draw_lit(ob->parts[8], w);
            SetRotMatrix((MATRIX *)m);
        }
        m[5] = 0;
        m[6] = ob->part_ofs[0][1];
        m[7] = ob->part_ofs[0][2];
        SetTransMatrix((MATRIX *)m);
        mdl_draw_lit(ob->parts[0], w);
        if (ob->parts[9] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[9], m);
            w->sv[2] = 0;
            w->sv[0] = 0;
            w->sv[1] = -ob->f140;
            if (w->sv[1] < -0x200)
                w->sv[1] = -0x200;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
            mdl_draw_lit(ob->parts[9], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[10] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[10], m);
            w->sv[2] = 0;
            w->sv[0] = 0;
            w->sv[1] = ob->f140;
            if (w->sv[1] > 0x200)
                w->sv[1] = 0x200;
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
            SetMulMatrix((MATRIX *)m, (MATRIX *)m2);
            mdl_draw_lit(ob->parts[10], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[3] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[3], m);
            w->sv[0] = ob->part_rot[0][0];
            w->sv[1] = ob->part_rot[0][1];
            w->sv[2] = ob->part_rot[0][2];
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m3);
            if (game_state->expert_ctrl == 1)
                w->sv[0] = ob->pitch_defl * 4 + (ob->roll_defl >> 2);
            else
                w->sv[0] = ob->pitch_defl * 4 + ob->roll_defl;
            if (w->sv[0] > 0) {
                w->sv[2] = 0;
                w->sv[1] = 0;
                RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
                MulMatrix((MATRIX *)m3, (MATRIX *)m2);
            }
            SetMulMatrix((MATRIX *)m, (MATRIX *)m3);
            mdl_draw_lit(ob->parts[3], w);
            SetRotMatrix((MATRIX *)m);
        }
        if (ob->parts[4] != 0) {
            obj_set_part_trans(ob->part_ofs[0], ob->part_ofs[4], m);
            w->sv[0] = ob->part_rot[1][0];
            w->sv[1] = ob->part_rot[1][1];
            w->sv[2] = ob->part_rot[1][2];
            RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m3);
            if (game_state->expert_ctrl == 1)
                w->sv[0] = ob->pitch_defl * 4 - (ob->roll_defl >> 2);
            else
                w->sv[0] = ob->pitch_defl * 4 - ob->roll_defl;
            if (w->sv[0] > 0) {
                w->sv[2] = 0;
                w->sv[1] = 0;
                RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m2);
                MulMatrix((MATRIX *)m3, (MATRIX *)m2);
            }
            SetMulMatrix((MATRIX *)m, (MATRIX *)m3);
            mdl_draw_lit(ob->parts[4], w);
            SetRotMatrix((MATRIX *)m);
        }
    }
    if (cam_mode == 1 || (cam_mode == 2 && cam_target == 0))
        i = 1;
    else
        i = 0;
    for (; i < 0x40; i++) {
        Actor *o;
        ModelLods *t;
        int dx, dz;
        if ((obj_table[i]->flags & 0x500) != 0x500)
            continue;
        o = obj_table[i];
        dx = o->m.pos.vx - w->top.pos[0];
        x = dx >> 12;
        y = (o->m.pos.vy - w->top.pos[1]) >> 12;
        dz = o->m.pos.vz - w->top.pos[2];
        z = dz >> 12;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        w->dist = x * x + y * y + z * z;
        if (w->dist > 0x120F7800)
            continue;
        t = obj_model_lods + o->lod_slot;
        gte_SetRotMatrix(w->view.m);
        if (o->flags & 0x1000000) {
            x -= dx >> 19;
            y += SquareRoot0(w->dist) >> 7;
            z -= dz >> 19;
        }
        if (w->dist < t->dist2_near) {
            w->sv[0] = x << 2;
            w->sv[1] = y << 2;
            w->sv[2] = z << 2;
        } else {
            w->sv[0] = x;
            w->sv[1] = y;
            w->sv[2] = z;
        }
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->view.m[5]);
        gte_SetTransMatrix(w->view.m);
        w->sv[0] = o->m.rot.pitch;
        w->sv[1] = o->m.rot.yaw;
        w->sv[2] = o->m.rot.roll;
        RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m);
        SetMulMatrix((MATRIX *)w->view.m, (MATRIX *)m);
        if (w->dist < t->dist2_near && (t->flags & 4))
            mdl_draw_gt(t->lod_near, w);
        else if (w->dist < t->dist2_mid && (t->flags & 2))
            mdl_draw_ft(t->lod_mid, w);
        else
            mdl_draw_ft(t->lod_far, w);
    }
    if (plr_muzzle_flash->flags & 0x100) {
        int f = (plr_muzzle_flash->t >> 8) % plr_muzzle_flash->n;
        int *u;
        POLY_FT4 *p;
        int o = disp_buf * 0x28 + 0x38;
        u = plr_muzzle_flash->uv + f * 4;
        p = (POLY_FT4 *)((char *)plr_muzzle_flash + o);
        *(u_long *)&p->u0 = u[0];
        *(u_long *)&p->u1 = u[1];
        *(u_long *)&p->u2 = u[2];
        *(u_long *)&p->u3 = u[3];
        addPrim(w->ot, p);
        if (plr_actor->plr_flags & 0x10) {
            MuzzleFlash *g = plr_muzzle_flash + 1;
            u = g->uv + f * 4;
            p = (POLY_FT4 *)((char *)g + o);
            *(u_long *)&p->u0 = u[0];
            *(u_long *)&p->u1 = u[1];
            *(u_long *)&p->u2 = u[2];
            *(u_long *)&p->u3 = u[3];
            addPrim(w->ot, p);
        }
    }
    if (sky_rain_count != 0 && map_high == 0) {
        w->view.m[7] = 0;
        w->view.m[6] = 0;
        w->view.m[5] = 0;
        gte_SetTransMatrix(w->view.m);
        TransposeMatrix((MATRIX *)&cam_obj.mat, (MATRIX *)w->view.m);
        gte_SetRotMatrix(w->view.m);
        for (i = 0; i < sky_rain_count; i++) {
            RainDrop *a = &sky_rain[i];
            LINE_F2 *l = a->l[disp_buf];
            gte_ldv3c(&a->v[0]);
            gte_rtpt();
            gte_stsxy3(&l[0].x0, &l[0].x1, &l[1].x0);
            gte_stsz3c(&sz[0]);
            gte_ldv3c(&a->v[3]);
            gte_rtpt();
            gte_stsxy3(&l[1].x1, &l[2].x0, &l[2].x1);
            gte_stsz3c(&sz[3]);
            for (k = 0; k < 3; k++) {
                if (a->vis[k] != 0 && sz[k * 2] > 0 && sz[k * 2 + 1] > 0) {
                    addPrim(w->ot + 2, &l[k]);
                }
            }
        }
    }
    if (sky_star_count != 0 &&
        (((flt_mission_flags & 0x40000) && map_high == 0) || ((flt_mission_flags & 0x80000) && map_high != 0))) {
        w->view.m[7] = 0;
        w->view.m[6] = 0;
        w->view.m[5] = 0;
        gte_SetTransMatrix(w->view.m);
        TransposeMatrix((MATRIX *)&cam_obj.mat, (MATRIX *)w->view.m);
        gte_SetRotMatrix(w->view.m);
        if (map_high != 0 || (flt_mission_flags & 0x200000))
            cnt = sky_star_count;
        else
            cnt = sky_star_count >> 2;
        for (i = 0; i < cnt; i++) {
            SkyStar *a = &sky_stars[i];
            if ((sys_frame_count + i) & a->mask) {
                TILE_1 *l = a->t[disp_buf];
                gte_ldv3c(&a->v[0]);
                gte_rtpt();
                gte_stsxy3(&l[0].x0, &l[1].x0, &l[2].x0);
                gte_stsz3c(sz2);
                for (k = 0; k < 3; k++) {
                    if (sz2[k] > 0) {
                        addPrim(w->ot + 0x87F, &l[k]);
                    }
                }
            }
        }
    }
    for (i = 0; i < fx_debris_count; i++) {
        short *v;
        FxDebris *b;
        if (!(fx_debris[i].flags & 0x100))
            continue;
        b = &fx_debris[i];
        x = (b->x - w->top.pos[0]) >> 12;
        y = (b->y - w->top.pos[1]) >> 12;
        z = (b->z - w->top.pos[2]) >> 12;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        w->dist = x * x + y * y + z * z;
        if (w->dist > 0x120F7800)
            continue;
        if (w->dist <= 0xEFFFF) {
            v = &b->v[1][0].vx;
            w->sv[0] = x << 2;
            w->sv[1] = y << 2;
            w->sv[2] = z << 2;
        } else {
            v = &b->v[0][0].vx;
            w->sv[0] = x;
            w->sv[1] = y;
            w->sv[2] = z;
        }
        gte_SetRotMatrix(w->view.m);
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->view.m[5]);
        gte_SetTransMatrix(w->view.m);
        w->sv[0] = b->angle1;
        w->sv[1] = b->angle2;
        w->sv[2] = b->f64;
        RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)m);
        SetMulMatrix((MATRIX *)w->view.m, (MATRIX *)m);
        gte_ldv3c(v);
        gte_rtpt();
        gte_stsxy3c(w->s.mdl.sxy);
        gte_stsz3c(w->s.mdl.sz);
        d = w->s.mdl.sz[0];
        if (d <= w->s.mdl.sz[1])
            d = w->s.mdl.sz[1];
        if (d < w->s.mdl.sz[2])
            d = w->s.mdl.sz[2];
        if (w->dist <= 0xEFFFF)
            d >>= 6;
        else
            d >>= 4;
        if (d != 0 && d < 0x880) {
            int *p = (int *)&b->tri[disp_buf];
            int *q = (int *)&b->dot[disp_buf];
            q[2] = p[2] = w->s.mdl.sxy[0];
            p[3] = w->s.mdl.sxy[1];
            p[4] = w->s.mdl.sxy[2];
            addPrim(w->ot + d, p);
            addPrim(w->ot + d, q);
        }
    }
}

/* Stores pos minus the transformed point of vec into out[5..7] and passes out to SetTransMatrix. */
void obj_set_part_trans(int *pos, int *vec, int *out) {
    int t[3];
    SVECTOR *sv = (SVECTOR *)FLT_SCRATCH->sv;
    sv->vx = vec[0];
    sv->vy = vec[1];
    sv->vz = vec[2];
    ApplyRotMatrix(sv, (VECTOR *)t);
    out[5] = pos[0] - t[0];
    out[6] = pos[1] - t[1];
    out[7] = pos[2] - t[2];
    SetTransMatrix((MATRIX *)out);
}

/* Exhaust glow of nozzle k of the player aircraft o (obj_draw_all draws one
   per engine, engines; flt_init_player sets the nozzle corners; the colour
   flickers between the two exhaust_rgb by frame).
   Builds five points of shape k of object o in w (a centre, whose third
   coordinate is nozzle_z - burner / 4 plus the low two bits of
   sys_frame_count, and four corners), projects them through the GTE and links
   four semi-transparent POLY_F3 from the object's packet buffer for frame
   disp_buf, then entry k of the draw-mode buffer at plr_exhaust_tpages[frame],
   into the ordering table at the farthest depth. */
void obj_draw_exhaust(PS *o, int k, Scratch3F24 *w)
{
    int color;
    int c;
    int n;
    int i;
    int z;
    POLY_F3 *p;
    POLY_F3 *q;
    int d;

    if (sys_frame_count & 1) {
        int mask = 0xFFFFFF;
        c = o->exhaust_rgb[0];
        c = c & mask;
    } else {
        c = o->exhaust_rgb[1];
    }
    color = c | 0x22000000;
    n = 1;
    w->s.obj.v[0].vx = o->nozzle[k][0];
    w->s.obj.v[0].vy = o->nozzle[k][1];
    w->s.obj.v[0].vz = o->nozzle_z - (o->burner >> 2) + (sys_frame_count & 3);
    for (i = 0; i < 4; i++, n++) {
        w->s.obj.v[n].vx = o->nozzle_pts[k][i][0];
        w->s.obj.v[n].vy = o->nozzle_pts[k][i][1];
        w->s.obj.v[n].vz = o->nozzle_z;
    }
    for (i = 0; i < n; i += 3) {
        gte_ldv3c(&w->s.obj.v[i]);
        gte_rtpt();
        gte_stsxy3c(&w->s.obj.sxy[i]);
        gte_stsz3c(&w->s.obj.sz[i]);
    }
    z = w->s.obj.sz[0];
    for (i = 1; i < n; i++) {
        if (z < w->s.obj.sz[i])
            z = w->s.obj.sz[i];
    }
    z >>= 6;
    d = disp_buf;
    p = o->exhaust[d][k];
    *(int *)&p->x0 = w->s.obj.sxy[0];
    *(int *)&p->x1 = w->s.obj.sxy[1];
    *(int *)&p->x2 = w->s.obj.sxy[2];
    *(u_long *)&p->r0 = color;
    addPrim(w->ot + z, p);
    q = p;
    p++;
    *(int *)&p->x0 = w->s.obj.sxy[0];
    *(int *)&p->x1 = w->s.obj.sxy[2];
    *(int *)&p->x2 = w->s.obj.sxy[3];
    *(u_long *)&p->r0 = color;
    addPrim(w->ot + z, p);
    *(int *)&q[2].x0 = w->s.obj.sxy[0];
    *(int *)&q[2].x1 = w->s.obj.sxy[3];
    *(int *)&q[2].x2 = w->s.obj.sxy[4];
    *(int *)&q[2].r0 = color;
    p = q + 2;
    addPrim(w->ot + z, p);
    *(int *)&q[3].x0 = w->s.obj.sxy[0];
    *(int *)&q[3].x1 = w->s.obj.sxy[4];
    *(int *)&q[3].x2 = w->s.obj.sxy[1];
    *(int *)&q[3].r0 = color;
    p = q + 3;
    addPrim(w->ot + z, p);
    addPrim(w->ot + z, plr_exhaust_tpages[d] + k * 8);
}

/* Draws the 32 sprite records at a0 (0xCC bytes, flags 0x500 set) within
   range of the camera: projects each record's quad (rotated by a1 for flag
   0x10000000, by the angle in word 14 of plr_actor for flag bits 3), takes its texture
   frame from the record's frame table and links the POLY_FT4 of this frame
   into the ordering table; near type-3 records are subdivided through
   map_subdiv_quad instead. */
void obj_draw_sprites(FxSprite *a0, void *a1, Scratch3F24 *w)
{
    int i;
    FxSprite *r;
    char *q;
    POLY_FT4 *p;
    int *t;
    int dx, dy, dz;
    int z;
    int cx;

    w->sv[2] = 0;
    w->sv[0] = 0;
    w->sv[1] = plr_actor->m.rot.yaw;
    RotMatrixYXZ((SVECTOR *)w->sv, (MATRIX *)w->s.map.area.rot);
    MulMatrix2((MATRIX *)w->view.m, (MATRIX *)w->s.map.area.rot);
    for (i = 0; i < 32; i++) {
        int *c;
        if ((a0[i].flags & 0x500) != 0x500)
            continue;
        c = w->top.pos;
        cx = c[0];
        dx = (a0[i].x - cx) >> 12;
        dy = (a0[i].y - c[1]) >> 12;
        dz = (a0[i].z - c[2]) >> 12;
        r = &a0[i];
        if (abs(dx) + abs(dy) + abs(dz) > 0xAFFF)
            continue;
        w->dist = dx * dx + dy * dy + dz * dz;
        if (w->dist > 0x120F7800)
            continue;
        q = (char *)&a0[i].v[0];
        SetRotMatrix((MATRIX *)w->view.m);
        if (w->dist < 1000000) {
            q = (char *)&a0[i].v[4];
            w->sv[0] = dx << 2;
            w->sv[1] = dy << 2;
            w->sv[2] = dz << 2;
        } else {
            w->sv[0] = dx;
            w->sv[1] = dy;
            w->sv[2] = dz;
        }
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->view.m[5]);
        gte_SetTransMatrix(w->view.m);
        if (r->flags & 0x10000000) {
            SetRotMatrix(a1);
        } else if (r->flags & 3) {
            SetRotMatrix((MATRIX *)w->s.map.area.rot);
        }
        gte_ldv0(q + 0x18);
        gte_rtps();
        gte_stsxy(&w->s.obj.sxy[3]);
        gte_stsz(&w->s.obj.sz[0]);
        gte_ldv3c(q);
        gte_rtpt();
        gte_stsxy3c(w->s.obj.sxy);
        if (r->flags & 3) {
            gte_stsz3c(&w->s.obj.sz[1]);
            if (w->s.obj.sz[1] < w->s.obj.sz[0])
                z = w->s.obj.sz[0];
            else
                z = w->s.obj.sz[1];
            if (z < w->s.obj.sz[2])
                z = w->s.obj.sz[2];
            if (z < w->s.obj.sz[3])
                z = w->s.obj.sz[3];
            z >>= 4;
        } else {
            z = w->s.obj.sz[0] >> 4;
        }
        if ((unsigned)(z - 1) >= 0x87F)
            continue;
        p = &r->prims[disp_buf];
        if (r->fade_step != 0) {
            int v = r->fade >> 8;
            *(u_long *)&p->r0 = r->code_rgb | (v * 0x010101);
        } else {
            *(u_long *)&p->r0 = r->code_rgb;
        }
        *(u_long *)&p->x0 = w->s.obj.sxy[0];
        *(u_long *)&p->x1 = w->s.obj.sxy[1];
        *(u_long *)&p->x2 = w->s.obj.sxy[2];
        *(u_long *)&p->x3 = w->s.obj.sxy[3];
        t = (int *)((intptr_t)r->frames + ((r->age >> 8) % r->frame_count) * 16);
        *(u_long *)&p->u0 = t[0];
        *(u_long *)&p->u1 = t[1];
        *(u_long *)&p->u2 = t[2];
        *(u_long *)&p->u3 = t[3];
        if (w->dist < 1000000) {
            if ((r->flags & 0xF) == 3) {
                w->s.map.sub_code = 0x2E808080;
                w->s.map.sub_ot = w->ot + (z >> 2);
                w->s.map.sub_clut = t[0] & 0xFFFF0000;
                w->s.map.sub_tpage = t[1] & 0xFFFF0000;
                w->s.map.sub_last = (unsigned char *)w->s.map.lv;
                map_subdiv_quad(q, q + 8, q + 0x10, q + 0x18, t[0], t[1], t[2], t[3], w->s.map.lv);
                continue;
            }
            addPrim(w->ot + (z >> 2), p);
        } else {
            addPrim(w->ot + z, p);
        }
    }
}

/* Projects up to 64 entries of wpn_bullets (0x60 bytes each, bit 0x100 of the
   first word marks one in use) relative to the camera: entries within range
   get their point and its offset transformed by the GTE, and the packet at
   entry offset 0x40 + disp_buf * 16 receives the two screen positions and
   is linked into the ordering table at the nearer depth. No value is
   returned. */
int obj_draw_lines(Scratch3F24 *w)
{
    int i;
    Bullet *r;
    LINE_F2 *p;
    int dx, dy, dz;
    int z;

    w->s.obj.v[0].vz = 0;
    w->s.obj.v[0].vy = 0;
    w->s.obj.v[0].vx = 0;
    w->s.obj.v[2].vz = 0;
    w->s.obj.v[2].vy = 0;
    w->s.obj.v[2].vx = 0;
    for (i = 0; i < 64; i++) {
        int *c;
        if (!(((Bullet *)wpn_bullets)[i].flags & 0x100))
            continue;
        r = &((Bullet *)wpn_bullets)[i];
        c = w->top.pos;
        dx = (r->x - c[0]) >> 12;
        dy = (r->y - c[1]) >> 12;
        dz = (r->z - c[2]) >> 12;
        if (abs(dx) + abs(dy) + abs(dz) > 0xAFFF)
            continue;
        w->dist = dx * dx + dy * dy + dz * dz;
        if (w->dist > 0x120F7800)
            continue;
        if (w->dist < 1000000) {
            w->sv[0] = dx << 2;
            w->sv[1] = dy << 2;
            w->sv[2] = dz << 2;
            w->s.obj.v[1].vx = r->tail_x << 2;
            w->s.obj.v[1].vy = r->tail_y << 2;
            w->s.obj.v[1].vz = r->tail_z << 2;
        } else {
            w->sv[0] = dx;
            w->sv[1] = dy;
            w->sv[2] = dz;
            w->s.obj.v[1].vx = r->tail_x;
            w->s.obj.v[1].vy = r->tail_y;
            w->s.obj.v[1].vz = r->tail_z;
        }
        SetRotMatrix((MATRIX *)w->view.m);
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->view.m[5]);
        gte_SetTransMatrix(w->view.m);
        gte_ldv3c(w->s.obj.v);
        gte_rtpt();
        gte_stsxy3c(w->s.obj.sxy);
        gte_stsz3c(w->s.obj.sz);
        if (w->s.obj.sz[0] < w->s.obj.sz[1])
            z = w->s.obj.sz[0];
        else
            z = w->s.obj.sz[1];
        if (w->dist < 1000000)
            z >>= 6;
        else
            z >>= 4;
        if (z == 0)
            continue;
        if (z >= 0x880)
            continue;
        p = &r->prims[disp_buf];
        *(u_long *)&p->x0 = w->s.obj.sxy[0];
        *(u_long *)&p->x1 = w->s.obj.sxy[1];
        addPrim(w->ot + z, p);
    }
}

/* Draws the map_obj_count objects of map_objs (0x48-byte records) whose
   flags have 0x500 set and whose cell (words 6, 7) lies in the grid window
   w[0x308..0x314]: places each relative to pos, skips far ones, optionally
   applies the record's rotation (flag 0x10000000), then transforms,
   clip-tests and draws model map_models[word 5] like map_draw_rows_high.
   The places less pos are each rounded to 8192 of the world's, and bent by
   the earth's curve as map_draw_rows bends a cell (in height only with
   flag 0x1000000). Declared int with no return value. */
int map_draw_objs(int *pos, Scratch3F24 *w)
{
    int i;
    int n, s;
    int dx, x, y, z;
    MapObj *r;
    MapModel *m;
    unsigned char *v;
    unsigned char *a;

    for (i = 0; i < map_obj_count; i++) {
        r = map_objs + i;
        if ((r->flags & 0x500) != 0x500)
            continue;
        if ((u32)r->cell_x < (u32)w->s.map.area.box.x0)
            continue;
        if ((u32)w->s.map.area.box.x1 < (u32)r->cell_x)
            continue;
        if ((u32)r->cell_z < (u32)w->s.map.area.box.z0)
            continue;
        if ((u32)w->s.map.area.box.z1 < (u32)r->cell_z)
            continue;
        dx = r->x - pos[0];
        x = dx >> 13;
        y = (r->y - pos[1]) >> 13;
        z = (r->z - pos[2]) >> 13;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        w->dist = x * x + y * y + z * z;
        if (w->dist > 0x120F7800)
            continue;
        w->dist = SquareRoot0(w->dist);
        w->sv[0] = x - (dx >> 20);
        if (r->flags & 0x1000000)
            w->sv[1] = y + (w->dist >> 7);
        else
            w->sv[1] = y;
        w->sv[2] = z - (z >> 7);
        if (w->dist < 0x1001) {
            w->sv[0] = (u16)w->sv[0] << 2;
            w->sv[1] = (u16)w->sv[1] << 2;
            w->sv[2] = (u16)w->sv[2] << 2;
        }
        gte_SetRotMatrix(&w->s.map.cell_m);
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(w->view.c.v);
        w->s.map.cell_m.t[0] = w->view.c.v[0] << 1;
        w->s.map.cell_m.t[1] = w->view.c.v[1] << 1;
        w->s.map.cell_m.t[2] = w->view.c.v[2] << 1;
        gte_SetTransMatrix(&w->s.map.cell_m);
        if (r->flags & 0x10000000) {
            w->sv[0] = r->rot_x;
            w->sv[1] = r->rot_y;
            w->sv[2] = r->rot_z;
            RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.zero_m);
            MulMatrix0(&w->s.map.cell_m, &w->s.map.zero_m, (MATRIX *)w->s.map.sub);
            SetRotMatrix((MATRIX *)w->s.map.sub);
        }
        m = (MapModel *)map_models[r->model];
        if (m->tag != 0x5907) {
            dbg_error++;
            continue;
        }
        if (m->nvert >= 0x20) {
            dbg_error |= 1;
            continue;
        }
        w->top.mask = 0;
        w->clip_b = 0;
        w->clip_l = 0;
        w->clip_r = 0;
        if (w->dist > 0x1000)
            v = (unsigned char *)(m + 1);
        else
            v = (unsigned char *)m + (m->nvert * 8 + 0x10);
        n = m->nvert;
        for (s = 0; s < n;) {
            gte_ldv3c(v + s * 8);
            gte_rtpt();
            s += 3;
            gte_stsxy3c(&w->s.map.sxy[s - 3]);
            gte_stsz3c(&w->s.map.sz[s - 3]);
        }
        for (s = 0; s < n; s++) {
            int x = (short)w->s.map.sxy[s];
            int z;
            if (x < DISP_CLIP_LEFT)
                w->clip_l |= 1 << s;
            else if (x >= DISP_CLIP_RIGHT)
                w->clip_r |= 1 << s;
            z = w->s.map.sxy[s] & 0xFFFF0000;
            if (DISP_CLIP_ABOVE(z))
                w->top.mask |= 1 << s;
            else if (DISP_CLIP_BELOW(z))
                w->clip_b |= 1 << s;
        }
        s = (1 << n) - 1;
        w->otz.z = s;
        if (w->clip_l == s)
            continue;
        if (w->clip_r == s)
            continue;
        if (w->top.mask == s)
            continue;
        if (w->clip_b == s)
            continue;
        a = (unsigned char *)m + m->faces;
        if (w->dist > 0x1000) {
            if (m->ntri)
                map_draw_tris((MapFaceT *)a, m->ntri, w);
            if (m->nquad)
                map_draw_quads((MapFaceQ *)(a + m->ntri * 0x24), m->nquad, w);
        } else {
            if (m->ntri)
                map_draw_tris_near((MapFaceT *)a, v, m->ntri, w);
            if (m->nquad)
                map_draw_quads_near((MapFaceQ *)(a + m->ntri * 0x24), v, m->nquad, w);
        }
    }
}

/* Draws grid rows y..w[0x314] whose occupancy mask (w + 0x318 + idx * 4)
   has a bit set: for each column w[0x308]..w[0x310] it sets the
   translation from the cell position and height h, skips cells past
   distance 0x120F7800 (squared), picks the cell's model through
   map_high_cells and map_high_models, transforms and clip-tests its vertices, and
   draws its faces with the near (distance <= 0x1000) or far routines.
   Models without the 0x5907 tag or with 32 or more vertices bump the error
   flags in dbg_error. */
void map_draw_rows_high(Scratch3F24 *w, int y, int idx, int h)
{
    int i, j, k, b;
    int n;
    int x, s;
    MapModel *m;
    unsigned char *v;
    unsigned char *a;

    for (; y <= w->s.map.area.box.z1; y++, idx++) {
        i = w->s.map.area.box.x0;
        j = 0;
        for (; i <= w->s.map.area.box.x1; i++, j++) {
            int b = 1 << j;
            if (w->s.map.area.box.rows[idx] & b)
                goto found; /* FAKE(goto): jumps past the re-test below; a break runs it again after the loop (2 words, a reload of the mask) */
        }
        {
            int b = 1 << j;
            if (!(w->s.map.area.box.rows[idx] & b))
                continue;
        }
    found:
        x = w->s.map.area.box.rows[idx];
        for (k = 0x16; k >= 0; k--) {
            if (x & (b = 1 << k))
                break;
        }
        if (k < 0)
            return;
        j = 0;
        i = w->s.map.area.box.x0;
        k = w->s.map.area.box.x1 - i;
        {
            int t = w->cz - ((y - 0x81) << 12) - 0x800;
            w->view.c.dz = (t >> 2) - (t >> 8);
        }
        w->view.c.row = (y + map_scroll_z / 4096) & 7;
        for (; j <= k; j++, i++) {
            {
                int x = (w->cx - ((0x80 - i) << 12) + 0x800) >> 2;
                w->view.c.dx = x;
                w->dist = x * x + h * h + w->view.c.dz * w->view.c.dz;
            }
            if (w->dist > 0x120F7800)
                continue;
            w->dist = SquareRoot0(w->dist);
            {
                int x = w->view.c.dx;
                x -= x >> 7;
                w->view.c.dx = x;
                w->sv[0] = x;
            }
            w->sv[2] = w->view.c.dz;
            w->sv[1] = h + (w->dist >> 7);
            if (w->dist < 0x1001) {
                w->sv[0] = (u16)w->sv[0] << 2;
                w->sv[1] = (u16)w->sv[1] << 2;
                w->sv[2] = (u16)w->sv[2] << 2;
            }
            gte_ldv0(w->sv);
            gte_rtv0();
            gte_stlvnl(w->view.c.v);
            w->s.map.cell_m.t[0] = w->view.c.v[0] << 1;
            w->s.map.cell_m.t[1] = w->view.c.v[1] << 1;
            w->s.map.cell_m.t[2] = w->view.c.v[2] << 1;
            gte_SetTransMatrix(&w->s.map.cell_m);
            {
                int t = (i - map_scroll_x / 4096) & 7;
                w->view.c.col = t;
                m = (MapModel *)map_high_models[map_high_cells[(w->view.c.row << 3) | t]];
            }
            if (m->tag != 0x5907) {
                dbg_error++;
                continue;
            }
            if (m->nvert >= 0x20) {
                dbg_error |= 0x10;
                continue;
            }
            w->top.mask = 0;
            w->clip_b = 0;
            w->clip_l = 0;
            w->clip_r = 0;
            if (w->dist > 0x1000)
                v = (unsigned char *)(m + 1);
            else
                v = (unsigned char *)m + (m->nvert * 8 + 0x10);
            n = m->nvert;
            for (s = 0; s < n;) {
                gte_ldv3c(v + s * 8);
                gte_rtpt();
                s += 3;
                gte_stsxy3c(&w->s.map.sxy[s - 3]);
                gte_stsz3c(&w->s.map.sz[s - 3]);
            }
            for (s = 0; s < n; s++) {
                int x = (short)w->s.map.sxy[s];
                int z;
                if (x < DISP_CLIP_LEFT)
                    w->clip_l |= 1 << s;
                else if (x >= DISP_CLIP_RIGHT)
                    w->clip_r |= 1 << s;
                z = w->s.map.sxy[s] & 0xFFFF0000;
                if (DISP_CLIP_ABOVE(z))
                    w->top.mask |= 1 << s;
                else if (DISP_CLIP_BELOW(z))
                    w->clip_b |= 1 << s;
            }
            s = (1 << n) - 1;
            w->otz.z = s;
            if (w->clip_l == s)
                continue;
            if (w->clip_r == s)
                continue;
            if (w->top.mask == s)
                continue;
            if (w->clip_b == s)
                continue;
            a = (unsigned char *)m + m->faces;
            if (w->dist > 0x1000) {
                if (m->ntri)
                    map_draw_tris((MapFaceT *)a, m->ntri, w);
                if (m->nquad)
                    map_draw_quads((MapFaceQ *)(a + m->ntri * 0x24), m->nquad, w);
            } else {
                if (m->ntri)
                    map_draw_tris_near((MapFaceT *)a, v, m->ntri, w);
                if (m->nquad)
                    map_draw_quads_near((MapFaceQ *)(a + m->ntri * 0x24), v, m->nquad, w);
            }
        }
    }
}


#define QUAD(k, hi, lo) \
    gte_ldv0(w->sv); \
    gte_rtv0tr(); \
    gte_stlvnl(&w->view); \
    if (map_high) { \
        int z = w->view.c.v[1]; \
        int t = g[1] >> 13; \
        if (z + t >= -0x1D4C) { \
            w->s.find.px[k] = w->view.c.v[0] * (-0x1D4C - t) / z >> 11; \
            f |= hi; \
            w->s.find.pz[k] = -(w->view.c.v[2] * (-0x1D4C - (g[1] >> 13)) / w->view.c.v[1] >> 11); \
        } \
    } else { \
        int z = w->view.c.v[1]; \
        int t = g[1] >> 12; \
        if (z + t < -0x3A98) { \
            w->s.find.px[k] = w->view.c.v[0] * (-0x3A98 - t) / z >> 12; \
            f |= lo; \
            w->s.find.pz[k] = -(w->view.c.v[2] * (-0x3A98 - (g[1] >> 12)) / w->view.c.v[1] >> 12); \
        } \
    }

#define DXY(a, b) \
    dx = w->s.find.ox[a] - w->s.find.ox[b]; \
    dy = w->s.find.oz[a] - w->s.find.oz[b];

#define ANG() \
    if (dy != 0) \
        a = -catan((dx << 24) / (dy << 12)); \
    else { \
        a = -0x400; \
        if (dx >= 0) \
            a = 0x400; \
    } \
    if (dy > 0) { \
        if (dx >= 0) \
            a += 0x800; \
        else \
            a -= 0x800; \
    }

#define NEG(k) { int t = w->sv[k]; w->sv[k] = -t; }

/* Clears the row masks at w + 0x318, then rotates four corner directions
   by the matrix at cam_obj.mat and projects each onto the plane at
   height -0x1D4C (map_high set) or -0x3A98, setting a bit in a mask for
   each that reaches it. If any does, builds five outline points at w + 0x40
   (x) and w + 0x60 (z), passes the outline's edges to map_mark_line and
   stores their bounding box, offset by the camera position, at w + 0x308 to
   w + 0x314; otherwise that box is cleared. */
void map_find_rows_high(Scratch3F24 *w)
{
    int i;
    int f;
    int s;
    int m;
    int a;
    int dx, dy;
    int *g;

    f = 0;
    for (dy = 0; dy < 0x17; dy++) {
        if (w->s.map.area.box.rows[dy])
            w->s.map.area.box.rows[dy] = 0;
    }
    w->s.map.zero_m.t[2] = 0;
    w->s.map.zero_m.t[1] = 0;
    w->s.map.zero_m.t[0] = 0;
    SetTransMatrix(&w->s.map.zero_m);
    g = &cam_obj.m.pos.vx;
    SetRotMatrix((MATRIX *)(g + 0x2B));
    for (i = 0; i < 4; i++) {
        w->s.find.pz[i] = 0x200;
        w->s.find.px[i] = 0x200;
    }
    w->sv[0] = -MAP_VIEW_X;
    w->sv[1] = -MAP_VIEW_Y;
    w->sv[2] = MAP_VIEW_Z;
    QUAD(0, 0x2000000, 0x4000000)
    NEG(0)
    QUAD(1, 0x20000, 0x40000)
    NEG(0)
    NEG(1)
    QUAD(2, 0x200, 0x400)
    NEG(0)
    QUAD(3, 2, 4)
    w->s.map.area.box.z0 = 0xFF;
    w->s.map.area.box.x0 = 0xFF;
    w->s.map.area.box.z1 = -0xFF;
    w->s.map.area.box.x1 = -0xFF;
    if (f != 0) {
        w->sv[0] = 0;
        w->sv[1] = cam_obj.m.rot.yaw;
        w->sv[2] = 0;
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.zero_m);
        SetRotMatrix(&w->s.map.zero_m);
        w->sv[1] = 0;
        s = (g[1] + 0x3A98000) >> 13;
        {
            short r = SquareRoot0(0x13240000 - s * s);
            w->sv[2] = r;
            s = r;
        }
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = MAP_VIEW_YAW_HIGH;
        w->sv[2] = 0;
        w->s.find.ox[0] = w->view.c.v[0] >> 10;
        w->s.find.oz[0] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = -MAP_VIEW_YAW_HIGH;
        w->sv[2] = 0;
        w->s.find.ox[1] = w->view.c.v[0] >> 10;
        w->s.find.oz[1] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = 0x600;
        w->sv[2] = 0;
        w->s.find.ox[2] = w->view.c.v[0] >> 10;
        w->s.find.oz[2] = -(w->view.c.v[2] >> 10);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        s = abs(g[1] + 0x3A98000);
        if (s < 0x800000)
            s = 0xB54;
        else if (s > 0x2800000)
            s = 0x21FC;
        else
            s = ((((s >> 23) - 1) >> 1) + 1) * 0x21FC + 0x21FC >> 2;
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        w->sv[1] = -0x600;
        w->sv[2] = 0;
        w->s.find.ox[3] = w->view.c.v[0] >> 11;
        w->s.find.oz[3] = -(w->view.c.v[2] >> 11);
        RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
        SetMulMatrix(&w->s.map.cell_m, &w->s.map.zero_m);
        w->sv[1] = 0;
        w->sv[2] = s;
        gte_ldv0(w->sv);
        gte_rtv0tr();
        gte_stlvnl(&w->view);
        i = 0;
        if (f & 0xFF000000)
            i++;
        w->s.find.ox[4] = w->view.c.v[0] >> 11;
        w->s.find.oz[4] = -(w->view.c.v[2] >> 11);
        if (f & 0xFF0000)
            i++;
        if (f & 0xFF00)
            i++;
        if (f & 0xFF)
            i++;
        if (i != 4) {
            for (i = 0; i < 4; i++) {
                if (w->s.find.px[i] != 0x200) {
                    dx = abs(w->s.find.px[i]);
                    dy = abs(w->s.find.pz[i]);
                    i++;
                    m = dx * dx + dy * dy;
                    break;
                }
            }
            for (; i < 4; i++) {
                if (w->s.find.px[i] != 0x200) {
                    s = w->s.find.px[i] * w->s.find.px[i] + w->s.find.pz[i] * w->s.find.pz[i];
                    if (s < m)
                        m = s;
                }
            }
            m = SquareRoot0(m);
            DXY(1, 3)
            ANG()
            w->sv[1] = a;
            w->sv[2] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
            SetRotMatrix(&w->s.map.cell_m);
            w->sv[1] = 0;
            w->sv[2] = m << 10;
            gte_ldv0(w->sv);
            gte_rtv0tr();
            gte_stlvnl(&w->view);
            DXY(2, 4)
            w->s.find.ox[3] += w->view.c.v[0] >> 11;
            w->s.find.oz[3] -= w->view.c.v[2] >> 11;
            ANG()
            w->sv[1] = a;
            w->sv[2] = 0;
            RotMatrixYXZ((SVECTOR *)w->sv, &w->s.map.cell_m);
            SetRotMatrix(&w->s.map.cell_m);
            w->sv[1] = 0;
            w->sv[2] = m << 10;
            gte_ldv0(w->sv);
            gte_rtv0tr();
            gte_stlvnl(&w->view);
            w->s.find.ox[4] += w->view.c.v[0] >> 11;
            w->s.find.oz[4] -= w->view.c.v[2] >> 11;
        }
        for (i = 0; i < 5; i++) {
            if (w->s.map.area.box.x0 > w->s.find.ox[i])
                w->s.map.area.box.x0 = w->s.find.ox[i];
            if (w->s.map.area.box.x1 < w->s.find.ox[i])
                w->s.map.area.box.x1 = w->s.find.ox[i];
            if (w->s.map.area.box.z0 > w->s.find.oz[i])
                w->s.map.area.box.z0 = w->s.find.oz[i];
            if (w->s.map.area.box.z1 < w->s.find.oz[i])
                w->s.map.area.box.z1 = w->s.find.oz[i];
        }
        map_mark_line(w->s.find.ox[0], w->s.find.oz[0], w->s.find.ox[1], w->s.find.oz[1]);
        map_mark_line(w->s.find.ox[0], w->s.find.oz[0], w->s.find.ox[2], w->s.find.oz[2]);
        map_mark_line(w->s.find.ox[1], w->s.find.oz[1], w->s.find.ox[3], w->s.find.oz[3]);
        map_mark_line(w->s.find.ox[3], w->s.find.oz[3], w->s.find.ox[4], w->s.find.oz[4]);
        map_mark_line(w->s.find.ox[4], w->s.find.oz[4], w->s.find.ox[2], w->s.find.oz[2]);
        s = ((g[0] >> 11) + 0x80800) >> 12;
        w->s.map.area.box.x0 += s;
        w->s.map.area.box.x1 += s;
        s = (0x80800 - (g[2] >> 11)) >> 12;
        w->s.map.area.box.z0 += s;
        w->s.map.area.box.z1 += s;
    } else {
        w->s.map.area.box.z1 = 0;
        w->s.map.area.box.x1 = 0;
        w->s.map.area.box.z0 = 0;
        w->s.map.area.box.x0 = 0;
    }
}

#undef QUAD
#undef DXY
#undef ANG
#undef NEG

/* Sets up the sky. Fades the CLUT row 0x1EE towards a colour (from the
   sky_high_colors entry flt_mission_flags & 7 selects, or fog_r, fog_g, fog_b for entry
   0), allocates the
   screen primitives with sys_heap_alloc and fills in both buffers' copies: a
   full-screen POLY_F4, three texture-page changes, flat and Gouraud quads in
   the three colour triples at sky_top_r, sky_mid_r and fog_r, and the
   textured quads of sky_high_quad, sky_body_quads and sky_horizon_quads. */
void sky_init(void)
{
    int i, j;
    POLY_F4 *f;
    POLY_G4 *g;
    POLY_FT4 *t;

    i = flt_mission_flags & 7;
    if (i != 0) {
        u32 c = sky_high_colors[i][2];
        fog_clut_fade(0, 0x1EE, 0x10, c & 0xFF, (c >> 8) & 0xFF, (sky_high_colors[i][2] >> 16) & 0xFF, 0);
    } else {
        fog_clut_fade(0, 0x1EE, 0x10, fog_r, fog_g, fog_b, 0);
    }
    sky_low_f4 = (POLY_F4 *)sys_heap_alloc(0x30);
    sky_low_g4 = (POLY_G4 *)sys_heap_alloc(0x48);
    sky_low_g4_fog = (POLY_G4 *)sys_heap_alloc(0x48);
    sky_high_f4 = (POLY_F4 *)sys_heap_alloc(0x30);
    sky_high_g4 = (POLY_G4 *)sys_heap_alloc(0x48);
    sky_high_g4_fog = (POLY_G4 *)sys_heap_alloc(0x48);
    sky_flash_f4 = (POLY_F4 *)sys_heap_alloc(0x30);
    sky_flash_g4 = (POLY_G4 *)sys_heap_alloc(0x48);
    sky_flash_g4_fog = (POLY_G4 *)sys_heap_alloc(0x48);
    flt_fade_quads = (POLY_F4 *)sys_heap_alloc(0x30);
    flt_fade_tpages = sys_heap_alloc(0x10);
    plr_exhaust_tpages[0] = sys_heap_alloc(0x10);
    plr_exhaust_tpages[1] = sys_heap_alloc(0x10);
    sky_high_quad = (POLY_FT4 *)sys_heap_alloc(0x50);
    for (j = 0; j < 2; j++)
        sky_body_quads[j] = (POLY_FT4 *)sys_heap_alloc(0xF0);
    for (j = 0; j < 2; j++)
        sky_horizon_quads[j] = (POLY_FT4 *)sys_heap_alloc(SKY_BAND_PRIMS * sizeof(POLY_FT4));

    for (i = 0; i < 2; i++) {
        f = &flt_fade_quads[i];
        PRIM_W(f, 4) = 0x2AFFFFFF;
        PRIM_W(f, 0) = 0x05000000;
        f->x0 = 0;
        f->y0 = 0;
        f->x1 = 0x140;
        f->y1 = 0;
        f->x2 = 0;
        f->y2 = 0xF0;
        f->x3 = 0x140;
        f->y3 = 0xF0;
        SetDrawTPage((DR_TPAGE *)(flt_fade_tpages + i * 8), 0, 1, 0x20);
        SetDrawTPage((DR_TPAGE *)(plr_exhaust_tpages[0] + i * 8), 0, 1, 0x20);
        SetDrawTPage((DR_TPAGE *)(plr_exhaust_tpages[1] + i * 8), 0, 1, 0x20);

        f = &sky_low_f4[i];
        PRIM_W(f, 4) = 0x28000000;
        f->r0 = sky_top_r;
        f->g0 = sky_top_g;
        f->b0 = sky_top_b;
        PRIM_W(f, 0) = 0x05000000;

        f = &sky_high_f4[i];
        PRIM_W(f, 0) = 0x05000000;
        *(u_long *)&f->r0 = sky_high_colors[flt_mission_flags & 7][0] | 0x28000000;

        g = &sky_low_g4[i];
        PRIM_W(g, 0) = 0x08000000;
        PRIM_W(g, 4) = 0x38000000;
        g->r0 = sky_top_r;
        g->g0 = sky_top_g;
        g->b0 = sky_top_b;
        g->r1 = sky_top_r;
        g->g1 = sky_top_g;
        g->b1 = sky_top_b;
        g->r2 = sky_mid_r;
        g->g2 = sky_mid_g;
        g->b2 = sky_mid_b;
        g->r3 = sky_mid_r;
        g->g3 = sky_mid_g;
        g->b3 = sky_mid_b;

        g = &sky_high_g4[i];
        j = flt_mission_flags & 7;
        PRIM_W(g, 0) = 0x08000000;
        *(u_long *)&g->r0 = sky_high_colors[j][0] | 0x38000000;
        *(u32 *)&g->r1 = sky_high_colors[j][0];
        *(u32 *)&g->r2 = sky_high_colors[j][1];
        *(u32 *)&g->r3 = sky_high_colors[j][1];

        g = &sky_low_g4_fog[i];
        PRIM_W(g, 4) = 0x38000000;
        g->r0 = sky_mid_r;
        g->g0 = sky_mid_g;
        g->b0 = sky_mid_b;
        g->r1 = sky_mid_r;
        g->g1 = sky_mid_g;
        g->b1 = sky_mid_b;
        PRIM_W(g, 0) = 0x08000000;
        g->r2 = fog_r;
        g->g2 = fog_g;
        g->b2 = fog_b;
        g->r3 = fog_r;
        g->g3 = fog_g;
        g->b3 = fog_b;

        g = &sky_high_g4_fog[i];
        j = flt_mission_flags & 7;
        PRIM_W(g, 0) = 0x08000000;
        *(u_long *)&g->r0 = sky_high_colors[j][1] | 0x38000000;
        *(u32 *)&g->r1 = sky_high_colors[j][1];
        *(u32 *)&g->r2 = sky_high_colors[j][2];
        *(u32 *)&g->r3 = sky_high_colors[j][2];

        f = &sky_flash_f4[i];
        *(u_long *)&f->r0 = 0x28888888;
        PRIM_W(f, 0) = 0x05000000;

        g = &sky_flash_g4[i];
        *(u_long *)&g->r0 = 0x38888888;
        *(u32 *)&g->r3 = 0x888888;
        *(u32 *)&g->r2 = 0x888888;
        *(u32 *)&g->r1 = 0x888888;
        PRIM_W(g, 0) = 0x08000000;

        g = &sky_flash_g4_fog[i];
        PRIM_W(g, 0) = 0x08000000;
        *(u_long *)&g->r0 = 0x38888888;
        *(u32 *)&g->r3 = 0x888888;
        *(u32 *)&g->r2 = 0x888888;
        *(u32 *)&g->r1 = 0x888888;

        t = &sky_high_quad[i];
        *(u32 *)&t->u0 = 0x7A000000;
        *(u32 *)&t->u2 = 0x3F00;
        PRIM_W(t, 0) = 0x09000000;
        *(u_long *)&t->r0 = 0x2E808080;
        *(u32 *)&t->u1 = 0x38003F;
        *(u32 *)&t->u3 = 0x3F3F;

        for (j = 0; j < 6; j++) {
            t = &sky_body_quads[i][j];
            PRIM_W(t, 0) = 0x09000000;
            *(u_long *)&t->r0 = sky_body_colors[j] | 0x2E000000;
            *(u32 *)&t->u0 = sky_body_uv0[j];
            *(u32 *)&t->u1 = 0x38403F;
            *(u32 *)&t->u2 = 0x7F00;
            *(u32 *)&t->u3 = 0x7F3F;
        }

        for (j = 0; j < SKY_BAND_PRIMS; j++) {
            t = &sky_horizon_quads[i][j];
            *(u_long *)&t->r0 = 0x2E808080;
            PRIM_W(t, 0) = 0x09000000;
            switch (j & 3) {
            case 0:
                *(u32 *)&t->u0 = 0x79C00000;
                *(u32 *)&t->u2 = 0x3F00;
                *(u32 *)&t->u1 = 0x3A009B;
                *(u32 *)&t->u3 = 0x3F9B;
                break;
            case 1:
                *(u32 *)&t->u0 = 0x79C04000;
                *(u32 *)&t->u1 = 0x3A409B;
                *(u32 *)&t->u2 = 0x7F00;
                *(u32 *)&t->u3 = 0x7F9B;
                break;
            case 2:
                *(u32 *)&t->u0 = 0x79C08000;
                *(u32 *)&t->u1 = 0x3A809B;
                *(u32 *)&t->u2 = 0xBF00;
                *(u32 *)&t->u3 = 0xBF9B;
                break;
            default:
                *(u32 *)&t->u0 = 0x79C0C000;
                *(u32 *)&t->u1 = 0x3AC09B;
                *(u32 *)&t->u2 = 0xFF00;
                *(u32 *)&t->u3 = 0xFF9B;
                break;
            }
        }
    }
}

#define OT (((DispSlot *)disp_cur_slot)->ot[disp_buf])

/* Draws the sky gradient behind the scene.
   Unless cam_obj.m.pos.vy is -0x3A98000 or &cam_obj.m.rot.pitch is between -0x4BF and
   -0x341: rotates screen offsets by the angle -cam_obj.m.rot.roll and fills the
   primitives for this frame
   (a POLY_F4 and two POLY_G4 from one of three table sets, picked by
   map_high, flt_mission_flags and sky_flash_timer; with flt_mission_flags bit 0x10000 the
   grey lightning set shows when that timer runs out, and sky_thunder_timer
   starts sounds 0x82 and 0x83 or 0x84), plus the six POLY_FT4 of sky_body_quads and the
   POLY_FT4 of sky_high_quad in one mode or the four POLY_FT4 of sky_horizon_quads,
   placed by cam_obj.m.rot.yaw, in the other; links them into the ordering
   table. All of it flat, on the screen, not projected: the pitch moves it
   by pitch * 0x9B9 >> 12 rows (about 0.6 of a pixel for each of the 4096
   to a turn), the height by -(vy >> 19), the yaw the horizon's band by
   (yaw + 0x800) * 0x9C >> 8 columns, each rounded to whole pixels, and the
   roll turns the corners by the GTE's rotation, also to whole pixels. The
   band's quads are 0x9C columns wide, and a turn moves it 16 of them; they
   are placed from the yaw's columns modulo one quad, so each is drawn
   where the next was as the band moves a quad's width. The sky's corners
   and the ground's fall on the same pixels at the horizon. */
void sky_draw(void)
{
    int x[4];
    int y[4];
    SVECTOR v;
    int o[3];
    int h, b, c;
    int lim;
    int i, j, k, n, u;
    POLY_F4 *p3;
    POLY_G4 *p4;
    POLY_G4 *pf;
    POLY_FT4 *q;
    int *m;

    {
        int v = cam_obj.m.pos.vy;
        if (v == -0x3A98000)
            return;
        if (map_high)
            h = v + 0x3A98000;
        else
            h = v;
    }
    lim = 0x148 - abs((h >> 11) / 160);
    if ((unsigned int)(cam_obj.m.rot.pitch + 0x4BF) < 0x17F)
        return;
    m = (int *)&SCRATCH->mat;
    c = -(h >> 19);
    b = cam_obj.m.rot.pitch * 0x9B9 >> 12;
    if (abs(c) > 200) {
        if (c >= 0)
            c = 200;
        else
            c = -200;
        lim = 10;
    }
    v.vy = 0;
    v.vx = 0;
    v.vz = -cam_obj.m.rot.roll;
    RotMatrixYXZ((SVECTOR *)&v, (MATRIX *)m);
    SetRotMatrix((MATRIX *)m);
    m[7] = 0;
    m[6] = 0;
    m[5] = 0;
    SetTransMatrix((MATRIX *)m);
    if (abs(cam_obj.m.rot.pitch) < 0x400)
        v.vy = -0x78;
    else
        v.vy = 0x78;
    v.vx = -0xCD;
    v.vz = 0;
    v.vy += b + c;
    ApplyRotMatrix(&v, (VECTOR *)o);
    v.vx = 0xCD;
    x[0] = o[0] + 0xA0;
    y[0] = o[1] + 0x78;
    ApplyRotMatrix(&v, (VECTOR *)o);
    x[1] = o[0] + 0xA0;
    y[1] = o[1] + 0x78;
    if (map_high && (flt_mission_flags & 7)) {
        p3 = &sky_high_f4[disp_buf];
        p4 = &sky_high_g4[disp_buf];
        pf = &sky_high_g4_fog[disp_buf];
    } else {
        p3 = &sky_low_f4[disp_buf];
        p4 = &sky_low_g4[disp_buf];
        pf = &sky_low_g4_fog[disp_buf];
    }
    if ((flt_mission_flags & 0x10000) && flt_phase != 0x40) {
        if (map_high) {
            sky_flash_timer++;
            sky_thunder_timer++;
        } else {
            if (sys_frame_count > sky_flash_timer) {
                p3 = &sky_flash_f4[disp_buf];
                p4 = &sky_flash_g4[disp_buf];
                pf = &sky_flash_g4_fog[disp_buf];
                sky_flash_timer = sys_frame_count + rand() / 72 % 450 + 0x96;
            }
            if (sys_frame_count > sky_thunder_timer) {
                snd_play(0x82, 100, 100);
                snd_play((sys_frame_count & 1) ? 0x83 : 0x84, 100, 100);
                sky_thunder_timer = sky_flash_timer + 0x1E;
            }
        }
    }
    if (lim < cam_obj.m.rot.pitch && cam_obj.m.rot.pitch < 0x800 - lim) {
        p3->x0 = 0;
        p3->y0 = 0;
        p3->x1 = 0x140;
        p3->y1 = 0;
        p3->x2 = 0;
        p3->y2 = 0xF0;
        p3->x3 = 0x140;
        p3->y3 = 0xF0;
        if (map_high) {
            v.vz = 0;
            v.vx = 0;
            if (abs(cam_obj_w[4]) <= 0x400)
                v.vy = -0x26E;
            else
                v.vy = 0x26E;
            v.vy += b;
            ApplyRotMatrix(&v, (VECTOR *)o);
            q = &sky_high_quad[disp_buf];
            q->x0 = o[0] + 0x80;
            q->y0 = o[1] + 0x58;
            q->x1 = o[0] + 0xBF;
            q->y1 = o[1] + 0x58;
            q->x2 = o[0] + 0x80;
            q->y2 = o[1] + 0x97;
            q->x3 = o[0] + 0xBF;
            q->y3 = o[1] + 0x97;
            addPrim(OT, q);
            SCRATCH_PTR(sv)->vz = 0;
            SCRATCH_PTR(sv)->vx = 0;
            if (!(flt_mission_flags & 0x800)) {
                for (i = 0; i < 6; i++) {
                    int s = sky_body_offsets[i];
                    int d = (cam_obj.m.rot.pitch << 8) / (0x40000 / s);
                    s -= d;
                    if (abs(cam_obj.m.rot.pitch) <= 0x400)
                        SCRATCH_PTR(sv)->vy = s - 0x26E;
                    else
                        SCRATCH_PTR(sv)->vy = 0x26E - s;
                    SCRATCH_PTR(sv)->vy += b;
                    ApplyRotMatrix(&SCRATCH->sv, &SCRATCH->vec);
                    q = sky_body_quads[disp_buf] + i;
                    {
                        int d = (sky_body_sizes[i] >> 1) - 0xA0;
                        q->x0 = SCRATCH_PTR(vec)->vx - d;
                    }
                    {
                        int d = (sky_body_sizes[i] >> 1) - 0x78;
                        q->y0 = SCRATCH_PTR(vec)->vy - d;
                    }
                    {
                        int t = sky_body_sizes[i];
                        int d = (t >> 1) - 0xA0;
                        int e;
                        e = SCRATCH_PTR(vec)->vx - d - 1;
                        q->x1 = e + t;
                    }
                    {
                        int d = (sky_body_sizes[i] >> 1) - 0x78;
                        q->y1 = SCRATCH_PTR(vec)->vy - d;
                    }
                    {
                        int d = (sky_body_sizes[i] >> 1) - 0xA0;
                        q->x2 = SCRATCH_PTR(vec)->vx - d;
                    }
                    {
                        int t = sky_body_sizes[i];
                        int d = (t >> 1) - 0x78;
                        int e;
                        e = SCRATCH_PTR(vec)->vy - d - 1;
                        q->y2 = e + t;
                    }
                    {
                        int t = sky_body_sizes[i];
                        int d = (t >> 1) - 0xA0;
                        int e;
                        e = SCRATCH_PTR(vec)->vx - d - 1;
                        q->x3 = e + t;
                    }
                    {
                        int t = sky_body_sizes[i];
                        int d = (t >> 1) - 0x78;
                        int e;
                        e = SCRATCH_PTR(vec)->vy - d - 1;
                        q->y3 = e + t;
                    }
                    addPrim(OT, q);
                }
            }
        }
    } else {
        if (abs(cam_obj.m.rot.pitch) < 0x400)
            v.vy = -0x190;
        else
            v.vy = 0x190;
        v.vx = -0xCD;
        v.vz = 0;
        v.vy += b + c;
        ApplyRotMatrix(&v, (VECTOR *)o);
        p3->x0 = o[0] + 0xA0;
        p3->y0 = o[1] + 0x78;
        v.vx = 0xCD;
        ApplyRotMatrix(&v, (VECTOR *)o);
        p3->x1 = o[0] + 0xA0;
        p3->y1 = o[1] + 0x78;
        p3->x2 = x[0];
        p3->y2 = y[0];
        p3->x3 = x[1];
        p3->y3 = y[1];
    }
    p4->x0 = x[0];
    p4->y0 = y[0];
    p4->x1 = x[1];
    p4->y1 = y[1];
    v.vy = b + c;
    v.vx = -0xCD;
    v.vz = 0;
    ApplyRotMatrix(&v, (VECTOR *)o);
    p4->x2 = o[0] + 0xA0;
    p4->y2 = o[1] + 0x78;
    v.vx = 0xCD;
    ApplyRotMatrix(&v, (VECTOR *)o);
    p4->x3 = o[0] + 0xA0;
    p4->y3 = o[1] + 0x78;
    pf->x0 = p4->x2;
    pf->y0 = p4->y2;
    pf->x1 = p4->x3;
    pf->y1 = p4->y3;
    v.vy = SKY_FOG_DEPTH(h / 0xB8000 - 4);
    if (abs(cam_obj.m.rot.pitch) < 0x400)
        v.vy = -v.vy;
    v.vx = -0xCD;
    v.vz = 0;
    v.vy += b + c;
    ApplyRotMatrix(&v, (VECTOR *)o);
    pf->x2 = o[0] + 0xA0;
    pf->y2 = o[1] + 0x78;
    v.vx = 0xCD;
    ApplyRotMatrix(&v, (VECTOR *)o);
    pf->x3 = o[0] + 0xA0;
    pf->y3 = o[1] + 0x78;
    {
        u32 *ot = OT;
        addPrim(ot + 2, p4);
        addPrim(ot + 2, pf);
        addPrim(ot + 2, p3);
    }
    if (flt_mission_flags & 0x8000)
        return;
    if (map_high)
        return;
    j = cam_obj_w[5] % 0x1000 - 0x80;
    if (j < 0)
        j = cam_obj_w[5] % 0x1000 + 0xF80;
    if (j >= 0x1000)
        j -= 0x1000;
    j >>= 8;
    if (abs(cam_obj_rot[0]) >= 0x400)
        j = (j + 8) & 0xF;
    k = ((cam_obj_w[5] + 0x800) * 0x9C >> 8) % 0x9C;
    if (k >= 0x4E)
        k -= 0x9C;
    k = SKY_BAND_START - k;
    for (n = 0, u = 0; n < SKY_BAND_QUADS; u += 0x9C, n++) {
        q = sky_horizon_quads[disp_buf] + SKY_BAND_PRIM(j, n);
        if (abs(cam_obj.m.rot.pitch) < 0x400) {
            v.vx = k + u;
            v.vy = -0x40;
        } else {
            v.vx = -u - k;
            v.vy = 0x40;
        }
        v.vz = 0;
        v.vy += b + c;
        ApplyRotMatrix(&v, (VECTOR *)o);
        x[0] = o[0] + 0xA0;
        y[0] = o[1] + 0x78;
        if (abs(cam_obj.m.rot.pitch) < 0x400)
            v.vx = k + u + 0x9C;
        else
            v.vx = -u - k - 0x9C;
        ApplyRotMatrix(&v, (VECTOR *)o);
        x[1] = o[0] + 0xA0;
        y[1] = o[1] + 0x78;
        if (abs(cam_obj.m.rot.pitch) < 0x400)
            v.vx = k + u;
        else
            v.vx = -u - k;
        v.vy = b + c;
        v.vz = 0;
        ApplyRotMatrix(&v, (VECTOR *)o);
        x[2] = o[0] + 0xA0;
        y[2] = o[1] + 0x78;
        if (abs(cam_obj.m.rot.pitch) < 0x400)
            v.vx = k + u + 0x9C;
        else
            v.vx = -u - k - 0x9C;
        ApplyRotMatrix(&v, (VECTOR *)o);
        x[3] = o[0] + 0xA0;
        y[3] = o[1] + 0x78;
        q->x0 = x[0];
        q->y0 = y[0];
        q->x1 = x[1];
        q->y1 = y[1];
        q->x2 = x[2];
        q->y2 = y[2];
        q->x3 = x[3];
        q->y3 = y[3];
        addPrim(OT, q);
        j++;
        if (j >= 0x10)
            j = 0;
    }
}

#undef OT

// Ends the flight with result 3 or moves flt_phase to state 0x40 or 0x100; called in the plr_stage states 1, 3, 5 and 6 of plr_flight.c; the states are not identified.
/* Either ends the flight (sys_mode_done = 1, sys_next_mode = 3) or switches
   flt_phase to 0x100 (mission flag 0x02000000 of pad_pressed set) or to 0x40
   once flt_phase_time passes 0x14A frames (0x41A in mission 0x1F, 0x36B in
   Europe; no limit when a0 is 0), calling demo_replay_clear on the way into
   0x40. */
int flt_check_end(int a0) {
    int a2;
    int a1;
    int state;
    int v;
    int c;

    /* PERFRAME(timer): the closing view lasts 0x14A steps of the phase (11
       s; 35 s in mission 0x1F, with the PAL releases' own count), and the
       replay can be asked for from step 0x1F (1 s). */
    a2 = 0x14A;

    a1 = 4;
    if (flt_phase == a1) {
        a1 = 1;
    } else if (flt_phase == 0x40) {
        if (flt_phase_before_replay == a1)
            a1 = 1;
        else
            a1 = 0;
    } else {
        a1 = 0;
    }

    if (flt_mission == 0x1F && flt_phase == 4
        && !(game_state->events & 1)) {
        a2 = NTSC_PAL(0x41A, 0x36B);
        if (pad_raw == 0x802F) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
    }

    if (a0 == 0)
        a2 = 0xFFFF;

    if ((pad_pressed & 0x02000000) && flt_start_locked == 0) {
        if (a1 == 0) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
        if (plr_land_flags & 0x01000000) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
        if (!(flt_mission_flags & 0x100)) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
        if (flt_phase == 0x40)
            demo_replay_clear();
        flt_phase = 0x100;
        plr_stage_time = 0;
        plr_stage = 0;
        flt_phase_time = 0;
        plr_muzzle_flash[0].flags = 0;
        RETURN_UNSET;
    }

    state = flt_phase;
    c = 0x40;
    if (state == c)
        RETURN_UNSET;

    v = flt_phase_time;
    if (a2 < v) {
        if (flt_mission_flags & 0x800000) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
        if (flt_ending) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
        if (plr_land_flags & 0x01000000) {
            sys_mode_done = 1;
            sys_next_mode = 3;
            RETURN_UNSET;
        }
    } else {
        if (!(pad_raw & 0x20))
            RETURN_UNSET;
        if (v < 0x1F)
            RETURN_UNSET;
        if (flt_ending)
            RETURN_UNSET;
        if (flt_mission_flags & 0x800000)
            RETURN_UNSET;
        if (plr_land_flags & 0x01000000)
            RETURN_UNSET;
    }

    flt_phase_before_replay = state;
    flt_phase = c;
    plr_stage_time = 0;
    plr_stage = 0;
    flt_phase_time = 0;
    demo_replay_clear();
}


/* Prints the on/off word for flag bit a of flt_options at (FONT_CUR->x, y)
   (pause_str_on when set, pause_str_off when clear). When a is the selected item
   1 << v the line is highlighted (colour 2, then 7) and, while a key of
   0xA060 is pressed in pad_raw_pressed, the bit is toggled. Declared int with no
   return value: the exit delay slot stays empty. */
int pause_draw_toggle(int a, int y, int v)
{
    v = 1 << v;

    if (a == v) {
        if (pad_raw_pressed & 0xA060)
            flt_options ^= a;
        FONT_CUR->color = 2;
    }
    if (flt_options & a)
        font_print_ascii(USA_FRA_GER("ON", "OUI", "AN"), FONT_CUR->x, y);
    else
        font_print_ascii(USA_FRA_GER("OFF", "NON", "AUS"), FONT_CUR->x, y);
    if (a == v)
        FONT_CUR->color = 7;
}


/* Fills the first twelve words of the record out from ctrl (with bit 0x100
   set) and the ten arguments, several of them shifted left by 11; words 0x28
   and 0x2C are derived from word 8. */
void map_obj_init(char *out0, int ctrl, int a2, int a3,
                   int p4, int p5, int p6, int p7,
                   int p8, int p9, int p10)
{
    MapObj *out = (MapObj *)out0;

    out->cell_x = a2;
    out->flags = ctrl | 0x100;
    out->cell_z = a3;
    {
        int a = (out->cell_x - 0x80) * 4096;
        int b = p4 + 0x800;
        out->x = (a + b) << 11;
    }
    out->y = -p6 << 11;
    {
        int a = (0x80 - a3) * 4096;
        int b = p5 - 0x800;
        out->z = (a - b) << 11;
    }
    out->model = p7;
    out->half_x = (p8 >> 1) + 0x14;
    out->half_z = (p9 >> 1) + 0x14;
    {
        int t = out->y;
        out->y_max = t;
        out->y_min = t - ((p10 + 0x14) << 11);
    }
}

/* The pause menu's selected item; in .sdata after pause_draw_toggle's strings. */
int pause_cursor = 0;

/* Returns the first of the 64 entries of obj_table in use (flags 0x100
   set, 0x100000 clear) of another group (bits 0xF0000) than a[18] whose
   position b[9..11] lies within a size-dependent distance of a[0..2] on each
   axis, or -1. */
int col_find_obj(int *a)
{
    int i;
    int thr;
    int *p = a;

    for (i = 0; i < 64; i++) {
        int *b;
        int w = obj_table[i]->flags;

        if ((w & 0x100100) != 0x100)
            continue;
        if ((w & 0xF0000) == (a[18] & 0xF0000))
            continue;
        switch ((w & 0xC000) >> 14) {
        case 1:
            thr = 0x40000;
            break;
        case 2:
            thr = 0x80000;
            break;
        case 3:
            thr = 0xC0000;
            break;
        default:
            thr = 0x20000;
            break;
        }
        b = (int *)obj_table[i];
        if (abs(p[0] - b[9]) > thr)
            continue;
        if (abs(p[1] - b[10]) > thr)
            continue;
        if (abs(p[2] - b[11]) > thr)
            continue;
        return i;
    }
    return -1;
}

/* Searches the 64 entries of obj_table for one in use (flags 0x100 set,
   0x100000 clear) of another group than a whose position lies within a
   size-dependent distance of a's position a[1..3], also trying that position
   moved by +-(a[9..11] << 11) and by -a[5..7]. Writes the difference from
   the entry (first test) or the moved position (the others) to out[0..2] and
   returns the entry index, or -1. */
int col_find_obj_swept(int *a, int *out)
{
    int *p;
    int i;
    int t9, t6, t7;
    int lim, mask;

    p = a + 1;
    lim = 0x25E800;
    i = 0;
    mask = 0xF0000;
    t9 = a[9] << 11;
    t6 = a[10] << 11;
    t7 = a[11] << 11;
    for (; i < 64; i++) {
        int *b = (int *)obj_table[i];
        int *q;
        int thr;
        int dx, adx, ady, adz;
        int x;

        if ((b[0] & 0x100100) != 0x100)
            continue;
        if (!(b[0] & 0x100))
            continue;
        if ((b[0] & mask) == (a[0] & mask))
            continue;
        switch ((b[0] & 0xC000) >> 14) {
        case 1:
            thr = 0x40000;
            break;
        case 2:
            thr = 0x80000;
            break;
        case 3:
            thr = 0xC0000;
            break;
        default:
            thr = 0x20000;
            break;
        }
        q = b + 9;
        dx = p[0] - b[9];
        adx = abs(dx);
        if (adx > lim)
            continue;
        ady = abs(p[1] - b[10]);
        if (ady > lim)
            continue;
        adz = abs(p[2] - b[11]);
        if (adz > lim)
            continue;
        if (adx <= thr && ady <= thr && adz <= thr) {
            out[0] = dx;
            out[1] = p[1] - b[10];
            out[2] = p[2] - b[11];
            return i;
        }
        {
            int x2;

            x2 = p[0] + t9;
            if (abs(x2 - q[0]) <= thr && abs(p[1] + t6 - q[1]) <= thr && abs(p[2] + t7 - q[2]) <= thr) {
                out[0] = x2;
                out[1] = p[1] + t6;
                out[2] = p[2] + t7;
                return i;
            }
        }
        {
            int x3;

            x3 = p[0] - t9;
            if (abs(x3 - q[0]) <= thr && abs(p[1] - t6 - q[1]) <= thr && abs(p[2] - t7 - q[2]) <= thr) {
                out[0] = x3;
                out[1] = p[1] - t6;
                out[2] = p[2] - t7;
                return i;
            }
        }
        x = p[0] - a[5];
        if (abs(x - q[0]) > thr)
            continue;
        if (abs(p[1] - a[6] - q[1]) > thr)
            continue;
        if (abs(p[2] - a[7] - q[2]) > thr)
            continue;
        out[0] = x;
        out[1] = p[1] - a[6];
        out[2] = p[2] - a[7];
        return i;
    }
    return -1;
}

/* Distance between the points a and b in units of 0x800: exact from the
   squares while the sum of the axis distances is at most 0xAFFF, from
   units of 0x4000 up to 0x57FFF, and 0x100000 beyond. */
int vec_distance(int *a, int *b)
{
    int dx = a[0] - b[0];
    int dy = a[1] - b[1];
    int dz = a[2] - b[2];
    int x = dx >> 11;
    int y = dy >> 11;
    int z = dz >> 11;
    int r;
    int s = abs(x) + abs(y) + abs(z);

    if (s <= 0xAFFF) {
        r = SquareRoot0(x * x + y * y + z * z);
    } else if (s > 0x57FFF) {
        r = 0x100000;
    } else {
        x = dx >> 14;
        y = dy >> 14;
        z = dz >> 14;
        r = SquareRoot0(x * x + y * y + z * z) << 3;
    }
    return r;
}

/* Tests the position pos against the world: the boxes of the map_objs
   records on its map tile (3), two mission-specific volumes (0), the tile's
   0x5907 record and height grid (1, 2 or 3 by the tile number against
   col_tile_kind1_end and col_tile_kind2_end) and, when flt_phase bit 0 is set, the 64
   obj_table objects other than self's group (3). Returns 0 when clear.
   mode 0 adds a 0x20000 margin to the heights. */
int col_test_world(int self, int *pos, int mode) {
    int gx, gz;
    int i;
    MapObj *o;
    u32 f;
    int dx, dz;
    int hit;
    int c;
    short *t;
    int lim, y;
    int ax, az, ix, iz, cz;
    intptr_t bz;
    intptr_t bx;
    int r;
    int *q;
    int g;
    intptr_t base;
    intptr_t c4;
    intptr_t cb;
    intptr_t v;
    short *sp;

    hit = 0;
    gx = ((pos[0] >> 11) + 0x80000) >> 12;
    gz = (0x81000 - (pos[2] >> 11)) >> 12;
    if (gx < 0)
        gx &= 7;
    else if (gx >= 0x100)
        gx = (gx & 7) + 0xF8;
    if (gz < 0)
        gz &= 7;
    else if (gz >= 0x100)
        gz = (gz & 7) + 0xF8;

    if (map_obj_count != 0) {
        for (i = 0; i < map_obj_count; i++) {
            o = (MapObj *)(i * 0x48 + (intptr_t)map_objs);
            f = o->flags;
            if ((f & 0x100100) != 0x100)
                continue;
            if (gx != o->cell_x)
                continue;
            if (gz != o->cell_z)
                continue;
            if (!((u32)pos[1] > (u32)o->y_min))
                continue;
            if (!((u32)pos[1] < (u32)o->y_max))
                continue;
            /* FAKE(block): the wrapper weights these references; without it pos and i
               take each other's registers */
            do {
            dx = (o->x - pos[0]) >> 11;
            dz = (o->z - pos[2]) >> 11;
            } while (0);
            if (f & 0x40000000) {
                RotMatrixYXZ((SVECTOR *)&o->rot_x, &SCRATCH->mat);
                TransposeMatrix(&SCRATCH->mat, &SCRATCH->inv);
                SetRotMatrix(&SCRATCH->inv);
                SCRATCH->inv.t[2] = 0;
                SCRATCH->inv.t[1] = 0;
                SCRATCH->inv.t[0] = 0;
                SetTransMatrix(&SCRATCH->inv);
                SCRATCH->sv.vx = dx;
                SCRATCH->sv.vy = 0;
                SCRATCH->sv.vz = dz;
                RotTrans(&SCRATCH->sv, &SCRATCH->vec, &SCRATCH->flag);
                dx = SCRATCH->vec.vx;
                dz = SCRATCH->vec.vz;
            }
            if ((u32)(dx < 0 ? -dx : dx) < (u32)o->half_x && (u32)(dz < 0 ? -dz : dz) < (u32)o->half_z)
                return 3;
        }
    }

    if (flt_mission == 0x19 && gx == 0x8E && (u32)(gz - 0x8B) < 7) {
        if ((u32)(pos[1] + 0x225FFF) <= 0x16FFFE && (u32)(pos[0] + 0xF8CC3FFF) <= 0x18FFFE &&
            (u32)(pos[2] + 0x81C7FFF) <= 0x2BA5FFE)
            return 0;
    }
    if (flt_mission == 0x21 && (obj_table[2]->flags & 0x100) && gx == 0x74 && (u32)(gz - 0x71) < 8 &&
        (u32)(pos[1] + 0x117FFF) <= 0x117FFE && (u32)(pos[0] + 0x5CBBFFF) <= 0x1827FE &&
        (u32)(pos[2] + 0xFBD637FF) <= 0x39377FE) {
        MapObj *a = map_objs;
        if (!(a[1].flags & 0x400)) {
            a[1].flags |= 0x400;
            a[2].flags |= 0x400;
        }
        return 0;
    }

    c = map_cells[(gz << 8) + gx];
    c4 = c * 4;
    t = map_models[c];
    if (c == 0 || t[3] != 0x5907) {
        if (flt_mission_flags & 0x400)
            return 2;
        lim = mode ? 0 : -0x20000;
        if (lim < pos[1])
            hit = c;
    } else {
        lim = t[0] << 12;
        if (mode == 0)
            lim -= 0x20000;
        y = pos[1];
        if (lim < y) {
            hit = c;
        } else {
            lim = t[1] << 12;
            if (mode == 0)
                lim -= 0x20000;
            if (lim < y) {
                ax = (pos[0] >> 11) + 0x180000;
                ix = (ax / 512) & 7;
                az = 0x181000 - (pos[2] >> 11);
                iz = (az / 512) & 7;
                bx = (ax / 128) & 3;
                bz = ((az / 128) << 2) & 0xC;
                base = (intptr_t)sys_parts[5];
                v = base + c4;
                v = *(int *)(v + 4);
                sp = (short *)(v + base + (iz * 8 + ix) * 2);
                cz = *sp;
                cb = (intptr_t)sys_parts[6];
                lim = -(*(unsigned char *)((cz << 4) + cb + bz + bx) << 16);
                if (mode == 0)
                    lim -= 0x20000;
                if (lim < y)
                    hit = c;
            }
        }
    }

    if (hit != 0) {
        if (hit < col_tile_kind1_end) {
            lim = t[0] << 12;
            if (lim > 0)
                lim = 0;
            lim -= 0x20000;
            if (lim < pos[1]) return 1;
        }
        if (hit < col_tile_kind2_end)
            return 2;
        return 3;
    }

    if (flt_phase & 1) {
        for (i = 0; i < 64; i++) {
            g = obj_table[i]->flags;
            if ((g & 0x8000100) == 0x8000100 && (self & 0xF0000) != (g & 0xF0000)) {
                switch ((g & 0xC000) >> 14) {
                case 1:
                    r = 0x40000;
                    break;
                case 2:
                    r = 0x80000;
                    break;
                case 3:
                    r = 0xC0000;
                    break;
                default:
                    r = 0x20000;
                    break;
                }
                q = (int *)obj_table[i];
                if (abs(pos[0] - q[9]) <= r && abs(pos[1] - q[10]) <= r && abs(pos[2] - q[11]) <= r)
                    return 3;
            }
        }
    }
    return 0;
}

/* Height of the map tile under position p: the tile's height field when it carries the 0x5907 tag, else a default. */
int map_tile_height(int *p) {
    int x = ((p[0] >> 11) + 0x80000) >> 12;
    int y = (0x81000 - (p[2] >> 11)) >> 12;
    int t;
    short *q;
    if (x < 0) {
        x &= 7;
    } else if (x >= 0x100) {
        x = (x & 7) + 0xF8;
    }
    if (y < 0) {
        y &= 7;
    } else if (y >= 0x100) {
        y = (y & 7) + 0xF8;
    }
    t = map_cells[(y << 8) + x];
    if (t == 0 || (q = map_models[t])[3] != 0x5907)
        return -0x20000;
    return (q[1] << 12) - 0x20000;
}

/* Lookup at the position p: the map tile under it, its 0x5907 record from
   map_models, then a cell of the tile's 8x8 grid in sys_parts[5] and a byte of
   that cell's 16 in sys_parts[6]. Returns the lower of the record's level and
   the negated byte minus 0x20000, or
   -0x20000 without a record. The scratch variable v holds the record
   address first and the result later. */
int map_ground_height(int *p)
{
    int x, z;

    intptr_t t0;
    unsigned char tile;
    short *q;
    short *sp;
    int A, C, t1;
    int row, col;
    intptr_t lo;
    intptr_t hi;
    int gridval;
    intptr_t base;
    intptr_t off;
    intptr_t colorbase;
    intptr_t v;
    unsigned char color;

    x = (0x80000 + (p[0] >> 11)) >> 12;
    z = (0x81000 - (p[2] >> 11)) >> 12;

    if (x < 0)
        x &= 7;
    else if (x >= 0x100)
        x = (x & 7) + 0xF8;

    if (z < 0)
        z &= 7;
    else if (z >= 0x100)
        z = (z & 7) + 0xF8;

    tile = map_cells[(z << 8) + x];
    t0 = tile * 4;
    q = map_models[tile];

    if ((colorbase = tile) == 0 || q[3] != 0x5907)
        return -0x20000;

    A = (p[0] >> 11) + 0x180000;
    t1 = ((int)q[0]) << 12;
    col = (A / 512) & 7;
    C = 0x181000 - (p[2] >> 11);

    row = (C / 512) & 7;
    lo = (A / 128) & 3;
    hi = ((C / 128) << 2) & 0xC;

    base = (intptr_t)sys_parts[5];
    v = base + t0;
    off = *(int *)(v + 4);
    sp = (short *)(off + base + (row * 8 + col) * 2);
    gridval = *sp;

    colorbase = (intptr_t)sys_parts[6];
    color = *(unsigned char *)((gridval << 4) + colorbase + hi + lo);

    v = -((int)color << 16);
    if (v < t1)
        return v - 0x20000;
    return t1 - 0x20000;
}

/* Distance from p1 to p2 (units of 0x800, 0x100000 when far), and in p3[0]
   and p3[1] the pitch and heading of p2 as seen from p1 in the frame turned
   by the angles p0. */
int vec_local_angles(int *p0, int *p1, int *p2, short *p3)
{
    int m[4];
    short v[4];
    int k1[8];
    int k2[8];
    int tmp[2];
    int dx, dy, dz;
    int d;
    int dist;
    int val;

    v[0] = p0[0];
    v[1] = p0[1];
    v[2] = p0[2];
    RotMatrixYXZ((SVECTOR *)v, (MATRIX *)k1);
    TransposeMatrix((MATRIX *)k1, (MATRIX *)k2);
    SetRotMatrix((MATRIX *)k2);
    k1[5] = k1[6] = k1[7] = 0;
    SetTransMatrix((MATRIX *)k1);

    dx = (p1[0] >> 11) - (p2[0] >> 11);
    dy = (p1[1] >> 11) - (p2[1] >> 11);
    dz = (p1[2] >> 11) - (p2[2] >> 11);

    d = (dx >= 0 ? dx : -dx);
    d += (dy >= 0 ? dy : -dy);
    d += (dz >= 0 ? dz : -dz);

    if (d > 0xAFFF) {
        dist = 0x100000;
    } else {
        dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    }

    if (dist > 0x7FFF) {
        v[0] = dx >> 5;
        v[1] = dy >> 5;
        v[2] = dz >> 5;
    } else {
        v[0] = dx;
        v[1] = dy;
        v[2] = dz;
    }

    RotTrans((SVECTOR *)v, (VECTOR *)m, (long *)tmp);

    dx = -m[0];
    dz = m[2];
    dy = m[1];

    tmp[0] = SquareRoot0(dx * dx + dz * dz);
    if (tmp[0] == 0)
        tmp[0] = 1;

    p3[0] = catan((dy << 12) / tmp[0]);
    if (dz == 0)
        dz = 1;

    val = -catan((dx << 12) / dz);
    p3[1] = val;
    if (dz >= 0) {
        if (dx >= 0)
            val += 0x800;
        else
            val -= 0x800;
        p3[1] = val;
    }

    return dist;
}

/* Clamps x to 0..0x7F through a temporary. */
#define CLIP7F(x)                \
    do {                         \
        int r_;                  \
        if ((x) >= 0) {          \
            if ((x) < 0x80)      \
                r_ = (x);        \
            else                 \
                r_ = 0x7F;       \
        } else                   \
            r_ = 0;              \
        (x) = r_;                \
    } while (0)

/* Plays sound id with a pair of 0..0x7F levels: vol less the distance term
 * from vec_local_angles, split by the returned angle; silent beyond range. */
int snd_play_at(int id, int vol, void *pos)
{
    short ang[4];
    int r, h, h0, l, a, b;

    r = vec_local_angles(&cam_obj.m.rot.pitch, &cam_obj.m.pos.vx, pos, ang);
    if (r > 0x8000)
        RETURN_UNSET;
    b = vol - (r >> 8);
    h0 = abs(ang[1] + 0x400);
    if (h0 > 0x800)
        h = 0x1000 - h0;
    else
        h = h0;
    l = 0x800 - h;
    if (h > 0x600)
        h = 0x600;
    if (l > 0x600)
        l = 0x600;
    a = (b * l) >> 10;
    b = (b * h) >> 10;
    CLIP7F(a);
    CLIP7F(b);
    if (a > 0 || b > 0)
        snd_play(id, a, b);
}


/* Sets the left and right levels (0..0x7F) of the voice playing sound 0x1C:
 * vol less the distance term from vec_local_angles, split by the returned
 * angle. */
int snd_pan_1c_at(int vol, void *pos)
{
    short ang[4];
    int r, h, h0, l, a, b;

    r = vec_local_angles(&cam_obj.m.rot.pitch, &cam_obj.m.pos.vx, pos, ang);
    b = vol - (r >> 6);
    h0 = abs(ang[1] + 0x400);
    if (h0 > 0x800)
        h = 0x1000 - h0;
    else
        h = h0;
    l = 0x800 - h;
    if (h > 0x600)
        h = 0x600;
    if (l > 0x600)
        l = 0x600;
    a = (b * l) >> 10;
    b = (b * h) >> 10;
    CLIP7F(a);
    CLIP7F(b);
    if (a > 0 || b > 0)
        snd_set_volume(0x1C, a, b);
}

/* Runs a sequence of setup steps, sets flt_mission and flt_mission_flags from byte
   3 of the record at sys_parts[8], uploads an eight-entry table (3, with 0x880 at index 3)
   through disp_init_slots, sizes the buffer at replay_fx_buf from the memory left
   below 0x138800 (at most 210 units of 0x480 bytes), clears the counters and
   installs sys_vsync_cb as the vertical-blank callback before showing the
   display. */
void flt_init(void)
{
    int arr[8];
    int i;
    int fill;
    int idx;
    int val;
    int n;
    int result;
    char *p;

    flt_init_globals();
    sys_load_mode();

    idx = *((u8 *)sys_parts[8] + 3);
    val = mission_flags_tbl[idx];
    flt_mission = idx;
    flt_mission_flags = val;

    flt_init_gfx();
    sys_reset_state();
    flt_init_options();
    flt_init_pause();

    fill = 3;
    for (i = 7; i >= 0; i--)
        arr[i] = fill;

    i = 0x880;
    arr[3] = i;

    disp_init_slots(disp_w, disp_h, 8, (intptr_t)arr);

    flt_init_slots();
    disp_slots_setup();
    flt_load_env();
    cam_init();
    flt_link_data();
    sky_init();
    flt_init_fog_cluts();
    flt_init_objects();

    n = plr_actor->model;
    hud_init(plr_ac_specs[n].hud_kind);

    debrief_log_init();

    fill = 0x30;
    result = (u32)(0x138800 - sys_heap_used) / 24 / fill;

    plr_stage_time = 0;
    plr_stage = 0;
    flt_phase_time = 0;
    replay_fx_per_frame = fill;
    flt_phase = 2;
    replay_capacity = result;
    if (result >= 0xD3)
        replay_capacity = 0xD2;

    {
        int m = 0x480;
        p = sys_heap_alloc(replay_capacity * m);
    }
    replay_fx_buf = p;
    replay_fx_events = (Rec24 *)p;

    replay_start = 0;
    demo_replay_frame = 0;
    flt_ending = 0;
    replay_rec_total = 0;
    replay_fx_count = 0;
    flt_phase_before_replay = 0;
    demo_replay_view = 0;
    replay_frames = 0;
    demo_replay_view_prev = 0;
    flt_start_locked = 0;

    VSyncCallback((void (*)(void))sys_vsync_cb);

    PutDrawEnv(&((DispSlot *)disp_cur_slot)->env[disp_buf]);
    PutDispEnv((DISPENV *)sys_draw_ctx);
    SetDispMask(1);
}

/* Sets the 320x240 display size, clears six counters and resets the heap
   mark sys_heap_used to sys_heap_mark. */
void flt_init_globals(void) { disp_w = 0x140; dbg_count_5 = 0; dbg_count_4 = 0; dbg_count_3 = 0; dbg_count_2 = 0; dbg_count_1 = 0; dbg_count_0 = 0; disp_interlace = 0; disp_h = 0xF0; sys_heap_used = sys_heap_mark; }

/* Sets up both display environments and the geometry offset, then allocates
   the two frames' primitive pools (POLY_F3, F4, FT3, FT4, GT3, GT4), writes
   each packet's length and code, and points the prim_*_next cursors at this
   frame's pools. */
void flt_init_gfx(void)
{
    char *env;
    char *p;
    int i;
    int j;
    int k;
    char *a, *b, *c, *d, *e, *f;
    int idx;

    env = (char *)&sys_draw_ctxs[1];
    SetDefDispEnv((DISPENV *)env, 0, 0, disp_w, disp_h);
    if (disp_interlace == 0) {
        SetDefDispEnv((DISPENV *)(env - sizeof(DispBuf)), 0, disp_h, disp_w, disp_h);
    } else {
        SetDefDispEnv((DISPENV *)(env - sizeof(DispBuf)), 0, 0, disp_w, disp_h);
        sys_draw_ctxs[1].disp.isinter = 1;
        sys_draw_ctxs[0].disp.isinter = 1;
    }
    opt_apply_screen_offset();
    i = 0;
    p = (char *)sys_draw_ctxs;
    SetGeomOffset(disp_w / 2, disp_h / 2);
    SetGeomScreen(0x180);
    sys_prim_ofs = 0;
    do {
        ((DispBuf *)p)->buf = sys_heap_alloc(0x2000);
        i++;
        p += sizeof(DispBuf);
    } while (i < 2);

    for (j = 0; j < 2; j++) {
        if (flt_mission_flags & 0x1000) {
            flt_ceiling = -0x7D0;
        } else {
            flt_ceiling = 0xFFFF2928;
        }
        if (flt_mission_flags & 0x400) {
            if (flt_mission == 6) {
                flt_ceiling = -0x1194;
            } else {
                flt_ceiling = -0xDAC;
            }
        }
        prim_f3_buf[j] = sys_heap_alloc(0xA00);
        prim_f4_buf[j] = sys_heap_alloc(0xC00);
        prim_ft3_buf[j] = sys_heap_alloc(0xC000);
        prim_ft4_buf[j] = sys_heap_alloc(0xF000);
        prim_gt3_buf[j] = sys_heap_alloc(USA_JPN_JPN1(0x7800, 0x5000, 0x7800));
        prim_gt4_buf[j] = sys_heap_alloc(0x6800);
        for (k = 0; k < 0x80; k++) {
            prim_f3_buf[j][k * 0x14 + 3] = 4;
            prim_f3_buf[j][k * 0x14 + 7] = 0x20;
        }
        for (k = 0; k < 0x80; k++) {
            prim_f4_buf[j][k * 0x18 + 3] = 5;
            prim_f4_buf[j][k * 0x18 + 7] = 0x28;
        }
        for (k = 0; k < 0x600; k++) {
            prim_ft3_buf[j][k * 0x20 + 3] = 7;
            prim_ft3_buf[j][k * 0x20 + 7] = 0x24;
        }
        for (k = 0; k < 0x600; k++) {
            prim_ft4_buf[j][k * 0x28 + 3] = 9;
            prim_ft4_buf[j][k * 0x28 + 7] = 0x2C;
        }
        for (k = 0; k < USA_JPN_JPN1(0x300, 0x200, 0x300); k++) {
            prim_gt3_buf[j][k * 0x28 + 3] = 9;
            prim_gt3_buf[j][k * 0x28 + 7] = 0x34;
        }
        for (k = 0; k < 0x200; k++) {
            prim_gt4_buf[j][k * 0x34 + 3] = 0xC;
            prim_gt4_buf[j][k * 0x34 + 7] = 0x3C;
        }
    }

    idx = disp_buf;
    a = prim_f3_buf[idx];
    b = prim_f4_buf[idx];
    c = prim_ft3_buf[idx];
    d = prim_ft4_buf[idx];
    e = prim_gt3_buf[idx];
    f = prim_gt4_buf[idx];
    prim_f3_next = a;
    prim_f4_next = b;
    prim_ft3_next[0] = (POLY_FT3 *)c;
    prim_ft4_next = d;
    prim_gt3_next = e;
    prim_gt4_next = f;
}

/* Loads flt_options from the configuration at game_state + 0x4C, keeps the
   pad type the flight starts with and resets the frame counter sys_frame_count. */
void flt_init_options(void) {
    int v;

    sys_vsync_mode = 2;
    v = pad_type;
    sys_frame_count = 0;
    flt_options = game_state->flags;
    dbg_info_page = 1;
    flt_start_pad_type = v;
}

/* Clears the six counters and builds two POLY_F4s in a fresh
   buffer: the semi-transparent POLY_F4 box flt_draw puts behind the pause
   menu (pause_box). */
void flt_init_pause(void) {
    POLY_F4 *q;
    int i;
    D_800B8258 = 0; plr_debug_ground_y = 0; plr_debug_cell = 0; plr_debug_ground_hits = 0; plr_view_target = 0; plr_land_flags = 0;
    q = (POLY_F4 *)sys_heap_alloc(0x30);
    pause_box = q;
    for (i = 0; i < 2; i++) {
        setTagLen(&q[i], 5); *(u_long *)&q[i].r0 = 0x2A000000;
        q[i].x0 = 0x10; q[i].y0 = 0x14; q[i].x1 = 0xA8; q[i].y1 = 0x14;
        q[i].x2 = 0x10; q[i].y2 = 0x48; q[i].x3 = 0xA8; q[i].y3 = 0x48;
    }
}

/* Resets display slots 1, 3 and 2 of the disp_slots block to a 320x240 area at
   the origin, selecting each in turn (disp_cur_slot and its record in scratch_save_buf);
   slot 1 also gets a black colour and flags 0x483. */
int flt_init_slots(void)
{
    DispSlot *s = disp_slots;
    DispSlot *p;

    p = &s[1];
    disp_cur_slot = (char *)p;
    p->flags = 3;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    p->b = 0;
    p->g = 0;
    p->r = 0;
    scratch_save_buf = (char *)p->rec;
    p->flags |= 0x480;
    p = &s[3];
    disp_cur_slot = (char *)p;
    p->flags = 7;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    scratch_save_buf = (char *)p->rec;
    p = &s[2];
    disp_cur_slot = (char *)p;
    p->flags = 7;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    scratch_save_buf = (char *)p->rec;
}

/* The text state scratch_save_buf points to. */
#define REC ((FontState *)scratch_save_buf)

/* SAVE copies the text state in use (all but its CLUT) into the record
   scratch_save_buf points to and LOAD copies a record back. */

#define SAVE() \
    REC->x = FONT_VAL(x); REC->y = FONT_VAL(y); REC->home_x = FONT_VAL(home_x); \
    REC->home_y = FONT_VAL(home_y); REC->color = FONT_VAL(color); REC->src = FONT_VAL(src); \
    REC->font_no = FONT_VAL(font_no); REC->cell_h = FONT_VAL(cell_h); REC->glyph_set = FONT_VAL(glyph_set); \
    REC->row_w = FONT_VAL(row_w); REC->u = FONT_VAL(u); REC->v = FONT_VAL(v); \
    REC->cell_w = FONT_VAL(cell_w); REC->alt_glyph_set = FONT_VAL(alt_glyph_set); REC->alt_row_w = FONT_VAL(alt_row_w); \
    REC->alt_u = FONT_VAL(alt_u); REC->alt_v = FONT_VAL(alt_v); REC->wide_w = FONT_VAL(wide_w)

#define LOAD(p) \
    FONT_VAL(x) = ((FontState *)(p))->x; FONT_VAL(y) = ((FontState *)(p))->y; FONT_VAL(home_x) = ((FontState *)(p))->home_x; \
    FONT_VAL(home_y) = ((FontState *)(p))->home_y; FONT_VAL(color) = ((FontState *)(p))->color; FONT_VAL(src) = ((FontState *)(p))->src; \
    FONT_VAL(font_no) = ((FontState *)(p))->font_no; FONT_VAL(clut) = ((FontState *)(p))->clut; FONT_VAL(cell_h) = ((FontState *)(p))->cell_h; \
    FONT_VAL(glyph_set) = ((FontState *)(p))->glyph_set; FONT_VAL(row_w) = ((FontState *)(p))->row_w; FONT_VAL(u) = ((FontState *)(p))->u; \
    FONT_VAL(v) = ((FontState *)(p))->v; FONT_VAL(cell_w) = ((FontState *)(p))->cell_w; FONT_VAL(alt_glyph_set) = ((FontState *)(p))->alt_glyph_set; \
    FONT_VAL(alt_row_w) = ((FontState *)(p))->alt_row_w; FONT_VAL(alt_u) = ((FontState *)(p))->alt_u; FONT_VAL(alt_v) = ((FontState *)(p))->alt_v; \
    FONT_VAL(wide_w) = ((FontState *)(p))->wide_w

/* Sets it to font 2: the entry and what is copied out of it. */
#define INIT() \
    REC->src = font_table + 2; REC->font_no = 2; \
    REC->clut = REC->src->set->clut; REC->cell_h = REC->src->cell_h; \
    REC->glyph_set = REC->src->set->page; REC->alt_glyph_set = FONT_ALT(REC->src, page); \
    REC->row_w = REC->src->set->row_w; REC->alt_row_w = FONT_ALT(REC->src, row_w); \
    REC->u = REC->src->set->u; REC->v = REC->src->set->v; \
    REC->cell_w = REC->src->cell_w; REC->alt_u = FONT_ALT(REC->src, u); \
    REC->alt_v = FONT_ALT(REC->src, v); REC->wide_w = REC->src->wide_w

/* Makes its font the one in use, with colour n. */
#define PART(n) \
    FONT_VAL(src) = REC->src; FONT_VAL(font_no) = REC->font_no; FONT_VAL(clut) = REC->clut; FONT_VAL(glyph_set) = REC->glyph_set; \
    FONT_VAL(row_w) = REC->row_w; FONT_VAL(cell_h) = REC->cell_h; FONT_VAL(u) = REC->u; FONT_VAL(v) = REC->v; \
    FONT_VAL(cell_w) = REC->cell_w; FONT_VAL(alt_glyph_set) = REC->alt_glyph_set; FONT_VAL(alt_row_w) = REC->alt_row_w; FONT_VAL(alt_u) = REC->alt_u; \
    FONT_VAL(alt_v) = REC->alt_v; FONT_VAL(wide_w) = REC->wide_w; FONT_VAL(color) = (n)

/* Copies the bytes of the first sys_parts[8] block into globals (three of them
   capped at 0xFF), then swaps the scratchpad state with the record of
   disp_slots + 0x6A8 to run disp_slot_set_envs on it, and twice with the record of
   disp_slots + 0x1AA0 to fill words 5 to 18 of its scratchpad state. */
void flt_load_env(void)
{
    unsigned char *p;

    map_scroll_z = 0;
    map_scroll_x = 0;
    p = (unsigned char *)sys_parts[8];
    col_tile_kind1_end = p[0];
    col_tile_kind2_end = p[1];
    p += 4;
    sky_top_r = p[0];
    sky_top_g = p[1];
    sky_top_b = p[2];
    p += 4;
    sky_mid_r = p[0];
    sky_mid_g = p[1];
    sky_mid_b = p[2];
    p += 4;
    fog_r = p[0];
    fog_g = p[1];
    fog_b = p[2];
    p += 4;
    flt_clear_r = p[0];
    flt_clear_g = p[1];
    flt_clear_b = p[2];
    if (fog_r > 0xFF)
        fog_r = 0xFF;
    if (fog_g > 0xFF)
        fog_g = 0xFF;
    if (fog_b > 0xFF)
        fog_b = 0xFF;

    SAVE();
    {
        int *c = (int *)disp_slots[1].rec;
        disp_cur_slot = (char *)&disp_slots[1];
        scratch_save_buf = (char *)c;
        LOAD(c);
    }
    disp_slots[1].r = flt_clear_r;
    disp_slots[1].g = flt_clear_g;
    disp_slots[1].b = flt_clear_b - 8;
    disp_slot_set_envs((void *)disp_cur_slot);
    SAVE();
    {
        int *c = (int *)disp_slots[4].rec;
        disp_cur_slot = (char *)&disp_slots[4];
        scratch_save_buf = (char *)c;
        LOAD(c);
    }
    INIT();
    PART(1);
    SAVE();
    {
        int *c = (int *)disp_slots[4].rec;
        scratch_save_buf = (char *)c;
        disp_cur_slot = (char *)&disp_slots[4];
        LOAD(c);
    }
    INIT();
    PART(7);
}

#undef INIT
#undef PART

/* Draws two 16-line strips by calling fog_clut_fade over a range of rows. */
void flt_init_fog_cluts(void) {
    int i;
    for (i = 0x1F0; i < 0x200; i++) {
        fog_clut_fade(0, i, 0x10, fog_r, fog_g, fog_b, 0);
    }
    for (i = 0x1E0; i < 0x200; i++) {
        fog_clut_fade(0x100, i, 0x10, fog_r, fog_g, fog_b, 0);
    }
}

// name?: flt_init_view (resets the matrices at cam_obj.imat and sets cam_mode to 1, which obj_draw_all reads as a view mode; the other values are not identified)
/* Resets the matrix pair cam_obj.imat, cam_obj.mat and sets cam_mode_saved, cam_mode (1),
   cam_circle_height (6000), cam_target and cam_circle_radius. */
void cam_init(void) {
    mat_identity(cam_obj.imat.f, (short *)&cam_obj.mat);
    cam_mode_saved = 1;
    cam_mode = 1;
    cam_circle_height = 0x1770;
    cam_target = 0;
    cam_circle_radius = 0x1000;
}

/* Sets the GTE light matrix's first row (0x1000, -0x1000, 0x1000) and the
   colour matrix's first column (0xC8 while bit 0x800 of flt_mission_flags is set,
   else 0x44C), clearing its other first- and second-row entries (not in
   the first Japanese release). flt_init_player passes it two pointers into
   the model header, which it does not read. */
void flt_init_light(char *a, char *b)
{
    gte_light_matrix[1] = -0x1000;
    gte_light_matrix[0] = gte_light_matrix[2] = 0x1000;
    SetLightMatrix((MATRIX *)gte_light_matrix);
    if (flt_mission_flags & 0x800)
        gte_color_matrix.m[0][0] = gte_color_matrix.m[1][0] = gte_color_matrix.m[2][0] = 0xC8;
    else
        gte_color_matrix.m[0][0] = gte_color_matrix.m[1][0] = gte_color_matrix.m[2][0] = 0x44C;
#ifndef REGION_JPN
    gte_color_matrix.m[1][1] = gte_color_matrix.m[1][2] = gte_color_matrix.m[0][1] = gte_color_matrix.m[0][2] = 0;
#endif
    SetColorMatrix(&gte_color_matrix);
}

/* Turns the offset tables of two loaded data blocks into pointers (16 and
   0x100+ entries into new buffers, then single entries into globals) and
   allocates the 24-entry table at map_objs, clearing one word of each. */
void flt_link_data(void)
{
    char *s;
    u32 **pp;
    char *v;
    u32 *t;
    u32 *w;
    int i;
    int n;

    map_high_models = (unsigned char **)sys_heap_alloc(16 * sizeof(unsigned char *));
    for (i = 0, s = (char *)sys_parts[7] + 4, pp = (u32 **)&sys_parts[7]; i < 16; i++, s += 4)
        map_high_models[i] = (unsigned char *)(*(u32 *)s + (uintptr_t)pp[0]);

    wpn_missile_model_far = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[7]);
    s += 4;
    wpn_missile_model_near = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[7]);
    v = (char *)(*(u32 *)(s + 4) + (uintptr_t)sys_parts[7]);
    /* FAKE(expr): v is a count and ten section offsets; read as fields of a
       struct the loads are scheduled differently */
    plr_ac_specs = (PlrAcSpec *)(*(u32 *)(v + 4) + (uintptr_t)v);
    plr_roll_ctl_yaw_tab = (int *)(*(u32 *)(v + 8) + (uintptr_t)v);
    plr_roll_ctl_pitch_tab = (int *)(*(u32 *)(v + 12) + (uintptr_t)v);
    plr_roll_path_yaw_tab = (int *)(*(u32 *)(v + 16) + (uintptr_t)v);
    plr_roll_path_pitch_tab = (int *)(*(u32 *)(v + 20) + (uintptr_t)v);
    plr_pitch_speed_tab = (int *)(*(u32 *)(v + 24) + (uintptr_t)v);
    plr_accel_tab = (int *)(*(u32 *)(v + 28) + (uintptr_t)v);
    plr_brake_tab = (int *)(*(u32 *)(v + 32) + (uintptr_t)v);
    plr_alt_min_speed_tab = (int *)(*(u32 *)(v + 36) + (uintptr_t)v);
    plr_drift_tab = (int *)(*(u32 *)(v + 40) + (uintptr_t)v);

    map_models = (short **)sys_heap_alloc(0x118 * sizeof(short *));
    t = (u32 *)sys_parts[2];
    s = (char *)t + 4;
    n = (int)t[0] - 1;
    for (i = 0; i < 0x100; i++, s += 4)
        map_models[i] = (short *)(*(u32 *)s + (uintptr_t)sys_parts[2]);
    map_cells = (unsigned char *)(*(u32 *)s + (uintptr_t)sys_parts[2]);
    s += 4;
    for (; i < n; i++, s += 4)
        map_models[i] = (short *)(*(u32 *)s + (uintptr_t)sys_parts[2]);

    map_objs = (MapObj *)sys_heap_alloc(0x6C0);
    for (i = 0x17, w = (u32 *)((char *)map_objs + 0x678); i >= 0; i--) {
        *w = 0;
        w -= 0x12;
    }
}

/* Allocates the mission's work buffers and initialises their records. */
void flt_init_objects(void)
{
    int i, j, k;
    int t;
    char *p;
    SkyStar *r;
    LINE_F2 *l;
    TILE_1 *m;
    RainDrop *q;
    ModelLods *r2;
    int o;
    int *w;
    int *s;
    u32 c0, c1, c2, col;
    int n;
    SVECTOR *v;

    flt_unused_buf = sys_heap_alloc(0x40);
    plr_actor = (PS *)sys_heap_alloc(sizeof(PS));
    obj_actors = sys_heap_alloc(0x5B8C);
    fx_debris = (FxDebris *)sys_heap_alloc(0x2A00);
    fx_debris_count = 0x40;
    for (i = 0; i < fx_debris_count; i++) {
        fx_debris[i].flags = 0;
        setTagLen(&fx_debris[i].tri[1], 4);
        setTagLen(&fx_debris[i].tri[0], 4);
        setTagLen(&fx_debris[i].dot[1], 2);
        setTagLen(&fx_debris[i].dot[0], 2);
    }
    if (flt_mission_flags & 0x10000) {
        /* PERFRAME(timer): the storm's first flash and thunder, in steps of
           the mode: sky_draw sets the next ones from rand and counts them
           forward for each frame it draws while paused. */
        sky_flash_timer = 0x97;
        sky_thunder_timer = 0xB5;
        sky_rain = (RainDrop *)sys_heap_alloc(0x4E00);
        sky_rain_count = 0x80;
        for (i = 0; i < sky_rain_count; i++) {
            q = &sky_rain[i];
            for (j = 0; j < 3; j++) {
                l = &q->l[0][j];
                setTagLen(l, 3);
                *(u_long *)&l->r0 = 0x42505050;
                l = &q->l[1][j];
                setTagLen(l, 3);
                *(u_long *)&l->r0 = 0x42505050;
                k = j * 2;
                q->v[k].vx = rand() / 2 % 512 * 32 - 0x2000;
                q->v[k].vy = rand() / 2 % 512 * 32 - 0x2000;
                q->v[k].vz = rand() / 2 % 512 * 32 - 0x2000;
                q->v[k + 1].vx = q->v[k].vx;
                q->v[k + 1].vy = q->v[k].vy;
                q->v[k + 1].vz = q->v[k].vz;
            }
        }
    } else {
        sky_rain_count = 0;
    }
    if (flt_mission_flags & 0xC0000) {
        t = 0;
        if (flt_mission_flags & 0x100000)
            sky_star_count = 0x200;
        else
            sky_star_count = 0x80;
        sky_stars = (SkyStar *)sys_heap_alloc(sky_star_count * 100);
        for (i = 0; i < sky_star_count; i++) {
            r = &sky_stars[i];
            for (j = 0; j < 3; j++, t++) {
                c0 = rand() / 170 % 192;
                c1 = rand() / 170 % 192;
                c2 = rand() / 170 % 192;
                if (i < sky_star_count >> 2) {
                    int v;
                    r->v[j].vy = 0x200 - rand() / 32 % 64 * 16;
                    if (t & 1)
                        v = 0xC00;
                    else
                        v = -0xC00;
                    if (i < sky_star_count >> 3) {
                        r->v[j].vx = v;
                        r->v[j].vz = rand() / 5 % 384 * 16 - 0xC00;
                    } else {
                        r->v[j].vz = v;
                        r->v[j].vx = rand() / 5 % 384 * 16 - 0xC00;
                    }
                    if (c0 < 0x80 && c1 < 0x80 && c2 < 0x80) {
                        if (c1 < c0 && c2 < c0)
                            c0 = 0xC8;
                        else if (c2 < c1)
                            c1 = 0xC8;
                        else {
                            c2 = 0xC8;
                            c1 = 0xC8;
                        }
                    }
                } else {
                    r->v[j].vx = rand() / 4 % 512 * 16 - 0x1000;
                    r->v[j].vy = -(rand() / 10 % 192 * 16);
                    r->v[j].vz = rand() / 4 % 512 * 16 - 0x1000;
                }
                col = c0 | (c1 << 8) | (c2 << 16) | 0x68000000;
                m = &r->t[0][j];
                setTagLen(m, 2);
                *(u_long *)&m->r0 = col;
                m = &r->t[1][j];
                setTagLen(m, 2);
                *(u_long *)&m->r0 = col;
            }
            r->mask = (1 << (rand() / 8192 % 4 + 3)) - 1;
        }
    } else {
        sky_star_count = 0;
    }

    n = *(int *)sys_parts[3] / 3;
    s = (int *)sys_parts[3] + 1;
    obj_model_lods = (ModelLods *)sys_heap_alloc((n + 2) * sizeof(ModelLods));
    for (i = 0; i < n + 2; i++) {
        obj_model_lods[i].flags = 7;
        obj_model_lods[i].dist2_far = 0x17D78400;
        obj_model_lods[i].dist2_mid = 0x895440;
        obj_model_lods[i].dist2_near = 0xF4240;
    }
    for (i = 0; i < n; i++, s += 3) {
        obj_model_lods[i].lod_far = (unsigned char *)(s[0] + (intptr_t)sys_parts[3]);
        obj_model_lods[i].lod_mid = (unsigned char *)(s[1] + (intptr_t)sys_parts[3]);
        obj_model_lods[i].lod_near = (unsigned char *)(s[2] + (intptr_t)sys_parts[3]);
    }
    obj_model_lod_count = i;
    obj_wingman_model_lod = i;
    r2 = obj_model_lods + obj_model_lod_count;
    obj_model_lod_count++;
    s = (int *)sys_parts[1];
    r2->lod_far = (unsigned char *)((intptr_t)s + s[2]);
    r2->lod_mid = (unsigned char *)((intptr_t)sys_parts[1] + s[3]);
    r2->lod_near = (unsigned char *)((intptr_t)sys_parts[1] + s[4]);

    plr_actor->flags = 0;
    for (i = 0x3E; i >= 0; i--)
        ((Actor *)obj_actors)[i].flags = 0;

    i = 0;
    for (j = 0; j < 1; j++) {
        obj_table[i] = (Actor *)&plr_actor[j];
        plr_actor[j].slot = i;
        i++;
    }
    for (j = 0; j < 0x3F; j++) {
        obj_table[i] = &((Actor *)obj_actors)[j];
        ((Actor *)obj_actors)[j].slot = i;
        i++;
    }
    flt_init_mission(0);

    if (flt_mission == 0x19 || flt_mission == 0x21) {
        unsigned char *m = (unsigned char *)map_models[0x100];
        int d;
        if (flt_mission == 0x19) {
            flt_stage_model_y_ofs_copy = -0x1C0;
            flt_stage_model_y_ofs = -0x1C0;
            d = -0x1C0;
        } else {
            flt_stage_model_y_ofs_copy = -0x12A;
            flt_stage_model_y_ofs = -0x12A;
            d = -0x12A;
        }
        v = (SVECTOR *)(m + 0x10);
        v[4].vy = v[5].vy = v[6].vy = v[7].vy = d;
        v += m[8];
        /* FAKE(expr): the zero term gives d a fifth reference, which ranks it
           before m for its register; the original use is not known */
        v[4].vy = v[5].vy = v[6].vy = v[7].vy = d * 4 + ((d << 1) & 1);
        if (flt_mission == 0x19) {
            map_obj_init((char *)map_objs, 0x3000400, 0x8E, 0x91, 0, -0x500, 0x100, 0x100, 0x600, 0x180, 0x380);
            map_obj_init((char *)(map_objs + 1), 0x3000400, 0x8E, 0x8B, 0, 0x500, 0x100, 0x100, 0x600, 0x180, 0x380);
        } else {
            map_obj_init((char *)map_objs, 0x3000400, 0x74, 0x78, 0, 0x20C, 1, 0x100, 0x320, 0x190, 0x254);
            map_obj_init((char *)(map_objs + 1), 0x1000000, 0x74, 0x71, -0x24F, 0x400, 0xA55, 0x101, 1, 1, 1);
            map_obj_init((char *)(map_objs + 2), 0x1000000, 0x74, 0x71, 0x24F, 0x400, 0xA55, 0x102, 1, 1, 1);
        }
    }


    p = (char *)map_objs;
    map_obj_count = 0;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)p & 0x100)
            map_obj_count++;
        p += 0x48;
    }
    flt_init_player(plr_actor);

    fx_sprites = sys_heap_alloc(0x20 * sizeof(FxSprite));
    for (i = 0; i < 32; i++) {
        ((FxSprite *)fx_sprites)[i].flags = 0;
        for (k = 0; k < 2; k++) {
            o = k * 40 + 0x38;
            w = (int *)((char *)fx_sprites + i * sizeof(FxSprite) + o);
            setTagLen((POLY_FT4 *)w, 9);
            *(u_long *)&((POLY_FT4 *)w)->r0 = 0x2C808080;
        }
    }
    plr_shadow = fx_spawn_shadow(&plr_actor->m.pos.vx, 0x32, 0x80);

    wpn_bullets = sys_heap_alloc(64 * sizeof(Bullet));
    for (i = 0; i < 64; i++) {
        ((Bullet *)wpn_bullets)[i].flags = 0;
        for (k = 0; k < 2; k++) {
            o = k * sizeof(LINE_F2) + OFFSET_OF(Bullet, prims);
            w = (int *)(wpn_bullets + i * sizeof(Bullet) + o);
            setTagLen((LINE_F2 *)w, 3);
            *(u_long *)&((LINE_F2 *)w)->r0 = 0x4060F0FF;
        }
    }

    wpn_missiles = (Missile *)sys_heap_alloc(0x10 * sizeof(Missile));
    for (i = 0xF; i >= 0; i--)
        wpn_missiles[i].flags = 0;
}

/* Sets up the player object: position and matrices, the aircraft's
   parameters from the plr_ac_specs table, the model header at sys_parts[0]
   (extents, 16 flat triangles, part pointers and offsets), one obj_model_lods
   record, and the buffer at plr_muzzle_flash. */
void flt_init_player(PS *p)
{
    int i;
    int f14;
    int f18;
    unsigned int flags;
    int j, k;
    PlrModelHead *h;
    int t, n;
    int hh;
    int w;
    int c;
    int y;
    unsigned short *q;
    int *buf;
    int o;

    mat_from_angles((int *)&p->m.rot, (int *)&p->imat, (short *)&p->mat);
    {
        int m = flt_mission;
        p->m.speed = 0x18000;
        if (m == 0x10) {
            p->m.speed = 0x30000;
        }
    }
    obj_velocity_from_matrix((void *)&p->mat, &p->m.vel.vx, p->m.speed);
    *(u32 *)&p->model = game_state->aircraft;
    if (*(u32 *)&p->model >= 0x18) {
        *(u32 *)&p->model = 1;
    }
    p->m.rot_rate.roll = 0;
    p->m.rot_rate.yaw = 0;
    p->m.rot_rate.pitch = 0;
    p->m.path_rate.roll = 0;
    p->m.path_rate.yaw = 0;
    p->m.path_rate.pitch = 0;
    p->m.path = p->m.rot;
    p->path_imat = p->imat;
    p->path_mat = p->mat;
    p->plr_flags = 8;
    p->ac_flags = plr_ac_flags_tbl[p->model];
    if (p->ac_flags & 0x2000000) {
        p->flags |= 0x10000000;
    }
    p->gun_ammo = 0x1869F00;
    p->ctl_roll = 0;
    p->ctl_pitch = 0;
    p->ctl_yaw = 0;
    p->yaw_hold = 0;
    p->gun_accum = 0;
    p->brake = 0;
    p->f140 = 0;
    p->burner = 0;
    p->roll_defl = 0;
    p->pitch_defl = 0;
    p->yaw_defl = 0;
    p->throttle = p->m.speed << 9;
    switch (p->ac_flags & 0xF000) {
    case 0x1000:
        p->missiles = 0x48;
        break;
    case 0x2000:
        p->missiles = 0x50;
        break;
    case 0x3000:
        p->missiles = 0x58;
        break;
    default:
        p->missiles = 0x40;
        break;
    }
    k = p->model;

    p->hp = plr_ac_specs[k].hp;
    p->missile_rails = 2;
    if (p->ac_flags & 0x1000000) {
        p->missile_rails = 4;
    }
    p->roll_ret[0] = p->roll_ret[1] = p->roll_ret[2] = plr_ac_specs[k].roll_ret;
    p->throttle_max = (plr_ac_specs[k].f2C * 0xBE) >> 11;
    if ((u32)p->throttle_max >= 0x100) {
        p->throttle_max = 0x80;
    }
    switch (plr_ac_specs[k].roll_band & 0xF) {
    case 0:
        p->roll_ret[2] = plr_ac_specs[k].roll_ret * 0xD9 / 256;
        break;
    case 1:
        p->roll_ret[0] = plr_ac_specs[k].roll_ret * 0xCC / 256;
        p->roll_ret[2] = plr_ac_specs[k].roll_ret * 0xE6 / 256;
        break;
    case 2:
        p->roll_ret[0] = plr_ac_specs[k].roll_ret * 0xB3 / 256;
        break;
    }
    h = (PlrModelHead *)sys_parts[0];
    i = 0;
    o = h->exhaust_rgb[0];
    p->exhaust_rgb[0] = o;
    p->exhaust_rgb[1] = h->exhaust_rgb[1];
    p->part_ofs[0][0] = 0;
    p->part_ofs[0][1] = h->part0_y * 2;
    p->part_ofs[0][2] = h->part0_z * 2;
    flags = o;
    hh = h->nozzle_x;
    y = h->nozzle_y;
    f14 = h->nozzle_z;
    w = h->nozzle_w;
    f18 = h->nozzle_h;
    c = 0xFF;
    flt_init_light(h->light_a, h->light_b);
    p->shadow_u = h->shadow_u;
    p->shadow_v = h->shadow_v;
    q = h->parts;
    for (; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                POLY_F3 *f = &p->exhaust[i][j][k];
                SetPolyF3(f);
                f->r0 = c;
                f->g0 = c;
                f->b0 = 0;
            }
        }
    }
    p->nozzle_z = f14;
    p->nozzle[0][0] = -hh;
    p->nozzle[1][0] = hh;
    p->nozzle[0][1] = y;
    p->nozzle[1][1] = y;
    n = (flags & 0xF000000) >> 24;
    if (flags & 0xF000000) {
        p->engines = n;
        if (flags & 0x10000000) {
            p->nozzle_pts[0][0][0] = -hh - w;
            p->nozzle_pts[0][0][1] = y - f18;
            p->nozzle_pts[0][1][0] = -hh + w;
            p->nozzle_pts[0][1][1] = y - f18;
            p->nozzle_pts[0][2][0] = -hh + w;
            p->nozzle_pts[0][2][1] = y + f18;
            p->nozzle_pts[0][3][0] = -hh - w;
            p->nozzle_pts[0][3][1] = y + f18;
            if (n >= 2) {
                p->nozzle_pts[1][0][0] = hh - w;
                p->nozzle_pts[1][0][1] = y - f18;
                p->nozzle_pts[1][1][0] = hh + w;
                p->nozzle_pts[1][1][1] = y - f18;
                p->nozzle_pts[1][2][0] = hh + w;
                p->nozzle_pts[1][2][1] = y + f18;
                p->nozzle_pts[1][3][0] = hh - w;
                p->nozzle_pts[1][3][1] = y + f18;
            }
        } else {
            p->nozzle_pts[0][0][0] = -hh - w;
            p->nozzle_pts[0][0][1] = y;
            p->nozzle_pts[0][1][0] = -hh;
            p->nozzle_pts[0][1][1] = y - f18;
            p->nozzle_pts[0][2][0] = -hh + w;
            p->nozzle_pts[0][2][1] = y;
            p->nozzle_pts[0][3][0] = -hh;
            p->nozzle_pts[0][3][1] = y + f18;
            if (n >= 2) {
                p->nozzle_pts[1][0][0] = hh - w;
                p->nozzle_pts[1][0][1] = y;
                p->nozzle_pts[1][1][0] = hh;
                p->nozzle_pts[1][1][1] = y - f18;
                p->nozzle_pts[1][2][0] = hh + w;
                p->nozzle_pts[1][2][1] = y;
                p->nozzle_pts[1][3][0] = hh;
                p->nozzle_pts[1][3][1] = y + f18;
            }
        }
    } else {
        p->engines = 0;
    }
    for (k = 0; k < 12; k++, q++) {
        if (*q != 0) {
            p->parts[k] = (unsigned char *)sys_parts[0] + *q;
        } else {
            p->parts[k] = 0;
        }
    }
    for (k = 1; k < 12; k++, q += 3) {
        p->part_ofs[k][0] = (short)q[0];
        p->part_ofs[k][1] = (short)q[1];
        p->part_ofs[k][2] = (short)q[2];
    }
    for (k = 0; k < 4; q += 3, k++) {
        p->part_rot[k][0] = (short)q[0];
        p->part_rot[k][1] = (short)q[1];
        p->part_rot[k][2] = (short)q[2];
    }
    p->lod_slot = obj_model_lod_count;
    {
        ModelLods *r = obj_model_lods + obj_model_lod_count;
        r->lod_far = (unsigned char *)(sys_parts[0] + q[0]);
        obj_model_lod_count++;
        r->lod_mid = (unsigned char *)(sys_parts[0] + q[1]);
        r->lod_near = (unsigned char *)(sys_parts[0] + q[2]);
    }
    buf = (int *)sys_heap_alloc(2 * sizeof(MuzzleFlash));
    plr_muzzle_flash = (MuzzleFlash *)buf;
    switch (p->ac_flags & 0x30000000) {
    case 0:
        plr_muzzle_flash_init((char *)buf, 0);
        break;
    case 0x10000000:
        plr_muzzle_flash_init((char *)buf, 1);
        break;
    case 0x20000000:
        plr_muzzle_flash_init((char *)buf, 0);
        plr_muzzle_flash_init((char *)(plr_muzzle_flash + 1), 1);
        break;
    case 0x30000000:
        plr_muzzle_flash_init((char *)buf, 2);
        break;
    }
}

/* Game state 4, the flight: sets it up with flt_init, starts sounds 0x18
   to 0x1A and 0x1C, runs flt_frame until sys_mode_done is set,
   then clears the screen, saves flt_options to the configuration and returns
   the next state sys_next_mode. */
int flt_run(void)
{
    RECT rect;
    int state;

    flt_init();
    pad_read();
    state = 1;
    VSync(0);
    snd_play(0x18, 0x24, 0x24);
    snd_play(0x19, 0x24, 0x24);
    snd_play(0x1A, 0x24, 0x24);
    snd_play(0x1C, 1, 1);

top:
    if (sys_mode_done != state) {
        pad_read();
        snd_update();
        flt_frame();
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same unrotated loop as menu_run, not tried) */
    }

    VSync(0);
    SetDispMask(0);

    rect.y = 0;
    rect.x = 0;
    rect.h = 0x1E0;
    rect.w = disp_w;
    ClearImage(&rect, 0, 0, 0);

    DrawSync(0);
    VSync(2);

    game_state->flags = flt_options;
    snd_stop_all();
    snd_stop_all_and_stream();
    return sys_next_mode;
}

/* Per-frame tail of the flight loop: unless paused (sys_paused), updates the
   object distances, the position history ring at replay_fx_buf and the scroll
   offsets map_scroll_x/map_scroll_z; then waits for the frame, puts the display
   environment, and swaps and clears the ordering tables of the eight draw
   environments at disp_slots. The first Japanese release, when flt_mission
   is 0x1E, moves two other 16x1 strips of the frame buffer every 16 frames
   instead of the one strip each frame. */
void flt_frame(void)
{
    DispSlot *w;
    int i;
    int m;
    int k;
#ifndef REGION_JPN
    RECT r;
#endif

    w = 0;
    dbg_win_pick();
    if ((pad_pressed & 0x02000000)
        && ((flt_phase & 3) || ((flt_phase & 0x100) && (unsigned)(plr_stage - 3) < 2)))
        sys_paused ^= 1;
    if (sys_paused == 0) {
        if (flt_phase == 4 && flt_mission == 0x21)
            plr_m21_accomplished(plr_actor);
        else {
            m = flt_phase;
            if (m != 0x40) {
                for (i = 1; i < 0x40; i++) {
                    int *o = (int *)obj_table[i];

                    if (o[0] & 0x100) {
                        int d = vec_distance(&plr_actor->m.pos.vx, o + 9);

                        o[3] = d;
                        if (!(o[0] & 0x200) && d < 0x10000)
                            o[0] |= 0x200;
                    }
                }
#ifdef REGION_JPN
                /* PERFRAME(every): the animated strips of the texture page:
                   in mission 0x1E two move on every 16th step of the mode's
                   count, otherwise one of 8 each step. */
                if (flt_mission == 0x1E) {
                    if ((sys_frame_count & 0xF) == 0) {
                        RECT r2;

                        r2.x = sys_frame_count & 0x70;
                        r2.y = 0x1E9;
                        r2.w = 0x10;
                        r2.h = 1;
                        MoveImage(&r2, 0x100, 0x1FA);
                        r2.x = (sys_frame_count + 0x80) & 0x70;
                        MoveImage(&r2, 0x100, 0x1EE);
                    }
                } else {
                    RECT r;

                    r.y = 0x1E7;
                    r.w = 0x10;
                    r.h = 1;
                    r.x = (sys_frame_count & 7) * 0x10 + 0x80;
                    MoveImage(&r, 0x70, 0x1E7);
                }
#else
                /* PERFRAME(every): the animated strip of the texture page:
                   one of 8 by the mode's step count, a new one each step. */
                r.y = 0x1E7;
                r.w = 0x10;
                r.h = 1;
                r.x = (sys_frame_count & 7) * 0x10 + 0x80;
                MoveImage(&r, 0x70, 0x1E7);
#endif
                /* PERFRAME(timer): the replay is recorded for 0x5A steps (3
                   s) into the closing phases; one record per step,
                   replay_capacity of them: the buffer holds steps, not
                   seconds. */
                if ((flt_phase & 3) || ((flt_phase & 0x1C) && flt_phase_time < 0x5A)) {
                    int k = replay_rec_total % replay_capacity;

                    replay_recording = 1;
                    replay_fx_count = 1;
                    demo_replay_frame = k;
                    replay_fx_events = (Rec24 *)(replay_fx_buf + k * 0x480);
                } else
                    replay_recording = 0;
                flt_update();
                if (replay_recording != 0) {
                    Rec24 *e = replay_fx_events;

                    e->w0 = plr_actor->flags;
                    e->x = plr_actor->m.pos.vx;
                    e->y = plr_actor->m.pos.vy;
                    e->z = plr_actor->m.pos.vz;
                    e->a = plr_actor->m.rot.pitch;
                    e->b = plr_actor->m.rot.yaw;
                    e->c = plr_actor->m.rot.roll;
                    if (replay_frames >= replay_capacity) {
                        replay_frames = replay_capacity;
                        replay_start = demo_replay_frame + 1;
                        if (replay_start >= replay_capacity)
                            replay_start = 0;
                    } else {
                        replay_start = 0;
                        replay_frames++;
                    }
                    e->d = replay_fx_count & 0x3F;
                    replay_rec_total++;
                }
            } else {
                flt_check_end(0);
                if (flt_phase == m) {
                    demo_replay_load_frame();
                    demo_replay_camera();
                    /* PERFRAME(timer): the replay plays one recorded step
                       per step. */
                    demo_replay_frame++;
                }
            }
        }
        SetRotMatrix(&plr_actor->mat);
        {
            /* PERFRAME(step): the ground's texture scrolls along the
               aircraft's nose by an amount per step that depends on the
               view's height alone, not on the speed. */
            i = 0x200 - (abs(cam_obj.m.pos.vy + 0x03A98000) >> 16);
            if (i < 0x40)
                i = 0x40;
            SCRATCH->sv.vy = 0;
            SCRATCH->sv.vx = 0;
            SCRATCH->sv.vz = i * 8;
            ApplyRotMatrix(&SCRATCH->sv, &SCRATCH->vec);
            map_scroll_x = (map_scroll_x - (SCRATCH->vec.vx >> 3)) % 0x8000;
            map_scroll_z = (map_scroll_z - (SCRATCH->vec.vz >> 3)) % 0x8000;
        }
        /* PERFRAME(timer): the three clocks: steps of the mode, of the
           phase and of the stage. Every `timer`, `every` and step-count
           test of the flight reads one of them. */
        sys_frame_count++;
        flt_phase_time++;
        plr_stage_time++;
    }
    {
        int lim = 0xFC568000;

        map_high_prev = map_high;
        if (cam_obj.m.pos.vy < lim)
            map_high = 1;
        else
            map_high = 0;
        flt_draw(lim);
    }
    DrawSync(0);
    if (w)
        disp_slot_set_envs(w);
    sys_frame_total++;
    sys_work_rcnt = GetRCnt(0xF2000001);
    sys_work_vblanks = sys_frame_vblanks;
    /* PERFRAME(timer): the length of a step: two vertical blanks, a 30th of
       a second (a 25th in the PAL releases, which change only the counts
       marked NTSC_PAL: there every per-step amount runs at five sixths of
       its speed). */
    VSync(2);
    sys_frame_vblanks = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);
    PutDispEnv((DISPENV *)sys_draw_ctx);
    if (map_high != map_high_prev) {
        DispSlot *b = disp_slots;
        int c;

        w = b + 1;
        if (map_high != 0) {
            c = sky_high_colors[flt_mission_flags & 7][3];
            *(int *)&b[1].env[1].isbg = c;
        } else {
            c = b[1].bg;
            *(int *)&b[1].env[1].isbg = c;
        }
        *(int *)&b[1].env[0].isbg = c;
        SetDrawEnv(&w->drenv[0], &w->env[0]);
        SetDrawEnv(&w->drenv[1], &w->env[1]);
    }
    if (disp_slots[1].flags & 2)
        disp_slot_draw(&disp_slots[1]);
    if (disp_slots[3].flags & 2)
        disp_slot_draw(&disp_slots[3]);
    if (disp_slots[2].flags & 2)
        disp_slot_draw(&disp_slots[2]);
    for (m = dbg_win_count - 1; m >= 0; m--) {
        DispSlot *e = (DispSlot *)dbg_win_list[m];

        if (e->flags & 2)
            disp_slot_draw(e);
    }
    {
        int n;

        disp_buf ^= 1;
        n = sys_vblank_count;
        sys_vblank_count = 0;
        sys_frame_ticks = n;
    }
    for (k = 0; k < 8; k++) {
        w = disp_slots + k;

        if (w->flags & 0x102) {
            ClearOTagR((u_long *)w->ot[disp_buf], w->depth);
            if (w->flags & 4) {
                for (i = 0; i < 1; i++) {
                    /* FAKE(expr): the index goes first; &w->mode[disp_buf][i] swaps the operands of the add */
                    FontTextList *rec = (FontTextList *)(i * sizeof(FontTextList) + (intptr_t)w->mode[disp_buf]);

                    if (rec->used == 1) {
                        ClearOTagR((u_long *)rec->ot, 2);
                        w->mode[disp_buf][i].used = 0;
                    }
                }
            }
            if (w->flags & 8)
                ClearOTagR((u_long *)&w->ot1[disp_buf], 1);
            {
                FontState *v = w->rec;

                v->x = v->home_x;
            }
            {
                FontState *v = w->rec;

                v->y = v->home_y;
            }
            if (w->flags & 0x100)
                w->flags &= ~0x100;
        }
        if (w->flags & 0x200) {
            int n = dbg_win_count;

            w->flags = (w->flags & ~0x200) | 3;
            for (; n > 0; n--) {
                DispSlot *q = (DispSlot *)dbg_win_list[n - 1];

                dbg_win_list[n] = (char *)q;
                q->order++;
            }
            dbg_win_list[0] = (char *)w;
            ((DispSlot *)dbg_win_list[0])->order = 0;
            dbg_win_count++;
        }
    }
    sys_prim_ofs = 0;
    dbg_sp_count = 0;
    sys_draw_ctx = (char *)&sys_draw_ctxs[disp_buf];
    prim_f3_next = prim_f3_buf[disp_buf];
    prim_f4_next = prim_f4_buf[disp_buf];
    {
        POLY_FT3 **pp = prim_ft3_next;

        *pp = (POLY_FT3 *)prim_ft3_buf[disp_buf];
    }
    prim_ft4_next = prim_ft4_buf[disp_buf];
    prim_gt3_next = prim_gt3_buf[disp_buf];
    prim_gt4_next = prim_gt4_buf[disp_buf];
    DrawSyncCallback((void (*)(void))sys_drawsync_cb);
}

#define OT (((DispSlot *)disp_cur_slot)->ot[disp_buf])

#define DRAW(c) \
    if ((c) > 0) { \
        POLY_F4 *q = &flt_fade_quads[disp_buf]; \
        u32 *ot = OT; \
        *(u_long *)&q->r0 = (c) | 0x2A000000; \
        addPrim(ot, q); \
        addPrim(ot, (DR_MODE *)(flt_fade_tpages + disp_buf * 8)); \
    }

/* Draws a flight frame: swaps the scratchpad state in and out of three
   buffers around sky_draw, map_draw and obj_draw_all, draws a fade quad,
   prints the HUD text lines and, while sys_paused is 1, the pause menu (pad
   type and the flt_options toggles).
   Not only a drawing: it moves the camera first (cam_follow, unless
   cam_mode is 0), and the HUD (hud_frame) does some of the game's work, paused
   too: hud_update picks and sets the player's target, hud_update_targets
   measures it from the sight (hud_target_screen_dist, which plr_steer_2axis
   reads), hud_update_readouts the height above the ground for the warning,
   and the jammed radar's noise draws from rand. Drawn twice, a frame changes
   the game. */
void flt_draw(int a)
{
    int *r;
    int s, c, n, y;

    if (cam_mode)
        cam_follow();
    if (cam_mode == 0)
        r = &cam_obj.m.pos.vx;
    else
        r = &plr_actor->m.pos.vx;
    if (((PrimWords *)plr_actor)->w[0] & 0x400) {
        ((PrimWords *)plr_shadow)->w[0] |= 0x400;
        ((PrimWords *)plr_shadow)->w[1] = ((PrimWords *)plr_actor)->w[9];
        ((PrimWords *)plr_shadow)->w[2] = ((PrimWords *)plr_actor)->w[7] + 0x10000;
        ((PrimWords *)plr_shadow)->w[3] = ((PrimWords *)plr_actor)->w[11];
    } else {
        ((PrimWords *)plr_shadow)->w[0] &= ~0x400;
    }
    SAVE();
    {
        int *p = (int *)disp_slots[1].rec;
        disp_cur_slot = (char *)&disp_slots[1];
        scratch_save_buf = (char *)p;
        LOAD(p);
    }
    sky_draw();
    SAVE();
    {
        int *p = (int *)disp_slots[3].rec;
        disp_cur_slot = (char *)&disp_slots[3];
        scratch_save_buf = (char *)p;
        LOAD(p);
    }
    SAVE();
    map_draw(cam_obj.m.pos.vy);
    obj_draw_all();
    LOAD((int *)scratch_save_buf);
    if (flt_phase != 0x40)
        ((void (*)(int *, int *))hud_frame)(r, (int *)plr_actor);
    if (cam_obj_pos_y[0] < -0x3298000) {
        if ((flt_mission_flags & 0x400800) == 0x800) {
            s = abs(cam_obj_pos_y[0] + 0x3A98000);
            s = 0xFF - (s >> 14);
            if (s > 0) {
                s = s * 0x10101;
                SetDrawTPage((DR_TPAGE *)(flt_fade_tpages + disp_buf * 8), 0, 1, 0x41);
                DRAW(s)
            }
        } else {
            s = abs(cam_obj_pos_y[0] + 0x3A98000);
            s = 0xFF - (s >> 15);
            if (!(flt_mission_flags & 0x400000) && map_high) {
                if (s < 0x25)
                    s = 0x25;
                if (cam_obj.m.rot.pitch > 0x200) {
                    int d = (cam_obj.m.rot.pitch >> 2) - 0xC0;
                    if (d > 0) {
                        s += d;
                        if (s > 0xFF)
                            s = 0xFF;
                    }
                }
            }
            s = s + (((s << 8) + s) << 8);
            DRAW(s)
        }
    }
    SAVE();
    {
        int *p = (int *)disp_slots[2].rec;
        disp_cur_slot = (char *)&disp_slots[2];
        scratch_save_buf = (char *)p;
        LOAD(p);
    }
    if (sys_paused == 1) {
        n = 1;
        if (pad_raw_repeat & 0x1000)
            pause_cursor--;
        else if (pad_raw_repeat & 0x4000)
            pause_cursor++;
        if (flt_options & 0x400)
            n++;
        if (pause_cursor < 0)
            pause_cursor = n;
        if (n < pause_cursor)
            pause_cursor = 0;
        FONT_CUR->color = 7;
        font_print_ascii("PAUSE", 0x8C, 0x74);
        addPrim(OT + 2, &pause_box[disp_buf]);
        y = 0x18;
        switch (pad_type) {
        case 1:
            font_print_ascii("CONTROLLER", 0x14, y);
            break;
        case 2:
            font_print_ascii("NEGCON", 0x14, y);
            break;
        case 3:
            font_print_ascii("ANALOG JOYSTICK", 0x14, y);
            break;
        case 4:
            font_print_ascii("ANALOG CONTROLLER", 0x14, y);
            break;
        case 5:
            font_print_ascii("OTHER ANALOG TYPE", 0x14, y);
            break;
        }
        if (pad_type && pad_type != flt_start_pad_type) {
            FONT_VAL(color) = 6;
            font_print_ascii("!", FONT_CUR->x, y);
            FONT_CUR->color = 7;
        }
        y += 0xC;
        font_print_ascii(USA_FRA_GER("TARGET AIR ", " CIBLE AIR ", "  ZIEL AIR "), 0x2C, y);
        pause_draw_toggle(1, y, pause_cursor);
        y += 0xC;
        font_print_ascii("GRND ", 0x5C, y);
        pause_draw_toggle(2, y, pause_cursor);
        y += 0xC;
        if (flt_options & 0x400) {
            font_print_ascii("HUD ", 0x64, y);
            pause_draw_toggle(4, y, pause_cursor);
        }
    }
    if (cam_mode == 3) {
        FONT_CUR->color = 0xB;
        font_print_ascii(flt_cam3_label, 0x7C, 0xD8);
    }
    if ((flt_phase & 0x1C) || ((flt_phase & 0x100) && plr_stage == 7)) {
        if ((!(flt_phase & 4) || flt_mission != 0x21) && flt_start_locked == 0) {
            FONT_VAL(color) = 7;
            font_print_ascii("START~", 0xB8, USA_JPN(0xCC, 0xD4));
            FONT_VAL(color) = 4;
            if ((flt_mission_flags & 0x100) && !(plr_land_flags & 0x1000000) && !(flt_phase & 0x18))
                font_print_ascii("LANDING", FONT_VAL(x), USA_JPN(0xCC, 0xD4));
            else
                font_print_ascii("NEXT", FONT_VAL(x), USA_JPN(0xCC, 0xD4));
            /* PERFRAME(timer): the replay is offered from step 0x1F of the
               phase. */
            if (flt_phase_time >= 0x1F && !(flt_mission_flags & 0x800000) && flt_ending == 0 &&
                !(plr_land_flags & 0x1000000)) {
                FONT_VAL(color) = 7;
                if (pad_type == 2)
                    font_print_ascii("A  ~", 0xC8, USA_JPN(0xD4, 0xDC));
                else
                    font_print_ascii("|  ~", 0xC8, USA_JPN(0xD4, 0xDC));
                FONT_VAL(color) = 4;
                font_print_ascii("REPLAY", FONT_CUR->x, USA_JPN(0xD4, 0xDC));
                FONT_CUR->color = 7;
            }
        }
    } else if (flt_phase & 0x40) {
        /* PERFRAME(every): REPLAY blinks: shown 12 steps in 16 of the
           mode's count. */
        if (sys_frame_count & 0xC) {
            FONT_CUR->color = 0xB;
            font_print_ascii(flt_str_replay, 0xFC, 0x10);
        }
        FONT_CUR->color = 7;
        font_print_ascii("PRESS START BUTTON", 0x9C, 0xDC);
    }
    func_80067D98();
    dbg_menu_update();
}

#undef OT
#undef SAVE
#undef LOAD
#undef REC
#undef DRAW

