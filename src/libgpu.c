#include "common.h"
#include "psyq/kernel.h"
#include "variables.h"
#include "psyq/libgpu.h"
#include "structs.h"

/* As in src/dat00/libgpu.c. */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/* Defined later in this file and called before that. */
void DMACallback(int a, int b);
int get_dx(DRAWENV *env);

extern int get_tmd_addr(int *a, int i, int *out_prim, int *out_vert, int *out_norm);
extern int get_tim_addr(unsigned *p, unsigned *out);
extern void callback(void);
extern unsigned char fmt_gpu_dump_clut[];
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];
extern unsigned char *memcpy(unsigned char *d, unsigned char *s, int n);
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *CD_comstr[];
extern char *CD_intstr[];
extern char str_cd_none[];
extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int arg);
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void DrawOTag(void *table);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern void SetPatchPad(void);
extern void _patch_pad(void);
extern void ChangeClearPAD(int);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);
extern void PAD_init2(int, int, int, int);
extern void StopCARD2(void);
extern void _patch_card2(void);
extern void _ExitCard(void);
extern void DeliverEvent(unsigned int, int);
extern void StopPAD2(void);
extern void DesablePAD(void);
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);

/* Used before they are defined or converted. */
extern int SetIntrMask(int arg);
extern void gpu_memset(unsigned char *p, int v, int n);
extern int _version(int);
extern int _exeque(void);
extern unsigned short GetTPage(int tp, int abr, int x, int y);
extern void set_alarm(void);
extern int get_alarm(void);
extern void InitCARD2(int mode);
extern void _patch_card(void);
extern void LoadImage(RECT *rect, unsigned int *data);
extern int GetClut(int x, int y);
extern int GetVideoMode(void);
extern int GetGraphType(void);
extern unsigned int get_mode(int dfe, int dtd, unsigned int tpage);
extern unsigned int get_tw(int arg);
extern unsigned int get_cs(short x, short y);
extern unsigned int get_ce(short x, short y);
extern void CD_initintr(void);
extern int CD_init(void);
extern int CD_initvol(void);
extern int unpack_packet(unsigned char *s, unsigned char *d);
extern void *memset(unsigned char *s, int c, int n);
extern char str_tmd_f3_lit[];
extern char str_tmd_g3_lit[];
extern char str_tmd_ft3_lit[];
extern char str_tmd_gt3_lit[];
extern char str_tmd_f3_unlit[];
extern char str_tmd_g3_unlit[];
extern char str_tmd_ft3_unlit[];
extern char str_tmd_gt3_unlit[];
extern char str_tmd_f4_lit[];
extern char str_tmd_g4_lit[];
extern char str_tmd_ft4_lit[];
extern char str_tmd_gt4_lit[];
extern char str_tmd_f4_unlit[];
extern char str_tmd_g4_unlit[];
extern char str_tmd_ft4_unlit[];
extern char str_tmd_gt4_unlit[];
extern char fmt_tmd_unknown_type[];
extern void putchar(unsigned char c);
extern unsigned char str_puts_null[];
extern char fmt_gpu_dump_tpage[];
extern char fmt_gpu_dump_disp[];
extern char fmt_gpu_dump_screen[];
extern char fmt_gpu_dump_isinter[];
extern char fmt_gpu_dump_isrgb24[];
extern char fmt_gpu_set_graph_debug[];
extern char fmt_gpu_set_graph_queue[];
extern char fmt_gpu_draw_sync_callback[];
extern char fmt_gpu_set_disp_mask[];
extern char fmt_gpu_draw_sync[];
extern char str_gpu_clear_image[];
extern void checkRECT(const char *name, RECT *r);
extern char str_gpu_load_image[];
extern char str_gpu_store_image[];
extern char fmt_gpu_clear_otag_r[];
extern char fmt_gpu_draw_otag[];
extern char fmt_gpu_dump_clip[];
extern char fmt_gpu_dump_ofs[];
extern char fmt_gpu_dump_tw[];
extern char fmt_gpu_dump_dtd[];
extern char fmt_gpu_dump_dfe[];
extern char fmt_gpu_set_graph_reverse[];
extern char fmt_gpu_put_draw_env[];
extern void SetDrawEnv2(unsigned int *outArg, DRAWENV *srcArg);
typedef struct {
    int w[23];
} Env5C;
extern char fmt_gpu_draw_otag_env[];
extern char fmt_tim_id[];
extern char fmt_tim_mode[];
extern char fmt_tim_addr[];
extern void printf(char *fmt, ...);
extern int GetGraphDebug(void);
extern char str_tmd_analyzing[];
extern char fmt_tmd_header[];
extern char fmt_tmd_vert[];
extern char fmt_tmd_norm[];
extern char fmt_tmd_prim[];
typedef struct {
    int data[23];
} Env92;

extern unsigned char gpu_env_type;
extern volatile unsigned int *gpu_gp0_reg;
extern volatile unsigned int *gpu_gp1_reg;
extern volatile unsigned int *gpu_dma_madr_reg;
extern volatile unsigned int *gpu_dma_bcr_reg;
extern volatile unsigned int *gpu_dma_chcr_reg;
extern char fmt_gpu_bad_rect[];
extern char fmt_gpu_put_disp_env[];
extern char fmt_gpu_timeout[];
extern char fmt_gpu_timeout_func[];
extern char fmt_gpu_rect_coords[];
extern char fmt_gpu_rect_name[];

extern char fmt_gpu_clear_otag[];

extern char fmt_gpu_reset_graph_banner[];
extern char fmt_gpu_reset_graph[];
extern GpuDriver *gpu_driver_ptr;
extern int (*GPU_printf)();
extern unsigned char D_801DCE09;
extern unsigned char D_801DCE0A;
extern short gpu_env_w;
extern short D_801DCE0E;
extern int _param(int value);
extern void _cwc(unsigned long *p);
extern void GPU_cw(unsigned int val);
extern void ResetCallback(void);
extern int _reset(int mode);

/* libgpu's .data, 0x801DCDC0-0x801DCF28. */
extern char str_gpu_sys_rcs_id[];
void _addque(int (*)(), unsigned long *, int);
int _clr(RECT *, unsigned long);
void _ctl(unsigned int);
int _cwb(unsigned int *, int);
int _drs(RectXY *, unsigned int *);
int _dws(RECT *, unsigned long *);
unsigned char _getctl(int);
int _otc(unsigned int *, int);
int _status(void);
int _sync(int);
/* The driver table: sys.c's version string and its fifteen low-level routines. */
GpuDriver gpu_driver_tbl = {
    str_gpu_sys_rcs_id,
    {
        (int (*)())_addque, (int (*)())_addque2, (int (*)())_clr, (int (*)())_ctl,
        (int (*)())_cwb, (int (*)())_cwc, (int (*)())_drs, (int (*)())_dws,
        (int (*)())_exeque, (int (*)())_getctl, (int (*)())_otc, (int (*)())_param,
        (int (*)())_reset, (int (*)())_status, (int (*)())_sync,
    },
};
GpuDriver *gpu_driver_ptr = &gpu_driver_tbl;                /* -> gpu_driver_tbl */
int (*GPU_printf)() = (int (*)())printf;                  /* print hook, -> printf at 0x801D0F60 */
unsigned char gpu_env_type = 0;
unsigned char D_801DCE09 = 0;
unsigned char D_801DCE0A = 0;
unsigned char D_801DCE0B = 0;
short gpu_env_w = 0;
short D_801DCE0E = 0;
volatile int gpu_env_drawsync_pending = 0;              /* draw-sync callback pending */
int gpu_env_drawsync_cb = 0;
unsigned char gpu_env_drawenv[92] = { 0 };
volatile DISPENV gpu_env_dispenv = { 0 };           /* current display environment */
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
unsigned int D_801DCF08 = 0; /* no symbol: nothing refers to these bytes */
volatile int _qin = 0;
volatile int _qout = 0;
int gpu_addque_intr_mask = 0;
int gpu_exeque_intr_mask = 0;
int gpu_reset_intr_mask = 0;
int gpu_alarm_vsync = 0;
int gpu_alarm_count = 0;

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
        p = str_puts_null;

    while ((c = *p++) != 0)
        putchar(c);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", exit); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _card_info); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _card_load); /* HASM: hand-written assembly */

void _card_clear(int value) {
    _new_card();
    _card_write(value, 0x3F, 0);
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

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", InitCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", StartCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", StopCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", func_801D2244); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_card); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", func_801D2324); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_card2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", func_801D23C0); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _ExitCard); /* HASM: hand-written assembly */

/* Psy-Q LoadTPage: loads a 4, 8 or 16-bit texture image at (x, y) and returns its texture page word. */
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
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}

/* LoadClut: uploads a 256-entry palette and returns its id. */
unsigned int LoadClut(unsigned int *clut, int x, int y) {
    RECT rect;
    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y) & 0xFFFF;
}

/* LoadClut2: as LoadClut for a 16-entry palette. */
unsigned int LoadClut2(unsigned int *clut, int x, int y) {
    RECT rect;
    rect.x = x;
    rect.y = y;
    rect.w = 16;
    rect.h = 1;
    LoadImage(&rect, clut);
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

void DumpTPage(u16 tpage)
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

void DumpDrawEnv(DRAWENV *p) {
    GPU_printf(fmt_gpu_dump_clip, p->clip.x, p->clip.y, p->clip.w, p->clip.h);
    GPU_printf(fmt_gpu_dump_ofs, p->ofs[0], p->ofs[1]);
    GPU_printf(fmt_gpu_dump_tw, p->tw.x, p->tw.y, p->tw.w, p->tw.h);
    GPU_printf(fmt_gpu_dump_dtd, p->dtd);
    GPU_printf(fmt_gpu_dump_dfe, p->dfe);

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        GPU_printf(fmt_gpu_dump_tpage,
                   (p->tpage >> 9) & 3,
                   (p->tpage >> 7) & 3,
                   (p->tpage << 6) & 0x7C0,
                   (p->tpage << 3) & 0x300);
    } else {
        GPU_printf(fmt_gpu_dump_tpage,
                   (p->tpage >> 7) & 3,
                   (p->tpage >> 5) & 3,
                   (p->tpage << 6) & 0x7C0,
                   ((p->tpage << 4) & 0x100) + ((p->tpage >> 2) & 0x200));
    }
}

void DumpDispEnv(DISPENV *env)
{
    GPU_printf(fmt_gpu_dump_disp, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    GPU_printf(fmt_gpu_dump_screen, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    GPU_printf(fmt_gpu_dump_isinter, env->isinter);
    GPU_printf(fmt_gpu_dump_isrgb24, env->isrgb24);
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
        printf(fmt_gpu_reset_graph_banner, &gpu_driver_tbl, &gpu_env_type);
    case 5:
        p = &gpu_env_type;
        gpu_memset(p, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned int)gpu_driver_ptr & 0xFFFFFF);
        v = _reset(mode);
        *p = v;
        i = (v & 0xFF) << 2;
        D_801DCE09 = 1;
        gpu_env_w = *(int *)((char *)gpu_fb_w_tbl + i);
        D_801DCE0E = *(int *)((char *)gpu_fb_h_tbl + i);
        gpu_memset(p + 0x10, -1, 0x5C);
        gpu_memset(p + 0x6C, -1, 0x14);
        return *p;
    default:
        if (D_801DCE0A >= 2)
            GPU_printf(fmt_gpu_reset_graph, mode);
        return gpu_driver_ptr->call[12](1);
    }
}

int SetGraphReverse(int mode) {
    unsigned char *p;
    int old;
    int r;
    int arg;
    GpuDriver *g;

    p = &D_801DCE0B;
    old = *p;
    if (D_801DCE0A >= 2) {
        GPU_printf(fmt_gpu_set_graph_reverse, mode);
    }
    *p = mode;
    r = gpu_driver_ptr->call[9](8);
    if (*p != 0) {
        r |= 0x08000080;
    } else {
        r |= 0x08000000;
    }
    gpu_driver_ptr->call[3](r);
    if (gpu_env_type != 2) {
        return old;
    }
    arg = 0x20000504;
    g = gpu_driver_ptr;
    if (D_801DCE0B != 0) {
        arg = 0x20000501;
    }
    g->call[3](arg);
    return old;
}

int SetGraphDebug(int level) {
    unsigned char *p = &D_801DCE0A;
    unsigned char old = *p;
    int t = level & 0xFF;

    *p = level;
    if (t) {
        GPU_printf(fmt_gpu_set_graph_debug, t, gpu_env_type, D_801DCE0B);
    }
    return old;
}

int SetGraphQueue(int a)
{
    unsigned char old;
    unsigned char *p;

    p = &D_801DCE09;
    old = *p;
    if (D_801DCE0A >= 2) {
        GPU_printf(fmt_gpu_set_graph_queue, a);
    }
    if (a == *p) {
        return old;
    }
    gpu_driver_ptr->call[12](1);
    *p = a;
    DMACallback(2, 0);
    return old;
}

int GetGraphType(void) {
    return gpu_env_type;
}

int GetGraphDebug(void) {
    return D_801DCE0A;
}

int DrawSyncCallback(int arg)
{
    int old;

    if (D_801DCE0A >= 2) {
        GPU_printf(fmt_gpu_draw_sync_callback, arg);
    }

    old = gpu_env_drawsync_cb;
    gpu_env_drawsync_cb = arg;
    return old;
}

void SetDispMask(int mask)
{
    unsigned char *p = &D_801DCE0A;
    GpuDriver *d;
    int cmd;

    if (*p >= 2)
        GPU_printf(fmt_gpu_set_disp_mask, mask);
    if (mask == 0)
        gpu_memset(p + 0x6A, -1, 0x14);
    cmd = 0x3000001;
    d = gpu_driver_ptr;
    if (mask != 0)
        cmd = 0x3000000;
    d->call[3](cmd);
}

int DrawSync(int a0)
{
    if (D_801DCE0A >= 2)
        GPU_printf(fmt_gpu_draw_sync, a0);
    return gpu_driver_ptr->call[14](a0);
}

/* Reports a rectangle that falls outside the frame buffer, by debug level. */
void checkRECT(const char *name, RECT *r)
{
    switch (D_801DCE0A) {
    case 1:
        if (r->w > gpu_env_w ||
            r->w + r->x > gpu_env_w ||
            r->y > D_801DCE0E ||
            r->y + r->h > D_801DCE0E ||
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

int ClearImage(int a0, u8 a1, u8 a2, u8 a3)
{
    checkRECT(str_gpu_clear_image, (RECT *)a0);
    return gpu_driver_ptr->call[1](gpu_driver_ptr->call[2], a0, 8,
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

void LoadImage(RECT *rect, unsigned int *data) {
    checkRECT(str_gpu_load_image, (RECT *)((int)rect));
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[7], rect, 8, data);
}

void StoreImage(int a, int b)
{
    GpuDriver *d;

    checkRECT((char *)((int)str_gpu_store_image), (RECT *)a);
    d = gpu_driver_ptr;
    d->call[1](d->call[6], a, 8, b);
}

extern char str_gpu_move_image[];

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
    if (D_801DCE0A >= 2)
        GPU_printf(fmt_gpu_clear_otag, ot, n);

    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return ot;
}

int ClearOTagR(u32 *prim, int n)
{
    if (D_801DCE0A >= 2) {
        GPU_printf(fmt_gpu_clear_otag_r, prim, n);
    }
    gpu_driver_ptr->call[10](prim, n);
    *prim = (u32)gpu_ot_end_prim & 0xFFFFFF;
    return (int)prim;
}

void DrawPrim(unsigned char *p) {
    int n = p[3];
    gpu_driver_ptr->call[14](0);
    gpu_driver_ptr->call[4](p + 4, n);
}

void DrawOTag(void *table)
{
    if (D_801DCE0A >= 2)
        GPU_printf(fmt_gpu_draw_otag, table);
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], table, 0, 0);
}

int PutDrawEnv(int *arg) {
    int *s1;
    int *s0;
    unsigned char *flag;

    s1 = arg;
    flag = &D_801DCE0A;
    if (*flag >= 2) {
        GPU_printf(fmt_gpu_put_draw_env, s1);
    }
    s0 = s1 + 7;
    SetDrawEnv2((unsigned int *)s0, (DRAWENV *)s1);
    s1[7] |= 0xFFFFFF;
    gpu_driver_ptr->call[1](gpu_driver_ptr->call[5], s0, 0x40, 0);
    *(Env92 *)(flag + 0xE) = *(Env92 *)s1;
    return (int)s1;
}

void DrawOTagEnv(int ot, int env) {
    unsigned char *s3;
    int s0;
    int arg1;
    int arg2;
    int mask;
    int old;
    GpuDriver *g;

    s3 = &D_801DCE0A;
    if (*s3 >= 2) {
        GPU_printf(fmt_gpu_draw_otag_env, ot, env);
    }

    s0 = env + 0x1C;
    SetDrawEnv2((unsigned int *)s0, (DRAWENV *)env);

    mask = ot & 0xFFFFFF;
    arg1 = s0;
    arg2 = 0x40;
    old = *(int *)(env + 0x1C);
    old = old & 0xFF000000;
    g = gpu_driver_ptr;
    *(int *)(env + 0x1C) = old | mask;

    g->call[1](g->call[5], (void *)arg1, arg2, 0);

    *(Env5C *)(s3 + 0xE) = *(Env5C *)env;
}

int GetDrawEnv(int arg) {
    memcpy((unsigned char *)arg, gpu_env_drawenv, 0x5C);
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

    if (D_801DCE0A >= 2)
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
        if (D_801DCE0B)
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

    memcpy((unsigned char *)&gpu_env_dispenv, (unsigned char *)env, 0x14);
    return env;
}

int GetDispEnv(int arg) {
    memcpy((unsigned char *)arg, (unsigned char *)&gpu_env_dispenv, 0x14);
    return arg;
}

/* Calls entry 13 of the driver table and returns the top bit of its result. */
unsigned int GetODE(void) {
    return (unsigned int)gpu_driver_ptr->call[13]() >> 31;
}

/* SetTexWindow: packet that sets the texture window. */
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
               ((short)v[3] > D_801DCE0E - 1 ? D_801DCE0E - 1 : (short)v[3]);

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

/* Builds the drawing-environment packet for env at out: draw area, offset,
   mode, texture window and, when env->isbg is set, a fill of the area with
   the clear colour. */
void SetDrawEnv2(unsigned int *outArg, DRAWENV *srcArg)
{
    DRAWENV *src = srcArg;
    unsigned int *out = outArg;
    unsigned short coords[4];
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
                    ((short)coords[3] > D_801DCE0E - 1 ? D_801DCE0E - 1 : coords[3]);

        if ((coords[0] & 0x3F) != 0 || (coords[2] & 0x3F) != 0) {
            coords[0] -= src->ofs[0];
            coords[1] -= src->ofs[1];
            out[n] = 0x60000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            out[n] = *(unsigned int *)&coords[0];
            n++;
            out[n] = *(unsigned int *)&coords[2];
            n++;
            coords[0] += src->ofs[0];
            coords[1] += src->ofs[1];
        } else {
            out[n] = 0x02000000 | (src->b0 << 16) | (src->g0 << 8) | src->r0;
            n++;
            out[n] = *(unsigned int *)&coords[0];
            n++;
            out[n] = *(unsigned int *)&coords[2];
            n++;
        }
    }

    *((unsigned char *)out + 3) = n - 1;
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
    y = (y < 0) ? 0 : (y > D_801DCE0E - 1 ? D_801DCE0E - 1 : y);
    if ((unsigned)(gpu_env_type - 1) < 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Drawing-area bottom-right command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_ce(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > gpu_env_w - 1 ? gpu_env_w - 1 : x);
    y = (y < 0) ? 0 : (y > D_801DCE0E - 1 ? D_801DCE0E - 1 : y);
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
        if (D_801DCE0B) {
            r = 1024 - env->clip.x - env->clip.w;
            return r;
        }
        break;
    case 2:
        if (D_801DCE0B)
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
    rect->h = CLAMP(rect->h, 0, D_801DCE0E - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_801E13B0[0] = ((unsigned long)D_801E13D4 & 0xFFFFFF) | 0x08000000;
        D_801E13B0[1] = 0xE3000000;
        D_801E13B0[2] = 0xE4FFFFFF;
        D_801E13B0[3] = 0xE5000000;
        D_801E13B0[4] = 0xE6000000;
        D_801E13B0[5] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_801E13B0[6] = (color & 0xFFFFFF) | 0x60000000;
        D_801E13B0[7] = *(unsigned long *)&rect->x;
        D_801E13B0[8] = *(unsigned long *)&rect->w;
        D_801E13D4[0] = 0x3FFFFFF;
        D_801E13D4[1] = _param(3) | 0xE3000000;
        D_801E13D4[2] = _param(4) | 0xE4000000;
        D_801E13D4[3] = _param(5) | 0xE5000000;
    } else {
        D_801E13B0[0] = 0x5FFFFFF;
        D_801E13B0[1] = 0xE6000000;
        D_801E13B0[2] = 0xE1000000 | (*gpu_gp1_reg & 0x7FF) | ((color >> 31) << 10);
        D_801E13B0[3] = (color & 0xFFFFFF) | 0x02000000;
        D_801E13B0[4] = *(unsigned long *)&rect->x;
        D_801E13B0[5] = *(unsigned long *)&rect->w;
    }
    _cwc(D_801E13B0);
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
    rect->h = CLAMP(rect->h, 0, D_801DCE0E);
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
    s->h = CLAMP(s->h, 0, D_801DCE0E);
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
    D_801E13F4[value >> 24] = (signed char) value;
}

unsigned char _getctl(int index) {
    return D_801E13F4[index];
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
    if (D_801DCE09 == 0 ||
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
            D_801F7FF0[_qin].buf[i] = p[i];
        D_801F7FF0[_qin].param = (unsigned long *)D_801F7FF0[_qin].buf;
    } else {
        D_801F7FF0[_qin].param = param;
    }
    D_801F7FF0[_qin].cbdata = cbdata;
    D_801F7FF0[_qin].func = func;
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
        D_801F7FF0[_qout].func(D_801F7FF0[_qout].param, D_801F7FF0[_qout].cbdata);
        gpu_last_func[0] = (int)D_801F7FF0[_qout].func;
        gpu_last_param = (int)D_801F7FF0[_qout].param;
        gpu_last_cbdata = D_801F7FF0[_qout].cbdata;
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
        gpu_memset(D_801E13F4, 0, 0x100);
        gpu_memset((unsigned char *)D_801F7FF0, 0, 0x1800);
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

int OpenTIM(u32 *addr) {
    D_801E14F8 = addr;
    return 0;
}

/* Describes the TIM at the read address in *timimg and moves the address
   past it; 0 if there is no TIM there. */
TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg)
{
    int size;

    if ((size = get_tim_addr(D_801E14F8, (unsigned *)timimg)) == -1)
        return 0;
    D_801E14F8 += size;
    return timimg;
}

/* Passes its own two arguments straight through and adds three pointers. */
void OpenTMD(int a, int b) {
    D_801E1508 = get_tmd_addr((int *)a, b, &D_801E1504, &D_801E14FC, &D_801E1500);
}

int ReadTMD(u16 *s)
{
    int r;
    u16 *ba;
    u16 *bb;

    r = unpack_packet((unsigned char *)D_801E1504, (unsigned char *)s);
    if (r < 0)
        return 0;

    /* D_801E14FC / D_801E1500 are declared int in scope; they hold pointers,
       so they are fetched and re-used through local pointer variables. */
    bb = (u16 *)D_801E14FC;
    ba = (u16 *)D_801E1500;

    /* word-sized fields: save the two table base pointers into the object */
    *(u32 *)(s + 0x30) = (u32)bb;
    *(u32 *)(s + 0x32) = (u32)ba;

    /* group A: D_801E1500 indexed by halfwords 0x70,0x72,0x74,0x76 */
    s[0x20] = ba[s[0x38] * 4 + 0];
    s[0x21] = ba[s[0x38] * 4 + 1];
    s[0x22] = ba[s[0x38] * 4 + 2];
    s[0x24] = ba[s[0x39] * 4 + 0];
    s[0x25] = ba[s[0x39] * 4 + 1];
    s[0x26] = ba[s[0x39] * 4 + 2];
    s[0x28] = ba[s[0x3A] * 4 + 0];
    s[0x29] = ba[s[0x3A] * 4 + 1];
    s[0x2A] = ba[s[0x3A] * 4 + 2];

    D_801E1504 = D_801E1504 + r;

    s[0x2C] = ba[s[0x3B] * 4 + 0];
    s[0x2D] = ba[s[0x3B] * 4 + 1];
    s[0x2E] = ba[s[0x3B] * 4 + 2];

    /* group B: D_801E14FC indexed by halfwords 0x68,0x6A,0x6C,0x6E */
    s[0x10] = bb[s[0x34] * 4 + 0];
    s[0x11] = bb[s[0x34] * 4 + 1];
    s[0x12] = bb[s[0x34] * 4 + 2];
    s[0x14] = bb[s[0x35] * 4 + 0];
    s[0x15] = bb[s[0x35] * 4 + 1];
    s[0x16] = bb[s[0x35] * 4 + 2];
    s[0x18] = bb[s[0x36] * 4 + 0];
    s[0x19] = bb[s[0x36] * 4 + 1];
    s[0x1A] = bb[s[0x36] * 4 + 2];
    s[0x1C] = bb[s[0x37] * 4 + 0];
    s[0x1D] = bb[s[0x37] * 4 + 1];
    s[0x1E] = bb[s[0x37] * 4 + 2];

    return (int)s;
}

int get_tim_addr(unsigned *p, unsigned *out)
{
    unsigned w;
    unsigned w2;
    int n;
    int v;

    if (*p++ != 0x10)
        return -1;

    *out = *p++;

    v = GetGraphDebug();
    if (v == 2)
        printf(fmt_tim_id, 0x10);

    v = GetGraphDebug();
    if (v == 2)
        printf(fmt_tim_mode, out[0]);

    v = GetGraphDebug();
    if (v == 2)
        printf(fmt_tim_addr, (int)p);

    if (out[0] & 8) {
        w = *p;
        out[1] = (unsigned)(p + 1);
        out[2] = (unsigned)(p + 3);
        n = w >> 2;
        p += n;
    } else {
        n = 0;
        out[1] = 0;
        out[2] = 0;
    }

    w2 = *p;
    out[3] = (unsigned)(p + 1);
    out[4] = (unsigned)(p + 3);
    w2 >>= 2;
    w2 += 2;
    return n + w2;
}

int get_tmd_addr(int *a, int i, int *out_prim, int *out_vert, int *out_norm)
{
    int *base;
    int *p;

    base = a + 3;
    if (GetGraphDebug() == 2)
        printf(str_tmd_analyzing);
    if (GetGraphDebug() == 2)
        printf(fmt_tmd_header, a[0], a[1], a[2], i);
    if (GetGraphDebug() == 2)
        printf(fmt_tmd_vert, base[i * 7], base[i * 7 + 1]);
    if (GetGraphDebug() == 2)
        printf(fmt_tmd_norm, base[i * 7 + 2], base[i * 7 + 3]);
    if (GetGraphDebug() == 2)
        printf(fmt_tmd_prim, base[i * 7 + 4], base[i * 7 + 5]);

    p = (int *)(i * 28 + (int)base);
    *out_vert = (int)base + p[0];
    *out_norm = (int)base + p[2];
    *out_prim = (int)base + p[4];
    return p[5];
}

/* libgpu's TMD reader: copies one primitive at s into the fixed layout at d
   (cleared first), by primitive type, repeating a colour or normal the type
   has only once; at debug level 2 it prints the type. Returns the
   primitive's size in bytes, or -1 for an unknown type. */
int unpack_packet(unsigned char *s, unsigned char *d)
{
    memset(d, 0, 0x78);
    switch ((*(unsigned int *)d = *(unsigned int *)s) & 0xFDFFFFFF) {
    case 0x20000304:
        if (GetGraphDebug() == 2)
            printf(str_tmd_f3_lit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xC);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0xE);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x8);
        return 0x10;
    case 0x30000406:
        if (GetGraphDebug() == 2)
            printf(str_tmd_g3_lit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xE);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x12);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0xC);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x10);
        return 0x14;
    case 0x24000507:
        if (GetGraphDebug() == 2)
            printf(str_tmd_ft3_lit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x12);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x10);
        return 0x18;
    case 0x34000609:
        if (GetGraphDebug() == 2)
            printf(str_tmd_gt3_lit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x12);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x1A);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x18);
        return 0x1C;
    case 0x21010304:
        if (GetGraphDebug() == 2)
            printf(str_tmd_f3_unlit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0xC);
        return 0x10;
    case 0x31010506:
        if (GetGraphDebug() == 2)
            printf(str_tmd_g3_unlit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0xA);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0xE);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x12);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x14);
        return 0x18;
    case 0x25010607:
        if (GetGraphDebug() == 2)
            printf(str_tmd_ft3_unlit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x12);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x12);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x12);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x18);
        return 0x1C;
    case 0x35010809:
        if (GetGraphDebug() == 2)
            printf(str_tmd_gt3_unlit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x1C);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x1E);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x20);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x12);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x16);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x18);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x19);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x1A);
        return 0x24;
    case 0x28000405:
        if (GetGraphDebug() == 2)
            printf(str_tmd_f4_lit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xC);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0xE);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x76) = *(u16 *)(s + 0x8);
        return 0x14;
    case 0x38000508:
        if (GetGraphDebug() == 2)
            printf(str_tmd_g4_lit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xE);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x12);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0xC);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x10);
        *(u16 *)(d + 0x76) = *(u16 *)(s + 0x14);
        return 0x18;
    case 0x2C000709:
        if (GetGraphDebug() == 2)
            printf(str_tmd_ft4_lit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0x1E) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x1F) = *(u8 *)(s + 0x11);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x18);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x1A);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x1C);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x76) = *(u16 *)(s + 0x14);
        return 0x20;
    case 0x3C00080C:
        if (GetGraphDebug() == 2)
            printf(str_tmd_gt4_lit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0x1E) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x1F) = *(u8 *)(s + 0x11);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x1A);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x1E);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x22);
        *(u16 *)(d + 0x70) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x72) = *(u16 *)(s + 0x18);
        *(u16 *)(d + 0x74) = *(u16 *)(s + 0x1C);
        *(u16 *)(d + 0x76) = *(u16 *)(s + 0x20);
        return 0x24;
    case 0x29010305:
        if (GetGraphDebug() == 2)
            printf(str_tmd_f4_unlit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x6);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x8);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0xC);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0xE);
        return 0x10;
    case 0x39010608:
        if (GetGraphDebug() == 2)
            printf(str_tmd_g4_unlit);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x6);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0xA);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0xE);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x12);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x14);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x16);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x18);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x1A);
        return 0x1C;
    case 0x2D010709:
        if (GetGraphDebug() == 2)
            printf(str_tmd_ft4_unlit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0x1E) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x1F) = *(u8 *)(s + 0x11);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x16);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x16);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x16);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x16);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x18);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x1A);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x1C);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x1E);
        return 0x20;
    case 0x3D010A0C:
        if (GetGraphDebug() == 2)
            printf(str_tmd_gt4_unlit);
        *(u16 *)(d + 0x14) = *(u16 *)(s + 0xA);
        *(u16 *)(d + 0x16) = *(u16 *)(s + 0x6);
        *(u8 *)(d + 0x18) = *(u8 *)(s + 0x4);
        *(u8 *)(d + 0x19) = *(u8 *)(s + 0x5);
        *(u8 *)(d + 0x1A) = *(u8 *)(s + 0x8);
        *(u8 *)(d + 0x1B) = *(u8 *)(s + 0x9);
        *(u8 *)(d + 0x1C) = *(u8 *)(s + 0xC);
        *(u8 *)(d + 0x1D) = *(u8 *)(s + 0xD);
        *(u8 *)(d + 0x1E) = *(u8 *)(s + 0x10);
        *(u8 *)(d + 0x1F) = *(u8 *)(s + 0x11);
        *(u16 *)(d + 0x68) = *(u16 *)(s + 0x24);
        *(u16 *)(d + 0x6A) = *(u16 *)(s + 0x26);
        *(u16 *)(d + 0x6C) = *(u16 *)(s + 0x28);
        *(u16 *)(d + 0x6E) = *(u16 *)(s + 0x2A);
        *(u8 *)(d + 0x4) = *(u8 *)(s + 0x14);
        *(u8 *)(d + 0x5) = *(u8 *)(s + 0x15);
        *(u8 *)(d + 0x6) = *(u8 *)(s + 0x16);
        *(u8 *)(d + 0x8) = *(u8 *)(s + 0x18);
        *(u8 *)(d + 0x9) = *(u8 *)(s + 0x19);
        *(u8 *)(d + 0xA) = *(u8 *)(s + 0x1A);
        *(u8 *)(d + 0xC) = *(u8 *)(s + 0x1C);
        *(u8 *)(d + 0xD) = *(u8 *)(s + 0x1D);
        *(u8 *)(d + 0xE) = *(u8 *)(s + 0x1E);
        *(u8 *)(d + 0x10) = *(u8 *)(s + 0x20);
        *(u8 *)(d + 0x11) = *(u8 *)(s + 0x21);
        *(u8 *)(d + 0x12) = *(u8 *)(s + 0x22);
        return 0x2C;
    }
    printf(fmt_tmd_unknown_type, *(unsigned int *)d & 0xFDFFFFFF);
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

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", func_801D78BC); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", InitGeom); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", SetGeomOffset); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", _patch_gte); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", func_801D79DC); /* HASM: hand-written assembly */

extern int CdReset(int mode);
extern void def_cbsync(void);
extern void def_cbready(void);
extern void def_cbread(void);
extern int CdSyncCallback(int value);
extern int CdReadyCallback(int value);
extern int CdReadCallback(int value);
extern char str_cd_init_failed[];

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

INCLUDE_ASM("asm/usa/main/nonmatchings/libgpu", DeliverEvent); /* HASM: hand-written assembly */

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

extern int cd_com_setloc_tbl[];
extern int CD_cw(unsigned char com, unsigned char *param, unsigned char *result, int mode);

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
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; return ret + 1 in the loop instead differs (pass 2: kept; break with the exhaustion test at the loop head, or a cnt == -1 test after the loop, differ) */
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
    return CD_sync(0, (unsigned char *)result) == 2;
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

/* Psy-Q CdIntToPos: converts a sector number to a BCD minute/second/sector triple. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)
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

