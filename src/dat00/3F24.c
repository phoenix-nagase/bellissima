#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/inline_c.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define I(o) (*(int *)(p + (o)))

#define OW(o) (*(int *)(ob + (o)))

#define TUV(k) (*(u16 *)(m + 0x18 + (k) * 2))

#define MID(o, p, q) \
    ((VecS *)(m + (o)))->vx = (((VecS *)(p))->vx + ((VecS *)(q))->vx) >> 1; \
    ((VecS *)(m + (o)))->vy = (((VecS *)(p))->vy + ((VecS *)(q))->vy) >> 1; \
    ((VecS *)(m + (o)))->vz = (((VecS *)(p))->vz + ((VecS *)(q))->vz) >> 1
#define UV(k) (*(u16 *)(m + 0x28 + (k) * 2))
#define VIS(f) ((s1 & (f)) != (f) && (s1 & ((f) << 16)) != ((f) << 16) && \
                (s2 & (f)) != (f) && (s2 & ((f) << 16)) != ((f) << 16))

#define PRIM_W(p, o) (((PrimWords *)(p))->w[(o) / 4])
#define PRIM_U(p, o) (*(u32 *)((char *)(p) + (o)))

void __main(void) {
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/3F24", _start);

/* Takes n bytes from the POLY_FT3 packet pointer D_800B869C. */
static inline unsigned char *GetPrimFT3(int n)
{
    unsigned char *p = *(unsigned char **)D_800B869C;
    *(unsigned char **)D_800B869C = p + n;
    return p;
}

/* Draws the record list a (n records of 0x24 bytes) as textured triangles:
   skips faces whose three vertices all share a bit in one of the clip masks
   at w + 0x3C8..0x3D4, culls by the GTE normal clip, takes the farthest
   vertex depth from w and links the packet into the ordering table at
   w + 0x3B8. Record word 8 bit 30 picks the second UV set; faces past depth
   0x780 get a neutral colour and a CLUT chosen by depth. */
void func_8001BFE8(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    int k;
    unsigned char *prim;
    int d;

    for (i = n - 1; i >= 0; i--, a += 0x24) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2);
        if (m != 0) {
            if ((*(u32 *)(w + 0x3CC) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3C8) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D4) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D0) & m) == m)
                continue;
        }
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(int *)(w + i1 * 4 + 0x124) < *(int *)(w + i0 * 4 + 0x124)) m = *(int *)(w + i0 * 4 + 0x124); else m = *(int *)(w + i1 * 4 + 0x124);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < *(u32 *)(w + i2 * 4 + 0x124))
            m = *(u32 *)(w + i2 * 4 + 0x124);
        m >>= 4;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = GetPrimFT3(0x20);
        k = 2;
        if (((int *)a)[8] & 0x40000000)
            k = 5;
        if (m > 0x780) {
            d = m - 0x780;
            if (d >= 0x100)
                continue;
            *(int *)(prim + 4) = 0x24808080;
            *(int *)(prim + 0xC) = ((int *)a)[k] + ((d << 12) & 0xF0000);
        } else {
            *(int *)(prim + 4) = ((int *)a)[1];
            *(int *)(prim + 0xC) = ((int *)a)[k];
        }
        *(int *)(prim + 0x14) = ((int *)a)[k + 1];
        *(int *)(prim + 0x1C) = ((int *)a)[k + 2];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
}

/* Grid-row drawer like func_80023584 with a different cell lookup: the
   row and column are folded into 0..0xFF, the byte at D_800B84D8[row << 8
   | column] picks model D_800B828C[byte] (0 is an empty cell), and models
   may have up to 64 vertices, the first 32 clip-tested. Bit 0x400 of
   D_800B83B4 turns off the small offset applied to the cell position. */
void func_8001C2AC(unsigned char *w, int y, int idx, int h)
{
    int i, j, k, b;
    int n;
    int x, s;
    unsigned char *m;
    unsigned char *v;
    unsigned char *a;

    for (; y <= *(int *)(w + 0x314); y++, idx++) {
        i = *(int *)(w + 0x308);
        j = 0;
        for (; i <= *(int *)(w + 0x310); i++, j++) {
            int b = 1 << j;
            if (*(int *)(w + idx * 4 + 0x318) & b)
                goto found; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
        {
            int b = 1 << j;
            if (!(*(int *)(w + idx * 4 + 0x318) & b))
                continue;
        }
    found:
        k = 0x16;
        x = *(int *)(w + idx * 4 + 0x318);
    again:
        if (!(x & (b = 1 << k))) {
            k--;
            if (k >= 0)
                goto again;
        }
        if (k < 0)
            return;
        j = 0;
        i = *(int *)(w + 0x308);
        k = *(int *)(w + 0x310) - i;
        *(int *)(w + 0x3F4) = (*(int *)(w + 0x3C4) - ((y - 0x81) << 12) - 0x800) >> 2;
        if (y < 0)
            *(int *)(w + 0x3FC) = y & 7;
        else if (y >= 0x100)
            *(int *)(w + 0x3FC) = (y & 7) + 0xF8;
        else
            *(int *)(w + 0x3FC) = y;
        for (; j <= k; i++, j++) {
            {
                int x = (*(int *)(w + 0x3C0) - ((0x80 - i) << 12) + 0x800) >> 2;
                *(int *)(w + 0x3F0) = x;
                *(int *)(w + 0x3BC) = x * x + h * h + *(int *)(w + 0x3F4) * *(int *)(w + 0x3F4);
            }
            if (*(int *)(w + 0x3BC) > 0x120F7800)
                continue;
            ((int *)w)[0x3BC / 4] = SquareRoot0(*(int *)(w + 0x3BC));
            ((short *)w)[0x3D8 / 2] = *(int *)(w + 0x3F0);
            ((short *)w)[0x3DA / 2] = h;
            ((short *)w)[0x3DC / 2] = *(int *)(w + 0x3F4);
            if (!(D_800B83B4 & 0x400)) {
                *(short *)(w + 0x3D8) = *(u16 *)(w + 0x3D8) - (*(int *)(w + 0x3F0) >> 7);
                *(short *)(w + 0x3DA) = *(u16 *)(w + 0x3DA) + (*(int *)(w + 0x3BC) >> 7);
                *(short *)(w + 0x3DC) = *(u16 *)(w + 0x3DC) - (*(int *)(w + 0x3F4) >> 7);
            }
            if (*(int *)(w + 0x3BC) < 0x1001) {
                *(short *)(w + 0x3D8) = *(u16 *)(w + 0x3D8) << 2;
                *(short *)(w + 0x3DA) = *(u16 *)(w + 0x3DA) << 2;
                *(short *)(w + 0x3DC) = *(u16 *)(w + 0x3DC) << 2;
            }
            gte_ldv0(w + 0x3D8);
            gte_rtv0();
            gte_stlvnl(w + 0x3E0);
            *(int *)(w + 0x388) = *(int *)(w + 0x3E0) << 1;
            *(int *)(w + 0x38C) = *(int *)(w + 0x3E4) << 1;
            *(int *)(w + 0x390) = *(int *)(w + 0x3E8) << 1;
            gte_SetTransMatrix(w + 0x374);
            if (i < 0)
                *(int *)(w + 0x3F8) = i & 7;
            else if (i >= 0x100)
                *(int *)(w + 0x3F8) = (i & 7) + 0xF8;
            else
                *(int *)(w + 0x3F8) = i;
            s = D_800B84D8[(*(int *)(w + 0x3FC) << 8) | *(int *)(w + 0x3F8)];
            if (s == 0)
                continue;
            m = (unsigned char *)D_800B828C[s];
            if (*(u16 *)(m + 6) != 0x5907) {
                D_800B81C0++;
                continue;
            }
            if (m[8] > 0x40) {
                D_800B81C0 |= 1;
                continue;
            }
            *(int *)(w + 0x3D4) = 0;
            *(int *)(w + 0x3D0) = 0;
            *(int *)(w + 0x3CC) = 0;
            *(int *)(w + 0x3C8) = 0;
            if (*(int *)(w + 0x3BC) > 0x1000)
                v = m + 0x10;
            else
                v = m + (m[8] * 8 + 0x10);
            n = m[8];
            for (s = 0; s < n;) {
                gte_ldv3c(v + s * 8);
                gte_rtpt();
                s += 3;
                gte_stsxy3c(w + (s * 4 - 12));
                gte_stsz3c(w + (s * 4 + 0x118));
            }
            for (s = 0; s < n; s++) {
                int x, z;
                if (s >= 0x20)
                    break;
                x = *(short *)(w + s * 4);
                if (x < 0)
                    *(int *)(w + 0x3CC) |= 1 << s;
                else if (x >= 0x140)
                    *(int *)(w + 0x3C8) |= 1 << s;
                z = *(int *)(w + s * 4) & 0xFFFF0000;
                if (z < 0)
                    *(int *)(w + 0x3D4) |= 1 << s;
                else if (z > 0xEFFFFF)
                    *(int *)(w + 0x3D0) |= 1 << s;
            }
            if (n < 0x20) {
                s = (1 << n) - 1;
                *(int *)(w + 0x3B4) = s;
                if (*(int *)(w + 0x3CC) == s)
                    continue;
                if (*(int *)(w + 0x3C8) == s)
                    continue;
                if (*(int *)(w + 0x3D4) == s)
                    continue;
                if (*(int *)(w + 0x3D0) == s)
                    continue;
            }
            a = m + *(u16 *)(m + 0xA);
            if (*(int *)(w + 0x3BC) > 0x1000) {
                if (m[4])
                    func_8001BFE8(a, m[4], w);
                if (m[5])
                    func_8001C8D0(a + m[4] * 0x24, m[5], w);
            } else {
                if (m[4])
                    func_8001DEAC(a, v, m[4], w);
                if (m[5])
                    func_8001D210(a + m[4] * 0x24, v, m[5], w);
            }
        }
    }
}

/* Draws the record list a (n records of 0x2C bytes) as textured
   quadrilaterals: skips faces clipped by the masks at w + 0x3C8..0x3D4, culls
   by the GTE normal clip and takes the farthest vertex depth. Record word 10
   bit 30 picks the second UV set; past depth 0x780 a face of type 4 is handed
   to func_8001CC28, others get a neutral colour and a CLUT chosen by depth.
   Each POLY_FT4 is linked into the ordering table at w + 0x3B8. */
void func_8001C8D0(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    int k;
    unsigned char *prim;
    int d;

    for (i = n - 1; i >= 0; i--, a += 0x2C) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = (m >> 24) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20) || ((m >> 24) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2) | (1 << i3);
        if (m != 0) {
            if ((*(u32 *)(w + 0x3CC) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3C8) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D4) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D0) & m) == m)
                continue;
        }
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(int *)(w + i1 * 4 + 0x124) < *(int *)(w + i0 * 4 + 0x124))
            m = *(int *)(w + i0 * 4 + 0x124);
        else
            m = *(int *)(w + i1 * 4 + 0x124);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < *(u32 *)(w + i2 * 4 + 0x124))
            m = *(u32 *)(w + i2 * 4 + 0x124);
        if (m < *(u32 *)(w + i3 * 4 + 0x124))
            m = *(u32 *)(w + i3 * 4 + 0x124);
        m >>= 4;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = D_800B86B0;
        k = 2;
        if (((int *)a)[10] & 0x40000000)
            k = 6;
        if (m > 0x780) {
            if ((((int *)a)[10] & 0xFF) == 4) {
                *(unsigned char **)(w + 0x3B4) = a;
                *(u32 **)(w + 0x228) = *(u32 **)(w + 0x3B8) + m;
                func_8001CC28(i0, i1, i2, i3);
                continue;
            }
            d = m - 0x780;
            if (d >= 0x100)
                continue;
            *(int *)(prim + 4) = 0x2C808080;
            *(int *)(prim + 0xC) = ((int *)a)[k] + ((d << 12) & 0xF0000);
        } else {
            *(int *)(prim + 4) = ((int *)a)[1];
            *(int *)(prim + 0xC) = ((int *)a)[k];
        }
        *(int *)(prim + 0x14) = ((int *)a)[k + 1];
        *(int *)(prim + 0x1C) = ((int *)a)[k + 2];
        *(int *)(prim + 0x24) = ((int *)a)[k + 3];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i3 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
        D_800B86B0 += 0x28;
    }
}

void func_8001CC28(int a, int b, int c, int d)
{
    u32 *s = (u32 *)0x1F800000;
    u32 *P;
    u32 *p;

    P = *(u32 **)&s[0x3B4 / 4];
    s[0x100 / 4] = ((s[b] + s[c]) & 0xFFFEFFFE) >> 1;
    s[0x230 / 4] = (((P[2] & 0xFEFE) >> 1) + ((P[5] & 0xFEFE) >> 1)) | (P[2] & 0xFFFF0000);
    s[0x234 / 4] = P[3] & 0xFFFF0000;
    s[0x110 / 4] = (((int *)s)[0x124 / 4 + a] + ((int *)s)[0x124 / 4 + b] + ((int *)s)[0x124 / 4 + c] + ((int *)s)[0x124 / 4 + d]) >> 2;

    {
        int m, n;
        m = ((int *)s)[0x124 / 4 + a];
        n = ((int *)s)[0x124 / 4 + b];
        if (m < n)
            m = n;
        s[0x22C / 4] = m;
        if (s[0x22C / 4] < s[0x110 / 4])
            s[0x22C / 4] = s[0x110 / 4];
        if (s[0x22C / 4] <= 0x7800)
            s[0x22C / 4] = 0;
        else
            s[0x22C / 4] = (s[0x22C / 4] >> 4) - 0x780;
    }
    if (s[0x22C / 4] < 0x100) {
        p = (u32 *)D_800B869C[0]++;
        p[1] = 0x24808080;
        p[3] = P[2] + ((s[0x22C / 4] << 12) & 0xF0000);
        p[5] = P[3];
        p[7] = s[0x230 / 4];
        p[2] = s[a];
        p[4] = s[b];
        p[6] = s[0x100 / 4];
        addPrim(*(u32 **)&s[0x228 / 4], p);
    }
    {
        int m, n;
        m = ((int *)s)[0x124 / 4 + b];
        n = ((int *)s)[0x124 / 4 + d];
        if (m < n)
            m = n;
        s[0x22C / 4] = m;
        if (s[0x22C / 4] < s[0x110 / 4])
            s[0x22C / 4] = s[0x110 / 4];
        if (s[0x22C / 4] <= 0x7800)
            s[0x22C / 4] = 0;
        else
            s[0x22C / 4] = (s[0x22C / 4] >> 4) - 0x780;
    }
    if (s[0x22C / 4] < 0x100) {
        p = (u32 *)D_800B869C[0]++;
        p[1] = 0x24808080;
        p[3] = s[0x230 / 4] | ((s[0x22C / 4] << 12) & 0xF0000);
        p[5] = P[3];
        p[7] = P[5];
        p[2] = s[0x100 / 4];
        p[4] = s[b];
        p[6] = s[d];
        addPrim(*(u32 **)&s[0x228 / 4], p);
    }
    {
        int m, n;
        m = ((int *)s)[0x124 / 4 + d];
        n = ((int *)s)[0x124 / 4 + c];
        if (m < n)
            m = n;
        s[0x22C / 4] = m;
        if (s[0x22C / 4] < s[0x110 / 4])
            s[0x22C / 4] = s[0x110 / 4];
        if (s[0x22C / 4] <= 0x7800)
            s[0x22C / 4] = 0;
        else
            s[0x22C / 4] = (s[0x22C / 4] >> 4) - 0x780;
    }
    if (s[0x22C / 4] < 0x100) {
        p = (u32 *)D_800B869C[0]++;
        p[1] = 0x24808080;
        p[3] = s[0x230 / 4] | ((s[0x22C / 4] << 12) & 0xF0000);
        p[5] = P[5] | s[0x234 / 4];
        p[7] = P[4];
        p[2] = s[0x100 / 4];
        p[4] = s[d];
        p[6] = s[c];
        addPrim(*(u32 **)&s[0x228 / 4], p);
    }
    {
        int m, n;
        m = ((int *)s)[0x124 / 4 + a];
        n = ((int *)s)[0x124 / 4 + c];
        if (m < n)
            m = n;
        s[0x22C / 4] = m;
        if (s[0x22C / 4] < s[0x110 / 4])
            s[0x22C / 4] = s[0x110 / 4];
        if (s[0x22C / 4] <= 0x7800)
            s[0x22C / 4] = 0;
        else
            s[0x22C / 4] = (s[0x22C / 4] >> 4) - 0x780;
    }
    if (s[0x22C / 4] < 0x100) {
        p = (u32 *)D_800B869C[0]++;
        p[1] = 0x24808080;
        p[3] = s[0x230 / 4] | ((s[0x22C / 4] << 12) & 0xF0000);
        p[5] = P[4] | s[0x234 / 4];
        p[7] = P[2];
        p[2] = s[0x100 / 4];
        p[4] = s[c];
        p[6] = s[a];
        addPrim(*(u32 **)&s[0x228 / 4], p);
    }
}

/* Quadrilateral twin of func_8001DEAC for the record list a (n records of
   0x2C bytes, vertex normals in u): a face whose record level (word 10 & 7)
   exceeds w[0x3BC] >> 10 is handed to func_8001D5A8 for subdivision, with
   w + 0x224 pointing at the work block for the levels left; others become a
   POLY_FT4 linked into the ordering table at w + 0x3B8. Record word 10's low
   byte set keeps back-facing faces. */
void func_8001D210(unsigned char *a, unsigned char *u, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    unsigned char *prim;

    for (i = n - 1; i >= 0; i--, a += 0x2C) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = (m >> 24) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20) || ((m >> 24) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2) | (1 << i3);
        if (m != 0) {
            if ((*(u32 *)(w + 0x3CC) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3C8) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D4) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D0) & m) == m)
                continue;
        }
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(int *)(w + i1 * 4 + 0x124) < *(int *)(w + i0 * 4 + 0x124))
            m = *(int *)(w + i0 * 4 + 0x124);
        else
            m = *(int *)(w + i1 * 4 + 0x124);
        gte_stopz(w + 0x3B4);
        if (!(((int *)a)[10] & 0xFF) && *(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < *(u32 *)(w + i2 * 4 + 0x124))
            m = *(u32 *)(w + i2 * 4 + 0x124);
        if (m < *(u32 *)(w + i3 * 4 + 0x124))
            m = *(u32 *)(w + i3 * 4 + 0x124);
        m >>= 6;
        if (m == 0)
            continue;
        if ((((int *)a)[10] & 7) > (u32)(*(int *)(w + 0x3BC) >> 10)) {
            *(u32 **)(w + 0x228) = *(u32 **)(w + 0x3B8) + m;
            *(int *)(w + 0x22C) = ((int *)a)[1];
            *(int *)(w + 0x230) = ((int *)a)[2] & 0xFFFF0000;
            *(int *)(w + 0x234) = ((int *)a)[3] & 0xFFFF0000;
            *(unsigned char **)(w + 0x224) = (unsigned char *)(((((int *)a)[10] & 7) - (*(int *)(w + 0x3BC) >> 10)) * 0x34 + (int)w) + 0x204;
            func_8001D5A8(u + i0 * 8, u + i1 * 8, u + i2 * 8, u + i3 * 8,
                          ((int *)a)[2], ((int *)a)[3], ((int *)a)[4], ((int *)a)[5], w + 0x238);
            continue;
        }
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        prim = D_800B86B0;
        D_800B86B0 = prim + 0x28;
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0xC) = ((int *)a)[2];
        *(int *)(prim + 0x14) = ((int *)a)[3];
        *(int *)(prim + 0x1C) = ((int *)a)[4];
        *(int *)(prim + 0x24) = ((int *)a)[5];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i3 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
}

/* Splits the quad a b c d (corners in that order, texture words ta..td)
   into four by edge and centre midpoints written to mv, projects the nine
   points to 0x1F800100, and either recurses into each sub-quad that is not
   wholly off one screen edge (with mv + 0x34 as the next level's buffer) or,
   at the depth whose buffer is the one at 0x1F800224, adds a front-facing
   POLY_FT4 per visible sub-quad at D_800B86B0. */
void func_8001D5A8(void *a, void *b, void *c, void *d, u32 ta, u32 tb, u32 tc, u32 td, void *mv)
{
    char *m = mv;
    u32 *s = (u32 *)0x1F800000;
    u32 *ot = ((Scratch3F24 *)0x1F800000)->f228;
    int s1, s2;
    int i;
    int ha, hb, hc, hd;

    MID(0x00, a, b);
    MID(0x08, a, c);
    MID(0x10, a, d);
    MID(0x18, b, d);
    s1 = 0;
    s2 = 0;
    MID(0x20, c, d);

    gte_ldv3(a, m, b);
    gte_rtpt();
    ha = (ta & 0xFEFE) >> 1;
    hb = (tb & 0xFEFE) >> 1;
    UV(0) = ha + hb;
    hc = (tc & 0xFEFE) >> 1;
    UV(1) = ha + hc;
    gte_stsxy3c((void *)0x1F800100);
    gte_ldv3c(m + 8);
    gte_rtpt();
    hd = (td & 0xFEFE) >> 1;
    UV(2) = ha + hd;
    UV(3) = hb + hd;
    gte_stsxy3c((void *)0x1F80010C);
    gte_ldv3(c, m + 0x20, d);
    gte_rtpt();
    UV(4) = hc + hd;
    gte_stsxy3c((void *)0x1F800118);

    for (i = 8; i >= 0; i--) {
        if (*(short *)((char *)s + 0x100 + i * 4) < 0)
            s1 |= 1 << i;
        else if (*(short *)((char *)s + 0x100 + i * 4) >= 0x140)
            s1 |= 1 << (i + 16);
        if ((int)(*(u32 *)((char *)s + 0x100 + i * 4) & 0xFFFF0000) < 0)
            s2 |= 1 << i;
        else if ((int)(*(u32 *)((char *)s + 0x100 + i * 4) & 0xFFFF0000) > 0xEFFFFF)
            s2 |= 1 << (i + 16);
    }

    if (m == *(char **)&s[0x224 / 4]) {
        POLY_FT4 *p = (POLY_FT4 *)D_800B86B0;
        gte_ldsxy3(s[0x100 / 4], s[0x104 / 4], s[0x10C / 4]);
        gte_nclip();
        if (VIS(0x1B)) {
            gte_stopz(&s[0x3B4 / 4]);
            if ((int)s[0x3B4 / 4] > 0) {
                ((u32 *)p)[1] = s[0x22C / 4];
                ((u32 *)p)[3] = ta | s[0x230 / 4];
                ((u32 *)p)[5] = UV(0) | s[0x234 / 4];
                ((u32 *)p)[7] = UV(1);
                ((u32 *)p)[9] = UV(2);
                ((u32 *)p)[2] = s[0x100 / 4];
                ((u32 *)p)[4] = s[0x104 / 4];
                ((u32 *)p)[6] = s[0x10C / 4];
                ((u32 *)p)[8] = s[0x110 / 4];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s[0x104 / 4], s[0x108 / 4], s[0x110 / 4]);
        gte_nclip();
        if (VIS(0x36)) {
            gte_stopz(&s[0x3B4 / 4]);
            if ((int)s[0x3B4 / 4] > 0) {
                ((u32 *)p)[1] = s[0x22C / 4];
                ((u32 *)p)[3] = UV(0) | s[0x230 / 4];
                ((u32 *)p)[5] = tb | s[0x234 / 4];
                ((u32 *)p)[7] = UV(2);
                ((u32 *)p)[9] = UV(3);
                ((u32 *)p)[2] = s[0x104 / 4];
                ((u32 *)p)[4] = s[0x108 / 4];
                ((u32 *)p)[6] = s[0x110 / 4];
                ((u32 *)p)[8] = s[0x114 / 4];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s[0x10C / 4], s[0x110 / 4], s[0x118 / 4]);
        gte_nclip();
        if (VIS(0xD8)) {
            gte_stopz(&s[0x3B4 / 4]);
            if ((int)s[0x3B4 / 4] > 0) {
                ((u32 *)p)[1] = s[0x22C / 4];
                ((u32 *)p)[3] = UV(1) | s[0x230 / 4];
                ((u32 *)p)[5] = UV(2) | s[0x234 / 4];
                ((u32 *)p)[7] = tc;
                ((u32 *)p)[9] = UV(4);
                ((u32 *)p)[2] = s[0x10C / 4];
                ((u32 *)p)[4] = s[0x110 / 4];
                ((u32 *)p)[6] = s[0x118 / 4];
                ((u32 *)p)[8] = s[0x11C / 4];
                addPrim(ot, p);
                p++;
            }
        }
        gte_ldsxy3(s[0x110 / 4], s[0x114 / 4], s[0x11C / 4]);
        gte_nclip();
        if (VIS(0x1B0)) {
            gte_stopz(&s[0x3B4 / 4]);
            if ((int)s[0x3B4 / 4] > 0) {
                ((u32 *)p)[1] = s[0x22C / 4];
                ((u32 *)p)[3] = UV(2) | s[0x230 / 4];
                ((u32 *)p)[5] = UV(3) | s[0x234 / 4];
                ((u32 *)p)[7] = UV(4);
                ((u32 *)p)[9] = td;
                ((u32 *)p)[2] = s[0x110 / 4];
                ((u32 *)p)[4] = s[0x114 / 4];
                ((u32 *)p)[6] = s[0x11C / 4];
                ((u32 *)p)[8] = s[0x120 / 4];
                addPrim(ot, p);
                p++;
            }
        }
        D_800B86B0 = (char *)p;
        return;
    }
    if (VIS(0x1B))
        func_8001D5A8(a, m, m + 8, m + 0x10, ta, UV(0), UV(1), UV(2), m + 0x34);
    if (VIS(0x36))
        func_8001D5A8(m, b, m + 0x10, m + 0x18, UV(0), tb, UV(2), UV(3), m + 0x34);
    if (VIS(0xD8))
        func_8001D5A8(m + 8, m + 0x10, c, m + 0x20, UV(1), UV(2), tc, UV(4), m + 0x34);
    if (VIS(0x1B0))
        func_8001D5A8(m + 0x10, m + 0x18, m + 0x20, d, UV(2), UV(3), UV(4), td, m + 0x34);
}

/* Draws the record list a (n records of 0x24 bytes, vertex normals in u):
   skips faces clipped by the masks at w + 0x3C8..0x3D4, culls by the GTE
   normal clip unless record byte 0x20 is set, and takes the farthest vertex
   depth. A face whose record level (word 8 & 7) exceeds w[0x3BC] >> 10 is
   handed to func_8001E1CC for subdivision; others become a POLY_FT3 linked
   into the ordering table at w + 0x3B8. */
void func_8001DEAC(unsigned char *a, unsigned char *u, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    unsigned char *prim;

    for (i = n - 1; i >= 0; i--, a += 0x24) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        if ((m & 0x20) || ((m >> 8) & 0x20) || ((m >> 16) & 0x20))
            m = 0;
        else
            m = (1 << i0) | (1 << i1) | (1 << i2);
        if (m != 0) {
            if ((*(u32 *)(w + 0x3CC) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3C8) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D4) & m) == m)
                continue;
            if ((*(u32 *)(w + 0x3D0) & m) == m)
                continue;
        }
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(int *)(w + i1 * 4 + 0x124) < *(int *)(w + i0 * 4 + 0x124))
            m = *(int *)(w + i0 * 4 + 0x124);
        else
            m = *(int *)(w + i1 * 4 + 0x124);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0 && a[0x20] == 0)
            continue;
        if (m < *(u32 *)(w + i2 * 4 + 0x124))
            m = *(u32 *)(w + i2 * 4 + 0x124);
        m >>= 6;
        if (m == 0)
            continue;
        if ((((int *)a)[8] & 7) > (u32)(*(int *)(w + 0x3BC) >> 10)) {
            *(u32 **)(w + 0x228) = *(u32 **)(w + 0x3B8) + m;
            *(int *)(w + 0x22C) = ((int *)a)[1];
            *(int *)(w + 0x230) = ((int *)a)[2] & 0xFFFF0000;
            *(int *)(w + 0x234) = ((int *)a)[3] & 0xFFFF0000;
            func_8001E1CC(u + i0 * 8, u + i1 * 8, u + i2 * 8, ((int *)a)[2], ((int *)a)[3], ((int *)a)[4],
                          ((u32)((int *)a)[8] >> (*(int *)(w + 0x3BC) >> 10)) & 0xF0F0F0, w + 0x238);
            continue;
        }
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        prim = GetPrimFT3(0x20);
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0xC) = ((int *)a)[2];
        *(int *)(prim + 0x14) = ((int *)a)[3];
        *(int *)(prim + 0x1C) = ((int *)a)[4];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
}

/* Splits the triangle a b c (texture words ta..tc) at its edge midpoints,
   written to mv with their texture coordinates at mv + 0x18, and projects
   the six points to 0x1F800100. At level 0 it instead adds the projected
   triangle as a front-facing POLY_FT3 at D_800B869C. Otherwise the number
   of non-zero nibble groups in lvl (0xF0, 0xF000, 0xF00000) picks a split
   into four, three or two sub-triangles; each one not wholly off one
   screen edge recurses with lvl halved and mv + 0x20 as its buffer. */
void func_8001E1CC(void *a, void *b, void *c, u32 ta, u32 tb, u32 tc, u32 lvl, void *mv)
{
    char *m = mv;
    u32 *s = (u32 *)0x1F800000;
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
    TUV(0) = ha + hb;
    gte_stsxy3c(&s[0x100 / 4]);
    if (lvl == 0) {
        u32 *p;
        gte_ldsxy3(s[0x100 / 4], s[0x104 / 4], s[0x108 / 4]);
        gte_nclip();
        p = (u32 *)D_800B869C[0];
        gte_stopz(&s[0x3B4 / 4]);
        if ((int)s[0x3B4 / 4] <= 0)
            return;
        p[1] = s[0x22C / 4];
        p[3] = ta | s[0x230 / 4];
        p[5] = tb | s[0x234 / 4];
        p[7] = tc;
        p[2] = s[0x100 / 4];
        p[4] = s[0x104 / 4];
        p[6] = s[0x108 / 4];
        p[0] = (p[0] & 0xFF000000) | (**(u32 **)&s[0x228 / 4] & 0xFFFFFF);
        setaddr(*(u32 **)&s[0x228 / 4], p);
        *(unsigned char **)D_800B869C += 0x20;
        return;
    }
    MID(0x00, a, b);
    MID(0x08, b, c);
    MID(0x10, a, c);
    gte_ldv3c(m);
    gte_rtpt();
    hc = (tc & 0xFEFE) >> 1;
    TUV(1) = hb + hc;
    TUV(2) = ha + hc;
    gte_stsxy3c((void *)0x1F80010C);

    for (i = 5; i >= 0; i--) {
        if (*(short *)((char *)s + 0x100 + i * 4) < 0)
            s1 |= 1 << i;
        else if (*(short *)((char *)s + 0x100 + i * 4) >= 0x140)
            s1 |= 1 << (i + 16);
        if ((int)(*(u32 *)((char *)s + 0x100 + i * 4) & 0xFFFF0000) < 0)
            s2 |= 1 << i;
        else if ((int)(*(u32 *)((char *)s + 0x100 + i * 4) & 0xFFFF0000) > 0xEFFFFF)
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
            func_8001E1CC(a, m, m + 0x10, ta, TUV(0), TUV(2), lvl, m + 0x20);
        if (VIS(0x1A))
            func_8001E1CC(m, b, m + 8, TUV(0), tb, TUV(1), lvl, m + 0x20);
        if (VIS(0x34))
            func_8001E1CC(m + 0x10, m + 8, c, TUV(2), TUV(1), tc, lvl, m + 0x20);
        if (VIS(0x380))
            func_8001E1CC(m + 8, m + 0x10, m, TUV(1), TUV(2), TUV(0), lvl, m + 0x20);
    } else if (k == 2) {
        if (VIS(0x29))
            func_8001E1CC(a, m, m + 0x10, ta, TUV(0), TUV(2), lvl, m + 0x20);
        if (VIS(0xE))
            func_8001E1CC(m, b, c, TUV(0), tb, tc, lvl, m + 0x20);
        if (VIS(0x2C))
            func_8001E1CC(c, m + 0x10, m, tc, TUV(2), TUV(0), lvl, m + 0x20);
    } else if (j & 0xF0) {
        if (VIS(0xE))
            func_8001E1CC(m, b, c, TUV(0), tb, tc, lvl, m + 0x20);
        if (VIS(0xD))
            func_8001E1CC(a, m, c, ta, TUV(0), tc, lvl, m + 0x20);
    } else {
        if (VIS(0x23))
            func_8001E1CC(a, b, m + 0x10, ta, tb, TUV(2), lvl, m + 0x20);
        if (VIS(0x26))
            func_8001E1CC(m + 0x10, b, c, TUV(2), tb, tc, lvl, m + 0x20);
    }
}

/* Unless arg0 is 0xFC568000: prepares the scratchpad work area for the
   position D_800BC130, loads the transposed matrix D_800BC1DC and calls
   the grid-row drawer chosen by D_800B7C98. */
void func_8001E954(void *arg0)
{
    int *s2;
    unsigned char *s1;
    unsigned char *s0;
    int *q;

    if (arg0 == (void *)0xFC568000)
        return;

    q = (int *)(D_800B7E14 * 4 + D_800B8008);
    s2 = D_800BC130;
    *(int *)0x1F8003B8 = q[0x5E];

    s1 = (unsigned char *)0x1F800000;
    if (D_800B7C98)
        func_80023B3C((unsigned char *)0x1F800000);
    else
        func_8001EAEC((unsigned char *)0x1F800000);

    s0 = s1 + 0x374;
    TransposeMatrix((int *)D_800BC1DC, (int *)s0);
    SetRotMatrix(s0);

    if (D_800B7C98) {
        int a;
        int t;

        t = D_800B8114;
        a = ((-s2[0]) >> 11) + t % 4096;
        t = D_800B8120;
        *(int *)(s1 + 0x3C0) = a;
        *(int *)(s1 + 0x3C4) = ((-s2[2]) >> 11) + t % 4096;
        func_80023584(s1, *(int *)(s1 + 0x30C), 0,
                      ((int)0xFC568000 - s2[1]) >> 13);
    } else {
        *(int *)(s1 + 0x3C0) = (-s2[0]) >> 11;
        *(int *)(s1 + 0x3C4) = (-s2[2]) >> 11;
        if (D_800B8470)
            func_80022F9C(s2, s1);
        SetRotMatrix(s0);
        func_8001C2AC(s1, *(int *)(s1 + 0x30C), 0,
                      (-s2[1]) >> 13);
    }
}

#define W(o) (*(int *)(w + (o)))
#define H(o) (*(short *)(w + (o)))

#define QUAD(k, ha, hb, lb) \
    gte_ldv0(w + 0x3D8); \
    gte_rtv0tr(); \
    gte_stlvnl(w + 0x3E0); \
    { \
        int z = W(0x3E4); \
        int t = g[1] >> 12; \
        if (z + t >= 0) { \
            W((k) * 8) = W(0x3E0) * -t / z >> 11; \
            f |= ha; \
            W((k) * 8 + 0x20) = -(W(0x3E8) * -(g[1] >> 12) / W(0x3E4) >> 11); \
        } \
    } \
    { \
        int t = g[1] >> 12; \
        if (g[1] <= -0xBB8000) { \
            int z = W(0x3E4); \
            if (z + t >= -0xBB8) { \
                W((k) * 8 + 4) = W(0x3E0) * (-0xBB8 - t) / z >> 11; \
                f |= hb; \
                W((k) * 8 + 0x24) = -(W(0x3E8) * (-0xBB8 - (g[1] >> 12)) / W(0x3E4) >> 11); \
            } \
        } else { \
            int z = W(0x3E4); \
            if (z + t < -0xBB8) { \
                W((k) * 8 + 4) = W(0x3E0) * (-0xBB8 - t) / z >> 11; \
                f |= lb; \
                W((k) * 8 + 0x24) = -(W(0x3E8) * (-0xBB8 - (g[1] >> 12)) / W(0x3E4) >> 11); \
            } \
        } \
    }

#define DXY(a0, b0, a1, b1) \
    dx = W(a0) - W(a1); \
    dy = W(b0) - W(b1);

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

#define NEG(o) { int t = H(o); H(o) = -t; }

/* Variant of func_80023B3C with eight corner points: clears the row
   masks at w + 0x318, rotates the corner directions by the matrix at
   D_800BC130 + 0xAC and projects each onto the plane at height 0 and onto
   the one at -0xBB8, setting a bit in a mask for each that reaches it. If
   any does, builds five outline points at w + 0x40 (x) and w + 0x60 (z),
   passes the outline's edges to func_8001F9DC and stores their bounding
   box, offset by the camera position, at w + 0x308 to w + 0x314; otherwise
   that box is cleared. */
void func_8001EAEC(unsigned char *w)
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
        if (W(dy * 4 + 0x318))
            W(dy * 4 + 0x318) = 0;
    }
    W(0x3B0) = 0;
    W(0x3AC) = 0;
    W(0x3A8) = 0;
    SetTransMatrix(w + 0x394);
    g = D_800BC130;
    SetRotMatrix(g + 0x2B);
    for (i = 7; i >= 0; i--) {
        W(i * 4 + 0x20) = 0x200;
        W(i * 4) = 0x200;
    }
    H(0x3D8) = -0x311F;
    H(0x3DA) = -0x24D7;
    H(0x3DC) = 0x75E5;
    QUAD(0, 0x1000000, 0x2000000, 0x4000000)
    NEG(0x3D8)
    QUAD(1, 0x10000, 0x20000, 0x40000)
    NEG(0x3D8)
    NEG(0x3DA)
    QUAD(2, 0x100, 0x200, 0x400)
    NEG(0x3D8)
    QUAD(3, 1, 2, 4)
    W(0x30C) = 0xFF;
    W(0x308) = 0xFF;
    W(0x314) = -0xFF;
    W(0x310) = -0xFF;
    if (f != 0) {
        H(0x3D8) = 0;
        H(0x3DA) = D_800BC144[0];
        H(0x3DC) = 0;
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x394));
        SetRotMatrix(w + 0x394);
        H(0x3DA) = 0;
        s = g[1] >> 13;
        {
            short r = SquareRoot0(0x13237401 - s * s);
            H(0x3DC) = r;
            s = r;
        }
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = 0x138;
        H(0x3DC) = 0;
        W(0x40) = W(0x3E0) >> 10;
        W(0x60) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = -0x138;
        H(0x3DC) = 0;
        W(0x44) = W(0x3E0) >> 10;
        W(0x64) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = 0x600;
        H(0x3DC) = 0;
        W(0x48) = W(0x3E0) >> 10;
        W(0x68) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        if (g[1] > -0x800000)
            s = 0x5AA;
        else if (g[1] <= -0x2800000)
            s = 0x16A8;
        else
            s = (0x16A8 - ((((g[1] >> 23) - 1) >> 1) + 1) * 0x16A8) >> 2;
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = -0x600;
        H(0x3DC) = 0;
        W(0x4C) = W(0x3E0) >> 10;
        W(0x6C) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        i = 0;
        if (f & 0xFF000000)
            i++;
        W(0x50) = W(0x3E0) >> 10;
        W(0x70) = -(W(0x3E8) >> 10);
        if (f & 0xFF0000)
            i++;
        if (f & 0xFF00)
            i++;
        if (f & 0xFF)
            i++;
        if (i != 4) {
            for (i = 0; i < 8; i++) {
                if (W(i * 4) != 0x200) {
                    dx = abs(W(i * 4));
                    dy = abs(W(i * 4 + 0x20));
                    i++;
                    m = dx * dx + dy * dy;
                    break;
                }
            }
            for (; i < 8; i++) {
                if (W(i * 4) != 0x200) {
                    s = W(i * 4) * W(i * 4) + W(i * 4 + 0x20) * W(i * 4 + 0x20);
                    if (s < m)
                        m = s;
                }
            }
            m = SquareRoot0(m);
            DXY(0x44, 0x64, 0x4C, 0x6C)
            ANG()
            H(0x3DA) = a;
            H(0x3DC) = 0;
            RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
            SetRotMatrix(w + 0x374);
            H(0x3DA) = 0;
            H(0x3DC) = m << 10;
            gte_ldv0(w + 0x3D8);
            gte_rtv0tr();
            gte_stlvnl(w + 0x3E0);
            DXY(0x48, 0x68, 0x50, 0x70)
            W(0x4C) += W(0x3E0) >> 10;
            W(0x6C) -= W(0x3E8) >> 10;
            ANG()
            H(0x3DA) = a;
            H(0x3DC) = 0;
            RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
            SetRotMatrix(w + 0x374);
            H(0x3DA) = 0;
            H(0x3DC) = m << 10;
            gte_ldv0(w + 0x3D8);
            gte_rtv0tr();
            gte_stlvnl(w + 0x3E0);
            W(0x50) += W(0x3E0) >> 10;
            W(0x70) -= W(0x3E8) >> 10;
        }
        for (i = 4; i >= 0; i--) {
            if (W(0x308) > W(i * 4 + 0x40))
                W(0x308) = W(i * 4 + 0x40);
            if (W(0x310) < W(i * 4 + 0x40))
                W(0x310) = W(i * 4 + 0x40);
            if (W(0x30C) > W(i * 4 + 0x60))
                W(0x30C) = W(i * 4 + 0x60);
            if (W(0x314) < W(i * 4 + 0x60))
                W(0x314) = W(i * 4 + 0x60);
        }
        func_8001F9DC(W(0x40), W(0x60), W(0x44), W(0x64));
        func_8001F9DC(W(0x40), W(0x60), W(0x48), W(0x68));
        func_8001F9DC(W(0x44), W(0x64), W(0x4C), W(0x6C));
        func_8001F9DC(W(0x4C), W(0x6C), W(0x50), W(0x70));
        func_8001F9DC(W(0x50), W(0x70), W(0x48), W(0x68));
        s = ((g[0] >> 11) + 0x80800) >> 12;
        W(0x308) += s;
        W(0x310) += s;
        s = (0x80800 - (g[2] >> 11)) >> 12;
        W(0x30C) += s;
        W(0x314) += s;
    } else {
        W(0x314) = 0;
        W(0x310) = 0;
        W(0x30C) = 0;
        W(0x308) = 0;
    }
}

#undef W
#undef H
#undef QUAD
#undef DXY
#undef ANG
#undef NEG

#define W(o) (*(int *)(w + (o)))

/* Sets up the line marking from (x, z) to (x1, z1): the absolute deltas and
   the x and z steps (+1 or -1) to scratchpad 0x80..0x8C, both ends made
   relative to the origin at 0x308/0x30C, then runs the x-major or the
   z-major half. */
void func_8001F9DC(int x, int z, int x1, int z1)
{
    char *w = (char *)0x1F800000;

    W(0x80) = abs(x1 - x);
    W(0x84) = abs(z1 - z);
    x -= W(0x308);
    z -= W(0x30C);
    x1 -= W(0x308);
    z1 -= W(0x30C);
    W(0x88) = x1 < x ? -1 : 1;
    W(0x8C) = z1 < z ? -1 : 1;
    if (W(0x80) >= W(0x84))
        func_8001FAA8(x, z, x1, z1);
    else
        func_8001FB3C(x, z, x1, z1);
}

/* Marks the cells of a line from (x, z) towards x1 in the row masks at
   scratchpad 0x318, stepping x each time (the x-major half of
   func_8001F9DC); the deltas and steps are in scratchpad 0x80..0x8C. */
void func_8001FAA8(int x, int z, int x1, int z1)
{
    char *w = (char *)0x1F800000;
    int d2 = W(0x84) * 2;
    int e = d2 - W(0x80);
    int d = d2 - W(0x80) * 2;

    while (W(0x88) >= 0 ? x <= x1 : x >= x1) {
        W(z * 4 + 0x318) |= 1 << x;
        if (e >= 0) {
            e += d;
            z += W(0x8C);
        } else {
            e += d2;
        }
        x += W(0x88);
    }
}

/* The z-major half of the same line marking: steps z towards z1. */
void func_8001FB3C(int x, int z, int x1, int z1)
{
    char *w = (char *)0x1F800000;
    int d2 = W(0x80) * 2;
    int e = d2 - W(0x84);
    int d = d2 - W(0x84) * 2;

    while (W(0x8C) >= 0 ? z <= z1 : z >= z1) {
        W(z * 4 + 0x318) |= 1 << x;
        if (e >= 0) {
            e += d;
            x += W(0x88);
        } else {
            e += d2;
        }
        z += W(0x8C);
    }
}

#undef W

/* Draws the record list a (n records of 0x14 bytes) as textured triangles:
   culls each face by its GTE normal clip, takes the farthest vertex depth
   from w and links the packet into the ordering table at w + 0x3B8. Returns
   the end of the list. */
unsigned char *func_8001FBD0(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    unsigned char *prim;

    for (i = 0; i < n; i++, a += 0x14) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        m >>= 3;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = *(unsigned char **)D_800B869C;
        *(unsigned char **)D_800B869C = prim + 0x20;
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0xC) = ((int *)a)[2];
        *(int *)(prim + 0x14) = ((int *)a)[3];
        *(int *)(prim + 0x1C) = ((int *)a)[4];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
    return a;
}

/* Checks the 0x5920 tag of a record, projects its vertex triples through the
   GTE into the work area w (depth words halved), then runs the two optional
   follow-up routines. */
void func_8001FD98(unsigned char *a, unsigned char *w)
{
    unsigned char *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *src;

    p = a;
    if (*(unsigned short *)(p + 2) != 0x5920) {
        D_800B81C0++;
    } else {
        n = p[4];
        if (n >= 0x9F) {
            D_800B81C0 = 1;
        } else {
            src = p + 8;
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(w + i * 4);
                gte_stsz3c(w + 0x3C8);
                *(short *)(w + i * 2 + 0x278) = *(unsigned *)(w + 0x3C8) >> 1;
                *(short *)(w + i * 2 + 0x27A) = *(unsigned *)(w + 0x3CC) >> 1;
                *(short *)(w + i * 2 + 0x27C) = *(unsigned *)(w + 0x3D0) >> 1;
            }
            t = a + *(unsigned short *)(p + 6);
            if (p[0] != 0)
                t = func_8001FBD0(t, p[0], w);
            if (p[1] != 0)
                func_8001FEDC(t, p[1], w);
        }
    }
}

/* Draws the record list a (n records of 0x18 bytes) as textured
   quadrilaterals: culls each face by its GTE normal clip, takes the farthest
   vertex depth from w and links the packet into the ordering table at
   w + 0x3B8. Returns the end of the list. */
unsigned char *func_8001FEDC(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    unsigned char *prim;

    for (i = 0; i < n; i++, a += 0x18) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        if (m < (u32)*(short *)(w + i3 * 2 + 0x278))
            m = *(short *)(w + i3 * 2 + 0x278);
        m >>= 3;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = D_800B86B0;
        D_800B86B0 = prim + 0x28;
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0xC) = ((int *)a)[2];
        *(int *)(prim + 0x14) = ((int *)a)[3];
        *(int *)(prim + 0x1C) = ((int *)a)[4];
        *(int *)(prim + 0x24) = ((int *)a)[5];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x10) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x18) = *(int *)(w + i2 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i3 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
    return a;
}

/* Draws the record list a (n records of 0x1C bytes) as gouraud-shaded,
   textured triangles: culls each face by its GTE normal clip, takes the
   farthest vertex depth from w and links the packet into the ordering table
   at w + 0x3B8. Returns the end of the list. */
unsigned char *func_800200E4(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    unsigned char *prim;

    for (i = 0; i < n; i++, a += 0x1C) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = D_800B86AC;
        D_800B86AC = prim + 0x28;
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0x10) = ((int *)a)[2];
        *(int *)(prim + 0x1C) = ((int *)a)[3];
        *(int *)(prim + 0xC) = ((int *)a)[4];
        *(int *)(prim + 0x18) = ((int *)a)[5];
        *(int *)(prim + 0x24) = ((int *)a)[6];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x14) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i2 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
    return a;
}

/* Checks the 0x5930 tag of a record, projects its vertex triples through the
   GTE into the work area w, then runs the two optional
   follow-up routines. */
void func_800202C4(unsigned char *a, unsigned char *w)
{
    unsigned char *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *src;

    p = a;
    if (*(unsigned short *)(p + 2) != 0x5930) {
        D_800B81C0++;
    } else {
        n = p[4];
        if (n >= 0x9F) {
            D_800B81C0 = 1;
        } else {
            src = p + 8;
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(w + i * 4);
                gte_stsz3c(w + 0x3C8);
                *(short *)(w + i * 2 + 0x278) = *(int *)(w + 0x3C8);
                *(short *)(w + i * 2 + 0x27A) = *(int *)(w + 0x3CC);
                *(short *)(w + i * 2 + 0x27C) = *(int *)(w + 0x3D0);
            }
            t = a + *(unsigned short *)(p + 6);
            if (p[0] != 0)
                t = func_800200E4(t, p[0], w);
            if (p[1] != 0)
                func_800203FC(t, p[1], w);
        }
    }
}

/* Draws the record list a (n records of 0x24 bytes) as textured
   quadrilaterals: culls each face by its GTE normal clip, takes the farthest
   vertex depth from w and links the packet into the ordering table at
   w + 0x3B8. Returns the end of the list. */
unsigned char *func_800203FC(unsigned char *a, int n, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;
    unsigned char *prim;

    for (i = 0; i < n; i++, a += 0x24) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        if (m < (u32)*(short *)(w + i3 * 2 + 0x278))
            m = *(short *)(w + i3 * 2 + 0x278);
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        prim = D_800B86B8;
        D_800B86B8 = prim + 0x34;
        *(int *)(prim + 0x4) = ((int *)a)[1];
        *(int *)(prim + 0x10) = ((int *)a)[2];
        *(int *)(prim + 0x1C) = ((int *)a)[3];
        *(int *)(prim + 0x28) = ((int *)a)[4];
        *(int *)(prim + 0xC) = ((int *)a)[5];
        *(int *)(prim + 0x18) = ((int *)a)[6];
        *(int *)(prim + 0x24) = ((int *)a)[7];
        *(int *)(prim + 0x30) = ((int *)a)[8];
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x14) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i2 * 4);
        *(int *)(prim + 0x2C) = *(int *)(w + i3 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
    return a;
}

/* Draws the record list a (n records of 0x14 bytes) as lit, textured triangles:
   culls each face by its GTE normal clip, takes the farthest vertex depth
   from w, lights the three vertex normals in u and links the packet into the
   ordering table at w + 0x3B8. Returns the end of the list. */
unsigned char *func_80020628(unsigned char *a, int n, unsigned char *u, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2;
    unsigned char *prim;
    int code;
    int nv;

    for (i = 0; i < n; i++, a += 0x14) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        code = 0x34808080;
        prim = D_800B86AC;
        D_800B86AC = prim + 0x28;
        gte_ldrgb(&code);
        nv = *(int *)(a + 4);
        gte_ldv3(u + (nv & 0xFF) * 8, u + ((nv >> 5) & 0x7F8), u + ((nv >> 13) & 0x7F8));
        gte_nct();
        *(int *)(prim + 0xC) = *(int *)(a + 0x8);
        *(int *)(prim + 0x18) = *(int *)(a + 0xC);
        gte_strgb3(prim + 4, prim + 0x10, prim + 0x1C);
        *(int *)(prim + 0x24) = *(int *)(a + 0x10);
        *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
        *(int *)(prim + 0x14) = *(int *)(w + i1 * 4);
        *(int *)(prim + 0x20) = *(int *)(w + i2 * 4);
        addPrim(*(u32 **)(w + 0x3B8) + m, prim);
    }
    return a;
}

/* Checks the 0x5940 tag of a record, projects its vertex triples through the
   GTE into the work area w, then runs the two optional follow-up routines. */
void func_80020854(unsigned char *a, unsigned char *w)
{
    unsigned char *p;
    int i, m;
    unsigned char n;
    unsigned char *t, *u, *src;

    p = a;
    if (*(unsigned short *)(p + 2) != 0x5940) {
        D_800B81C0++;
    } else {
        n = p[4];
        if (n >= 0x9F) {
            D_800B81C0 = 1;
        } else {
            src = p + 0xC;
            m = n;
            for (i = 0; i < m; i += 3) {
                gte_ldv3c(src + i * 8);
                gte_rtpt();
                gte_stsxy3c(w + i * 4);
                gte_stsz3c(w + 0x3C8);
                *(short *)(w + i * 2 + 0x278) = *(int *)(w + 0x3C8);
                *(short *)(w + i * 2 + 0x27A) = *(int *)(w + 0x3CC);
                *(short *)(w + i * 2 + 0x27C) = *(int *)(w + 0x3D0);
            }
            t = a + *(unsigned short *)(p + 0xA);
            u = a + *(unsigned short *)(p + 8);
            if (p[0] != 0)
                t = func_80020628(t, p[0], u, w);
            if (p[1] != 0)
                func_800209A8(t, p[1], u, w);
        }
    }
}

/* Draws the record list a (n records of 0x18 bytes) as quadrilaterals:
   culls each face by its GTE normal clip and takes the farthest vertex depth
   from w. A record with word 4 bit 25 set becomes a lit, textured POLY_GT4
   (vertex normals in u), any other a flat POLY_F4; each is linked into the
   ordering table at w + 0x3B8. Returns the end of the list. */
unsigned char *func_800209A8(unsigned char *a, int n, unsigned char *u, unsigned char *w)
{
    int i;
    u32 m;
    int i0, i1, i2, i3;

    for (i = 0; i < n; i++, a += 0x18) {
        m = *(u32 *)a;
        i0 = m & 0xFF;
        i1 = (m >> 8) & 0xFF;
        i2 = (m >> 16) & 0xFF;
        i3 = m >> 24;
        gte_ldsxy3(*(int *)(w + i0 * 4), *(int *)(w + i1 * 4), *(int *)(w + i2 * 4));
        gte_nclip();
        if (*(short *)(w + i0 * 2 + 0x278) > *(short *)(w + i1 * 2 + 0x278))
            m = *(short *)(w + i0 * 2 + 0x278);
        else
            m = *(short *)(w + i1 * 2 + 0x278);
        gte_stopz(w + 0x3B4);
        if (*(int *)(w + 0x3B4) <= 0)
            continue;
        if (m < (u32)*(short *)(w + i2 * 2 + 0x278))
            m = *(short *)(w + i2 * 2 + 0x278);
        if (m < (u32)*(short *)(w + i3 * 2 + 0x278))
            m = *(short *)(w + i3 * 2 + 0x278);
        m >>= 6;
        if (m == 0)
            continue;
        if (m >= 0x880)
            continue;
        if (((int *)a)[4] & 0x2000000) {
            unsigned char *prim;
            int code;
            int nv;

            code = 0x3C808080;
            prim = D_800B86B8;
            D_800B86B8 = prim + 0x34;
            gte_ldrgb(&code);
            nv = ((int *)a)[1];
            gte_ldv3(u + (nv & 0xFF) * 8, u + ((nv >> 5) & 0x7F8), u + ((nv >> 13) & 0x7F8));
            gte_nct();
            *(int *)(prim + 0xC) = ((int *)a)[2];
            *(int *)(prim + 0x18) = ((int *)a)[3];
            gte_strgb3(prim + 4, prim + 0x10, prim + 0x1C);
            gte_ldv0(u + ((u32)nv >> 24) * 8);
            gte_ncs();
            *(int *)(prim + 0x24) = ((int *)a)[4];
            *(int *)(prim + 0x30) = ((int *)a)[5];
            gte_strgb(prim + 0x28);
            *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
            *(int *)(prim + 0x14) = *(int *)(w + i1 * 4);
            *(int *)(prim + 0x20) = *(int *)(w + i2 * 4);
            *(int *)(prim + 0x2C) = *(int *)(w + i3 * 4);
            addPrim(*(u32 **)(w + 0x3B8) + m, prim);
        } else {
            unsigned char *prim;

            prim = D_800B8444;
            D_800B8444 = prim + 0x18;
            *(int *)(prim + 0x4) = ((int *)a)[1];
            *(int *)(prim + 0x8) = *(int *)(w + i0 * 4);
            *(int *)(prim + 0xC) = *(int *)(w + i1 * 4);
            *(int *)(prim + 0x10) = *(int *)(w + i2 * 4);
            *(int *)(prim + 0x14) = *(int *)(w + i3 * 4);
            addPrim(*(u32 **)(w + 0x3B8) + m, prim);
        }
    }
    return a;
}

/* Draws the objects near the camera: the 16 entries of D_800B8760, the
   player object D_800BC790[0] part by part, the other entries of
   D_800BC790, and the D_800B7C94, D_800B804C, D_800B80B8 and D_800B8564
   primitives. */
void func_80020D08(void)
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
    char *e; /* FAKE(pad): unused local; purpose unknown */
    char *ob;

    w = (Scratch3F24 *)0x1F800000;
    w->ot = *(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178);
    w->cam = D_800BC130;
    w->sv[1] = 0;
    w->sv[0] = 0;
    w->sv[2] = D_800BC148[0];
    RotMatrixYXZ(w->sv, w->m3E0);
    TransposeMatrix(w->m3E0, m);
    TransposeMatrix(D_800BC130 + 0x2B, w->m3E0);
    func_80022C7C(w);
    func_80022774((Obj3F24 *)D_800B85D0, m, w);
    i = 0;
    lim = 0xF423F;
    for (; i < 0x10; i++) {
        if (((Obj8760 *)D_800B8760)[i].flags & 0x100) {
            Obj8760 *b = &((Obj8760 *)D_800B8760)[i];
            x = (b->pos[0] - w->cam[0]) >> 12;
            y = (b->pos[1] - w->cam[1]) >> 12;
            z = (b->pos[2] - w->cam[2]) >> 12;
            if (abs(x) + abs(y) + abs(z) <= 0xAFFF) {
                w->dist = x * x + y * y + z * z;
                if (w->dist <= 0x120F7800) {
                    SetRotMatrix(w->m3E0);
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
                    gte_stlvnl(&w->m3E0[5]);
                    gte_SetTransMatrix(w->m3E0);
                    w->sv[0] = b->ang[0];
                    w->sv[1] = b->ang[1];
                    w->sv[2] = b->ang[2];
                    RotMatrixYXZ(w->sv, m);
                    SetMulMatrix(w->m3E0, m);
                    if (w->dist <= lim)
                        func_800202C4(D_800B86B4, (unsigned char *)w);
                    else
                        func_8001FD98(D_800B86A8, (unsigned char *)w);
                }
            }
        }
    }
    if (D_800B868C == 2 && D_800B80C0 == 0 && (*D_800BC790[0] & 0x700) == 0x700) {
        ob = (char *)D_800BC790[0];
        m2[7] = 0;
        m2[6] = 0;
        m2[5] = 0;
        MulMatrix0(D_800BCE68, ob + 0xD0, m);
        SetLightMatrix((short *)m);
        w->sv[0] = OW(0x238);
        w->sv[1] = OW(0x23C);
        w->sv[2] = OW(0x234);
        RotMatrix(w->sv, m);
        SetRotMatrix(m);
        m[5] = 0;
        m[6] = OW(0x178);
        m[7] = OW(0x17C);
        SetTransMatrix(m);
        if (OW(0x298) != 0)
            func_800223D8((unsigned char *)ob, 0, (unsigned char *)w);
        if (OW(0x298) >= 2)
            func_800223D8((unsigned char *)ob, 1, (unsigned char *)w);
        if (OW(0x148) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x180), m);
            func_80020854(*(unsigned char **)(ob + 0x148), (unsigned char *)w);
        }
        if (OW(0x14C) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x18C), m);
            if (OW(0x13C) != 0) {
                if (OW(8) == 0) {
                    w->sv[1] = OW(0x13C);
                    w->sv[0] = 0;
                } else {
                    w->sv[0] = -OW(0x13C);
                    w->sv[1] = 0;
                }
                w->sv[2] = 0;
                RotMatrixYXZ(w->sv, m2);
                SetMulMatrix(m, m2);
                func_80020854(*(unsigned char **)(ob + 0x14C), (unsigned char *)w);
                SetRotMatrix(m);
            } else {
                func_80020854(*(unsigned char **)(ob + 0x14C), (unsigned char *)w);
            }
        }
        if (OW(0x170) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1F8), m);
            if (OW(0x13C) != 0) {
                if (OW(8) == 0) {
                    w->sv[1] = -OW(0x13C);
                    w->sv[0] = 0;
                } else {
                    w->sv[0] = OW(0x13C);
                    w->sv[1] = 0;
                }
                w->sv[2] = 0;
                RotMatrixYXZ(w->sv, m2);
                SetMulMatrix(m, m2);
                func_80020854(*(unsigned char **)(ob + 0x170), (unsigned char *)w);
                SetRotMatrix(m);
            } else {
                func_80020854(*(unsigned char **)(ob + 0x170), (unsigned char *)w);
            }
        }
        if (OW(0x158) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1B0), m);
            w->sv[1] = -OW(0x23C) * 2;
            w->sv[2] = 0;
            w->sv[0] = 0;
            RotMatrixYXZ(w->sv, m2);
            w->sv[0] = OW(0x21C);
            w->sv[1] = OW(0x220);
            w->sv[2] = OW(0x224);
            RotMatrixYXZ(w->sv, m3);
            MulMatrix((S32 *)m3, (Blk32 *)m2);
            SetMulMatrix(m, m3);
            func_80020854(*(unsigned char **)(ob + 0x158), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x15C) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1BC), m);
            w->sv[1] = -OW(0x23C) * 2;
            w->sv[2] = 0;
            w->sv[0] = 0;
            RotMatrixYXZ(w->sv, m2);
            w->sv[0] = OW(0x228);
            w->sv[1] = OW(0x22C);
            w->sv[2] = OW(0x230);
            RotMatrixYXZ(w->sv, m3);
            MulMatrix((S32 *)m3, (Blk32 *)m2);
            SetMulMatrix(m, m3);
            func_80020854(*(unsigned char **)(ob + 0x15C), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x160) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1C8), m);
            w->sv[0] = OW(0x234) >> 1;
            if (*(int *)(D_800B71A8 + 0x60) == 1)
                w->sv[0] = w->sv[0] >> 2;
            w->sv[2] = 0;
            w->sv[1] = 0;
            RotMatrixYXZ(w->sv, m2);
            SetMulMatrix(m, m2);
            func_80020854(*(unsigned char **)(ob + 0x160), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x164) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1D4), m);
            w->sv[0] = -OW(0x234) >> 1;
            if (*(int *)(D_800B71A8 + 0x60) == 1)
                w->sv[0] = w->sv[0] >> 2;
            w->sv[2] = 0;
            w->sv[1] = 0;
            RotMatrixYXZ(w->sv, m2);
            SetMulMatrix(m, m2);
            func_80020854(*(unsigned char **)(ob + 0x164), (unsigned char *)w);
            SetRotMatrix(m);
        }
        m[5] = 0;
        m[6] = OW(0x178);
        m[7] = OW(0x17C);
        SetTransMatrix(m);
        func_80020854(*(unsigned char **)(ob + 0x144), (unsigned char *)w);
        if (OW(0x168) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1E0), m);
            w->sv[2] = 0;
            w->sv[0] = 0;
            w->sv[1] = -OW(0x140);
            if (w->sv[1] < -0x200)
                w->sv[1] = -0x200;
            RotMatrixYXZ(w->sv, m2);
            SetMulMatrix(m, m2);
            func_80020854(*(unsigned char **)(ob + 0x168), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x16C) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1EC), m);
            w->sv[2] = 0;
            w->sv[0] = 0;
            w->sv[1] = OW(0x140);
            if (w->sv[1] > 0x200)
                w->sv[1] = 0x200;
            RotMatrixYXZ(w->sv, m2);
            SetMulMatrix(m, m2);
            func_80020854(*(unsigned char **)(ob + 0x16C), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x150) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x198), m);
            w->sv[0] = OW(0x204);
            w->sv[1] = OW(0x208);
            w->sv[2] = OW(0x20C);
            RotMatrixYXZ(w->sv, m3);
            if (*(int *)(D_800B71A8 + 0x60) == 1)
                w->sv[0] = OW(0x238) * 4 + (OW(0x234) >> 2);
            else
                w->sv[0] = OW(0x238) * 4 + OW(0x234);
            if (w->sv[0] > 0) {
                w->sv[2] = 0;
                w->sv[1] = 0;
                RotMatrixYXZ(w->sv, m2);
                MulMatrix((S32 *)m3, (Blk32 *)m2);
            }
            SetMulMatrix(m, m3);
            func_80020854(*(unsigned char **)(ob + 0x150), (unsigned char *)w);
            SetRotMatrix(m);
        }
        if (OW(0x154) != 0) {
            func_80022334((int *)(ob + 0x174), (int *)(ob + 0x1A4), m);
            w->sv[0] = OW(0x210);
            w->sv[1] = OW(0x214);
            w->sv[2] = OW(0x218);
            RotMatrixYXZ(w->sv, m3);
            if (*(int *)(D_800B71A8 + 0x60) == 1)
                w->sv[0] = OW(0x238) * 4 - (OW(0x234) >> 2);
            else
                w->sv[0] = OW(0x238) * 4 - OW(0x234);
            if (w->sv[0] > 0) {
                w->sv[2] = 0;
                w->sv[1] = 0;
                RotMatrixYXZ(w->sv, m2);
                MulMatrix((S32 *)m3, (Blk32 *)m2);
            }
            SetMulMatrix(m, m3);
            func_80020854(*(unsigned char **)(ob + 0x154), (unsigned char *)w);
            SetRotMatrix(m);
        }
    }
    if (D_800B868C == 1 || (D_800B868C == 2 && D_800B80C0 == 0))
        i = 1;
    else
        i = 0;
    for (; i < 0x40; i++) {
        int *o;
        char *t;
        int dx, dz;
        if ((D_800BC790[i][0] & 0x500) != 0x500)
            continue;
        o = D_800BC790[i];
        dx = o[9] - w->cam[0];
        x = dx >> 12;
        y = (o[10] - w->cam[1]) >> 12;
        dz = o[11] - w->cam[2];
        z = dz >> 12;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        w->dist = x * x + y * y + z * z;
        if (w->dist > 0x120F7800)
            continue;
        t = D_800B808C + o[1] * 0x1C;
        gte_SetRotMatrix(w->m3E0);
        if (o[0] & 0x1000000) {
            x -= dx >> 19;
            y += SquareRoot0(w->dist) >> 7;
            z -= dz >> 19;
        }
        if (w->dist < *(int *)(t + 0x18)) {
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
        gte_stlvnl(&w->m3E0[5]);
        gte_SetTransMatrix(w->m3E0);
        w->sv[0] = o[13];
        w->sv[1] = o[14];
        w->sv[2] = o[15];
        RotMatrixYXZ(w->sv, m);
        SetMulMatrix(w->m3E0, m);
        if (w->dist < *(int *)(t + 0x18) && (*(int *)t & 4))
            func_800202C4(*(unsigned char **)(t + 0xC), (unsigned char *)w);
        else if (w->dist < *(int *)(t + 0x14) && (*(int *)t & 2))
            func_8001FD98(*(unsigned char **)(t + 8), (unsigned char *)w);
        else
            func_8001FD98(*(unsigned char **)(t + 4), (unsigned char *)w);
    }
    if (*D_800B7C94 & 0x100) {
        int f = (((Obj7C94 *)D_800B7C94)->t >> 8) % ((Obj7C94 *)D_800B7C94)->n;
        int *u;
        int *p;
        int o = D_800B7E14 * 0x28 + 0x38;
        u = ((Obj7C94 *)D_800B7C94)->uv + f * 4;
        p = (int *)((char *)D_800B7C94 + o);
        p[3] = u[0];
        p[5] = u[1];
        p[7] = u[2];
        p[9] = u[3];
        addPrim(w->ot, p);
        if (D_800B803C[0x110 / 4] & 0x10) {
            Obj7C94 *g = (Obj7C94 *)D_800B7C94 + 1;
            u = g->uv + f * 4;
            p = (int *)((char *)g + o);
            p[3] = u[0];
            p[5] = u[1];
            p[7] = u[2];
            p[9] = u[3];
            addPrim(w->ot, p);
        }
    }
    if (D_800B86CC != 0 && D_800B7C98 == 0) {
        w->m3E0[7] = 0;
        w->m3E0[6] = 0;
        w->m3E0[5] = 0;
        gte_SetTransMatrix(w->m3E0);
        TransposeMatrix(D_800BC1DC, w->m3E0);
        gte_SetRotMatrix(w->m3E0);
        for (i = 0; i < D_800B86CC; i++) {
            Obj804C *a = &((Obj804C *)D_800B804C)[i];
            LINE_F2 *l = a->l[D_800B7E14];
            gte_ldv3c(a->v[0]);
            gte_rtpt();
            gte_stsxy3(&l[0].x0, &l[0].x1, &l[1].x0);
            gte_stsz3c(&sz[0]);
            gte_ldv3c(a->v[3]);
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
    if (D_800B8730 != 0 &&
        (((D_800B83B4 & 0x40000) && D_800B7C98 == 0) || ((D_800B83B4 & 0x80000) && D_800B7C98 != 0))) {
        w->m3E0[7] = 0;
        w->m3E0[6] = 0;
        w->m3E0[5] = 0;
        gte_SetTransMatrix(w->m3E0);
        TransposeMatrix(D_800BC1DC, w->m3E0);
        gte_SetRotMatrix(w->m3E0);
        if (D_800B7C98 != 0 || (D_800B83B4 & 0x200000))
            cnt = D_800B8730;
        else
            cnt = D_800B8730 >> 2;
        for (i = 0; i < cnt; i++) {
            Obj80B8 *a = &((Obj80B8 *)D_800B80B8)[i];
            if ((D_800B84E0 + i) & a->mask) {
                TILE_1 *l = a->t[D_800B7E14];
                gte_ldv3c(a->v[0]);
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
    for (i = 0; i < D_800B8124; i++) {
        short *v;
        Obj8564 *b;
        if (!(((Obj8564 *)D_800B8564)[i].flags & 0x100))
            continue;
        b = &((Obj8564 *)D_800B8564)[i];
        x = (b->pos[0] - w->cam[0]) >> 12;
        y = (b->pos[1] - w->cam[1]) >> 12;
        z = (b->pos[2] - w->cam[2]) >> 12;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        w->dist = x * x + y * y + z * z;
        if (w->dist > 0x120F7800)
            continue;
        if (w->dist <= 0xEFFFF) {
            v = b->v[1][0];
            w->sv[0] = x << 2;
            w->sv[1] = y << 2;
            w->sv[2] = z << 2;
        } else {
            v = b->v[0][0];
            w->sv[0] = x;
            w->sv[1] = y;
            w->sv[2] = z;
        }
        gte_SetRotMatrix(w->m3E0);
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->m3E0[5]);
        gte_SetTransMatrix(w->m3E0);
        w->sv[0] = b->ang[0];
        w->sv[1] = b->ang[1];
        w->sv[2] = b->ang[2];
        RotMatrixYXZ(w->sv, m);
        SetMulMatrix(w->m3E0, m);
        gte_ldv3c(v);
        gte_rtpt();
        gte_stsxy3c(w->f0);
        gte_stsz3c(&w->f238[(0x278 - 0x238) / 4]);
        d = *(short *)((char *)w + 0x278);
        if (d <= *(short *)((char *)w + 0x27A))
            d = *(short *)((char *)w + 0x27A);
        if (d < *(short *)((char *)w + 0x27C))
            d = *(short *)((char *)w + 0x27C);
        if (w->dist <= 0xEFFFF)
            d >>= 6;
        else
            d >>= 4;
        if (d != 0 && d < 0x880) {
            int *p = (int *)&b->f3[D_800B7E14];
            int *q = (int *)&b->t1[D_800B7E14];
            q[2] = p[2] = w->f0[0];
            p[3] = w->f0[1];
            p[4] = w->f0[2];
            addPrim(w->ot + d, p);
            addPrim(w->ot + d, q);
        }
    }
}

/* Stores pos minus the transformed point of vec into out[5..7] and passes out to SetTransMatrix. */
void func_80022334(int *pos, int *vec, int *out) {
    int t[3];
    Vec3S *sv = (Vec3S *)0x1F8003D8;
    sv->x = vec[0];
    sv->y = vec[1];
    sv->z = vec[2];
    ApplyRotMatrix(sv, t);
    out[5] = pos[0] - t[0];
    out[6] = pos[1] - t[1];
    out[7] = pos[2] - t[2];
    SetTransMatrix(out);
}

/* Builds five points of shape k of object o in w (a centre, whose third
   coordinate is o[0x294] - o[0x240] / 4 plus the low two bits of
   D_800B84E0, and four corners), projects them through the GTE and links
   four semi-transparent POLY_F3 from the object's packet buffer for frame
   D_800B7E14, then entry k of the draw-mode buffer at (&D_800B7F10)[frame],
   into the ordering table at the farthest depth. */
void func_800223D8(unsigned char *o, int k, unsigned char *w)
{
    int color;
    int c;
    int n;
    int i;
    int z;
    unsigned char *p;
    unsigned char *q;
    int d;

    if (D_800B84E0 & 1) {
        int mask = 0xFFFFFF;
        c = *(int *)(o + 0x29C);
        c = c & mask;
    } else {
        c = *(int *)(o + 0x2A0);
    }
    color = c | 0x22000000;
    n = 1;
    ((short *)w)[0] = *(int *)(o + (k << 3) + 0x244);
    ((short *)w)[1] = *(int *)(o + (k << 3) + 0x248);
    ((short *)w)[2] = *(int *)(o + 0x294) - (*(int *)(o + 0x240) >> 2) + (D_800B84E0 & 3);
    for (i = 0; i < 4; i++, n++) {
        ((short *)w)[n * 4] = *(int *)(o + (k * 32 + i * 8) + 0x254);
        ((short *)w)[n * 4 + 1] = *(int *)(o + (k * 32 + i * 8) + 0x258);
        ((short *)w)[n * 4 + 2] = *(int *)(o + 0x294);
    }
    for (i = 0; i < n; i += 3) {
        gte_ldv3c(w + i * 8);
        gte_rtpt();
        gte_stsxy3c(w + (i * 4 + 0x48));
        gte_stsz3c(w + (i * 4 + 0x6C));
    }
    z = *(int *)(w + 0x6C);
    for (i = 1; i < n; i++) {
        if (z < *(int *)(w + i * 4 + 0x6C))
            z = *(int *)(w + i * 4 + 0x6C);
    }
    z >>= 6;
    d = D_800B7E14;
    p = o + (d * 0xA0 + 0x2B8) + k * 0x50;
    *(int *)(p + 0x8) = *(int *)(w + 0x48);
    *(int *)(p + 0xC) = *(int *)(w + 0x4C);
    *(int *)(p + 0x10) = *(int *)(w + 0x50);
    *(int *)(p + 0x4) = color;
    addPrim(*(u32 **)(w + 0x3B8) + z, p);
    q = p;
    p += 0x14;
    *(int *)(p + 0x8) = *(int *)(w + 0x48);
    *(int *)(p + 0xC) = *(int *)(w + 0x50);
    *(int *)(p + 0x10) = *(int *)(w + 0x54);
    *(int *)(p + 0x4) = color;
    addPrim(*(u32 **)(w + 0x3B8) + z, p);
    *(int *)(q + 0x30) = *(int *)(w + 0x48);
    *(int *)(q + 0x34) = *(int *)(w + 0x54);
    *(int *)(q + 0x38) = *(int *)(w + 0x58);
    *(int *)(q + 0x2C) = color;
    p = q + 0x28;
    addPrim(*(u32 **)(w + 0x3B8) + z, p);
    *(int *)(q + 0x44) = *(int *)(w + 0x48);
    *(int *)(q + 0x48) = *(int *)(w + 0x58);
    *(int *)(q + 0x4C) = *(int *)(w + 0x4C);
    *(int *)(q + 0x40) = color;
    p = q + 0x3C;
    addPrim(*(u32 **)(w + 0x3B8) + z, p);
    addPrim(*(u32 **)(w + 0x3B8) + z, ((char **)&D_800B7F10)[d] + k * 8);
}

void func_80022774(Obj3F24 *a0, void *a1, Scratch3F24 *w)
{
    int i;
    int *r;
    char *q;
    u32 *p;
    int *t;
    int dx, dy, dz;
    int z;
    int cx;

    w->sv[2] = 0;
    w->sv[0] = 0;
    w->sv[1] = D_800B803C[0x38 / 4];
    RotMatrixYXZ(w->sv, w->m308);
    MulMatrix2(w->m3E0, w->m308);
    for (i = 0; i < 32; i++) {
        int *c;
        if ((a0[i].f[0] & 0x500) != 0x500)
            continue;
        c = w->cam;
        cx = c[0];
        dx = (a0[i].f[1] - cx) >> 12;
        dy = (a0[i].f[2] - c[1]) >> 12;
        dz = (a0[i].f[3] - c[2]) >> 12;
        r = (int *)&a0[i];
        if (abs(dx) + abs(dy) + abs(dz) > 0xAFFF)
            continue;
        w->dist = dx * dx + dy * dy + dz * dz;
        if (w->dist > 0x120F7800)
            continue;
        q = a0[i].v0;
        SetRotMatrix(w->m3E0);
        if (w->dist < 1000000) {
            q = a0[i].v1;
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
        gte_stlvnl(&w->m3E0[5]);
        gte_SetTransMatrix(w->m3E0);
        if (r[0] & 0x10000000) {
            SetRotMatrix(a1);
        } else if (r[0] & 3) {
            SetRotMatrix(w->m308);
        }
        gte_ldv0(q + 0x18);
        gte_rtps();
        gte_stsxy(&w->sxy[3]);
        gte_stsz(&w->sz[0]);
        gte_ldv3c(q);
        gte_rtpt();
        gte_stsxy3c(w->sxy);
        if (r[0] & 3) {
            gte_stsz3c(&w->sz[1]);
            if (w->sz[1] < w->sz[0])
                z = w->sz[0];
            else
                z = w->sz[1];
            if (z < w->sz[2])
                z = w->sz[2];
            if (z < w->sz[3])
                z = w->sz[3];
            z >>= 4;
        } else {
            z = w->sz[0] >> 4;
        }
        if ((unsigned)(z - 1) >= 0x87F)
            continue;
        p = (u32 *)((char *)r + (D_800B7E14 * 40 + 0x38));
        if (r[0x28 / 4] != 0) {
            int v = r[0x24 / 4] >> 8;
            p[1] = r[0x20 / 4] | (v * 0x010101);
        } else {
            p[1] = r[0x20 / 4];
        }
        p[2] = w->sxy[0];
        p[4] = w->sxy[1];
        p[6] = w->sxy[2];
        p[8] = w->sxy[3];
        t = (int *)(r[0xC8 / 4] + ((r[0x14 / 4] >> 8) % r[0x2C / 4]) * 16);
        p[3] = t[0];
        p[5] = t[1];
        p[7] = t[2];
        p[9] = t[3];
        if (w->dist < 1000000) {
            if ((r[0] & 0xF) == 3) {
                w->f22C = 0x2E808080;
                w->f228 = w->ot + (z >> 2);
                w->f230 = t[0] & 0xFFFF0000;
                w->f234 = t[1] & 0xFFFF0000;
                w->f224 = w->f238;
                func_8001D5A8(q, q + 8, q + 0x10, q + 0x18, t[0], t[1], t[2], t[3], w->f238);
                continue;
            }
            addPrim(w->ot + (z >> 2), p);
        } else {
            addPrim(w->ot + z, p);
        }
    }
}

/* Projects up to 64 entries of D_800B8494 (0x60 bytes each, bit 0x100 of the
   first word marks one in use) relative to the camera: entries within range
   get their point and its offset transformed by the GTE, and the packet at
   entry offset 0x40 + D_800B7E14 * 16 receives the two screen positions and
   is linked into the ordering table at the nearer depth. No value is
   returned. */
int func_80022C7C(Scratch3F24 *w)
{
    int i;
    int *r;
    u32 *p;
    int dx, dy, dz;
    int z;
    int cx; /* FAKE(pad): unused local; purpose unknown */

    ((short *)w)[2] = 0;
    ((short *)w)[1] = 0;
    ((short *)w)[0] = 0;
    ((short *)w)[10] = 0;
    ((short *)w)[9] = 0;
    ((short *)w)[8] = 0;
    for (i = 0; i < 64; i++) {
        int *c;
        if (!(*(int *)(D_800B8494 + i * 0x60) & 0x100))
            continue;
        r = (int *)(D_800B8494 + i * 0x60);
        c = w->cam;
        dx = (r[1] - c[0]) >> 12;
        dy = (r[2] - c[1]) >> 12;
        dz = (r[3] - c[2]) >> 12;
        if (abs(dx) + abs(dy) + abs(dz) > 0xAFFF)
            continue;
        w->dist = dx * dx + dy * dy + dz * dz;
        if (w->dist > 0x120F7800)
            continue;
        if (w->dist < 1000000) {
            w->sv[0] = dx << 2;
            w->sv[1] = dy << 2;
            w->sv[2] = dz << 2;
            ((short *)w)[4] = r[9] << 2;
            ((short *)w)[5] = r[10] << 2;
            ((short *)w)[6] = r[11] << 2;
        } else {
            w->sv[0] = dx;
            w->sv[1] = dy;
            w->sv[2] = dz;
            ((short *)w)[4] = r[9];
            ((short *)w)[5] = r[10];
            ((short *)w)[6] = r[11];
        }
        SetRotMatrix(w->m3E0);
        gte_ldv0(w->sv);
        gte_rtv0();
        gte_stlvnl(&w->m3E0[5]);
        gte_SetTransMatrix(w->m3E0);
        gte_ldv3c(w);
        gte_rtpt();
        gte_stsxy3c(w->sxy);
        gte_stsz3c(w->sz);
        if (w->sz[0] < w->sz[1])
            z = w->sz[0];
        else
            z = w->sz[1];
        if (w->dist < 1000000)
            z >>= 6;
        else
            z >>= 4;
        if (z == 0)
            continue;
        if (z >= 0x880)
            continue;
        p = (u32 *)((char *)r + (D_800B7E14 * 16 + 0x40));
        p[2] = w->sxy[0];
        p[3] = w->sxy[1];
        addPrim(w->ot + z, p);
    }
}

/* Draws the D_800B8470 objects of D_800B7DF4 (0x48-byte records) whose
   flags have 0x500 set and whose cell (words 6, 7) lies in the grid window
   w[0x308..0x314]: places each relative to pos, skips far ones, optionally
   applies the record's rotation (flag 0x10000000), then transforms,
   clip-tests and draws model D_800B828C[word 5] like func_80023584.
   Declared int with no return value. */
/* PROTO: declared int although it returns no value */
int func_80022F9C(int *pos, unsigned char *w)
{
    int i;
    int n, s;
    int dx, x, y, z;
    int *r;
    unsigned char *m;
    unsigned char *v;
    unsigned char *a;

    for (i = 0; i < D_800B8470; i++) {
        r = (int *)(D_800B7DF4 + i * 0x48);
        if ((r[0] & 0x500) != 0x500)
            continue;
        if ((u32)r[6] < (u32)*(int *)(w + 0x308))
            continue;
        if ((u32)*(int *)(w + 0x310) < (u32)r[6])
            continue;
        if ((u32)r[7] < (u32)*(int *)(w + 0x30C))
            continue;
        if ((u32)*(int *)(w + 0x314) < (u32)r[7])
            continue;
        dx = r[1] - pos[0];
        x = dx >> 13;
        y = (r[2] - pos[1]) >> 13;
        z = (r[3] - pos[2]) >> 13;
        if (abs(x) + abs(y) + abs(z) > 0xAFFF)
            continue;
        *(int *)(w + 0x3BC) = x * x + y * y + z * z;
        if (*(int *)(w + 0x3BC) > 0x120F7800)
            continue;
        *(int *)(w + 0x3BC) = SquareRoot0(*(int *)(w + 0x3BC));
        *(short *)(w + 0x3D8) = x - (dx >> 20);
        if (r[0] & 0x1000000)
            *(short *)(w + 0x3DA) = y + (*(int *)(w + 0x3BC) >> 7);
        else
            *(short *)(w + 0x3DA) = y;
        *(short *)(w + 0x3DC) = z - (z >> 7);
        if (*(int *)(w + 0x3BC) < 0x1001) {
            *(short *)(w + 0x3D8) = *(u16 *)(w + 0x3D8) << 2;
            *(short *)(w + 0x3DA) = *(u16 *)(w + 0x3DA) << 2;
            *(short *)(w + 0x3DC) = *(u16 *)(w + 0x3DC) << 2;
        }
        gte_SetRotMatrix(w + 0x374);
        gte_ldv0(w + 0x3D8);
        gte_rtv0();
        gte_stlvnl(w + 0x3E0);
        *(int *)(w + 0x388) = *(int *)(w + 0x3E0) << 1;
        *(int *)(w + 0x38C) = *(int *)(w + 0x3E4) << 1;
        *(int *)(w + 0x390) = *(int *)(w + 0x3E8) << 1;
        gte_SetTransMatrix(w + 0x374);
        if (r[0] & 0x10000000) {
            *(short *)(w + 0x3D8) = *(short *)((char *)r + 0x30);
            *(short *)(w + 0x3DA) = *(short *)((char *)r + 0x32);
            *(short *)(w + 0x3DC) = *(short *)((char *)r + 0x34);
            RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x394));
            MulMatrix0(w + 0x374, w + 0x394, w + 0x100);
            SetRotMatrix(w + 0x100);
        }
        m = (unsigned char *)D_800B828C[r[5]];
        if (*(u16 *)(m + 6) != 0x5907) {
            D_800B81C0++;
            continue;
        }
        if (m[8] >= 0x20) {
            D_800B81C0 |= 1;
            continue;
        }
        *(int *)(w + 0x3D4) = 0;
        *(int *)(w + 0x3D0) = 0;
        *(int *)(w + 0x3CC) = 0;
        *(int *)(w + 0x3C8) = 0;
        if (*(int *)(w + 0x3BC) > 0x1000)
            v = m + 0x10;
        else
            v = m + (m[8] * 8 + 0x10);
        n = m[8];
        for (s = 0; s < n;) {
            gte_ldv3c(v + s * 8);
            gte_rtpt();
            s += 3;
            gte_stsxy3c(w + (s * 4 - 12));
            gte_stsz3c(w + (s * 4 + 0x118));
        }
        for (s = 0; s < n; s++) {
            int x = *(short *)(w + s * 4);
            int z;
            if (x < 0)
                *(int *)(w + 0x3CC) |= 1 << s;
            else if (x >= 0x140)
                *(int *)(w + 0x3C8) |= 1 << s;
            z = *(int *)(w + s * 4) & 0xFFFF0000;
            if (z < 0)
                *(int *)(w + 0x3D4) |= 1 << s;
            else if (z > 0xEFFFFF)
                *(int *)(w + 0x3D0) |= 1 << s;
        }
        s = (1 << n) - 1;
        *(int *)(w + 0x3B4) = s;
        if (*(int *)(w + 0x3CC) == s)
            continue;
        if (*(int *)(w + 0x3C8) == s)
            continue;
        if (*(int *)(w + 0x3D4) == s)
            continue;
        if (*(int *)(w + 0x3D0) == s)
            continue;
        a = m + *(u16 *)(m + 0xA);
        if (*(int *)(w + 0x3BC) > 0x1000) {
            if (m[4])
                func_8001BFE8(a, m[4], w);
            if (m[5])
                func_8001C8D0(a + m[4] * 0x24, m[5], w);
        } else {
            if (m[4])
                func_8001DEAC(a, v, m[4], w);
            if (m[5])
                func_8001D210(a + m[4] * 0x24, v, m[5], w);
        }
    }
}

/* Draws grid rows y..w[0x314] whose occupancy mask (w + 0x318 + idx * 4)
   has a bit set: for each column w[0x308]..w[0x310] it sets the
   translation from the cell position and height h, skips cells past
   distance 0x120F7800 (squared), picks the cell's model through
   D_800ACF08 and D_800B873C, transforms and clip-tests its vertices, and
   draws its faces with the near (distance <= 0x1000) or far routines.
   Models without the 0x5907 tag or with 32 or more vertices bump the error
   flags in D_800B81C0. */
void func_80023584(unsigned char *w, int y, int idx, int h)
{
    int i, j, k, b;
    int n;
    int x, s;
    unsigned char *m;
    unsigned char *v;
    unsigned char *a;

    for (; y <= *(int *)(w + 0x314); y++, idx++) {
        i = *(int *)(w + 0x308);
        j = 0;
        for (; i <= *(int *)(w + 0x310); i++, j++) {
            int b = 1 << j;
            if (*(int *)(w + idx * 4 + 0x318) & b)
                goto found; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
        {
            int b = 1 << j;
            if (!(*(int *)(w + idx * 4 + 0x318) & b))
                continue;
        }
    found:
        k = 0x16;
        x = *(int *)(w + idx * 4 + 0x318);
    again:
        if (!(x & (b = 1 << k))) {
            k--;
            if (k >= 0)
                goto again;
        }
        if (k < 0)
            return;
        j = 0;
        i = *(int *)(w + 0x308);
        k = *(int *)(w + 0x310) - i;
        {
            int t = *(int *)(w + 0x3C4) - ((y - 0x81) << 12) - 0x800;
            ((int *)w)[0x3F4 / 4] = (t >> 2) - (t >> 8);
        }
        *(int *)(w + 0x3FC) = (y + D_800B8120 / 4096) & 7;
        for (; j <= k; j++, i++) {
            {
                int x = (*(int *)(w + 0x3C0) - ((0x80 - i) << 12) + 0x800) >> 2;
                *(int *)(w + 0x3F0) = x;
                *(int *)(w + 0x3BC) = x * x + h * h + *(int *)(w + 0x3F4) * *(int *)(w + 0x3F4);
            }
            if (*(int *)(w + 0x3BC) > 0x120F7800)
                continue;
            *(int *)(w + 0x3BC) = SquareRoot0(*(int *)(w + 0x3BC));
            {
                int x = *(int *)(w + 0x3F0);
                x -= x >> 7;
                *(int *)(w + 0x3F0) = x;
                *(short *)(w + 0x3D8) = x;
            }
            *(short *)(w + 0x3DC) = *(int *)(w + 0x3F4);
            *(short *)(w + 0x3DA) = h + (*(int *)(w + 0x3BC) >> 7);
            if (*(int *)(w + 0x3BC) < 0x1001) {
                *(short *)(w + 0x3D8) = *(u16 *)(w + 0x3D8) << 2;
                *(short *)(w + 0x3DA) = *(u16 *)(w + 0x3DA) << 2;
                *(short *)(w + 0x3DC) = *(u16 *)(w + 0x3DC) << 2;
            }
            gte_ldv0(w + 0x3D8);
            gte_rtv0();
            gte_stlvnl(w + 0x3E0);
            *(int *)(w + 0x388) = *(int *)(w + 0x3E0) << 1;
            *(int *)(w + 0x38C) = *(int *)(w + 0x3E4) << 1;
            *(int *)(w + 0x390) = *(int *)(w + 0x3E8) << 1;
            gte_SetTransMatrix(w + 0x374);
            {
                int t = (i - D_800B8114 / 4096) & 7;
                *(int *)(w + 0x3F8) = t;
                m = D_800B873C[D_800ACF08[(*(int *)(w + 0x3FC) << 3) | t]];
            }
            if (*(u16 *)(m + 6) != 0x5907) {
                D_800B81C0++;
                continue;
            }
            if (m[8] >= 0x20) {
                D_800B81C0 |= 0x10;
                continue;
            }
            *(int *)(w + 0x3D4) = 0;
            *(int *)(w + 0x3D0) = 0;
            *(int *)(w + 0x3CC) = 0;
            *(int *)(w + 0x3C8) = 0;
            if (*(int *)(w + 0x3BC) > 0x1000)
                v = m + 0x10;
            else
                v = m + (m[8] * 8 + 0x10);
            n = m[8];
            for (s = 0; s < n;) {
                gte_ldv3c(v + s * 8);
                gte_rtpt();
                s += 3;
                gte_stsxy3c(w + (s * 4 - 12));
                gte_stsz3c(w + (s * 4 + 0x118));
            }
            for (s = 0; s < n; s++) {
                int x = *(short *)(w + s * 4);
                int z;
                if (x < 0)
                    *(int *)(w + 0x3CC) |= 1 << s;
                else if (x >= 0x140)
                    *(int *)(w + 0x3C8) |= 1 << s;
                z = *(int *)(w + s * 4) & 0xFFFF0000;
                if (z < 0)
                    *(int *)(w + 0x3D4) |= 1 << s;
                else if (z > 0xEFFFFF)
                    *(int *)(w + 0x3D0) |= 1 << s;
            }
            s = (1 << n) - 1;
            *(int *)(w + 0x3B4) = s;
            if (*(int *)(w + 0x3CC) == s)
                continue;
            if (*(int *)(w + 0x3C8) == s)
                continue;
            if (*(int *)(w + 0x3D4) == s)
                continue;
            if (*(int *)(w + 0x3D0) == s)
                continue;
            a = m + *(u16 *)(m + 0xA);
            if (*(int *)(w + 0x3BC) > 0x1000) {
                if (m[4])
                    func_8001BFE8(a, m[4], w);
                if (m[5])
                    func_8001C8D0(a + m[4] * 0x24, m[5], w);
            } else {
                if (m[4])
                    func_8001DEAC(a, v, m[4], w);
                if (m[5])
                    func_8001D210(a + m[4] * 0x24, v, m[5], w);
            }
        }
    }
}

#define W(o) (*(int *)(w + (o)))
#define H(o) (*(short *)(w + (o)))

#define QUAD(k, hi, lo) \
    gte_ldv0(w + 0x3D8); \
    gte_rtv0tr(); \
    gte_stlvnl(w + 0x3E0); \
    if (D_800B7C98) { \
        int z = W(0x3E4); \
        int t = g[1] >> 13; \
        if (z + t >= -0x1D4C) { \
            W((k) * 4) = W(0x3E0) * (-0x1D4C - t) / z >> 11; \
            f |= hi; \
            W((k) * 4 + 0x20) = -(W(0x3E8) * (-0x1D4C - (g[1] >> 13)) / W(0x3E4) >> 11); \
        } \
    } else { \
        int z = W(0x3E4); \
        int t = g[1] >> 12; \
        if (z + t < -0x3A98) { \
            W((k) * 4) = W(0x3E0) * (-0x3A98 - t) / z >> 12; \
            f |= lo; \
            W((k) * 4 + 0x20) = -(W(0x3E8) * (-0x3A98 - (g[1] >> 12)) / W(0x3E4) >> 12); \
        } \
    }

#define DXY(a0, b0, a1, b1) \
    dx = W(a0) - W(a1); \
    dy = W(b0) - W(b1);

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

#define NEG(o) { int t = H(o); H(o) = -t; }

/* Clears the row masks at w + 0x318, then rotates four corner directions
   by the matrix at D_800BC130 + 0xAC and projects each onto the plane at
   height -0x1D4C (D_800B7C98 set) or -0x3A98, setting a bit in a mask for
   each that reaches it. If any does, builds five outline points at w + 0x40
   (x) and w + 0x60 (z), passes the outline's edges to func_8001F9DC and
   stores their bounding box, offset by the camera position, at w + 0x308 to
   w + 0x314; otherwise that box is cleared. */
void func_80023B3C(unsigned char *w)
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
        if (W(dy * 4 + 0x318))
            W(dy * 4 + 0x318) = 0;
    }
    W(0x3B0) = 0;
    W(0x3AC) = 0;
    W(0x3A8) = 0;
    SetTransMatrix(w + 0x394);
    g = D_800BC130;
    SetRotMatrix(g + 0x2B);
    for (i = 0; i < 4; i++) {
        W(i * 4 + 0x20) = 0x200;
        W(i * 4) = 0x200;
    }
    H(0x3D8) = -0x311F;
    H(0x3DA) = -0x24D7;
    H(0x3DC) = 0x75E5;
    QUAD(0, 0x2000000, 0x4000000)
    NEG(0x3D8)
    QUAD(1, 0x20000, 0x40000)
    NEG(0x3D8)
    NEG(0x3DA)
    QUAD(2, 0x200, 0x400)
    NEG(0x3D8)
    QUAD(3, 2, 4)
    W(0x30C) = 0xFF;
    W(0x308) = 0xFF;
    W(0x314) = -0xFF;
    W(0x310) = -0xFF;
    if (f != 0) {
        H(0x3D8) = 0;
        H(0x3DA) = D_800BC144[0];
        H(0x3DC) = 0;
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x394));
        SetRotMatrix(w + 0x394);
        H(0x3DA) = 0;
        s = (g[1] + 0x3A98000) >> 13;
        {
            short r = SquareRoot0(0x13240000 - s * s);
            H(0x3DC) = r;
            s = r;
        }
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = 0x180;
        H(0x3DC) = 0;
        W(0x40) = W(0x3E0) >> 10;
        W(0x60) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = -0x180;
        H(0x3DC) = 0;
        W(0x44) = W(0x3E0) >> 10;
        W(0x64) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = 0x600;
        H(0x3DC) = 0;
        W(0x48) = W(0x3E0) >> 10;
        W(0x68) = -(W(0x3E8) >> 10);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        s = abs(g[1] + 0x3A98000);
        if (s < 0x800000)
            s = 0xB54;
        else if (s > 0x2800000)
            s = 0x21FC;
        else
            s = ((((s >> 23) - 1) >> 1) + 1) * 0x21FC + 0x21FC >> 2;
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        H(0x3DA) = -0x600;
        H(0x3DC) = 0;
        W(0x4C) = W(0x3E0) >> 11;
        W(0x6C) = -(W(0x3E8) >> 11);
        RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
        SetMulMatrix(w + 0x374, w + 0x394);
        H(0x3DA) = 0;
        H(0x3DC) = s;
        gte_ldv0(w + 0x3D8);
        gte_rtv0tr();
        gte_stlvnl(w + 0x3E0);
        i = 0;
        if (f & 0xFF000000)
            i++;
        W(0x50) = W(0x3E0) >> 11;
        W(0x70) = -(W(0x3E8) >> 11);
        if (f & 0xFF0000)
            i++;
        if (f & 0xFF00)
            i++;
        if (f & 0xFF)
            i++;
        if (i != 4) {
            for (i = 0; i < 4; i++) {
                if (W(i * 4) != 0x200) {
                    dx = abs(W(i * 4));
                    dy = abs(W(i * 4 + 0x20));
                    i++;
                    m = dx * dx + dy * dy;
                    break;
                }
            }
            for (; i < 4; i++) {
                if (W(i * 4) != 0x200) {
                    s = W(i * 4) * W(i * 4) + W(i * 4 + 0x20) * W(i * 4 + 0x20);
                    if (s < m)
                        m = s;
                }
            }
            m = SquareRoot0(m);
            DXY(0x44, 0x64, 0x4C, 0x6C)
            ANG()
            H(0x3DA) = a;
            H(0x3DC) = 0;
            RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
            SetRotMatrix(w + 0x374);
            H(0x3DA) = 0;
            H(0x3DC) = m << 10;
            gte_ldv0(w + 0x3D8);
            gte_rtv0tr();
            gte_stlvnl(w + 0x3E0);
            DXY(0x48, 0x68, 0x50, 0x70)
            W(0x4C) += W(0x3E0) >> 11;
            W(0x6C) -= W(0x3E8) >> 11;
            ANG()
            H(0x3DA) = a;
            H(0x3DC) = 0;
            RotMatrixYXZ((short *)(w + 0x3D8), (int *)(w + 0x374));
            SetRotMatrix(w + 0x374);
            H(0x3DA) = 0;
            H(0x3DC) = m << 10;
            gte_ldv0(w + 0x3D8);
            gte_rtv0tr();
            gte_stlvnl(w + 0x3E0);
            W(0x50) += W(0x3E0) >> 11;
            W(0x70) -= W(0x3E8) >> 11;
        }
        for (i = 0; i < 5; i++) {
            if (W(0x308) > W(i * 4 + 0x40))
                W(0x308) = W(i * 4 + 0x40);
            if (W(0x310) < W(i * 4 + 0x40))
                W(0x310) = W(i * 4 + 0x40);
            if (W(0x30C) > W(i * 4 + 0x60))
                W(0x30C) = W(i * 4 + 0x60);
            if (W(0x314) < W(i * 4 + 0x60))
                W(0x314) = W(i * 4 + 0x60);
        }
        func_8001F9DC(W(0x40), W(0x60), W(0x44), W(0x64));
        func_8001F9DC(W(0x40), W(0x60), W(0x48), W(0x68));
        func_8001F9DC(W(0x44), W(0x64), W(0x4C), W(0x6C));
        func_8001F9DC(W(0x4C), W(0x6C), W(0x50), W(0x70));
        func_8001F9DC(W(0x50), W(0x70), W(0x48), W(0x68));
        s = ((g[0] >> 11) + 0x80800) >> 12;
        W(0x308) += s;
        W(0x310) += s;
        s = (0x80800 - (g[2] >> 11)) >> 12;
        W(0x30C) += s;
        W(0x314) += s;
    } else {
        W(0x314) = 0;
        W(0x310) = 0;
        W(0x30C) = 0;
        W(0x308) = 0;
    }
}

#undef W
#undef H
#undef QUAD
#undef DXY
#undef ANG
#undef NEG

/* Sets the clear colour (from the D_800AA874 entry D_800B83B4 & 7 selects, or
   the colour at D_800B848C, D_800B8450, D_800B8440 for entry 0), allocates the
   screen primitives with func_8006452C and fills in both buffers' copies: a
   full-screen POLY_F4, three texture-page changes, flat and Gouraud quads in
   the three colour triples at D_800B8524, D_800B83DC and D_800B848C, and the
   textured quads of D_800B7C78, D_800B7D28 and D_800B8630. */
void func_80024880(void)
{
    int i, j;
    POLY_F4 *f;
    POLY_G4 *g;
    POLY_FT4 *t;

    i = D_800B83B4 & 7;
    if (i != 0) {
        u32 c = D_800AA874[i][2];
        func_80064010(0, 0x1EE, 0x10, c & 0xFF, (c >> 8) & 0xFF, (D_800AA874[i][2] >> 16) & 0xFF, 0);
    } else {
        func_80064010(0, 0x1EE, 0x10, D_800B848C, D_800B8450, D_800B8440, 0);
    }
    D_800B8454 = (POLY_F4 *)func_8006452C(0x30);
    D_800B845C = (POLY_G4 *)func_8006452C(0x48);
    D_800B85B4 = (POLY_G4 *)func_8006452C(0x48);
    D_800B84B0 = (POLY_F4 *)func_8006452C(0x30);
    D_800B84B8 = (POLY_G4 *)func_8006452C(0x48);
    D_800B8614 = (POLY_G4 *)func_8006452C(0x48);
    D_800B7D58 = (POLY_F4 *)func_8006452C(0x30);
    D_800B7D5C = (POLY_G4 *)func_8006452C(0x48);
    D_800B7EC4 = (POLY_G4 *)func_8006452C(0x48);
    D_800B7F44 = (POLY_F4 *)func_8006452C(0x30);
    D_800B7C74 = func_8006452C(0x10);
    D_800B7F10 = func_8006452C(0x10);
    D_800B7F14 = func_8006452C(0x10);
    D_800B7C78 = (POLY_FT4 *)func_8006452C(0x50);
    for (j = 0; j < 2; j++)
        D_800B7D28[j] = (POLY_FT4 *)func_8006452C(0xF0);
    for (j = 0; j < 2; j++)
        D_800B8630[j] = (POLY_FT4 *)func_8006452C(0x140);

    for (i = 0; i < 2; i++) {
        f = &D_800B7F44[i];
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
        SetDrawTPage((DR_MODE *)(D_800B7C74 + i * 8), 0, 1, 0x20);
        SetDrawTPage((DR_MODE *)(D_800B7F10 + i * 8), 0, 1, 0x20);
        SetDrawTPage((DR_MODE *)(D_800B7F14 + i * 8), 0, 1, 0x20);

        f = &D_800B8454[i];
        PRIM_W(f, 4) = 0x28000000;
        f->tag.r0 = D_800B8524;
        f->tag.g0 = D_800B84EC;
        f->tag.b0 = D_800B84D0;
        PRIM_W(f, 0) = 0x05000000;

        f = &D_800B84B0[i];
        PRIM_W(f, 0) = 0x05000000;
        PRIM_U(f, 4) = D_800AA874[D_800B83B4 & 7][0] | 0x28000000;

        g = &D_800B845C[i];
        PRIM_W(g, 0) = 0x08000000;
        PRIM_W(g, 4) = 0x38000000;
        g->tag.r0 = D_800B8524;
        g->tag.g0 = D_800B84EC;
        g->tag.b0 = D_800B84D0;
        g->r1 = D_800B8524;
        g->g1 = D_800B84EC;
        g->b1 = D_800B84D0;
        g->r2 = D_800B83DC;
        g->g2 = D_800B83A4;
        g->b2 = D_800B8378;
        g->r3 = D_800B83DC;
        g->g3 = D_800B83A4;
        g->b3 = D_800B8378;

        g = &D_800B84B8[i];
        j = D_800B83B4 & 7;
        PRIM_W(g, 0) = 0x08000000;
        PRIM_U(g, 4) = D_800AA874[j][0] | 0x38000000;
        PRIM_U(g, 0xC) = D_800AA874[j][0];
        PRIM_U(g, 0x14) = D_800AA874[j][1];
        PRIM_U(g, 0x1C) = D_800AA874[j][1];

        g = &D_800B85B4[i];
        PRIM_W(g, 4) = 0x38000000;
        g->tag.r0 = D_800B83DC;
        g->tag.g0 = D_800B83A4;
        g->tag.b0 = D_800B8378;
        g->r1 = D_800B83DC;
        g->g1 = D_800B83A4;
        g->b1 = D_800B8378;
        PRIM_W(g, 0) = 0x08000000;
        g->r2 = D_800B848C;
        g->g2 = D_800B8450;
        g->b2 = D_800B8440;
        g->r3 = D_800B848C;
        g->g3 = D_800B8450;
        g->b3 = D_800B8440;

        g = &D_800B8614[i];
        j = D_800B83B4 & 7;
        PRIM_W(g, 0) = 0x08000000;
        PRIM_U(g, 4) = D_800AA874[j][1] | 0x38000000;
        PRIM_U(g, 0xC) = D_800AA874[j][1];
        PRIM_U(g, 0x14) = D_800AA874[j][2];
        PRIM_U(g, 0x1C) = D_800AA874[j][2];

        f = &D_800B7D58[i];
        PRIM_U(f, 4) = 0x28888888;
        PRIM_W(f, 0) = 0x05000000;

        g = &D_800B7D5C[i];
        PRIM_U(g, 4) = 0x38888888;
        PRIM_U(g, 0x1C) = 0x888888;
        PRIM_U(g, 0x14) = 0x888888;
        PRIM_U(g, 0xC) = 0x888888;
        PRIM_W(g, 0) = 0x08000000;

        g = &D_800B7EC4[i];
        PRIM_W(g, 0) = 0x08000000;
        PRIM_U(g, 4) = 0x38888888;
        PRIM_U(g, 0x1C) = 0x888888;
        PRIM_U(g, 0x14) = 0x888888;
        PRIM_U(g, 0xC) = 0x888888;

        t = &D_800B7C78[i];
        PRIM_U(t, 0xC) = 0x7A000000;
        PRIM_U(t, 0x1C) = 0x3F00;
        PRIM_W(t, 0) = 0x09000000;
        PRIM_U(t, 4) = 0x2E808080;
        PRIM_U(t, 0x14) = 0x38003F;
        PRIM_U(t, 0x24) = 0x3F3F;

        for (j = 0; j < 6; j++) {
            t = &D_800B7D28[i][j];
            PRIM_W(t, 0) = 0x09000000;
            PRIM_U(t, 4) = D_800AA8F4[j] | 0x2E000000;
            PRIM_U(t, 0xC) = D_800AA90C[j];
            PRIM_U(t, 0x14) = 0x38403F;
            PRIM_U(t, 0x1C) = 0x7F00;
            PRIM_U(t, 0x24) = 0x7F3F;
        }

        for (j = 0; j < 8; j++) {
            t = &D_800B8630[i][j];
            PRIM_U(t, 4) = 0x2E808080;
            PRIM_W(t, 0) = 0x09000000;
            switch (j & 3) {
            case 0:
                PRIM_U(t, 0xC) = 0x79C00000;
                PRIM_U(t, 0x1C) = 0x3F00;
                PRIM_U(t, 0x14) = 0x3A009B;
                PRIM_U(t, 0x24) = 0x3F9B;
                break;
            case 1:
                PRIM_U(t, 0xC) = 0x79C04000;
                PRIM_U(t, 0x14) = 0x3A409B;
                PRIM_U(t, 0x1C) = 0x7F00;
                PRIM_U(t, 0x24) = 0x7F9B;
                break;
            case 2:
                PRIM_U(t, 0xC) = 0x79C08000;
                PRIM_U(t, 0x14) = 0x3A809B;
                PRIM_U(t, 0x1C) = 0xBF00;
                PRIM_U(t, 0x24) = 0xBF9B;
                break;
            default:
                PRIM_U(t, 0xC) = 0x79C0C000;
                PRIM_U(t, 0x14) = 0x3AC09B;
                PRIM_U(t, 0x1C) = 0xFF00;
                PRIM_U(t, 0x24) = 0xFF9B;
                break;
            }
        }
    }
}

#define OT (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178))

/* Unless D_800BC134 is -0x3A98000 or D_800BC140 is between -0x4BF and
   -0x341: rotates screen offsets by the angle -D_800BC148 and fills the
   primitives for this frame
   (a POLY_F4 and two POLY_G4 from one of three table sets, picked by
   D_800B7C98, D_800B83B4 and the D_800B8748 timer, which also starts the
   func_80062984 effects), plus the six POLY_FT4 of D_800B7D28 and the
   POLY_FT4 of D_800B7C78 in one mode or the four POLY_FT4 of D_800B8630,
   placed by D_800BC144, in the other; links them into the ordering
   table. */
void func_80024F64(void)
{
    int x[4];
    int y[4];
    Vec3S v;
    int o[3];
    int h, b, c;
    int lim;
    int i, j, k, n, u;
    POLY_F4 *p3;
    POLY_G4 *p4;
    POLY_G4 *pf;
    POLY_FT4 *q;
    int *m;
    int *r; /* FAKE(pad): unused local; purpose unknown */

    {
        int v = D_800BC134[0];
        if (v == -0x3A98000)
            return;
        if (D_800B7C98)
            h = v + 0x3A98000;
        else
            h = v;
    }
    lim = 0x148 - abs((h >> 11) / 160);
    if ((unsigned int)(D_800BC140[0] + 0x4BF) < 0x17F)
        return;
    m = (int *)0x1F800098;
    c = -(h >> 19);
    b = D_800BC140[0] * 0x9B9 >> 12;
    if (abs(c) > 200) {
        if (c >= 0)
            c = 200;
        else
            c = -200;
        lim = 10;
    }
    v.y = 0;
    v.x = 0;
    v.z = -D_800BC148[0];
    RotMatrixYXZ((short *)&v, m);
    SetRotMatrix(m);
    m[7] = 0;
    m[6] = 0;
    m[5] = 0;
    SetTransMatrix(m);
    if (abs(D_800BC140[0]) < 0x400)
        v.y = -0x78;
    else
        v.y = 0x78;
    v.x = -0xCD;
    v.z = 0;
    v.y += b + c;
    ApplyRotMatrix(&v, o);
    v.x = 0xCD;
    x[0] = o[0] + 0xA0;
    y[0] = o[1] + 0x78;
    ApplyRotMatrix(&v, o);
    x[1] = o[0] + 0xA0;
    y[1] = o[1] + 0x78;
    if (D_800B7C98 && (D_800B83B4 & 7)) {
        p3 = &D_800B84B0[D_800B7E14];
        p4 = &D_800B84B8[D_800B7E14];
        pf = &D_800B8614[D_800B7E14];
    } else {
        p3 = &D_800B8454[D_800B7E14];
        p4 = &D_800B845C[D_800B7E14];
        pf = &D_800B85B4[D_800B7E14];
    }
    if ((D_800B83B4 & 0x10000) && D_800B820C != 0x40) {
        if (D_800B7C98) {
            D_800B8748++;
            D_800B86F4++;
        } else {
            if (D_800B84E0 > D_800B8748) {
                p3 = &D_800B7D58[D_800B7E14];
                p4 = &D_800B7D5C[D_800B7E14];
                pf = &D_800B7EC4[D_800B7E14];
                D_800B8748 = D_800B84E0 + rand() / 72 % 450 + 0x96;
            }
            if (D_800B84E0 > D_800B86F4) {
                func_80062984(0x82, 100, 100);
                func_80062984((D_800B84E0 & 1) ? 0x83 : 0x84, 100, 100);
                D_800B86F4 = D_800B8748 + 0x1E;
            }
        }
    }
    if (lim < D_800BC140[0] && D_800BC140[0] < 0x800 - lim) {
        p3->x0 = 0;
        p3->y0 = 0;
        p3->x1 = 0x140;
        p3->y1 = 0;
        p3->x2 = 0;
        p3->y2 = 0xF0;
        p3->x3 = 0x140;
        p3->y3 = 0xF0;
        if (D_800B7C98) {
            v.z = 0;
            v.x = 0;
            if (abs(D_800BC130[4]) <= 0x400)
                v.y = -0x26E;
            else
                v.y = 0x26E;
            v.y += b;
            ApplyRotMatrix(&v, o);
            q = &D_800B7C78[D_800B7E14];
            q->x0 = o[0] + 0x80;
            q->y0 = o[1] + 0x58;
            q->x1 = o[0] + 0xBF;
            q->y1 = o[1] + 0x58;
            q->x2 = o[0] + 0x80;
            q->y2 = o[1] + 0x97;
            q->x3 = o[0] + 0xBF;
            q->y3 = o[1] + 0x97;
            addPrim(OT, q);
            ((Vec3S *)0x1F800090)->z = 0;
            ((Vec3S *)0x1F800090)->x = 0;
            if (!(D_800B83B4 & 0x800)) {
                for (i = 0; i < 6; i++) {
                    int s = D_800AA93C[i];
                    int d = (D_800BC140[0] << 8) / (0x40000 / s);
                    s -= d;
                    if (abs(D_800BC140[0]) <= 0x400)
                        ((Vec3S *)0x1F800090)->y = s - 0x26E;
                    else
                        ((Vec3S *)0x1F800090)->y = 0x26E - s;
                    ((Vec3S *)0x1F800090)->y += b;
                    ApplyRotMatrix((Vec3S *)0x1F800090, (int *)0x1F800080);
                    q = D_800B7D28[D_800B7E14] + i;
                    {
                        int d = (D_800AA924[i] >> 1) - 0xA0;
                        q->x0 = ((VecI *)0x1F800080)->vx - d;
                    }
                    {
                        int d = (D_800AA924[i] >> 1) - 0x78;
                        q->y0 = ((VecI *)0x1F800080)->vy - d;
                    }
                    {
                        int t = D_800AA924[i];
                        int d = (t >> 1) - 0xA0;
                        int e;
                        e = ((VecI *)0x1F800080)->vx - d - 1;
                        q->x1 = e + t;
                    }
                    {
                        int d = (D_800AA924[i] >> 1) - 0x78;
                        q->y1 = ((VecI *)0x1F800080)->vy - d;
                    }
                    {
                        int d = (D_800AA924[i] >> 1) - 0xA0;
                        q->x2 = ((VecI *)0x1F800080)->vx - d;
                    }
                    {
                        int t = D_800AA924[i];
                        int d = (t >> 1) - 0x78;
                        int e;
                        e = ((VecI *)0x1F800080)->vy - d - 1;
                        q->y2 = e + t;
                    }
                    {
                        int t = D_800AA924[i];
                        int d = (t >> 1) - 0xA0;
                        int e;
                        e = ((VecI *)0x1F800080)->vx - d - 1;
                        q->x3 = e + t;
                    }
                    {
                        int t = D_800AA924[i];
                        int d = (t >> 1) - 0x78;
                        int e;
                        e = ((VecI *)0x1F800080)->vy - d - 1;
                        q->y3 = e + t;
                    }
                    addPrim(OT, q);
                }
            }
        }
    } else {
        if (abs(D_800BC140[0]) < 0x400)
            v.y = -0x190;
        else
            v.y = 0x190;
        v.x = -0xCD;
        v.z = 0;
        v.y += b + c;
        ApplyRotMatrix(&v, o);
        p3->x0 = o[0] + 0xA0;
        p3->y0 = o[1] + 0x78;
        v.x = 0xCD;
        ApplyRotMatrix(&v, o);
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
    v.y = b + c;
    v.x = -0xCD;
    v.z = 0;
    ApplyRotMatrix(&v, o);
    p4->x2 = o[0] + 0xA0;
    p4->y2 = o[1] + 0x78;
    v.x = 0xCD;
    ApplyRotMatrix(&v, o);
    p4->x3 = o[0] + 0xA0;
    p4->y3 = o[1] + 0x78;
    pf->x0 = p4->x2;
    pf->y0 = p4->y2;
    pf->x1 = p4->x3;
    pf->y1 = p4->y3;
    v.y = h / 0xB8000 - 4;
    if (abs(D_800BC130[4]) < 0x400)
        v.y = -v.y;
    v.x = -0xCD;
    v.z = 0;
    v.y += b + c;
    ApplyRotMatrix(&v, o);
    pf->x2 = o[0] + 0xA0;
    pf->y2 = o[1] + 0x78;
    v.x = 0xCD;
    ApplyRotMatrix(&v, o);
    pf->x3 = o[0] + 0xA0;
    pf->y3 = o[1] + 0x78;
    {
        u32 *ot = OT;
        addPrim(ot + 2, p4);
        addPrim(ot + 2, pf);
        addPrim(ot + 2, p3);
    }
    if (D_800B83B4 & 0x8000)
        return;
    if (D_800B7C98)
        return;
    j = D_800BC144[0] % 0x1000 - 0x80;
    if (j < 0)
        j = D_800BC144[0] % 0x1000 + 0xF80;
    if (j >= 0x1000)
        j -= 0x1000;
    j >>= 8;
    if (abs(D_800BC140[0]) >= 0x400)
        j = (j + 8) & 0xF;
    k = ((D_800BC144[0] + 0x800) * 0x9C >> 8) % 0x9C;
    if (k >= 0x4E)
        k -= 0x9C;
    k = -0x138 - k;
    for (n = 0, u = 0; n < 4; u += 0x9C, n++) {
        q = D_800B8630[D_800B7E14] + (j & 3);
        if (abs(D_800BC140[0]) < 0x400) {
            v.x = k + u;
            v.y = -0x40;
        } else {
            v.x = -u - k;
            v.y = 0x40;
        }
        v.z = 0;
        v.y += b + c;
        ApplyRotMatrix(&v, o);
        x[0] = o[0] + 0xA0;
        y[0] = o[1] + 0x78;
        if (abs(D_800BC140[0]) < 0x400)
            v.x = k + u + 0x9C;
        else
            v.x = -u - k - 0x9C;
        ApplyRotMatrix(&v, o);
        x[1] = o[0] + 0xA0;
        y[1] = o[1] + 0x78;
        if (abs(D_800BC140[0]) < 0x400)
            v.x = k + u;
        else
            v.x = -u - k;
        v.y = b + c;
        v.z = 0;
        ApplyRotMatrix(&v, o);
        x[2] = o[0] + 0xA0;
        y[2] = o[1] + 0x78;
        if (abs(D_800BC140[0]) < 0x400)
            v.x = k + u + 0x9C;
        else
            v.x = -u - k - 0x9C;
        ApplyRotMatrix(&v, o);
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

int func_80025D78(int a0) {
    int a2;
    int a1;
    int state;
    int v;
    int c;

    a2 = 0x14A;

    a1 = 4;
    if (D_800B820C == a1) {
        a1 = 1;
    } else if (D_800B820C == 0x40) {
        if (D_800B7EA0 == a1)
            a1 = 1;
        else
            a1 = 0;
    } else {
        a1 = 0;
    }

    if (D_800B8690 == 0x1F && D_800B820C == 4
        && !(*(int *)(D_800B71A8 + 0x58) & 1)) {
        a2 = 0x41A;
        if (D_800B8278 == 0x802F) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
    }

    if (a0 == 0)
        a2 = 0xFFFF;

    if ((D_800B7D78 & 0x02000000) && D_800B8174 == 0) {
        if (a1 == 0) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
        if (D_800B7E18 & 0x01000000) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
        if (!(D_800B83B4 & 0x100)) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
        if (D_800B820C == 0x40)
            func_800352D0();
        D_800B820C = 0x100;
        D_800B7DE4 = 0;
        D_800B7DB0 = 0;
        D_800B8230 = 0;
        D_800B7C94[0] = 0;
        return;
    }

    state = D_800B820C;
    c = 0x40;
    if (state == c)
        return;

    v = D_800B8230;
    if (a2 < v) {
        if (D_800B83B4 & 0x800000) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
        if (D_800B839C) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
        if (D_800B7E18 & 0x01000000) {
            D_800B84BC = 1;
            D_800B7F8C = 3;
            return;
        }
    } else {
        if (!(D_800B8278 & 0x20))
            return;
        if (v < 0x1F)
            return;
        if (D_800B839C)
            return;
        if (D_800B83B4 & 0x800000)
            return;
        if (D_800B7E18 & 0x01000000)
            return;
    }

    D_800B7EA0 = state;
    D_800B820C = c;
    D_800B7DE4 = 0;
    D_800B7DB0 = 0;
    D_800B8230 = 0;
    func_800352D0();
}

#define SPW(o) (*(int *)(0x1F800000 + (o)))

/* Prints the on/off word for flag bit a of D_800B8698 at (SPW(0), y)
   (D_800B7088 when set, D_800B708C when clear). When a is the selected item
   1 << v the line is highlighted (colour 2, then 7) and, while a key of
   0xA060 is pressed in D_800B8078, the bit is toggled. Declared int with no
   return value: the exit delay slot stays empty. */
/* PROTO: declared int although it returns no value; the exit delay slot stays empty */
int func_80025F98(int a, int y, int v)
{
    v = 1 << v;

    if (a == v) {
        if (D_800B8078 & 0xA060)
            D_800B8698 ^= a;
        SPW(0x10) = 2;
    }
    if (D_800B8698 & a)
        func_800622D0(D_800B7088, SPW(0), y);
    else
        func_800622D0(D_800B708C, SPW(0), y);
    if (a == v)
        SPW(0x10) = 7;
}

#undef SPW

/* Fills the first twelve words of the record out from ctrl (with bit 0x100
   set) and the ten arguments, several of them shifted left by 11; words 0x28
   and 0x2C are derived from word 8. */
void func_8002604C(char *out0, int ctrl, int a2, int a3,
                   int p4, int p5, int p6, int p7,
                   int p8, int p9, int p10)
{
    A_2604C *out = (A_2604C *)out0;

    out->f18 = a2;
    out->f0 = ctrl | 0x100;
    out->f1C = a3;
    {
        int a = (out->f18 - 0x80) * 4096;
        int b = p4 + 0x800;
        out->f4 = (a + b) << 11;
    }
    out->f8 = -p6 << 11;
    {
        int a = (0x80 - a3) * 4096;
        int b = p5 - 0x800;
        out->fC = (a - b) << 11;
    }
    out->f14 = p7;
    out->f20 = (p8 >> 1) + 0x14;
    out->f24 = (p9 >> 1) + 0x14;
    {
        int t = out->f8;
        out->f28 = t;
        out->f2C = t - ((p10 + 0x14) << 11);
    }
}

/* Returns the first of the 64 entries of D_800BC790 in use (flags 0x100
   set, 0x100000 clear) of another group (bits 0xF0000) than a[18] whose
   position b[9..11] lies within a size-dependent distance of a[0..2] on each
   axis, or -1. */
int func_800260F4(int *a)
{
    int i;
    int thr;
    int *p = a;

    for (i = 0; i < 64; i++) {
        int *b;
        int w = D_800BC790[i][0];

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
        b = D_800BC790[i];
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

/* Searches the 64 entries of D_800BC790 for one in use (flags 0x100 set,
   0x100000 clear) of another group than a whose position lies within a
   size-dependent distance of a's position a[1..3], also trying that position
   moved by +-(a[9..11] << 11) and by -a[5..7]. Writes the difference from
   the entry (first test) or the moved position (the others) to out[0..2] and
   returns the entry index, or -1. */
int func_80026214(int *a, int *out)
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
        int *b = D_800BC790[i];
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
int func_800265A4(int *a, int *b)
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

/* Tests the position pos against the world: the boxes of the D_800B7DF4
   records on its map tile (3), two mission-specific volumes (0), the tile's
   0x5907 record and height grid (1, 2 or 3 by the tile number against
   D_800B81E8 and D_800B821C) and, when D_800B820C bit 0 is set, the 64
   D_800BC790 objects other than self's group (3). Returns 0 when clear.
   mode 0 adds a 0x20000 margin to the heights. */
int func_800266B4(int self, int *pos, int mode) {
    int gx, gz;
    int i;
    u32 *o;
    u32 f;
    int dx, dz;
    int hit;
    int c;
    short *t;
    int lim, y;
    int ax, az, bx, bz, ix, iz, cz;
    int r;
    int *q;
    int g;
    int c4, base, v, cb;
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

    if (D_800B8470 != 0) {
        for (i = 0; i < D_800B8470; i++) {
            o = (u32 *)(i * 0x48 + (int)D_800B7DF4);
            f = o[0];
            if ((f & 0x100100) != 0x100)
                continue;
            if (gx != o[6])
                continue;
            if (gz != o[7])
                continue;
            if (!((u32)pos[1] > o[11]))
                continue;
            if (!((u32)pos[1] < o[10]))
                continue;
            /* FAKE(block): the wrapper weights these references; without it pos and i
               take each other's registers */
            do {
            dx = (int)(o[1] - pos[0]) >> 11;
            dz = (int)(o[3] - pos[2]) >> 11;
            } while (0);
            if (f & 0x40000000) {
                RotMatrixYXZ((short *)(o + 12), (int *)0x1F800098);
                TransposeMatrix((int *)0x1F800098, (int *)0x1F8000B8);
                SetRotMatrix((void *)0x1F8000B8);
                *(int *)0x1F8000D4 = 0;
                *(int *)0x1F8000D0 = 0;
                *(int *)0x1F8000CC = 0;
                SetTransMatrix((void *)0x1F8000B8);
                *(short *)0x1F800090 = dx;
                *(short *)0x1F800092 = 0;
                *(short *)0x1F800094 = dz;
                RotTrans((short *)0x1F800090, (int *)0x1F800080, (int *)0x1F8000D8);
                dx = *(int *)0x1F800080;
                dz = *(int *)0x1F800088;
            }
            if ((u32)(dx < 0 ? -dx : dx) < o[8] && (u32)(dz < 0 ? -dz : dz) < o[9])
                return 3;
        }
    }

    if (D_800B8690 == 0x19 && gx == 0x8E && (u32)(gz - 0x8B) < 7) {
        if ((u32)(pos[1] + 0x225FFF) <= 0x16FFFE && (u32)(pos[0] + 0xF8CC3FFF) <= 0x18FFFE &&
            (u32)(pos[2] + 0x81C7FFF) <= 0x2BA5FFE)
            return 0;
    }
    if (D_800B8690 == 0x21 && (D_800BC798[0][0] & 0x100) && gx == 0x74 && (u32)(gz - 0x71) < 8 &&
        (u32)(pos[1] + 0x117FFF) <= 0x117FFE && (u32)(pos[0] + 0x5CBBFFF) <= 0x1827FE &&
        (u32)(pos[2] + 0xFBD637FF) <= 0x39377FE) {
        int *a = (int *)D_800B7DF4;
        if (!(a[0x48 / 4] & 0x400)) {
            a[0x48 / 4] |= 0x400;
            a[0x90 / 4] |= 0x400;
        }
        return 0;
    }

    c = D_800B84D8[(gz << 8) + gx];
    c4 = c * 4;
    t = *(short **)(c4 + (int)D_800B828C);
    if (c == 0 || t[3] != 0x5907) {
        if (D_800B83B4 & 0x400)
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
                base = D_800BC104[0];
                v = base + c4;
                v = *(int *)(v + 4);
                sp = (short *)(v + base + (iz * 8 + ix) * 2);
                cz = *sp;
                cb = D_800BC108[0];
                lim = -(*(unsigned char *)((cz << 4) + cb + bz + bx) << 16);
                if (mode == 0)
                    lim -= 0x20000;
                if (lim < y)
                    hit = c;
            }
        }
    }

    if (hit != 0) {
        if (hit < D_800B81E8) {
            lim = t[0] << 12;
            if (lim > 0)
                lim = 0;
            lim -= 0x20000;
            if (lim < pos[1]) return 1;
        }
        if (hit < D_800B821C)
            return 2;
        return 3;
    }

    if (D_800B820C & 1) {
        for (i = 0; i < 64; i++) {
            g = D_800BC790[i][0];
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
                q = D_800BC790[i];
                if (abs(pos[0] - q[9]) <= r && abs(pos[1] - q[10]) <= r && abs(pos[2] - q[11]) <= r)
                    return 3;
            }
        }
    }
    return 0;
}

/* Height of the map tile under position p: the tile's height field when it carries the 0x5907 tag, else a default. */
int func_80026DDC(int *p) {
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
    t = D_800B84D8[(y << 8) + x];
    if (t == 0) goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    q = D_800B828C[t];
    if (q[3] == 0x5907) goto ok;
fail:
    return -0x20000;
ok:
    return (q[1] << 12) - 0x20000;
}

/* Lookup at the position p: the map tile under it, its 0x5907 record from
   D_800B828C, then a cell of the tile's 8x8 grid in D_800BC104 and a byte of
   that cell's 16 in D_800BC108. Returns the lower of the record's level and
   the negated byte minus 0x20000, or
   -0x20000 without a record. The scratch variable v holds the record
   address first and the result later. */
int func_80026EA8(int *p)
{
    int x, z, t0;
    unsigned char tile;
    short *q;
    short *sp;
    int A, C, t1;
    int row, col, hi, lo;
    int base, off, gridval;
    int colorbase, v;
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

    tile = D_800B84D8[(z << 8) + x];
    t0 = tile * 4;
    q = *(short **)(t0 + (int)D_800B828C);

    if ((colorbase = tile) == 0)
        goto fail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    if (q[3] == 0x5907)
        goto ok;
fail:
    return -0x20000;
ok:

    A = (p[0] >> 11) + 0x180000;
    t1 = ((int)q[0]) << 12;
    col = (A / 512) & 7;
    C = 0x181000 - (p[2] >> 11);

    row = (C / 512) & 7;
    lo = (A / 128) & 3;
    hi = ((C / 128) << 2) & 0xC;

    base = D_800BC104[0];
    v = base + t0;
    off = *(int *)(v + 4);
    sp = (short *)(off + base + (row * 8 + col) * 2);
    gridval = *sp;

    colorbase = D_800BC108[0];
    color = *(unsigned char *)((gridval << 4) + colorbase + hi + lo);

    v = -((int)color << 16);
    if (v < t1)
        return v - 0x20000;
    return t1 - 0x20000;
}

int func_80027040(int *p0, int *p1, int *p2, short *p3)
{
    int m[4];
    short v[3];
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
    RotMatrixYXZ(v, k1);
    TransposeMatrix(k1, k2);
    SetRotMatrix(k2);
    k1[5] = k1[6] = k1[7] = 0;
    SetTransMatrix(k1);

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

    RotTrans(v, m, tmp);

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
 * from func_80027040, split by the returned angle; silent beyond range. */
int func_80027280(int id, int vol, void *pos)
{
    short ang[4];
    int r, h, h0, l, a, b;

    r = func_80027040(D_800BC140, D_800BC140 - 4, pos, ang);
    if (r > 0x8000)
        return;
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
        func_80062984(id, a, b);
}


/* Plays sound 0x1C with a pair of 0..0x7F levels: vol less the distance term
 * from func_80027040, split by the returned angle. */
int func_800273A0(int vol, void *pos)
{
    short ang[4];
    int r, h, h0, l, a, b;

    r = func_80027040(D_800BC140, D_800BC140 - 4, pos, ang);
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
        func_80062C84(0x1C, a, b);
}

/* Runs a sequence of setup steps, sets D_800B8690 and D_800B83B4 from byte
   3 of the record at D_800BC110, uploads an eight-entry table (3, with 0x880 at index 3)
   through func_80065034, sizes the buffer at D_800B8540 from the memory left
   below 0x138800 (at most 210 units of 0x480 bytes), clears the counters and
   installs func_800644A4 as the vertical-blank callback before showing the
   display. */
void func_800274A4(void)
{
    int arr[8];
    int i;
    int fill;
    int idx;
    int val;
    int n;
    int result;
    char *p;

    func_800276C4();
    func_8006C8C8();

    idx = *((u8 *)D_800BC110[0] + 3);
    val = D_800AA9B4[idx];
    D_800B8690 = idx;
    D_800B83B4 = val;

    func_80027700();
    func_800637BC();
    func_80027AFC();
    func_80027B30();

    fill = 3;
    for (i = 7; i >= 0; i--)
        arr[i] = fill;

    i = 0x880;
    arr[3] = i;

    func_80065034(D_800B80D4, D_800B8058, 8, (int)arr);

    func_80027BC4();
    func_80065834();
    func_80027C68();
    func_800288BC();
    func_800289A0();
    func_80024880();
    func_80028824();
    func_80028BB4();

    n = D_800B803C[2];
    func_80035428(*(int *)(n * 0x34 + D_800B7E68 + 0x30));

    func_8005C1E4();

    fill = 0x30;
    result = (u32)(0x138800 - D_800B7F28) / 24 / fill;

    D_800B7DE4 = 0;
    D_800B7DB0 = 0;
    D_800B8230 = 0;
    D_800B80F4 = fill;
    D_800B820C = 2;
    D_800B7E6C = result;
    if (result >= 0xD3)
        D_800B7E6C = 0xD2;

    {
        int m = 0x480;
        p = func_8006452C(D_800B7E6C * m);
    }
    D_800B8540 = p;
    D_800B7F60 = (Rec24 *)p;

    D_800B7FC4 = 0;
    D_800B7F70 = 0;
    D_800B839C = 0;
    D_800B7C64 = 0;
    D_800B85AC = 0;
    D_800B7EA0 = 0;
    D_800B7E58 = 0;
    D_800B835C = 0;
    D_800B82A8 = 0;
    D_800B8174 = 0;

    VSyncCallback((int)func_800644A4);

    PutDrawEnv((int)((char *)D_800B8008 + (D_800B7E14 * 0x5C + 0x40)));
    PutDispEnv((DISPENV *)D_800B7FF8);
    SetDispMask(1);
}

void func_800276C4(void) { D_800B80D4 = 0x140; D_800B82F4 = 0; D_800B82F0 = 0; D_800B82E4 = 0; D_800B82DC = 0; D_800B82D0 = 0; D_800B82C4 = 0; D_800B7E60 = 0; D_800B8058 = 0xF0; D_800B7F28 = D_800B8188; }

void func_80027700(void)
{
    char *env;
    char *p;
    int i;
    int j;
    int k;
    char *a, *b, *c, *d, *e, *f;
    int idx;

    env = D_800BC268;
    SetDefDispEnv((DISPENV *)env, 0, 0, D_800B80D4, D_800B8058);
    if (D_800B7E60 == 0) {
        SetDefDispEnv((DISPENV *)(env - 0x18), 0, D_800B8058, D_800B80D4, D_800B8058);
    } else {
        SetDefDispEnv((DISPENV *)(env - 0x18), 0, 0, D_800B80D4, D_800B8058);
        D_800BC278[0] = 1;
        D_800BC260[0] = 1;
    }
    func_8007A2DC();
    i = 0;
    p = D_800BC250;
    SetGeomOffset(D_800B80D4 / 2, D_800B8058 / 2);
    func_800A3DD4(0x180);
    D_800B85A8 = 0;
    do {
        *(char **)(p + 0x14) = func_8006452C(0x2000);
        i++;
        p += 0x18;
    } while (i < 2);

    for (j = 0; j < 2; j++) {
        if (D_800B83B4 & 0x1000) {
            D_800B7ED4 = -0x7D0;
        } else {
            D_800B7ED4 = 0xFFFF2928;
        }
        if (D_800B83B4 & 0x400) {
            if (D_800B8690 == 6) {
                D_800B7ED4 = -0x1194;
            } else {
                D_800B7ED4 = -0xDAC;
            }
        }
        D_800B8578[j] = func_8006452C(0xA00);
        D_800B8588[j] = func_8006452C(0xC00);
        D_800B7CB0[j] = func_8006452C(0xC000);
        D_800B7CC0[j] = func_8006452C(0xF000);
        D_800B7CB8[j] = func_8006452C(0x7800);
        D_800B7CD0[j] = func_8006452C(0x6800);
        for (k = 0; k < 0x80; k++) {
            D_800B8578[j][k * 0x14 + 3] = 4;
            D_800B8578[j][k * 0x14 + 7] = 0x20;
        }
        for (k = 0; k < 0x80; k++) {
            D_800B8588[j][k * 0x18 + 3] = 5;
            D_800B8588[j][k * 0x18 + 7] = 0x28;
        }
        for (k = 0; k < 0x600; k++) {
            D_800B7CB0[j][k * 0x20 + 3] = 7;
            D_800B7CB0[j][k * 0x20 + 7] = 0x24;
        }
        for (k = 0; k < 0x600; k++) {
            D_800B7CC0[j][k * 0x28 + 3] = 9;
            D_800B7CC0[j][k * 0x28 + 7] = 0x2C;
        }
        for (k = 0; k < 0x300; k++) {
            D_800B7CB8[j][k * 0x28 + 3] = 9;
            D_800B7CB8[j][k * 0x28 + 7] = 0x34;
        }
        for (k = 0; k < 0x200; k++) {
            D_800B7CD0[j][k * 0x34 + 3] = 0xC;
            D_800B7CD0[j][k * 0x34 + 7] = 0x3C;
        }
    }

    idx = D_800B7E14;
    a = D_800B8578[idx];
    b = D_800B8588[idx];
    c = D_800B7CB0[idx];
    d = D_800B7CC0[idx];
    e = D_800B7CB8[idx];
    f = D_800B7CD0[idx];
    D_800B843C = a;
    D_800B8444 = b;
    D_800B869C[0] = (POLY_FT3 *)c;
    D_800B86B0 = d;
    D_800B86AC = e;
    D_800B86B8 = f;
}

void func_80027AFC(void) {
    int v;

    D_800B7D38 = 2;
    v = D_800B83D8;
    D_800B84E0 = 0;
    D_800B8698 = *(int *)(D_800B71A8 + 0x4C);
    D_800B8484 = 1;
    D_800B81EC = v;
}

/* Clears the six counters and builds two 24-byte quad templates in a fresh buffer. */
void func_80027B30(void) {
    Quad24 *q;
    int i;
    D_800B8258 = 0; D_800B7DD0 = 0; D_800B7D8C = 0; D_800B82E8 = 0; D_800B8688 = 0; D_800B7E18 = 0;
    q = (Quad24 *)func_8006452C(0x30);
    D_800B8500 = q;
    for (i = 0; i < 2; i++) {
        q[i].w0 = 0x05000000; q[i].w1 = 0x2A000000;
        q[i].v[0] = 0x10; q[i].v[1] = 0x14; q[i].v[2] = 0xA8; q[i].v[3] = 0x14;
        q[i].v[4] = 0x10; q[i].v[5] = 0x48; q[i].v[6] = 0xA8; q[i].v[7] = 0x48;
    }
}

/* Resets display slots 1, 3 and 2 of the D_800B7EC0 block to a 320x240 area at
   the origin, selecting each in turn (D_800B8008 and its record in D_800B8228);
   slot 1 also gets a black colour and flags 0x483. */
int func_80027BC4(void)
{
    Slot6A8 *s = (Slot6A8 *)D_800B7EC0;
    Slot6A8 *p;

    p = &s[1];
    D_800B8008 = (int)p;
    p->flags = 3;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    p->b = 0;
    p->g = 0;
    p->r = 0;
    D_800B8228 = (int)p->rec;
    p->flags |= 0x480;
    p = &s[3];
    D_800B8008 = (int)p;
    p->flags = 7;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    D_800B8228 = (int)p->rec;
    p = &s[2];
    D_800B8008 = (int)p;
    p->flags = 7;
    p->y = 0;
    p->x = 0;
    p->w = 0x140;
    p->h = 0xF0;
    D_800B8228 = (int)p->rec;
}

/* Scratchpad words and the save record D_800B8228 points to; SAVE copies the
   scratchpad state into the record and LOAD copies a record back. */
#define SPW(o) (*(int *)(0x1F800000 + (o)))
#define DW(o) (((PrimWords *)D_800B8228)->w[(o) / 4])

#define SAVE() \
    DW(0x00) = SPW(0x00); DW(0x04) = SPW(0x04); DW(0x08) = SPW(0x08); \
    DW(0x0C) = SPW(0x0C); DW(0x10) = SPW(0x10); DW(0x14) = SPW(0x14); \
    DW(0x18) = SPW(0x18); DW(0x20) = SPW(0x20); DW(0x24) = SPW(0x24); \
    DW(0x28) = SPW(0x28); DW(0x2C) = SPW(0x2C); DW(0x30) = SPW(0x30); \
    DW(0x34) = SPW(0x34); DW(0x38) = SPW(0x38); DW(0x3C) = SPW(0x3C); \
    DW(0x40) = SPW(0x40); DW(0x44) = SPW(0x44); DW(0x48) = SPW(0x48)

#define LOAD(p) \
    SPW(0x00) = ((PrimWords *)(p))->w[0]; SPW(0x04) = ((PrimWords *)(p))->w[1]; SPW(0x08) = ((PrimWords *)(p))->w[2]; \
    SPW(0x0C) = ((PrimWords *)(p))->w[3]; SPW(0x10) = ((PrimWords *)(p))->w[4]; SPW(0x14) = ((PrimWords *)(p))->w[5]; \
    SPW(0x18) = ((PrimWords *)(p))->w[6]; SPW(0x1C) = ((PrimWords *)(p))->w[7]; SPW(0x20) = ((PrimWords *)(p))->w[8]; \
    SPW(0x24) = ((PrimWords *)(p))->w[9]; SPW(0x28) = ((PrimWords *)(p))->w[10]; SPW(0x2C) = ((PrimWords *)(p))->w[11]; \
    SPW(0x30) = ((PrimWords *)(p))->w[12]; SPW(0x34) = ((PrimWords *)(p))->w[13]; SPW(0x38) = ((PrimWords *)(p))->w[14]; \
    SPW(0x3C) = ((PrimWords *)(p))->w[15]; SPW(0x40) = ((PrimWords *)(p))->w[16]; SPW(0x44) = ((PrimWords *)(p))->w[17]; \
    SPW(0x48) = ((PrimWords *)(p))->w[18]

/* Word i of the current scratchpad save record, and the table its word 5
   points to. */
#define R(i) (((int *)D_800B8228)[i])
#define T(k) ((int *)((int *)R(5))[k])

/* Fills words 5 to 18 of the save record from the table at D_800B8110 + 0x30. */
#define INIT() \
    R(5) = (int)D_800B8110 + 0x30; R(6) = 2; \
    R(7) = T(3)[6]; R(8) = ((int *)R(5))[2]; \
    R(9) = T(3)[5]; R(14) = T(4)[5]; \
    R(10) = T(3)[2]; R(15) = T(4)[2]; \
    R(11) = T(3)[3]; R(12) = T(3)[4]; \
    R(13) = ((int *)R(5))[0]; R(16) = T(4)[3]; \
    R(17) = T(4)[4]; R(18) = ((int *)R(5))[1]

/* Copies words 5 to 18 of the save record to the scratchpad and sets word 4
   to n. */
#define PART(n) \
    SPW(0x14) = R(5); SPW(0x18) = R(6); SPW(0x1C) = R(7); SPW(0x24) = R(9); \
    SPW(0x28) = R(10); SPW(0x20) = R(8); SPW(0x2C) = R(11); SPW(0x30) = R(12); \
    SPW(0x34) = R(13); SPW(0x38) = R(14); SPW(0x3C) = R(15); SPW(0x40) = R(16); \
    SPW(0x44) = R(17); SPW(0x48) = R(18); SPW(0x10) = (n)

/* Copies the bytes of the first D_800BC110 block into globals (three of them
   capped at 0xFF), then swaps the scratchpad state with the record of
   D_800B7EC0 + 0x6A8 to run func_80065CFC on it, and twice with the record of
   D_800B7EC0 + 0x1AA0 to fill words 5 to 18 of its scratchpad state. */
void func_80027C68(void)
{
    unsigned char *p;

    D_800B8120 = 0;
    D_800B8114 = 0;
    p = (unsigned char *)D_800BC110[0];
    D_800B81E8 = p[0];
    D_800B821C = p[1];
    p += 4;
    D_800B8524 = p[0];
    D_800B84EC = p[1];
    D_800B84D0 = p[2];
    p += 4;
    D_800B83DC = p[0];
    D_800B83A4 = p[1];
    D_800B8378 = p[2];
    p += 4;
    D_800B848C = p[0];
    D_800B8450 = p[1];
    D_800B8440 = p[2];
    p += 4;
    D_800B8128 = p[0];
    D_800B80E8 = p[1];
    D_800B80BC = p[2];
    if (D_800B848C > 0xFF)
        D_800B848C = 0xFF;
    if (D_800B8450 > 0xFF)
        D_800B8450 = 0xFF;
    if (D_800B8440 > 0xFF)
        D_800B8440 = 0xFF;

    SAVE();
    {
        int *c = *(int **)(D_800B7EC0 + 0x6E4);
        D_800B8008 = (int)(D_800B7EC0 + 0x6A8);
        D_800B8228 = (int)c;
        LOAD(c);
    }
    *(int *)(D_800B7EC0 + 0x6C8) = D_800B8128;
    *(int *)(D_800B7EC0 + 0x6CC) = D_800B80E8;
    *(int *)(D_800B7EC0 + 0x6D0) = D_800B80BC - 8;
    func_80065CFC((void *)D_800B8008);
    SAVE();
    {
        int *c = *(int **)(D_800B7EC0 + 0x1ADC);
        D_800B8008 = (int)(D_800B7EC0 + 0x1AA0);
        D_800B8228 = (int)c;
        LOAD(c);
    }
    INIT();
    PART(1);
    SAVE();
    {
        int *c = *(int **)(D_800B7EC0 + 0x1ADC);
        D_800B8228 = (int)c;
        D_800B8008 = (int)(D_800B7EC0 + 0x1AA0);
        LOAD(c);
    }
    INIT();
    PART(7);
}

#undef R
#undef T
#undef INIT
#undef PART

/* Draws two 16-line strips by calling func_80064010 over a range of rows. */
void func_80028824(void) {
    int i;
    for (i = 0x1F0; i < 0x200; i++) {
        func_80064010(0, i, 0x10, D_800B848C, D_800B8450, D_800B8440, 0);
    }
    for (i = 0x1E0; i < 0x200; i++) {
        func_80064010(0x100, i, 0x10, D_800B848C, D_800B8450, D_800B8440, 0);
    }
}

void func_800288BC(void) {
    func_80060110((int *)D_800BC194, (short *)(D_800BC194 + 0x48));
    D_800B7FD0 = 1;
    D_800B868C = 1;
    D_800B8474 = 0x1770;
    D_800B80C0 = 0;
    D_800B86F0 = 0x1000;
}

/* Sets the GTE light matrix's first row (0x1000, -0x1000, 0x1000) and the
   colour matrix's first column (0xC8 while bit 0x800 of D_800B83B4 is set,
   else 0x44C), clearing its other first- and second-row entries.
   Defined without a prototype: func_80029780 passes it two pointers into the
   model header, which it does not read. */
/* PROTO: defined unprototyped on purpose; func_80029780 passes it two pointers it does not read */
void func_80028904()
{
    D_800BCE68[1] = -0x1000;
    D_800BCE68[0] = D_800BCE68[2] = 0x1000;
    SetLightMatrix(D_800BCE68);
    if (D_800B83B4 & 0x800)
        D_800BCEA8[0] = D_800BCEA8[3] = D_800BCEA8[6] = 0xC8;
    else
        D_800BCEA8[0] = D_800BCEA8[3] = D_800BCEA8[6] = 0x44C;
    D_800BCEA8[4] = D_800BCEA8[5] = D_800BCEA8[1] = D_800BCEA8[2] = 0;
    SetColorMatrix(D_800BCEA8);
}

/* Turns the offset tables of two loaded data blocks into pointers (16 and
   0x100+ entries into new buffers, then single entries into globals) and
   allocates the 24-entry table at D_800B7DF4, clearing one word of each. */
void func_800289A0(void)
{
    u32 *q;
    char *s;
    u32 **pp;
    char *v;
    u32 *t;
    u32 *r;
    u32 *w;
    int i;
    int n;

    q = (u32 *)func_8006452C(0x40);
    D_800B873C = (unsigned char **)q;
    for (i = 0, s = (char *)D_800BC10C[0] + 4, pp = D_800BC10C; i < 16; i++, s += 4)
        q[i] = *(u32 *)s + (u32)pp[0];

    D_800B86A8 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);
    s += 4;
    D_800B86B4 = (unsigned char *)(*(u32 *)s + (u32)D_800BC10C[0]);
    v = (char *)(*(u32 *)(s + 4) + (u32)D_800BC10C[0]);
    D_800B7E68 = (char *)(*(u32 *)(v + 4) + (u32)v);
    D_800B7E40 = (int *)(*(u32 *)(v + 8) + (u32)v);
    D_800B8260 = (int *)(*(u32 *)(v + 12) + (u32)v);
    D_800B85F8 = (int *)(*(u32 *)(v + 16) + (u32)v);
    D_800B7F3C = (int *)(*(u32 *)(v + 20) + (u32)v);
    D_800B8140 = (int *)(*(u32 *)(v + 24) + (u32)v);
    D_800B8034 = (int *)(*(u32 *)(v + 28) + (u32)v);
    D_800B84C4 = (int *)(*(u32 *)(v + 32) + (u32)v);
    D_800B8738 = (int *)(*(u32 *)(v + 36) + (u32)v);
    D_800B80C4 = (int *)(*(u32 *)(v + 40) + (u32)v);

    r = (u32 *)func_8006452C(0x460);
    D_800B828C = (short **)r;
    t = D_800BC0F8[0];
    s = (char *)t + 4;
    n = (int)t[0] - 1;
    for (i = 0; i < 0x100; i++, s += 4)
        r[i] = *(u32 *)s + (u32)D_800BC10C[-5];
    D_800B84D8 = (unsigned char *)(*(u32 *)s + (u32)D_800BC0F8[0]);
    s += 4;
    for (; i < n; i++, s += 4)
        ((u32 *)D_800B828C)[i] = *(u32 *)s + (u32)D_800BC0F8[0];

    D_800B7DF4 = func_8006452C(0x6C0);
    for (i = 0x17, w = (u32 *)(D_800B7DF4 + 0x678); i >= 0; i--) {
        *w = 0;
        w -= 0x12;
    }
}

/* Allocates the mission's work buffers and initialises their records. */
void func_80028BB4(void)
{
    int i, j, k;
    int t;
    char *p;
    Spk *r;
    StarLine *l;
    Tl1 *m;
    StarRec *q;
    Rec808C *r2;
    int o;
    int *w;
    int *s;
    u32 c0, c1, c2, col;
    int n;
    VecS *v;

    D_800B8270 = func_8006452C(0x40);
    D_800B803C = (int *)func_8006452C(0x3F8);
    D_800B82D8 = func_8006452C(0x5B8C);
    D_800B8564 = (u32)func_8006452C(0x2A00);
    D_800B8124 = 0x40;
    for (i = 0; i < D_800B8124; i++) {
        ((Rec8564 *)D_800B8564)[i].w[0] = 0;
        ((Rec8564 *)D_800B8564)[i].w[0x7C / 4] = 0x04000000;
        ((Rec8564 *)D_800B8564)[i].w[0x68 / 4] = 0x04000000;
        ((Rec8564 *)D_800B8564)[i].w[0x9C / 4] = 0x02000000;
        ((Rec8564 *)D_800B8564)[i].w[0x90 / 4] = 0x02000000;
    }
    if (D_800B83B4 & 0x10000) {
        D_800B8748 = 0x97;
        D_800B86F4 = 0xB5;
        D_800B804C = (u8 *)func_8006452C(0x4E00);
        D_800B86CC = 0x80;
        for (i = 0; i < D_800B86CC; i++) {
            q = &((StarRec *)D_800B804C)[i];
            for (j = 0; j < 3; j++) {
                l = &q->l[0][j];
                l->tag = 0x03000000;
                l->c = 0x42505050;
                l = &q->l[1][j];
                l->tag = 0x03000000;
                l->c = 0x42505050;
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
        D_800B86CC = 0;
    }
    if (D_800B83B4 & 0xC0000) {
        t = 0;
        if (D_800B83B4 & 0x100000)
            D_800B8730 = 0x200;
        else
            D_800B8730 = 0x80;
        D_800B80B8 = func_8006452C(D_800B8730 * 100);
        for (i = 0; i < D_800B8730; i++) {
            r = &((Spk *)D_800B80B8)[i];
            for (j = 0; j < 3; j++, t++) {
                c0 = rand() / 170 % 192;
                c1 = rand() / 170 % 192;
                c2 = rand() / 170 % 192;
                if (i < D_800B8730 >> 2) {
                    int v;
                    r->v[j].vy = 0x200 - rand() / 32 % 64 * 16;
                    if (t & 1)
                        v = 0xC00;
                    else
                        v = -0xC00;
                    if (i < D_800B8730 >> 3) {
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
                m->tag = 0x02000000;
                m->c = col;
                m = &r->t[1][j];
                m->tag = 0x02000000;
                m->c = col;
            }
            r->mask = (1 << (rand() / 8192 % 4 + 3)) - 1;
        }
    } else {
        D_800B8730 = 0;
    }

    n = *D_800BC0FC[0] / 3;
    s = D_800BC0FC[0] + 1;
    D_800B808C = func_8006452C((n + 2) * 0x1C);
    for (i = 0; i < n + 2; i++) {
        ((Rec808C *)D_800B808C)[i].w[0] = 7;
        ((Rec808C *)D_800B808C)[i].w[4] = 0x17D78400;
        ((Rec808C *)D_800B808C)[i].w[5] = 0x895440;
        ((Rec808C *)D_800B808C)[i].w[6] = 0xF4240;
    }
    for (i = 0; i < n; i++, s += 3) {
        ((Rec808C *)D_800B808C)[i].w[1] = s[0] + (int)D_800BC0FC[0];
        ((Rec808C *)D_800B808C)[i].w[2] = s[1] + (int)D_800BC0FC[0];
        ((Rec808C *)D_800B808C)[i].w[3] = s[2] + (int)D_800BC0FC[0];
    }
    D_800B86F8 = i;
    D_800B8264 = i;
    r2 = (Rec808C *)D_800B808C + D_800B86F8;
    D_800B86F8++;
    s = (int *)D_800BC0F4[0];
    r2->w[1] = (int)s + s[2];
    r2->w[2] = (int)D_800BC0F4[0] + s[3];
    r2->w[3] = (int)D_800BC0F4[0] + s[4];

    ((Rec803C *)D_800B803C)->w[0] = 0;
    for (i = 0x3E; i >= 0; i--)
        ((Rec82D8 *)D_800B82D8)[i].w[0] = 0;

    i = 0;
    for (j = 0; j < 1; j++) {
        D_800BC790[i] = (int *)&((Rec803C *)D_800B803C)[j];
        ((Rec803C *)D_800B803C)[j].w[4] = i;
        i++;
    }
    for (j = 0; j < 0x3F; j++) {
        D_800BC790[i] = (int *)&((Rec82D8 *)D_800B82D8)[j];
        ((Rec82D8 *)D_800B82D8)[j].w[4] = i;
        i++;
    }
    /* PROTO: called with an argument it does not take */
    ((void (*)(int))func_800472CC)(0);

    if (D_800B8690 == 0x19 || D_800B8690 == 0x21) {
        unsigned char *m = (unsigned char *)D_800B828C[0x100];
        int d;
        if (D_800B8690 == 0x19) {
            D_800B813C = -0x1C0;
            D_800B7D10 = -0x1C0;
            d = -0x1C0;
        } else {
            D_800B813C = -0x12A;
            D_800B7D10 = -0x12A;
            d = -0x12A;
        }
        v = (VecS *)(m + 0x10);
        v[4].vy = v[5].vy = v[6].vy = v[7].vy = d;
        v += m[8];
        /* FAKE(expr): the zero term gives d a fifth reference, which ranks it
           before m for its register; the original use is not known */
        v[4].vy = v[5].vy = v[6].vy = v[7].vy = d * 4 + ((d << 1) & 1);
        if (D_800B8690 == 0x19) {
            func_8002604C(D_800B7DF4, 0x3000400, 0x8E, 0x91, 0, -0x500, 0x100, 0x100, 0x600, 0x180, 0x380);
            func_8002604C(D_800B7DF4 + 0x48, 0x3000400, 0x8E, 0x8B, 0, 0x500, 0x100, 0x100, 0x600, 0x180, 0x380);
        } else {
            func_8002604C(D_800B7DF4, 0x3000400, 0x74, 0x78, 0, 0x20C, 1, 0x100, 0x320, 0x190, 0x254);
            func_8002604C(D_800B7DF4 + 0x48, 0x1000000, 0x74, 0x71, -0x24F, 0x400, 0xA55, 0x101, 1, 1, 1);
            func_8002604C(D_800B7DF4 + 0x90, 0x1000000, 0x74, 0x71, 0x24F, 0x400, 0xA55, 0x102, 1, 1, 1);
        }
    }


    p = D_800B7DF4;
    D_800B8470 = 0;
    for (i = 0; i < 0x18; i++) {
        if (*(int *)p & 0x100)
            D_800B8470++;
        p += 0x48;
    }
    func_80029780(D_800B803C);

    D_800B85D0 = func_8006452C(0x1980);
    for (i = 0; i < 32; i++) {
        *(int *)(D_800B85D0 + i * 0xCC) = 0;
        for (k = 0; k < 2; k++) {
            o = k * 40 + 0x38;
            w = (int *)(D_800B85D0 + i * 0xCC + o);
            w[0] = 0x09000000;
            w[1] = 0x2C808080;
        }
    }
    D_800B8758 = (int *)func_80032608(D_800B803C + 9, 0x32, 0x80);

    D_800B8494 = func_8006452C(0x1800);
    for (i = 0; i < 64; i++) {
        *(int *)(D_800B8494 + i * 0x60) = 0;
        for (k = 0; k < 2; k++) {
            o = k * 16 + 0x40;
            w = (int *)(D_800B8494 + i * 0x60 + o);
            w[0] = 0x03000000;
            w[1] = 0x4060F0FF;
        }
    }

    D_800B8760 = func_8006452C(0x600);
    for (i = 0xF; i >= 0; i--)
        ((Rec8760 *)D_800B8760)[i].w[0x48 / 4] = 0;
}

/* Sets up the player object: position and matrices, the aircraft's
   parameters from the D_800B7E68 table, the model header at D_800BC0F0[0]
   (extents, 16 flat triangles, part pointers and offsets), one D_800B808C
   record, and the buffer at D_800B7C94. */
void func_80029780(int *pp)
{
    char *p = (char *)pp;
    int i;
    int f14;
    int f18;
    unsigned int flags;
    int j, k;
    char *h;
    int t, n;
    int hh;
    int w;
    int c;
    int y;
    unsigned short *q;
    char *e;
    int *buf;
    int o;

    func_80060080((int *)(p + 0x34), (int *)(p + 0x88), (short *)(p + 0xD0));
    {
        int m = D_800B8690;
        I(0x54) = 0x18000;
        if (m == 0x10) {
            I(0x54) = 0x30000;
        }
    }
    func_8006022C((int)(p + 0xD0), (int *)(p + 0x58), I(0x54));
    *(u32 *)(p + 8) = *(u32 *)(D_800B71A8 + 0x34);
    if (*(u32 *)(p + 8) >= 0x18) {
        *(u32 *)(p + 8) = 1;
    }
    I(0x4C) = 0;
    I(0x48) = 0;
    I(0x44) = 0;
    I(0x80) = 0;
    I(0x7C) = 0;
    I(0x78) = 0;
    *(V16 *)(p + 0x68) = *(V16 *)(p + 0x34);
    *(S36 *)(p + 0xAC) = *(S36 *)(p + 0x88);
    *(Blk32 *)(p + 0xF0) = *(Blk32 *)(p + 0xD0);
    I(0x110) = 8;
    I(0x114) = D_800AA954[I(8)];
    if (I(0x114) & 0x2000000) {
        I(0) |= 0x10000000;
    }
    I(0x12C) = 0x1869F00;
    I(0x11C) = 0;
    I(0x120) = 0;
    I(0x124) = 0;
    I(0x128) = 0;
    I(0x130) = 0;
    I(0x13C) = 0;
    I(0x140) = 0;
    I(0x240) = 0;
    I(0x234) = 0;
    I(0x238) = 0;
    I(0x23C) = 0;
    I(0x118) = I(0x54) << 9;
    switch (I(0x114) & 0xF000) {
    case 0x1000:
        I(0x138) = 0x48;
        break;
    case 0x2000:
        I(0x138) = 0x50;
        break;
    case 0x3000:
        I(0x138) = 0x58;
        break;
    default:
        I(0x138) = 0x40;
        break;
    }
    k = I(8);

    I(0x18) = *(int *)((char *)(k * 0x34 + (int)D_800B7E68));
    I(0x134) = 2;
    if (I(0x114) & 0x1000000) {
        I(0x134) = 4;
    }
    I(0x2A8) = I(0x2AC) = I(0x2B0) = *(int *)((char *)(k * 0x34 + (int)D_800B7E68) + 8);
    I(0x2B4) = (*(int *)((char *)(k * 0x34 + (int)D_800B7E68) + 0x2C) * 0xBE) >> 11;
    if ((u32)I(0x2B4) >= 0x100) {
        I(0x2B4) = 0x80;
    }
    e = (char *)(k * 0x34 + (int)D_800B7E68);
    switch (*(int *)(e + 4) & 0xF) {
    case 0:
        I(0x2B0) = *(int *)(e + 8) * 0xD9 / 256;
        break;
    case 1:
        I(0x2A8) = *(int *)(e + 8) * 0xCC / 256;
        I(0x2B0) = *(int *)(e + 8) * 0xE6 / 256;
        break;
    case 2:
        I(0x2A8) = *(int *)(e + 8) * 0xB3 / 256;
        break;
    }
    h = D_800BC0F0[0];
    i = 0;
    o = *(int *)(h + 4);
    I(0x29C) = o;
    I(0x2A0) = *(int *)(h + 8);
    I(0x174) = 0;
    I(0x178) = *(unsigned short *)(h + 0xC) * 2;
    I(0x17C) = *(unsigned short *)(h + 0xE) * 2;
    flags = o;
    hh = *(unsigned short *)(h + 0x10);
    y = *(unsigned short *)(h + 0x12);
    f14 = *(unsigned short *)(h + 0x14);
    w = *(unsigned short *)(h + 0x16);
    f18 = *(unsigned short *)(h + 0x18);
    c = 0xFF;
    func_80028904(h + 0x1A, h + 0x20);
    *(unsigned short *)(p + 0x2A4) = *(unsigned short *)(h + 0x26);
    *(unsigned short *)(p + 0x2A6) = *(unsigned short *)(h + 0x28);
    q = (unsigned short *)(h + 0x2A);
    for (; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                POLY_F3 *f = (POLY_F3 *)(p + 0x2B8 + i * 0xA0 + j * 0x50 + k * 0x14);
                SetPolyF3(f);
                f->tag.r0 = c;
                f->tag.g0 = c;
                f->tag.b0 = 0;
            }
        }
    }
    I(0x294) = f14;
    I(0x244) = -hh;
    I(0x24C) = hh;
    I(0x248) = y;
    I(0x250) = y;
    n = (flags & 0xF000000) >> 24;
    if (flags & 0xF000000) {
        I(0x298) = n;
        if (flags & 0x10000000) {
            I(0x254) = -hh - w;
            I(0x258) = y - f18;
            I(0x25C) = -hh + w;
            I(0x260) = y - f18;
            I(0x264) = -hh + w;
            I(0x268) = y + f18;
            I(0x26C) = -hh - w;
            I(0x270) = y + f18;
            if (n >= 2) {
                I(0x274) = hh - w;
                I(0x278) = y - f18;
                I(0x27C) = hh + w;
                I(0x280) = y - f18;
                I(0x284) = hh + w;
                I(0x288) = y + f18;
                I(0x28C) = hh - w;
                I(0x290) = y + f18;
            }
        } else {
            I(0x254) = -hh - w;
            I(0x258) = y;
            I(0x25C) = -hh;
            I(0x260) = y - f18;
            I(0x264) = -hh + w;
            I(0x268) = y;
            I(0x26C) = -hh;
            I(0x270) = y + f18;
            if (n >= 2) {
                I(0x274) = hh - w;
                I(0x278) = y;
                I(0x27C) = hh;
                I(0x280) = y - f18;
                I(0x284) = hh + w;
                I(0x288) = y;
                I(0x28C) = hh;
                I(0x290) = y + f18;
            }
        }
    } else {
        I(0x298) = 0;
    }
    for (k = 0; k < 12; k++, q++) {
        if (*q != 0) {
            *(char **)(p + 0x144 + k * 4) = D_800BC0F0[0] + *q;
        } else {
            *(char **)(p + 0x144 + k * 4) = 0;
        }
    }
    for (k = 1; k < 12; k++, q += 3) {
        I(0x174 + k * 0xC) = (short)q[0];
        I(0x178 + k * 0xC) = (short)q[1];
        I(0x17C + k * 0xC) = (short)q[2];
    }
    for (k = 0; k < 4; q += 3, k++) {
        I(0x204 + k * 0xC) = (short)q[0];
        I(0x208 + k * 0xC) = (short)q[1];
        I(0x20C + k * 0xC) = (short)q[2];
    }
    ((PS *)p)->f4 = D_800B86F8;
    {
        Rec808C *r = (Rec808C *)D_800B808C + D_800B86F8;
        r->w[1] = (int)(D_800BC0F0[0] + q[0]);
        D_800B86F8++;
        r->w[2] = (int)(D_800BC0F0[0] + q[1]);
        r->w[3] = (int)(D_800BC0F0[0] + q[2]);
    }
    buf = (int *)func_8006452C(0x198);
    D_800B7C94 = buf;
    switch (((PS *)p)->f114 & 0x30000000) {
    case 0:
        func_80032290((char *)buf, 0);
        break;
    case 0x10000000:
        func_80032290((char *)buf, 1);
        break;
    case 0x20000000:
        func_80032290((char *)buf, 0);
        func_80032290((char *)(D_800B7C94 + 0x33), 1);
        break;
    case 0x30000000:
        func_80032290((char *)buf, 2);
        break;
    }
}

int func_80029F50(void)
{
    RECT rect;
    int state;

    func_800274A4();
    func_8005F508();
    state = 1;
    VSync(0);
    func_80062984(0x18, 0x24, 0x24);
    func_80062984(0x19, 0x24, 0x24);
    func_80062984(0x1A, 0x24, 0x24);
    func_80062984(0x1C, 1, 1);

top:
    if (D_800B84BC != state) {
        func_8005F508();
        func_80062808();
        func_8002A060();
        goto top; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    }

    VSync(0);
    SetDispMask(0);

    rect.y = 0;
    rect.x = 0;
    rect.h = 0x1E0;
    rect.w = D_800B80D4;
    ClearImage(&rect, 0, 0, 0);

    DrawSync(0);
    VSync(2);

    *(int *)(D_800B71A8 + 0x4C) = D_800B8698;
    func_80062E20();
    func_80062F54();
    return D_800B7F8C;
}

/* Per-frame tail of the flight loop: unless paused (D_800B84D4), updates the
   object distances, the position history ring at D_800B8540 and the scroll
   offsets D_800B8114/D_800B8120; then waits for the frame, puts the display
   environment, and swaps and clears the ordering tables of the eight draw
   environments at D_800B7EC0. */
void func_8002A060(void)
{
    char *w;
    int i;
    int m;
    int k;
    RECT r;

    w = 0;
    func_80063CA0();
    if ((D_800B7D78 & 0x02000000)
        && ((D_800B820C & 3) || ((D_800B820C & 0x100) && (unsigned)(D_800B7DB0 - 3) < 2)))
        D_800B84D4 ^= 1;
    if (D_800B84D4 == 0) {
        if (D_800B820C == 4 && D_800B8690 == 0x21)
            func_80031078(D_800B803C);
        else {
            m = D_800B820C;
            if (m != 0x40) {
                for (i = 1; i < 0x40; i++) {
                    int *o = D_800BC790[i];

                    if (o[0] & 0x100) {
                        int d = func_800265A4(D_800B803C + 9, o + 9);

                        o[3] = d;
                        if (!(o[0] & 0x200) && d < 0x10000)
                            o[0] |= 0x200;
                    }
                }
                r.y = 0x1E7;
                r.w = 0x10;
                r.h = 1;
                r.x = (D_800B84E0 & 7) * 0x10 + 0x80;
                MoveImage(&r, 0x70, 0x1E7);
                if ((D_800B820C & 3) || ((D_800B820C & 0x1C) && D_800B8230 < 0x5A)) {
                    int k = D_800B7C64 % D_800B7E6C;

                    D_800B7EA4 = 1;
                    D_800B85AC = 1;
                    D_800B7F70 = k;
                    D_800B7F60 = (Rec24 *)(D_800B8540 + k * 0x480);
                } else
                    D_800B7EA4 = 0;
                func_8002BB48();
                if (D_800B7EA4 != 0) {
                    Rec24 *e = D_800B7F60;

                    e->w0 = D_800B803C[0];
                    e->x = D_800B803C[9];
                    e->y = D_800B803C[10];
                    e->z = D_800B803C[11];
                    e->a = D_800B803C[13];
                    e->b = D_800B803C[14];
                    e->c = D_800B803C[15];
                    if (D_800B835C >= D_800B7E6C) {
                        D_800B835C = D_800B7E6C;
                        D_800B7FC4 = D_800B7F70 + 1;
                        if (D_800B7FC4 >= D_800B7E6C)
                            D_800B7FC4 = 0;
                    } else {
                        D_800B7FC4 = 0;
                        D_800B835C++;
                    }
                    e->d = D_800B85AC & 0x3F;
                    D_800B7C64++;
                }
            } else {
                func_80025D78(0);
                if (D_800B820C == m) {
                    func_80034968();
                    func_80034EC8();
                    D_800B7F70++;
                }
            }
        }
        SetRotMatrix(D_800B803C + 0x34);
        {
            i = 0x200 - (abs(D_800BC134[0] + 0x03A98000) >> 16);
            if (i < 0x40)
                i = 0x40;
            *(short *)0x1F800092 = 0;
            *(short *)0x1F800090 = 0;
            *(short *)0x1F800094 = i * 8;
            ApplyRotMatrix((Vec3S *)0x1F800090, (int *)0x1F800080);
            D_800B8114 = (D_800B8114 - (*(int *)0x1F800080 >> 3)) % 0x8000;
            D_800B8120 = (D_800B8120 - (*(int *)0x1F800088 >> 3)) % 0x8000;
        }
        D_800B84E0++;
        D_800B8230++;
        D_800B7DE4++;
    }
    {
        int lim = 0xFC568000;

        D_800B7EE8 = D_800B7C98;
        if (D_800BC134[0] < lim)
            D_800B7C98 = 1;
        else
            D_800B7C98 = 0;
        func_8002A8B8(lim);
    }
    DrawSync(0);
    if (w)
        func_80065CFC(w);
    D_800B8770++;
    D_800B8774 = GetRCnt(0xF2000001);
    D_800B7C8C = D_800B8420;
    VSync(2);
    D_800B8420 = 0;
    ResetRCnt(0xF2000001);
    ResetGraph(1);
    PutDispEnv((DISPENV *)D_800B7FF8);
    if (D_800B7C98 != D_800B7EE8) {
        u8 *b = D_800B7EC0;
        int c;

        w = (char *)b + 0x6A8;
        if (D_800B7C98 != 0) {
            c = D_800AA880[(D_800B83B4 & 7) * 4];
            *(int *)(b + 0x75C) = c;
        } else {
            c = *(int *)(b + 0x6D4);
            *(int *)(b + 0x75C) = c;
        }
        *(int *)(b + 0x700) = c;
        SetDrawEnv(w + 0xF8, w + 0x40);
        SetDrawEnv(w + 0x138, w + 0x9C);
    }
    if (*(int *)(D_800B7EC0 + 0x6AC) & 2)
        func_800659DC(D_800B7EC0 + 0x6A8);
    if (*(int *)(D_800B7EC0 + 0x13FC) & 2)
        func_800659DC(D_800B7EC0 + 0x13F8);
    if (*(int *)(D_800B7EC0 + 0xD54) & 2)
        func_800659DC(D_800B7EC0 + 0xD50);
    for (m = D_800B852C - 1; m >= 0; m--) {
        u8 *e = (u8 *)D_800B7ECC[m];

        if (*(int *)(e + 4) & 2)
            func_800659DC(e);
    }
    {
        int n;

        D_800B7E14 ^= 1;
        n = D_800B82D4;
        D_800B82D4 = 0;
        D_800B8360 = n;
    }
    for (k = 0; k < 8; k++) {
        w = (char *)D_800B7EC0 + k * 0x6A8;

        if (*(int *)(w + 4) & 0x102) {
            ClearOTagR(*(u32 **)(w + 0x178 + D_800B7E14 * 4), *(int *)(w + 0xC));
            if (*(int *)(w + 4) & 4) {
                for (i = 0; i < 1; i++) {
                    int *rec = (int *)(i * 0x1C + *(int *)(w + 0x180 + D_800B7E14 * 4));

                    if (*rec == 1) {
                        ClearOTagR((u32 *)((char *)rec + 0x10), 2);
                        *(int *)(i * 0x1C + *(int *)(w + 0x180 + D_800B7E14 * 4)) = 0;
                    }
                }
            }
            if (*(int *)(w + 4) & 8)
                ClearOTagR((u32 *)(w + 0x568 + D_800B7E14 * 4), 1);
            {
                int *v = *(int **)(w + 0x3C);

                v[0] = v[2];
            }
            {
                int *v = *(int **)(w + 0x3C);

                v[1] = v[3];
            }
            if (*(int *)(w + 4) & 0x100)
                *(int *)(w + 4) &= ~0x100;
        }
        if (*(int *)(w + 4) & 0x200) {
            int n = D_800B852C;

            *(int *)(w + 4) = (*(int *)(w + 4) & ~0x200) | 3;
            for (; n > 0; n--) {
                int *q = (int *)D_800B7ECC[n - 1];

                D_800B7ECC[n] = (u32)q;
                q[2]++;
            }
            D_800B7ECC[0] = (u32)w;
            ((int *)D_800B7ECC[0])[2] = 0;
            D_800B852C++;
        }
    }
    D_800B85A8 = 0;
    D_800B8624 = 0;
    D_800B7FF8 = (int)(D_800BC250 + D_800B7E14 * 0x18);
    D_800B843C = D_800B8578[D_800B7E14];
    D_800B8444 = D_800B8588[D_800B7E14];
    {
        POLY_FT3 **pp = D_800B869C;

        *pp = (POLY_FT3 *)D_800B7CB0[D_800B7E14];
    }
    D_800B86B0 = D_800B7CC0[D_800B7E14];
    D_800B86AC = D_800B7CB8[D_800B7E14];
    D_800B86B8 = D_800B7CD0[D_800B7E14];
    DrawSyncCallback((int)func_800644F4);
}

#define OT (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178))

#define DRAW(c) \
    if ((c) > 0) { \
        POLY_F4 *q = &D_800B7F44[D_800B7E14]; \
        u32 *ot = OT; \
        ((int *)q)[1] = (c) | 0x2A000000; \
        addPrim(ot, q); \
        addPrim(ot, (DR_MODE *)(D_800B7C74 + D_800B7E14 * 8)); \
    }

/* Swaps the scratchpad state in and out of three buffers around
   func_80024F64 and func_80020D08, draws a fade quad, and prints the HUD
   text lines. */
void func_8002A8B8(int a)
{
    int *r;
    int s, c, n, y;

    if (D_800B868C)
        func_800332C4();
    if (D_800B868C == 0)
        r = D_800BC130;
    else
        r = D_800B803C + 9;
    if (((PrimWords *)D_800B803C)->w[0] & 0x400) {
        ((PrimWords *)D_800B8758)->w[0] |= 0x400;
        ((PrimWords *)D_800B8758)->w[1] = ((PrimWords *)D_800B803C)->w[9];
        ((PrimWords *)D_800B8758)->w[2] = ((PrimWords *)D_800B803C)->w[7] + 0x10000;
        ((PrimWords *)D_800B8758)->w[3] = ((PrimWords *)D_800B803C)->w[11];
    } else {
        ((PrimWords *)D_800B8758)->w[0] &= ~0x400;
    }
    SAVE();
    {
        int *p = *(int **)(D_800B7EC0 + 0x6E4);
        D_800B8008 = (int)(D_800B7EC0 + 0x6A8);
        D_800B8228 = (int)p;
        LOAD(p);
    }
    func_80024F64();
    SAVE();
    {
        int *p = *(int **)(D_800B7EC0 + 0x1434);
        D_800B8008 = (int)(D_800B7EC0 + 0x13F8);
        D_800B8228 = (int)p;
        LOAD(p);
    }
    SAVE();
    func_8001E954((void *)D_800BC130[1]);
    func_80020D08();
    LOAD((int *)D_800B8228);
    if (D_800B820C != 0x40)
        ((void (*)(int *, int *))func_80035574)(r, D_800B803C);
    if (D_800BC134[0] < -0x3298000) {
        if ((D_800B83B4 & 0x400800) == 0x800) {
            s = abs(D_800BC134[0] + 0x3A98000);
            s = 0xFF - (s >> 14);
            if (s > 0) {
                s = s * 0x10101;
                SetDrawTPage((DR_MODE *)(D_800B7C74 + D_800B7E14 * 8), 0, 1, 0x41);
                DRAW(s)
            }
        } else {
            s = abs(D_800BC134[0] + 0x3A98000);
            s = 0xFF - (s >> 15);
            if (!(D_800B83B4 & 0x400000) && D_800B7C98) {
                if (s < 0x25)
                    s = 0x25;
                if (D_800BC140[0] > 0x200) {
                    int d = (D_800BC140[0] >> 2) - 0xC0;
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
        int *p = *(int **)(D_800B7EC0 + 0xD8C);
        D_800B8008 = (int)(D_800B7EC0 + 0xD50);
        D_800B8228 = (int)p;
        LOAD(p);
    }
    if (D_800B84D4 == 1) {
        n = 1;
        if (D_800B84C0 & 0x1000)
            D_800B7090--;
        else if (D_800B84C0 & 0x4000)
            D_800B7090++;
        if (D_800B8698 & 0x400)
            n++;
        if (D_800B7090 < 0)
            D_800B7090 = n;
        if (n < D_800B7090)
            D_800B7090 = 0;
        SPW(0x10) = 7;
        func_800622D0(D_800B7094, 0x8C, 0x74);
        addPrim(OT + 2, &D_800B8500[D_800B7E14]);
        y = 0x18;
        switch (D_800B83D8) {
        case 1:
            func_800622D0(D_80018000, 0x14, y);
            break;
        case 2:
            func_800622D0(D_800B709C, 0x14, y);
            break;
        case 3:
            func_800622D0(D_8001800C, 0x14, y);
            break;
        case 4:
            func_800622D0(D_8001801C, 0x14, y);
            break;
        case 5:
            func_800622D0(D_80018030, 0x14, y);
            break;
        }
        if (D_800B83D8 && D_800B83D8 != D_800B81EC) {
            SPW(0x10) = 6;
            func_800622D0(D_800B70A4, SPW(0), y);
            SPW(0x10) = 7;
        }
        y += 0xC;
        func_800622D0(D_80018044, 0x2C, y);
        func_80025F98(1, y, D_800B7090);
        y += 0xC;
        func_800622D0(D_800B70A8, 0x5C, y);
        func_80025F98(2, y, D_800B7090);
        y += 0xC;
        if (D_800B8698 & 0x400) {
            func_800622D0(D_800B70B0, 0x64, y);
            func_80025F98(4, y, D_800B7090);
        }
    }
    if (D_800B868C == 3) {
        SPW(0x10) = 0xB;
        func_800622D0(D_800AAA44, 0x7C, 0xD8);
    }
    if ((D_800B820C & 0x1C) || ((D_800B820C & 0x100) && D_800B7DB0 == 7)) {
        if ((!(D_800B820C & 4) || D_800B8690 != 0x21) && D_800B8174 == 0) {
            SPW(0x10) = 7;
            func_800622D0(D_800B70B8, 0xB8, 0xCC);
            SPW(0x10) = 4;
            if ((D_800B83B4 & 0x100) && !(D_800B7E18 & 0x1000000) && !(D_800B820C & 0x18))
                func_800622D0(D_800B70C0, SPW(0), 0xCC);
            else
                func_800622D0(D_800B70C8, SPW(0), 0xCC);
            if (D_800B8230 >= 0x1F && !(D_800B83B4 & 0x800000) && D_800B839C == 0 &&
                !(D_800B7E18 & 0x1000000)) {
                SPW(0x10) = 7;
                if (D_800B83D8 == 2)
                    func_800622D0(D_800B70D0, 0xC8, 0xD4);
                else
                    func_800622D0(D_800B70D8, 0xC8, 0xD4);
                SPW(0x10) = 4;
                func_800622D0(D_800B70E0, SPW(0), 0xD4);
                SPW(0x10) = 7;
            }
        }
    } else if (D_800B820C & 0x40) {
        if (D_800B84E0 & 0xC) {
            SPW(0x10) = 0xB;
            func_800622D0(D_800AAA3C, 0xFC, 0x10);
        }
        SPW(0x10) = 7;
        func_800622D0(D_80018050, 0x9C, 0xDC);
    }
    func_80067D98();
    func_800666A4();
}

#undef SPW
#undef DW
#undef OT
#undef SAVE
#undef LOAD
#undef DRAW

