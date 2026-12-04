#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "psyq/libgpu.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* As in src/dat00/libgpu.c. */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/* Declared here, not in the header: this unit's callers treat it as returning
   int (no mask on the result), while its definition in libcd.c returns
   unsigned short. The original units declared it differently. */
extern int SetIntrMask(int arg);

/* Binary to BCD, as in src/libgpu.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)

#define BCD(x) (((x) >> 4) * 10 + ((x) & 0xF))

extern int (*GPU_printf)(); /* defined below, with the rest of sys.c's data */

/* Uploads a w-wide image (w in pixels, converted to 16-bit words by the colour
   depth tp) to (x, y) and returns the texture-page id for tp, abr, x, y. */
unsigned short LoadTPage(unsigned int *pix, int tp, int abr, int x, int y, int w, int h) {
    RECT rect;
    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, (int) pix);
    return GetTPage(tp, abr, x, y);
}

/* Uploads a 256x1 row of data to the frame buffer at (x, y) and returns the
   colour-lookup-table id for that position. */
unsigned short LoadClut(int a, int x, int y) {
    RECT r;
    r.x = x;
    r.y = y;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, a);
    return GetClut(x, y);
}

/* As LoadClut, for a row of 16. */
unsigned short LoadClut2(int a, int x, int y) {
    RECT r;
    r.x = x;
    r.y = y;
    r.w = 0x10;
    r.h = 1;
    LoadImage(&r, a);
    return GetClut(x, y);
}

/* Fills a drawing environment for the frame-buffer area (x, y, w, h): offset at its
   origin, dither on, clear colour black, dfe set when h fits the display. */
DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h) {
    int v = GetVideoMode();
    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    env->dtd = 1;
    env->clip.h = h;
    if (v) {
        env->dfe = h < 0x121;
    } else {
        env->dfe = h < 0x101;
    }
    env->ofs[0] = x;
    env->ofs[1] = y;
    if (GetGraphType() != 1) {
        GetGraphType();
    }
    env->tpage = 10;
    env->isbg = 0;
    return env;
}


/* Fills in a 0x14-byte record: three halfwords and a fourth at 6, the rest
   cleared. Returns the record. */
short *SetDefDispEnv(short *p, short a, short b, short c, int d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    ((char *)p)[0x11] = 0;
    ((char *)p)[0x10] = 0;
    ((char *)p)[0x13] = 0;
    ((char *)p)[0x12] = 0;
    p[3] = d;
    return p;
}

/* Texture-page attribute for a page at (x, y) with colour mode tp and
   semi-transparency abr, in the layout of the GPU type in use. */
unsigned short GetTPage(int tp, int abr, int x, int y)
{
    return (GetGraphType() == 1 || GetGraphType() == 2)
        ? (((tp & 3) << 9) | ((abr & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3FF) >> 6))
        : (((tp & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2));
}

/* Packs a colour-lookup-table id from a frame buffer position: the y
   coordinate in the upper bits, x in units of 16 in the lower six. */
int GetClut(int x, int y) {
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}

void DumpTPage(unsigned short tpage)
{
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        GPU_printf("tpage: (%d,%d,%d,%d)\n",
                   (tpage >> 9) & 3,
                   (tpage >> 7) & 3,
                   (tpage << 6) & 0x7C0,
                   (tpage << 3) & 0x300);
    } else {
        GPU_printf("tpage: (%d,%d,%d,%d)\n",
                   (tpage >> 7) & 3,
                   (tpage >> 5) & 3,
                   (tpage << 6) & 0x7C0,
                   ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

void DumpClut(int value) {
    GPU_printf(&"clut: (%d,%d)\n", (value & 0x3F) * 0x10,
               (unsigned int) (value & 0xFFFF) >> 6);
}

/* The link field of a packet tag holds only the low 24 bits of an address;
   these three recover, test and set it. */
int NextPrim(int *tag) {
    return (*tag & 0xFFFFFF) | 0x80000000;
}

int IsEndPrim(int *tag) {
    return (*tag & 0xFFFFFF) == 0xFFFFFF;
}

/* AddPrim: link a packet in at the head of an ordering-table entry. */
void AddPrim(P_TAG *ot, P_TAG *p) {
    addPrim(ot, p);
}

/* AddPrims: link the chain p0..p1 in at the head of an ordering-table entry. */
void AddPrims(P_TAG *ot, P_TAG *p0, P_TAG *p1) {
    setaddr(p1, getaddr(ot));
    setaddr(ot, p0);
}

void CatPrim(int *tag, int address) {
    *tag = (*tag & 0xFF000000) | (address & 0xFFFFFF);
}

void TermPrim(int *p) {
    *p |= 0xFFFFFF;
}

void SetSemiTrans(void *p, int flag) {
    if (flag)
        ((P_TAG *)p)->code |= 2;
    else
        ((P_TAG *)p)->code &= ~2;
}

void SetShadeTex(void *p, int flag) {
    if (flag)
        ((P_TAG *)p)->code |= 1;
    else
        ((P_TAG *)p)->code &= ~1;
}

void SetPolyF3(POLY_F3 *p) {
    setlen(p, 4);
    setcode(p, 0x20);
}

void SetPolyFT3(POLY_FT3 *p) {
    setlen(p, 7);
    setcode(p, 0x24);
}

void SetPolyG3(POLY_G3 *p) {
    setlen(p, 6);
    setcode(p, 0x30);
}

void SetPolyGT3(POLY_GT3 *p) {
    setlen(p, 9);
    setcode(p, 0x34);
}

void SetPolyF4(POLY_F4 *p) {
    setlen(p, 5);
    setcode(p, 0x28);
}

void SetPolyFT4(POLY_FT4 *p) {
    setlen(p, 9);
    setcode(p, 0x2C);
}

void SetPolyG4(POLY_G4 *p) {
    setlen(p, 8);
    setcode(p, 0x38);
}

void SetPolyGT4(POLY_GT4 *p) {
    setlen(p, 12);
    setcode(p, 0x3C);
}

void SetSprt8(SPRT_8 *p) {
    setlen(p, 3);
    setcode(p, 0x74);
}

void SetSprt16(SPRT_16 *p) {
    setlen(p, 3);
    setcode(p, 0x7C);
}

void SetSprt(SPRT *p) {
    setlen(p, 4);
    setcode(p, 0x64);
}

void SetTile1(TILE_1 *p) {
    setlen(p, 2);
    setcode(p, 0x68);
}

void SetTile8(TILE_8 *p) {
    setlen(p, 2);
    setcode(p, 0x70);
}

void SetTile16(TILE_16 *p) {
    setlen(p, 2);
    setcode(p, 0x78);
}

void SetTile(TILE *p) {
    setlen(p, 3);
    setcode(p, 0x60);
}

void SetLineF2(LINE_F2 *p) {
    setlen(p, 3);
    setcode(p, 0x40);
}

void SetLineG2(LINE_G2 *p) {
    setlen(p, 4);
    setcode(p, 0x50);
}

void SetLineF3(LINE_F3 *p) {
    setlen(p, 5);
    setcode(p, 0x48);
    p->pad = GPU_POLYLINE_END;
}

void SetLineG3(LINE_G3 *p) {
    setlen(p, 7);
    setcode(p, 0x58);
    p->pad = GPU_POLYLINE_END;
}

void SetLineF4(LINE_F4 *p) {
    setlen(p, 6);
    setcode(p, 0x4C);
    p->pad = GPU_POLYLINE_END;
}

void SetLineG4(LINE_G4 *p) {
    setlen(p, 9);
    setcode(p, 0x5C);
    p->pad = GPU_POLYLINE_END;
}

/* Builds a one-word drawing-mode packet: texture page tpage, dithering dtd
   and drawing to the displayed area dfe. */
void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage)
{
    ((unsigned char *)p)[3] = 1;
    p->code[0] = (GetGraphType() == 1 || GetGraphType() == 2)
        ? (0xE1000000 | (dtd ? 0x800 : 0) | (dfe ? 0x1000 : 0) | (tpage & 0x27FF))
        : (0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF));
}

/* SetDrawMove: builds the packet that copies rect to (x, y). */
void SetDrawMove(DR_MOVE *p, RECT *rect, int x, int y) {
    int len = 5;
    if (rect->w == 0 || rect->h == 0)
        len = 0;
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    setlen(p, len);
    p->code[2] = *(unsigned int *)&rect->x;
    p->code[3] = (y << 16) | (x & 0xFFFF);
    p->code[4] = *(unsigned int *)&rect->w;
}

/* Builds a transfer packet for the rectangle q: a header word, the rectangle,
   and an end tag after the data words (none when the data is too large). */
void SetDrawLoad(int *p, short *q) {
    int *e;
    int n = q[2] * q[3];
    int w = (n + 1) / 2;
    int cnt = w + 4;
    if ((unsigned) w >= 13) cnt = 0;
    ((char *) p)[3] = cnt;
    p[1] = 0xA0000000;
    p[2] = *(int *) q;
    p[3] = *(int *) (q + 2);
    e = p + cnt;
    *e = 0x1000000;
}

/* Adds the length of packet b to packet a if the total stays within 16;
   returns 0 on success (b's link is cleared), -1 otherwise. */
int MargePrim(unsigned char *a, unsigned char *b) {
    int n = a[3] + b[3] + 1;
    int r;
    if (n < 17) {
        a[3] = n;
        *(int *) b = 0;
        r = 0;
    } else {
        r = -1;
    }
    return r;
}

void DumpDrawEnv(DRAWENV *p)
{
    u16 v;

    GPU_printf("clip (%3d,%3d)-(%d,%d)\n", p->clip.x, p->clip.y, p->clip.w, p->clip.h);
    GPU_printf("ofs  (%3d,%3d)\n", p->ofs[0], p->ofs[1]);
    GPU_printf("tw   (%d,%d)-(%d,%d)\n", p->tw.x, p->tw.y, p->tw.w, p->tw.h);
    GPU_printf("dtd   %d\n", p->dtd);
    GPU_printf("dfe   %d\n", p->dfe);

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        v = p->tpage;
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (v >> 9) & 3, (v >> 7) & 3,
                   (v << 6) & 0x7C0, (v << 3) & 0x300);
    } else {
        v = p->tpage;
        GPU_printf("tpage: (%d,%d,%d,%d)\n", (v >> 7) & 3, (v >> 5) & 3,
                   (v << 6) & 0x7C0,
                   ((v << 4) & 0x100) + ((v >> 2) & 0x200));
    }
}

void DumpDispEnv(DISPENV *p) {
    GPU_printf("disp   (%3d,%3d)-(%d,%d)\n", p->disp.x, p->disp.y, p->disp.w, p->disp.h);
    GPU_printf("screen (%3d,%3d)-(%d,%d)\n", p->screen.x, p->screen.y, p->screen.w, p->screen.h);
    GPU_printf("isinter %d\n", p->isinter);
    GPU_printf("isrgb24 %d\n", p->isrgb24);
}

/* libgpu's .data, 0x80180B48-0x80180CB0: sys.c's, defined where its
   version string falls among the literals of the functions around it. */
void _addque(int (*)(), unsigned long *, int);
int _clr(RECT *, unsigned long);
void _ctl(unsigned int);
int _cwb(unsigned int *, int);
int _drs(RectXY *, unsigned int *);
int _dws(RECT *, unsigned long *);
unsigned char _getctl(int);
int _status(void);
int _sync(int);
GpuDriver gpu_driver_tbl = {
    "$Id: sys.c,v 1.129 1996/12/25 03:36:20 noda Exp $",
    {
        (int (*)())_addque, (int (*)())_addque2, (int (*)())_clr, (int (*)())_ctl,
        (int (*)())_cwb, (int (*)())_cwc, (int (*)())_drs, (int (*)())_dws,
        (int (*)())_exeque, (int (*)())_getctl, (int (*)())_otc, (int (*)())_param,
        (int (*)())_reset, (int (*)())_status, (int (*)())_sync,
    },
};
GpuDriver *gpu_driver_ptr = &gpu_driver_tbl;
int (*GPU_printf)() = (int (*)())printf;
unsigned char gpu_env_type = 0;
unsigned char D_80180B91 = 0;
unsigned char D_80180B92 = 0;
unsigned char D_80180B93 = 0;
short gpu_env_w = 0;
short D_80180B96 = 0;
volatile int gpu_env_drawsync_pending = 0;
int gpu_env_drawsync_cb = 0;
unsigned char gpu_env_drawenv[92] = { 0 };
volatile DISPENV gpu_env_dispenv = { 0 };
int gpu_fb_w_tbl[5] = { 0x400, 0x400, 0x400, 0x400, 0x400 };
int gpu_fb_h_tbl[7] = { 0x200, 0x400, 0x400, 0x200, 0x400, 0x04FFFFFF, 0x80000000 };
int gpu_move_packet_args[1] = { 0 };
unsigned int gpu_move_packet_dst = 0;
unsigned int gpu_move_packet_size = 0;
char gpu_ot_end_prim[20] = {
    -1, -1, -1, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
volatile unsigned int *gpu_gp0_reg = (volatile unsigned int *)0x1F801810;
volatile unsigned int *gpu_gp1_reg = (volatile unsigned int *)0x1F801814;
volatile unsigned int *gpu_dma_madr_reg = (volatile unsigned int *)0x1F8010A0;
volatile unsigned int *gpu_dma_bcr_reg = (volatile unsigned int *)0x1F8010A4;
volatile unsigned int *gpu_dma_chcr_reg = (volatile unsigned int *)0x1F8010A8;
volatile unsigned int *gpu_otc_madr_reg = (volatile unsigned int *)0x1F8010E0;
volatile unsigned int *gpu_otc_bcr_reg = (volatile unsigned int *)0x1F8010E4;
volatile unsigned int *gpu_otc_chcr_reg = (volatile unsigned int *)0x1F8010E8;
volatile unsigned int *gpu_dma_dpcr_reg = (volatile unsigned int *)0x1F8010F0;
volatile int gpu_last_func[1] = { 0 };
volatile int gpu_last_param = 0;
volatile int gpu_last_cbdata = 0;
unsigned int D_80180C90 = 0; /* no symbol: nothing refers to these bytes */
volatile int _qin = 0;
volatile int _qout = 0;
int gpu_addque_intr_mask = 0;
int gpu_exeque_intr_mask = 0;
int gpu_reset_intr_mask = 0;
int gpu_alarm_vsync = 0;
int gpu_alarm_count = 0;

/* Resets the drawing system. Modes 0, 3 and 5 reinitialise the GPU and the
   library's state (0 and 3 print the library's banner first); any other mode
   only resets the drawing queue. */
int ResetGraph(int mode)
{
    unsigned char *p;
    int v;
    int i;

    switch (mode & 7) {
    case 0:
    case 3:
        printf("ResetGraph:jtb=%08x,env=%08x\n", &gpu_driver_tbl, &gpu_env_type);
    case 5:
        p = &gpu_env_type;
        memset(p, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned int)gpu_driver_ptr & 0xFFFFFF);
        v = _reset(mode);
        *p = v;
        i = (v & 0xFF) << 2;
        D_80180B91 = 1;
        gpu_env_w = *(int *)((char *)gpu_fb_w_tbl + i);
        D_80180B96 = *(int *)((char *)gpu_fb_h_tbl + i);
        memset(p + 0x10, -1, 0x5C);
        memset(p + 0x6C, -1, 0x14);
        return *p;
    default:
        if (D_80180B92 >= 2)
            GPU_printf("ResetGraph(%d)...\n", mode);
        return gpu_driver_ptr->call[12](1);
    }
}

int SetGraphReverse(int arg) {
    unsigned char *p;
    int old;
    int r;

    p = &D_80180B93;
    old = *p;

    if (D_80180B92 >= 2) {
        GPU_printf("SetGraphReverse(%d)...\n", arg);
    }

    *p = arg;

    r = gpu_driver_ptr->call[9](8);
    if (*p) {
        r |= 0x8000080;
    } else {
        r |= 0x8000000;
    }
    gpu_driver_ptr->call[3](r);

    if (gpu_env_type == 2) {
        gpu_driver_ptr->call[3](D_80180B93 ? 0x20000501 : 0x20000504);
    }

    return old;
}

int SetGraphDebug(int arg0) {
    unsigned char *p;
    int old;

    p = &D_80180B92;
    old = *p;
    *p = arg0;
    if ((arg0 & 0xFF) != 0) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", arg0 & 0xFF, gpu_env_type, D_80180B93);
    }
    return old;
}

int SetGraphQueue(int que)
{
    unsigned char *p = &D_80180B91;
    int old = *p;

    if (D_80180B92 >= 2)
    {
        GPU_printf("SetGrapQue(%d)...\n", que);
    }

    if (que != *p)
    {
        gpu_driver_ptr->call[12](1);
        *p = que;
        DMACallback(2, 0);
    }

    return old;
}

int GetGraphType(void) {
    return gpu_env_type;
}

unsigned char GetGraphDebug(void) {
    return D_80180B92;
}

int DrawSyncCallback(int arg)
{
    int old;

    if (D_80180B92 >= 2) {
        GPU_printf("DrawSyncCallback(%08x)...\n", arg);
    }

    old = gpu_env_drawsync_cb;
    gpu_env_drawsync_cb = arg;
    return old;
}

void SetDispMask(int mask) {
    unsigned char *p = &D_80180B92;
    unsigned char *q;
    int v;
    GpuDriver *g;

    if (p[0] >= 2) {
        GPU_printf("SetDispMask(%d)...\n", mask);
    }
    q = p + 0x6A;
    if (mask == 0) {
        memset(q, -1, 0x14);
    }

    v = 0x03000001;
    g = gpu_driver_ptr;
    if (mask != 0) {
        v = 0x03000000;
    }
    g->call[3](v);
}

void DrawSync(int arg) {
    if (D_80180B92 >= 2) {
        GPU_printf("DrawSync(%d)...\n", arg);
    }
    gpu_driver_ptr->call[14](arg);
}

void checkRECT(const char *name, RECT *r)
{
    switch (D_80180B92) {
    case 1:
        if (r->w > gpu_env_w ||
            r->w + r->x > gpu_env_w ||
            r->y > D_80180B96 ||
            r->y + r->h > D_80180B96 ||
            r->w <= 0 ||
            r->x < 0 ||
            r->y < 0 ||
            r->h <= 0) {
            GPU_printf("%s:bad RECT", name);
            GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf("%s:", name);
        GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        break;
    }
}

/* Fills a rectangle of the frame buffer with a colour, through the GPU driver. */
int ClearImage(RECT *r, u8 a1, u8 a2, u8 a3)
{
    checkRECT("ClearImage", r);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], r, 8,
        (a3 << 16) | (a2 << 8) | a1);
}

/* Fills a frame-buffer rectangle with a colour, as ClearImage but with the
   command's top bit set. */
int ClearImage2(int a0, u8 a1, u8 a2, u8 a3)
{
    checkRECT("ClearImage", (RECT *)a0);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], a0, 8,
        0x80000000 | (a3 << 16) | (a2 << 8) | a1);
}

void LoadImage(RECT *r, int a)
{
    GpuDriver *d;

    checkRECT("LoadImage", r);
    d = gpu_driver_ptr;
    d->call[1](d->call[7], r, 8, a);
}

void StoreImage(int a0, int a1)
{
    GpuDriver *drv;

    checkRECT("StoreImage", (RECT *)a0);
    drv = gpu_driver_ptr;
    drv->call[1](drv->call[6], a0, 8, a1);
}

/* Copies a frame-buffer rectangle to (x, y); returns -1 for an empty one.
   The move packet's last three words are gpu_move_packet_args[0..2]. */
int MoveImage(RECT *rect, int x, int y)
{
    checkRECT("MoveImage", rect);
    if (rect->w == 0 || rect->h == 0)
        return -1;
    gpu_move_packet_args[0] = ((int *)rect)[0];
    gpu_move_packet_args[1] = (y << 16) | (x & 0xFFFF);
    gpu_move_packet_args[2] = ((int *)rect)[1];
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], gpu_move_packet_args - 2, 0x14, 0);
}

/* Links an ordering table front to back and terminates it. */
u32 *ClearOTag(u32 *ot, int n)
{
    if (D_80180B92 >= 2)
        GPU_printf("ClearOTag(%08x,%d)...\n", ot, n);

    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

u32 *ClearOTagR(u32 *ot, int n)
{
    if (D_80180B92 >= 2)
    {
        GPU_printf("ClearOTagR(%08x,%d)...\n", ot, n);
    }
    gpu_driver_ptr->call[10](ot, n);
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

void DrawPrim(DR_MODE *p) {
    int n = ((P_TAG *)p)->len;
    gpu_driver_ptr->call[14](0);
    gpu_driver_ptr->call[4](p->code, n);
}

void DrawOTag(int a0) {
    if (D_80180B92 >= 2) {
        GPU_printf("DrawOTag(%08x)...\n", a0);
    }
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], a0, 0, 0);
}

DrawEnvLocal *PutDrawEnv(DrawEnvLocal *env)
{
    unsigned char *base;

    base = &D_80180B92;
    if (base[0] >= 2)
        GPU_printf("PutDrawEnv(%08x)...\n", env);
    SetDrawEnv2(&env->tag, (DRAWENV *)env);
    env->tag |= 0xFFFFFF;
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], &env->tag, 0x40, 0);
    *(DrawEnvLocal *)(base + 0xE) = *env;
    return env;
}

void DrawOTagEnv(u32 ot, DRAWENV *env)
{
    u8 *base;
    u8 *dr;
    AlignedDrawEnv *d;
    AlignedDrawEnv *s;

    base = (u8 *)&D_80180B92;
    if (base[0] >= 2)
        GPU_printf("DrawOTagEnv(%08x,&08x)...\n", ot, env);

    dr = (u8 *)env + 0x1C;
    SetDrawEnv2((u32 *)dr, (DRAWENV *)env);

    ((u32 *)env)[7] = (((u32 *)env)[7] & 0xFF000000) | (ot & 0xFFFFFF);

    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], dr, 0x40, 0);

    s = (AlignedDrawEnv *)env;
    d = (AlignedDrawEnv *)(base + 0xE);
    *d = *s;
}

int GetDrawEnv(int arg) {
    memcpy((char *) arg, (char *) &gpu_env_drawenv, 0x5C);
    return arg;
}

/* Psy-Q PutDispEnv: programs the display start, the screen range (when it
   changed) and the display mode (when it changed) from env, then keeps env
   as the current display environment. */
DISPENV *PutDispEnv(DISPENV *env)
{
    int flags;
    int x;
    int y;
    int x2;
    int y2;
    int h;
    int t;

    flags = 0x8000000;

    if (D_80180B92 >= 2)
        GPU_printf("PutDispEnv(%08x)...\n", env);

    gpu_driver_ptr->call[3](((unsigned)(gpu_env_type - 1) < 2 ?
        ((env->disp.y & 0xFFF) << 12) | (get_dx((DRAWENV *)env) & 0xFFF) :
        ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF)) | 0x05000000);

    if (gpu_env_dispenv.screen.x != env->screen.x ||
        gpu_env_dispenv.screen.y != env->screen.y ||
        gpu_env_dispenv.screen.w != env->screen.w ||
        gpu_env_dispenv.screen.h != env->screen.h) {

        env->pad0 = GetVideoMode();
        x = env->screen.x * 10 + 0x260;
        y = env->screen.y + (env->pad0 ? 0x13 : 0x10);
        x2 = x + (env->screen.w ? env->screen.w * 10 : 0xA00);
        y2 = y + (env->screen.h ? env->screen.h : 0xF0);

        x = CLAMP(x, 0x1F4, 0xCDA);
        x2 = CLAMP(x2, x + 0x50, 0xCDA);
        y = CLAMP(y, 0x10, env->pad0 ? 0x136 : 0x100);
        y2 = CLAMP(y2, y + 2, env->pad0 ? 0x138 : 0x102);

        gpu_driver_ptr->call[3](0x06000000 | ((x2 & 0xFFF) << 12) | (x & 0xFFF));
        gpu_driver_ptr->call[3](0x07000000 | ((y2 & 0x3FF) << 10) | (y & 0x3FF));
    }

    if (*(int *)&gpu_env_dispenv.isinter != *(int *)&env->isinter ||
        gpu_env_dispenv.disp.x != env->disp.x ||
        gpu_env_dispenv.disp.y != env->disp.y ||
        gpu_env_dispenv.disp.w != env->disp.w ||
        gpu_env_dispenv.disp.h != env->disp.h) {

        env->pad0 = GetVideoMode();
        if (env->pad0 == 1)
            flags |= 8;
        if (env->isrgb24)
            flags |= 0x10;
        if (env->isinter)
            flags |= 0x20;
        if (D_80180B93)
            flags |= 0x80;

        if (env->disp.w >= 0x119) {
            if (env->disp.w < 0x161)
                flags |= 1;
            else if (env->disp.w < 0x191)
                flags |= 0x40;
            else if (env->disp.w < 0x231)
                flags |= 2;
            else
                flags |= 3;
        }

        h = env->disp.h;
        t = env->pad0 ? h < 0x121 : h < 0x101;
        if (!t)
            flags |= 0x24;

        gpu_driver_ptr->call[3](flags);
    }

    memcpy((char *)&gpu_env_dispenv, (char *)env, 0x14);
    return env;
}

int GetDispEnv(int arg) {
    memcpy((char *) arg, (char *) &gpu_env_dispenv, 0x14);
    return arg;
}

int GetODE(void) {
    return (unsigned int) gpu_driver_ptr->call[13]() >> 31;
}

void SetTexWindow(DR_TWIN *p, int arg) {
    setlen(p, 2);
    p->code[0] = get_tw(arg);
    p->code[1] = 0;
}

/* Like SetTexWindow, with the word at 8 built from the rectangle's far
   corner. */
void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

/* SetDrawOffset: packet that sets the drawing offset to at. */
void SetDrawOffset(DR_OFFSET *p, Point16 *at) {
    setlen(p, 2);
    p->code[0] = get_ofs(at->x, at->y);
    p->code[1] = 0;
}

/* SetDrawMask-style packet: a GP0 0xE6 word; a sets bit 1, b sets bit 0. */
void SetPriority(unsigned char *p, int a, int b) {
    unsigned int v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v |= 2;
    }
    if (b) {
        v |= 1;
    }
    ((unsigned int *)p)[1] = v;
    ((unsigned int *)p)[2] = 0;
}

void SetDrawMode(DR_MODE *p, int a, int b, unsigned short c, int d) {
    setlen(p, 2);
    p->code[0] = get_mode(a, b, c);
    p->code[1] = get_tw(d);
}

void SetDrawEnv(void *arg0, void *arg1)
{
    DRAWENV   *s0;
    SpriteOut *s1;
    unsigned short v[4];
    unsigned int tmp;
    int idx;

    s0 = (DRAWENV *)arg1;
    s1 = (SpriteOut *)arg0;

    s1->w0 = get_cs(s0->clip.x, s0->clip.y);
    s1->w1 = get_ce((short)(s0->clip.w + s0->clip.x - 1),
                           (short)(s0->clip.y + s0->clip.h - 1));
    s1->w2 = get_ofs(s0->ofs[0], s0->ofs[1]);

    s1->w3 = get_mode(s0->dfe, s0->dtd, s0->tpage);
    s1->w4 = get_tw((int)&s0->tw);
    s1->w5 = 0xE6000000;

    idx = 7;
    if (s0->isbg) {
        v[0] = s0->clip.x;
        v[1] = s0->clip.y;
        v[2] = s0->clip.w;
        v[3] = s0->clip.h;

        v[2] = (short)v[2] < 0 ? 0 :
               ((short)v[2] > gpu_env_w - 1 ? gpu_env_w - 1 : (short)v[2]);
        v[3] = (short)v[3] < 0 ? 0 :
               ((short)v[3] > D_80180B96 - 1 ? D_80180B96 - 1 : (short)v[3]);

        v[0] = v[0] - s0->ofs[0];
        v[1] = v[1] - s0->ofs[1];

        ((u32 *)s1)[idx++] = ((s0->b0 << 16) |
                              (tmp = ((s0->g0 << 8) | 0x60000000)) |
                              s0->r0);
        ((u32 *)s1)[idx++] = *(u32 *)&v[0];
        ((u32 *)s1)[idx++] = *(u32 *)&v[2];

        v[0] = v[0] + s0->ofs[0];
        v[1] = v[1] + s0->ofs[1];
    }
    s1->count = idx - 1;
}

void SetDrawEnv2(u32 *out_arg, DRAWENV *s_arg)
{
    DRAWENV *s;
    u32 *out;
    u16 xy[4];
    int n;
    int r;

    s = s_arg;
    out = out_arg;

    r = get_cs(s->clip.x, s->clip.y);
    out[1] = r;
    out[2] = get_ce(s->clip.w + s->clip.x - 1, s->clip.y + s->clip.h - 1);
    out[3] = get_ofs(s->ofs[0], s->ofs[1]);
    out[4] = get_mode(s->dfe, s->dtd, s->tpage);
    out[5] = get_tw((int)&s->tw);
    out[6] = 0xE6000000;

    n = 7;
    if (s->isbg) {
        xy[0] = s->clip.x;
        xy[1] = s->clip.y;
        xy[2] = s->clip.w;
        xy[3] = s->clip.h;

        xy[2] = (short)xy[2] < 0 ? 0 :
                ((short)xy[2] > gpu_env_w - 1 ? gpu_env_w - 1 : xy[2]);
        xy[3] = (short)xy[3] < 0 ? 0 :
                ((short)xy[3] > D_80180B96 - 1 ? D_80180B96 - 1 : xy[3]);

        if ((xy[0] & 0x3F) || (xy[2] & 0x3F)) {
            xy[0] -= s->ofs[0];
            xy[1] -= s->ofs[1];
            out[n++] = 0x60000000 | (s->b0 << 16) | (s->g0 << 8) | s->r0;
            out[n++] = *(u32 *)&xy[0];
            out[n++] = *(u32 *)&xy[2];
            xy[0] += s->ofs[0];
            xy[1] += s->ofs[1];
        } else {
            out[n++] = 0x02000000 | (s->b0 << 16) | (s->g0 << 8) | s->r0;
            out[n++] = *(u32 *)&xy[0];
            out[n++] = *(u32 *)&xy[2];
        }
    }
    ((u8 *)out)[3] = n - 1;
}

unsigned int get_mode(int dfe, int dtd, unsigned int tpage) {
    unsigned int v0;
    unsigned int v1;
    v0 = (unsigned)(gpu_env_type - 1) < 2;
    if (v0) {
        v1 = dtd ? 0xE1000800 : 0xE1000000;
        v0 = tpage & 0x27FF;
        if (dfe) {
            v0 |= 0x1000;
        }
    } else {
        v1 = dtd ? 0xE1000200 : 0xE1000000;
        v0 = tpage & 0x9FF;
        if (dfe) {
            v0 |= 0x400;
        }
    }
    return v1 | v0;
}

/* Drawing-area top-left command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_cs(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > gpu_env_w - 1 ? gpu_env_w - 1 : x);
    y = (y < 0) ? 0 : (y > D_80180B96 - 1 ? D_80180B96 - 1 : y);
    if ((unsigned)(gpu_env_type - 1) < 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Drawing-area bottom-right command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_ce(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > gpu_env_w - 1 ? gpu_env_w - 1 : x);
    y = (y < 0) ? 0 : (y > D_80180B96 - 1 ? D_80180B96 - 1 : y);
    if ((unsigned)(gpu_env_type - 1) < 2)
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

unsigned int get_ofs(short x, short y)
{
    if ((unsigned)(gpu_env_type - 1) < 2u)
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

unsigned int get_tw(int arg)
{
    int t[4];

    if (arg != 0) {
        t[0] = ((unsigned char *)arg)[0] >> 3;
        t[2] = ((-(*(short *)(arg + 4))) & 0xFF) >> 3;
        t[1] = ((unsigned char *)arg)[2] >> 3;
        t[3] = ((-(*(short *)(arg + 6))) & 0xFF) >> 3;

        return (t[1] << 15) | 0xE2000000 | (t[0] << 10) | (t[3] << 5) | t[2];
    }

    return 0;
}

/* The x of env's draw area in frame-buffer terms: mirrored when the display
   is reversed, and halved on the GPU types that need it. */
int get_dx(DRAWENV *env)
{
    int r;
    switch (gpu_env_type) {
    case 1:
        if (D_80180B93) {
            r = 1024 - env->clip.x - env->clip.w;
            return r;
        }
        break;
    case 2:
        if (D_80180B93)
            r = 1024 - env->clip.x - env->clip.w / 2;
        else
            r = env->clip.x / 2;
        return r;
    }
    return env->clip.x;
}

int _status(void) {
    return *gpu_gp1_reg;
}

/* Sets up a transfer of b words ending at a (the list is walked backwards) and waits
   for it; returns b, or -1 if get_alarm reports a timeout. */
int _otc(int a, int b) {
    int off;

    *gpu_dma_dpcr_reg |= 0x8000000;
    *gpu_otc_chcr_reg = 0;
    off = b * 4 - 4;
    *gpu_otc_madr_reg = a + off;
    *gpu_otc_bcr_reg = b;
    *gpu_otc_chcr_reg = 0x11000002;
    set_alarm();
    if (*gpu_otc_chcr_reg & 0x1000000) {
        do {
            if (get_alarm()) {
                return -1;
            }
        } while (*gpu_otc_chcr_reg & 0x1000000);
    }
    return b;
}


/* libgpu's ClearImage worker: clamps the rectangle to the frame buffer and
   fills it, through a full-screen drawing area (restored afterwards) when
   x or w is not a multiple of 64; sends the packet with _cwc. */
int _clr(RECT *rect, unsigned long color)
{
    rect->w = CLAMP(rect->w, 0, gpu_env_w - 1);
    rect->h = CLAMP(rect->h, 0, D_80180B96 - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_801E90C0[0] = ((unsigned long)D_801E90E4 & 0xFFFFFF) | 0x08000000;
        D_801E90C0[1] = 0xE3000000;
        D_801E90C0[2] = 0xE4FFFFFF;
        D_801E90C0[3] = 0xE5000000;
        D_801E90C0[4] = 0xE6000000;
        D_801E90C0[5] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_801E90C0[6] = (color & 0xFFFFFF) | 0x60000000;
        D_801E90C0[7] = *(unsigned long *)&rect->x;
        D_801E90C0[8] = *(unsigned long *)&rect->w;
        D_801E90E4[0] = 0x3FFFFFF;
        D_801E90E4[1] = _param(3) | 0xE3000000;
        D_801E90E4[2] = _param(4) | 0xE4000000;
        D_801E90E4[3] = _param(5) | 0xE5000000;
    } else {
        D_801E90C0[0] = 0x5FFFFFF;
        D_801E90C0[1] = 0xE6000000;
        D_801E90C0[2] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_801E90C0[3] = (color & 0xFFFFFF) | 0x02000000;
        D_801E90C0[4] = *(unsigned long *)&rect->x;
        D_801E90C0[5] = *(unsigned long *)&rect->w;
    }
    _cwc(D_801E90C0);
    return 0;
}

/* libgpu's LoadImage worker: clamps the rectangle, sends the CPU-to-VRAM
   command and the first size % 16 words by hand, and the rest by DMA. */
int _dws(RECT *rect, unsigned long *p)
{
    int size;
    int n;
    int q;
    int flag;

    flag = 0;
    set_alarm();
    rect->w = CLAMP(rect->w, 0, gpu_env_w);
    rect->h = CLAMP(rect->h, 0, D_80180B96);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0)
        return -1;
    n = size % 16;
    q = size / 16;
    while ((*gpu_gp1_reg & 0x4000000) == 0) {
        if (get_alarm())
            return -1;
    }
    *gpu_gp1_reg = 0x4000000;
    *gpu_gp0_reg = 0x1000000;
    *gpu_gp0_reg = flag ? 0xB0000000 : 0xA0000000;
    *gpu_gp0_reg = *(unsigned long *)&rect->x;
    *gpu_gp0_reg = *(unsigned long *)&rect->w;
    while (n--)
        *gpu_gp0_reg = *p++;
    if (q) {
        *gpu_gp1_reg = 0x4000002;
        *gpu_dma_madr_reg = (unsigned int)p;
        *gpu_dma_bcr_reg = (q << 16) | 0x10;
        *gpu_dma_chcr_reg = 0x1000201;
    }
    return 0;
}

int _drs(RectXY *s, unsigned int *dst) {
    int prod;
    int half;
    int rem;
    int q;

    set_alarm();

    s->w = CLAMP(s->w, 0, gpu_env_w);
    s->h = CLAMP(s->h, 0, D_80180B96);
    prod = s->w * s->h;

    half = (prod + 1) / 2;
    if (half <= 0)
        return -1;
    rem = half % 16;
    q = half / 16;

    while ((*gpu_gp1_reg & 0x4000000) == 0) {
        if (get_alarm() != 0)
            return -1;
    }

    *gpu_gp1_reg = 0x4000000;
    *gpu_gp0_reg = 0x1000000;
    *gpu_gp0_reg = 0xC0000000;
    *gpu_gp0_reg = s->xy;
    *gpu_gp0_reg = *(unsigned int *)((char *)s + 4);

    while ((*gpu_gp1_reg & 0x8000000) == 0) {
        if (get_alarm() != 0)
            return -1;
    }

    while (rem--) {
        *dst++ = *gpu_gp0_reg;
    }

    if (q != 0) {
        *gpu_gp1_reg = 0x4000003;
        *gpu_dma_madr_reg = (unsigned int)dst;
        *gpu_dma_bcr_reg = (q << 16) | 0x10;
        *gpu_dma_chcr_reg = 0x1000200;
    }

    return 0;
}

void _ctl(unsigned int value) {
    *gpu_gp1_reg = value;
    D_801E9104[value >> 24] = (signed char) value;
}

unsigned char _getctl(int index) {
    return D_801E9104[index];
}

/* Sends n words to the data port. */
int _cwb(unsigned int *src, int n) {
    int i;
    *gpu_gp1_reg = 0x4000000;
    for (i = n - 1; i != -1; i--) {
        *gpu_gp0_reg = *src++;
    }
    return 0;
}

/* Writes a transfer request to the hardware registers. */
void _cwc(unsigned long *p) {
    *gpu_gp1_reg = 0x04000002;
    *gpu_dma_madr_reg = (unsigned int)p;
    *gpu_dma_bcr_reg = 0;
    *gpu_dma_chcr_reg = 0x01000401;
}

int _param(int value) {
    *gpu_gp1_reg = value | 0x10000000;
    return *gpu_gp0_reg & 0xFFFFFF;
}

void _addque(int (*func)(), unsigned long *param, int cbdata) {
    _addque2(func, param, 0, cbdata);
}

/* Psy-Q _addque2: runs func(param, cbdata) at once when the GPU is idle,
   otherwise queues it (copying size bytes of param) for _exeque; returns
   the number of queued entries, or -1 on timeout. */
int _addque2(int (*func)(), unsigned long *param, int size, int cbdata)
{
    int i;
    unsigned long *p;

    set_alarm();
    while (((_qin + 1) & 0x3F) == _qout) {
        if (get_alarm())
            return -1;
        _exeque();
    }
    gpu_addque_intr_mask = SetIntrMask(0);
    gpu_env_drawsync_pending = 1;
    if (D_80180B91 == 0 ||
        (_qin == _qout && !(*gpu_dma_chcr_reg & 0x1000000) && gpu_env_drawsync_cb == 0)) {
        while (!(*gpu_gp1_reg & 0x4000000))
            ;
        func(param, cbdata);
        gpu_last_func[0] = (int)func;
        gpu_last_param = (int)param;
        gpu_last_cbdata = cbdata;
        SetIntrMask(gpu_addque_intr_mask);
        return 0;
    }
    DMACallback(2, (int)_exeque);
    if (size) {
        p = param;
        for (i = 0; i < size / 4; i++)
            D_801EB710[_qin].buf[i] = p[i];
        D_801EB710[_qin].param = (unsigned long *)D_801EB710[_qin].buf;
    } else {
        D_801EB710[_qin].param = param;
    }
    D_801EB710[_qin].cbdata = cbdata;
    D_801EB710[_qin].func = func;
    _qin = (_qin + 1) & 0x3F;
    SetIntrMask(gpu_addque_intr_mask);
    _exeque();
    return (_qin - _qout) & 0x3F;
}

/* Psy-Q _exeque: runs the queued draw commands while the GPU DMA is free,
   then calls the pending draw-sync callback once the queue is empty;
   returns the number of entries still queued (1 if DMA was busy). */
int _exeque(void)
{
    if (*gpu_dma_chcr_reg & 0x1000000)
        return 1;
    gpu_exeque_intr_mask = SetIntrMask(0);
    while (_qin != _qout && !(*gpu_dma_chcr_reg & 0x1000000)) {
        if (((_qout + 1) & 0x3F) == _qin && gpu_env_drawsync_cb == 0)
            DMACallback(2, 0);
        while (!(*gpu_gp1_reg & 0x4000000))
            ;
        D_801EB710[_qout].func(D_801EB710[_qout].param, D_801EB710[_qout].cbdata);
        gpu_last_func[0] = (int)D_801EB710[_qout].func;
        gpu_last_param = (int)D_801EB710[_qout].param;
        gpu_last_cbdata = D_801EB710[_qout].cbdata;
        _qout = (_qout + 1) & 0x3F;
    }
    SetIntrMask(gpu_exeque_intr_mask);
    if (_qin == _qout && !(*gpu_dma_chcr_reg & 0x1000000) && (&gpu_env_drawsync_pending)[0] && gpu_env_drawsync_cb) {
        (&gpu_env_drawsync_pending)[0] = 0;
        ((void (*)(void))gpu_env_drawsync_cb)();
    }
    return (_qin - _qout) & 0x3F;
}

/* Psy-Q ResetGraph: resets the GPU and its DMA state according to mode (0 also runs the full reset step); returns that step's code for mode 0, else 0. */
int _reset(int mode) {
    gpu_reset_intr_mask = SetIntrMask(0);
    _qin = _qout = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *gpu_dma_chcr_reg = 0x401;
        *gpu_dma_dpcr_reg |= 0x800;
        *gpu_gp1_reg = 0;
        memset(D_801E9104, 0, 0x100);
        memset((unsigned char *)D_801EB710, 0, 0x1800);
        break;
    case 1:
    case 3:
        *gpu_dma_chcr_reg = 0x401;
        *gpu_dma_dpcr_reg |= 0x800;
        *gpu_gp1_reg = 0x02000000;
        *gpu_gp1_reg = 0x01000000;
        break;
    }
    SetIntrMask(gpu_reset_intr_mask);
    if ((mode & 7) == 0) return _version(mode);
    return 0;
}

/* Psy-Q DrawSync: with mode 0 waits for the queued draw commands and DMA to finish (-1 on timeout); otherwise returns the number of queued commands. */
int _sync(int mode) {
    int n;
    if (mode == 0) {
        set_alarm();
        while (_qin != _qout) {
            _exeque();
            if (get_alarm()) return -1;
        }
        while ((*gpu_dma_chcr_reg & 0x01000000) || !(*gpu_gp1_reg & 0x04000000)) {
            if (get_alarm()) return -1;
        }
        return 0;
    }
    n = (_qin - _qout) & 0x3F;
    if (n) _exeque();
    if ((*gpu_dma_chcr_reg & 0x01000000) || !(*gpu_gp1_reg & 0x04000000)) {
        if (n == 0) return 1;
        return n;
    }
    return n;
}

void set_alarm(void) {
    gpu_alarm_vsync = VSync(-1) + 0xF0;
    gpu_alarm_count = 0;
}

/* Psy-Q get_alarm: counts down the timeout set by set_alarm; on expiry prints
   the GPU state, empties the draw queue and resets the GPU's DMA, returning -1.
   Returns 0 while time remains. */
int get_alarm(void)
{
    int r;
    int func, param, cbdata;

    if (gpu_alarm_vsync < VSync(-1) || gpu_alarm_count++ > 0xF0000) {
        *gpu_gp1_reg;
        printf("GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x,", (_qin - _qout) & 0x3F,
               *gpu_gp1_reg, *gpu_dma_chcr_reg, *gpu_dma_madr_reg);
        func = gpu_last_func[0];
        param = gpu_last_param;
        cbdata = gpu_last_cbdata;
        printf("func=(%08x)(%08x,%08x)\n", func, param, cbdata);

        r = SetIntrMask(0);
        _qout = 0;
        gpu_reset_intr_mask = r;
        _qin = _qout;
        *gpu_dma_chcr_reg = 0x401;
        *gpu_dma_dpcr_reg |= 0x800;
        *gpu_gp1_reg = 0x2000000;
        *gpu_gp1_reg = 0x1000000;
        SetIntrMask(gpu_reset_intr_mask);
        return -1;
    }
    return 0;
}

/* GPU reset step on the control registers; returns a progress code 0-4. */
int _version(int flags) {
    *gpu_gp1_reg = 0x10000007;
    if ((*gpu_gp0_reg & 0xFFFFFF) != 2) {
        *gpu_gp0_reg = (*gpu_gp1_reg & 0x3FFF) | 0xE1001000;
        *gpu_gp0_reg;
        if (!(*gpu_gp1_reg & 0x1000)) return 0;
        if (!(flags & 8)) return 1;
        *gpu_gp1_reg = 0x20000504;
        return 2;
    }
    if (!(flags & 8)) return 3;
    *gpu_gp1_reg = 0x9000001;
    return 4;
}

/* Fills n bytes forward from p with v. */
void memset(unsigned char *p, int v, int n) {
    while (n--) {
        *p++ = v;
    }
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libgpu", GPU_cw); /* HASM: hand-written assembly */

/* Copies n bytes; returns dst, or 0 when dst is null. */
char *memcpy(char *dst, char *src, int n) {
    char *r = 0;
    if (dst) {
        char *p = dst;
        while (n > 0) {
            *dst++ = *src++;
            n--;
        }
        r = p;
    }
    return r;
}

void StSetRing(int a, int b) {
    D_801ECF30 = a;
    D_801ECF34 = b;
    StClearRing();
}

/* Resets the drive, retrying up to five times, and installs the default
   callbacks; returns 1, or 0 when every reset failed. */
int CdInit(void)
{
    int i;

    i = 4;
loop:
    if (CdReset(1) != 1) {
        if (--i != -1)
            goto loop; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; do-while/for hoists the 1 and -1 out of the loop) */
        printf(str_cd_init_failed);
        return 0;
    }
    CdSyncCallback((int)def_cbsync);
    CdReadyCallback((int)def_cbready);
    CdReadCallback((int)def_cbread);
    return 1;
}

/* Three wrappers that forward one fixed pair of arguments. The last two are
   byte-identical to each other. */
void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libgpu", DeliverEvent); /* HASM: hand-written assembly */

/* Returns the drive status byte of the last command. */
unsigned char CdStatus(void) {
    return CD_status.byte;
}

int CdMode(void) {
    return CD_mode;
}

unsigned char CdLastCom(void) {
    return CD_com;
}

unsigned char *CdLastPos(void) {
    return &CD_pos;
}

int CdReset(int mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init())
        return 0;
    if (mode == 1 && CD_initvol())
        return 0;
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

int CdSetDebug(int value) {
    int previous = CD_debug;

    CD_debug = value;
    return previous;
}

char *CdComstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return str_cd_none;
    }
    return CD_comstr[index];
}

char *CdIntstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return str_cd_none;
    }
    return CD_intstr[index];
}

/* Forwards both its arguments and the result: its callers pass two values
   and test what comes back. */
int CdSync(int a, int b) {
    return CD_sync(a, (unsigned char *)b);
}

int CdReady(int mode, unsigned char *result) {
    return CD_ready(mode, result);
}

int CdSyncCallback(int value) {
    int previous = CD_cbsync;

    CD_cbsync = value;
    return previous;
}

int CdReadyCallback(int value) {
    int previous = CD_cbready;

    CD_cbready = value;
    return previous;
}

/* Issues drive command com, with its position first when it takes one; up
   to four tries. Returns 1 once the command is accepted, 0 if every try
   failed. */
int CdControl(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = CD_cbsync;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = cd_com_setloc_tbl;
        int *p = &tbl[c];

        ret = 0;
        CD_cbsync = 0;
        if (com != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; break with the exhaustion test at the loop head, or a cnt == -1 test after the loop, differ) */
    }
    CD_cbsync = old;
    ret = -1;
done:
    return ret + 1;
}

/* CdControl without a result buffer, not waiting for the command to be
   acknowledged. */
int CdControlF(unsigned char com, unsigned char *param)
{
    int cnt = 4;
    int old = CD_cbsync;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = cd_com_setloc_tbl;
        int *p = &tbl[c];

        ret = 0;
        CD_cbsync = 0;
        if (com != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, 0, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, 0, 1) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
    }
    CD_cbsync = old;
    ret = -1;
done:
    return ret + 1;
}

/* Issues drive command com, with its position first when it takes one, and
   waits for it to complete; up to four tries. Returns 1 on completion. */
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = CD_cbsync;
    int c = com;
    int ret;

    while (cnt--) {
        CD_cbsync = 0;
        if (c != 1 && (CD_status.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && cd_com_setloc_tbl[c] != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0) {
            ret = 0;
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
        }
    }
    CD_cbsync = old;
    ret = -1;
done:
    if (ret != 0)
        return 0;
    return CD_sync(0, (unsigned char *)((int)result)) == 2;
}

int CdMix(void) {
    CD_vol();
    return 1;
}

int CdGetSector(void) {
    return CD_getsector() == 0;
}

void CdDataCallback(int value) {
    DMACallback(3, value);
}

int CdDataSync(int mode) {
    return CD_datasync(mode);
}

unsigned char *CdIntToPos(int i, unsigned char *p) {
    i += 150;
    p[2] = itob(i % 75);
    i /= 75;
    p[1] = itob(i % 60);
    i /= 60;
    p[0] = itob(i);
    return p;
}

/* Converts a minute/second/frame position in BCD to a sector number, less
   the 150-sector lead-in. */
int CdPosToInt(unsigned char *p) {
    return (BCD(p[0]) * 60 + BCD(p[1])) * 75 + BCD(p[2]) - 150;
}
