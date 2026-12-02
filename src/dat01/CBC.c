#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

#define AFC_R (((int *)&D_80182AF8)[1])
#define B00_R (((int *)&D_80182AF8)[2])

void __main(void) {
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/CBC", _start);

void func_80160D80(int a0, int a1)
{
    struct Pair { short x, y; };
    struct Quad { struct Pair p[2]; };
    struct T {
        int f0;
        short f4;
        short f6;
        int pad08;
        int pad0C;
        short f10;
        short f12;
        int pad14;
        int f18;
        int pad1C;
        int f20;
        int f24;
    };
    struct Frame {
        struct T s;
        struct Pair pts[2];
    } f;

    *(struct Quad *)&f.pts[0] = *(struct Quad *)D_80160000;

    CdMix(a0 == 0 ? (int)&f.pts[0] : (int)&f.pts[1]);

    f.s.f0 = 0x2C3;
    f.s.f4 = 0x3FFF;
    f.s.f6 = 0x3FFF;
    f.s.f10 = a1;
    f.s.f12 = a1;
    f.s.f18 = 1;

    SpuSetCommonAttr((Dev2A0 *)(&f.s));
}

void func_80160E14(void) {
    S80160E14 s;

    s.f0 = 0x2C3;
    s.f4 = 0;
    s.f6 = 0;
    s.f10 = 0;
    s.f12 = 0;
    s.f18 = 0;

    SpuSetCommonAttr((void *)&s);
}

void func_80160E50(void)
{
    D_80182AF8 = D_80182AF8 + 1;
    (void)D_80182AF8; /* FAKE(expr): discarded read; kept from the matched draft; purpose unknown */

    if (D_80182AF8 % 30 == 0) {
        if (D_80182AF8 >= D_80182B00) {
            if (D_8016F93C >= D_801EB6FC) {
                D_801EB6F4 = 1;
            }
        }
        D_8016F93C = D_801EB6FC;
    }

    if (D_80182AF8 - D_8016F940 >= D_80182AFC) {
        D_801EB6F4 = 1;
    }

    if (D_801EB6FC != 0 || D_80182AF8 >= 0xB5) {
        if (D_8016F940 == 0) {
            D_8016F940 = D_80182AF8 - 0x1E;
            if (D_8016F940 <= 0) {
                D_8016F940 = 1;
            }
        }
    }
}

void func_80160FAC(void)
{
    unsigned char *p;

    func_80161CA4((void *)0x80016804);
    func_80161F98();

    p = (unsigned char *)D_80016800;
    D_801EB708 = p;
    *(S60 *)(p + 0x78) = *(S60 *)p;
    D_801EB708 = D_801EB708 + 0x78;
}

void func_80161054(void)
{
    ResetCallback();
    while (CdInit() == 0)
        ;
    func_80163D94();
    ChangeClearPAD(0);
    func_8016E784();
    ResetGraph(3);
    SetDispMask(1);
    VSync(3);
    SetGraphDebug(0);
    func_80160FAC();
}

void func_801610C4(void) {
    DrawSync(0);
    VSyncCallback(0);
    SpuQuit();
    StopRCnt(0xF2000000);
    StopRCnt(0xF2000001);
    StopRCnt(0xF2000002);
    StopRCnt(0xF2000003);
    CdFlush();
    func_80163E98();
    ResetGraph(3);
    StopCallback();
}

void func_80161140(int flag)
{
    struct pair8 s0;
    struct pair8 s1;

    s0 = *(struct pair8 *)D_80160008;
    s1 = *(struct pair8 *)D_80160010;

    if (flag == 0) {
        MoveImage((RECT *)(&s0), s1.f0, s1.f1);
    } else {
        MoveImage((RECT *)(&s1), s0.f0, s0.f1);
    }

    DrawSync(0);
}

void func_801611E0(void) {
    int pad[6]; /* FAKE(pad): frame size */
    Ids4 ids;
    int x;
    unsigned int t;
    int y;
    int n;
    DISPENV env;
    unsigned int mode;
    int mask;
    int *e;
    int *q;
    int len;
    short vol;

    __main();
    ids = D_80160018;
    mask = 8;
    t = *(unsigned int *)(D_8016F938 + 0x8A4);
    mode = t < 4 ? t : 0;
    x = *(short *)(D_8016F938 + 0xAB8);
    if (x != 0) {
        D_801EB680 = x;
    } else {
        D_801EB680 = 0;
    }
    y = *(short *)(D_8016F938 + 0xABA);
    if (y != 0) {
        D_801EB684 = y;
    } else {
        D_801EB684 = 0;
    }
    if (mode - 2 < 2 && !(*(int *)(D_8016F938 + 0x4C) & 0x400)) {
        mask = 0x2F80;
    }
    D_80182AF8 = 0;
    D_801EB6FC = 0;
    func_80161054();
    vol = *(short *)(D_8016F938 + 0xABE);
    if (mode != 0 && vol < 0x4FFF) {
        vol = 0x4FFF;
    }
    func_80160D80(*(unsigned char *)(D_8016F938 + 0xAC4), vol);
    func_80161140(0);
    e = func_80161F48(1, ids.v[mode]);
    len = ((FileEnt *)e)->len;
    D_80182AFC = len * 6 / 15;
    q = e + 1;
    D_80182B00 = D_80182AFC - 600;
    n = len / 5;
    if (D_80182B00 < 600) {
        D_80182B00 = 600;
    }
    D_80182AFC = D_80182AFC - 6;
    VSyncCallback((int)func_80160E50);
    func_801614E0((int)q, n, mask);
    func_80160E14();
    SetDefDispEnv((short *)&env, 0, 0, 0x140, 0x1E0);
    env.screen.w = 0x100;
    env.screen.h = 0xF0;
    env.isinter = 1;
    env.isrgb24 = 0;
    env.screen.x = D_801EB680;
    env.screen.y = D_801EB684;
    VSync(0);
    PutDispEnv(&env);
    func_80161140(1);
    func_801610C4();
    *(int *)(D_801EB708 + 0x20) = 0x801FFFF0;
    *(int *)(D_801EB708 + 0x24) = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(D_801EB708, 1, 0);
}

void func_801614D8(int a) {
}

/* Plays a movie stream: sets up the decode environment for a 0x200 by 0xF0
   area at x 0x200, starts streaming, then decodes and shows frames,
   flipping between the two display halves, until the stream reports its
   frame number end or all of mask is set in D_801EB670 with some of it in
   D_801EB650; then stops the decoder, the ring buffer and the drive. */
void func_801614E0(int a, unsigned int end, short mask) {
    DISPENV env;
    char pad[0x5C]; /* FAKE(pad): frame size */
    int id;

    D_801EB6EC = end;
    func_801616EC((CBC_801616EC_t *)&D_80182B08, 0x200, 0, 0x200, 0xF0);
    func_80161754(a, (int)func_801617C4);
    func_80161938((int *)&D_80182B08);
    D_801EB6F4 = 0;
    for (;;) {
        DecDCTin((u32 *)D_80182B08.vlcbuf[D_80182B08.vlcid], 3);
        DecDCTout(D_80182B08.imgbuf[D_80182B08.imgid], D_80182B08.slice.w * D_80182B08.slice.h / 2);
        func_80161938((int *)&D_80182B08);
        ((void (*)(DecEnv *, int))func_80161B6C)(&D_80182B08, 0);
        if (D_801EB6F4 == 1) {
            break;
        }
        if ((D_801EB670[0] & mask) == mask && (D_801EB650[0] & mask)) {
            break;
        }
        VSync(0);
        func_8016403C();
        id = D_80182B08.rectid == 0;
        SetDefDispEnv((short *)(&env), 0x200, id * 240, 0x1E0, 0xF0);
        env.disp.w = env.disp.w * 2 / 3;
        env.isrgb24 = 1;
        env.screen.w = 0x100;
        env.screen.h = 0xF0;
        env.screen.x = D_801EB680;
        env.screen.y = D_801EB684;
        PutDispEnv(&env);
        SetDispMask(1);
    }
    DecDCToutCallback(0);
    StUnSetRing();
    CdControlB(9, 0, 0);
}

void func_801616EC(CBC_801616EC_t *p, int a1, int a2, int a3, int a4) {
    p->f0  = (int)D_80192B40;
    p->f4  = (int)D_801BAB40;
    p->fC  = (int)D_801E2B40;
    p->f8  = 0;
    p->f10 = (int)D_801E5840;
    p->f14 = 0;
    p->f18 = a1;
    p->f1A = a2;
    p->f20 = a3;
    p->f28 = 0;
    p->f2C = a1;
    p->f2E = a2;
    p->f30 = 0x18;
    p->f34 = 0;
    p->f22 = a4;
}

void func_80161754(int a, int b)
{
    DecDCTReset(0);
    DecDCToutCallback(b);
    StSetRing((int)D_80182B40, 0x20);
    StSetStream(1, 1, -1, 0, 0);
    func_80161C58(a);
}

/* MDEC output callback: services a pending stream interrupt, uploads the
   slice just decoded to VRAM from the image buffer it went to, and either
   starts the next slice into the other buffer or, past the end of the
   current rectangle, marks the frame done and switches to the other one. */
void func_801617C4(void) {
    RECT snap;
    int id;

    if (D_801EB66C != 0) {
        ((void (*)(void))StCdInterrupt)();
        D_801EB66C = 0;
    }
    id = D_80182B08.imgid;
    snap = D_80182B08.slice;
    D_80182B08.imgid = D_80182B08.imgid == 0;
    D_80182B08.slice.x += D_80182B08.slice.w;
    if (D_80182B08.slice.x < D_80182B08.rect[D_80182B08.rectid].x + D_80182B08.rect[D_80182B08.rectid].w) {
        DecDCTout(D_80182B08.imgbuf[D_80182B08.imgid], D_80182B08.slice.w * D_80182B08.slice.h / 2);
    } else {
        D_80182B08.isdone = 1;
        D_80182B08.rectid = D_80182B08.rectid == 0;
        D_80182B08.slice.x = D_80182B08.rect[D_80182B08.rectid].x;
        D_80182B08.slice.y = D_80182B08.rect[D_80182B08.rectid].y;
    }
    LoadImage(&snap, D_80182B08.imgbuf[id]);
}

int func_80161938(int *a0) {
    int s1;
    int s0;
    int t;

    s0 = 0x800000;
    for (;;) {
        s1 = func_801619D8((unsigned char *)a0);
        if (s1 != 0)
            break;
        if (D_801EB6F4 != 0)
            return 0;
        if (--s0 == 0)
            return 0;
    }
    t = !a0[2];
    a0[2] = t;
    DecDCTvlc(s1, a0[t]);
    StFreeRing((unsigned long *)s1);
    return 1;
}

int func_801619D8(unsigned char *s1)
{
    struct {
        int a;
        CBCResult *b;
        unsigned short rect[4];
    } loc;
    int i;
    int x, y, z, r;
    unsigned int u;

    for (i = 0x800000; i != 0; i--) {
        if (StGetNext((unsigned long **)(&loc.a), (unsigned long **)(&loc.b)) == 0)
            goto ready; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        if (D_801EB6F4 != 0)
            return 0;
    }
    return 0;

ready:
    if (loc.b->f8 >= D_801EB6EC)
        D_801EB6F4 = 1;
    D_801EB6FC = loc.b->f8;
    if (D_8016F944 != loc.b->f16 || D_8016F948 != loc.b->f18) {
        int f16, f18, px, py, py2;

        loc.rect[0] = 0x200;
        loc.rect[1] = 0;
        loc.rect[2] = 0x1E0;
        loc.rect[3] = 0x1E0;
        ClearImage((RECT *)(loc.rect), 0, 0, 0);

        f16 = loc.b->f16;
        f18 = loc.b->f18;
        px = (0x140 - f16) / 2 + 0x200;
        D_8016F944 = f16;
        py = (0xF0 - f18) / 2;
        py2 = py + 0xF0;
        D_8016F948 = f18;

        *(short *)(s1 + 0x18) = px;
        *(short *)(s1 + 0x1A) = py;
        *(short *)(s1 + 0x20) = px;
        *(short *)(s1 + 0x22) = py2;
        *(short *)(s1 + 0x2C) = px;
        *(short *)(s1 + 0x2E) = py;
    }

    x = D_8016F944;
    r = loc.a;
    u = x * 3;
    y = (u + (u >> 31)) >> 1;
    z = *(unsigned short *)&D_8016F948;
    *(short *)(s1 + 0x24) = y;
    *(short *)(s1 + 0x1C) = y;
    *(short *)(s1 + 0x26) = z;
    *(short *)(s1 + 0x1E) = z;
    *(short *)(s1 + 0x32) = z;
    return r;
}

/* Waits for the vertical-blank flag, with a timeout, then swaps the display buffer. */
void func_80161B6C(Flip161B6C *self)
{
    volatile int timeout;

    timeout = 0x800000;

    if (self->done == 0) {
        do {
            if (D_801EB6F4 == 0) {
                timeout = timeout - 1;
                if (timeout != 0)
                    continue;
            }

            if (D_801EB6F4 == 0)
                printf(D_80160028);

            self->done = 1;
            self->cur = !self->cur;
            self->x = self->area[self->cur].x;
            self->y = self->area[self->cur].y;
        } while (self->done == 0);
    }

    self->done = 0;
}

void func_80161C58(int a0) {
    while (1) {
        if (CdControl(2, (unsigned char *)a0, 0) && CdRead2(0x1C0))
            break;
    }
}
