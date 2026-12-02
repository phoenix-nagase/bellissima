#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define ROW1(H) \
    if (r & (0x80 << H)) *p = k; else *p = 0; \
    if (r & (0x40 << H)) v = 1; else v = 0; \
    if (r & (0x20 << H)) v++; \
    { int t = *p; if (v) t |= 0x70; *p = t; } \
    p++; \
    { u8 *q = p++; u8 c; \
    if (r & (0x10 << H)) c = 7; else c = 0; \
    if (r & (8 << H)) *q = c | 0x70; else *q = c; } \
    if (r & (4 << H)) v = 1; else v = 0; \
    if (r & (2 << H)) v++; \
    if (v) *p = k; else *p = 0; \
    { int t = *p; if (r & (1 << H)) *p = t | 0x70; else *p = t; } \
    p++;
#define ROW2(H) \
    if (r & (0x80 << H)) v = 1; else v = 0; \
    if (r2 & (0x80 << H)) v++; \
    if (v) *p = k; else *p = 0; \
    if (r & (0x40 << H)) v = 1; else v = 0; \
    if (r & (0x20 << H)) v++; \
    if (r2 & (0x40 << H)) v++; \
    if (r2 & (0x20 << H)) v++; \
    { int t = *p; if (v) *p = t | ((v + 4) << 4); else *p = t; } \
    p++; \
    if (r & (0x10 << H)) v = 1; else v = 0; \
    if (r2 & (0x10 << H)) v++; \
    if (v) *p = k; else *p = 0; \
    if (r & (8 << H)) v = 1; else v = 0; \
    if (r2 & (8 << H)) v++; \
    { int t = *p; if (v) t |= 0x70; *p = t; } \
    p++; \
    if (r & (4 << H)) v = 1; else v = 0; \
    if (r & (2 << H)) v++; \
    if (r2 & (4 << H)) v++; \
    if (r2 & (2 << H)) v++; \
    if (v) *p = v + 4; else *p = 0; \
    if (r & (1 << H)) v = 1; else v = 0; \
    if (r2 & (1 << H)) v++; \
    { int t = *p; if (v) t |= 0x70; *p = t; } \
    p++;

/* Finds the region under the cursor and its edge or corner code (no return value). */
int func_80063CA0(void)
{
    int i;
    Unk80063CA0 *p;
    int px, py;
    int A;
    int e;
    int t;
    int u;

    for (i = 0; i < D_800B852C; i++) {
        p = (Unk80063CA0 *)D_800B7ECC[i];
        if (!(p->flags & 2))
            continue;

        px = D_800B7EF8 / 256;
        py = D_800B7F04 / 256;

        if (px < p->x)
            continue;
        if (px >= p->x + p->w + 4)
            continue;
        if (py < p->y)
            continue;
        if (py >= p->y + p->h + 0x0A)
            continue;

        D_800B8544 = p->id;
        A = 0;

        if (p->flags & 8) {
        if (px < p->x + 2)
            A = 4;
        else if (t = p->w + 2, px >= p->x + t)
            A = 2;

        if (py < p->y + 8) {
            if (py < p->y + 2) {
                A |= 1;
            } else if (!(A & 6)) {
                if (px < p->x + 8)
                    A = 0x200;
                else if (u = p->w - 4, px >= p->x + u)
                    A = 0x400;
                else
                    A = 0x100;
            }
        } else if (e = p->h + 8, py >= p->y + e) {
            A |= 8;
        }

        if (A & 1) {
            if (px < p->x + 8)
                A = 0x10;
            else if (px > p->x + p->w - 4)
                A = 0x20;
        } else {
            if (A & 8) {
                if (px < p->x + 8)
                    A = 0x40;
                else if (px > p->x + p->w - 4)
                    A = 0x80;
            }
        }

        if (A & 4) {
            if (py < p->y + 8)
                A = 0x10;
            else if (py > p->y + p->h)
                A = 0x40;
        } else {
            if (A & 2) {
                if (py < p->y + 8)
                    A = 0x20;
                else if (py > p->y + p->h)
                    A = 0x80;
            }
        }

        D_800B84DC = A;
        if (A == 0) {
            int q, r; q = px - 2;
            D_800B871C = q - p->x;
            r = py - 8;
            D_800B8724 = r - p->y;
        }
        break;
        }
        D_800B871C = px - p->x;
        D_800B8724 = py - p->y;
    }

    if (i == D_800B852C)
        D_800B8544 = -1;
}

int func_80064000(void) { return 0; }

void func_80064008(void) {
}

void func_80064010(int a, int b, int c, int d, int e, int f, int g)
{
    ClutRGB col[16];
    RECT rect;
    u16 buf[16][16];
    int i, j, t, n, idx;

    if (c < 0 && c > 16) c = 16;
    if (d < 252) d += 4;
    if (e < 252) e += 4;
    if (f < 252) f += 4;
    d >>= 3;
    e >>= 3;
    f >>= 3;
    rect.x = a;
    rect.y = b;
    rect.w = 16;
    rect.h = 1;
    StoreImage(&rect, (u32 *)buf);
    DrawSync(0);
    for (i = 0; i < 16; i++) {
        u16 x = buf[0][i];
        col[i].r = x & 0x1F;
        col[i].g = (x & 0x3E0) >> 5;
        col[i].b = (x & 0x7C00) >> 10;
        col[i].a = x & 0x8000;
    }
    n = c + g;
    for (t = (g == 0); t < n; t++) {
        idx = t - g;
        if (idx < 0) idx = 0;
        for (j = 0; j < 16; j++) {
            buf[idx][j] = 0;
            if (col[j].r || col[j].g || col[j].b || col[j].a) {
                {
                    int c0 = col[j].r;
                    int df, v;
                    if (d >= c0) {
                        df = d - c0;
                        df += df - df * t / n;
                        v = c0 + df * t / n;
                        if (v < d) buf[idx][j] |= v;
                        else buf[idx][j] |= d;
                    } else {
                        df = c0 - d;
                        df += df - df * t / n;
                        v = c0 - df * t / n;
                        if (v < d) buf[idx][j] |= d;
                        else buf[idx][j] |= v;
                    }
                }

                {
                    int c0 = col[j].g;
                    int df, v;
                    if (e >= c0) {
                        df = e - c0;
                        df += df - df * t / n;
                        v = c0 + df * t / n;
                        if (v < e) buf[idx][j] |= v << 5;
                        else buf[idx][j] |= e << 5;
                    } else {
                        df = c0 - e;
                        df += df - df * t / n;
                        v = c0 - df * t / n;
                        if (v < e) buf[idx][j] |= e << 5;
                        else buf[idx][j] |= v << 5;
                    }
                }

                {
                    int c0 = col[j].b;
                    int df, v;
                    if (f >= c0) {
                        df = f - c0;
                        df += df - df * t / n;
                        v = c0 + df * t / n;
                        if (v < f) buf[idx][j] |= v << 10;
                        else buf[idx][j] |= f << 10;
                    } else {
                        df = c0 - f;
                        df += df - df * t / n;
                        v = c0 - df * t / n;
                        if (v < f) buf[idx][j] |= f << 10;
                        else buf[idx][j] |= v << 10;
                    }
                }

                buf[idx][j] |= col[j].a;
            }
        }
    }
    rect.w = c * 16;
    LoadImage(&rect, (u32 *)buf);
    DrawSync(0);
}

void func_800644A4(void) { D_800B8420++; ResetRCnt(0xF2000001); D_800B7FA8++; D_800B82D4++; func_8006851C(); }

void func_800644F4(void) { D_800B851C = GetRCnt(0xF2000001); D_800B8598 = D_800B8420; DrawSyncCallback(0); }

char *func_8006452C(int n) {
    char *p = D_800BF6A0 + D_800B7F28;
    if (n == 0) {
        return p;
    }
    D_800B7F28 += n;
    return (unsigned)D_800B7F28 > 0x138800 ? 0 : p;
}

void func_80064570(Unk80064570 *p) {
    RECT rect;
    int i;
    int j;
    int row;
    int s3;

    s3 = (((p->field_8 + 0x15) % 16) << 6) + (p->field_C >> 2);
    rect.y = (((p->field_8 + 0x15) >> 4) << 8) + p->field_10;
    rect.w = p->field_0 >> 2;
    rect.h = p->field_0 << 2;

    for (i = 0; i < 16; i++) {
        row = i * 4;
        if (p->arr[i * 4] != 0) {
            for (j = 0; j < 4; j++) {
                if (p->arr[row + j] & 0x80000000) {
                    rect.x = s3 + i * rect.w;
                    LoadImage(&rect, (u32 *)(p->field_414 + row * p->field_418));
                    break;
                }
            }
        }
    }

    for (i = 0; i < 0x100; i++)
        p->arr[i] &= 0x0FFFFFFF;
}

/* Expands the Kanji ROM glyph of code arg into dst, one byte per pixel pair
   of bits (0, 7, 0x70 or 0x77), 120 bytes, then clears dst up to 0x80. */
void func_800646DC(u8 *dst, int arg)
{
    unsigned short *src;
    int i;

    src = (unsigned short *)Krom2RawAdd(arg);
    i = 0;
    do {
        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x80) ? 7 : 0;
            u = (*src & 0x40) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x20) ? 7 : 0;
            u = (*src & 0x10) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x8) ? 7 : 0;
            u = (*src & 0x4) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x2) ? 7 : 0;
            u = (*src & 0x1) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x8000) ? 7 : 0;
            u = (*src & 0x4000) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x2000) ? 7 : 0;
            u = (*src & 0x1000) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x800) ? 7 : 0;
            u = (*src & 0x400) ? (t | 0x70) : t;
            *p = u;
        }

        {
            int t;
            unsigned char u;
            u8 *p = dst + i;
            i++;
            t = (*src & 0x200) ? 7 : 0;
            u = (*src & 0x100) ? (t | 0x70) : t;
            *p = u;
        }

        src++;
    } while (i < 0x78);

    for (; i < 0x80; i++)
        dst[i] = 0;
}

/* Draws the Kanji ROM glyph for a character code (address from Krom2RawAdd)
   into 0x48 bytes of 4-bit pixels at d, scaled to three quarters with the
   merged pixels shaded. */
void func_800648FC(u8 *d, int code) {
    u16 *s;
    u8 *p;
    u32 r, r2;
    int v, k;

    s = (u16 *)Krom2RawAdd(code);
    k = 7;
    p = d;
    do {
        r = s[0];
        ROW1(0)
        ROW1(8)
        s++;
        r = s[0];
        r2 = s[1];
        ROW2(0)
        ROW2(8)
        if ((int)p >= (int)d + 0x42)
            break;
        s += 2;
        r = s[0];
        ROW1(0)
        ROW1(8)
        s++;
    } while ((int)p < (int)d + 0x48);
}

/* Load a TIM image into the frame buffer: its palette block first if the
   header says there is one, then its pixel block. Returns 0 for something that
   is not a TIM (id 0x10, pixel mode 0-3); otherwise bit 0 is set if a palette
   was loaded and bit 1 if the image was. */
int func_80064F0C(int *tim) {
    int loaded = 0;
    int image;
    int mode;

    if (tim[0] != 0x10 || (tim[1] & 7) >= 4) {
        return 0;
    }
    image = 2;
    mode = tim[1] & 3;
    if (tim[1] & 8) {
        image = func_80064FD8((u32 *)(tim + 2), 2) / 4 + 2;
        loaded = 1;
        DrawSync(0);
    }
    if (func_80064FD8((u32 *)(tim + image), mode)) {
        loaded |= 2;
    }
    DrawSync(0);
    return loaded;
}

/* Upload one TIM block — a length word, the frame-buffer rectangle, then the
   pixels — and return the block's length. The second argument is unused. */
int func_80064FD8(u32 *block, int mode) {
    RECT rect;
    int len = block[0];

    rect.x = ((short *)block)[2];
    rect.y = ((short *)block)[3];
    rect.w = ((short *)block)[4];
    rect.h = ((short *)block)[5];
    LoadImage(&rect, block + 3);
    return len;
}
