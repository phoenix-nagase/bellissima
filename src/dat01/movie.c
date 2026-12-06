#include "common.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"


/* movie's .bss, 0x80182AF8-0x801E8540: its statics, in this order. */
static volatile int mov_vblanks;
static volatile int mov_vblank_limit; /* re-read right after each store in main */
static volatile int mov_stall_from;
static int mov_unused; /* FAKE(pad): four cleared bytes no code reaches; purpose unknown */
static DecEnv mov_dec;
static char mov_ring[0x10000];
static int mov_vlcbuf0[0x28000 / 4];
static int mov_vlcbuf1[0x28000 / 4];
static int mov_imgbuf0[0x2D00 / 4];
static int mov_imgbuf1[0x2D00 / 4];

/* movie's .data, 0x8016F938-0x8016F94C. */
unsigned char *mov_game_data = (unsigned char *)0x80010000;
int mov_last_frame = 0x7FFFFFFF;
volatile int mov_start_vblank = 0;
int mov_width = 0;
int mov_height = 0;

/* movie's uninitialised data: commons, which the linker places. */
int mov_screen_x;
int mov_screen_y;
unsigned int mov_end_frame;
volatile int mov_end;
int mov_frame_no;
unsigned char *sys_exec;

void __main(void) {
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/movie", _start); /* HASM: hand-written assembly */

/* Sets CD audio mixing, stereo (a0 = 0) or both channels to both sides
   (a0 != 0), then turns CD audio on at volume a1 with the
   master volume at 0x3FFF, through SpuSetCommonAttr. */
void snd_cd_setup(int a0, int a1)
{
    SpuCommonAttr s;
    CdlATV atv[2] = { { 0x7F, 0, 0x7F, 0 }, { 0x44, 0x44, 0x44, 0x44 } };

    CdMix(a0 == 0 ? (int)&atv[0] : (int)&atv[1]);

    s.mask = 0x2C3;
    s.mvol.left = 0x3FFF;
    s.mvol.right = 0x3FFF;
    s.cd.volume.left = a1;
    s.cd.volume.right = a1;
    s.cd.mix = 1;

    SpuSetCommonAttr((Dev2A0 *)(&s));
}

/* Sets the master and CD audio volumes to 0 and CD audio off. */
void snd_mute(void) {
    SpuCommonAttr s;

    s.mask = 0x2C3;
    s.mvol.left = 0;
    s.mvol.right = 0;
    s.cd.volume.left = 0;
    s.cd.volume.right = 0;
    s.cd.mix = 0;

    SpuSetCommonAttr((void *)&s);
}

/* Vertical-blank callback during the movie: counts mov_vblanks and sets
   mov_end when the stream's frame number has not moved for 30 of them (from
   mov_stall_from on), or when mov_vblank_limit have passed since the frames
   started (mov_start_vblank). Europe counts 25 and its other frame counts
   are scaled the same way, for 50 fields a second. */
void mov_watchdog_cb(void)
{
    mov_vblanks = mov_vblanks + 1;
    (void)mov_vblanks; /* FAKE(expr): discarded read; kept from the matched draft; purpose unknown */

    if (mov_vblanks % NTSC_PAL(30, 25) == 0) {
        if (mov_vblanks >= mov_stall_from) {
            if (mov_last_frame >= mov_frame_no) {
                mov_end = 1;
            }
        }
        mov_last_frame = mov_frame_no;
    }

    if (mov_vblanks - mov_start_vblank >= mov_vblank_limit) {
        mov_end = 1;
    }

    if (mov_frame_no != 0 || mov_vblanks >= NTSC_PAL(0xB5, 0x97)) {
        if (mov_start_vblank == 0) {
            mov_start_vblank = mov_vblanks - NTSC_PAL(0x1E, 0x19);
            if (mov_start_vblank <= 0) {
                mov_start_vblank = 1;
            }
        }
    }
}

/* Points the file table at 0x80016804, starts the CD loader and copies the
   first EXEC record at 0x80016800 to the one 0x78 bytes on, which sys_exec
   then points at. */
void sys_init_files(void)
{
    unsigned char *p;

    filetab_set((void *)0x80016804);
    cdld_init();

    p = (unsigned char *)D_80016800;
    sys_exec = p;
    *(S60 *)(p + 0x78) = *(S60 *)p;
    sys_exec = sys_exec + 0x78;
}

/* Resets callbacks (Europe: then sets the PAL video mode), CD (retrying
   CdInit until it succeeds), pads, sound and the GPU, waits three frames,
   then sys_init_files. */
void sys_init_hw(void)
{
    ResetCallback();
#ifdef REGION_EUROPE
    SetVideoMode(1);
#endif
    while (CdInit() == 0)
        ;
    pad_init();
    ChangeClearPAD(0);
    SpuInit();
    ResetGraph(3);
    SetDispMask(1);
    VSync(3);
    SetGraphDebug(0);
    sys_init_files();
}

/* Stops drawing, callbacks, sound, the four root counters, CD and pads, and
   resets the GPU, before the next program is run. */
void sys_shutdown(void) {
    DrawSync(0);
    VSyncCallback(0);
    SpuQuit();
    StopRCnt(0xF2000000);
    StopRCnt(0xF2000001);
    StopRCnt(0xF2000002);
    StopRCnt(0xF2000003);
    CdFlush();
    pad_stop();
    ResetGraph(3);
    StopCallback();
}

/* Moves the 192x256 frame-buffer area at (512, 256) to (320, 0)
   (flag = 0), or back (flag != 0): main keeps it out of the movie's way
   while the movie plays. */
void mov_vram_save(int flag)
{
    RECT s0 = { 0x200, 0x100, 0xC0, 0x100 };
    RECT s1 = { 0x140, 0, 0xC0, 0x100 };

    if (flag == 0) {
        MoveImage(&s0, s1.x, s1.y);
    } else {
        MoveImage(&s1, s0.x, s0.y);
    }

    DrawSync(0);
}

/* main: reads the movie number and screen offset from the game's data, sets
   up the hardware and CD audio, plays movie file 0x40 + mode (a press
   of mask's buttons ends it), restores the screen and runs the EXEC record in
   sys_exec. */
void main(void) {
    int pad[6]; /* FAKE(pad): frame size */
    int ids[4] = { 0x40, 0x41, 0x42, 0x43 };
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
#ifdef REGION_PAL
    int limit;
#endif

    mask = 8;
    t = *(unsigned int *)(mov_game_data + 0x8A4);
    mode = t < 4 ? t : 0;
    x = *(short *)(mov_game_data + 0xAB8);
    if (x != 0) {
        mov_screen_x = x;
    } else {
        mov_screen_x = 0;
    }
    y = *(short *)(mov_game_data + 0xABA);
    if (y != 0) {
        mov_screen_y = y;
    } else {
        mov_screen_y = 0;
    }
    if (mode - 2 < 2 && !(*(int *)(mov_game_data + 0x4C) & 0x400)) {
        mask = 0x2F80;
    }
    mov_vblanks = 0;
    mov_frame_no = 0;
    sys_init_hw();
    vol = *(short *)(mov_game_data + 0xABE);
    if (mode != 0 && vol < 0x4FFF) {
        vol = 0x4FFF;
    }
    snd_cd_setup(*(unsigned char *)(mov_game_data + 0xAC4), vol);
    mov_vram_save(0);
    e = filetab_entry(1, ids[mode]);
    len = ((FileEnt *)e)->len;
#ifdef REGION_PAL
    limit = len * 6 / 15;
    n = len / 5;
    limit = limit * 50 / 60;
    mov_vblank_limit = limit;
    n = n * 50 / 60;
#else
    mov_vblank_limit = len * 6 / 15;
#endif
    q = e + 1;
    mov_stall_from = mov_vblank_limit - NTSC_PAL(600, 500);
#ifndef REGION_PAL
    n = len / 5;
#endif
    if (mov_stall_from < NTSC_PAL(600, 500)) {
        mov_stall_from = NTSC_PAL(600, 500);
    }
    mov_vblank_limit = mov_vblank_limit - NTSC_PAL(6, 5);
    VSyncCallback((int)mov_watchdog_cb);
    mov_play((int)q, n, mask);
    snd_mute();
    SetDefDispEnv((short *)&env, 0, 0, 0x140, 0x1E0);
    env.screen.w = 0x100;
    env.screen.h = 0xF0;
    env.isinter = 1;
    env.isrgb24 = 0;
    env.screen.x = mov_screen_x;
    env.screen.y = mov_screen_y;
    VSync(0);
    PutDispEnv(&env);
    mov_vram_save(1);
    sys_shutdown();
    *(int *)(sys_exec + 0x20) = 0x801FFFF0;
    *(int *)(sys_exec + 0x24) = 0;
    FlushCache();
    EnterCriticalSection();
    Exec(sys_exec, 1, 0);
}

/* Empty here: stands where the game program has snd_cd_enable, called by
   cdvol_mute. */
void snd_cd_enable(int a) {
}

/* Plays a movie stream: sets up the decode environment for a 0x200 by 0xF0
   area at x 0x200, starts streaming, then decodes and shows frames,
   flipping between the two display halves, until the stream reports its
   frame number end or all of mask is set in pad_buttons with some of it in
   pad_buttons_new; then stops the decoder, the ring buffer and the drive. */
void mov_play(int a, unsigned int end, short mask) {
    DISPENV env;
    char pad[0x5C]; /* FAKE(pad): frame size */
    int id;

    mov_end_frame = end;
    mov_set_dec_env(&mov_dec, 0x200, 0, 0x200, 0xF0);
    mov_init(a, (int)mov_out_cb);
    mov_next_vlc((int *)&mov_dec);
    mov_end = 0;
    for (;;) {
        DecDCTin((u32 *)mov_dec.vlcbuf[mov_dec.vlcid], 3);
        DecDCTout(mov_dec.imgbuf[mov_dec.imgid], mov_dec.slice.w * mov_dec.slice.h / 2);
        mov_next_vlc((int *)&mov_dec);
        ((void (*)(DecEnv *, int))mov_sync)(&mov_dec, 0);
        if (mov_end == 1) {
            break;
        }
        if ((pad_buttons[0] & mask) == mask && (pad_buttons_new[0] & mask)) {
            break;
        }
        VSync(0);
        pad_decode_all();
        id = mov_dec.rectid == 0;
        SetDefDispEnv((short *)(&env), 0x200, id * 240, 0x1E0, 0xF0);
        env.disp.w = env.disp.w * 2 / 3;
        env.isrgb24 = 1;
        env.screen.w = 0x100;
        env.screen.h = 0xF0;
        env.screen.x = mov_screen_x;
        env.screen.y = mov_screen_y;
        PutDispEnv(&env);
        SetDispMask(1);
    }
    DecDCToutCallback(0);
    StUnSetRing();
    CdControlB(9, 0, 0);
}

/* Fills the decode environment: the two VLC buffers and two image buffers,
   the two display rectangles at (a1, a2) and (a3, a4), and 24-pixel-wide
   slices starting at the first. The shape of the library sample's
   strSetDefDecEnv. */
void mov_set_dec_env(DecEnv *p, int a1, int a2, int a3, int a4) {
    p->vlcbuf[0] = (int)mov_vlcbuf0;
    p->vlcbuf[1] = (int)mov_vlcbuf1;
    p->imgbuf[0] = (int)mov_imgbuf0;
    p->vlcid = 0;
    p->imgbuf[1] = (int)mov_imgbuf1;
    p->imgid = 0;
    p->rect[0].x = a1;
    p->rect[0].y = a2;
    p->rect[1].x = a3;
    p->rectid = 0;
    p->slice.x = a1;
    p->slice.y = a2;
    p->slice.w = 0x18;
    p->isdone = 0;
    p->rect[1].y = a4;
}

/* Resets the MDEC, installs b as its output callback, sets the stream ring
   buffer (mov_ring) and starts reading at CD position a. The shape of the
   library sample's strInit. */
void mov_init(int a, int b)
{
    DecDCTReset(0);
    DecDCToutCallback(b);
    StSetRing((int)mov_ring, 0x20);
    StSetStream(1, 1, -1, 0, 0);
    mov_kick_cd(a);
}

/* MDEC output callback (the shape of the library sample's strCallback): services a pending stream interrupt, uploads the
   slice just decoded to VRAM from the image buffer it went to, and either
   starts the next slice into the other buffer or, past the end of the
   current rectangle, marks the frame done and switches to the other one. */
void mov_out_cb(void) {
    RECT snap;
    int id;

    if (StCdIntrFlag != 0) {
        ((void (*)(void))StCdInterrupt)();
        StCdIntrFlag = 0;
    }
    id = mov_dec.imgid;
    snap = mov_dec.slice;
    mov_dec.imgid = mov_dec.imgid == 0;
    mov_dec.slice.x += mov_dec.slice.w;
    if (mov_dec.slice.x < mov_dec.rect[mov_dec.rectid].x + mov_dec.rect[mov_dec.rectid].w) {
        DecDCTout(mov_dec.imgbuf[mov_dec.imgid], mov_dec.slice.w * mov_dec.slice.h / 2);
    } else {
        mov_dec.isdone = 1;
        mov_dec.rectid = mov_dec.rectid == 0;
        mov_dec.slice.x = mov_dec.rect[mov_dec.rectid].x;
        mov_dec.slice.y = mov_dec.rect[mov_dec.rectid].y;
    }
    LoadImage(&snap, mov_dec.imgbuf[id]);
}

/* Waits for the next stream frame (mov_next), with a timeout, decodes its
   VLC data into the other VLC buffer and frees the ring sector. Returns 0 on
   timeout or mov_end. The shape of the library sample's strNextVlc. */
int mov_next_vlc(int *a0) {
    int s1;
    int s0;
    int t;

    s0 = 0x800000;
    for (;;) {
        s1 = mov_next((unsigned char *)a0);
        if (s1 != 0)
            break;
        if (mov_end != 0)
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

/* Gets the next frame from the stream ring, setting mov_end at
   mov_end_frame; when the frame's size changes, clears the area and centres
   the display rectangles on the new size. Returns the frame's address, or 0
   on timeout. The shape of the library sample's strNext. */
int mov_next(unsigned char *s1)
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
            goto ready; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; the ready block inside the loop's if, or break with an i == 0 test after the loop, differ) */
        if (mov_end != 0)
            return 0;
    }
    return 0;

ready:
    if (loc.b->frame_count >= mov_end_frame)
        mov_end = 1;
    mov_frame_no = loc.b->frame_count;
    if (mov_width != loc.b->width || mov_height != loc.b->height) {
        int f16, f18, px, py, py2;

        loc.rect[0] = 0x200;
        loc.rect[1] = 0;
        loc.rect[2] = 0x1E0;
        loc.rect[3] = 0x1E0;
        ClearImage((RECT *)(loc.rect), 0, 0, 0);

        f16 = loc.b->width;
        f18 = loc.b->height;
        px = (0x140 - f16) / 2 + 0x200;
        mov_width = f16;
        py = (0xF0 - f18) / 2;
        py2 = py + 0xF0;
        mov_height = f18;

        *(short *)(s1 + 0x18) = px;
        *(short *)(s1 + 0x1A) = py;
        *(short *)(s1 + 0x20) = px;
        *(short *)(s1 + 0x22) = py2;
        *(short *)(s1 + 0x2C) = px;
        *(short *)(s1 + 0x2E) = py;
    }

    x = mov_width;
    r = loc.a;
    u = x * 3;
    y = (u + (u >> 31)) >> 1;
    z = *(unsigned short *)&mov_height;
    *(short *)(s1 + 0x24) = y;
    *(short *)(s1 + 0x1C) = y;
    *(short *)(s1 + 0x26) = z;
    *(short *)(s1 + 0x1E) = z;
    *(short *)(s1 + 0x32) = z;
    return r;
}

/* Waits, with a timeout, for the MDEC callback to finish the frame, then
   switches to the other rectangle; prints a message on timeout. The shape of
   the library sample's strSync. */
void mov_sync(DecEnv *self)
{
    volatile int timeout;

    timeout = 0x800000;

    if (self->isdone == 0) {
        do {
            if (mov_end == 0) {
                timeout = timeout - 1;
                if (timeout != 0)
                    continue;
            }

            if (mov_end == 0)
                printf("time out in decoding !\n");

            self->isdone = 1;
            self->rectid = !self->rectid;
            self->slice.x = self->rect[self->rectid].x;
            self->slice.y = self->rect[self->rectid].y;
        } while (self->isdone == 0);
    }

    self->isdone = 0;
}

/* Seeks to CD position a0 and starts the stream read, retrying until both
   are accepted. The shape of the library sample's strKickCD. */
void mov_kick_cd(int a0) {
    while (1) {
        if (CdControl(2, (unsigned char *)a0, 0) && CdRead2(0x1C0))
            break;
    }
}
