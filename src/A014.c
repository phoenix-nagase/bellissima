#include "common.h"
#include "psyq/kernel.h"
#include "variables.h"
#include "psyq/libgpu.h"
#include "structs.h"

/* As in src/dat00/86F48.c. */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/* Defined later in this file and called before that. */
void DMACallback(int a, int b);
int get_dx(DRAWENV *env);

extern int get_tmd_addr(int *a, int i, int *out_prim, int *out_vert, int *out_norm);
extern int get_tim_addr(unsigned *p, unsigned *out);
extern void callback(void);
extern unsigned char D_801CAC58[];
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];
extern unsigned char *memcpy(unsigned char *d, unsigned char *s, int n);
extern unsigned char D_801DCE18[];
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *D_801DCFE4[];
extern char *D_801DD064[];
extern char D_801CB094[];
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
extern void func_801D6080(unsigned char *p, int v, int n);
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
extern char D_801CAFF0[];
extern char D_801CAFF8[];
extern char D_801CB000[];
extern char D_801CB008[];
extern char D_801CB010[];
extern char D_801CB014[];
extern char D_801CB018[];
extern char D_801CB020[];
extern char D_801CB028[];
extern char D_801CB030[];
extern char D_801CB038[];
extern char D_801CB040[];
extern char D_801CB048[];
extern char D_801CB04C[];
extern char D_801CB050[];
extern char D_801CB058[];
extern char D_801CB060[];
extern void putchar(unsigned char c);
extern unsigned char D_801CAC38[];
extern char D_801CAC40[];
extern char D_801CACC0[];
extern char D_801CACDC[];
extern char D_801CACF8[];
extern char D_801CAD04[];
extern char D_801CAD90[];
extern char D_801CADBC[];
extern char D_801CADD0[];
extern char D_801CADEC[];
extern char D_801CAE00[];
extern char D_801CAE38[];
extern void checkRECT(const char *name, RECT *r);
extern char D_801CAE44[];
extern char D_801CAE50[];
extern char D_801CAE80[];
extern u32 D_801DCEC4;
extern char D_801CAE98[];
extern char D_801CAC68[];
extern char D_801CAC80[];
extern char D_801CAC90[];
extern char D_801CACA8[];
extern char D_801CACB4[];
extern char D_801CAD78[];
extern char D_801CAEAC[];
extern void SetDrawEnv2(unsigned int *outArg, DRAWENV *srcArg);
typedef struct {
    int w[23];
} Env5C;
extern char D_801CAEC4[];
extern char D_801CAF44[];
extern char D_801CAF50[];
extern char D_801CAF5C[];
extern void printf(char *fmt, ...);
extern int GetGraphDebug(void);
extern char D_801CAF6C[];
extern char D_801CAF80[];
extern char D_801CAFA8[];
extern char D_801CAFC0[];
extern char D_801CAFD8[];
typedef struct {
    int data[23];
} Env92;

extern unsigned char D_801DCE08;
extern volatile unsigned int *D_801DCED8;
extern volatile unsigned int *D_801DCEDC;
extern volatile unsigned int *D_801DCEE0;
extern volatile unsigned int *D_801DCEE4;
extern volatile unsigned int *D_801DCEE8;
extern char D_801CAE14[];
extern char D_801CAEE0[];
extern char D_801CAEF8[];
extern char D_801CAF2C[];
extern char D_801CAE20[];
extern char D_801CAE34[];

extern char D_801CAE68[];

extern char D_801CAD44[];
extern char D_801CAD64[];
extern GpuDriver *D_801DCE00;
extern int (*D_801DCE04)();
extern unsigned char D_801DCE09;
extern unsigned char D_801DCE0A;
extern short D_801DCE0C;
extern short D_801DCE0E;
extern int _param(int value);
extern void _cwc(unsigned long *p);
extern int D_801DCE88[];
extern int D_801DCE9C[];
extern void GPU_cw(unsigned int val);
extern void ResetCallback(void);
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

void puts(char *s)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char c;

    if (p == 0)
        p = D_801CAC38;

    while ((c = *p++) != 0)
        putchar(c);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", exit); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _card_info); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _card_load); /* HASM: hand-written assembly */

void _card_clear(int value) {
    _new_card();
    _card_write(value, 0x3F, 0);
}

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _card_write); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _new_card); /* HASM: hand-written assembly */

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

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", InitCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", StartCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", StopCARD2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D2244); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _patch_card); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D2324); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _patch_card2); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D23C0); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _ExitCard); /* HASM: hand-written assembly */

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
        D_801DCE04(D_801CAC40,
                   (tpage >> 9) & 3,
                   (tpage >> 7) & 3,
                   (tpage << 6) & 0x7C0,
                   (tpage << 3) & 0x300);
    } else {
        D_801DCE04(D_801CAC40,
                   (tpage >> 7) & 3,
                   (tpage >> 5) & 3,
                   (tpage << 6) & 0x7C0,
                   ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

void DumpClut(int value) {
    D_801DCE04(&D_801CAC58, (value & 0x3F) * 0x10,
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
    D_801DCE04(D_801CAC68, p->clip.x, p->clip.y, p->clip.w, p->clip.h);
    D_801DCE04(D_801CAC80, p->ofs[0], p->ofs[1]);
    D_801DCE04(D_801CAC90, p->tw.x, p->tw.y, p->tw.w, p->tw.h);
    D_801DCE04(D_801CACA8, p->dtd);
    D_801DCE04(D_801CACB4, p->dfe);

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        D_801DCE04(D_801CAC40,
                   (p->tpage >> 9) & 3,
                   (p->tpage >> 7) & 3,
                   (p->tpage << 6) & 0x7C0,
                   (p->tpage << 3) & 0x300);
    } else {
        D_801DCE04(D_801CAC40,
                   (p->tpage >> 7) & 3,
                   (p->tpage >> 5) & 3,
                   (p->tpage << 6) & 0x7C0,
                   ((p->tpage << 4) & 0x100) + ((p->tpage >> 2) & 0x200));
    }
}

void DumpDispEnv(DISPENV *env)
{
    D_801DCE04(D_801CACC0, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    D_801DCE04(D_801CACDC, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    D_801DCE04(D_801CACF8, env->isinter);
    D_801DCE04(D_801CAD04, env->isrgb24);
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
        printf(D_801CAD44, &D_801DCDC0, &D_801DCE08);
    case 5:
        p = &D_801DCE08;
        func_801D6080(p, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned int)D_801DCE00 & 0xFFFFFF);
        v = _reset(mode);
        *p = v;
        i = (v & 0xFF) << 2;
        D_801DCE09 = 1;
        D_801DCE0C = *(int *)((char *)D_801DCE88 + i);
        D_801DCE0E = *(int *)((char *)D_801DCE9C + i);
        func_801D6080(p + 0x10, -1, 0x5C);
        func_801D6080(p + 0x6C, -1, 0x14);
        return *p;
    default:
        if (D_801DCE0A >= 2)
            D_801DCE04(D_801CAD64, mode);
        return D_801DCE00->call[12](1);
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
        D_801DCE04(D_801CAD78, mode);
    }
    *p = mode;
    r = D_801DCE00->call[9](8);
    if (*p != 0) {
        r |= 0x08000080;
    } else {
        r |= 0x08000000;
    }
    D_801DCE00->call[3](r);
    if (D_801DCE08 != 2) {
        return old;
    }
    arg = 0x20000504;
    g = D_801DCE00;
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
        D_801DCE04(D_801CAD90, t, D_801DCE08, D_801DCE0B);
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
        D_801DCE04(D_801CADBC, a);
    }
    if (a == *p) {
        return old;
    }
    D_801DCE00->call[12](1);
    *p = a;
    DMACallback(2, 0);
    return old;
}

int GetGraphType(void) {
    return D_801DCE08;
}

int GetGraphDebug(void) {
    return D_801DCE0A;
}

int DrawSyncCallback(int arg)
{
    int old;

    if (D_801DCE0A >= 2) {
        D_801DCE04(D_801CADD0, arg);
    }

    old = D_801DCE14;
    D_801DCE14 = arg;
    return old;
}

void SetDispMask(int mask)
{
    unsigned char *p = &D_801DCE0A;
    GpuDriver *d;
    int cmd;

    if (*p >= 2)
        D_801DCE04(D_801CADEC, mask);
    if (mask == 0)
        func_801D6080(p + 0x6A, -1, 0x14);
    cmd = 0x3000001;
    d = D_801DCE00;
    if (mask != 0)
        cmd = 0x3000000;
    d->call[3](cmd);
}

int DrawSync(int a0)
{
    if (D_801DCE0A >= 2)
        D_801DCE04(D_801CAE00, a0);
    return D_801DCE00->call[14](a0);
}

/* Reports a rectangle that falls outside the frame buffer, by debug level. */
void checkRECT(const char *name, RECT *r)
{
    switch (D_801DCE0A) {
    case 1:
        if (r->w > D_801DCE0C ||
            r->w + r->x > D_801DCE0C ||
            r->y > D_801DCE0E ||
            r->y + r->h > D_801DCE0E ||
            r->w <= 0 ||
            r->x < 0 ||
            r->y < 0 ||
            r->h <= 0) {
            D_801DCE04(D_801CAE14, name);
            D_801DCE04(D_801CAE20, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_801DCE04(D_801CAE34, name);
        D_801DCE04(D_801CAE20, r->x, r->y, r->w, r->h);
        break;
    }
}

int ClearImage(int a0, u8 a1, u8 a2, u8 a3)
{
    checkRECT(D_801CAE38, (RECT *)a0);
    return D_801DCE00->call[1](D_801DCE00->call[2], a0, 8,
        (a3 << 16) | (a2 << 8) | a1);
}

/* Fills a frame-buffer rectangle with a colour, as ClearImage but with the
   command's top bit set. */
int ClearImage2(int a0, u8 a1, u8 a2, u8 a3)
{
    checkRECT(D_801CAE38, (RECT *)a0);
    return D_801DCE00->call[1](D_801DCE00->call[2], a0, 8,
        0x80000000 | (a3 << 16) | (a2 << 8) | a1);
}

void LoadImage(RECT *rect, unsigned int *data) {
    checkRECT(D_801CAE44, (RECT *)((int)rect));
    D_801DCE00->call[1](D_801DCE00->call[7], rect, 8, data);
}

void StoreImage(int a, int b)
{
    GpuDriver *d;

    checkRECT((char *)((int)D_801CAE50), (RECT *)a);
    d = D_801DCE00;
    d->call[1](d->call[6], a, 8, b);
}

extern char D_801CAE5C[];

/* Copies a frame-buffer rectangle to (x, y); returns -1 for an empty one.
   The move packet's last three words are D_801DCEB8[0..2]. */
int MoveImage(RECT *rect, int x, int y)
{
    checkRECT(D_801CAE5C, rect);
    if (rect->w == 0 || rect->h == 0)
        return -1;
    D_801DCEB8[0] = ((int *)rect)[0];
    D_801DCEB8[1] = (y << 16) | (x & 0xFFFF);
    D_801DCEB8[2] = ((int *)rect)[1];
    return D_801DCE00->call[1](D_801DCE00->call[5], D_801DCEB8 - 2, 0x14, 0);
}

/* Links an ordering table front to back and terminates it. */
u32 *ClearOTag(u32 *ot, int n)
{
    if (D_801DCE0A >= 2)
        D_801DCE04(D_801CAE68, ot, n);

    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)&D_801DCEC4 & 0xFFFFFF;
    return ot;
}

int ClearOTagR(u32 *prim, int n)
{
    if (D_801DCE0A >= 2) {
        D_801DCE04(D_801CAE80, prim, n);
    }
    D_801DCE00->call[10](prim, n);
    *prim = (u32)&D_801DCEC4 & 0xFFFFFF;
    return (int)prim;
}

void DrawPrim(unsigned char *p) {
    int n = p[3];
    D_801DCE00->call[14](0);
    D_801DCE00->call[4](p + 4, n);
}

void DrawOTag(void *table)
{
    if (D_801DCE0A >= 2)
        D_801DCE04(D_801CAE98, table);
    D_801DCE00->call[1](D_801DCE00->call[5], table, 0, 0);
}

int PutDrawEnv(int *arg) {
    int *s1;
    int *s0;
    unsigned char *flag;

    s1 = arg;
    flag = &D_801DCE0A;
    if (*flag >= 2) {
        D_801DCE04(D_801CAEAC, s1);
    }
    s0 = s1 + 7;
    SetDrawEnv2((unsigned int *)s0, (DRAWENV *)s1);
    s1[7] |= 0xFFFFFF;
    D_801DCE00->call[1](D_801DCE00->call[5], s0, 0x40, 0);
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
        D_801DCE04(D_801CAEC4, ot, env);
    }

    s0 = env + 0x1C;
    SetDrawEnv2((unsigned int *)s0, (DRAWENV *)env);

    mask = ot & 0xFFFFFF;
    arg1 = s0;
    arg2 = 0x40;
    old = *(int *)(env + 0x1C);
    old = old & 0xFF000000;
    g = D_801DCE00;
    *(int *)(env + 0x1C) = old | mask;

    g->call[1](g->call[5], (void *)arg1, arg2, 0);

    *(Env5C *)(s3 + 0xE) = *(Env5C *)env;
}

int GetDrawEnv(int arg) {
    memcpy((unsigned char *)arg, D_801DCE18, 0x5C);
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
        D_801DCE04(D_801CAEE0, env);

    D_801DCE00->call[3](((unsigned)(D_801DCE08 - 1) < 2 ?
        ((env->disp.y & 0xFFF) << 12) | (get_dx((DRAWENV *)env) & 0xFFF) :
        ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF)) | 0x05000000);

    if (D_801DCE74.screen.x != env->screen.x ||
        D_801DCE74.screen.y != env->screen.y ||
        D_801DCE74.screen.w != env->screen.w ||
        D_801DCE74.screen.h != env->screen.h) {

        env->pad0 = GetVideoMode();
        x = env->screen.x * 10 + 0x260;
        y = env->screen.y + (env->pad0 ? 0x13 : 0x10);
        x2 = x + (env->screen.w ? env->screen.w * 10 : 0xA00);
        y2 = y + (env->screen.h ? env->screen.h : 0xF0);

        x = CLAMP(x, 0x1F4, 0xCDA);
        x2 = CLAMP(x2, x + 0x50, 0xCDA);
        y = CLAMP(y, 0x10, env->pad0 ? 0x136 : 0x100);
        y2 = CLAMP(y2, y + 2, env->pad0 ? 0x138 : 0x102);

        D_801DCE00->call[3](0x06000000 | ((x2 & 0xFFF) << 12) | (x & 0xFFF));
        D_801DCE00->call[3](0x07000000 | ((y2 & 0x3FF) << 10) | (y & 0x3FF));
    }

    if (*(int *)&D_801DCE74.isinter != *(int *)&env->isinter ||
        D_801DCE74.disp.x != env->disp.x ||
        D_801DCE74.disp.y != env->disp.y ||
        D_801DCE74.disp.w != env->disp.w ||
        D_801DCE74.disp.h != env->disp.h) {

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

        D_801DCE00->call[3](flags);
    }

    memcpy((unsigned char *)&D_801DCE74, (unsigned char *)env, 0x14);
    return env;
}

int GetDispEnv(int arg) {
    memcpy((unsigned char *)arg, (unsigned char *)&D_801DCE74, 0x14);
    return arg;
}

/* Calls entry 13 of the driver table and returns the top bit of its result. */
unsigned int GetODE(void) {
    return (unsigned int)D_801DCE00->call[13]() >> 31;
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
               ((short)v[2] > D_801DCE0C - 1 ? D_801DCE0C - 1 : (short)v[2]);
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
                    ((short)coords[2] > D_801DCE0C - 1 ? D_801DCE0C - 1 : coords[2]);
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
    v0 = (unsigned)(D_801DCE08 - 1) < 2;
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
    
    x = (x < 0) ? 0 : (x > D_801DCE0C - 1 ? D_801DCE0C - 1 : x);
    y = (y < 0) ? 0 : (y > D_801DCE0E - 1 ? D_801DCE0E - 1 : y);
    if ((unsigned)(D_801DCE08 - 1) < 2)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

/* Drawing-area bottom-right command word for (x, y), clamped to the frame
   buffer, in the layout of the GPU type in use. */
unsigned int get_ce(short x, short y)
{
    
    x = (x < 0) ? 0 : (x > D_801DCE0C - 1 ? D_801DCE0C - 1 : x);
    y = (y < 0) ? 0 : (y > D_801DCE0E - 1 ? D_801DCE0E - 1 : y);
    if ((unsigned)(D_801DCE08 - 1) < 2)
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

unsigned int get_ofs(short x, short y)
{
    if ((unsigned)(D_801DCE08 - 1) < 2u)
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
    switch (D_801DCE08) {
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
    return *D_801DCEDC;
}

/* Clears an ordering table of n entries by DMA channel 6, linking each entry to the one below it; returns n, or -1 on timeout. */
int _otc(unsigned int *ot, int n) {
    unsigned int off;
    *D_801DCEF8 |= 0x08000000;
    *D_801DCEF4 = 0;
    off = n * 4 - 4;
    *D_801DCEEC = (unsigned int)ot + off;
    *D_801DCEF0 = n;
    *D_801DCEF4 = 0x11000002;
    set_alarm();
    while (*D_801DCEF4 & 0x01000000) {
        if (get_alarm()) return -1;
    }
    return n;
}

/* libgpu's ClearImage worker: clamps the rectangle to the frame buffer and
   fills it, through a full-screen drawing area (restored afterwards) when
   x or w is not a multiple of 64; sends the packet with _cwc. */
int _clr(RECT *rect, unsigned long color)
{
    rect->w = CLAMP(rect->w, 0, D_801DCE0C - 1);
    rect->h = CLAMP(rect->h, 0, D_801DCE0E - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_801E13B0[0] = ((unsigned long)D_801E13D4 & 0xFFFFFF) | 0x08000000;
        D_801E13B0[1] = 0xE3000000;
        D_801E13B0[2] = 0xE4FFFFFF;
        D_801E13B0[3] = 0xE5000000;
        D_801E13B0[4] = 0xE6000000;
        D_801E13B0[5] = 0xE1000000 | (*D_801DCEDC & 0x7FF) | ((color >> 31) << 10);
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
        D_801E13B0[2] = 0xE1000000 | (*D_801DCEDC & 0x7FF) | ((color >> 31) << 10);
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
    rect->w = CLAMP(rect->w, 0, D_801DCE0C);
    rect->h = CLAMP(rect->h, 0, D_801DCE0E);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0)
        return -1;
    n = size % 16;
    q = size / 16;
    while ((*D_801DCEDC & 0x4000000) == 0) {
        if (get_alarm())
            return -1;
    }
    *D_801DCEDC = 0x4000000;
    *D_801DCED8 = 0x1000000;
    *D_801DCED8 = flag ? 0xB0000000 : 0xA0000000;
    *D_801DCED8 = *(unsigned long *)&rect->x;
    *D_801DCED8 = *(unsigned long *)&rect->w;
    while (n--)
        *D_801DCED8 = *p++;
    if (q) {
        *D_801DCEDC = 0x4000002;
        *D_801DCEE0 = (unsigned int)p;
        *D_801DCEE4 = (q << 16) | 0x10;
        *D_801DCEE8 = 0x1000201;
    }
    return 0;
}

int _drs(RectXY *s, unsigned int *dst) {
    int prod;
    int half;
    int rem;
    int q;

    set_alarm();

    s->w = CLAMP(s->w, 0, D_801DCE0C);
    s->h = CLAMP(s->h, 0, D_801DCE0E);
    prod = s->w * s->h;

    half = (prod + 1) / 2;
    if (half <= 0)
        return -1;
    rem = half % 16;
    q = half / 16;

    while ((*D_801DCEDC & 0x4000000) == 0) {
        if (get_alarm() != 0)
            return -1;
    }

    *D_801DCEDC = 0x4000000;
    *D_801DCED8 = 0x1000000;
    *D_801DCED8 = 0xC0000000;
    *D_801DCED8 = s->xy;
    *D_801DCED8 = *(unsigned int *)((char *)s + 4);

    while ((*D_801DCEDC & 0x8000000) == 0) {
        if (get_alarm() != 0)
            return -1;
    }

    while (rem--) {
        *dst++ = *D_801DCED8;
    }

    if (q != 0) {
        *D_801DCEDC = 0x4000003;
        *D_801DCEE0 = (unsigned int)dst;
        *D_801DCEE4 = (q << 16) | 0x10;
        *D_801DCEE8 = 0x1000200;
    }

    return 0;
}

void _ctl(unsigned int value) {
    *D_801DCEDC = value;
    D_801E13F4[value >> 24] = (signed char) value;
}

unsigned char _getctl(int index) {
    return D_801E13F4[index];
}

int _cwb(unsigned int *src, int count)
{
    volatile int pad; /* FAKE(pad): accounts for the 8-byte frame */
    int i = count - 1;
    *D_801DCEDC = 0x04000000;
    if (count != 0)
    {
        count = -1;
        do
        {
            *D_801DCED8 = *src++;
            i = i - 1;
        } while (i != count);
    }
    return 0;
}

/* Writes a transfer request to the hardware registers. */
void _cwc(unsigned long *p) {
    *D_801DCEDC = 0x04000002;
    *D_801DCEE0 = (unsigned int)p;
    *D_801DCEE4 = 0;
    *D_801DCEE8 = 0x01000401;
}

int _param(int value) {
    *D_801DCEDC = value | 0x10000000;
    return *D_801DCED8 & 0xFFFFFF;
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
    while (((D_801DCF0C + 1) & 0x3F) == D_801DCF10) {
        if (get_alarm())
            return -1;
        _exeque();
    }
    D_801DCF14 = SetIntrMask(0);
    D_801DCE10 = 1;
    if (D_801DCE09 == 0 ||
        (D_801DCF0C == D_801DCF10 && !(*D_801DCEE8 & 0x1000000) && D_801DCE14 == 0)) {
        while (!(*D_801DCEDC & 0x4000000))
            ;
        func(param, cbdata);
        D_801DCEFC[0] = (int)func;
        D_801DCF00 = (int)param;
        D_801DCF04 = cbdata;
        SetIntrMask(D_801DCF14);
        return 0;
    }
    DMACallback(2, (int)_exeque);
    if (size) {
        p = param;
        for (i = 0; i < size / 4; i++)
            D_801F7FF0[D_801DCF0C].buf[i] = p[i];
        D_801F7FF0[D_801DCF0C].param = (unsigned long *)D_801F7FF0[D_801DCF0C].buf;
    } else {
        D_801F7FF0[D_801DCF0C].param = param;
    }
    D_801F7FF0[D_801DCF0C].cbdata = cbdata;
    D_801F7FF0[D_801DCF0C].func = func;
    D_801DCF0C = (D_801DCF0C + 1) & 0x3F;
    SetIntrMask(D_801DCF14);
    _exeque();
    return (D_801DCF0C - D_801DCF10) & 0x3F;
}

/* Psy-Q _exeque: runs the queued draw commands while the GPU DMA is free,
   then calls the pending draw-sync callback once the queue is empty;
   returns the number of entries still queued (1 if DMA was busy). */
int _exeque(void)
{
    if (*D_801DCEE8 & 0x1000000)
        return 1;
    D_801DCF18 = SetIntrMask(0);
    while (D_801DCF0C != D_801DCF10 && !(*D_801DCEE8 & 0x1000000)) {
        if (((D_801DCF10 + 1) & 0x3F) == D_801DCF0C && D_801DCE14 == 0)
            DMACallback(2, 0);
        while (!(*D_801DCEDC & 0x4000000))
            ;
        D_801F7FF0[D_801DCF10].func(D_801F7FF0[D_801DCF10].param, D_801F7FF0[D_801DCF10].cbdata);
        D_801DCEFC[0] = (int)D_801F7FF0[D_801DCF10].func;
        D_801DCF00 = (int)D_801F7FF0[D_801DCF10].param;
        D_801DCF04 = D_801F7FF0[D_801DCF10].cbdata;
        D_801DCF10 = (D_801DCF10 + 1) & 0x3F;
    }
    SetIntrMask(D_801DCF18);
    if (D_801DCF0C == D_801DCF10 && !(*D_801DCEE8 & 0x1000000) && (&D_801DCE10)[0] && D_801DCE14) {
        (&D_801DCE10)[0] = 0;
        ((void (*)(void))D_801DCE14)();
    }
    return (D_801DCF0C - D_801DCF10) & 0x3F;
}

/* Psy-Q ResetGraph: resets the GPU and its DMA state according to mode (0 also runs the full reset step); returns that step's code for mode 0, else 0. */
int _reset(int mode) {
    D_801DCF1C = SetIntrMask(0);
    D_801DCF0C = D_801DCF10 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_801DCEE8 = 0x401;
        *D_801DCEF8 |= 0x800;
        *D_801DCEDC = 0;
        func_801D6080(D_801E13F4, 0, 0x100);
        func_801D6080((unsigned char *)D_801F7FF0, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_801DCEE8 = 0x401;
        *D_801DCEF8 |= 0x800;
        *D_801DCEDC = 0x02000000;
        *D_801DCEDC = 0x01000000;
        break;
    }
    SetIntrMask(D_801DCF1C);
    if ((mode & 7) == 0) return _version(mode);
    return 0;
}

/* Psy-Q DrawSync: with mode 0 waits for the queued draw commands and DMA to finish (-1 on timeout); otherwise returns the number of queued commands. */
int _sync(int mode) {
    int n;
    if (mode == 0) {
        set_alarm();
        while (D_801DCF0C != D_801DCF10) {
            _exeque();
            if (get_alarm()) return -1;
        }
        while ((*D_801DCEE8 & 0x01000000) || !(*D_801DCEDC & 0x04000000)) {
            if (get_alarm()) return -1;
        }
        return 0;
    }
    n = (D_801DCF0C - D_801DCF10) & 0x3F;
    if (n) _exeque();
    if ((*D_801DCEE8 & 0x01000000) || !(*D_801DCEDC & 0x04000000)) {
        if (n == 0) return 1;
        return n;
    }
    return n;
}

void set_alarm(void) {
    D_801DCF20 = VSync(-1) + 0xF0;
    D_801DCF24 = 0;
}

/* Psy-Q get_alarm: counts down the timeout set by set_alarm; on expiry prints
   the GPU state, empties the draw queue and resets the GPU's DMA, returning -1.
   Returns 0 while time remains. */
int get_alarm(void)
{
    int r;
    int func, param, cbdata;

    if (D_801DCF20 < VSync(-1) || D_801DCF24++ > 0xF0000) {
        *D_801DCEDC;
        printf(D_801CAEF8, (D_801DCF0C - D_801DCF10) & 0x3F,
               *D_801DCEDC, *D_801DCEE8, *D_801DCEE0);
        func = D_801DCEFC[0];
        param = D_801DCF00;
        cbdata = D_801DCF04;
        printf(D_801CAF2C, func, param, cbdata);

        r = SetIntrMask(0);
        D_801DCF10 = 0;
        D_801DCF1C = r;
        D_801DCF0C = D_801DCF10;
        *D_801DCEE8 = 0x401;
        *D_801DCEF8 |= 0x800;
        *D_801DCEDC = 0x2000000;
        *D_801DCEDC = 0x1000000;
        SetIntrMask(D_801DCF1C);
        return -1;
    }
    return 0;
}

/* GPU reset step on the control registers; returns a progress code 0-4. */
int _version(int flags) {
    *D_801DCEDC = 0x10000007;
    if ((*D_801DCED8 & 0xFFFFFF) != 2) {
        *D_801DCED8 = (*D_801DCEDC & 0x3FFF) | 0xE1001000;
        *D_801DCED8;
        if (!(*D_801DCEDC & 0x1000)) return 0;
        if (!(flags & 8)) return 1;
        *D_801DCEDC = 0x20000504;
        return 2;
    }
    if (!(flags & 8)) return 3;
    *D_801DCEDC = 0x9000001;
    return 4;
}

/* Fills n bytes forward from p with v. libgpu's own copy of the byte fill;
   its twins in the other programs are named memset, but this program also
   links libc's memset, which has the name. */
// name?: memset (a second memset in this program; the copies cannot share the name)
void func_801D6080(unsigned char *p, int v, int n) {
    while (n--) {
        *p++ = v;
    }
}

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", GPU_cw); /* HASM: hand-written assembly */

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
        printf(D_801CAF44, 0x10);

    v = GetGraphDebug();
    if (v == 2)
        printf(D_801CAF50, out[0]);

    v = GetGraphDebug();
    if (v == 2)
        printf(D_801CAF5C, (int)p);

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
        printf(D_801CAF6C);
    if (GetGraphDebug() == 2)
        printf(D_801CAF80, a[0], a[1], a[2], i);
    if (GetGraphDebug() == 2)
        printf(D_801CAFA8, base[i * 7], base[i * 7 + 1]);
    if (GetGraphDebug() == 2)
        printf(D_801CAFC0, base[i * 7 + 2], base[i * 7 + 3]);
    if (GetGraphDebug() == 2)
        printf(D_801CAFD8, base[i * 7 + 4], base[i * 7 + 5]);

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
            printf(D_801CAFF0);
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
            printf(D_801CAFF8);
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
            printf(D_801CB000);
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
            printf(D_801CB008);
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
            printf(D_801CB010);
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
            printf(D_801CB014);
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
            printf(D_801CB018);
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
            printf(D_801CB020);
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
            printf(D_801CB028);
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
            printf(D_801CB030);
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
            printf(D_801CB038);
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
            printf(D_801CB040);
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
            printf(D_801CB048);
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
            printf(D_801CB04C);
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
            printf(D_801CB050);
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
            printf(D_801CB058);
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
    printf(D_801CB060, *(unsigned int *)d & 0xFDFFFFFF);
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

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D78BC); /* HASM: data in the code, not a function */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D78C4); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", SetGeomOffset); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", _patch_gte); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", func_801D79DC); /* HASM: hand-written assembly */

extern int CdReset(int mode);
extern void def_cbsync(void);
extern void def_cbready(void);
extern void def_cbread(void);
extern int CdSyncCallback(int value);
extern int CdReadyCallback(int value);
extern int CdReadCallback(int value);
extern char D_801CB07C[];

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
        printf(D_801CB07C);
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

INCLUDE_ASM("asm/usa/main/nonmatchings/A014", DeliverEvent); /* HASM: hand-written assembly */

unsigned char CdStatus(void) {
    return D_801DCFD0.byte;
}

int CdMode(void) {
    return D_801DCFE0;
}

unsigned char CdLastCom(void) {
    return D_801DCFE1;
}

unsigned char *CdLastPos(void) {
    return &D_801DCFDC;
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
    int previous = D_801DCFCC;

    D_801DCFCC = value;
    return previous;
}

char *CdComstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return D_801CB094;
    }
    return D_801DCFE4[index];
}

char *CdIntstr(int id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return D_801CB094;
    }
    return D_801DD064[index];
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
    int previous = D_801DCFC0;

    D_801DCFC0 = value;
    return previous;
}

int CdReadyCallback(int value) {
    int previous = D_801DCFC4;

    D_801DCFC4 = value;
    return previous;
}

extern int D_801DCF38[];
extern int CD_cw(unsigned char com, unsigned char *param, unsigned char *result, int mode);

/* Issues drive command com, with its position first when it takes one; up
   to four tries. Returns 1 once the command is accepted, 0 if every try
   failed. */
int CdControl(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = D_801DCFC0;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = D_801DCF38;
        int *p = &tbl[c];

        ret = 0;
        D_801DCFC0 = 0;
        if (com != 1 && (D_801DCFD0.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        D_801DCFC0 = old;
        if (CD_cw(com, param, result, 0) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft; return ret + 1 in the loop instead differs (pass 2: kept; break with the exhaustion test at the loop head, or a cnt == -1 test after the loop, differ) */
    }
    D_801DCFC0 = old;
    ret = -1;
done:
    return ret + 1;
}

/* CdControl without a result buffer, not waiting for the command to be
   acknowledged. */
int CdControlF(unsigned char com, unsigned char *param)
{
    int cnt = 4;
    int old = D_801DCFC0;
    int ret;

    while (cnt--) {
        int c = com;
        int *tbl = D_801DCF38;
        int *p = &tbl[c];

        ret = 0;
        D_801DCFC0 = 0;
        if (com != 1 && (D_801DCFD0.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && *p != 0) {
            if (CD_cw(2, param, 0, 0) != 0)
                continue;
        }
        D_801DCFC0 = old;
        if (CD_cw(com, param, 0, 1) == 0)
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
    }
    D_801DCFC0 = old;
    ret = -1;
done:
    return ret + 1;
}

/* Issues drive command com, with its position first when it takes one, and
   waits for it to complete; up to four tries. Returns 1 on completion. */
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result)
{
    int cnt = 4;
    int old = D_801DCFC0;
    int c = com;
    int ret;

    while (cnt--) {
        D_801DCFC0 = 0;
        if (c != 1 && (D_801DCFD0.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (param != 0 && D_801DCF38[c] != 0) {
            if (CD_cw(2, param, result, 0) != 0)
                continue;
        }
        D_801DCFC0 = old;
        if (CD_cw(com, param, result, 0) == 0) {
            ret = 0;
            goto done; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; same exit shape as CdControl, not tried) */
        }
    }
    D_801DCFC0 = old;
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

