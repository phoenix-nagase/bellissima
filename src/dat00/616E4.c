#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void func_800796E4(int a, int b, int c, int d, int e, int f) {
    D_800B83AC = 7;
    if (D_800B7D54 == a) D_800B83AC = 0;
    func_80080428(D_800AE958[a], 0x20, d);
    if (b == c) {
        D_800B83AC = 0;
        func_80080428(e, 0x80, d);
        D_800B83AC = 7;
        func_80080428(f, 0xDC, d);
    } else {
        D_800B83AC = 7;
        func_80080428(e, 0x80, d);
        D_800B83AC = 0;
        func_80080428(f, 0xDC, d);
    }
}

void func_800797C4(void) {
    int j;
    int i;
    for (j = 0; j < 2; j++) {
        D_800B8460[j] = (POLY_F4 *)func_8006452C(0xF0);
        for (i = 0; i < 10; i++) {
            SetPolyF4(D_800B8460[j] + i);
        }
    }
}

#define OT(i) (*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + (i))

/* Passes row a0's entry of D_800AE958 to func_80080428 at (0x20, a2) and
   adds five flat quads to this frame's list: a box a1 wide from x 0x80 with
   a slanted top face, a second box from there to x 0xFF with its top face,
   and an end face. The greens are brighter when a0 is D_800B7D54, which
   also clears D_800B83AC. Row 7 uses the second five quads of the pool. */
void func_80079848(int a0, int a1, int a2)
{
    int idx, x, y, x2, y2, w2, w;
    POLY_F4 *p;

    D_800B83AC = 7;
    idx = (a0 == 7) ? 5 : 0;
    x = 0x80;
    y = a2 + 8;
    w = a1;
    x2 = x + w;
    y2 = y;
    w2 = 0x7F - w;
    if (D_800B7D54 == a0)
        D_800B83AC = 0;
    func_80080428(D_800AE958[a0], 0x20, a2);
    p = D_800B8460[D_800B7E14] + idx;

    setXYWH(p, x, y2, w, 8);
    p->tag.r0 = 0;
    if (D_800B7D54 == a0)
        p->tag.g0 = 0xA0;
    else
        p->tag.g0 = 0x60;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x;
    p->y0 = y;
    p->x1 = x + w;
    p->y1 = y;
    p->x2 = x + 4;
    p->y2 = y - 4;
    p->x3 = x + w + 4;
    p->y3 = y - 4;
    p->tag.r0 = 0;
    if (D_800B7D54 == a0)
        p->tag.g0 = 0xE0;
    else
        p->tag.g0 = 0xA0;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    setXYWH(p, x2, y2, w2, 8);
    p->tag.r0 = 0;
    if (D_800B7D54 == a0)
        p->tag.g0 = 0x30;
    else
        p->tag.g0 = 0x20;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x2;
    p->y0 = y2;
    p->x1 = x2 + w2;
    p->y1 = y2;
    p->x2 = x2 + 4;
    p->y2 = y2 - 4;
    p->x3 = x2 + w2 + 4;
    p->y3 = y2 - 4;
    p->tag.r0 = 0;
    if (D_800B7D54 == a0)
        p->tag.g0 = 0x50;
    else
        p->tag.g0 = 0x40;
    p->tag.b0 = 0;
    addPrim(OT(0), p);
    p++;

    p->x0 = x2 + w2;
    p->y0 = y2;
    p->x1 = x2 + w2 + 4;
    p->y1 = y2 - 4;
    p->x2 = x2 + w2;
    p->y2 = y2 + 8;
    p->x3 = x2 + w2 + 4;
    p->y3 = y2 + 4;
    if (w2 == 0) {
        p->tag.r0 = 0;
        if (D_800B7D54 == a0)
            p->tag.g0 = 0xA0;
        else
            p->tag.g0 = 0x80;
        p->tag.b0 = 0;
    } else {
        p->tag.r0 = 0;
        if (D_800B7D54 == a0)
            p->tag.g0 = 0x40;
        else
            p->tag.g0 = 0x30;
        p->tag.b0 = 0;
    }
    addPrim(OT(0), p);
}

void func_80079C78(void) { D_800B8084 = -1; }

/* Reads the four direction bits of D_800B81E4 into the two shorts at
   0x204 and 0x206 of D_800B8670 (each held in a range), then adds to this
   frame's lists the four arrow triangles around (160, 240), lit for the
   directions moved and dimmed at a limit, and a grid of tiles every 32
   pixels across and 64 down. */
void func_80079C88(void)
{
    unsigned char m = 0;
    int i;
    POLY_F3 *p;
    int cx, cy;
    POLY_G4 *g;
    TILE *t;

    if (D_800B854C == 1) {
        D_800B854C = 0;
        func_80079C78();
    }
    if (D_800B8078 & 0x8F0) {
        if (func_8006903C() != -1)
            func_80068DD4(2, 0, 0);
        func_80062984(2, 0x54, 0x54);
        D_800B8304 = 2;
    }
    if ((unsigned char)D_800B8304 == 3)
        D_800B7C6C = 0;
    if ((D_800B81E4 & 0x1000000) && *(short *)((char *)D_800B8670 + 0x204) < 0x20) {
        *(short *)((char *)D_800B8670 + 0x204) += 1;
        m |= 1;
    } else if ((D_800B81E4 & 0x800000) && *(short *)((char *)D_800B8670 + 0x204) >= -0xB) {
        *(short *)((char *)D_800B8670 + 0x204) -= 1;
        m |= 2;
    }
    if ((D_800B81E4 & 0x400000) && *(short *)((char *)D_800B8670 + 0x206) < 0x20) {
        *(short *)((char *)D_800B8670 + 0x206) += 1;
        m |= 4;
    } else if ((D_800B81E4 & 0x200000) && *(short *)((char *)D_800B8670 + 0x206) > 0) {
        *(short *)((char *)D_800B8670 + 0x206) -= 1;
        m |= 8;
    }
    if (m)
        func_80062984(0, 0x54, 0x54);

    addPrim(OT(2), D_800B7E90[D_800B7E14] + 0x18);
    addPrim(OT(2), D_800B7E90[D_800B7E14]);
    for (i = 0; i < 4; i++) {
        cx = 0xA0;
        cy = 0xF0;
        p = D_800B85D8[D_800B7E14] + i;
        if ((m >> i) & 1) {
            p->tag.r0 = 0xC4;
            p->tag.g0 = 0;
        } else {
            p->tag.r0 = 0;
            p->tag.g0 = 0xC4;
        }
        p->tag.b0 = 0;
        if (i == 0) {
            p->x0 = cx + 24; p->y0 = cy;
            p->x1 = cx + 10; p->y1 = cy + 16;
            p->x2 = cx + 10; p->y2 = cy - 16;
            if (*(short *)((char *)D_800B8670 + 0x204) == 0x20) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 1) {
            p->x0 = cx - 24; p->y0 = cy;
            p->x1 = cx - 10; p->y1 = cy - 16;
            p->x2 = cx - 10; p->y2 = cy + 16;
            if (*(short *)((char *)D_800B8670 + 0x204) == -0xC) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 2) {
            p->x0 = cx; p->y0 = cy + 48;
            p->x1 = cx - 8; p->y1 = cy + 20;
            p->x2 = cx + 8; p->y2 = cy + 20;
            if (*(short *)((char *)D_800B8670 + 0x206) == 0x20) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        } else if (i == 3) {
            p->x0 = cx; p->y0 = cy - 48;
            p->x1 = cx + 8; p->y1 = cy - 20;
            p->x2 = cx - 8; p->y2 = cy - 20;
            if (*(short *)((char *)D_800B8670 + 0x206) == 0) {
                p->tag.r0 = 0; p->tag.g0 = 0x40; p->tag.b0 = 0;
            }
        }
        addPrim(OT(0), p);
        g = D_800B80F8[D_800B7E14] + i;
        addPrim(OT(1), g);
    }
    for (i = 0x1F; i < 0x140; i += 0x20) {
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->x0 = i;
        t->y0 = 2;
        t->w = 2;
        t->h = 0x1DE;
        t->tag.r0 = 0; t->tag.g0 = 0x60; t->tag.b0 = 0;
        t->tag.code &= ~2;
        addPrim(OT(1), t);
        D_800B83EC++;
    }
    for (i = 0x2E; i < 0x1E0; i += 0x40) {
        t = D_800B8680[D_800B7E14] + D_800B83EC;
        t->y0 = i;
        t->x0 = 0;
        t->w = 0x140;
        t->h = 4;
        t->tag.r0 = 0; t->tag.g0 = 0x60; t->tag.b0 = 0;
        t->tag.code &= ~2;
        addPrim(OT(1), t);
        D_800B83EC++;
    }
    D_800B83A8 = 1;
    D_800B83AC = 0;
    D_800B80CC = 1;
    func_8007A2DC();
}

void func_8007A2DC(void) { unsigned char *p = (unsigned char *)D_800B8670; D_800BC258[0] = *(unsigned short *)(p + 0x204); D_800BC25A[0] = *(unsigned short *)(p + 0x206); D_800BC270[0] = *(unsigned short *)(p + 0x204); D_800BC272[0] = *(unsigned short *)(p + 0x206); }

void func_8007A31C(int pad) {
    InitCARD(pad);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    EnterCriticalSection();
    D_800B8238 = OpenEvent(0xF4000001, 0x0004, 0x2000, 0);
    D_800B824C = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    D_800B8250 = OpenEvent(0xF4000001, 0x0100, 0x2000, 0);
    D_800B825C = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    D_800B83B8 = OpenEvent(0xF0000011, 0x0004, 0x2000, 0);
    D_800B83C0 = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    D_800B83C4 = OpenEvent(0xF0000011, 0x0100, 0x2000, 0);
    D_800B83C8 = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    ExitCriticalSection();
    EnableEvent(D_800B8238);
    EnableEvent(D_800B824C);
    EnableEvent(D_800B8250);
    EnableEvent(D_800B825C);
    EnableEvent(D_800B83B8);
    EnableEvent(D_800B83C0);
    EnableEvent(D_800B83C4);
    EnableEvent(D_800B83C8);
}

void func_8007A4A4(void) {
    EnterCriticalSection();
    CloseEvent(D_800B8238);
    CloseEvent(D_800B824C);
    CloseEvent(D_800B8250);
    CloseEvent(D_800B825C);
    CloseEvent(D_800B83B8);
    CloseEvent(D_800B83C0);
    CloseEvent(D_800B83C4);
    CloseEvent(D_800B83C8);
    ExitCriticalSection();
    StopCARD();
}

int func_8007A534(void) {
    for (;;) {
        if (TestEvent(D_800B8238) == 1) {
            return 1;
        }
        if (TestEvent(D_800B824C) == 1) {
            return 2;
        }
        if (TestEvent(D_800B8250) == 1) {
            return 3;
        }
        if (TestEvent(D_800B825C) == 1) {
            return 4;
        }
    }
}

int func_8007A5A8(void) {
    if (TestEvent(D_800B8238) == 1) {
        return 1;
    }
    if (TestEvent(D_800B824C) == 1) {
        return 2;
    }
    if (TestEvent(D_800B8250) == 1) {
        return 3;
    }
    return TestEvent(D_800B825C) == 1 ? 4 : 0;
}

void func_8007A61C(void) { TestEvent(D_800B8238); TestEvent(D_800B824C); TestEvent(D_800B8250); TestEvent(D_800B825C); }

int func_8007A664(void) {
    for (;;) {
        if (TestEvent(D_800B83B8) == 1) {
            return 1;
        }
        if (TestEvent(D_800B83C0) == 1) {
            return 2;
        }
        if (TestEvent(D_800B83C4) == 1) {
            return 3;
        }
        if (TestEvent(D_800B83C8) == 1) {
            return 4;
        }
    }
}

void func_8007A6D8(void) { TestEvent(D_800B83B8); TestEvent(D_800B83C0); TestEvent(D_800B83C4); TestEvent(D_800B83C8); }
