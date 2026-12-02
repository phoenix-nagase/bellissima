#include "common.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern GpuBuffer D_801F7BD0[2];
/* Which of the two buffers is currently being drawn into, and pointers to the
   selected buffer and its ordering table. */
extern int D_801F7CFC;
extern GpuBuffer *D_801F7CE8;
extern void *D_801F7D04;
extern unsigned char D_801F7CC8[];
extern int D_801DCB5C;

extern void ClearOTagR(void *table, int size);
extern void DrawOTag(void *table);
extern void DrawSync(int arg);
extern void VSyncCallback(int arg);
extern void SpuQuit(void);
extern void func_801D05EC(void);
extern void ResetGraph(int arg);
extern void CdFlush(void);
extern void PadStop(void);
extern void StopCallback(void);

/* BIOS calls, by their A-table and syscall numbers: FlushCache (A 0x44),
   EnterCriticalSection (syscall 1) and Exec (A 0x43). */
extern void FlushCache(void);
extern void EnterCriticalSection(void);
extern int Exec(EXEC *exec, int argc, int argv);
/* Put a display / drawing environment, by their use on each buffer's halves. */
extern DISPENV *PutDispEnv(DISPENV *env);
extern void PutDrawEnv(DRAWENV *env);
extern void LoadImage(RECT *rect, u32 *data);
extern void func_801CB6D0(void);
extern void func_801CB80C(void);
extern void func_801CD288(void);
extern void func_801CD528(void);
extern void func_801CD598(void);
extern void func_801CD688(void);
extern void func_801CD6F8(void);
extern void func_801CD46C(void);
extern void func_801CCD4C(void);
extern void func_801CD774(void);
extern void func_801CD218(u32 *pack);

/* TIM handling. OpenTIM records the image to read and ReadTIM
   reads its description, returning -1 on failure; the shapes are those of the
   library's OpenTIM and ReadTIM. */
extern int OpenTIM(u32 *tim);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *image);
extern int ClearImage(RECT *rect, int r, int g, int b);
/* printf, with the error messages it is given here. */
extern void printf(char *fmt, ...);
extern char D_801C8000[];
extern char D_801C8010[];
extern RECT D_801CA76C;
extern u8 D_801E3950[];
extern void ResetCallback(void);
extern void func_801DBC44(int arg);
extern void func_801DBC6C(void);
extern int CdInit(void);
extern void SetDispMask(int arg);
extern void PadInit(int arg);
extern void SetGraphDebug(int arg);
extern void func_801D78C4(void);
extern void func_801CCB58(void);
extern void func_801CCAB0(void);
extern u8 *func_801CD7CC(u8 *src, u8 *dst);
extern void func_801CB994(u8 *tim, int px, int py, int cx, u16 cy);
/* The fade: a full-screen tile per buffer and the drawing mode it needs. */
extern TILE D_801F7FC8[2];
extern DR_MODE D_801F7950[2];
/* An 8-byte texture-page packet: a tag and one command word. */
typedef struct {
    u32 tag;
    u32 code;
} TPAGE8;
/* The title, per buffer: three sprites and the drawing mode they need, two
   sprites each with a texture-page packet, two full-screen tiles, then six
   more sprites each with a texture-page packet. */
typedef struct {
    SPRT sprt[3];
    DR_MODE mode;
    u8 pad[0x54 - 0x48];
    SPRT b[2];
    TPAGE8 c[2];
    TILE d[2];
    SPRT fade[6];
    TPAGE8 fmode[6];
} Title;
extern Title D_801F7D20[2];
extern void SetGeomOffset(int a, int b);
/* Has the shape of the library's vertical-blank counter: called with -1, it
   returns the number of frames since startup. */
extern int VSync(int mode);

/* Fill a drawing / display environment for a region of the frame buffer. The
   argument shape and the struct sizes match the library's SetDefDrawEnv and
   SetDefDispEnv; left named by address until the callees are converted. */
extern void SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
extern void SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);


/* Empty: the first thing main calls. */
void __main(void) {
}

INCLUDE_ASM("asm/usa/main/nonmatchings/3610", _start);

/* End of frame: set the clear colour of the buffer being drawn, then put up
   the display and drawing environments of the one just finished. The unused
   array is real: the frame has 16 bytes no instruction touches, and an unused
   local array is the one thing this compiler still allocates. */
void func_801CB6D0(void) {
    int unused[4]; /* FAKE(pad): the frame has 16 bytes no instruction touches */

    D_801F7BD0[D_801F7CFC].draw.r0 = D_801DCB6C;
    D_801F7BD0[D_801F7CFC].draw.g0 = D_801DCB6D;
    D_801F7BD0[D_801F7CFC].draw.b0 = D_801DCB6E;
    PutDispEnv(&D_801F7CE8->disp);
    PutDrawEnv(&D_801F7CE8->draw);
    D_801F97F0++;
}

/* Flips to the other buffer and points the current-buffer and ordering-table
   globals at it. */
void func_801CB7A0(void) {
    int next;

    next = (D_801F7CFC == 0);
    D_801F7CFC = next;
    D_801F7CE8 = &D_801F7BD0[next];
    D_801F7D04 = &D_801F7CC8[next * 0x10];
    ClearOTagR(D_801F7D04, 4);
}

void func_801CB80C(void) {
    DrawOTag((char *) D_801F7D04 + 0xC);
}

/* main: set up, run the state machine once a frame until it sets the quit
   flag, then shut down and hand over to the next executable. */
void func_801CB834(void) {
    __main();
    func_801CD6F8();
    do {
        func_801CB7A0();
        func_801CD288();
        DrawSync(0);
        VSync(0);
        func_801CB6D0();
        func_801CB80C();
    } while (D_801DCB38 == 0);
    func_801CD774();
    func_801CD46C();
}

/* Load a list of TIM images to the frame buffer at the positions they carry. */
void func_801CB8B0(u32 **list, u16 count) {
    TIM_IMAGE image;
    u16 i;

    for (i = 0; i < count; i++, list++) {
        if (OpenTIM(*list) == -1) {
            printf(D_801C8000);
        }
        if (ReadTIM(&image) == (TIM_IMAGE *)-1) {
            printf(D_801C8010);
        }
        if (image.paddr) {
            LoadImage(image.prect, (u32 *)image.paddr);
        }
        if (image.caddr) {
            LoadImage(image.crect, (u32 *)image.caddr);
        }
    }
}

/* Load a TIM to the frame buffer with its pixels at (px, py) and its palette
   at (cx, cy) instead of the positions it carries. */
void func_801CB994(u8 *tim, int px, int py, int cx, u16 cy) {
    TIM_IMAGE image;
    RECT rect;
    RECT *r;

    if (OpenTIM((u32 *)tim) == -1) {
        printf(D_801C8000);
    }
    if (ReadTIM(&image) == (TIM_IMAGE *)-1) {
        printf(D_801C8010);
    }
    if (image.paddr) {
        r = image.prect;
        rect = *r;
        rect.x = px;
        rect.y = py;
        image.prect = &rect;
        LoadImage(&rect, (u32 *)image.paddr);
    }
    if (image.caddr) {
        r = image.crect;
        rect = *r;
        rect.x = cx;
        rect.y = cy;
        image.crect = &rect;
        LoadImage(&rect, (u32 *)image.caddr);
    }
}

extern char D_801CA724[], D_801CA73C[], D_801CA754[];
/* Six words, for copying the three coordinate tables. */
typedef struct { int d[6]; } Six;
extern void SetTile(TILE *p);
extern void SetSprt(SPRT *p);
extern void SetSemiTrans(void *p, int flag);
extern unsigned short GetTPage(int tp, int abr, int x, int y);
extern int GetClut(int x, int y);
extern void SetDrawTPage(DR_MODE *p, int dfe, int dtd, int tpage);
extern void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);

/* Set up, for both buffers, the fade tile and its drawing mode and the
   title's sprites, tiles and texture-page packets, with texture pages taken
   from three coordinate tables. */
void func_801CBAC4(void) {
    int t[18];
    int j, i;
    int k;
    SPRT *sp;
    SPRT *sp2;
    TPAGE8 *tp;
    TILE *dp;
    TILE *tile;
    Title *ti;

    *(Six *)&t[0] = *(Six *)D_801CA724;
    *(Six *)&t[6] = *(Six *)D_801CA73C;
    *(Six *)&t[12] = *(Six *)D_801CA754;
    for (j = 0; j < 2; j++) {
        tile = &D_801F7FC8[j];
        SetTile(tile);
        SetSemiTrans(tile, 1);
        D_801F7FC8[j].tag.r0 = 0x10;
        D_801F7FC8[j].tag.g0 = 0x10;
        D_801F7FC8[j].tag.b0 = 0x10;
        tile->w = 0x280;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 0x1E0;
        SetDrawMode(&D_801F7950[j], 1, 0, GetTPage(0, 2, 0x280, 0), 0);

        sp = &D_801F7D20[j].sprt[0];
        tp = (TPAGE8 *)((char *)sp + 0x3C);
        SetSprt(sp);
        sp->clut = GetClut(0, 0x1E0);
        sp->w = 0xB2;
        sp->u0 = 0;
        sp->v0 = 0;
        sp->h = 0x80;
        sp->x0 = 0xE7;
        sp->y0 = 0xB0;
        k = GetTPage(1, 0, t[6], t[12]);
        sp2 = ((Title *)sp)->b;
        ti = (Title *)sp;
        sp = sp2;
        dp = ti->d;
        SetDrawTPage((DR_MODE *)tp, 0, 0, k);
        tp = ti->c;
        for (i = 0; i < 2; i++, sp++, tp++, dp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage((DR_MODE *)tp, 0, 0,
                          GetTPage(0, 0, t[i], t[12 + i]));
            SetTile(dp);
        }
        ti->d[0].x0 = 0x50;
        ti->d[0].y0 = 0x102;
        ti->d[0].w = 0x1E0;
        ti->d[0].h = 0x1E;
        ti->d[1].y0 = 0xFF;
        ti->d[1].h = 3;
        ti->d[0].tag.r0 = 0;
        ti->d[0].tag.g0 = 0;
        ti->d[0].tag.b0 = 0;
        ti->b[0].u0 = 0;
        ti->b[0].v0 = 0;
        ti->b[0].w = 0x100;
        ti->b[0].h = 0x1E;
        ti->b[1].u0 = 0;
        ti->b[1].v0 = 0;
        ti->b[1].w = 0xE0;
        ti->b[1].h = 0x1E;
        sp = ti->fade;
        tp = ti->fmode;
        for (i = 0; i < 6; i++, sp++, tp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage((DR_MODE *)tp, 0, 0,
                          GetTPage(1, 0, t[6 + i], t[12 + i]));
        }
        ti->fade[2].w = 0x80;
        ti->fade[2].x0 = 0x200;
        ti->fade[0].u0 = 0; ti->fade[0].v0 = 0;
        ti->fade[0].w = 0x100;
        ti->fade[0].h = 0x100;
        ti->fade[0].x0 = 0; ti->fade[0].y0 = 0;
        ti->fade[1].u0 = 0; ti->fade[1].v0 = 0;
        ti->fade[1].w = 0x100; ti->fade[1].h = 0x100;
        ti->fade[1].x0 = 0x100; ti->fade[1].y0 = 0;
        ti->fade[2].u0 = 0; ti->fade[2].v0 = 0;
        ti->fade[2].h = 0x100; ti->fade[2].y0 = 0;
        ti->fade[3].u0 = 0; ti->fade[3].v0 = 0;
        ti->fade[3].w = 0x100; ti->fade[3].h = 0xF0;
        ti->fade[3].x0 = 0; ti->fade[3].y0 = 0x100;
        ti->fade[4].u0 = 0; ti->fade[4].v0 = 0;
        ti->fade[4].w = 0x100; ti->fade[4].h = 0xF0;
        ti->fade[4].x0 = 0x100; ti->fade[4].y0 = 0x100;
        ti->fade[5].u0 = 0; ti->fade[5].v0 = 0;
        ti->fade[5].w = 0x80; ti->fade[5].h = 0xF0;
        ti->fade[5].x0 = 0x200; ti->fade[5].y0 = 0x100;
    }
}

/* One step of fading the title sprite in or out over 17 frames: set its
   brightness and link it and its drawing mode into the ordering table.
   Returns 1 when the fade is done. */
int func_801CBF08(int fade_in) {
    Title *t = &D_801F7D20[D_801F7CFC];
    DR_MODE *mode = &t->mode;
    int c;

    if (fade_in == 0) {
        c = 128 - (D_801DCB48 - 1) * 8;
    } else {
        c = (D_801DCB48 - 1) * 8;
    }
    if (c > 128) {
        c = 128;
    } else if (c < 0) {
        c = 0;
    }
    t->sprt[0].tag.r0 = c;
    t->sprt[0].tag.g0 = c;
    t->sprt[0].tag.b0 = c;
    addPrim(D_801F7D04, &t->sprt[0]);
    addPrim(D_801F7D04, mode);
    if (--D_801DCB48 < 0) {
        D_801DCB48 = 17;
        return 1;
    }
    return 0;
}

/* One step, of 36 frames, of the title's second stage, called with 0, or of
   fading out its two lower sprites, called with 1. With 0 the first tile is
   always linked, and the phase in D_801DCB50 picks the rest: 0 widens and
   brightens the second tile, 1 darkens it and moves the two sprites up into
   place, 2 resets the phase and returns 1. With 1, returns 1 when done. */
int func_801CC038(int arg) {
    SPRT *b;
    TPAGE8 *c;
    TILE *d;
    int v, y;
    short w2;
    int r;

    if (arg == 0) {
        Title *t = &D_801F7D20[D_801F7CFC];
        b = t->b;
        c = t->c;
        d = &t->d[0];
        addPrim(D_801F7D04, d);
        d = &t->d[1];
        switch (D_801DCB50) {
        case 0: {
            int w;
            v = 0x80 - (D_801DCB4C - 1) * 128 / 34;
            if (v > 0x80) {
                v = 0x80;
            } else if (v < 0) {
                v = 0;
            }
            w = v * 3;
            d->w = w;
            w2 = w + w / 4;
            d->w = w2;
            d->x0 = (0x280 - w2) / 2;
            v = v * 2;
            if (v > 0xFF) {
                v = 0xFF;
            }
            d->tag.r0 = v;
            d->tag.g0 = v;
            d->tag.b0 = v;
            addPrim(D_801F7D04, d);
            if (--D_801DCB4C < 0) {
                D_801DCB4C = 0x23;
                D_801DCB50++;
            }
            break;
        }
        case 1: {
            int w;
            v = (D_801DCB4C - 1) * 128 / 34;
            if (v > 0x80) {
                v = 0x80;
            } else if (v < 0) {
                v = 0;
            }
            w = v * 2;
            if (w > 0xFF) {
                w = 0xFF;
            }
            d->tag.r0 = w;
            d->tag.g0 = w;
            d->tag.b0 = w;
            addPrim(D_801F7D04, d);
            y = 0xE1 + v * 234375 / 1000000;
            b->tag.r0 = 0x80;
            b->tag.g0 = 0x80;
            b->tag.b0 = 0x80;
            b->x0 = 0x50;
            b->y0 = y;
            addPrim(D_801F7D04, b);
            b++;
            addPrim(D_801F7D04, c);
            c++;
            b->tag.r0 = 0x80;
            b->tag.g0 = 0x80;
            b->tag.b0 = 0x80;
            b->x0 = 0x150;
            b->y0 = y;
            addPrim(D_801F7D04, b);
            addPrim(D_801F7D04, c);
            if (--D_801DCB4C < 0) {
                D_801DCB4C = 0x23;
                D_801DCB50++;
            }
            break;
        }
        case 2:
            D_801DCB50 = 0;
            return 1;
        }
        return 0;
    } else {
        Title *t = &D_801F7D20[D_801F7CFC];
        SPRT *b = t->b;
        TPAGE8 *c = t->c;
        int v;
        v = (D_801DCB4C - 1) * 128 / 34;
        if (v > 0x80) {
            v = 0x80;
        } else if (v < 0) {
            v = 0;
        }
        b->tag.r0 = v;
        b->tag.g0 = v;
        b->tag.b0 = v;
        b->x0 = 0x50;
        b->y0 = 0xE1;
        addPrim(D_801F7D04, b);
        b++;
        addPrim(D_801F7D04, c);
        c++;
        b->tag.r0 = v;
        b->tag.g0 = v;
        b->tag.b0 = v;
        b->x0 = 0x150;
        b->y0 = 0xE1;
        addPrim(D_801F7D04, b);
        addPrim(D_801F7D04, c);
        if (--D_801DCB4C < 0) {
            D_801DCB4C = 0x23;
            r = 1;
        } else {
            r = 0;
        }
        return r;
    }
}

/* One step of fading the six sprites of the title in or out over 17 frames,
   as func_801CBF08 does for the first set. Returns 1 when the fade is done. */
int func_801CC5E0(int fade_in) {
    Title *t = &D_801F7D20[D_801F7CFC];
    SPRT *s = t->fade;
    u32 *m = (u32 *)t->fmode;
    int c;

    if (fade_in == 0) {
        c = 128 - (D_801DCB54 - 1) * 8;
    } else {
        c = (D_801DCB54 - 1) * 8;
    }
    if (c > 128) {
        c = 128;
    } else if (c < 0) {
        c = 0;
    }
#define FADE_STEP \
    s->tag.r0 = c; \
    s->tag.g0 = c; \
    s->tag.b0 = c; \
    addPrim(D_801F7D04, s); \
    s++; \
    addPrim(D_801F7D04, m); \
    m += 2;
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
#undef FADE_STEP
    if (--D_801DCB54 < 0) {
        D_801DCB54 = 17;
        return 1;
    }
    return 0;
}

/* One step of a fade: link this buffer's full-screen tile and the drawing
   mode it needs into the ordering table. Returns 1 when the 32 steps are up. */
int func_801CC944(void) {
    addPrim(D_801F7D04, &D_801F7FC8[D_801F7CFC]);
    addPrim(D_801F7D04, &D_801F7950[D_801F7CFC]);
    if (--D_801DCB58 != 0) {
        return 0;
    }
    D_801DCB58 = 32;
    return 1;
}

/* Sets up double buffering at 640x240: each buffer is drawn into while the
   other is displayed, which is why the draw and display halves are configured
   with their y coordinates crossed over. */
void func_801CCA14(void) {
    SetDefDrawEnv(&D_801F7BD0[0].draw, 0, 0, 640, 240);
    SetDefDrawEnv(&D_801F7BD0[1].draw, 0, 240, 640, 240);
    SetDefDispEnv(&D_801F7BD0[1].disp, 0, 0, 640, 240);
    SetDefDispEnv(&D_801F7BD0[0].disp, 0, 240, 640, 240);
    D_801F7BD0[0].disp.isinter = 0;
}

/* Interlaced 640x480. Both halves cover the whole frame buffer rather than
   splitting it, since the interlaced field does the alternating instead. */
void func_801CCAB0(void) {
    SetDefDrawEnv(&D_801F7BD0[0].draw, 0, 0, 640, 480);
    SetDefDrawEnv(&D_801F7BD0[1].draw, 0, 0, 640, 480);
    SetDefDispEnv(&D_801F7BD0[1].disp, 0, 0, 640, 480);
    SetDefDispEnv(&D_801F7BD0[0].disp, 0, 0, 640, 480);
    D_801F7BD0[0].disp.isinter = 1;
    D_801F7BD0[1].disp.isinter = 1;
}

/* Clear the whole frame buffer to black, twice, a frame apart. */
void func_801CCB58(void) {
    RECT rect;

    rect = D_801CA76C;
    DrawSync(0);
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}

/* The same arrangement at 320x240. */
void func_801CCBF4(void) {
    SetDefDrawEnv(&D_801F7BD0[0].draw, 0, 0, 320, 240);
    SetDefDrawEnv(&D_801F7BD0[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&D_801F7BD0[1].disp, 0, 0, 320, 240);
    SetDefDispEnv(&D_801F7BD0[0].disp, 0, 240, 320, 240);
    D_801F7BD0[0].disp.isinter = 0;
}

/* Show a title image: decompress it into a buffer and load it as a TIM, the
   pixels at the origin and the palette below the 480 lines of the screen. The
   first one clears the frame buffer beforehand. The second argument is unused;
   both callers pass the same value as the first. */
int func_801CCC90(int which, int unused) {
    if (which == 0) {
        func_801CCB58();
    }
    func_801CCAB0();
    func_801CD7CC(D_801DCB40[which], D_801E3950);
    func_801CB994(D_801E3950, 640, 0, 0, 480);
    DrawSync(0);
    return 1;
}

/* Counts down a shared timer, reloading it when it has run out, and reports
   whether this call was the one that reached zero. */
int func_801CCD10(int reload) {
    int remaining;

    if (D_801DCB5C == 0) {
        D_801DCB5C = reload;
    }
    remaining = D_801DCB5C - 1;
    D_801DCB5C = remaining;
    return remaining == 0;
}

extern char D_801CA774[], D_801CA780[], D_801CA78C[];
/* PROTO: declared int: a second call that sets v0 is what keeps sched1 from lifting
   0x80016800 above the func_801CDB08 call, as retail has it. The definition
   is void; an unprototyped call in the original would give the same. */
extern int func_801CFC38(int pad);
extern int func_801CDB08(void *dest, char *a, char *b, char *c);
extern void func_801CDDE8(void);

/* Clear 0x80010000..0x80017FFF, start card handling, fill the record at
   0x80016800 through func_801CDB08 from three strings, reset the loader,
   point D_801F7FE8 at the record and set up the title packets. */
void func_801CCD4C(void) {
    unsigned int i;
    int *p = (int *)0x80010000;

    for (i = 0; i < 0x2000; i++) {
        *p++ = 0;
    }
    func_801CFC38(1);
    *(int *)0x80016800 = func_801CDB08((void *)0x80016804, D_801CA774, D_801CA780, D_801CA78C);
    func_801CDDE8();
    D_801F7FE8 = *(EXEC **)0x80016800;
    func_801CBAC4();
}

/* Upload one TIM block — a length word, the frame-buffer rectangle, then the
   pixels — and return the block's length. The second argument is unused. */
int func_801CCDD8(u32 *block, int mode) {
    RECT rect;
    int len = block[0];

    rect.x = ((short *)block)[2];
    rect.y = ((short *)block)[3];
    rect.w = ((short *)block)[4];
    rect.h = ((short *)block)[5];
    LoadImage(&rect, block + 3);
    return len;
}

/* Load a TIM image into the frame buffer: its palette block first if the
   header says there is one, then its pixel block. Returns 0 for something that
   is not a TIM (id 0x10, pixel mode 0-3); otherwise bit 0 is set if a palette
   was loaded and bit 1 if the image was. */
int func_801CCE34(int *tim) {
    int loaded = 0;
    int image;
    int mode;

    if (tim[0] != 0x10 || (tim[1] & 7) >= 4) {
        return 0;
    }
    image = 2;
    mode = tim[1] & 3;
    if (tim[1] & 8) {
        image = func_801CCDD8((u32 *)(tim + 2), 2) / 4 + 2;
        loaded = 1;
        DrawSync(0);
    }
    if (func_801CCDD8((u32 *)(tim + image), mode)) {
        loaded |= 2;
    }
    DrawSync(0);
    return loaded;
}

void func_801CCF00(void) {
    D_801DECD0 = 0x1;
}

extern char D_801CA798[];
extern char D_801CA7AC[];
extern int func_801CF604(int idx, EXEC *dest);
extern void func_801CF120(int x, int y, unsigned int w, unsigned int h);
extern int func_801CF2D4(u32 **ids, unsigned int n, void (*cb)(void));
extern int func_801CF53C(int idx, EXEC *src, void (*cb)(void));
extern void func_801DCB14(void (*cb)(void));
extern int SpuSetTransferStartAddr(int);
extern int func_801DCA5C(int, int);

/* The start-up load, one step per call, with D_801DCB64 as the step. Steps
   0 and 1 fetch two loader records into D_801F7FE8[0] and [1]; step 2 places
   the file whose id is in D_801DCB60, which then points to it; step 3 takes
   three offsets from its header; steps 4 to 9 hand the first block to
   func_801DCA5C and start a request on each record, each wait ended by
   func_801CCF00 setting D_801DECD0. A failure prints a message and skips to
   step 10, which returns 1. */
int func_801CCF14(void) {
    int st = D_801DCB64;
    switch (st) {
    case 0:
        if (func_801CF604(0, D_801F7FE8)) {
            D_801DCB64 = 1;
            break;
        }
        break;
    case 1:
        if (func_801CF604(1, D_801F7FE8 + 1)) {
            D_801DCB64 = 2;
            break;
        }
        break;
    case 2:
        func_801CF120(0x800C0000, 0, 0x100000, 0);
        D_801DECD0 = 0;
        if (!func_801CF2D4(&D_801DCB60, 1, func_801CCF00)) {
            printf(D_801CA798);
            D_801DCB64 = 10;
            break;
        }
        D_801DCB64 = 3;
        break;
    case 3:
        if (D_801DECD0 != 0) {
            u32 x1, x2, x3;

            D_801F7974 = D_801DCB60 + 2;
            x1 = *D_801F7974;
            D_801F7974++;
            D_801F7968 = x1 + (int)D_801DCB60;
            x2 = *D_801F7974;
            D_801F7974++;
            D_801F796C = (u32 *)(x2 + (int)D_801DCB60);
            x3 = *D_801F7974;
            D_801F7974++;
            D_801DCB64 = 4;
            D_801F7970 = (u32 *)(x3 + (int)D_801DCB60);
        }
        break;
    case 4:
        D_801DECD0 = 0;
        func_801DCB14(func_801CCF00);
        SpuSetTransferStartAddr(0x1010);
        func_801DCA5C(D_801F7968, 0x7EFF0);
        D_801DCB64 = 5;
        break;
    case 5:
        if (D_801DECD0 == 0) {
            break;
        }
        func_801DCB14(0);
        D_801DCB64 = 6;
        break;
    case 6:
        D_801DECD0 = 0;
        if (!func_801CF53C(0, D_801F7FE8, func_801CCF00)) {
            printf(D_801CA7AC);
            D_801DCB64 = 10;
            break;
        }
        D_801DCB64 = 7;
        break;
    case 7:
        if (D_801DECD0 == 0) {
            break;
        }
        D_801DCB64 = 8;
        break;
    case 8:
        D_801DECD0 = 0;
        if (!func_801CF53C(1, D_801F7FE8 + 1, func_801CCF00)) {
            printf(D_801CA7AC);
            D_801DCB64 = 10;
            break;
        }
        D_801DCB64 = 9;
        break;
    case 9:
        if (D_801DECD0 == 0) {
            break;
        }
        D_801DCB64 = 10;
        break;
    case 10:
        return 1;
    }
    return 0;
}

/* Load every TIM in a pack: a count, then that many offsets from the start of
   the pack. */
void func_801CD218(u32 *pack) {
    int count;
    int i;
    u32 *offset;

    offset = pack + 1;
    count = *pack;
    for (i = 0; i < count; i++, offset++) {
        func_801CCE34((int *)(*offset + (u32)pack));
    }
}

extern int func_801CCF14(void);
extern int func_801CC944(void);
extern int func_801CCC90(int a, int b);
extern int func_801CBF08(int mode);
extern int func_801CC038(int mode);
/* PROTO: Called without arguments: the register it would read still holds whatever
   the previous call left, so the original passed nothing. */
extern int func_801CFC58();

/* The main state machine. Each state runs a step and most advance by whatever
   the step returns, so a step that is not finished returns zero and is run
   again next frame. State 3 holds the screen for 120 frames less however long
   the work before it took. */
void func_801CD288(void) {
    int busy;
    int wait;
    int start;

    busy = 0;
    if (D_801DCB68 != 0) {
        busy = func_801CCF14();
    }
    switch (D_801DCB3C) {
    case 0:
        D_801DCB3C += func_801CC944();
        break;
    case 1:
        D_801DCB3C += func_801CCC90(0, 0);
        break;
    case 2:
        D_801DCB3C += func_801CBF08(0);
        break;
    case 3:
        if (D_801DCB68 == 0) {
            start = VSync(-1);
            func_801CFC58();
            wait = VSync(-1) - start;
            wait = 120 - wait;
            if (wait <= 0) {
                wait = 1;
            }
        } else {
            wait = 120;
        }
        D_801DCB68 = 1;
        D_801DCB3C += func_801CCD10(wait);
        break;
    case 4:
        D_801DCB3C += func_801CBF08(1);
        break;
    case 5:
        D_801DCB3C += func_801CCC90(1, 1);
        break;
    case 6:
        D_801DCB3C += func_801CC038(0);
        break;
    case 7:
        if (busy != 0) {
            D_801DCB3C = 8;
        }
        break;
    case 8:
        D_801DCB3C += func_801CC038(1);
        break;
    case 9:
        D_801DCB3C = 13;
        break;
    case 13:
        func_801CCBF4();
        D_801DCB3C++;
        break;
    case 14:
        if (busy != 0) {
            func_801CD218(D_801F796C);
            func_801CD218(D_801F7970);
            D_801DCB38 = 1;
        }
        break;
    }
}

/* Exit: copy the second executable record into the third, give it the top of
   RAM for its stack, and pass it to the BIOS to run. Exec does not return. */
void func_801CD46C(void) {
    D_801F7FE8[2] = D_801F7FE8[1];
    D_801F7FE8 += 2;
    D_801F7FE8->s_addr = 0x801FFFF0;
    D_801F7FE8->s_size = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(D_801F7FE8, 1, 0);
}

void func_801CD520(void) {
}

/* Initialise the libraries, waiting until the CD-ROM is ready. */
void func_801CD528(void) {
    ResetCallback();
    func_801DBC44(0);
    while (CdInit() == 0) {
    }
    func_801DBC6C();
    ResetGraph(3);
    SetDispMask(1);
    PadInit(0);
    SetGraphDebug(0);
    func_801D78C4();
    VSync(3);
}

/* Set both buffers up for 640x480, interlaced, both at the origin. */
void func_801CD598(void) {
    int i;

    SetGeomOffset(0, 0);
    for (i = 0; i < 2; i++) {
        SetDefDrawEnv(&D_801F7BD0[i].draw, 0, 0, 640, 480);
        SetDefDispEnv(&D_801F7BD0[i].disp, 0, 0, 640, 480);
        D_801F7BD0[i].draw.tpage = 10;
        D_801F7BD0[i].disp.screen.x = 0;
        D_801F7BD0[i].disp.screen.y = 0;
        D_801F7BD0[i].disp.isinter = 1;
    }
    D_801F97F0 = 0;
}

/* Start on the first buffer, with no clearing and a black clear colour. */
void func_801CD688(void) {
    D_801F7CE8 = &D_801F7BD0[0];
    D_801F7CFC = 0;
    D_801F7D04 = D_801F7CC8;
    D_801F7BD0[0].draw.isbg = 0;
    D_801F7BD0[1].draw.isbg = 0;
    D_801F7BD0[0].draw.r0 = 0;
    D_801F7BD0[0].draw.g0 = 0;
    D_801F7BD0[0].draw.b0 = 0;
    D_801F7BD0[1].draw.r0 = 0;
    D_801F7BD0[1].draw.g0 = 0;
    D_801F7BD0[1].draw.b0 = 0;
}

/* Startup: initialise, put up both buffers' environments, then load. */
void func_801CD6F8(void) {
    func_801CD528();
    func_801CD598();
    func_801CD688();
    VSync(0);
    PutDispEnv(&D_801F7BD0[1].disp);
    PutDrawEnv(&D_801F7BD0[1].draw);
    PutDispEnv(&D_801F7BD0[0].disp);
    PutDrawEnv(&D_801F7BD0[0].draw);
    DrawSync(0);
    VSync(0);
    func_801CCD4C();
}

void func_801CD774(void) {
    DrawSync(0);
    VSyncCallback(0);
    SpuQuit();
    CdFlush();
    func_801D05EC();
    PadStop();
    ResetGraph(3);
    StopCallback();
}

/* LZSS decompression; returns the end of the output. The stream starts with
   the number of bits of each back-reference that are the distance — the rest
   are the length — and then runs of eight items, each run led by a flag byte
   read from bit 0 up, 1 for a literal byte and 0 for a two-byte big-endian
   back-reference. A set bit above the last item ends the run; a zero flag byte
   ends the stream. A distance or length of zero stands for the largest. */
u8 *func_801CD7CC(u8 *src, u8 *dst) {
    int shift;
    u8 flags;
    int mask;
    int maxlen;
    int bit;
    int word;
    int dist;
    int len;
    u8 *from;
    int i;
    int high;

    shift = *src++;
    flags = *src++;
    mask = (1 << shift) - 1;
    maxlen = 1 << (16 - shift);
    while (flags != 0) { bit = flags & 1; while ((flags >>= 1) != 0) { if (bit) {
                *dst++ = *src++;
            } else {
                high = *src++; word = *src++ | (high << 8);
                dist = word & mask;
                if (dist == 0) {
                    dist = mask + 1;
                }
                len = word >> shift;
                if (len == 0) {
                    len = maxlen;
                }
                from = dst - dist;
                for (i = 0; i < len; i++) {
                    *dst++ = *from++;
                }
            } bit = flags & 1; } flags = *src++; }
    return dst;
}

void func_801CD8B0(void) {
    D_801DCB70 = 0;
}

/* func_801CD7CC's format, decoded a budget of bytes at a time so it can be
   spread over frames: the first call of a stream (D_801DCB70 zero) sets up,
   each call produces up to `count` bytes and saves its state, and 1 comes
   back when the stream ends. A zero budget decodes it all at once. */
int func_801CD8C0(u8 *src, u8 *dst, u32 count) {
    u32 budget;
    u32 state;
    u8 *in;
    u8 *out;
    int shift;
    int mask;
    int maxlen;
    u8 *from;
    int len;
    int copied;
    u8 flags;
    u32 n;
    int done;
    int bit;
    int high;
    int word;
    int dist;

    if (count == 0) {
        func_801CD7CC(src, dst);
        return 1;
    }
    budget = D_801DECD8;
    state = D_801DECDC;
    in = D_801DECE0;
    out = D_801DECE4;
    shift = D_801DECE8;
    mask = D_801DECEC;
    maxlen = D_801DECF0;
    from = D_801DECF4;
    copied = D_801DECFC;
    flags = D_801DED00;
    len = D_801DECF8;
    if (D_801DCB70 == 0) {
        in = src;
        out = dst;
        budget = count;
        state = 0;
        shift = *in++;
        mask = (1 << shift) - 1;
        maxlen = 1 << (16 - shift);
    }
    n = 0;
    done = 0;
    while (n < budget && !done) {
        switch (state) {
        case 0:
                flags = *in++;
                if (flags == 0) {
                    done = 1;
                } else {
                    state = 1;
                }
            break;
        case 1:
                bit = flags & 1;
                if ((flags >>= 1) == 0) {
                    state = 0;
                } else if (bit) {
                    *out++ = *in++;
                    n++;
                } else {
                    high = *in++;
                    word = *in++ | (high << 8);
                    dist = word & mask;
                    if (dist == 0) {
                        dist = mask + 1;
                    }
                    len = word >> shift;
                    if (len == 0) {
                        len = maxlen;
                    }
                    from = out - dist;
                    copied = 0;
                    state = 2;
                }
            break;
        case 2:
                if (copied < len) {
                    copied++;
                    *out++ = *from++;
                    n++;
                } else {
                    state = 1;
                }
            break;
        }
    }
    D_801DECD8 = budget;
    D_801DECDC = state;
    D_801DECE0 = in;
    D_801DECE4 = out;
    D_801DECE8 = shift;
    D_801DECEC = mask;
    D_801DECF0 = maxlen;
    D_801DECF4 = from;
    D_801DECF8 = len;
    D_801DECFC = copied;
    D_801DED00 = flags;
    if (done) {
        D_801DCB70 = 0;
        return 1;
    }
    D_801DCB70++;
    return 0;
}
