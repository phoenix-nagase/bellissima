#include "common.h"
#include "psyq/libgpu.h"
#include "variables.h"

/* boot's .bss, 0x801DECD0-0x801DED04: its statics, in this order. */
/* Set by sys_load_done_cb when a load boot_load_step started completes. */
static volatile int sys_load_done;
static int boot_unused; /* FAKE(pad): four cleared bytes no code reaches; an unreferenced static, or the end of one object's .bss before the next object's, which starts on a multiple of 8 */
/* The resumable LZSS decoder's state between calls; see lzss_decode_step. */
static u32 lzss_st_budget;      /* bytes to produce per call */
static u32 lzss_st_state;      /* 0 flag byte next, 1 an item, 2 copying */
static u8 *lzss_st_in;      /* input */
static u8 *lzss_st_out;      /* output */
static int lzss_st_shift;      /* distance bits */
static int lzss_st_mask;      /* distance mask */
static int lzss_st_maxlen;      /* longest copy */
static u8 *lzss_st_from;      /* copy source */
static int lzss_st_len;      /* copy length */
static int lzss_st_copied;      /* bytes copied so far */
static unsigned char lzss_st_flags;    /* flag byte */

GpuBuffer disp_env[2];
/* Which of the two buffers is currently being drawn into, and pointers to the
   selected buffer and its ordering table. */
int disp_buf;
GpuBuffer *disp_cur;
void *disp_ot;
unsigned char disp_ots[0x20];

extern void ClearOTagR(void *table, int size);
extern void DrawOTag(void *table);
extern void DrawSync(int arg);
extern void VSyncCallback(int arg);
extern void SpuQuit(void);
extern void card_stop(void);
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
extern void disp_present(void);
extern void disp_draw_ot(void);
extern void boot_frame(void);
extern void sys_init_hw(void);
extern void disp_init(void);
extern void disp_init_state(void);
extern void sys_init(void);
extern void sys_exec_next(void);
extern void sys_init_files(void);
extern void sys_shutdown(void);
extern void sys_load_tim_pack(u32 *pack);

/* TIM handling. OpenTIM records the image to read and ReadTIM
   reads its description, returning -1 on failure; the shapes are those of the
   library's OpenTIM and ReadTIM. */
extern int OpenTIM(u32 *tim);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *image);
extern int ClearImage(RECT *rect, int r, int g, int b);
/* printf, with the error messages it is given here. */
extern void printf(char *fmt, ...);
u8 boot_image_buf[0x14000];
extern void ResetCallback(void);
extern void SetVideoMode(int arg);
extern void SpuInit(void);
extern int CdInit(void);
extern void SetDispMask(int arg);
extern void PadInit(int arg);
extern void SetGraphDebug(int arg);
extern void InitGeom(void);
extern void disp_clear(void);
extern void disp_set_640x480i(void);
extern u8 *lzss_decode(u8 *src, u8 *dst);
extern void sys_load_tim_at(u8 *tim, int px, int py, int cx, u16 cy);
/* The fade: a full-screen tile per buffer and the drawing mode it needs. */
TILE boot_black_tile[2];
DR_MODE boot_black_mode[2];
/* The title, per buffer: three sprites each with a texture-page packet (USA
   links only the first pair), two sprites each with a texture-page packet,
   two full-screen tiles, then six more sprites each with a texture-page
   packet. */
typedef struct {
    SPRT sprt[3];
    DR_TPAGE mode[3];
    SPRT b[2];
    DR_TPAGE c[2];
    TILE d[2];
    SPRT fade[6];
    DR_TPAGE fmode[6];
} Title;
Title boot_prims[2];
extern void SetGeomOffset(int a, int b);
/* Has the shape of the library's vertical-blank counter: called with -1, it
   returns the number of frames since startup. */
extern int VSync(int mode);

/* Fill a drawing / display environment for a region of the frame buffer. The
   argument shape and the struct sizes match the library's SetDefDrawEnv and
   SetDefDispEnv; left named by address until the callees are converted. */
extern void SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
extern void SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);


/* boot's .data, 0x801DCB38-0x801DCB74. */
/* The two LZSS-compressed images boot_show_image decodes. */
extern const u8 boot_image0[];
extern const u8 boot_image1[];
/* Set when the boot sequence has finished; written by the main state machine. */
int boot_done = 0;
/* The main state machine's state. */
int boot_state = 0;
/* Compressed title images, one per screen; see lzss_decode. */
u8 *boot_images[2] = { (u8 *)boot_image0, (u8 *)boot_image1 };
int boot_logo_t = 0x11;
int boot_screen2_t = 0x23;
int boot_screen2_phase = 0;
int boot_full_t = 0x11;
int boot_black_t = 0x20;
int boot_timer = 0;
u32 *boot_data_file = (u32 *)0x00000002;
volatile int boot_load_state = 0;
int boot_loading = 0;
unsigned char disp_clear_r = 0x78;
unsigned char disp_clear_g = 0x78;
unsigned char disp_clear_b = 0x78;
/* Calls made on the current stream; zero starts a new one. */
short lzss_stream_calls = 0;

/* boot's uninitialised data: commons, which the linker places. */
volatile int boot_spu_data;
u32 *volatile boot_tim_pack0;
u32 *volatile boot_tim_pack1;
u32 *boot_hdr_cursor;
EXEC *sys_exec;
int disp_frames;

/* Empty: the first thing main calls. */
void __main(void) {
}

INCLUDE_ASM("asm/usa/main/nonmatchings/boot", _start); /* HASM: hand-written assembly */

/* End of frame: set the clear colour of the buffer being drawn, then put up
   the display and drawing environments of the one just finished. The unused
   array is real: the frame has 16 bytes no instruction touches, and an unused
   local array is the one thing this compiler still allocates. */
void disp_present(void) {
    int unused[4]; /* FAKE(pad): the frame has 16 bytes no instruction touches */

    disp_env[disp_buf].draw.r0 = disp_clear_r;
    disp_env[disp_buf].draw.g0 = disp_clear_g;
    disp_env[disp_buf].draw.b0 = disp_clear_b;
    PutDispEnv(&disp_cur->disp);
    PutDrawEnv(&disp_cur->draw);
    disp_frames++;
}

/* Flips to the other buffer and points the current-buffer and ordering-table
   globals at it. */
void disp_flip(void) {
    int next;

    next = (disp_buf == 0);
    disp_buf = next;
    disp_cur = &disp_env[next];
    disp_ot = &disp_ots[next * 0x10];
    ClearOTagR(disp_ot, 4);
}

/* Draws the current ordering table, from its last entry (ClearOTagR builds
   it in reverse). */
void disp_draw_ot(void) {
    DrawOTag((char *) disp_ot + 0xC);
}

/* main: set up, run the state machine once a frame until it sets the quit
   flag, then shut down and hand over to the next executable. */
void main(void) {
    sys_init();
    do {
        disp_flip();
        boot_frame();
        DrawSync(0);
        VSync(0);
        disp_present();
        disp_draw_ot();
    } while (boot_done == 0);
    sys_shutdown();
    sys_exec_next();
}

/* Load a list of TIM images to the frame buffer at the positions they carry. */
void sys_load_tim_list(u32 **list, u16 count) {
    TIM_IMAGE image;
    u16 i;

    for (i = 0; i < count; i++, list++) {
        if (OpenTIM(*list) == -1) {
            printf("Can't open TIM\n");
        }
        if (ReadTIM(&image) == (TIM_IMAGE *)-1) {
            printf("Can't read TIM\n");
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
void sys_load_tim_at(u8 *tim, int px, int py, int cx, u16 cy) {
    TIM_IMAGE image;
    RECT rect;
    RECT *r;

    if (OpenTIM((u32 *)tim) == -1) {
        printf("Can't open TIM\n");
    }
    if (ReadTIM(&image) == (TIM_IMAGE *)-1) {
        printf("Can't read TIM\n");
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

/* The two title images, LZSS-compressed (lzss_decode). Their bytes are not
   written here: the build takes them from the image being matched. The first
   is compressed differently outside the American release. */
const u8 boot_image0[] = {
#include "assets/boot_image0.inc"
};
const u8 boot_image1[] = {
#include "assets/boot_image1.inc"
};

extern void SetTile(TILE *p);
extern void SetSprt(SPRT *p);
extern void SetSemiTrans(void *p, int flag);
extern unsigned short GetTPage(int tp, int abr, int x, int y);
extern int GetClut(int x, int y);
extern void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage);
extern void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);

/* Set up, for both buffers, the fade tile and its drawing mode and the
   title's sprites, tiles and texture-page packets, with texture pages taken
   from three coordinate tables. */
void boot_init_prims(void) {
    int xs[6] = { 640, 704, 768, 640, 704, 768 };
    int xt[6] = { 640, 768, 896, 640, 768, 896 };
    int ys[6] = { 0, 0, 0, 256, 256, 256 };
    int j, i;
    SPRT *sp;
    DR_TPAGE *tp;
    TILE *dp;
    TILE *tile;
    Title *ti;

    for (j = 0; j < 2; j++) {
        tile = &boot_black_tile[j];
        SetTile(tile);
        SetSemiTrans(tile, 1);
        boot_black_tile[j].tag.r0 = 0x10;
        boot_black_tile[j].tag.g0 = 0x10;
        boot_black_tile[j].tag.b0 = 0x10;
        tile->w = 0x280;
        tile->x0 = 0;
        tile->y0 = 0;
        tile->h = 0x1E0;
        SetDrawMode(&boot_black_mode[j], 1, 0, GetTPage(0, 2, 0x280, 0), 0);

        ti = &boot_prims[j];
        sp = ti->sprt;
        tp = ti->mode;
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
        for (i = 0; i < 3; i++, sp++, tp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage(tp, 0, 0, GetTPage(0, 0, xs[i], ys[i]));
        }
        ti->sprt[0].u0 = 0; ti->sprt[0].v0 = 0;
        ti->sprt[0].w = 0x100; ti->sprt[0].h = 0xF0;
        ti->sprt[0].x0 = 0; ti->sprt[0].y0 = 0;
        ti->sprt[1].u0 = 0; ti->sprt[1].v0 = 0;
        ti->sprt[1].w = 0x100; ti->sprt[1].h = 0xF0;
        ti->sprt[1].x0 = 0x100; ti->sprt[1].y0 = 0;
        ti->sprt[2].u0 = 0; ti->sprt[2].v0 = 0;
        ti->sprt[2].w = 0x80; ti->sprt[2].h = 0xF0;
        ti->sprt[2].x0 = 0x200; ti->sprt[2].y0 = 0;
#else
        SetSprt(sp);
        sp->clut = GetClut(0, 0x1E0);
        sp->u0 = 0;
        sp->v0 = 0;
        sp->w = 0xB2;
        sp->h = 0x80;
        sp->x0 = 0xE7;
        sp->y0 = 0xB0;
        SetDrawTPage(tp, 0, 0, GetTPage(1, 0, xt[0], ys[0]));
#endif

        sp = ti->b;
        tp = ti->c;
        dp = ti->d;
        for (i = 0; i < 2; i++, sp++, tp++, dp++) {
            SetSprt(sp);
            sp->clut = GetClut(0, 0x1E0);
            SetDrawTPage(tp, 0, 0, GetTPage(0, 0, xs[i], ys[i]));
            SetTile(dp);
        }
        ti->d[0].tag.r0 = 0;
        ti->d[0].tag.g0 = 0;
        ti->d[0].tag.b0 = 0;
        ti->d[0].x0 = 0x50;
        ti->d[0].y0 = 0x102;
        ti->d[0].w = 0x1E0;
        ti->d[0].h = 0x1E;
        ti->d[1].y0 = 0xFF;
        ti->d[1].h = 3;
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
            SetDrawTPage(tp, 0, 0, GetTPage(1, 0, xt[i], ys[i]));
        }
        ti->fade[0].u0 = 0; ti->fade[0].v0 = 0;
        ti->fade[0].w = 0x100; ti->fade[0].h = 0x100;
        ti->fade[0].x0 = 0; ti->fade[0].y0 = 0;
        ti->fade[1].u0 = 0; ti->fade[1].v0 = 0;
        ti->fade[1].w = 0x100; ti->fade[1].h = 0x100;
        ti->fade[1].x0 = 0x100; ti->fade[1].y0 = 0;
        ti->fade[2].u0 = 0; ti->fade[2].v0 = 0;
        ti->fade[2].w = 0x80; ti->fade[2].h = 0x100;
        ti->fade[2].x0 = 0x200; ti->fade[2].y0 = 0;
        ti->fade[3].u0 = 0; ti->fade[3].v0 = 0;
        ti->fade[3].w = 0x100; ti->fade[3].h = 0xF0;
        ti->fade[3].x0 = 0; ti->fade[3].y0 = 0x100;
        ti->fade[4].u0 = 0; ti->fade[4].v0 = 0;
        ti->fade[4].w = 0x100; ti->fade[4].h = 0xF0;
        ti->fade[4].x0 = 0x100; ti->fade[4].y0 = 0x100;
        ti->fade[5].u0 = 0; ti->fade[5].v0 = 0;
        ti->fade[5].w = 0x80; ti->fade[5].h = 0xF0;
        ti->fade[5].x0 = 0x200; ti->fade[5].y0 = 0x100;
        sp = 0; /* FAKE(dead): sp has to be mentioned after the last use of ti; what the original had here is unknown */
    }
}

/* One step of fading the title sprite in or out over 17 frames: set its
   brightness and link it and its texture-page packet into the ordering
   table (Europe and Japan: all three sprites and their packets). Returns 1 when the
   fade is done. */
int boot_logo_fade(int fade_in) {
    Title *t = &boot_prims[disp_buf];
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    SPRT *sp = t->sprt;
#endif
    DR_TPAGE *mode = t->mode;
    int c;

    if (fade_in == 0) {
        c = 128 - (boot_logo_t - 1) * 8;
    } else {
        c = (boot_logo_t - 1) * 8;
    }
    if (c > 128) {
        c = 128;
    } else if (c < 0) {
        c = 0;
    }
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    sp->tag.r0 = c;
    sp->tag.g0 = c;
    sp->tag.b0 = c;
    addPrim(disp_ot, sp);
    sp++;
    addPrim(disp_ot, mode);
    mode++;
    sp->tag.r0 = c;
    sp->tag.g0 = c;
    sp->tag.b0 = c;
    addPrim(disp_ot, sp);
    sp++;
    addPrim(disp_ot, mode);
    mode++;
    sp->tag.r0 = c;
    sp->tag.g0 = c;
    sp->tag.b0 = c;
    addPrim(disp_ot, sp);
    addPrim(disp_ot, mode);
#else
    t->sprt[0].tag.r0 = c;
    t->sprt[0].tag.g0 = c;
    t->sprt[0].tag.b0 = c;
    addPrim(disp_ot, &t->sprt[0]);
    addPrim(disp_ot, mode);
#endif
    if (--boot_logo_t < 0) {
        boot_logo_t = 17;
        return 1;
    }
    return 0;
}

/* One step, of 36 frames, of the title's second stage, called with 0, or of
   fading out its two lower sprites, called with 1. With 0 the first tile is
   always linked, and the phase in boot_screen2_phase picks the rest: 0 widens and
   brightens the second tile, 1 darkens it and moves the two sprites up into
   place, 2 resets the phase and returns 1. With 1, returns 1 when done. */
int boot_screen2_step(int arg) {
    SPRT *b;
    DR_TPAGE *c;
    TILE *d;
    int v, y;
    short w2;
    int r;

    if (arg == 0) {
        Title *t = &boot_prims[disp_buf];
        b = t->b;
        c = t->c;
        d = &t->d[0];
        addPrim(disp_ot, d);
        d = &t->d[1];
        switch (boot_screen2_phase) {
        case 0: {
            int w;
            v = 0x80 - (boot_screen2_t - 1) * 128 / 34;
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
            addPrim(disp_ot, d);
            if (--boot_screen2_t < 0) {
                boot_screen2_t = 0x23;
                boot_screen2_phase++;
            }
            break;
        }
        case 1: {
            int w;
            v = (boot_screen2_t - 1) * 128 / 34;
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
            addPrim(disp_ot, d);
            y = 0xE1 + v * 234375 / 1000000;
            b->tag.r0 = 0x80;
            b->tag.g0 = 0x80;
            b->tag.b0 = 0x80;
            b->x0 = 0x50;
            b->y0 = y;
            addPrim(disp_ot, b);
            b++;
            addPrim(disp_ot, c);
            c++;
            b->tag.r0 = 0x80;
            b->tag.g0 = 0x80;
            b->tag.b0 = 0x80;
            b->x0 = 0x150;
            b->y0 = y;
            addPrim(disp_ot, b);
            addPrim(disp_ot, c);
            if (--boot_screen2_t < 0) {
                boot_screen2_t = 0x23;
                boot_screen2_phase++;
            }
            break;
        }
        case 2:
            boot_screen2_phase = 0;
            return 1;
        }
        return 0;
    } else {
        Title *t = &boot_prims[disp_buf];
        SPRT *b = t->b;
        DR_TPAGE *c = t->c;
        int v;
        v = (boot_screen2_t - 1) * 128 / 34;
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
        addPrim(disp_ot, b);
        b++;
        addPrim(disp_ot, c);
        c++;
        b->tag.r0 = v;
        b->tag.g0 = v;
        b->tag.b0 = v;
        b->x0 = 0x150;
        b->y0 = 0xE1;
        addPrim(disp_ot, b);
        addPrim(disp_ot, c);
        if (--boot_screen2_t < 0) {
            boot_screen2_t = 0x23;
            r = 1;
        } else {
            r = 0;
        }
        return r;
    }
}

/* One step of fading the six sprites of the title in or out over 17 frames,
   as boot_logo_fade does for the first set. Returns 1 when the fade is done. */
int boot_full_fade(int fade_in) {
    Title *t = &boot_prims[disp_buf];
    SPRT *s = t->fade;
    u32 *m = (u32 *)t->fmode;
    int c;

    if (fade_in == 0) {
        c = 128 - (boot_full_t - 1) * 8;
    } else {
        c = (boot_full_t - 1) * 8;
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
    addPrim(disp_ot, s); \
    s++; \
    addPrim(disp_ot, m); \
    m += 2;
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
    FADE_STEP
#undef FADE_STEP
    if (--boot_full_t < 0) {
        boot_full_t = 17;
        return 1;
    }
    return 0;
}

/* One step of a fade: link this buffer's full-screen tile and the drawing
   mode it needs into the ordering table. Returns 1 when the 32 steps are up. */
int boot_black_step(void) {
    addPrim(disp_ot, &boot_black_tile[disp_buf]);
    addPrim(disp_ot, &boot_black_mode[disp_buf]);
    if (--boot_black_t != 0) {
        return 0;
    }
    boot_black_t = 32;
    return 1;
}

/* Sets up double buffering at 640x240: each buffer is drawn into while the
   other is displayed, which is why the draw and display halves are configured
   with their y coordinates crossed over. Europe places the display at 2, 23
   on the screen. */
void disp_set_640x240(void) {
    SetDefDrawEnv(&disp_env[0].draw, 0, 0, 640, 240);
    SetDefDrawEnv(&disp_env[1].draw, 0, 240, 640, 240);
    SetDefDispEnv(&disp_env[1].disp, 0, 0, 640, 240);
    SetDefDispEnv(&disp_env[0].disp, 0, 240, 640, 240);
#ifdef REGION_PAL
    disp_env[0].disp.screen.x = 2;
    disp_env[1].disp.screen.x = 2;
    disp_env[0].disp.screen.y = 23;
    disp_env[1].disp.screen.y = 23;
#endif
    disp_env[0].disp.isinter = 0;
}

/* Interlaced 640x480. Both halves cover the whole frame buffer rather than
   splitting it, since the interlaced field does the alternating instead.
   Europe places the display at 2, 23 on the screen. */
void disp_set_640x480i(void) {
    SetDefDrawEnv(&disp_env[0].draw, 0, 0, 640, 480);
    SetDefDrawEnv(&disp_env[1].draw, 0, 0, 640, 480);
    SetDefDispEnv(&disp_env[1].disp, 0, 0, 640, 480);
    SetDefDispEnv(&disp_env[0].disp, 0, 0, 640, 480);
#ifdef REGION_PAL
    disp_env[0].disp.screen.x = 2;
    disp_env[1].disp.screen.x = 2;
    disp_env[0].disp.screen.y = 23;
    disp_env[1].disp.screen.y = 23;
#endif
    disp_env[0].disp.isinter = 1;
    disp_env[1].disp.isinter = 1;
}

/* Clear the whole frame buffer to black, twice, a frame apart. The first
   Japanese release clears to (1, 1, 1); Rev 1 prints "Cleared" afterwards. */
#ifdef REGION_JAPAN
/* The frame buffer's rectangle, which the routine copies to its frame: 480
   lines in the first Japanese release, 511 from Rev 1 on. */
#ifdef REGION_JPN
const RECT disp_clear_rect = { 0, 0, 640, 480 };
#else
const RECT disp_clear_rect = { 0, 0, 640, 511 };
#endif
void disp_clear(void) {
    RECT rect = disp_clear_rect;

    DrawSync(0);
    VSync(0);
    ClearImage(&rect, USA_JPN_JPN1(0, 1, 0), USA_JPN_JPN1(0, 1, 0), USA_JPN_JPN1(0, 1, 0));
    DrawSync(0);
    VSync(0);
    ClearImage(&rect, USA_JPN_JPN1(0, 1, 0), USA_JPN_JPN1(0, 1, 0), USA_JPN_JPN1(0, 1, 0));
    DrawSync(0);
#ifdef REGION_JPN1
    printf("Cleared\n");
#endif
}
#else
void disp_clear(void) {
    RECT rect = { 0, 0, 640, 511 };

    DrawSync(0);
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}
#endif

/* The same arrangement at 320x240. */
void disp_set_320x240(void) {
    SetDefDrawEnv(&disp_env[0].draw, 0, 0, 320, 240);
    SetDefDrawEnv(&disp_env[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&disp_env[1].disp, 0, 0, 320, 240);
    SetDefDispEnv(&disp_env[0].disp, 0, 240, 320, 240);
    disp_env[0].disp.isinter = 0;
}

/* Show a title image: decompress it into a buffer and load it as a TIM, the
   pixels at the origin and the palette below the 480 lines of the screen. The
   first one clears the frame buffer beforehand. Both callers pass the same
   value as the first for the second argument, which only Europe and Japan
   read: the image is shown at 640x240 when it is 0, interlaced at 640x480
   otherwise. The first Japanese release does not clear the frame buffer. */
int boot_show_image(int which, int mode) {
#ifndef REGION_JPN
    if (which == 0) {
        disp_clear();
    }
#endif
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
    if (mode == 0) {
        disp_set_640x240();
    } else {
        disp_set_640x480i();
    }
#else
    disp_set_640x480i();
#endif
    lzss_decode(boot_images[which], boot_image_buf);
    sys_load_tim_at(boot_image_buf, 640, 0, 0, 480);
    DrawSync(0);
    return 1;
}

/* Counts down a shared timer, reloading it when it has run out, and reports
   whether this call was the one that reached zero. */
int boot_timer_step(int reload) {
    int remaining;

    if (boot_timer == 0) {
        boot_timer = reload;
    }
    remaining = boot_timer - 1;
    boot_timer = remaining;
    return remaining == 0;
}

/* PROTO: declared int: a second call that sets v0 is what keeps sched1 from lifting
   0x80016800 above the filetab_read call, as retail has it. The definition
   is void; an unprototyped call in the original would give the same. */
extern int save_init(int pad);
extern int filetab_read(void *dest, char *a, char *b, char *c);
extern void cdld_init(void);

/* Clear 0x80010000..0x80017FFF, start card handling, fill the record at
   0x80016800 through filetab_read from three strings, reset the loader,
   point sys_exec at the record and set up the title packets. */
void sys_init_files(void) {
    unsigned int i;
    int *p = (int *)0x80010000;

    for (i = 0; i < 0x2000; i++) {
        *p++ = 0;
    }
    save_init(1);
    *(int *)0x80016800 = filetab_read((void *)0x80016804, "\\ACE2.DAT;1", "\\ACE2.STH;1", "\\ACE2.STP;1");
    cdld_init();
    sys_exec = *(EXEC **)0x80016800;
    boot_init_prims();
}

/* Upload one TIM block — a length word, the frame-buffer rectangle, then the
   pixels — and return the block's length. The second argument is unused. */
int sys_load_tim_block(u32 *block, int mode) {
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
int sys_load_tim(int *tim) {
    int loaded = 0;
    int image;
    int mode;

    if (tim[0] != 0x10 || (tim[1] & 7) >= 4) {
        return 0;
    }
    image = 2;
    mode = tim[1] & 3;
    if (tim[1] & 8) {
        image = sys_load_tim_block((u32 *)(tim + 2), 2) / 4 + 2;
        loaded = 1;
        DrawSync(0);
    }
    if (sys_load_tim_block((u32 *)(tim + image), mode)) {
        loaded |= 2;
    }
    DrawSync(0);
    return loaded;
}

/* Load completion callback of boot_load_step: sets sys_load_done. */
void sys_load_done_cb(void) {
    sys_load_done = 0x1;
}

extern int cdq_read_exec_header(int idx, EXEC *dest);
extern void cdq_set_load_area(int x, int y, unsigned int w, unsigned int h);
extern int cdq_load_list(u32 **ids, unsigned int n, void (*cb)(void));
extern int cdq_load_entry(int idx, EXEC *src, void (*cb)(void));
extern void SpuSetTransferCallback(void (*cb)(void));
extern int SpuSetTransferStartAddr(int);
extern int SpuWrite(int, int);

/* The start-up load, one step per call, with boot_load_state as the step. Steps
   0 and 1 fetch two loader records into sys_exec[0] and [1]; step 2 places
   the file whose id is in boot_data_file, which then points to it; step 3 takes
   three offsets from its header; steps 4 to 9 hand the first block to
   SpuWrite and start a request on each record, each wait ended by
   sys_load_done_cb setting sys_load_done. A failure prints a message and skips to
   step 10, which returns 1. */
int boot_load_step(void) {
    int st = boot_load_state;
    switch (st) {
    case 0:
        if (cdq_read_exec_header(0, sys_exec)) {
            boot_load_state = 1;
            break;
        }
        break;
    case 1:
        if (cdq_read_exec_header(1, sys_exec + 1)) {
            boot_load_state = 2;
            break;
        }
        break;
    case 2:
        cdq_set_load_area(0x800C0000, 0, 0x100000, 0);
        sys_load_done = 0;
        if (!cdq_load_list(&boot_data_file, 1, sys_load_done_cb)) {
            printf("FAIL VAB READREQ\n");
            boot_load_state = 10;
            break;
        }
        boot_load_state = 3;
        break;
    case 3:
        if (sys_load_done != 0) {
            u32 x1, x2, x3;

            boot_hdr_cursor = boot_data_file + 2;
            x1 = *boot_hdr_cursor;
            boot_hdr_cursor++;
            boot_spu_data = x1 + (int)boot_data_file;
            x2 = *boot_hdr_cursor;
            boot_hdr_cursor++;
            boot_tim_pack0 = (u32 *)(x2 + (int)boot_data_file);
            x3 = *boot_hdr_cursor;
            boot_hdr_cursor++;
            boot_load_state = 4;
            boot_tim_pack1 = (u32 *)(x3 + (int)boot_data_file);
        }
        break;
    case 4:
        sys_load_done = 0;
        SpuSetTransferCallback(sys_load_done_cb);
        SpuSetTransferStartAddr(0x1010);
        SpuWrite(boot_spu_data, 0x7EFF0);
        boot_load_state = 5;
        break;
    case 5:
        if (sys_load_done == 0) {
            break;
        }
        SpuSetTransferCallback(0);
        boot_load_state = 6;
        break;
    case 6:
        sys_load_done = 0;
        if (!cdq_load_entry(0, sys_exec, sys_load_done_cb)) {
            printf("FAIL REQCOMP\n");
            boot_load_state = 10;
            break;
        }
        boot_load_state = 7;
        break;
    case 7:
        if (sys_load_done == 0) {
            break;
        }
        boot_load_state = 8;
        break;
    case 8:
        sys_load_done = 0;
        if (!cdq_load_entry(1, sys_exec + 1, sys_load_done_cb)) {
            printf("FAIL REQCOMP\n");
            boot_load_state = 10;
            break;
        }
        boot_load_state = 9;
        break;
    case 9:
        if (sys_load_done == 0) {
            break;
        }
        boot_load_state = 10;
        break;
    case 10:
        return 1;
    }
    return 0;
}

/* Load every TIM in a pack: a count, then that many offsets from the start of
   the pack. */
void sys_load_tim_pack(u32 *pack) {
    int count;
    int i;
    u32 *offset;

    offset = pack + 1;
    count = *pack;
    for (i = 0; i < count; i++, offset++) {
        sys_load_tim((int *)(*offset + (u32)pack));
    }
}

extern int boot_load_step(void);
extern int boot_black_step(void);
extern int boot_show_image(int a, int b);
extern int boot_logo_fade(int mode);
extern int boot_screen2_step(int mode);
/* PROTO: Called without arguments: the register it would read still holds whatever
   the previous call left, so the original passed nothing. */
extern int save_boot_load();

/* The main state machine. Each state runs a step and most advance by whatever
   the step returns, so a step that is not finished returns zero and is run
   again next frame. State 3 holds the screen for two seconds (BOOT_HOLD
   frames) less however long the work before it took. */
#ifdef REGION_EUROPE
#define BOOT_HOLD 100
#else
#define BOOT_HOLD 120
#endif
void boot_frame(void) {
    int busy;
    int wait;
    int start;

    busy = 0;
    if (boot_loading != 0) {
        busy = boot_load_step();
    }
    switch (boot_state) {
    case 0:
        boot_state += boot_black_step();
        break;
    case 1:
        boot_state += boot_show_image(0, 0);
        break;
    case 2:
        boot_state += boot_logo_fade(0);
        break;
    case 3:
        if (boot_loading == 0) {
            start = VSync(-1);
            save_boot_load();
            wait = VSync(-1) - start;
            wait = BOOT_HOLD - wait;
            if (wait <= 0) {
                wait = 1;
            }
        } else {
            wait = BOOT_HOLD;
        }
        boot_loading = 1;
        boot_state += boot_timer_step(wait);
        break;
    case 4:
        boot_state += boot_logo_fade(1);
        break;
    case 5:
        boot_state += boot_show_image(1, 1);
        break;
    case 6:
        boot_state += boot_screen2_step(0);
        break;
    case 7:
        if (busy != 0) {
            boot_state = 8;
        }
        break;
    case 8:
        boot_state += boot_screen2_step(1);
        break;
    case 9:
        boot_state = 13;
        break;
    case 13:
        disp_set_320x240();
        boot_state++;
        break;
    case 14:
        if (busy != 0) {
            sys_load_tim_pack(boot_tim_pack0);
            sys_load_tim_pack(boot_tim_pack1);
            boot_done = 1;
        }
        break;
    }
}

/* Exit: copy the second executable record into the third, give it the top of
   RAM for its stack, and pass it to the BIOS to run. Exec does not return. */
void sys_exec_next(void) {
    sys_exec[2] = sys_exec[1];
    sys_exec += 2;
    sys_exec->s_addr = 0x801FFFF0;
    sys_exec->s_size = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(sys_exec, 1, 0);
}

/* Empty here: stands where the game program has snd_cd_enable, called by
   cdvol_mute with 0 before muting CD audio and 1 after setting its level. */
void snd_cd_enable(void) {
}

/* Initialise the libraries, waiting until the CD-ROM is ready. The video
   mode is NTSC (0), or PAL (1) in Europe. */
void sys_init_hw(void) {
    ResetCallback();
#ifdef REGION_EUROPE
    SetVideoMode(1);
#else
    SetVideoMode(0);
#endif
    while (CdInit() == 0) {
    }
    SpuInit();
    ResetGraph(3);
    SetDispMask(1);
    PadInit(0);
    SetGraphDebug(0);
    InitGeom();
    VSync(3);
}

/* Set both buffers up for 640x480, interlaced, both at the origin (Europe:
   the display moved to 2, 23 on the screen). */
void disp_init(void) {
    int i;

    SetGeomOffset(0, 0);
    for (i = 0; i < 2; i++) {
        SetDefDrawEnv(&disp_env[i].draw, 0, 0, 640, 480);
        SetDefDispEnv(&disp_env[i].disp, 0, 0, 640, 480);
        disp_env[i].draw.tpage = 10;
        disp_env[i].disp.screen.x = NTSC_PAL(0, 2);
        disp_env[i].disp.screen.y = NTSC_PAL(0, 23);
        disp_env[i].disp.isinter = 1;
    }
    disp_frames = 0;
}

/* Start on the first buffer, with no clearing and a black clear colour. */
void disp_init_state(void) {
    disp_cur = &disp_env[0];
    disp_buf = 0;
    disp_ot = disp_ots;
    disp_env[0].draw.isbg = 0;
    disp_env[1].draw.isbg = 0;
    disp_env[0].draw.r0 = 0;
    disp_env[0].draw.g0 = 0;
    disp_env[0].draw.b0 = 0;
    disp_env[1].draw.r0 = 0;
    disp_env[1].draw.g0 = 0;
    disp_env[1].draw.b0 = 0;
}

/* Startup: initialise, put up both buffers' environments, then load. */
void sys_init(void) {
    sys_init_hw();
    disp_init();
    disp_init_state();
    VSync(0);
    PutDispEnv(&disp_env[1].disp);
    PutDrawEnv(&disp_env[1].draw);
    PutDispEnv(&disp_env[0].disp);
    PutDrawEnv(&disp_env[0].draw);
    DrawSync(0);
    VSync(0);
    sys_init_files();
}

/* Stops drawing, callbacks, sound, CD and pads, and resets the GPU, before
   another program is run. */
void sys_shutdown(void) {
    DrawSync(0);
    VSyncCallback(0);
    SpuQuit();
    CdFlush();
    card_stop();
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
u8 *lzss_decode(u8 *src, u8 *dst) {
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

/* Makes the next lzss_decode_step call start a new stream. */
void lzss_stream_reset(void) {
    lzss_stream_calls = 0;
}

/* lzss_decode's format, decoded a budget of bytes at a time so it can be
   spread over frames: the first call of a stream (lzss_stream_calls zero) sets up,
   each call produces up to `count` bytes and saves its state, and 1 comes
   back when the stream ends. A zero budget decodes it all at once. */
int lzss_decode_step(u8 *src, u8 *dst, u32 count) {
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
        lzss_decode(src, dst);
        return 1;
    }
    budget = lzss_st_budget;
    state = lzss_st_state;
    in = lzss_st_in;
    out = lzss_st_out;
    shift = lzss_st_shift;
    mask = lzss_st_mask;
    maxlen = lzss_st_maxlen;
    from = lzss_st_from;
    copied = lzss_st_copied;
    flags = lzss_st_flags;
    len = lzss_st_len;
    if (lzss_stream_calls == 0) {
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
    lzss_st_budget = budget;
    lzss_st_state = state;
    lzss_st_in = in;
    lzss_st_out = out;
    lzss_st_shift = shift;
    lzss_st_mask = mask;
    lzss_st_maxlen = maxlen;
    lzss_st_from = from;
    lzss_st_len = len;
    lzss_st_copied = copied;
    lzss_st_flags = flags;
    if (done) {
        lzss_stream_calls = 0;
        return 1;
    }
    lzss_stream_calls++;
    return 0;
}
