/* Kanji glyph upload and caching (font_kanji_*); also the debug window handlers, the vsync callbacks and TIM loading. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/sys.h"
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

/* font_kanji's uninitialised data: commons, which the linker places. */
int dbg_cursor_rel_x;

/* Finds the open debug window under the cursor (dbg_cursor_x/y, 8.8 fixed):
   its id goes to dbg_win_hover (-1 for none), the border, title-bar or corner
   part hit to dbg_win_hit_part, and the cursor relative to the window (to its
   client area when no part is hit) to dbg_cursor_rel_x/y. No return value. */
int dbg_win_pick(void)
{
    int i;
    DbgWin *p;
    int px, py;
    int A;
    int e;
    int t;
    int u;

    for (i = 0; i < dbg_win_count; i++) {
        p = (DbgWin *)dbg_win_list[i];
        if (!(p->flags & 2))
            continue;

        px = dbg_cursor_x / 256;
        py = dbg_cursor_y / 256;

        if (px < p->x)
            continue;
        if (px >= p->x + p->w + 4)
            continue;
        if (py < p->y)
            continue;
        if (py >= p->y + p->h + 0x0A)
            continue;

        dbg_win_hover = p->id;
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

        dbg_win_hit_part = A;
        if (A == 0) {
            int q, r; q = px - 2;
            dbg_cursor_rel_x = q - p->x;
            r = py - 8;
            dbg_cursor_rel_y = r - p->y;
        }
        break;
        }
        dbg_cursor_rel_x = px - p->x;
        dbg_cursor_rel_y = py - p->y;
    }

    if (i == dbg_win_count)
        dbg_win_hover = -1;
    FELL_OFF(0);
}

/* Returns no window in this build. The two frame loops (title_frame,
   menu_frame) pass a non-zero result to disp_slot_set_envs, which clamps a
   slot's size to 16..640 x 16..480 and rebuilds its draw environments: the
   debug window a drag or resize changed. */
u8 *dbg_win_resized(void) { return 0; }

/* Empty in this build; called each frame right after dbg_win_pick. What
   dbg_win_pick works out for it, the border or corner hit (dbg_win_hit_part
   0x10-0x400) and the cursor's offset in the window (dbg_cursor_rel_x/y), is
   read by nothing else: the debug windows' move and resize, left out. */
void dbg_win_drag(void) {
}

/* Reads the 16-colour CLUT at (a, b) of the frame buffer and writes c CLUTs
   side by side from there, 16 pixels each along row b: copy t of them is
   the CLUT faded towards the colour (d, e, f) (8-bit components) by
   k (2 - k) of the way, k = t / (c + g), so by the last it is almost there (in 5-bit
   integers the step is d + (d - d t / n) of the difference d, times t / n,
   which is the curve k (2 - k));
   a colour of all zero bits stays, and the top bit is kept. With g 0, as
   every caller has it, copy 0 is left as read. A face picks copy n by
   adding n to its CLUT word (map_draw_tris); called with the fog's colour
   (flt_init_fog_cluts) or the high sky's (sky_init). */
void fog_clut_fade(int a, int b, int c, int d, int e, int f, int g)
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
    StoreImage(&rect, (u_long *)buf);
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
    LoadImage(&rect, (u_long *)buf);
    DrawSync(0);
}

/* Vertical-blank callback: counts the blank in the frame and other counters,
   restarts root counter 1 (horizontal blanks) and runs the CD loader's per-blank step. */
void sys_vsync_cb(void) { sys_frame_vblanks++; ResetRCnt(0xF2000001); frame_counter++; sys_vblank_count++; cdld_vsync(); }

/* Draw-end callback: records root counter 1 and the blanks counted when the
   GPU finished the frame (shown by the debug page), then removes itself. */
void sys_drawsync_cb(void) { sys_draw_rcnt = GetRCnt(0xF2000001); sys_draw_vblanks = sys_frame_vblanks; DrawSyncCallback(0); }

/* Takes n bytes from the top of the 0x138800-byte heap (null past its end);
   n of 0 returns the current top. Nothing is freed singly. */
char *sys_heap_alloc(int n) {
    char *p = sys_heap + sys_heap_used;
    if (n == 0) {
        return p;
    }
    sys_heap_used += n;
    return (unsigned)sys_heap_used > 0x138800 ? 0 : p;
}

/* Loads into VRAM the rows of the Kanji glyph cache whose entries carry the
   changed bit 0x80000000, then clears the top flag bits of all 256 entries. */
void font_kanji_upload(KanjiCache *p) {
    RECT rect;
    int i;
    int j;
    int row;
    int s3;

    s3 = (((p->page + 0x15) % 16) << 6) + (p->x >> 2);
    rect.y = (((p->page + 0x15) >> 4) << 8) + p->y;
    rect.w = p->w >> 2;
    rect.h = p->w << 2;

    for (i = 0; i < 16; i++) {
        row = i * 4;
        if (p->slot[i * 4] != 0) {
            for (j = 0; j < 4; j++) {
                if (p->slot[row + j] & 0x80000000) {
                    rect.x = s3 + i * rect.w;
                    LoadImage(&rect, (u_long *)(p->pixels + row * p->glyph_size));
                    break;
                }
            }
        }
    }

    for (i = 0; i < 0x100; i++)
        p->slot[i] &= 0x0FFFFFFF;
}

/* The Kanji ROM is the console's BIOS's: Krom2RawAdd takes a Shift JIS
   code and gives the address of its 16x15 glyph there (two bytes a row, the
   left dot the top bit). The disc has no Kanji of its own; a port
   without the BIOS needs a font of its own for the Japanese captions. */

/* Expands the Kanji ROM glyph of code arg into dst, one byte per pixel pair
   of bits (0, 7, 0x70 or 0x77), 120 bytes, then clears dst up to 0x80. */
void font_kanji_glyph16(u8 *dst, int arg)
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
   merged pixels shaded; the loader for the 12-dot font size. */
void font_kanji_glyph12(u8 *d, int code) {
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
        if ((intptr_t)p >= (intptr_t)d + 0x42)
            break;
        s += 2;
        r = s[0];
        ROW1(0)
        ROW1(8)
        s++;
    } while ((intptr_t)p < (intptr_t)d + 0x48);
}

/* Load a TIM image into the frame buffer: its palette block first if the
   header says there is one, then its pixel block. Returns 0 for something that
   is not a TIM (id 0x10, pixel mode 0-3); otherwise bit 0 is set if a palette
   was loaded and bit 1 if the image was. */
int sys_load_tim(int *tim) {
    int loaded = 0;
    int image;
    int mode;

    if (tim[0] != 0x10 || (tim[1] & 7) >= 4) {
        return 0;
    }
    image = 2;
    mode = tim[1] & 3;
    if (tim[1] & 8) {
        image = sys_load_tim_block((u32 *)(tim + 2), 2) / 4 + 2;
        loaded = 1;
        DrawSync(0);
    }
    if (sys_load_tim_block((u32 *)(tim + image), mode)) {
        loaded |= 2;
    }
    DrawSync(0);
    return loaded;
}

/* Upload one TIM block — a length word, the frame-buffer rectangle, then the
   pixels — and return the block's length. The second argument is unused. */
int sys_load_tim_block(u32 *block, int mode) {
    RECT rect;
    int len = block[0];

    rect.x = ((TimBlock *)block)->rect.x;
    rect.y = ((TimBlock *)block)->rect.y;
    rect.w = ((TimBlock *)block)->rect.w;
    rect.h = ((TimBlock *)block)->rect.h;
    LoadImage(&rect, (u_long *)((TimBlock *)block)->data);
    return len;
}
