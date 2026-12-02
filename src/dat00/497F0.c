#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Finds or claims a cache slot for id a0 in the D_800B8228 table (loading it through the scratchpad-selected loader when new) and adds a sprite for it to the list in a1_. */
void func_800617F0(int a0, u8 *a1_) {
    int *a1 = (int *)a1_;
    unsigned char *pr;
    int *arr;
    void (*fn)(u8 *, int);
    int i;
    int v;
    int x, y, z, w;

    pr = (unsigned char *)(*(int *)(D_800B7FF8 + 0x14) + D_800B85A8);
    arr = *(int **)(*(int *)(D_800B8228 + 0x14) + 0x14);

    fn = func_800646DC;
    if (*(int *)0x1F800020 == 0xC)
        fn = func_800648FC;

    for (i = 0; i < 0x100; i++) {
        v = arr[i + 5];
        if (a0 == (v & 0xFFFF)) {
            arr[i + 5] = v | 0x40000000;
            pr[0xC] = (i >> 2) * *(int *)0x1F800020;
            w = i;
            pr[0xD] = (w & 3) * *(int *)0x1F800048;
            break;
        }
    }

    if (i == 0x100) {
        i = 0;
        for (; i < 0x100; i++) {
            if (arr[i + 5] == 0) {
                fn((u8 *)(arr[261] + i * arr[262]), a0);
                arr[i + 5] = a0 | 0xC0000000;
                pr[0xC] = (i >> 2) * *(int *)0x1F800020;
                pr[0xD] = (i & 3) * *(int *)0x1F800048;
                break;
            }
        }

        if (i == 0x100) {
            i = 0;
            for (; i < 0x100; i++) {
                if (!(arr[i + 5] & 0x40000000)) {
                    fn((u8 *)(arr[261] + i * arr[262]), a0);
                    arr[i + 5] = a0 | 0xC0000000;
                    pr[0xC] = (i >> 2) * *(int *)0x1F800020;
                    pr[0xD] = (i & 3) * *(int *)0x1F800048;
                    break;
                }
            }
        }
    }

    if (i < 0x100) {
        x = *(int *)0x1F800000;
        y = *(int *)0x1F800004;
        z = *(int *)0x1F800020;
        *(short *)(pr + 8) = x;
        *(short *)(pr + 0xA) = y;
        w = *(int *)0x1F800048;
        *(short *)(pr + 0xE) = *(int *)0x1F80001C + *(int *)0x1F800010;
        *(short *)(pr + 0x12) = z;
        *(short *)(pr + 0x10) = w;
        if (a1[0] == 0) {
            a1[0] = 1;
            a1[6] = (int)pr;
        }
        *(int *)pr = 0x04000000;
        *(int *)(pr + 4) = 0x64808080;
        if (arr[3] != 0)
            pr[0xC] = pr[0xC] + arr[3];
        if (arr[4] != 0)
            pr[0xD] = pr[0xD] + arr[4];
        *(unsigned int *)pr = (*(unsigned int *)pr & 0xFF000000) | (a1[4] & 0xFFFFFF);
        a1[4] = (a1[4] & 0xFF000000) | ((unsigned int)pr & 0xFFFFFF);
        D_800B85A8 = D_800B85A8 + 0x14;
        *(int *)0x1F800000 = *(int *)0x1F800000 + *(int *)0x1F800048;
    }
}

/* Text output, one two-byte character: codes 0x829F.. and 0x8340.. pick a
   glyph cell (when the font record's field 0x10 is set), then a sprite at the
   scratchpad cursor is added to the list in ot and the cursor x advances. */
void func_80061B30(unsigned id, u8 *ot)
{
    int *base;
    int *ptr;
    int cond;
    SPRT *p;
    unsigned k;

    base = *(int **)(D_800B7FF8 + 0x14);
    ptr = *(int **)(D_800B8228 + 0x14);
    cond = *(int *)((char *)ptr + 0x10);
    p = (SPRT *)((u8 *)base + D_800B85A8);

    if (cond != 0) {
        k = id - 0x829F;
        if (k < 0x53) {
            id = k * *(unsigned *)0x1F800048;
            p->u0 = *(int *)0x1F800040 + id;
            p->v0 = *(int *)0x1F800044 + (id >> 8) * *(int *)0x1F800020;
        } else {
            k = id - 0x8340;
            if (k < 0x55) {
                if (id <= 0x837E)
                    id = *(unsigned *)0x1F800048 * k;
                else
                    id = (id - 0x8341) * *(unsigned *)0x1F800048;
                p->u0 = *(int *)0x1F800040 + id;
                p->v0 = *(int *)0x1F800044 + (id >> 8) * *(int *)0x1F800020 + 0x60;
            }
        }
    }

    p->x0 = *(int *)0x1F800000;
    p->y0 = *(int *)0x1F800004;
    p->w = *(int *)0x1F800048;
    p->h = *(int *)0x1F800020;
    p->clut = *(int *)0x1F80001C + *(int *)0x1F800010;

    if (*(int *)ot == 0) {
        *(int *)ot = 1;
        *(int *)(ot + 0x18) = (int)p;
    }

    *(int *)&p->tag.r0 = 0x64808080;
    /* FAKE(expr): volatile: the original reloads the tag word for addPrim */
    *(volatile int *)p = 0x04000000;
    addPrim(ot + 0x10, p);

    D_800B85A8 = D_800B85A8 + 0x14;
    *(int *)0x1F800000 = *(int *)0x1F800000 + *(int *)0x1F800048;
}

/* Text output, one character: codes 0x21..0x7E add a sprite for the glyph
   (cell from the code, position from the scratchpad cursor) to the list in
   arg and advance the cursor x; 10 moves the cursor to the next line; any
   other code only advances x. */
void func_80061D14(int id, u8 *arg)
{
    char *p;
    int a, b, c, d, e, f;
    Node80061ED0 *node;

    if ((unsigned int)(id - 0x21) < 0x5E) {
        id = (id - 0x21) * *(int *)0x1F800034;

        p = (char *)(*(int *)(D_800B7FF8 + 0x14) + D_800B85A8);

        p[0xC] = *(int *)0x1F80002C + id % *(int *)0x1F800028;
        p[0xD] = *(int *)0x1F800030 +
                 (id / *(int *)0x1F800028) * *(int *)0x1F800020;

        a = *(int *)0x1F800000;
        b = *(int *)0x1F800004;
        *(short *)(p + 0x8) = a;
        *(short *)(p + 0xA) = b;

        c = *(int *)0x1F800034;
        ((SPRT *)p)->w = c;
        d = *(int *)0x1F800010;
        f = *(int *)0x1F800020;
        e = *(int *)0x1F80001C + d;
        *(short *)(p + 0xE) = e;
        *(short *)(p + 0x12) = f;

        node = (Node80061ED0 *)arg;
        if (node->f0 == 0) {
            node->f0 = 1;
            node->f18 = (int)p;
        }
        *(int *)&((SPRT *)p)->tag.r0 = 0x64808080;
        /* FAKE(expr): volatile: the original reloads the tag word for addPrim */
        *(volatile int *)p = 0x04000000;
        addPrim(&node->f10, p);
        D_800B85A8 = D_800B85A8 + 0x14;
        *(int *)0x1F800000 =
            *(int *)0x1F800000 + *(int *)0x1F800034;
    } else if (id == 10) {
        *(int *)0x1F800000 = *(int *)0x1F800008;
        *(int *)0x1F800004 =
            *(int *)0x1F800004 + *(int *)0x1F800020;
    } else {
        *(int *)0x1F800000 =
            *(int *)0x1F800000 + *(int *)0x1F800034;
    }
}

/* Builds one SPRT for character code a0 from the scratchpad state: the
 * Shift-JIS hiragana (0x829F..) and katakana (0x8340.., skipping 0x837F)
 * ranges pick the texture cell; the sprite is linked into the D_800B8008
 * node list and the x position at 0x1F800000 advances. Other codes only
 * advance x. */
void func_80061ED0(int a0, unsigned int a1)
{
    unsigned int x;
    unsigned int y;
    int flag;
    SPRT *p;
    Node80061ED0 *node0;
    int k;
    Node80061ED0 *node;
    int *q;

    a1 = a0;

    x = a1 - 0x829F;
    if (x < 0x53) {
        flag = 1;
        a1 = x * *(int *)0x1F800048;
        p = (SPRT *)(*(int *)((char *)D_800B7FF8 + 0x14) + D_800B85A8);
        p->u0 = *(int *)0x1F800040 + a1;
        p->v0 = *(int *)0x1F800044 + (a1 >> 8) * *(int *)0x1F800020 + 0x40;
    } else {
        y = a1 - 0x8340;
        if (y < 0x54) {
            p = (SPRT *)(*(int *)((char *)D_800B7FF8 + 0x14) + D_800B85A8);
            flag = 1;
            if (a1 <= 0x837E)
                a1 = y * *(int *)0x1F800048;
            else
                a1 = (a1 - 0x8341) * *(int *)0x1F800048;
            p->u0 = *(int *)0x1F800040 + a1;
            p->v0 = *(int *)0x1F800044 + (a1 >> 8) * *(int *)0x1F800020 + 0xA0;
        } else {
            q = (int *)0x1F800000;
            *q = *q + *(int *)0x1F800048;
            return;
        }
    }

    if (flag != 1)
        return;

    k = *(int *)0x1F800038;
    node0 = *(Node80061ED0 **)(D_800B8008 + D_800B7E14 * 4 + 0x180);

    p->x0 = *(int *)0x1F800000;
    p->y0 = *(int *)0x1F800004;
    p->w = *(int *)0x1F800048;
    p->h = *(int *)0x1F800020;

    p->clut = *(int *)0x1F80001C + *(int *)0x1F800010;

    node = node0 + k;


    if (node->f0 == 0) {
        node->f0 = flag;
        node->f18 = (int)p;
    }

    *(int *)&p->tag.r0 = 0x64808080;
    /* FAKE(expr): volatile: the original reloads the tag word for addPrim */
    *(volatile int *)p = 0x04000000;
    addPrim(&node->f10, p);


    D_800B85A8 = D_800B85A8 + 0x14;
    *(int *)0x1F800000 = *(int *)0x1F800000 + *(int *)0x1F800048;
}

/* Queues the SPRT for character code id (0x21..0x7E) from the
   scratchpad text state into the node list at D_800B8008 and advances the
   cursor x; 10 moves the cursor to the next line; any other code only
   advances x. */
void func_80062118(int id)
{
    char *p;
    int a, b, c, d, e, f, n;
    Node80061ED0 *node;
    Node80061ED0 *base;

    if ((unsigned int)(id - 0x21) < 0x5E) {
        id = (id - 0x21) * *(int *)0x1F800034;

        n = *(int *)0x1F800038;
        base = *(Node80061ED0 **)(D_800B8008 + D_800B7E14 * 4 + 0x180);
        p = (char *)(*(int *)(D_800B7FF8 + 0x14) + D_800B85A8);

        p[0xC] = *(int *)0x1F80002C + id;
        p[0xD] = *(int *)0x1F800030 + (id >> 8) * *(int *)0x1F800020;

        a = *(int *)0x1F800000;
        b = *(int *)0x1F800004;
        *(short *)(p + 0x8) = a;
        *(short *)(p + 0xA) = b;

        c = *(int *)0x1F800034;
        ((SPRT *)p)->w = c;
        d = *(int *)0x1F800010;
        f = *(int *)0x1F800020;
        e = *(int *)0x1F80001C + d;
        *(short *)(p + 0xE) = e;
        node = base + n;
        *(short *)(p + 0x12) = f;

        if (node->f0 == 0) {
            node->f0 = 1;
            node->f18 = (int)p;
        }
        *(int *)&((SPRT *)p)->tag.r0 = 0x64808080;
        /* FAKE(expr): volatile: the original reloads the tag word for addPrim */
        *(volatile int *)p = 0x04000000;
        addPrim(&node->f10, p);
        D_800B85A8 = D_800B85A8 + 0x14;
        *(int *)0x1F800000 =
            *(int *)0x1F800000 + *(int *)0x1F800034;
    } else if (id == 10) {
        *(int *)0x1F800000 = *(int *)0x1F800008;
        *(int *)0x1F800004 =
            *(int *)0x1F800004 + *(int *)0x1F800020;
    } else {
        *(int *)0x1F800000 =
            *(int *)0x1F800000 + *(int *)0x1F800034;
    }
}

/* Draws a string as one SPRT per character above 0x20 (0x0A starts a new
 * line), linking each into the current list node; leaves the pen position
 * in the scratchpad. */
void func_800622D0(unsigned char *str, int x, int y)
{
    int i;
    int cur;
    int x0;
    int c;
    int base;
    int k;
    int w;
    int h;
    int v1c;
    int step;
    Node80061ED0 *node;
    SPRT *p;

    cur = x;
    x0 = cur;
    c = *str;
    base = D_800B7E14 * 4 + D_800B8008;
    k = *(int *)0x1F800024;
    step = *(int *)0x1F800034;
    node = *(Node80061ED0 **)(base + 0x180) + k;
    v1c = *(int *)0x1F80001C;
    w = v1c + *(int *)0x1F800010;

    if (c == 0)
        goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    i = 0;
    do {
        if (c >= 0x21) {
            c = (c - 0x21) * step;
            p = (SPRT *)(*(int *)(D_800B7FF8 + 0x14) + D_800B85A8);
            p->u0 = *(int *)0x1F80002C + c;
            p->v0 = *(int *)0x1F800030 + (c >> 8) * *(int *)0x1F800020;
            p->x0 = cur;
            p->y0 = y;
            p->w = step;
            h = *(int *)0x1F800020;
            p->clut = w;
            p->h = h;
            if (node->f0 == 0) {
                node->f0 = 1;
                node->f18 = (int)p;
            }
            /* FAKE(expr): volatile: the original reloads the tag word for addPrim */
            *(volatile int *)p = 0x04000000;
            *(int *)&p->tag.r0 = 0x64808080;
            addPrim(&node->f10, p);
            D_800B85A8 = D_800B85A8 + 0x14;
            cur += step;
        } else {
            cur += step;
            if (c == 0x0A) {
                cur = x0;
                y += *(int *)0x1F800020;
            }
        }
        i++;
        c = str[i];
    } while (c != 0);

done:
    *(int *)0x1F800000 = cur;
    *(int *)0x1F800004 = y;
}

/* Draws a string at the position (a1, a2) stored in the scratchpad: a lead byte
   0x80-0x9F starts a two-byte character handled by func_80061B30 or
   func_800617F0, every other byte goes to func_80061D14. Ends with $v0
   unset, as in retail. */
int func_80062460(u8 *str, int a1, int a2) {
    u8 *s0;
    u8 *s2 = 0;
    u8 *s1 = 0;
    u8 *s3;
    u8 *base;
    int a3;
    int idx;
    u8 c;

    idx = *(int *)0x1F800024;
    base = (u8 *)(*(int *)(D_800B8008 + D_800B7E14 * 4 + 0x180));
    a3 = *(int *)(D_800B8228 + 0x14);
    s3 = base + idx * 28;

    if (*(int *)(a3 + 0x10) != 0)
        s2 = base + *(int *)0x1F800038 * 28;

    s0 = str;

    if (*(int *)(a3 + 0x14) != 0)
        s1 = base + *(int *)(*(int *)(a3 + 0x14) + 8) * 28;

    *(int *)0x1F800000 = a1;
    *(int *)0x1F800004 = a2;

    while ((c = *s0) != 0) {
        if ((u8)(c + 0x80) < 0x20) {
            int code = (c << 8) | s0[1];
            if (s2 != 0 && (u32)(code + 0xFFFF7D61) < 0xF8)
                func_80061B30(code, s2);
            else if (s1 != 0)
                func_800617F0(code, s1);
            s0++;
        } else {
            func_80061D14(c, s3);
        }
        s0++;
    }
}

/* Resets the device block, rebuilds the 0xFF-entry slot table and clears the 24 channel records. */
void func_800625C4(void) {
    int c;
    int i;
    unsigned char *p;
    func_80062664(0);
    func_800627C0(0x1010, (int)D_800BC0F0[0], 0x687C0);
    c = 0x7F;
    for (i = 0xFE, p = D_800BC6EE; i >= 0; i--, p--) {
        *p = c;
    }
    for (i = 0; i < 24; i++) {
        D_800BF640[i].a = 0xFF;
        D_800BF640[i].b = 0;
        D_800BF640[i].c = 0;
        D_800BF640[i].d = 0;
    }
}

/* Fills in the device block D_800BC2A0 for mode a (1 uses D_800B8200) and submits it. */
void func_80062664(int a) {
    D_800BC2A0.w0 = 0x2C3;
    D_800BC2A0.x = 0x3FFF;
    D_800BC2A0.y = 0x3FFF;
    if (a == 1) {
        int v = D_800B8200;
        D_800BC2A0.c = a;
        D_800BC2A0.a = v;
        D_800BC2A0.b = v;
    } else if (a == 0) {
        D_800BC2A0.a = 0;
        D_800BC2A0.b = 0;
        D_800BC2A0.c = 0;
    }
    SpuSetCommonAttr(&D_800BC2A0);
}

void func_800626F8(int a) {
    D_800BC2A0.w0 = 0x2C0;
    if (a == 0) {
        D_800BC2A0.a = 0;
        D_800BC2A0.b = 0;
        D_800BC2A0.c = 0;
    } else {
        int v = D_800B8200;
        D_800BC2A0.c = 1;
        D_800BC2A0.a = v;
        D_800BC2A0.b = v;
    }
    SpuSetCommonAttr(&D_800BC2A0);
}

void func_80062770(int a, int b) { SpuSetTransferStartAddr(0x697D0); func_800A9944(a, b); SpuIsTransferCompleted(1); }

void func_800627C0(int a, int b, int c) { SpuSetTransferStartAddr(a); func_800A9944(b, c); SpuIsTransferCompleted(1); }

void func_80062808(void)
{
    unsigned char buf[24];
    unsigned char *p;
    unsigned char c;
    int mask;
    int i;
    int off;
    int one;

    mask = 0;

    if (D_800B84D4 == 1) {
        if (D_800BC2A4[0] != 0x7FF) {
            ((int *)D_800BC2A4)[-1] = 3;
            D_800BC2A4[0] = 0x7FF;
            D_800BC2A4[1] = 0x7FF;
            SpuSetCommonAttr((Dev2A0 *)((char *)D_800BC2A4 - 4));
        }
    } else {
        if (D_800BC2A4[0] != 0x3FFF) {
            ((int *)D_800BC2A4)[-1] = 3;
            D_800BC2A4[0] = 0x3FFF;
            D_800BC2A4[1] = 0x3FFF;
            SpuSetCommonAttr((Dev2A0 *)((char *)D_800BC2A4 - 4));
        }
    }

    SpuGetAllKeysStatus((u8 *)((int)buf));

    i = 0;
    one = 1;
    off = 0;

    for (; i < 24; i++) {
        p = D_800BF642 + off;
        c = buf[i];

        if (c == one) {
            p[0] = 0x10;
        } else if (c == 2) {
            mask |= one << i;
            func_80062D80(i);
        } else if (c == 0) {
            D_800BF643[off] = 0;
            p[0] = 0;
        } else {
            if (p[0] == 0) {
                mask |= one << i;
                func_80062D80(i);
            }
            if (p[0] != 0) {
                p[0] = p[0] - 1;
            }
        }

        off += 4;
    }

    SpuSetKey(0, mask);
}

/* Starts sound a on a free voice with left/right volumes b and c scaled by
   D_800B7F18 (a of 0x74/0x75 becomes 0x70/0x71 when the word at
   D_800B71A8 + 0x30 is 0xE or 0x19); returns the voice or -1 when none is free. */
int func_80062984(int a, int b, int c)
{
    int v;
    short *s2;
    int s3;
    SpuVoiceAttr attr;

    v = *(int *)(D_800B71A8 + 0x30);
    if (v == 0xE || v == 0x19) {
        if (a == 0x74)
            a = 0x70;
        if (a == 0x75)
            a = 0x71;
    }
    s2 = (short *)(D_800AC628 + (a << 4));
    s3 = func_80062B98(a);
    if (s3 == 0x7F)
        return -1;
    func_80062B38(a, s3);
    attr.voice = 1 << s3;
    attr.mask = 0x600E3;
    if (D_800B8554 == 0) {
        attr.volume.left = (b * D_800B7F18) >> 7;
        attr.volume.right = (c * D_800B7F18) >> 7;
    } else {
        b = ((b + c) * D_800B7F18) >> 8;
        attr.volume.left = b;
        attr.volume.right = b;
    }
    attr.note = s2[4];
    attr.sample_note = s2[5];
    attr.addr = *(int *)s2;
    attr.adsr1 = s2[6];
    attr.adsr2 = s2[7];
    SpuSetKeyOnWithAttr(&attr);
    return s3;
}

int func_80062AF8(int a, int b, int c, int d) {
    func_80062984(a, b, c);
    return func_80062D2C(a, d & 0xFFFF);
}

void func_80062B38(int a, int b) {
    int v;
    D_800BC5F0[a] = b;
    D_800BF640[b].a = a;
    v = D_800AC62C[a * 4];
    D_800BF640[b].c = 0x10;
    D_800BF640[b].d = 1;
    D_800BF640[b].b = v;
}

int func_80062B98(int a) {
    int i;
    unsigned v = D_800AC62C[a * 4];
    if (v >= 16) {
        for (i = 0; i < 24; i++) {
            if (v == D_800BF640[i].b) {
                SpuSetKey(0, 1 << i);
                return i;
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (a == D_800BF640[i].a) {
            SpuSetKey(0, 1 << i);
            return i;
        }
    }
    for (i = 0; i < 24; i++) {
        if (D_800BF640[i].d == 0) return i;
    }
    return 0x7F;
}

/* Sets the volume of the voice playing sound a: left b and right c scaled by
   D_800B7F18, or their mean when D_800B8554 is set; -1 when a has no voice. */
int func_80062C84(int a, int b, int c)
{
    int s;
    SpuVoiceAttr attr;

    s = D_800BC5F0[a];
    if (s == 0x7F)
        return -1;
    attr.voice = 1 << s;
    attr.mask = 3;
    if (D_800B8554 == 0) {
        attr.volume.left = (b * D_800B7F18) >> 7;
        attr.volume.right = (c * D_800B7F18) >> 7;
    } else {
        b = ((b + c) * D_800B7F18) >> 8;
        attr.volume.left = b;
        attr.volume.right = b;
    }
    SpuSetVoiceAttr(&attr);
}

int func_80062D2C(int a, int b) { int t[16]; int s = D_800BC5F0[a]; int r; if (s == 0x7F) r = -1; else { t[0] = 1 << s; t[1] = 0x20; *(short *)((char *)t + 0x16) = b; r = SpuSetVoiceAttr(t); } return r; }

void func_80062D80(int i) { int v = D_800BF640[i].a; D_800BF640[i].a = 0xFF; D_800BC5F0[v] = 0x7F; D_800BF640[i].b = 0; D_800BF640[i].c = 0; }

void func_80062DD0(int a) { int s = D_800BC5F0[a]; if (s != 0x7F) { func_80062D80(s); SpuSetKey(0, 1 << s); } }

/* Marks every sound as having no voice, resets the 24 voices and keys them
   all off. */
void func_80062E20(void)
{
    int i;
    unsigned char *p;
    unsigned char none;

    none = 0x7F;
    for (i = 0xFE, p = &D_800BC5F0[0xFE]; i >= 0; i--)
        *p-- = none;
    for (i = 0; i < 24; i++)
        func_80062D80(i);
    SpuSetKey(0, 0xFFFFFF);
}

void func_80062E88(void) {
    int i;
    for (i = 0; i < 0x18; i++) {
        if (D_800BF640[i].b >= 0x10) {
            func_80062D80(i);
            SpuSetKey(0, 1 << i);
        }
    }
}

/* A wrapper that adds nothing but a frame: calls SpuQuit. */
void func_80062F04(void) {
    SpuQuit();
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   argument reaches SpuStart untouched, in the same register. */
void func_80062F24(int pad) {
    SpuStart(pad);
}

int func_80062F44(int a) { return a; }

int func_80062F4C(int a) { return a; }

/* Resets the 0xFF channel slots to unused, clears the 24 table entries, then drains func_8006903C. */
void func_80062F54(void) {
    int c = 0x7F;
    int i;
    unsigned char *p;
    for (i = 0xFE, p = D_800BC6EE; i >= 0; i--, p--) {
        *p = c;
    }
    for (i = 0; i < 0x18; i++) {
        func_80062D80(i);
    }
    SpuSetKey(0, 0xFFFFFF);
    func_80068DD4(2, 0, 0);
    while (func_8006903C() != -1) {
        VSync(0);
    }
}

void func_80062FF0(void) { func_8006303C(); func_800630A4(); func_800639CC(); func_80063228(); func_8006361C(); D_800B8188 = D_800B7F28; }

void func_8006303C(void) {
    ResetCallback();
    while (CdInit() == 0) {
    }
    func_800A326C();
    func_800A95F8();
    ResetGraph(0);
    func_8005EDB4();
    func_8007AC68(1);
    SetGraphDebug(0);
    VSync(3);
}

void func_800630A4(void) { D_800B7F28 = 0; D_800B8188 = 0; D_800B82F4 = 0; D_800B82F0 = 0; D_800B82E4 = 0; D_800B82DC = 0; D_800B82D0 = 0; D_800B82C4 = 0; D_800B81C0 = 0; func_8005F294(); func_80076E80(); func_800704F8(); }

/* Loads a 1 MB block with func_8006452C, points D_800BC0F0, D_800BC0F4 and
   D_800BC0F8 at the three sections its header gives, calls func_800625C4,
   passes each entry of the F4 and F8 offset lists to func_80064F0C, and
   takes the unused part of the block back from D_800B7F28. The F4 store is
   written as the second word of D_800BC0F0 (retail does not share its
   address with the read after the call). */
void func_800630F8(void)
{
    int *h;
    int size;
    int n;
    int i;
    u32 *p;
    u32 *q;
    u32 *r;
    int total = 0x100000;

    h = (int *)func_8006452C(total);
    size = h[2];
    D_800BC0F0[0] = (char *)(size + (int)h);
    ((u32 **)D_800BC0F0)[1] = (u32 *)(h[3] + (int)h);
    D_800BC0F8[0] = (u32 *)(h[4] + (int)h);
    func_800625C4();
    q = *D_800BC0F4;
    n = *q;
    p = q + 1;
    for (i = 0; i < n; i++, p++) {
        func_80064F0C((int *)(*p + (int)*D_800BC0F4));
    }
    n = *D_800BC0F8[0];
    r = D_800BC0F8[0] + 1;
    for (i = 0; i < n; i++, r++) {
        func_80064F0C((int *)(*r + (int)D_800BC0F8[0]));
    }
    D_800B7F28 -= total - size;
}

void func_80063228(void) {
    Ent24 *p, *q;
    D_800B8108 = func_8006452C(0x260);
    D_800B8110 = (Ent24 *)func_8006452C(0x60);
    func_80063300();
    func_80063498();
    q = D_800B8110;
    p = q;
    D_800B815C = 0;
    q->a = 4; q->b = 8; q->c = 6; q->d = D_800B82A4; q->e = 0; q->f = 0;
    q++;
    q->a = 6; q->b = 0xC; q->c = 0xC; q->d = D_800B82A4 + 0x1C; q->e = 0; q->f = D_800B8224 + 0x41C;
    p[2].a = 8; p[2].b = 0x10; p[2].c = 8; p[2].d = D_800B82A4 + 0x38; p[2].e = 0; p[2].f = 0;
    p[3].a = 8; p[3].b = 0x10; p[3].c = 0x10; p[3].d = D_800B82A4 + 0x54; p[3].e = 0; p[3].f = D_800B8224;
}

void func_80063300(void)
{
    int *p;

    p = (int *)func_8006452C(0x70);
    D_800B82A4 = (int)p;
    p[0] = 4;
    p[1] = 6;
    p[2] = 0x100;
    p[3] = 0;
    p[4] = 0;

    ((int *)D_800B82A4)[5] =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    ((int *)D_800B82A4)[6] = GetClut(0, 0x1E0) & 0xFFFF;

    ((int *)D_800B82A4)[7] = 6;
    ((int *)D_800B82A4)[8] = 0xC;
    ((int *)D_800B82A4)[9] = 0xFC;
    ((int *)D_800B82A4)[10] = 0;
    ((int *)D_800B82A4)[11] = 0xC;
    ((int *)D_800B82A4)[12] =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    ((int *)D_800B82A4)[13] = GetClut(0, 0x1E0) & 0xFFFF;

    ((int *)D_800B82A4)[14] = 8;
    ((int *)D_800B82A4)[15] = 8;
    ((int *)D_800B82A4)[16] = 0x100;
    ((int *)D_800B82A4)[17] = 0;
    ((int *)D_800B82A4)[18] = 0x30;
    ((int *)D_800B82A4)[19] =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    ((int *)D_800B82A4)[20] = GetClut(0, 0x1E0) & 0xFFFF;

    ((int *)D_800B82A4)[22] = 0x10;
    ((int *)D_800B82A4)[21] = 8;
    ((int *)D_800B82A4)[23] = 0x100;
    ((int *)D_800B82A4)[24] = 0;
    ((int *)D_800B82A4)[25] = 0x50;
    ((int *)D_800B82A4)[26] =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    ((int *)D_800B82A4)[27] = GetClut(0, 0x1E0) & 0xFFFF;
}

void func_80063498(void) {
    Room18 *p;
    Room18 *q;
    int r;
    int i;

    p = (Room18 *)func_8006452C(0x838);
    D_800B8224 = (int)p;
    p->h = 0x10;
    p->w = 0x10;
    r = GetTPage(0, 0, 0x140, 0x100);
    p->x = (r & 0xFFFF) - 0x15;
    p->c = 0;
    p->d = 0xA0;
    for (i = 0xFF; i >= 0; i--) {
        p->arr[i] = 0;
    }
    p->e = func_8006452C(((p->w * p->h) / 2) << 8);
    p->f = (p->w * p->h) / 2;

    q = (Room18 *)D_800B8224;
    p = q + 1;
    q[1].h = 0xC;
    q[1].w = 0xC;
    r = GetTPage(0, 0, 0x140, 0x100);
    q[1].x = (r & 0xFFFF) - 0x15;
    q[1].c = 0x90;
    q[1].d = 0xA0;
    for (i = 0xFF; i >= 0; i--) {
        p->arr[i] = 0;
    }
    p->e = func_8006452C(((p->w * p->h) / 2) << 8);
    p->f = (p->w * p->h) / 2;
}

/* Sets up the root-counter event, the two sprite primitives at D_800BC578 and the default colour and light matrices. */
void func_8006361C(void)
{
    struct S6361C *p;
    int i;

    EnterCriticalSection();
    D_800B81D8 = OpenEvent(0xF2000001, 2, 0x2000, 0);
    EnableEvent(D_800B81D8);
    SetRCnt(0xF2000001, 0x7FFF, 0x1000);
    ExitCriticalSection();
    for (i = 0; i < 2; i++) {
        p = (struct S6361C *)D_800BC578 + i;
        p->f0 = 0x4000000;
        p->f4 = 0x64808080;
        p->f8 = 0xA0;
        p->fA = 0x78;
        p->fC = 0;
        p->fD = 0xE0;
        p->f10 = 8;
        p->f12 = 8;
        p->fE = 0x7841;
    }
    D_800B7F04 = 0;
    D_800B7EF8 = 0;
    D_800B7E24 = 0x100;
    D_800B7E20 = 0x100;
    D_800B7C60 = 0;
    D_800B7C5C = 0;
    SetBackColor(0x40, 0x40, 0x40);
    D_800BCEA8[0] = 0x44C;
    D_800BCEA8[3] = 0x44C;
    D_800BCEA8[6] = 0x44C;
    D_800BCEA8[1] = 0;
    D_800BCEA8[4] = 0;
    D_800BCEA8[7] = 0;
    D_800BCEA8[2] = 0;
    D_800BCEA8[5] = 0;
    D_800BCEA8[8] = 0;
    SetColorMatrix(D_800BCEA8);
    D_800BCE68[0] = 0x1000;
    D_800BCE68[1] = -0x1000;
    D_800BCE68[2] = 0x1000;
    D_800BCE68[3] = 0;
    D_800BCE68[4] = -0x1000;
    D_800BCE68[5] = 0;
    D_800BCE68[6] = 0;
    D_800BCE68[7] = 0x1000;
    D_800BCE68[8] = 0;
    SetLightMatrix(D_800BCE68);
}

/* Resets this unit's state: clears its tables and sets its globals to
   their starting values. */
void func_800637BC(void)
{
    int i;
    int one;
    int *p;
    int *t;
    int *s;
    int *q;

    i = 0xFF;
    p = (int *)D_800B8224;
    D_800B84BC = 0;
    D_800B85A8 = 0;
    D_800B815C = 0;
    D_800B8234 = 2;

    t = (int *)((char *)p + 0x3FC);
    do {
        t[5] = 0;
        i--;
        t--;
    } while (i >= 0);

    p[2] = (unsigned short)GetTPage(0, 0, 0x140, 0x100) - 0x15;
    p[3] = 0x70;
    p[4] = 0xA0;

    i = 0xFF;
    s = (int *)((char *)D_800B8224 + 0x41C);
    q = (int *)((char *)D_800B8224 + 0x818);
    do {
        q[5] = 0;
        i--;
        q--;
    } while (i >= 0);

    i = 0x100;
    s[2] = (unsigned short)GetTPage(0, 0, 0x140, 0x100) - 0x15;
    s[4] = 0xA0;

    D_800B7FF8 = (int)D_800BC250;
    one = 1;
    s[3] = 0;
    D_800B7F04 = 0;
    D_800B7EF8 = 0;
    D_800B7E24 = i;
    D_800B7E20 = i;
    D_800B7C60 = 0;
    D_800B7C5C = 0;
    D_800B7C8C = 0;
    D_800B8420 = 0;
    D_800B8774 = 0;
    D_800B851C = 0;
    D_800B8598 = 0;
    D_800B7E14 = 0;
    D_800B82D4 = 0;
    D_800B8360 = one;
    D_800B8544 = -1;
    D_800B7D38 = 0;
    D_800B84D4 = 0;
    D_800B7F88 = 0;
    D_800B7DA4 = 0;
    D_800B7F78 = 0;
    D_800B7D90 = 0;
    D_800B7F7C = 0;
    D_800B7D94 = 0;
    D_800B7F74 = 0;
    D_800B7D84 = 0;
    D_800B7D00 = 0;
    D_800B7CEC = 0;
    D_800B7CF0 = 0;
    D_800B7CE0 = 0;
    D_800B7CE4 = 0;
    D_800B8448 = 5;
    D_800B7CDC = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    D_800B8624 = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;
    D_800B8484 = one;
    D_800B856C = one;
    D_800B8184 = 0;

    SetDefDispEnv((DISPENV *)D_800BC6F0, 0, 0, 0x140, 0xF0);

    D_800B7E7C = 0;
    D_800B8348 = 0;
    D_800B833C = 0;

    {
        char *r;
        r = func_8006452C(0x64);
        i = 0x18;
        q = (int *)(r + 0x60);
        D_800B82C0 = (int)r;
        do {
            *q = 0;
            i--;
            q--;
        } while (i >= 0);
    }

    D_800B8770 = 0;
    D_800B8764 = 0;
    func_800665E0();

    D_800B8278 = 0;
    D_800B8078 = 0;
    D_800B84C0 = 0;
    D_800B84FC = 0;
    D_800B7C88 = 0;
    D_800B85F0 = 0;
}

void func_800639CC(void) { func_80067DA8((int *)0x80016804); func_8006809C(); D_800B81AC = D_80016800[0]; }

/* Stops drawing, callbacks, sound, CD and pads, and resets the GPU. */
void func_80063A08(void)
{
    DrawSync(0);
    VSyncCallback(0);
    func_80062F04();
    CdFlush();
    func_8007A4A4();
    func_8005EEAC();
    ResetGraph(3);
    StopCallback();
}
