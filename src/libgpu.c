#include "common.h"
#include "psyq/kernel.h"
#include "variables.h"
#include "psyq/libgpu.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "sdk_internal.h"

/* Used by this file alone; defined in another (a common in commons.c). */
/* libgpu draw queue: 64 entries of {func, param, cbdata, copied packet}. */
extern volatile GpuQueue gpu_queue[];

/* As in src/dat00/libgpu.c. */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/* Defined later in this file and called before that. */
void DMACallback(int a, int b);
int get_dx(DRAWENV *env);

extern int get_tmd_addr(int *a, int i, int *out_prim, int *out_vert, int *out_norm);
extern int get_tim_addr(u_long *p, TIM_IMAGE *out);
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern unsigned char *memcpy(unsigned char *d, unsigned char *s, int n);
extern void StartCARD2(void);
extern void StopCARD2(void);
extern void _patch_card2(void);
extern void _ExitCard(void);

/* libgpu's .bss, 0x801E13B0-0x801E150C: sys.c's packet for _clr and its
   drawing-area tail, and the 256-byte table at 0x801E13F4; then the TIM and
   TMD walkers' cursors. */
static unsigned long gpu_clr_packet[9];
static unsigned long gpu_clr_tail[8];
static unsigned char gpu_ctlbuf[0x100];
static int libgpu_bss_pad; /* FAKE(pad): four cleared bytes no code reaches, where the next object's run starts on a multiple of 8 */
static u_long *gpu_tim_addr;
static int gpu_tmd_vert;
static int gpu_tmd_norm;
static int gpu_tmd_prim;
static int gpu_tmd_nprim;

/* Used before they are defined or converted. */
extern int SetIntrMask(int arg);
extern void gpu_memset(unsigned char *p, int v, int n);
extern int _version(int);
extern int _exeque(void);
extern void set_alarm(void);
extern int get_alarm(void);
extern void InitCARD2(int mode);
extern void _patch_card(void);
extern int GetGraphType(void);
extern unsigned int get_mode(int dfe, int dtd, unsigned int tpage);
extern unsigned int get_tw(RECT *tw);
extern unsigned int get_cs(short x, short y);
extern unsigned int get_ce(short x, short y);
extern int unpack_packet(TmdPacket *s, TMD_PRIM *d);
extern void *memset(unsigned char *s, int c, int n);
extern void putchar(unsigned char c);
extern void checkRECT(const char *name, RECT *r);
extern void SetDrawEnv2(DR_ENV *outArg, DRAWENV *srcArg);

extern GpuEnv gpu_env;
extern volatile unsigned int *gpu_gp0_reg;
extern volatile unsigned int *gpu_gp1_reg;
extern volatile unsigned int *gpu_dma_madr_reg;
extern volatile unsigned int *gpu_dma_bcr_reg;
extern volatile unsigned int *gpu_dma_chcr_reg;


extern GpuDriver *gpu_driver_ptr;
extern int _param(int value);
extern void _cwc(unsigned long *p);
extern void GPU_cw(unsigned int val);
extern int _reset(int mode);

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

int puts(const char *s)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char c;

    if (p == 0)
        p = (unsigned char *)"<NULL>";

    while ((c = *p++) != 0)
        putchar(c);
    FELL_OFF(0);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", exit); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _card_info); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _card_load); /* HASM: hand-written assembly */

int _card_clear(int value) {
    _new_card();
    _card_write(value, 0x3F, 0);
    FELL_OFF(0);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _card_write); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _new_card); /* HASM: hand-written assembly */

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
int StartCARD(void) {
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
    FELL_OFF(0);
}

int StopCARD(void) {
    StopCARD2();
    _patch_card2();
    _ExitCard();
    FELL_OFF(0);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", InitCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", StartCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", StopCARD2); /* HASM: hand-written assembly */

/* The kernel patch _patch_card installs: it copies the first five words (a
   jump to the rest of this code) into the kernel's exception code, 0x28 past
   the address it reads from there, and saves where to resume in
   patch_card_resume. The rest tests bit 7 at $v1 + 0x1074 and, if set, waits
   while bit 7 at $v1 + 0x1044 is set (with $v1 the I/O base, the interrupt
   mask and the pad/card port's status), then jumps to patch_card_resume. */
INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", patch_card_hook); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_card); /* HASM: hand-written assembly */

/* The kernel patch _patch_card2 installs: it swaps the first five words (a
   call to this code's own address) with five words of the kernel's code, so
   the kernel calls here, runs its own five words, then a 200-count delay
   loop. A second _patch_card2 (StopCARD) swaps them back. */
INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", patch_card2_hook); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_card2); /* HASM: hand-written assembly */

/* A busy wait of 0x320000 turns, between the card patches; nothing calls
   it. */
INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", card_delay); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _ExitCard); /* HASM: hand-written assembly */

/* Psy-Q LoadTPage: loads a 4, 8 or 16-bit texture image at (x, y) and returns its texture page word. */
u_short LoadTPage(u_long *pix, int tp, int abr, int x, int y, int w, int h) {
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
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}

/* LoadClut: uploads a 256-entry palette and returns its id. */
u_short LoadClut(u_long *data, int x, int y)
{
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y);
}

/* LoadClut2: as LoadClut for a 16-entry palette. */
u_short LoadClut2(u_long *data, int x, int y)
{
    RECT rect;
    rect.w = 0x10;
    rect.x = x;
    rect.y = y;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y) & 0xFFFF;
}

/* SetDefDrawEnv: drawing area from the arguments, dithering on, no clear. */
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
u_short GetTPage(int tp, int abr, int x, int y)
{
    return (GetGraphType() == 1 || GetGraphType() == 2)
        ? (((tp & 3) << 9) | ((abr & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3FF) >> 6))
        : (((tp & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2));
}

/* Packs a colour-lookup-table id from a frame buffer position: the y
   coordinate in the upper bits, x in units of 16 in the lower six. */
u_short GetClut(int x, int y) {
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}

void DumpTPage(u_short tpage)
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

void DumpClut(u_short value) {
    GPU_printf("clut: (%d,%d)\n", (value & 0x3F) * 0x10,
               (unsigned int) (value & 0xFFFF) >> 6);
}

/* The link field of a packet tag holds only the low 24 bits of an address;
   these three recover, test and set it. */
void *NextPrim(void *tag) {
    return (void *)((*(int *)tag & 0xFFFFFF) | 0x80000000);
}

int IsEndPrim(void *tag) {
    return (*(int *)tag & 0xFFFFFF) == 0xFFFFFF;
}

/* AddPrim: link a packet in at the head of an ordering-table entry. */
void AddPrim(void *ot, void *p) {
    addPrim(ot, p);
}

/* AddPrims: link the chain p0..p1 in at the head of an ordering-table entry. */
void AddPrims(void *ot, void *p0, void *p1) {
    setaddr(p1, getaddr(ot));
    setaddr(ot, p0);
}

void CatPrim(void *tag, void *address) {
    *(int *)tag = (*(int *)tag & 0xFF000000) | ((int)address & 0xFFFFFF);
}

void TermPrim(void *p) {
    *(int *)p |= 0xFFFFFF;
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
    setlen(p, 1);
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
void SetDrawLoad(DR_LOAD *p, RECT *r) {
    int n = (r->w * r->h + 1) / 2;
    int len = n + 4;
    if ((unsigned)n >= 13)
        len = 0;
    setlen(p, len);
    p->code[0] = 0xA0000000;
    p->code[1] = *(unsigned int *)&r->x;
    p->code[2] = *(unsigned int *)&r->w;
    p->code[len - 1] = 0x1000000;
}

/* MargePrim: append p1 to p0 when the combined packet stays within 16 words;
   returns 0 on success, -1 otherwise. */
int MargePrim(void *p0, void *p1) {
    int n = ((P_TAG *)p0)->len + ((P_TAG *)p1)->len + 1;
    if (n > 16) {
        return -1;
    }
    ((P_TAG *)p0)->len = n;
    *(unsigned int *)p1 = 0;
    return 0;
}

void DumpDrawEnv(DRAWENV *env) {
    GPU_printf("clip (%3d,%3d)-(%d,%d)\n", env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    GPU_printf("ofs  (%3d,%3d)\n", env->ofs[0], env->ofs[1]);
    GPU_printf("tw   (%d,%d)-(%d,%d)\n", env->tw.x, env->tw.y, env->tw.w, env->tw.h);
    GPU_printf("dtd   %d\n", env->dtd);
    GPU_printf("dfe   %d\n", env->dfe);

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        GPU_printf("tpage: (%d,%d,%d,%d)\n",
                   (env->tpage >> 9) & 3,
                   (env->tpage >> 7) & 3,
                   (env->tpage << 6) & 0x7C0,
                   (env->tpage << 3) & 0x300);
    } else {
        GPU_printf("tpage: (%d,%d,%d,%d)\n",
                   (env->tpage >> 7) & 3,
                   (env->tpage >> 5) & 3,
                   (env->tpage << 6) & 0x7C0,
                   ((env->tpage << 4) & 0x100) + ((env->tpage >> 2) & 0x200));
    }
}

void DumpDispEnv(DISPENV *env)
{
    GPU_printf("disp   (%3d,%3d)-(%d,%d)\n", env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    GPU_printf("screen (%3d,%3d)-(%d,%d)\n", env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    GPU_printf("isinter %d\n", env->isinter);
    GPU_printf("isrgb24 %d\n", env->isrgb24);
}

/* libgpu's .data, 0x801DCDC0-0x801DCF38: sys.c's, defined where its
   version string falls among the literals of the functions around it. */
void _addque(int (*)(), unsigned long *, int);
int _clr(RECT *, unsigned long);
void _ctl(unsigned int);
int _cwb(unsigned int *, int);
int _drs(RECT *, unsigned int *);
int _dws(RECT *, unsigned long *);
unsigned char _getctl(int);
int _otc(unsigned int *, int);
int _status(void);
int _sync(int);
/* The driver table: sys.c's version string and its fifteen low-level routines. */
GpuDriver gpu_driver_tbl = {
    "$Id: sys.c,v 1.129 1996/12/25 03:36:20 noda Exp $",
    {
        (int (*)())_addque, (int (*)())_addque2, (int (*)())_clr, (int (*)())_ctl,
        (int (*)())_cwb, (int (*)())_cwc, (int (*)())_drs, (int (*)())_dws,
        (int (*)())_exeque, (int (*)())_getctl, (int (*)())_otc, (int (*)())_param,
        (int (*)())_reset, (int (*)())_status, (int (*)())_sync,
    },
};
GpuDriver *gpu_driver_ptr = &gpu_driver_tbl;                /* -> gpu_driver_tbl */
int (*GPU_printf)(const char *fmt, ...) = (int (*)(const char *, ...))printf;                  /* print hook, -> printf at 0x801D0F60 */
GpuEnv gpu_env = { 0 };
int gpu_fb_w_tbl[5] = { 0x400, 0x400, 0x400, 0x400, 0x400 };
int gpu_fb_h_tbl[7] = { 0x200, 0x400, 0x400, 0x200, 0x400, 0x04FFFFFF, 0x80000000 };
int gpu_move_packet_args[1] = { 0 };                    /* last three words of MoveImage's packet */
unsigned int gpu_move_packet_dst = 0;
unsigned int gpu_move_packet_size = 0;
char gpu_ot_end_prim[20] = { -1, -1, -1, 4 };
volatile unsigned int *gpu_gp0_reg = (volatile unsigned int *)0x1F801810;
volatile unsigned int *gpu_gp1_reg = (volatile unsigned int *)0x1F801814;
volatile unsigned int *gpu_dma_madr_reg = (volatile unsigned int *)0x1F8010A0;
volatile unsigned int *gpu_dma_bcr_reg = (volatile unsigned int *)0x1F8010A4;
volatile unsigned int *gpu_dma_chcr_reg = (volatile unsigned int *)0x1F8010A8;
volatile unsigned int *gpu_otc_madr_reg = (volatile unsigned int *)0x1F8010E0;    /* 0x1F8010E0  DMA 6 (ordering table) address */
volatile unsigned int *gpu_otc_bcr_reg = (volatile unsigned int *)0x1F8010E4;    /* 0x1F8010E4  DMA 6 block control */
volatile unsigned int *gpu_otc_chcr_reg = (volatile unsigned int *)0x1F8010E8;    /* 0x1F8010E8  DMA 6 channel control */
volatile unsigned int *gpu_dma_dpcr_reg = (volatile unsigned int *)0x1F8010F0;    /* 0x1F8010F0  DMA control */
volatile int gpu_last_func[1] = { 0 };
volatile int gpu_last_param = 0;
volatile int gpu_last_cbdata = 0;
unsigned int gpu_unused_word = 0; /* nothing refers to these bytes */
volatile int _qin = 0;
volatile int _qout = 0;
int gpu_addque_intr_mask = 0;
int gpu_exeque_intr_mask = 0;
int gpu_reset_intr_mask = 0;
int gpu_alarm_vsync = 0;
int gpu_alarm_count = 0;

/* libgte's: InitGeom keeps its return address in the first word. */
unsigned int gte_init_saved_ra[4] = { 0 };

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
        printf("ResetGraph:jtb=%08x,env=%08x\n", &gpu_driver_tbl, &gpu_env.type);
    case 5:
        p = &gpu_env.type;
        gpu_memset(p, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned int)gpu_driver_ptr & 0xFFFFFF);
        v = _reset(mode);
        *p = v;
        i = (v & 0xFF) << 2;
        gpu_env.que = 1;
        gpu_env.w = *(int *)((char *)gpu_fb_w_tbl + i);
        gpu_env.h = *(int *)((char *)gpu_fb_h_tbl + i);
        gpu_memset(p + 0x10, -1, 0x5C);
        gpu_memset(p + 0x6C, -1, 0x14);
        return *p;
    default:
        if (gpu_env.debug >= 2)
            GPU_printf("ResetGraph(%d)...\n", mode);
        return gpu_driver_ptr->call[12](1);
    }
}

int SetGraphReverse(int mode)
{
    unsigned char *p;
    unsigned char old;
    int ret;

    p = &gpu_env.reverse;
    old = *p;
    if (gpu_env.debug >= 2)
        GPU_printf("SetGraphReverse(%d)...\n", mode);
    *p = mode;
    ret = gpu_driver_ptr->call[9](8);
    ret |= *p ? 0x8000080 : 0x8000000;
    gpu_driver_ptr->call[3](ret);
    if (gpu_env.type == 2)
        gpu_driver_ptr->call[3](gpu_env.reverse ? 0x20000501 : 0x20000504);
    return old;
}

int SetGraphDebug(int arg0) {
    unsigned char *p;
    int old;

    p = &gpu_env.debug;
    old = *p;
    *p = arg0;
    if ((arg0 & 0xFF) != 0) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", arg0 & 0xFF, gpu_env.type, gpu_env.reverse);
    }
    return old;
}

int SetGraphQueue(int que)
{
    unsigned char *p = &gpu_env.que;
    int old = *p;

    if (gpu_env.debug >= 2)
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
    return gpu_env.type;
}

int GetGraphDebug(void) {
    return gpu_env.debug;
}

u_int DrawSyncCallback(void (*arg)(void))
{
    int old;

    if (gpu_env.debug >= 2) {
        GPU_printf("DrawSyncCallback(%08x)...\n", arg);
    }

    old = gpu_env.drawsync_cb;
    gpu_env.drawsync_cb = (int)arg;
    return old;
}

void SetDispMask(int arg)
{
    unsigned char *p;

    p = &gpu_env.debug;
    if (*p >= 2) {
        GPU_printf("SetDispMask(%d)...\n", arg);
    }
    if (arg == 0) {
        gpu_memset(p + 0x6A, -1, 0x14);
    }
    gpu_driver_ptr->call[3](arg ? 0x3000000 : 0x3000001);
}

int DrawSync(int arg)
{
    if (gpu_env.debug >= 2) {
        GPU_printf("DrawSync(%d)...\n", arg);
    }
    gpu_driver_ptr->call[14](arg);
    FELL_OFF(0);
}

/* Reports a rectangle that falls outside the frame buffer, by debug level. */
void checkRECT(const char *name, RECT *r)
{
    switch (gpu_env.debug) {
    case 1:
        if (r->w > gpu_env.w ||
            r->w + r->x > gpu_env.w ||
            r->y > gpu_env.h ||
            r->y + r->h > gpu_env.h ||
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

int ClearImage(RECT *r, u_char a1, u_char a2, u_char a3)
{
    checkRECT("ClearImage", r);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], r, 8,
        (a3 << 16) | (a2 << 8) | a1);
}

/* Fills a frame-buffer rectangle with a colour, as ClearImage but with the
   command's top bit set. */
int ClearImage2(RECT *a0, u_char a1, u_char a2, u_char a3)
{
    checkRECT("ClearImage", a0);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], a0, 8,
        0x80000000 | (a3 << 16) | (a2 << 8) | a1);
}

int LoadImage(RECT *rect, u_long *data) {
    GpuDriver *driver;

    checkRECT("LoadImage", rect);
    driver = gpu_driver_ptr;
    driver->call[1](driver->call[7], rect, 8, data);
    FELL_OFF(0);
}

int StoreImage(RECT *rect, u_long *data)
{
    GpuDriver *d;

    checkRECT("StoreImage", rect);
    d = gpu_driver_ptr;
    d->call[1](d->call[6], rect, 8, data);
    FELL_OFF(0);
}


/* Copies a frame-buffer rectangle to (x, y); returns -1 for an empty one.
   The move packet's last three words are gpu_move_packet_args[0..2]. */
int MoveImage(RECT *rect, int x, int y)
{
    checkRECT("MoveImage", rect);
    if (rect->w == 0 || rect->h == 0)
        return -1;
    gpu_move_packet_args[0] = *(int *)&rect->x;
    gpu_move_packet_args[1] = (y << 16) | (x & 0xFFFF);
    gpu_move_packet_args[2] = *(int *)&rect->w;
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], gpu_move_packet_args - 2, 0x14, 0);
}

/* Links an ordering table front to back and terminates it. */
u_long *ClearOTag(u_long *ot, int n)
{
    if (gpu_env.debug >= 2)
        GPU_printf("ClearOTag(%08x,%d)...\n", ot, n);

    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

u_long *ClearOTagR(u_long *ot, int n)
{
    if (gpu_env.debug >= 2)
    {
        GPU_printf("ClearOTagR(%08x,%d)...\n", ot, n);
    }
    gpu_driver_ptr->call[10](ot, n);
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

void DrawPrim(void *p) {
    int n = ((P_TAG *)p)->len;
    gpu_driver_ptr->call[14](0);
    gpu_driver_ptr->call[4]((u32 *)p + 1, n);
}

void DrawOTag(u_long *ot)
{
    if (gpu_env.debug >= 2)
        GPU_printf("DrawOTag(%08x)...\n", ot);
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], ot, 0, 0);
}

DRAWENV *PutDrawEnv(DRAWENV *env)
{

    if (gpu_env.debug >= 2)
        GPU_printf("PutDrawEnv(%08x)...\n", env);
    SetDrawEnv2(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], &env->dr_env, 0x40, 0);
    gpu_env.drawenv = *env;
    return env;
}

void DrawOTagEnv(u_long *ot, DRAWENV *env) {
    DR_ENV *s0;
    DR_ENV *arg1;
    int arg2;
    int mask;
    int old;
    GpuDriver *g;

    if (gpu_env.debug >= 2) {
        GPU_printf("DrawOTagEnv(%08x,&08x)...\n", ot, env);
    }

    s0 = &env->dr_env;
    SetDrawEnv2(s0, env);

    mask = (u32)ot & 0xFFFFFF;
    arg1 = s0;
    arg2 = 0x40;
    old = env->dr_env.tag;
    old = old & 0xFF000000;
    g = gpu_driver_ptr;
    env->dr_env.tag = old | mask;

    g->call[1](g->call[5], arg1, arg2, 0);

    gpu_env.drawenv = *env;
}

DRAWENV *GetDrawEnv(DRAWENV *arg) {
    memcpy((unsigned char *)arg, (unsigned char *)&gpu_env.drawenv, 0x5C);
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

    if (gpu_env.debug >= 2)
        GPU_printf("PutDispEnv(%08x)...\n", env);

    gpu_driver_ptr->call[3](((unsigned)(gpu_env.type - 1) < 2 ?
        ((env->disp.y & 0xFFF) << 12) | (get_dx((DRAWENV *)env) & 0xFFF) :
        ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF)) | 0x05000000);

    if (gpu_env.dispenv.screen.x != env->screen.x ||
        gpu_env.dispenv.screen.y != env->screen.y ||
        gpu_env.dispenv.screen.w != env->screen.w ||
        gpu_env.dispenv.screen.h != env->screen.h) {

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

    if (*(int *)&gpu_env.dispenv.isinter != *(int *)&env->isinter ||
        gpu_env.dispenv.disp.x != env->disp.x ||
        gpu_env.dispenv.disp.y != env->disp.y ||
        gpu_env.dispenv.disp.w != env->disp.w ||
        gpu_env.dispenv.disp.h != env->disp.h) {

        env->pad0 = GetVideoMode();
        if (env->pad0 == 1)
            flags |= 8;
        if (env->isrgb24)
            flags |= 0x10;
        if (env->isinter)
            flags |= 0x20;
        if (gpu_env.reverse)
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

    memcpy((unsigned char *)&gpu_env.dispenv, (unsigned char *)env, 0x14);
    return env;
}

DISPENV *GetDispEnv(DISPENV *arg) {
    memcpy((unsigned char *)arg, (unsigned char *)&gpu_env.dispenv, 0x14);
    return arg;
}

/* Calls entry 13 of the driver table and returns the top bit of its result. */
int GetODE(void) {
    return (unsigned int)gpu_driver_ptr->call[13]() >> 31;
}

/* SetTexWindow: packet that sets the texture window. */
void SetTexWindow(DR_TWIN *p, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_tw(tw);
    p->code[1] = 0;
}

/* SetDrawArea: packet that sets the drawing area to rect. */
void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

/* SetDrawOffset: packet that sets the drawing offset to at. */
void SetDrawOffset(DR_OFFSET *p, u_short *at) {
    setlen(p, 2);
    p->code[0] = get_ofs(at[0], at[1]);
    p->code[1] = 0;
}

/* SetDrawMask-style packet: a GP0 0xE6 word; a sets bit 1, b sets bit 0. */
void SetPriority(DR_PRIO *p, int a, int b) {
    unsigned int v;
    setlen(p, 2);
    v = 0xE6000000;
    if (a) {
        v |= 2;
    }
    if (b) {
        v |= 1;
    }
    p->code[0] = v;
    p->code[1] = 0;
}

/* SetDrawMode: packet that sets the drawing mode and texture window. */
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = get_tw(tw);
}

void SetDrawEnv(DR_ENV *arg0, DRAWENV *arg1)
{
    DRAWENV   *s0;
    DR_ENV *s1;
    unsigned short v[4];
    unsigned int tmp;
    int idx;

    s0 = (DRAWENV *)arg1;
    s1 = (DR_ENV *)arg0;

    s1->code[0] = get_cs(s0->clip.x, s0->clip.y);
    s1->code[1] = get_ce((short)(s0->clip.w + s0->clip.x - 1),
                           (short)(s0->clip.y + s0->clip.h - 1));
    s1->code[2] = get_ofs(s0->ofs[0], s0->ofs[1]);

    s1->code[3] = get_mode(s0->dfe, s0->dtd, s0->tpage);
    s1->code[4] = get_tw(&s0->tw);
    s1->code[5] = 0xE6000000;

    idx = 7;
    if (s0->isbg) {
        v[0] = s0->clip.x;
        v[1] = s0->clip.y;
        v[2] = s0->clip.w;
        v[3] = s0->clip.h;

        v[2] = (short)v[2] < 0 ? 0 :
               ((short)v[2] > gpu_env.w - 1 ? gpu_env.w - 1 : (short)v[2]);
        v[3] = (short)v[3] < 0 ? 0 :
               ((short)v[3] > gpu_env.h - 1 ? gpu_env.h - 1 : (short)v[3]);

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
    setlen(s1, idx - 1);
}

/* Builds the drawing-environment packet for env at out: draw area, offset,
   mode, texture window and, when env->isbg is set, a fill of the area with
   the clear colour. */
void SetDrawEnv2(DR_ENV *outArg, DRAWENV *srcArg)
{
    DRAWENV *src = srcArg;
    DR_ENV *out = outArg;
    unsigned short coords[4];
    int n;

    out->code[0] = get_cs(src->clip.x, src->clip.y);
    out->code[1] = get_ce((short)(src->clip.w + src->clip.x - 1),
                    (short)(src->clip.y + src->clip.h - 1));
    out->code[2] = get_ofs(src->ofs[0], src->ofs[1]);
    out->code[3] = get_mode(src->dfe, src->dtd, src->tpage);
    out->code[4] = get_tw(&src->tw);
    out->code[5] = 0xE6000000;

    n = 7;
    if (src->isbg) {
        coords[0] = src->clip.x;
        coords[1] = src->clip.y;
        coords[2] = src->clip.w;
        coords[3] = src->clip.h;

        coords[2] = (short)coords[2] < 0 ? 0 :
                    ((short)coords[2] > gpu_env.w - 1 ? gpu_env.w - 1 : coords[2]);
        coords[3] = (short)coords[3] < 0 ? 0 :
                    ((short)coords[3] > gpu_env.h - 1 ? gpu_env.h - 1 : coords[3]);

        if ((coords[0] & 0x3F) != 0 || (coords[2] & 0x3F) != 0) {
            coords[0] -= src->ofs[0];
            coords[1] -= src->ofs[1];
            ((unsigned int *)out)[n] = 0x60000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            ((unsigned int *)out)[n] = *(unsigned int *)&coords[0];
            n++;
            ((unsigned int *)out)[n] = *(unsigned int *)&coords[2];
            n++;
            coords[0] += src->ofs[0];
            coords[1] += src->ofs[1];
        } else {
            ((unsigned int *)out)[n] = 0x02000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            ((unsigned int *)out)[n] = *(unsigned int *)&coords[0];
            n++;
            ((unsigned int *)out)[n] = *(unsigned int *)&coords[2];
            n++;
        }
    }

    setlen(out, n - 1);
}

unsigned int get_mode(int dfe, int dtd, unsigned int tpage) {
    unsigned int v0;
    unsigned int v1;
    v0 = (unsigned)(gpu_env.type - 1) < 2;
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
    
    x = (x < 0) ? 0 : (x > gpu_env.w - 1 ? gpu_env.w - 1 : x);
    y = (y < 0) ? 0 : (y > gpu_env.h - 1 ? gpu_env.h - 1 : y);
    if ((unsigned)(gpu_env.type - 1) < 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Drawing-area bottom-right command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_ce(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > gpu_env.w - 1 ? gpu_env.w - 1 : x);
    y = (y < 0) ? 0 : (y > gpu_env.h - 1 ? gpu_env.h - 1 : y);
    if ((unsigned)(gpu_env.type - 1) < 2)
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

unsigned int get_ofs(short x, short y)
{
    if ((unsigned)(gpu_env.type - 1) < 2u)
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

unsigned int get_tw(RECT *tw)
{
    int t[4];

    if (tw != 0) {
        t[0] = (tw->x & 0xFF) >> 3;
        t[2] = (-tw->w & 0xFF) >> 3;
        t[1] = (tw->y & 0xFF) >> 3;
        t[3] = (-tw->h & 0xFF) >> 3;

        return (t[1] << 15) | 0xE2000000 | (t[0] << 10) | (t[3] << 5) | t[2];
    }

    return 0;
}

/* The x of env's draw area in frame-buffer terms: mirrored when the display
   is reversed, and halved on the GPU types that need it. */
int get_dx(DRAWENV *env)
{
    int r;
    switch (gpu_env.type) {
    case 1:
        if (gpu_env.reverse) {
            r = 1024 - env->clip.x - env->clip.w;
            return r;
        }
        break;
    case 2:
        if (gpu_env.reverse)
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
    rect->w = CLAMP(rect->w, 0, gpu_env.w - 1);
    rect->h = CLAMP(rect->h, 0, gpu_env.h - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        gpu_clr_packet[0] = ((unsigned long)gpu_clr_tail & 0xFFFFFF) | 0x08000000;
        gpu_clr_packet[1] = 0xE3000000;
        gpu_clr_packet[2] = 0xE4FFFFFF;
        gpu_clr_packet[3] = 0xE5000000;
        gpu_clr_packet[4] = 0xE6000000;
        gpu_clr_packet[5] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        gpu_clr_packet[6] = (color & 0xFFFFFF) | 0x60000000;
        gpu_clr_packet[7] = *(unsigned long *)&rect->x;
        gpu_clr_packet[8] = *(unsigned long *)&rect->w;
        gpu_clr_tail[0] = 0x3FFFFFF;
        gpu_clr_tail[1] = _param(3) | 0xE3000000;
        gpu_clr_tail[2] = _param(4) | 0xE4000000;
        gpu_clr_tail[3] = _param(5) | 0xE5000000;
    } else {
        gpu_clr_packet[0] = 0x5FFFFFF;
        gpu_clr_packet[1] = 0xE6000000;
        gpu_clr_packet[2] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        gpu_clr_packet[3] = (color & 0xFFFFFF) | 0x02000000;
        gpu_clr_packet[4] = *(unsigned long *)&rect->x;
        gpu_clr_packet[5] = *(unsigned long *)&rect->w;
    }
    _cwc(gpu_clr_packet);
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
    rect->w = CLAMP(rect->w, 0, gpu_env.w);
    rect->h = CLAMP(rect->h, 0, gpu_env.h);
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

int _drs(RECT *s, unsigned int *dst) {
    int prod;
    int half;
    int rem;
    int q;

    set_alarm();

    s->w = CLAMP(s->w, 0, gpu_env.w);
    s->h = CLAMP(s->h, 0, gpu_env.h);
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
    *gpu_gp0_reg = *(unsigned int *)&s->x;
    *gpu_gp0_reg = *(unsigned int *)&s->w;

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
    gpu_ctlbuf[value >> 24] = (signed char) value;
}

unsigned char _getctl(int index) {
    return gpu_ctlbuf[index];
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
    gpu_env.drawsync_pending = 1;
    if (gpu_env.que == 0 ||
        (_qin == _qout && !(*gpu_dma_chcr_reg & 0x1000000) && gpu_env.drawsync_cb == 0)) {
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
            gpu_queue[_qin].buf[i] = p[i];
        gpu_queue[_qin].param = (unsigned long *)gpu_queue[_qin].buf;
    } else {
        gpu_queue[_qin].param = param;
    }
    gpu_queue[_qin].cbdata = cbdata;
    gpu_queue[_qin].func = func;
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
        if (((_qout + 1) & 0x3F) == _qin && gpu_env.drawsync_cb == 0)
            DMACallback(2, 0);
        while (!(*gpu_gp1_reg & 0x4000000))
            ;
        gpu_queue[_qout].func(gpu_queue[_qout].param, gpu_queue[_qout].cbdata);
        gpu_last_func[0] = (int)gpu_queue[_qout].func;
        gpu_last_param = (int)gpu_queue[_qout].param;
        gpu_last_cbdata = gpu_queue[_qout].cbdata;
        _qout = (_qout + 1) & 0x3F;
    }
    SetIntrMask(gpu_exeque_intr_mask);
    if (_qin == _qout && !(*gpu_dma_chcr_reg & 0x1000000) && gpu_env.drawsync_pending && gpu_env.drawsync_cb) {
        gpu_env.drawsync_pending = 0;
        ((void (*)(void))gpu_env.drawsync_cb)();
    }
    return (_qin - _qout) & 0x3F;
}

/* Psy-Q ResetGraph: resets the GPU and its DMA state according to mode (0 also runs the full reset step); returns that step's code for mode 0, else 0. */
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
        gpu_memset(gpu_ctlbuf, 0, 0x100);
        gpu_memset((unsigned char *)gpu_queue, 0, 0x1800);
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

/* Fills n bytes forward from p with v. libgpu's own copy of the byte fill;
   its twins in the other programs are named memset, but this program also
   links libc's memset, which has the name. */
// name?: memset (a second memset in this program; the copies cannot share the name)
void gpu_memset(unsigned char *p, int v, int n) {
    while (n--) {
        *p++ = v;
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", GPU_cw); /* HASM: hand-written assembly */

/* memcpy-like: copies n bytes and returns dst (0 if dst is null). */
unsigned char *memcpy(unsigned char *d, unsigned char *s, int n) {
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

int OpenTIM(u_long *addr) {
    gpu_tim_addr = addr;
    return 0;
}

/* Describes the TIM at the read address in *timimg and moves the address
   past it; 0 if there is no TIM there. */
TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg)
{
    int size;

    if ((size = get_tim_addr(gpu_tim_addr, timimg)) == -1)
        return 0;
    gpu_tim_addr += size;
    return timimg;
}

/* Passes its own two arguments straight through and adds three pointers. */
int OpenTMD(u_long *a, int b) {
    gpu_tmd_nprim = get_tmd_addr((int *)a, b, &gpu_tmd_prim, &gpu_tmd_vert, &gpu_tmd_norm);
    FELL_OFF(0);
}

/* Unpacks the next primitive of the open TMD object into *tmdprim, with its
   vertices and normals looked up in the object's tables; 0 for a type it
   does not read. */
TMD_PRIM *ReadTMD(TMD_PRIM *tmdprim)
{
    int r;
    SVECTOR *n;
    SVECTOR *v;

    r = unpack_packet((TmdPacket *)gpu_tmd_prim, tmdprim);
    if (r < 0)
        return 0;

    /* gpu_tmd_vert / gpu_tmd_norm are declared int in scope; they hold pointers,
       so they are fetched and re-used through local pointer variables. */
    v = (SVECTOR *)gpu_tmd_vert;
    n = (SVECTOR *)gpu_tmd_norm;

    tmdprim->v_ofs = v;
    tmdprim->n_ofs = n;

    tmdprim->n0.vx = n[tmdprim->norm0].vx;
    tmdprim->n0.vy = n[tmdprim->norm0].vy;
    tmdprim->n0.vz = n[tmdprim->norm0].vz;
    tmdprim->n1.vx = n[tmdprim->norm1].vx;
    tmdprim->n1.vy = n[tmdprim->norm1].vy;
    tmdprim->n1.vz = n[tmdprim->norm1].vz;
    tmdprim->n2.vx = n[tmdprim->norm2].vx;
    tmdprim->n2.vy = n[tmdprim->norm2].vy;
    tmdprim->n2.vz = n[tmdprim->norm2].vz;

    gpu_tmd_prim = gpu_tmd_prim + r;

    tmdprim->n3.vx = n[tmdprim->norm3].vx;
    tmdprim->n3.vy = n[tmdprim->norm3].vy;
    tmdprim->n3.vz = n[tmdprim->norm3].vz;

    tmdprim->x0.vx = v[tmdprim->vert0].vx;
    tmdprim->x0.vy = v[tmdprim->vert0].vy;
    tmdprim->x0.vz = v[tmdprim->vert0].vz;
    tmdprim->x1.vx = v[tmdprim->vert1].vx;
    tmdprim->x1.vy = v[tmdprim->vert1].vy;
    tmdprim->x1.vz = v[tmdprim->vert1].vz;
    tmdprim->x2.vx = v[tmdprim->vert2].vx;
    tmdprim->x2.vy = v[tmdprim->vert2].vy;
    tmdprim->x2.vz = v[tmdprim->vert2].vz;
    tmdprim->x3.vx = v[tmdprim->vert3].vx;
    tmdprim->x3.vy = v[tmdprim->vert3].vy;
    tmdprim->x3.vz = v[tmdprim->vert3].vz;

    return tmdprim;
}

int get_tim_addr(u_long *p, TIM_IMAGE *out)
{
    unsigned w;
    unsigned w2;
    int n;
    int v;

    if (*p++ != 0x10)
        return -1;

    out->mode = *p++;

    v = GetGraphDebug();
    if (v == 2)
        printf("id  =%08x\n", 0x10);

    v = GetGraphDebug();
    if (v == 2)
        printf("mode=%08x\n", out->mode);

    v = GetGraphDebug();
    if (v == 2)
        printf("timaddr=%08x\n", (int)p);

    if (out->mode & 8) {
        w = *p;
        out->crect = (RECT *)(p + 1);
        out->caddr = p + 3;
        n = w >> 2;
        p += n;
    } else {
        n = 0;
        out->crect = 0;
        out->caddr = 0;
    }

    w2 = *p;
    out->prect = (RECT *)(p + 1);
    out->paddr = p + 3;
    w2 >>= 2;
    w2 += 2;
    return n + w2;
}

int get_tmd_addr(int *a, int i, int *out_prim, int *out_vert, int *out_norm)
{
    TmdObject *base;
    TmdObject *p;

    base = (TmdObject *)(a + 3);
    if (GetGraphDebug() == 2)
        printf("analizing TMD...\n");
    if (GetGraphDebug() == 2)
        printf("\tid=%08X, flags=%d, nobj=%d, objid=%d\n", a[0], a[1], a[2], i);
    if (GetGraphDebug() == 2)
        printf("\tvert=%08X, nvert=%d\n", base[i].vert_top, base[i].n_vert);
    if (GetGraphDebug() == 2)
        printf("\tnorm=%08X, nnorm=%d\n", base[i].normal_top, base[i].n_normal);
    if (GetGraphDebug() == 2)
        printf("\tprim=%08X, nprim=%d\n", base[i].prim_top, base[i].n_prim);

    /* FAKE(expr): the object's address in int arithmetic, the offset first;
       &base[i] swaps the add's operands */
    p = (TmdObject *)(i * sizeof(TmdObject) + (int)base);
    *out_vert = (int)base + p->vert_top;
    *out_norm = (int)base + p->normal_top;
    *out_prim = (int)base + p->prim_top;
    return p->n_prim;
}

/* libgpu's TMD reader: copies one primitive at s into the fixed layout at d
   (cleared first), by primitive type, repeating a colour or normal the type
   has only once; at debug level 2 it prints the type. Returns the
   primitive's size in bytes, or -1 for an unknown type. */
int unpack_packet(TmdPacket *s, TMD_PRIM *d)
{
    memset((unsigned char *)d, 0, sizeof(TMD_PRIM));
    switch ((d->id = s->id) & 0xFDFFFFFF) {
    case 0x20000304:
        if (GetGraphDebug() == 2)
            printf("F3L ");
        d->r0 = s->f3l.r0;
        d->g0 = s->f3l.g0;
        d->b0 = s->f3l.b0;
        d->r1 = s->f3l.r0;
        d->g1 = s->f3l.g0;
        d->b1 = s->f3l.b0;
        d->r2 = s->f3l.r0;
        d->g2 = s->f3l.g0;
        d->b2 = s->f3l.b0;
        d->vert0 = s->f3l.vert0;
        d->vert1 = s->f3l.vert1;
        d->vert2 = s->f3l.vert2;
        d->norm0 = s->f3l.norm0;
        d->norm1 = s->f3l.norm0;
        d->norm2 = s->f3l.norm0;
        return 0x10;
    case 0x30000406:
        if (GetGraphDebug() == 2)
            printf("G3L ");
        d->r0 = s->g3l.r0;
        d->g0 = s->g3l.g0;
        d->b0 = s->g3l.b0;
        d->r1 = s->g3l.r0;
        d->g1 = s->g3l.g0;
        d->b1 = s->g3l.b0;
        d->r2 = s->g3l.r0;
        d->g2 = s->g3l.g0;
        d->b2 = s->g3l.b0;
        d->vert0 = s->g3l.vert0;
        d->vert1 = s->g3l.vert1;
        d->vert2 = s->g3l.vert2;
        d->norm0 = s->g3l.norm0;
        d->norm1 = s->g3l.norm1;
        d->norm2 = s->g3l.norm2;
        return 0x14;
    case 0x24000507:
        if (GetGraphDebug() == 2)
            printf("FT3L ");
        d->tpage = s->ft3l.tpage;
        d->clut = s->ft3l.clut;
        d->u0 = s->ft3l.u0;
        d->v0 = s->ft3l.v0;
        d->u1 = s->ft3l.u1;
        d->v1 = s->ft3l.v1;
        d->u2 = s->ft3l.u2;
        d->v2 = s->ft3l.v2;
        d->vert0 = s->ft3l.vert0;
        d->vert1 = s->ft3l.vert1;
        d->vert2 = s->ft3l.vert2;
        d->norm0 = s->ft3l.norm0;
        d->norm1 = s->ft3l.norm0;
        d->norm2 = s->ft3l.norm0;
        return 0x18;
    case 0x34000609:
        if (GetGraphDebug() == 2)
            printf("GT3L ");
        d->tpage = s->gt3l.tpage;
        d->clut = s->gt3l.clut;
        d->u0 = s->gt3l.u0;
        d->v0 = s->gt3l.v0;
        d->u1 = s->gt3l.u1;
        d->v1 = s->gt3l.v1;
        d->u2 = s->gt3l.u2;
        d->v2 = s->gt3l.v2;
        d->vert0 = s->gt3l.vert0;
        d->vert1 = s->gt3l.vert1;
        d->vert2 = s->gt3l.vert2;
        d->norm0 = s->gt3l.norm0;
        d->norm1 = s->gt3l.norm1;
        d->norm2 = s->gt3l.norm2;
        return 0x1C;
    case 0x21010304:
        if (GetGraphDebug() == 2)
            printf("F3 ");
        d->r0 = s->f3.r0;
        d->g0 = s->f3.g0;
        d->b0 = s->f3.b0;
        d->r1 = s->f3.r0;
        d->g1 = s->f3.g0;
        d->b1 = s->f3.b0;
        d->r2 = s->f3.r0;
        d->g2 = s->f3.g0;
        d->b2 = s->f3.b0;
        d->vert0 = s->f3.vert0;
        d->vert1 = s->f3.vert1;
        d->vert2 = s->f3.vert2;
        return 0x10;
    case 0x31010506:
        if (GetGraphDebug() == 2)
            printf("G3 ");
        d->r0 = s->g3.r0;
        d->g0 = s->g3.g0;
        d->b0 = s->g3.b0;
        d->r1 = s->g3.r1;
        d->g1 = s->g3.g1;
        d->b1 = s->g3.b1;
        d->r2 = s->g3.r2;
        d->g2 = s->g3.g2;
        d->b2 = s->g3.b2;
        d->vert0 = s->g3.vert0;
        d->vert1 = s->g3.vert1;
        d->vert2 = s->g3.vert2;
        return 0x18;
    case 0x25010607:
        if (GetGraphDebug() == 2)
            printf("FT3 ");
        d->tpage = s->ft3.tpage;
        d->clut = s->ft3.clut;
        d->u0 = s->ft3.u0;
        d->v0 = s->ft3.v0;
        d->u1 = s->ft3.u1;
        d->v1 = s->ft3.v1;
        d->u2 = s->ft3.u2;
        d->v2 = s->ft3.v2;
        d->r0 = s->ft3.r0;
        d->g0 = s->ft3.g0;
        d->b0 = s->ft3.b0;
        d->r1 = s->ft3.r0;
        d->g1 = s->ft3.g0;
        d->b1 = s->ft3.b0;
        d->r2 = s->ft3.r0;
        d->g2 = s->ft3.g0;
        d->b2 = s->ft3.b0;
        d->vert0 = s->ft3.vert0;
        d->vert1 = s->ft3.vert1;
        d->vert2 = s->ft3.vert2;
        return 0x1C;
    case 0x35010809:
        if (GetGraphDebug() == 2)
            printf("GT3 ");
        d->tpage = s->gt3.tpage;
        d->clut = s->gt3.clut;
        d->u0 = s->gt3.u0;
        d->v0 = s->gt3.v0;
        d->u1 = s->gt3.u1;
        d->v1 = s->gt3.v1;
        d->u2 = s->gt3.u2;
        d->v2 = s->gt3.v2;
        d->vert0 = s->gt3.vert0;
        d->vert1 = s->gt3.vert1;
        d->vert2 = s->gt3.vert2;
        d->r0 = s->gt3.r0;
        d->g0 = s->gt3.g0;
        d->b0 = s->gt3.b0;
        d->r1 = s->gt3.r1;
        d->g1 = s->gt3.g1;
        d->b1 = s->gt3.b1;
        d->r2 = s->gt3.r2;
        d->g2 = s->gt3.g2;
        d->b2 = s->gt3.b2;
        return 0x24;
    case 0x28000405:
        if (GetGraphDebug() == 2)
            printf("F4L ");
        d->r0 = s->f4l.r0;
        d->g0 = s->f4l.g0;
        d->b0 = s->f4l.b0;
        d->r1 = s->f4l.r0;
        d->g1 = s->f4l.g0;
        d->b1 = s->f4l.b0;
        d->r2 = s->f4l.r0;
        d->g2 = s->f4l.g0;
        d->b2 = s->f4l.b0;
        d->r3 = s->f4l.r0;
        d->g3 = s->f4l.g0;
        d->b3 = s->f4l.b0;
        d->vert0 = s->f4l.vert0;
        d->vert1 = s->f4l.vert1;
        d->vert2 = s->f4l.vert2;
        d->vert3 = s->f4l.vert3;
        d->norm0 = s->f4l.norm0;
        d->norm1 = s->f4l.norm0;
        d->norm2 = s->f4l.norm0;
        d->norm3 = s->f4l.norm0;
        return 0x14;
    case 0x38000508:
        if (GetGraphDebug() == 2)
            printf("G4L ");
        d->r0 = s->g4l.r0;
        d->g0 = s->g4l.g0;
        d->b0 = s->g4l.b0;
        d->r1 = s->g4l.r0;
        d->g1 = s->g4l.g0;
        d->b1 = s->g4l.b0;
        d->r2 = s->g4l.r0;
        d->g2 = s->g4l.g0;
        d->b2 = s->g4l.b0;
        d->r3 = s->g4l.r0;
        d->g3 = s->g4l.g0;
        d->b3 = s->g4l.b0;
        d->vert0 = s->g4l.vert0;
        d->vert1 = s->g4l.vert1;
        d->vert2 = s->g4l.vert2;
        d->vert3 = s->g4l.vert3;
        d->norm0 = s->g4l.norm0;
        d->norm1 = s->g4l.norm1;
        d->norm2 = s->g4l.norm2;
        d->norm3 = s->g4l.norm3;
        return 0x18;
    case 0x2C000709:
        if (GetGraphDebug() == 2)
            printf("FT4L ");
        d->tpage = s->ft4l.tpage;
        d->clut = s->ft4l.clut;
        d->u0 = s->ft4l.u0;
        d->v0 = s->ft4l.v0;
        d->u1 = s->ft4l.u1;
        d->v1 = s->ft4l.v1;
        d->u2 = s->ft4l.u2;
        d->v2 = s->ft4l.v2;
        d->u3 = s->ft4l.u3;
        d->v3 = s->ft4l.v3;
        d->vert0 = s->ft4l.vert0;
        d->vert1 = s->ft4l.vert1;
        d->vert2 = s->ft4l.vert2;
        d->vert3 = s->ft4l.vert3;
        d->norm0 = s->ft4l.norm0;
        d->norm1 = s->ft4l.norm0;
        d->norm2 = s->ft4l.norm0;
        d->norm3 = s->ft4l.norm0;
        return 0x20;
    case 0x3C00080C:
        if (GetGraphDebug() == 2)
            printf("GT4L ");
        d->tpage = s->gt4l.tpage;
        d->clut = s->gt4l.clut;
        d->u0 = s->gt4l.u0;
        d->v0 = s->gt4l.v0;
        d->u1 = s->gt4l.u1;
        d->v1 = s->gt4l.v1;
        d->u2 = s->gt4l.u2;
        d->v2 = s->gt4l.v2;
        d->u3 = s->gt4l.u3;
        d->v3 = s->gt4l.v3;
        d->vert0 = s->gt4l.vert0;
        d->vert1 = s->gt4l.vert1;
        d->vert2 = s->gt4l.vert2;
        d->vert3 = s->gt4l.vert3;
        d->norm0 = s->gt4l.norm0;
        d->norm1 = s->gt4l.norm1;
        d->norm2 = s->gt4l.norm2;
        d->norm3 = s->gt4l.norm3;
        return 0x24;
    case 0x29010305:
        if (GetGraphDebug() == 2)
            printf("F4 ");
        d->r0 = s->f4.r0;
        d->g0 = s->f4.g0;
        d->b0 = s->f4.b0;
        d->r1 = s->f4.r0;
        d->g1 = s->f4.g0;
        d->b1 = s->f4.b0;
        d->r2 = s->f4.r0;
        d->g2 = s->f4.g0;
        d->b2 = s->f4.b0;
        d->r3 = s->f4.r0;
        d->g3 = s->f4.g0;
        d->b3 = s->f4.b0;
        d->vert0 = s->f4.vert0;
        d->vert1 = s->f4.vert1;
        d->vert2 = s->f4.vert2;
        d->vert3 = s->f4.vert3;
        return 0x10;
    case 0x39010608:
        if (GetGraphDebug() == 2)
            printf("G4 ");
        d->r0 = s->g4.r0;
        d->g0 = s->g4.g0;
        d->b0 = s->g4.b0;
        d->r1 = s->g4.r1;
        d->g1 = s->g4.g1;
        d->b1 = s->g4.b1;
        d->r2 = s->g4.r2;
        d->g2 = s->g4.g2;
        d->b2 = s->g4.b2;
        d->r3 = s->g4.r3;
        d->g3 = s->g4.g3;
        d->b3 = s->g4.b3;
        d->vert0 = s->g4.vert0;
        d->vert1 = s->g4.vert1;
        d->vert2 = s->g4.vert2;
        d->vert3 = s->g4.vert3;
        return 0x1C;
    case 0x2D010709:
        if (GetGraphDebug() == 2)
            printf("FT4 ");
        d->tpage = s->ft4.tpage;
        d->clut = s->ft4.clut;
        d->u0 = s->ft4.u0;
        d->v0 = s->ft4.v0;
        d->u1 = s->ft4.u1;
        d->v1 = s->ft4.v1;
        d->u2 = s->ft4.u2;
        d->v2 = s->ft4.v2;
        d->u3 = s->ft4.u3;
        d->v3 = s->ft4.v3;
        d->r0 = s->ft4.r0;
        d->g0 = s->ft4.g0;
        d->b0 = s->ft4.b0;
        d->r1 = s->ft4.r0;
        d->g1 = s->ft4.g0;
        d->b1 = s->ft4.b0;
        d->r2 = s->ft4.r0;
        d->g2 = s->ft4.g0;
        d->b2 = s->ft4.b0;
        d->r3 = s->ft4.r0;
        d->g3 = s->ft4.g0;
        d->b3 = s->ft4.b0;
        d->vert0 = s->ft4.vert0;
        d->vert1 = s->ft4.vert1;
        d->vert2 = s->ft4.vert2;
        d->vert3 = s->ft4.vert3;
        return 0x20;
    case 0x3D010A0C:
        if (GetGraphDebug() == 2)
            printf("GT4 ");
        d->tpage = s->gt4.tpage;
        d->clut = s->gt4.clut;
        d->u0 = s->gt4.u0;
        d->v0 = s->gt4.v0;
        d->u1 = s->gt4.u1;
        d->v1 = s->gt4.v1;
        d->u2 = s->gt4.u2;
        d->v2 = s->gt4.v2;
        d->u3 = s->gt4.u3;
        d->v3 = s->gt4.v3;
        d->vert0 = s->gt4.vert0;
        d->vert1 = s->gt4.vert1;
        d->vert2 = s->gt4.vert2;
        d->vert3 = s->gt4.vert3;
        d->r0 = s->gt4.r0;
        d->g0 = s->gt4.g0;
        d->b0 = s->gt4.b0;
        d->r1 = s->gt4.r1;
        d->g1 = s->gt4.g1;
        d->b1 = s->gt4.b1;
        d->r2 = s->gt4.r2;
        d->g2 = s->gt4.g2;
        d->b2 = s->gt4.b2;
        d->r3 = s->gt4.r3;
        d->g3 = s->gt4.g3;
        d->b3 = s->gt4.b3;
        return 0x2C;
    }
    printf("unsupported type (%08x)\n", d->id & 0xFDFFFFFF);
    return -1;
}

/* memset-like: fills n bytes with c and returns s (0 if s is null or n <= 0). */
void *memset(unsigned char *s, int c, int n) {
    unsigned char *r;
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    r = s;
    do {
        *s++ = c;
        n--;
    } while (n > 0);
    return r;
}

/* libgte's "Ps" stamp (50 73 09 0C, then the release word, 0x37 for 3.7):
   eight bytes of data in the code, before InitGeom's object. */
INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", gte_ps_stamp); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", InitGeom); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", SetGeomOffset); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_gte); /* HASM: hand-written assembly */

/* The kernel patch _patch_gte installs: it copies this (from the two words
   before it to CdInit) over the start of the kernel's exception handler,
   which then saves $at, $v0, $v1 and $ra in the current thread's registers
   (through the table at 0x100) and reads the Cause register. */
INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", patch_gte_handler); /* HASM: hand-written assembly */

