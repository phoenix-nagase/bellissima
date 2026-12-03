#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define CAT_(a, b) a##b
#define CTC2_3(r, g, b) CAT_(__as, m__) volatile ("ctc2 %0,$13\n\tctc2 %1,$14\n\tctc2 %2,$15" : : "r"(r), "r"(g), "r"(b))
#define _CAT(a, b) a##b
#define _EMIT(x) _CAT(__a,sm__) volatile (x)
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
/* Binary to BCD, as in src/libgpu.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)

/* Copies n bytes, backwards when the destination lies above the source;
   returns the destination pointer as the loop leaves it. */
unsigned char *memmove(unsigned char *d, unsigned char *s, int n) {
    if (d >= s) {
        while (n-- > 0) d[n] = s[n];
    } else {
        while (n-- > 0) *d++ = *s++;
    }
    return d;
}

void puts(char *s)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char c;

    if (p == 0)
        p = (unsigned char *)str_puts_null;

    while ((c = *p++) != 0)
        putchar(c);
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", exit); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _card_info); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _card_load); /* HASM: hand-written assembly */

void _card_clear(int value) {
    _new_card();
    _card_write(value, 0x3F, 0);
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _card_write); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _new_card); /* HASM: hand-written assembly */

/* ResetGraph: runs the reset steps with interrupts masked. */
void InitCARD(int mode) {
    ChangeClearPAD(0);
    EnterCriticalSection();
    InitCARD2(mode);
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

/* Runs its one step with interrupts masked. */
void StartCARD(void) {
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

void StopCARD(void) {
    StopCARD2();
    _patch_card2();
    _ExitCard();
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", InitCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", StartCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", StopCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_8009F178); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _patch_card); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_8009F258); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _patch_card2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_8009F2F4); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _ExitCard); /* HASM: hand-written assembly */

unsigned short LoadTPage(u32 *data, int mode, int arg2, int arg3,
                             int arg4, int arg5, int arg6)
{
    RECT rect;

    rect.x = arg3;
    rect.h = arg6;
    rect.y = arg4;

    switch (mode) {
    case 0:
        rect.w = arg5 / 4;
        break;
    case 1:
        rect.w = arg5 / 2;
        break;
    case 2:
        rect.w = arg5;
        break;
    }

    LoadImage(&rect, data);
    return GetTPage(mode, arg2, arg3, arg4);
}

u16 LoadClut(u32 *data, int x, int y)
{
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y);
}

int LoadClut2(u32 *data, int x, int y)
{
    RECT rect;
    rect.w = 0x10;
    rect.x = x;
    rect.y = y;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y) & 0xFFFF;
}

/* SetDefDrawEnv, as SetDefDrawEnv in the boot module. */
DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h) {
    int pal = GetVideoMode();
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
    if (pal)
        env->dfe = h < 0x121;
    else
        env->dfe = h < 0x101;
    env->ofs[0] = x;
    env->ofs[1] = y;
    if (GetGraphType() != 1)
        GetGraphType();
    env->tpage = 0xA;
    env->isbg = 0;
    return env;
}

/* SetDefDispEnv: display area from the arguments, screen area and flags clear. */
DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->disp.h = h;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 0;
    env->screen.h = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    return env;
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
        GPU_printf(fmt_gpu_dump_tpage,
                   (tpage >> 9) & 3,
                   (tpage >> 7) & 3,
                   (tpage << 6) & 0x7C0,
                   (tpage << 3) & 0x300);
    } else {
        GPU_printf(fmt_gpu_dump_tpage,
                   (tpage >> 7) & 3,
                   (tpage >> 5) & 3,
                   (tpage << 6) & 0x7C0,
                   ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

void DumpClut(int value) {
    GPU_printf(&fmt_gpu_dump_clut, (value & 0x3F) * 0x10,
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

/* Builds the packet header that loads rect into the frame buffer. */
void SetDrawLoad(unsigned int *p, RECT *r) {
    int n = (r->w * r->h + 1) / 2;
    int len = n + 4;
    if ((unsigned)n >= 13)
        len = 0;
    ((unsigned char *)p)[3] = len;
    p[1] = 0xA0000000;
    p[2] = ((unsigned int *)r)[0];
    p[3] = ((unsigned int *)r)[1];
    *(unsigned int *)((char *)p + (len << 2)) = 0x1000000;
}

/* MargePrim: append p1 to p0 when the combined packet stays within 16 words;
   returns 0 on success, -1 otherwise. */
int MargePrim(P_TAG *p0, P_TAG *p1) {
    int n = p0->len + p1->len + 1;
    if (n > 16) {
        return -1;
    }
    p0->len = n;
    *(unsigned int *)p1 = 0;
    return 0;
}

void DumpDrawEnv(DRAWENV *s)
{
    GPU_printf(fmt_gpu_dump_clip, s->clip.x, s->clip.y, s->clip.w, s->clip.h);
    GPU_printf(fmt_gpu_dump_ofs, s->ofs[0], s->ofs[1]);
    GPU_printf(fmt_gpu_dump_tw, s->tw.x, s->tw.y, s->tw.w, s->tw.h);
    GPU_printf(fmt_gpu_dump_dtd, s->dtd);
    GPU_printf(fmt_gpu_dump_dfe, s->dfe);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        GPU_printf(fmt_gpu_dump_tpage, (s->tpage >> 9) & 3, (s->tpage >> 7) & 3,
                   (s->tpage << 6) & 0x7C0, (s->tpage << 3) & 0x300);
    } else {
        GPU_printf(fmt_gpu_dump_tpage, (s->tpage >> 7) & 3, (s->tpage >> 5) & 3,
                   (s->tpage << 6) & 0x7C0,
                   ((s->tpage << 4) & 0x100) + ((s->tpage >> 2) & 0x200));
    }
}

void DumpDispEnv(DISPENV *p)
{
    GPU_printf(fmt_gpu_dump_disp, p->disp.x, p->disp.y, p->disp.w, p->disp.h);
    GPU_printf(fmt_gpu_dump_screen, p->screen.x, p->screen.y, p->screen.w, p->screen.h);
    GPU_printf(fmt_gpu_dump_isinter, p->isinter);
    GPU_printf(fmt_gpu_dump_isrgb24, p->isrgb24);
}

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
        printf(fmt_gpu_reset_graph_banner, gpu_driver_tbl, &gpu_env_type);
    case 5:
        p = &gpu_env_type;
        memset(p, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned int)gpu_driver_ptr & 0xFFFFFF);
        v = _reset(mode);
        *p = v;
        i = (v & 0xFF) << 2;
        D_800AFDCD = 1;
        gpu_env_w = *(int *)((char *)gpu_fb_w_tbl + i);
        D_800AFDD2 = *(int *)((char *)gpu_fb_h_tbl + i);
        memset(p + 0x10, -1, 0x5C);
        memset(p + 0x6C, -1, 0x14);
        return *p;
    default:
        if (D_800AFDCE >= 2)
            GPU_printf(fmt_gpu_reset_graph, mode);
        return gpu_driver_ptr->call[12](1);
    }
}

int SetGraphReverse(int mode)
{
    unsigned char *p;
    unsigned char old;
    int ret;

    p = &D_800AFDCF;
    old = *p;
    if (D_800AFDCE >= 2)
        GPU_printf(fmt_gpu_set_graph_reverse, mode);
    *p = mode;
    ret = gpu_driver_ptr->call[9](8);
    ret |= *p ? 0x8000080 : 0x8000000;
    gpu_driver_ptr->call[3](ret);
    if (gpu_env_type == 2)
        gpu_driver_ptr->call[3](D_800AFDCF ? 0x20000501 : 0x20000504);
    return old;
}

int SetGraphDebug(int arg0) {
    unsigned char *p;
    int old;

    p = &D_800AFDCE;
    old = *p;
    *p = arg0;
    if ((arg0 & 0xFF) != 0) {
        GPU_printf(fmt_gpu_set_graph_debug, arg0 & 0xFF, gpu_env_type, D_800AFDCF);
    }
    return old;
}

int SetGraphQueue(int que)
{
    unsigned char *p = &D_800AFDCD;
    int old = *p;

    if (D_800AFDCE >= 2)
    {
        GPU_printf(fmt_gpu_set_graph_queue, que);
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
    return D_800AFDCE;
}

int DrawSyncCallback(int arg)
{
    int old;

    if (D_800AFDCE >= 2) {
        GPU_printf(fmt_gpu_draw_sync_callback, arg);
    }
    old = gpu_env_drawsync_cb;
    gpu_env_drawsync_cb = arg;
    return old;
}

void SetDispMask(int arg)
{
    unsigned char *p;

    p = &D_800AFDCE;
    if (*p >= 2) {
        GPU_printf(fmt_gpu_set_disp_mask, arg);
    }
    if (arg == 0) {
        memset(p + 0x6A, -1, 0x14);
    }
    gpu_driver_ptr->call[3](arg ? 0x3000000 : 0x3000001);
}

void DrawSync(int arg)
{
    if (D_800AFDCE >= 2) {
        GPU_printf(fmt_gpu_draw_sync, arg);
    }
    gpu_driver_ptr->call[14](arg);
}

void checkRECT(const char *name, RECT *r)
{
    switch (D_800AFDCE) {
    case 1:
        if (r->w > gpu_env_w ||
            r->w + r->x > gpu_env_w ||
            r->y > D_800AFDD2 ||
            r->y + r->h > D_800AFDD2 ||
            r->w <= 0 ||
            r->x < 0 ||
            r->y < 0 ||
            r->h <= 0) {
            GPU_printf(fmt_gpu_bad_rect, name);
            GPU_printf(fmt_gpu_rect_coords, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf(fmt_gpu_rect_name, name);
        GPU_printf(fmt_gpu_rect_coords, r->x, r->y, r->w, r->h);
        break;
    }
}

int ClearImage(RECT *r, u8 a1, u8 a2, u8 a3)
{
    checkRECT(str_gpu_clear_image, r);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], r, 8,
        (a3 << 16) | (a2 << 8) | a1);
}

/* Fills a frame-buffer rectangle with a colour, as ClearImage but with the
   command's top bit set. */
int ClearImage2(int a0, u8 a1, u8 a2, u8 a3)
{
    checkRECT(str_gpu_clear_image, (RECT *)a0);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], a0, 8,
        0x80000000 | (a3 << 16) | (a2 << 8) | a1);
}

void LoadImage(RECT *rect, u32 *data) {
    GpuDriver *driver;

    checkRECT(str_gpu_load_image, rect);
    driver = gpu_driver_ptr;
    driver->call[1](driver->call[7], rect, 8, data);
}

void StoreImage(RECT *rect, u32 *data)
{
    GpuDriver *d;

    checkRECT(str_gpu_store_image, rect);
    d = gpu_driver_ptr;
    d->call[1](d->call[6], rect, 8, data);
}

/* Copies a frame-buffer rectangle to (x, y); returns -1 for an empty one.
   The move packet's last three words are gpu_move_packet_args[0..2]. */
int MoveImage(RECT *rect, int x, int y)
{
    checkRECT(str_gpu_move_image, rect);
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
    if (D_800AFDCE >= 2)
        GPU_printf(fmt_gpu_clear_otag, ot, n);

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
    if (D_800AFDCE >= 2)
    {
        GPU_printf(fmt_gpu_clear_otag_r, ot, n);
    }
    gpu_driver_ptr->call[10](ot, n);
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

void DrawPrim(unsigned char *p) {
    int n = p[3];
    gpu_driver_ptr->call[14](0);
    gpu_driver_ptr->call[4](p + 4, n);
}

int DrawOTag(void *ot)
{
    GpuDriver *d;
    int (*fn)();
    int arg;

    if (D_800AFDCE >= 2) {
        GPU_printf(fmt_gpu_draw_otag, ot);
    }

    d = gpu_driver_ptr;
    arg = (int)d->call[5];
    fn = d->call[1];
    return fn(arg, ot, 0, 0);
}

/* Sends a drawing environment to the GPU and keeps a copy of it. */
int PutDrawEnv(int arg)
{
    DrawEnvLocal *env;
    unsigned char *base;

    env = (DrawEnvLocal *)arg;
    base = &D_800AFDCE;
    if (base[0] >= 2)
        GPU_printf(fmt_gpu_put_draw_env, env);
    SetDrawEnv2(&env->tag, (DRAWENV *)env);
    env->tag |= 0xFFFFFF;
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], &env->tag, 0x40, 0);
    *(DrawEnvLocal *)(base + 0xE) = *env;
    return (int)env;
}

void DrawOTagEnv(int a0, int a1)
{
    struct Q16_ { int w[4]; };
    struct Q12_ { int w[3]; };
    unsigned char *p;
    int s0;
    int mask;
    int sz;
    u32 t;
    GpuDriver *drv;
    struct Q16_ *s, *d, *e;

    p = (unsigned char *)&D_800AFDCE;

    if (*p >= 2) {
        GPU_printf(fmt_gpu_draw_otag_env, a0, a1);
    }

    s0 = a1 + 0x1C;
    SetDrawEnv2((u32 *)s0, (DRAWENV *)a1);

    mask = 0xFFFFFF;
    sz = 0x40;
    t = *(u32 *)(a1 + 0x1C) & 0xFF000000;
    drv = gpu_driver_ptr;
    *(u32 *)(a1 + 0x1C) = t | (a0 & mask);
    drv->call[1](drv->call[5], s0, sz, 0);

    d = (struct Q16_ *)(p + 0xE);
    s = (struct Q16_ *)a1;
    e = s + 5;
    do {
        *d = *s;
        s++;
        d++;
    } while (s != e);

    *(struct Q12_ *)d = *(struct Q12_ *)s;
}

int GetDrawEnv(int arg) {
    func_800A2FF0((unsigned char *)arg, (unsigned char *)&gpu_env_drawenv, 0x5C);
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

    if (D_800AFDCE >= 2)
        GPU_printf(fmt_gpu_put_disp_env, env);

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
        if (D_800AFDCF)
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

    func_800A2FF0((unsigned char *)&gpu_env_dispenv, (unsigned char *)env, 0x14);
    return env;
}

int GetDispEnv(int arg) {
    func_800A2FF0((unsigned char *)arg, (unsigned char *)&gpu_env_dispenv, 0x14);
    return arg;
}

/* Calls entry 13 of the driver table and returns the top bit of its result. */
unsigned int GetODE(void) {
    return (unsigned int)gpu_driver_ptr->call[13]() >> 31;
}

void SetTexWindow(DR_TWIN *p, int arg) {
    setlen(p, 2);
    p->code[0] = get_tw(arg);
    p->code[1] = 0;
}

/* SetDrawArea: packet that sets the drawing area to rect. */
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

/* SetDrawMode: packet that sets the drawing mode and texture window. */
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = get_tw((int)tw);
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
               ((short)v[3] > D_800AFDD2 - 1 ? D_800AFDD2 - 1 : (short)v[3]);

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

void SetDrawEnv2(u32 *outArg, DRAWENV *srcArg)
{
    DRAWENV *src = srcArg;
    u32 *out = outArg;
    u16 coords[4];
    int n;

    out[1] = get_cs(src->clip.x, src->clip.y);
    out[2] = get_ce((short)(src->clip.w + src->clip.x - 1),
                           (short)(src->clip.y + src->clip.h - 1));
    out[3] = get_ofs(src->ofs[0], src->ofs[1]);
    out[4] = get_mode(src->dfe, src->dtd, src->tpage);
    out[5] = get_tw((int)&src->tw);
    out[6] = 0xE6000000;

    n = 7;
    if (src->isbg) {
        coords[0] = src->clip.x;
        coords[1] = src->clip.y;
        coords[2] = src->clip.w;
        coords[3] = src->clip.h;

        coords[2] = (short)coords[2] < 0 ? 0 :
                    ((short)coords[2] > gpu_env_w - 1 ? gpu_env_w - 1 : coords[2]);
        coords[3] = (short)coords[3] < 0 ? 0 :
                    ((short)coords[3] > D_800AFDD2 - 1 ? D_800AFDD2 - 1 : coords[3]);

        if ((coords[0] & 0x3F) != 0 || (coords[2] & 0x3F) != 0) {
            coords[0] -= src->ofs[0];
            coords[1] -= src->ofs[1];
            out[n] = 0x60000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            out[n] = *(u32 *)&coords[0];
            n++;
            out[n] = *(u32 *)&coords[2];
            n++;
            coords[0] += src->ofs[0];
            coords[1] += src->ofs[1];
        } else {
            out[n] = 0x02000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            out[n] = *(u32 *)&coords[0];
            n++;
            out[n] = *(u32 *)&coords[2];
            n++;
        }
    }

    *((u8 *)out + 3) = n - 1;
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
    y = (y < 0) ? 0 : (y > D_800AFDD2 - 1 ? D_800AFDD2 - 1 : y);
    if ((unsigned)(gpu_env_type - 1) < 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Drawing-area bottom-right command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_ce(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > gpu_env_w - 1 ? gpu_env_w - 1 : x);
    y = (y < 0) ? 0 : (y > D_800AFDD2 - 1 ? D_800AFDD2 - 1 : y);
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
        if (D_800AFDCF) {
            r = 1024 - env->clip.x - env->clip.w;
            return r;
        }
        break;
    case 2:
        if (D_800AFDCF)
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

/* Clears an ordering table of n entries by DMA channel 6, linking each entry to the one below it; returns n, or -1 on timeout. */
int _otc(unsigned int *ot, int n) {
    unsigned int off;
    *gpu_dma_dpcr_reg |= 0x08000000;
    *gpu_otc_chcr_reg = 0;
    off = n * 4 - 4;
    *gpu_otc_madr_reg = (unsigned int)ot + off;
    *gpu_otc_bcr_reg = n;
    *gpu_otc_chcr_reg = 0x11000002;
    set_alarm();
    while (*gpu_otc_chcr_reg & 0x01000000) {
        if (get_alarm()) return -1;
    }
    return n;
}

/* libgpu's ClearImage worker: clamps the rectangle to the frame buffer and
   fills it, through a full-screen drawing area (restored afterwards) when
   x or w is not a multiple of 64; sends the packet with _cwc. */
int _clr(RECT *rect, unsigned long color)
{
    rect->w = CLAMP(rect->w, 0, gpu_env_w - 1);
    rect->h = CLAMP(rect->h, 0, D_800AFDD2 - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_800B9950[0] = ((unsigned long)D_800B9974 & 0xFFFFFF) | 0x08000000;
        D_800B9950[1] = 0xE3000000;
        D_800B9950[2] = 0xE4FFFFFF;
        D_800B9950[3] = 0xE5000000;
        D_800B9950[4] = 0xE6000000;
        D_800B9950[5] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_800B9950[6] = (color & 0xFFFFFF) | 0x60000000;
        D_800B9950[7] = *(unsigned long *)&rect->x;
        D_800B9950[8] = *(unsigned long *)&rect->w;
        D_800B9974[0] = 0x3FFFFFF;
        D_800B9974[1] = _param(3) | 0xE3000000;
        D_800B9974[2] = _param(4) | 0xE4000000;
        D_800B9974[3] = _param(5) | 0xE5000000;
    } else {
        D_800B9950[0] = 0x5FFFFFF;
        D_800B9950[1] = 0xE6000000;
        D_800B9950[2] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_800B9950[3] = (color & 0xFFFFFF) | 0x02000000;
        D_800B9950[4] = *(unsigned long *)&rect->x;
        D_800B9950[5] = *(unsigned long *)&rect->w;
    }
    _cwc(D_800B9950);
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
    rect->h = CLAMP(rect->h, 0, D_800AFDD2);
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
    s->h = CLAMP(s->h, 0, D_800AFDD2);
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
    D_800B9994[value >> 24] = (signed char) value;
}

unsigned char _getctl(int index) {
    return D_800B9994[index];
}

int _cwb(unsigned int *src, int count)
{
    volatile int pad; /* FAKE(pad): accounts for the 8-byte frame */
    int i = count - 1;
    *gpu_gp1_reg = 0x04000000;
    if (count != 0)
    {
        count = -1;
        do
        {
            *gpu_gp0_reg = *src++;
            i = i - 1;
        } while (i != count);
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
    if (D_800AFDCD == 0 ||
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
            D_800BD380[_qin].buf[i] = p[i];
        D_800BD380[_qin].param = (unsigned long *)D_800BD380[_qin].buf;
    } else {
        D_800BD380[_qin].param = param;
    }
    D_800BD380[_qin].cbdata = cbdata;
    D_800BD380[_qin].func = func;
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
        D_800BD380[_qout].func(D_800BD380[_qout].param, D_800BD380[_qout].cbdata);
        gpu_last_func[0] = (int)D_800BD380[_qout].func;
        gpu_last_param = (int)D_800BD380[_qout].param;
        gpu_last_cbdata = D_800BD380[_qout].cbdata;
        _qout = (_qout + 1) & 0x3F;
    }
    SetIntrMask(gpu_exeque_intr_mask);
    if (_qin == _qout && !(*gpu_dma_chcr_reg & 0x1000000) && (&gpu_env_drawsync_pending)[0] && gpu_env_drawsync_cb) {
        (&gpu_env_drawsync_pending)[0] = 0;
        ((void (*)(void))gpu_env_drawsync_cb)();
    }
    return (_qin - _qout) & 0x3F;
}

/* Resets the state behind gpu_gp1_reg..gpu_dma_dpcr_reg by mode (a0 & 7): 0 and 5
   also clear D_800B9994 and D_800BD380; mode 0 then goes on to
   _version. SetIntrMask holds 0 meanwhile. */
int _reset(int a0)
{
    gpu_reset_intr_mask = SetIntrMask(0);
    _qout = 0;
    _qin = _qout;

    switch (a0 & 7) {
    case 0:
    case 5:
        *gpu_dma_chcr_reg = 0x401;
        *gpu_dma_dpcr_reg |= 0x800;
        *gpu_gp1_reg = 0;
        memset(D_800B9994, 0, 0x100);
        memset((unsigned char *)D_800BD380, 0, 0x1800);
        break;
    case 1:
    case 3:
        *gpu_dma_chcr_reg = 0x401;
        *gpu_dma_dpcr_reg |= 0x800;
        *gpu_gp1_reg = 0x2000000;
        *gpu_gp1_reg = 0x1000000;
        break;
    }

    SetIntrMask(gpu_reset_intr_mask);
    if ((a0 & 7) != 0)
        return 0;
    return _version(a0);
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
        printf(fmt_gpu_timeout, (_qin - _qout) & 0x3F,
               *gpu_gp1_reg, *gpu_dma_chcr_reg, *gpu_dma_madr_reg);
        func = gpu_last_func[0];
        param = gpu_last_param;
        cbdata = gpu_last_cbdata;
        printf(fmt_gpu_timeout_func, func, param, cbdata);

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

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", GPU_cw); /* HASM: hand-written assembly */

/* memcpy-like: copies n bytes and returns dst (0 if dst is null). */
unsigned char *func_800A2FF0(unsigned char *d, unsigned char *s, int n) {
    unsigned char *r;
    if (d == 0) {
        return 0;
    }
    r = d;
    if (n > 0) {
        do {
            *d++ = *s++;
            n--;
        } while (n > 0);
    }
    return r;
}

int rsin(int a)
{
    if (a < 0) {
        return -sin_1((-a) & 0xFFF);
    }
    return sin_1(a & 0xFFF);
}

int sin_1(int a0)
{
    if (a0 < 0x801) {
        if (a0 < 0x401) {
            return rsin_tbl[a0];
        }
        return rsin_tbl[0x800 - a0];
    }
    if (a0 < 0xC01) {
        return -rsin_tbl[a0 - 0x800];
    }
    return -rsin_tbl[0x1000 - a0];
}

int rcos(int a0)
{
    if (a0 < 0) {
        a0 = -a0;
    }
    a0 &= 0xFFF;
    if (a0 < 0x801) {
        if (a0 < 0x401) {
            return rsin_tbl[0x400 - a0];
        }
        return -rsin_tbl_minus_400[a0];
    }
    if (a0 < 0xC01) {
        return -rsin_tbl[0xC00 - a0];
    }
    return rsin_tbl_minus_c00[a0];
}

int catan(int arg0) {
    int X[14];
    int Y[14];
    int Z[14];
    int i;

    X[0] = 0x1000;
    Y[0] = arg0;
    Z[0] = 0;

    for (i = 0; i < 12; i++) {
        if (Y[i] < 0) {
            X[i + 1] = X[i] - (Y[i] >> i);
            Y[i + 1] = Y[i] + (X[i] >> i);
            Z[i + 1] = Z[i] - catan_angle_tbl[i];
        } else {
            X[i + 1] = X[i] + (Y[i] >> i);
            Y[i + 1] = Y[i] - (X[i] >> i);
            Z[i + 1] = Z[i] + catan_angle_tbl[i];
        }
    }

    return Z[12];
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_800A3264); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", InitGeom); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SquareRoot0); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", InvSquareRoot); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", VectorNormalS); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", VectorNormal); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", VectorNormalSS); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_800A3480); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", MatrixNormal); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", MulMatrix0); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", ApplyMatrixLV); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", ApplyRotMatrix); /* HASM: hand-written assembly */

void *SetMulMatrix(void *a0, void *a1)
{
    _EMIT("lw $t0, 0x0($a0)\n\t"
          "lw $t1, 0x4($a0)\n\t"
          "lw $t2, 0x8($a0)\n\t"
          "lw $t3, 0xC($a0)\n\t"
          "lw $t4, 0x10($a0)\n\t"
          "ctc2 $t0, $0\n\t"
          "ctc2 $t1, $1\n\t"
          "ctc2 $t2, $2\n\t"
          "ctc2 $t3, $3\n\t"
          "ctc2 $t4, $4\n\t"
          "lhu $t0, 0x0($a1)\n\t"
          "lw $t1, 0x4($a1)\n\t"
          "lw $t2, 0xC($a1)\n\t"
          "lui $at, 0xFFFF\n\t"
          "and $t1, $t1, $at\n\t"
          "or $t0, $t0, $t1\n\t"
          "mtc2 $t0, $0\n\t"
          "mtc2 $t2, $1\n\t"
          "nop\n\t"
          "mvmva 1, 0, 0, 3, 0\n\t"
          "lhu $t0, 0x2($a1)\n\t"
          "lw $t1, 0x8($a1)\n\t"
          "lh $t2, 0xE($a1)\n\t"
          "sll $t1, $t1, 16\n\t"
          "or $t0, $t0, $t1\n\t"
          "mfc2 $t3, $9\n\t"
          "mfc2 $t4, $10\n\t"
          "mfc2 $t5, $11\n\t"
          "mtc2 $t0, $0\n\t"
          "mtc2 $t2, $1\n\t"
          "nop\n\t"
          "mvmva 1, 0, 0, 3, 0\n\t"
          "lhu $t0, 0x4($a1)\n\t"
          "lw $t1, 0x8($a1)\n\t"
          "lw $t2, 0x10($a1)\n\t"
          "lui $at, 0xFFFF\n\t"
          "and $t1, $t1, $at\n\t"
          "or $t0, $t0, $t1\n\t"
          "mfc2 $t6, $9\n\t"
          "mfc2 $t7, $10\n\t"
          "mfc2 $t8, $11\n\t"
          "mtc2 $t0, $0\n\t"
          "mtc2 $t2, $1\n\t"
          "nop\n\t"
          "mvmva 1, 0, 0, 3, 0\n\t"
          "andi $t3, $t3, 0xFFFF\n\t"
          "sll $t6, $t6, 16\n\t"
          "or $t6, $t6, $t3\n\t"
          "andi $t5, $t5, 0xFFFF\n\t"
          "sll $t8, $t8, 16\n\t"
          "or $t8, $t8, $t5\n\t"
          "mfc2 $t0, $9\n\t"
          "mfc2 $t1, $10\n\t"
          "mfc2 $t2, $11\n\t"
          "andi $t0, $t0, 0xFFFF\n\t"
          "sll $t4, $t4, 16\n\t"
          "or $t0, $t0, $t4\n\t"
          "andi $t7, $t7, 0xFFFF\n\t"
          "sll $t1, $t1, 16\n\t"
          "or $t1, $t1, $t7\n\t"
          "ctc2 $t6, $0\n\t"
          "ctc2 $t0, $1\n\t"
          "ctc2 $t1, $2\n\t"
          "ctc2 $t8, $3\n\t"
          "ctc2 $t2, $4\n\t"
          "addu $v0, $a0, $zero");
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetMulRotMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", MulMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", MulMatrix2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetRotMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetLightMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetColorMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetTransMatrix); /* HASM: hand-written assembly */

void SetBackColor(int a0, int a1, int a2)
{
    a0 <<= 4;
    a1 <<= 4;
    a2 <<= 4;
    CTC2_3(a0, a1, a2);
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetGeomOffset); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", SetGeomScreen); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotTransPers); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotTrans); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", NormalClip); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", TransposeMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotMatrix); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotMatrixYXZ); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotMatrixX); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotMatrixY); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", RotMatrixZ); /* HASM: hand-written assembly */

/* libgte ratan2: the angle of (x, y) in 4096ths of a turn, from a table
   of the arctangent over one octant. */
long ratan2(long y, long x)
{
    long c;
    long v;
    int s1, s2;

    s2 = s1 = 0;
    if (x < 0) { s1 = 1; x = -x; }
    if (y < 0) { s2 = 1; y = -y; }
    if (x == 0 && y == 0) return 0;
    if (y < x) {
        if (y & 0x7FE00000) v = y / (x >> 10);
        else v = (y << 10) / x;
        c = ratan_tbl[v];
    } else {
        if (x & 0x7FE00000) v = x / (y >> 10);
        else v = (x << 10) / y;
        c = 1024 - ratan_tbl[v];
    }
    if (s1) c = 2048 - c;
    if (s2) c = -c;
    return c;
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", _patch_gte); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", func_800A4AB4); /* HASM: hand-written assembly */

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

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libgpu", DeliverEvent); /* HASM: hand-written assembly */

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

/* CdPosToInt: converts a BCD minute/second/frame position to a sector number. */
int CdPosToInt(unsigned char *p) {
    return ((((p[0] >> 4) * 10 + (p[0] & 0xF)) * 60 + ((p[1] >> 4) * 10 + (p[1] & 0xF))) * 75
            + ((p[2] >> 4) * 10 + (p[2] & 0xF))) - 150;
}
