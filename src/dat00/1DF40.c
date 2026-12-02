#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Declared inline: retail expands it in func_8003A158. */
inline void func_80035F40(void) { D_800B794C = 0; D_800B7950 = 0; D_800B795C = 0; D_800B7940 = 0; D_800B7944 = 0; D_800B7978 = 0; D_800B797C = 0; D_800B7968 = 0; D_800B7974 = 0; D_800B7994 = 0; D_800B7990 = 0; }

/* Draws the glyph string s (at most 64 characters) as sprites from this
   frame's records in D_800B8074, centred on a 160-wide box at x0 + 80 and
   offset by D_800B7990/D_800B7994, linking each into D_800B7F20. Returns the
   number of characters drawn. */
int func_80035F74(int x0, unsigned char *s, int clut, int a3)
{
    SPRT *p;
    Glyph *g;
    int i;
    int c;
    int x;

    i = 0;
    p = (SPRT *)((char *)D_800B8074 + (D_800B7E14 * 0x500 + 0x138));
    {
        int w = ((0xA0 - D_800B798C) >> 1) + 0x50;
        x = x0 + w;
        x += D_800B7990;
    }
    for (; i < 0x40; ) {
        c = *s++;
        if (c == 0)
            break;
        i++;
        g = (Glyph *)((char *)D_800B8480 + ((c - 0x20) << 3));
        {
            int y = g->yo + 0xDD;
            *(int *)&p->x0 = ((y + D_800B7994) << 16) | x;
        }
        setlen(p, 4);
        setcode(p, 0x64);
        p->tag.r0 = 0x80;
        p->tag.g0 = 0x80;
        p->tag.b0 = 0x80;
        *(int *)&p->u0 = (clut << 16) | (g->v << 8) | g->u;
        *(int *)&p->w = (g->h << 16) | g->w;
        addPrim(D_800B7F20, p);
        x += g->w + 1;
        p++;
    }
    return i;
}

/* Measures a glyph string of at most 64 characters: stores the width (each glyph width from D_800B8480 plus 1) in *out and returns the character count. */
int func_800360B0(unsigned char *q, int *out)
{
    int total;
    int i;
    int c;
    Glyph *g;

    total = 0;
    i = 0;
    g = D_800B8480;
    for (; i < 0x40; ) {
        c = *q++;
        if (c == 0)
            break;
        c -= 0x20;
        i++;
        total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
    }
    *out = total;
    return i;
}

/* Sets p as the message line and measures it (glyph widths from D_800B8480 plus 1, at most 64 characters): width to D_800B798C, box width i * 2 + 12 to D_800B7968, style word to D_800B796C. */
void func_80036100(unsigned char *p, int a3)
{
    int total;
    int i;
    int c;
    Glyph *g;
    unsigned char *q;

    total = 0;
    g = D_800B8480;
    D_800B7988 = (int)p;
    q = p;
    for (i = 0; i < 0x40; ) {
        c = *q++;
        if (c == 0)
            break;
        c -= 0x20;
        i++;
        total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
    }
    D_800B796C = ((a3 << 4) >> 4) | 0x7800;
    D_800B798C = total;
    D_800B7968 = i * 2 + 0xC;
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches func_80036D58 untouched, in the same register. */
void func_80036170(int pad) {
    func_80036D58(pad);
}

/* Starts message arg (an entry of the 4-byte table at D_800B8060) unless a
   higher-priority one is showing: plays its sound, sets its text line and
   measures the line with the font table, and queues its fourth byte in
   D_800BD350 (four slots). arg 0 clears the message state. */
void func_80036190(int arg)
{
    unsigned char *s1;
    unsigned char *p;
    int i;
    int total;
    int a3;
    Glyph *g;
    int flags;
    unsigned char *q;
    int c;
    int d;
    int tidx;
    int a2;
    int a1;

    if (arg == 0) {
        D_800B8218 &= 0xF7FFFFFF;
        D_800B7974 = 0;
        D_800B7980 = 0;
        D_800B7984 = 0;
        return;
    }

    D_800B7994 = 0;
    do { } while (0); /* FAKE(block): keeps the load of D_800B820C after the store */

    flags = D_800B820C;
    if ((flags & 0x100) && (unsigned)(arg - 0x28) >= 0x14)
        return;
    if ((flags & 0x1C) && arg < 0x48)
        return;
    if (!(D_800B8698 & 0x200) && arg < 0x1E)
        return;
    if (D_800B8690 == 8 && *(int *)((char *)D_800B8074 + 0x2C) >= 0x1FD2)
        return;

    s1 = (unsigned char *)D_800B8060 + arg * 4;
    if (D_800B7980 >= s1[0])
        return;
    D_800B7984 = 0x1E;
    D_800B7980 = s1[0];
    if (s1[1] != 0)
        func_80062984(s1[1], 0x7F, 0x7F);

    if (s1[2] != 0) {
        p = (unsigned char *)(D_800B8744 + (s1[2] << 6));
        a3 = 7;
        if ((unsigned)(arg - 0x1E) < 0xA) {
            a3 = 5;
            D_800B8218 |= 0x08000000;
        }
        if ((unsigned)(arg - 0x28) < 9 || (unsigned)(arg - 0x6F) < 0x12) {
            a3 = 4;
            D_800B8218 |= 0x08000000;
        }
        if ((unsigned)(arg - 0x48) < 0x27) {
            a3 = 4;
            D_800B8218 |= 0x08000000;
        }

        total = 0;
        g = D_800B8480;
        D_800B7988 = (int)p;
        q = p;
        for (i = 0; i < 0x40; ) {
            c = *q++;
            if (c == 0)
                break;
            c -= 0x20;
            i++;
            total += ((Glyph *)((char *)g + (c << 3)))->w + 1;
        }
        D_800B796C = a3 | 0x7800;
        D_800B798C = total;
        D_800B7968 = i * 2 + 0xC;
    }

    d = s1[3];
    a2 = d & 0xFF;
    if (a2 == 0)
        return;
    tidx = D_800B7974;
    if (tidx >= 4)
        return;
    a1 = 0x2C;
    if ((unsigned)(d - 0x28) < 0x14)
        a1 = 0x2E;
    if ((unsigned)(d - 0x6F) < 0x12)
        a1 = 0x3E;

    D_800BD350[tidx].tag = a2;
    D_800B7974 = tidx + 1;
    D_800BD354[tidx].tag = D_800B8230 + a1;
}

void func_8003641C(int a) { int v = *(int *)(D_800B71A8 + 0x38); if (v >= 0) { if (v != 0) a += 5; func_80036190(a); } }

/* Starts the cue for entry n of the table D_800AAFC8, if the sound is idle and it outranks the one playing.
   Declared inline: retail expands it in func_80038740. */
inline void func_80036460(int n) {
    unsigned char *e = D_800AAFC8 + n * 4;
    int v;
    if (n == 0) {
        D_800B7964 = 0;
        D_800B7960 = 0;
        D_800B7958 = 0;
        D_800B795C = 0;
    }
    if ((D_800B820C & ~1) == 0 && D_800B7960 < e[0]) {
        func_80062984(e[1], 0x7F, 0x7F);
        D_800B7964 = 0x1E;
        D_800B7960 = e[0];
        v = e[2];
        if (v != 0) {
            D_800B7958 = v;
            D_800B795C = 0x12;
        } else {
            D_800B795C = 0;
        }
    }
}

void func_80036514(int a, int b, int c, char *d)
{
    Ent80036514 *r;
    u16 *e;
    int ch;

    r = (Ent80036514 *)(D_800B70E8 + D_800B7978 * 12);
    ch = *(unsigned char *)d;
    if (ch == 0) return;
    do {
        if (D_800B7978 >= 0x1E) return;
        switch (ch) {
        case ' ': ch = 0; break;
        case '!': ch = 1; break;
        case '?': ch = 2; break;
        case ',': ch = 3; break;
        default:  ch -= 0x3D; break;
        }
        e = &D_800AAFFC[ch * 4];
        r->flag = 0x10;
        r->type = ch;
        r->d = b + (e[1] >> 1);
        r->e = c;
        r->c = 0;
        switch (a) {
        case 0:
            r->flag = r->flag;
            r->a = 0;
            r->b = 0x1E;
            break;
        case 1:
            r->flag |= 1;
            r->a = D_800B7978;
            r->b = D_800B7978 + 0x3C;
            break;
        case 2:
            r->flag = r->flag;
            r->a = D_800B7978;
            r->b = 0x3C;
            break;
        case 3:
            r->flag |= 2;
            r->a = D_800B7978;
            r->b = 0xB4;
            break;
        case 4:
            r->flag |= 3;
            r->a = D_800B7978 * 2;
            r->b = 0xB4;
            break;
        case 5:
            r->flag |= 2;
            r->a = D_800B7978;
            r->b = 0x7FFF;
            break;
        case 6:
            r->flag |= 3;
            r->a = D_800B7978 * 2;
            r->b = 0x7FFF;
            break;
        }
        r++;
        D_800B7978++;
        d++;
        b += e[1];
        ch = *(unsigned char *)d;
    } while (ch != 0);
}

/* Draws the active screen flashes of D_800B70E8 (D_800B7978 records): each
 * is two shaded textured quads whose size, offset and corner brightness
 * follow the record's age and remaining life by its kind (flags & 0xF).
 * Ages the records unless D_800B84D4 is set, clears the list when nothing
 * was drawn, and returns the number of quads. */
int func_8003671C(void)
{
    Spark *e;
    POLY_GT4 *p;
    SparkTex *tex;
    int i, j, count;
    int type;
    int n;
    int c0, c1, c2, c3;
    int dx, dy;
    short scale;
    short age;
    int x, y, x1, y2;
    short x0, y0;

    e = (Spark *)D_800B70E8;
    count = 0;
    p = (POLY_GT4 *)((int *)D_800B8074)[D_800B7E14 + 2];
    for (i = 0; i < D_800B7978; i++, e++) {
        if (e->flags & 0x10) {
            if (D_800B84D4 == 0)
                e->life--;
            if (e->life <= 0)
                e->flags &= ~0x10;
            if (e->delay == 0) {
                tex = (SparkTex *)&D_800AAFFC[e->kind * 4];
                type = e->flags & 0xF;
                switch (type) {
                case 0:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    dy = 0;
                    dx = 0;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                case 1:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    scale = (4 - n) * 0x400 + 0x1000;
                    if (e->life > 12) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        j = age - 3;
                        c0 = c3;
                        if (j < 0) j = 0;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        c1 = c2;
                    } else {
                        j = e->life - 4;
                        if (j < 0) j = 0;
                        c3 = j << 4;
                        c0 = c3;
                        j = e->life;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        c1 = c2;
                    }
                    break;
                case 2:
                    age = e->age;
                    n = age;
                    if (n > 4) n = 4;
                    dy = 0;
                    dx = 0;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c2 = j << 4;
                        j = age - 3;
                        c1 = c2;
                        if (j < 0) j = 0;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                case 3:
                    age = e->age;
                    n = age;
                    if (n > 8) n = 8;
                    scale = 0x1000;
                    if (e->life >= 5) {
                        j = age;
                        if (j > 8) j = 8;
                        c3 = j << 4;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    } else {
                        c3 = e->life << 5;
                        c2 = c3;
                        c1 = c3;
                        c0 = c3;
                    }
                    break;
                }
                for (j = 0; j < 2; j++) {
                    switch (type) {
                    case 0:
                        if (j == 0)
                            scale = (4 - n) * 0x800 + 0x1000;
                        else
                            scale = 0x1000 - (4 - n) * 0x200;
                        break;
                    case 1:
                        if (j == 0) {
                            dy = (4 - n) * 2;
                            dx = dy;
                        } else {
                            dy = -((4 - n) * 2);
                            dx = dy;
                        }
                        break;
                    case 2:
                        if (j == 0)
                            scale = (4 - n) * 0x800 + 0x1000;
                        else
                            scale = 0x1000 - (4 - n) * 0x400;
                        break;
                    case 3:
                        if (j == 0) {
                            dx = 8 - n;
                            dy = 0;
                        } else {
                            dx = n - 8;
                            dy = 0;
                        }
                        break;
                    }
                    p->tag.r0 = c0; p->tag.g0 = c0; p->tag.b0 = c0;
                    p->r1 = c1; p->g1 = c1; p->b1 = c1;
                    p->r2 = c2; p->g2 = c2; p->b2 = c2;
                    p->r3 = c3; p->g3 = c3; p->b3 = c3;
                    setUVWH(p, tex->u, tex->v, tex->w, tex->h);
                    x = e->x - (((tex->w + dx) * scale) >> 13);
                    y = e->y - (((dy + 0x12) * scale) >> 13);
                    x0 = x;
                    y0 = y;
                    x1 = x + ((tex->w * scale) >> 12);
                    y2 = y + ((tex->h * scale) >> 12);
                    p->x0 = x0; p->y0 = y0;
                    p->x1 = x1; p->y1 = y0;
                    p->x2 = x0; p->y2 = y2;
                    p->x3 = x1; p->y3 = y2;
                    if (*(int *)D_800B8074 & 1) {
                        addPrim(D_800B7F20, p);
                    }
                    p++;
                    count++;
                }
                if (D_800B84D4 == 0)
                    e->age++;
            } else if (D_800B84D4 == 0) {
                e->delay--;
            }
        }
    }
    if (count == 0 && D_800B7978 != 0) {
        D_800B7978 = 0;
        D_800B797C = 0;
    }
    return count;
}

/* Plays the sequence of entries for cue n from D_800AB0EC if it outranks the current one (or n is 0). */
void func_80036D58(int n) {
    unsigned char *e = D_800AB0EC + n * 8;
    int i, cnt;
    if (n == 0 || D_800B797C < e[3]) {
        D_800B797C = e[3];
        D_800B7978 = 0;
        cnt = e[1];
        for (i = 0; i < cnt; i++, e += 8) {
            func_80036514(e[2], *(short *)(e + 4), *(short *)(e + 6), D_800B8718 + (e[0] << 4));
        }
    }
}

/* Unless D_800B70EC is set, fills the next free sprite records of this frame
   in D_800B8074 with the characters of s, 5 pixels apart from (x, y): the
   texture column and row come from the character's range (space, digits,
   two letter ranges); D_800B8074->n counts the records used. Inline: its body
   is repeated at the end of func_80036F04. */
inline void func_80036E14(int x, int y, unsigned char *s)
{
    SPRT *p;
    unsigned char c;
    short b;
    int v;
    int i;

    if (D_800B70EC != 0)
        return;
    c = *s++;
    p = (SPRT *)((char *)D_800B8074->rec[D_800B7E14] + D_800B8074->n * 0x14);
    for (i = 0; c != 0; i++) {
        if (c == ' ') {
            b = 0x14;
            v = 0;
        } else if (c < 0x3D) {
            b = 0x30;
            v = 0;
        } else if (c < 0x4E) {
            b = 0x41;
            v = 6;
        } else if (c < 0x5B) {
            b = 0x4E;
            v = 0xC;
        }
        p->u0 = (c - b) * 4;
        p->v0 = v;
        p->x0 = x + i * 5;
        p->y0 = y;
        p++;
        D_800B8074->n++;
        c = *s++;
    }
}

/* Formats num right-aligned into a buffer of up to seven characters and
   draws it at (x, y) with func_80036E14. The low byte of flags is the field
   width (8 or more returns -1); 0x100 pads with zeros instead of spaces,
   0x400 stops at the last digit instead of padding, 0x200 puts a sign glyph
   in front (0x3A when negative, 0x3B otherwise). Zero prints as "0" only
   through the preset last digit. */
int func_80036F04(int x, int y, int num, int flags)
{
    char buf[8];
    char *p;
    int hi;
    unsigned int cnt;
    int sgn;
    unsigned short i;

    hi = flags & 0xF00;
    cnt = flags & 0xFF;
    if (cnt >= 8)
        return -1;

    p = buf + 7;
    sgn = num;
    num = abs(num);
    *p = 0;
    buf[6] = '0';

    for (i = 0; i < (unsigned)(flags & 0xFF); i++) {
        p--;
        if (num != 0) {
            *p = num % 10 + '0';
            num /= 10;
        } else if (i != 0) {
            if (flags & 0x400) {
                p++;
                break;
            }
            if (flags & 0x100)
                *p = '0';
            else
                *p = ' ';
        }
    }

    if (hi & 0x200) {
        p--;
        if (sgn < 0)
            *p = 0x3A;
        else
            *p = 0x3B;
    }

    func_80036E14(x, y, (unsigned char *)p);
}

void func_80037110(void) {
    P_TAG *p = D_800B8074->rec[D_800B7E14];
    int i;
    Ent8 *e;
    for (i = 0; i < D_800B8074->n; i++) {
        addPrim(D_800B7F20, p);
        p = (P_TAG *)((char *)p + 0x14);
    }
    e = (Ent8 *)((char *)D_800B8074 + (D_800B7E14 * 8 + 0x128));
    setlen(e, 1);
    e->w = (D_800B7F5C << 5) | 0xE1000419;
    addPrim(D_800B7F20, e);
}

/* Sets the colour and position of this frame's records in D_800B8074,
   adds them to the D_800B7F20 list and, when a0 is set, calls
   func_80035F74 with a2/a3. */
void func_80037204(int a0, int a1, unsigned short a2, int a3)
{
    char *base = (char *)D_800B8074;
    int n = D_800B7E14;
    char *s2 = base + (n * 16 + 0x108);
    char *r = base + (n * 20 + 0xE0);
    char *s0 = base + (n * 16 + 0xC0);

    *(short *)(r + 0xE) = a2;
    *(short *)(r + 0x12) = a3;
    *(char *)(s0 + 4) = a1;
    *(char *)(s0 + 5) = a1;
    *(char *)(s0 + 6) = a1;

    addPrim(D_800B7F20, s2);
    s2 += 8;

    if (a0 != 0) {
        ((short *)s0)[6] = D_800B798C + 6;
        ((short *)s0)[4] = ((0xA0 - D_800B798C) >> 1) + D_800B7990 + 0x4D;
        ((short *)s0)[5] = D_800B7994 + 0xDC;
        func_80035F74(0, (unsigned char *)D_800B7988, a2, a3);
    }

    addPrim(D_800B7F20, s0);
    addPrim(D_800B7F20, s2);
}

/* Per-frame alert logic: steps the condition counters D_800BD108..,
   queues cues through func_80036190 and func_80036460, and builds the
   active-alert bit mask D_800B8704. Returns its argument. */
int func_80037360(int a)
{
    int *s1;
    int v;
    int k;
    int i;

    if (D_800B84D4 == 0) {
        s1 = D_800B803C;
        if (D_800B8074->f24 <= 0) {
            if (D_800BD128[0] == 0)
                func_80036460(4);
            D_800BD124[0] = 0;
            D_800BD128[0]++;
        } else {
            D_800BD128[0] = 0;
            if (D_800B8074->f24 < 0xCD) {
                if (D_800BD108[7] == 0)
                    func_80036190(0x14);
                if (D_800BD124[0] % 210 == 0 && D_800BD124[0] >= 0x6A)
                    func_80036460(3);
                D_800BD124[0]++;
            } else {
                D_800BD124[0] = 0;
            }
        }
        if (D_800B8690 == 6 || D_800B8690 == 0x10 || D_800B8690 == 0x18 || (D_800B820C & 0x100))
            v = 0x7FFFFFFF;
        else {
            v = s1[0x5C / 4];
            if (v != 0)
                v = D_800B7998 / v;
            else
                v = 0x7FFFFFFF;
        }
        if ((D_800B8074->f8C < D_800B7998 && s1[0x34 / 4] < 0x38)
            || (v < 0 && -D_800B8398 * 40 - 10 < v)) {
            if (D_800BD11C[0] == 0)
                func_80036190(0x15);
            if (D_800BD11C[0] % 100 == 0 && D_800BD11C[0] >= 0x79)
                func_80036460(2);
            D_800BD11C[0]++;
        } else {
            D_800BD11C[0] = 0;
        }
        if (D_800B7998 < D_800B8074->f90 && s1[0x34 / 4] >= -0x37) {
            if (D_800BD120[0] % 210 == 0)
                func_80036460(7);
            D_800BD120[0]++;
        } else {
            D_800BD120[0] = 0;
        }
        if ((unsigned int)((s1[0x2C / 4] >> 11) + 0x82000) > 0x104000
            || (unsigned int)((s1[0x24 / 4] >> 11) + 0x82000) > 0x104000
            || (D_800B8690 == 0x10 && abs(s1[0x38 / 4]) > 0x400)) {
            if (D_800BD12C[0] % 120 == 0)
                func_80036460(8);
            D_800BD12C[0]++;
        } else {
            D_800BD12C[0] = 0;
        }
        if (a == 0) {
            if (D_800BD114[0] == 0xA)
                func_80036460(1);
            D_800BD114[0]++;
        } else {
            D_800BD114[0] = 0;
        }
        if (a == 1) {
            if (D_800BD110[0] % 80 == 0)
                func_80036460(0);
            if (D_800BD110[0] == 0x28 && *(int *)(D_800B7F24 + 4) != D_800BC898[0]) {
                func_80036190(1);
                D_800BC898[0] = *(int *)(D_800B7F24 + 4);
            }
            if (D_800BD110[0] == 0x64)
                func_80036190(5);
            D_800BD110[0]++;
        } else {
            D_800BD110[0] = 0;
        }
        if (s1[0x110 / 4] & 1) {
            if (D_800BD118[0] == 0xA)
                func_80036190(0x16);
            if (D_800BD118[0] == 0)
                func_80036460(5);
            D_800BD118[0]++;
        } else {
            D_800BD118[0] = 0;
        }
        if (a == 2) {
            if (D_800BC890[0] == 0x5A)
                func_80036190(4);
            if (D_800BD108[0] == 0xA0)
                func_80036190(5);
            D_800BC890[0]++;
        } else {
            D_800BC890[0] = 0;
        }
        {
            int j = *(int *)(D_800B7F24 + 0xC);
            if (j >= 0) {
                char *r = D_800B7F24 + j * 0x58;
                if (*(int *)(r + 0x18) == 0 && abs(*(int *)(r + 0x14)) < 0x2E4) {
                    if (D_800BC894[0] == 0xA)
                        func_80036190(3);
                    D_800BC894[0]++;
                } else {
                    D_800BC894[0] = 0;
                }
            }
        }
        if (s1[0] & 0x2000)
            D_800BD108[0] = 5;
        if (s1[0] & 0x1000) {
            func_80036190(6);
            D_800BD108[0] = 0x1E;
        }
        if (D_800BD108[0] != 0) {
            if (--D_800BD108[0] == 0)
                func_80036460(6);
        }
        if (D_800BD128[0] == 1 || D_800BD124[0] == 1 || D_800BD11C[0] == 1 || D_800BD120[0] == 1
            || D_800BD12C[0] == 1 || D_800BD118[0] == 1)
            D_800BD10C[0] = 0x1E;
        if (D_800BD10C[0] != 0)
            D_800BD10C[0]--;
        switch (D_800B7954) {
        case 1:
            D_800BD134[0] = 0x14;
            break;
        case 2:
        case 3:
            D_800BD130[0] = 0x14;
            break;
        }
        if (D_800BD130[0] != 0)
            D_800BD130[0]--;
        if (D_800BD134[0] != 0) {
            D_800BD108[11] = D_800BD134[0] - 1;
            if (D_800BD108[11] == 2)
                func_80036190(0x13);
        }
        if (D_800B820C == 0x100) {
            k = 0;
            switch (D_800B7DB0) {
            case 1:
                if (D_800B83B4 & 0x200) {
                    switch (D_800B7DE4) {
                    case 3:
                        k = 0x39;
                        break;
                    case 0x5A:
                        k = 0x2E;
                        break;
                    }
                } else {
                    switch (D_800B7DE4) {
                    case 3:
                        k = 0x31;
                        break;
                    case 0x8A:
                        k = 0x28;
                        break;
                    }
                }
                if (k != 0)
                    func_80036190(k);
                break;
            case 3:
                if (D_800B7DE4 == 2) {
                    D_800BD140[0] = 0x59;
                    D_800BD144[0] = 0x12;
                    D_800BD148[0] = 0x12;
                    D_800BD14C[0] = 0x12;
                    D_800BD150[0] = 0x12;
                    D_800BD154[0] = 0x12;
                    if (D_800B83B4 & 0x200) {
                        func_80062DD0(0x6A);
                        func_80062DD0(0x6B);
                        func_80062DD0(0x6C);
                        func_80062DD0(0x6D);
                        func_80062DD0(0x6E);
                        func_80062DD0(0x6F);
                    } else {
                        func_80062DD0(0x72);
                        func_80062DD0(0x73);
                        func_80062DD0(0x74);
                        func_80062DD0(0x75);
                    }
                }
                if (D_800B7DE4 >= 0x1C && D_800BD144[0] < 0x59)
                    D_800BD144[0] += 8;
                if (D_800B7DE4 >= 0x1F && D_800BD148[0] < 0x59)
                    D_800BD148[0] += 8;
                if (D_800B7DE4 >= 0x2E && D_800BD14C[0] < 0x59)
                    D_800BD14C[0] += 8;
                if (D_800B7DE4 >= 0x38 && (D_800B7E18 & 0x10000000) && D_800BD150[0] < 0x59)
                    D_800BD150[0] += 8;
                break;
            case 4:
                {
                int f = 0;
                if (D_800B7F1C & 1)
                    f = D_800BCDD0[0] > 0x400;
                else if (D_800B7FB0 & 0x20)
                    f = 1;
                if (f != 0) {
                    if (D_800BD154[0] < 0x59)
                        D_800BD154[0] += 0x18;
                } else if (D_800BD154[0] >= 0x13) {
                    D_800BD154[0] -= 8;
                }
                }
                if (D_800BD140[0] >= 0x13)
                    D_800BD140[0] -= 8;
                if (!(D_800B84E0 & 0x3F) && D_800B8074->f60 == 0)
                    func_80036460(12);
                if ((D_800B84E0 & 0x7F) == 0x1F) {
                    if (D_800B8074->f5C > 0x190)
                        func_80036190(0x2D);
                    else if (D_800B8074->f5C < -0x190)
                        func_80036190(0x2C);
                }
                if (!(D_800B84E0 & 0x7F)) {
                    if (D_800B8074->f58 > 0x190)
                        func_80036190(0x2A);
                    else if (D_800B8074->f58 < -0x190)
                        func_80036190(0x29);
                }
                break;
            case 5:
                func_80036190(0x2B);
                break;
            case 6:
                if (D_800B7DE4 == 0x50 && !(D_800B7E18 & 0x10000000))
                    func_80036190(0x37);
                break;
            }
        }
    }
    if (D_800B8218 & 0x08000000) {
        D_800BD13C[0] = 0x40;
    } else if (D_800BD13C[0] != 0) {
        if (D_800B84D4 == 0) {
            D_800BD13C[0] -= 0xC;
            if (D_800BD13C[0] < 0)
                D_800BD13C[0] = 0;
        }
    }
    D_800B8704 = 0;
    for (i = 0; i < 20; i++) {
        if (D_800BD108[i] != 0)
            D_800B8704 |= 1 << i;
    }
    if (D_800B8704 & 8)
        D_800B8704 &= ~6;
    if (D_800B8704 & 4)
        D_800B8704 &= ~2;
    if (D_800B8704 & 1)
        D_800B8704 &= ~0x3F0;
    if (D_800B8704 & 0x200)
        D_800B8704 &= ~0x1F0;
    if (D_800B8704 & 0x10)
        D_800B8704 &= ~0x1E0;
    if (D_800B8704 & 0x60)
        D_800B8704 &= ~0x180;
    if (D_800BD124[0] % 48 > 0x18)
        D_800B8704 &= ~0x80;
    if (D_800BD11C[0] % 10 > 5)
        D_800B8704 &= ~0x20;
    if (D_800BD120[0] % 10 > 5)
        D_800B8704 &= ~0x40;
    if (D_800BD12C[0] % 36 > 0x12)
        D_800B8704 &= ~0x200;
    if (D_800BD110[0] % 25 > 0xC)
        D_800B8704 &= ~4;
    if (D_800BD114[0] % 4 > 2)
        D_800B8704 &= ~8;
    if (D_800BD118[0] % 15 > 7)
        D_800B8704 &= ~0x10;
    return a;
}

/* Steps the phase in D_800B820C (1, 2, 4, 8, 0x10 or 0x100) by its frame
   count D_800B8230: queues entries through func_80036190, fills fields of
   D_800B71A8 and calls func_80068DD4. Then calls func_80037204 while
   D_800B7968 counts down, passes to func_80036190 and removes the queued
   D_800BD350 entries whose D_800BD354 frame is D_800B8230, and counts down D_800B7984, D_800B795C and D_800B7964. */
#define W ((Work71A8 *)D_800B71A8)
void func_80038740(void)
{
    int *o = D_800BC790[0];
    int i, j, t, a;
    int e;

    func_8003671C();
    switch (D_800B820C) {
    case 1:
        if (abs(o[0x24 / 4]) >> 11 > 0x95000 || abs(o[0x2C / 4]) >> 11 > 0x95000) {
            D_800B839C = D_800B820C;
            D_800B820C = 0x10;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
            D_800B8074->f4 |= 4;
        }
        if (D_800B8690 == 0x19) {
            if (D_800B84E0 >= 0x1518)
                *D_800BC798[0] &= ~4;
            if (D_800B84E0 >= 0x20D0) {
                D_800B839C = 1;
                D_800B820C = 0x10;
                D_800B7DE4 = 0;
                D_800B7DB0 = 0;
                D_800B8230 = 0;
            }
        }
        break;

    case 2:
        if (D_800B8230 == 0x14)
            func_80036D58(2);
        if (D_800B8690 != 0x10) {
            if (D_800B8230 >= 0x4C) {
                D_800B820C = 1;
                D_800B7DE4 = 0;
                D_800B7DB0 = 0;
                D_800B8230 = 0;
            }
        } else if (D_800B8230 >= 0x4C && o[0x2C / 4] > (int)0xE0624000) {
            D_800B820C = 1;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
        }
        break;

    case 0x10:
        if (D_800B8230 == 1) {
            func_80036460(0);
            func_80036190(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    D_800BD108[k] = 0;
            }
            D_800B8074->f8C = 0x7FFFFFFF;
            D_800B8074->f90 = 0x80000000;
            func_80062DD0(0x23);
            func_80062DD0(0x22);
            func_80062E88();
            if (!(D_800B7E18 & 0x1000000)) {
                W->w[0x54 / 4] = D_800B8074->f3C;
                W->w[0x50 / 4] = D_800B84E0;
            }
            if (D_800B8550 == 0)
                D_800B8550 = 0x10;
            e = D_800B7E18;
            if (e & 0x1000000) {
                func_80036D58(0x11);
                func_80068DD4(0, 0xD00, 0x40);
                func_80068DD4(1, 0, 6);
            } else if (D_800B8550 == 0x10) {
                func_80036D58(0x14);
                func_80068DD4(0, 0xD00, 0x40);
                func_80068DD4(1, 0, 3);
            }
        }
        if (D_800B8230 == 2 && D_800BC8C0[0] != 0 && D_800B8550 == 0x10 && !(D_800B8074->f4 & 4))
            func_80036190(D_800BC8C0[0]);
        break;

    case 8:
        if (D_800B8230 == 1) {
            W->w[0x54 / 4] = -1;
            if (!(D_800B7E18 & 0x1000000)) {
                W->w[0x50 / 4] = D_800B84E0;
                if (D_800B8550 == 0)
                    D_800B8550 = D_800B820C;
            }
            func_80036460(0);
            func_80036190(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    D_800BD108[k] = 0;
            }
            D_800B8074->f8C = 0x7FFFFFFF;
            D_800B8074->f90 = 0x80000000;
            func_80062DD0(0x23);
            func_80062DD0(0x22);
            func_80062E88();
            e = D_800B7E18;
            if (e & 0x1000000) {
                func_80036D58(0x11);
                func_80068DD4(0, 0xD00, 0x40);
                func_80068DD4(1, 0, 6);
            } else if (D_800B8550 == 8) {
                func_80036D58(0x14);
                func_80068DD4(0, 0xD00, 0x40);
                func_80068DD4(1, 0, 3);
            }
        }
        break;

    case 4:
        if (D_800B8230 == 1) {
            func_80062DD0(0x23);
            func_80062DD0(0x22);
            func_80062E88();
            W->w[0x54 / 4] = D_800B8074->f3C;
            W->w[0x50 / 4] = D_800B84E0;
            func_80036460(0);
            func_80036190(0);
            {
                int k;
                for (k = 0x13; k >= 0; k--)
                    D_800BD108[k] = 0;
            }
            D_800B8074->f8C = 0x7FFFFFFF;
            D_800B8074->f90 = 0x80000000;
            if (D_800B8550 == 0)
                D_800B8550 = 4;
            if (D_800B8690 != 0x21) {
                a = 0x19;
                if ((unsigned)(D_800B8690 - 10) >= 2)
                    a = 0x15;
                func_80036D58(a);
                if (D_800B8690 == 0x1F && D_800BC8BC[0] != 0) {
                    func_80068DD4(0, 0xD00, 0x40);
                    func_80068DD4(1, 0, 7);
                } else {
                    func_80068DD4(0, 0xD00, 0x40);
                    func_80068DD4(1, 0, 2);
                }
            } else {
                func_80068DD4(2, 0, 0);
            }
        }
        if (D_800B8230 == 2 && D_800BC8BC[0] != 0 && D_800B8690 != 0x1F && D_800B8690 != 0x21)
            func_80036190(D_800BC8BC[0]);
        if (D_800B8690 == 0x1F && D_800BC8BC[0] != 0 && D_800B8230 == 0x163)
            func_80036190(D_800BC8BC[0]);
        if (D_800B8690 == 0x21) {
            if (D_800B7DB0 == 5) {
                func_80068DD4(0, 0xD00, 0x40);
                func_80068DD4(1, 0, 8);
                func_80036D58(0x15);
            } else if (D_800B7DB0 == 7 && D_800B7DE4 == 0x67) {
                func_80036190(D_800BC8BC[0]);
            }
        }
        break;

    case 0x100:
        if (D_800B7DB0 == 3) {
            if (D_800B7DE4 == 2) {
                func_80036460(0);
                func_80036190(0);
                {
                    int k;
                    for (k = 0x13; k >= 0; k--)
                        D_800BD108[k] = 0;
                }
                D_800B8074->f8C = 0x7FFFFFFF;
                D_800B8074->f90 = 0x80000000;
                func_80062DD0(0x23);
                func_80062DD0(0x22);
            }
            if (D_800B7DB0 == 3) {
                if (D_800B7DE4 == 0x1E)
                    func_80036D58(3);
                if (D_800B7DB0 == 3 && D_800B7DE4 >= 0x4C) {
                    D_800B7DB0 = 4;
                    D_800B7DE4 = 0;
                    func_80036190(0x36);
                    func_80068DD4(0, 0xD80, 0x100);
                    func_80068DD4(1, 1, 4);
                }
            }
        }
        if (D_800B7DB0 == 7 && D_800B7DE4 == 1) {
            if (D_800B7E18 & 0x10000000) {
                func_80036D58(0x12);
                func_80036190(0x37);
            } else {
                func_80036D58(0x12);
            }
            func_80068DD4(0, 0xD00, 0x40);
            func_80068DD4(1, 0, 5);
        }
        break;
    }

    if (D_800B7968 != 0) {
        if ((D_800B8074->f0 & 0x20) && (D_800B8698 & 0x100)) {
            func_80037204(D_800B7968 >= 5, D_800B7968 < 6 ? D_800B7968 * 20 : 0x80, D_800B796C, D_800B7970);
        }
        if (D_800B84D4 == 0) {
            if (--D_800B7968 == 0)
                D_800B8218 &= ~0x8000000;
        }
    }

    if (D_800B7974 != 0) {
        for (i = 0; i < D_800B7974; i++) {
            if (D_800BD354[i].tag == D_800B8230) {
                t = D_800BD350[i].tag;
                for (j = i + 1; j < D_800B7974; j++) {
                    D_800BD350[j - 1].tag = D_800BD350[j].tag;
                    D_800BD354[j - 1].tag = D_800BD354[j].tag;
                }
                i--;
                D_800B7974--;
                func_80036190(t);
            }
        }
    }

    if (D_800B7984 != 0 && --D_800B7984 == 0)
        D_800B7980 = 0;
    if (D_800B795C != 0 && --D_800B795C == 0)
        func_80062984(D_800B7958, 0x7F, 0x7F);
    if (D_800B7964 != 0 && --D_800B7964 == 0)
        D_800B7960 = 0;
}
#undef W

/* Per-frame status update: picks the clut and colour (D_800B81F0,
   D_800B807C) from the height band in D_800B7F64, counts down the f24 timer
   and the D_800B794C shake, gets the target from func_800436D8 and stores it
   with its range class in D_800B8074 f94..fA0, scans the D_800B8790 entries
   for the lock state D_800B7954 and its cue, runs the warning tone states
   D_800B7940..D_800B7948 and the random f84 countdown, and handles the
   events of stages 0x18, 0x19 and 0x21. */
void func_80039260(void)
{
    int sp10;
    int sp14;
    int sp18;
    int *o;
    unsigned int x;
    int r;
    int y;
    int g;
    int b;
    int s3;
    int s2;
    int s4;
    int k;
    int f;

    o = D_800BC790[0];
    D_800B8074->n = 0;
    D_800B7954 = 0;
    if (o[10] < ((Gfx8074 *)D_800B7F64)->f30 && ((Gfx8074 *)D_800B7F64)->f34 < o[10]) {
        s4 = 0;
        x = 0x60;
        y = 0x1E4;
        r = 0;
        g = 0x80;
        b = 0;
        D_800B7F5C = 0;
        D_800B8218 |= 0x20000000;
    } else {
        s4 = 0;
        x = 0;
        y = 0x1E2;
        r = 0;
        g = 0x80;
        b = 0;
        D_800B7F5C = 1;
        D_800B8218 &= ~0x20000000;
    }

    if (D_800B84D4 == 0 && D_800B820C == 1) {
        int t = D_800B84E0 + 0x5A;
        D_800B8074->f24 = ((D_800B8074->f38 - t) << 12) / (D_800B8074->f38 - 0x5A);
        if (D_800B8074->f24 < 0) {
            D_800B8074->f24 = 0;
        }
        if (D_800B8074->f38 < D_800B84E0 && (D_800B820C & 1)) {
            D_800B839C = 1;
            D_800B820C = 0x10;
            D_800B7DE4 = 0;
            D_800B7DB0 = 0;
            D_800B8230 = 0;
            D_800B8074->f4 |= 4;
        }
    }
    D_800B8074->f3C = (o[6] << 12) / D_800B8074->f40;
    s3 = func_80059DE4(&sp10);
    if ((D_800B820C & 1) && (D_800B83B4 & 0x1000)
        && ((D_800B8690 == 6 && D_800BC790[0][10] < (int)0xFF830000)
            || (D_800B8690 == 0x10 && D_800BC790[0][10] < (int)0xFFA24000))) {
        s3 = 0;
    }
    if (s3 == 0 || (D_800BC790[0][0] & 0x3000)) {
        if (D_800B8218 & 0x20000000) {
            D_800B81F0 = 0x7907;
        } else {
            D_800B81F0 = 0x78C0;
        }
        D_800B807C = 0x80;
        D_800B8218 |= 0x10000000;
    } else {
        D_800B81F0 = (y << 6) | (x >> 4);
        D_800B807C = r | (g << 8) | (b << 16);
        D_800B8218 &= ~0x10000000;
    }

    if ((D_800BC790[0][0] & 0x1000) && D_800B794C == 0) {
        D_800B794C = 5;
    }
    if (D_800B794C != 0) {
        if (D_800B84D4 == 0) {
            D_800B794C--;
            D_800B8720 += D_800AAFB4[D_800B794C].x;
            D_800B8728 += D_800AAFB4[D_800B794C].y;
        }
        D_800B81F0 = 0x78C0;
        D_800B807C = 0x80;
    }

    k = 0;
    if (D_800B84D4 == 0) {
        k = ((unsigned int)D_800B7D78 >> 8) & 2;
        if (D_800B7D78 & 0x100) {
            k = 1;
        }
    }
    func_8005AE18();
    s2 = func_800436D8(k, &sp14, &sp18);
    if (o[10] >> 11 < -0x2EE0) {
        sp18 = 1;
    }
    if (s2 >= 0) {
        func_8005AD50(s2);
        func_8005B3B4();
    }

    if (o[5] != D_800B7950) {
        int t = -1;
        int i;
        if (D_800B7950 < o[5]) {
            if (o[5] == 0xF) {
                func_80036460(9);
            } else if (o[5] == 0) {
                func_80036460(10);
            }
            for (i = D_800B7950; i < o[5]; i++) {
                D_800B8790[i] = o[8];
            }
        } else {
            for (i = 0; i < D_800B7950; i++) {
                int e = D_800B8790[i];
                int *q;
                if (e < 0) {
                    continue;
                }
                q = D_800BC790[e];
                if (q[6] <= 0 && !(q[0] & 0x1000)) {
                    continue;
                }
                if (q[0] & 0x40000) {
                    continue;
                }
                if (q[0] & 0x1000) {
                    t = e;
                    if (q[6] <= 0) {
                        D_800B7954 = 3;
                    } else if (D_800B7954 < 2) {
                        D_800B7954 = 2;
                    }
                } else if (q[6] > 0 && D_800B7954 == 0) {
                    D_800B7954 = 1;
                }
            }
            if (D_800B7954 - 2 < 2) {
                int *e = D_800BC790[t];
                int s;
                int a;
                if (D_800B7954 == 2) {
                    Blk16 tb = D_800181A4;
                    s = tb.w[(D_800B84E0 + *(short *)((char *)e + 0x8C)) & 3];
                } else {
                    if (e[0] & 1) {
                        s = 0x12;
                        if (*(short *)((char *)e + 0x90) >= 5) {
                            a = 6;
                        } else {
                            Blk24 t1 = D_800181B4;
                            Blk24 t2 = D_800181CC;
                            short n = *(short *)((char *)e + 0x8C) % 6;
                            s = t1.w[n];
                            a = t2.w[n];
                        }
                    } else {
                        Blk20 t1 = D_800181E4;
                        Blk20 t2 = D_800181F8;
                        short n = *(short *)((char *)e + 0x8C) % 5;
                        s = t1.w[n];
                        a = t2.w[n];
                    }
                    if (D_800B7954 == 3) {
                        func_80036D58(a);
                    }
                }
                func_80036190(s);
            }
        }
    }
    D_800B7950 = o[5];

    if (s2 >= 0 && (!(D_800BC790[s2][0] & 0x20) || D_800B8590 * 2 / 3 >= D_800BC790[s2][3])) {
        s4 = func_80042010(s2);
    } else if (sp14 >= 0) {
        s4 = func_80042010(sp14);
    }
    if (s3 == 1) {
        s4 = func_80041FF4(sp10);
    }
    if (s3 == 0) {
        s4 = 2;
    }
    if (D_800B820C == 0x100) {
        s4 = func_80041FF4(D_800B8074->f60);
    }
    if (s3 == 0) {
        D_800B7940 = 2;
    } else if (s3 == 1) {
        D_800B7940 = s3;
    } else {
        D_800B7940 = 0;
    }
    if (D_800B820C != 1) {
        D_800B7940 = 0;
    }
    switch ((unsigned int)D_800B7940) {
    case 0:
        if (D_800B7944 != 0) {
            func_80062DD0(0x22);
        }
        break;
    case 1:
        if (D_800B7944 != D_800B7940) {
            D_800B7948 = (sp10 >> 10) + 5;
        }
        if (D_800B7948 == D_800B7940) {
            int v = 0x5F - (sp10 >> 10) * 4;
            if (v < 0) {
                v = 0;
            }
            v += 0x10;
            func_80062984(0x22, v, v);
        }
        if (D_800B7948 == 0) {
            func_80062DD0(0x22);
        }
        if (D_800B84D4 == 0) {
            if (--D_800B7948 < 0) {
                D_800B7948 = (sp10 >> 10) + 5;
            }
        }
        break;
    case 2:
        if (D_800B7944 != D_800B7940) {
            func_80062984(0x22, 0x7F, 0x7F);
        }
        break;
    }
    D_800B7944 = D_800B7940;
    D_800B8074->f94 = s4;
    D_800B8074->f98 = s2;
    if (s2 < 0) {
        D_800B8074->f9C = sp14;
    } else {
        D_800B8074->f9C = -1;
    }
    D_800B8074->fA0 = -1;
    func_80037360(s3);
    if (D_800B8074->f0 & 0x40) {
        func_8003DD50();
    }
    if (D_800B8074->f0 & 4) {
        if (D_800B80C0 == 0) {
            func_80045710();
        }
        if (D_800B868C != 2) {
            func_8003B700();
            func_8003F118(s2, sp18);
        }
    }
    func_80037110();

    if (D_800B8074->f7C == 0 && D_800B84D4 == 0) {
        if (D_800B8074->f84 == 0) {
            Blk12 t1 = D_8001820C;
            Blk12 t2 = D_80018218;
            if ((D_800B8074->f80 = (D_800B8074->f80 == 0)) != 0) {
                D_800B8074->f84 = rand() / (0x8000 / t1.w[D_800B8398]) % t1.w[D_800B8398];
            } else {
                D_800B8074->f84 = rand() / (0x8000 / t2.w[D_800B8398]) % t2.w[D_800B8398];
            }
        } else {
            D_800B8074->f84 = D_800B8074->f84 - 1;
        }
        D_800B8074->f88 = 1;
        if (D_800B8690 == 0x17 && D_800BC790[0][10] < (int)0xFC568000) {
            D_800B8074->f88 = 0;
            D_800B8074->f80 = 1;
        }
    }

    if (D_800B8690 == 0x18 && ((f = D_800B8074->f4) & 1)) {
        int *q = D_800BC798[0];
        if (q[3] <= 0x1116F) {
            D_800B8074->f4 = f & ~1;
            ((void (*)(int *))func_8005ED0C)(q);
            func_80036190(0x41);
            func_80036D58(0x17);
            D_800B8074->f90 = 0x80000000;
            func_8005E17C();
        } else if ((q = D_800BC790[0])[10] < (int)0xFFC18000) {
            D_800B8074->f4 = f & ~1;
            ((void (*)(int *))func_8005ED58)(q);
            func_80036190(0x45);
            func_80036460(11);
            func_80036D58(0x18);
            D_800B8074->f90 = 0x80000000;
            func_8005E17C();
        }
    } else if (D_800B8690 == 0x19 && (D_800B820C & 1)) {
        if (D_800B84E0 == 0x14DC) {
            func_80036190(0x5A);
            func_8005E17C();
        }
        if (D_800B84E0 == 0x1554) {
            func_80036D58(0xF);
            D_800B8074->f4 |= 8;
        }
        if (D_800B84E0 == 0x1C20) {
            func_80036D58(8);
        }
        if (D_800B84E0 == 0x1FA4) {
            func_80036190(0x5D);
            func_80036D58(0xA);
        }
    } else if (D_800B8690 == 0x21 && (D_800BC798[0][0] & 0x100)) {
        D_800B8074->f4 |= 8;
    }
}

/* Fills fields of D_800B8074 from the object p (scaled p[1] and p[12],
   counters from D_800B84E0), updates the D_800B8218 bits, and when
   D_800B7DB0 is 3 or 4 sets a point (f64) between D_800BEBB8..C4 and the
   results of func_800265A4/func_80027040 for it (f58-f60). */
void func_8003A158(int *arg) {
    short sv[2];
    int *o = D_800BC790[0];
    int *p = arg;
    int *q = p + 4;
    int v, d, k, a, s0, s1, s2, s3;

    if (D_800B8218 >= 0) {
        D_800B8074->f10 = (-p[1] >> 11) * 100;
    } else {
        D_800B8074->f10 = (-p[1] >> 9) * 3281 / 40;
    }
    if (D_800B8074->f10 < 0) {
        D_800B8074->f10 = 0;
    }
    D_800B8074->f2C = (D_800B8074->f34 - D_800B84E0 + 29) / 30;
    D_800B8074->f28 = (D_800B8074->f30 + D_800B84E0 + 29) / 1800;
    if (*(int *)(D_800B7F64 + 0x28) != 0
        && *(int *)(D_800B7F64 + 0x24) - D_800B8074->f2C >= *(int *)(D_800B7F64 + 0x28)) {
        if (D_800B7F64[0x41] == 1) {
            D_800B8218 = (D_800B8218 & ~0x40000) | 0x20000;
        } else if (D_800B7F64[0x41] == 2) {
            D_800B8218 &= ~0x40000;
            D_800B8218 &= ~0x20000;
        } else {
            D_800B8218 |= 0x40000;
        }
    }
    if (D_800B8218 >= 0) {
        D_800B8074->f14 = arg[12] * 527 / 100;
    } else {
        D_800B8074->f14 = arg[12] * 327 / 100;
    }
    D_800B8074->f18 = q[1];
    D_800B8074->f1C = q[0];
    D_800B8074->f20 = q[2];
    v = func_80026EA8(arg);
    D_800B8568 = p;
    D_800B7998 = p[1] - v;
    D_800B8754 = q[1];
    if (D_800B820C != 0x100) {
        D_800B8074->fB0 = o[0x134 / 4] - o[5];
        if (D_800B8074->fB0 < 0) {
            D_800B8074->fB0 = 0;
        }
        if (o[0x138 / 4] < D_800B8074->fB0) {
            D_800B8074->fB0 = o[0x138 / 4];
        }
    } else {
        D_800B8074->fB0 = 0;
    }
    if (D_800B820C & 0x100) {
        if (D_800B7DB0 == 1 && D_800B7DE4 < 3) {
            func_80035F40();
            func_8005ECA4();
            func_80036190(0);
        }
        if (D_800B7DB0 == 3 || D_800B7DB0 == 4) {
            if (D_800B7DB0 == 3) {
                D_800B8074->f34 = D_800B84E0 + 0x960;
                if (D_800B7DE4 < 3) {
                    int d, h, m;
                    func_80035F40();
                    D_800B8218 = (D_800B8218 & 0xFFD9FFFF) | 0x188000;
                    d = D_800BEBB8 - D_800BEBC0;
                    h = (d < 0 ? D_800BEBC0 - D_800BEBB8 : d) / 2;
                    D_800B8074->f64 = (D_800BEBB8 < D_800BEBC0 ? D_800BEBB8 : D_800BEBC0) + h;
                    if (D_800B7E18 & 0x10000000) {
                        D_800B8074->f64 += 0x42000;
                    }
                    D_800B8074->f68 = func_80026EA8(&D_800B8074->f64);
                }
            }
            d = D_800BEBBC - D_800BEBC4;
            if (d >= 0) {
                k = d * 98 / 100;
            } else {
                k = (D_800BEBC4 - D_800BEBBC) * 98 / 100;
            }
            if ((D_800BEBBC + D_800BEBC4) >> 1 < p[2] || (D_800B7E18 & 0x10000000)) {
                Gfx8074 *g = D_800B8074;
                int m = D_800BEBBC;
                if (m < D_800BEBC4) {
                    m = D_800BEBC4;
                }
                g->f6C = m - k;
                if (g->f6C < o[11]) {
                    s1 = func_800265A4(o + 9, &g->f64);
                    s2 = (D_800B8074->f64 - o[9]) >> 11;
                    s0 = s1 * 9715 / 100000 + (o[10] >> 11);
                    func_80027040(o + 13, o + 9, &D_800B8074->f64, sv);
                    s3 = sv[1];
                } else {
                    s1 = func_800265A4(o + 9, &g->f64); s0 = 0; s2 = 0; s3 = 0;
                }
            } else {
                Gfx8074 *g = D_800B8074;
                int m = D_800BEBBC;
                if (D_800BEBC4 < m) {
                    m = D_800BEBC4;
                }
                g->f6C = m + k;
                if (o[11] < g->f6C) {
                    func_80027040(o + 13, o + 9, &g->f64, sv);
                    s3 = sv[1];
                    s1 = func_800265A4(o + 9, &D_800B8074->f64);
                    s2 = (o[9] - D_800B8074->f64) >> 11;
                    s0 = s1 * 9715 / 100000 + (o[10] >> 11);
                } else {
                    s1 = func_800265A4(o + 9, &g->f64); s0 = 0; s2 = 0; s3 = 0;
                }
            }
            if (abs(o[15]) >= 0x4E3) {
                s0 = 0;
                s2 = 0;
            }
            a = abs(s3);
            if (a < 0x400) {
                v = 0x400 - a;
            } else {
                v = -a + 0x400;
            }
            D_800B8074->f5C = s0;
            D_800B8074->f60 = s1;
            D_800B8074->f58 = s2 * v >> 10;
        }
    }
}
