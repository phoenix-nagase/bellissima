/* Text drawing (font_*); also the sound driver (snd_*) and the system start-up (sys_init*). */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/dbg.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/pad.h"
#include "dat00/prim.h"
#include "dat00/snd.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern SpuCommonAttr snd_common_attr;
extern SPRT sys_unused_sprts[]; /* two 8x8 SPRT sys_init_timer_light fills in; nothing draws them */
extern unsigned char snd_voice_of[0x100]; /* commons.c */
extern S4 snd_voices[];

/* font_print's .data, 0x800AC528-0x800ACED8. */
/* Two rising 128-byte curves; nothing names them. */
// name?: curve_exp_log_tbl (two 128-byte 0..255 curves, one exponential, one logarithmic; no reader found)
unsigned int D_800AC528[64] = {
    0x01010100, 0x01010101, 0x01010101, 0x01010101, 0x02020202, 0x02020202, 0x03030202, 0x03030303,
    0x04040404, 0x05050404, 0x06060505, 0x07070706, 0x09080808, 0x0A0A0A09, 0x0D0C0B0B, 0x0F0E0E0D,
    0x12111010, 0x15141413, 0x1A191716, 0x1F1E1C1B, 0x25232220, 0x2C2A2927, 0x3533312E, 0x403D3A38,
    0x4C494542, 0x5B57534F, 0x6C67635F, 0x817B7671, 0x9A938D87, 0xB7AFA8A1, 0xDAD1C8BF, 0xFFF9EEE4,
    0x493A2400, 0x6D665E55, 0x837E7973, 0x928E8B87, 0x9D9B9895, 0xA7A5A2A0, 0xAFADABA9, 0xB6B4B3B1,
    0xBCBBB9B8, 0xC2C1BFBE, 0xC7C6C4C3, 0xCBCAC9C8, 0xD0CFCECD, 0xD4D3D2D1, 0xD7D6D5D4, 0xDBDAD9D8,
    0xDEDDDCDB, 0xE1E0DFDF, 0xE4E3E2E1, 0xE6E6E5E4, 0xE9E8E8E7, 0xEBEBEAE9, 0xEEEDECEC, 0xF0EFEFEE,
    0xF2F1F1F0, 0xF4F4F3F3, 0xF6F6F5F5, 0xF8F8F7F7, 0xFAF9F9F8, 0xFCFBFBFA, 0xFDFDFCFC, 0xFFFFFEFE,
};
SndEntry snd_table[139] = {
    { 0x1010, 1, 0x2400, 0x3C3F, 0x80FF, 0xDFFE },
    { 0x17F0, 1, 0x2500, 0x3D3F, 0x80FF, 0xDFFE },
    { 0x2280, 1, 0x2600, 0x3C00, 0x80FF, 0xDFFE },
    { 0x31F0, 1, 0x2700, 0x3400, 0x80FF, 0xDFFE },
    { 0x3FF0, 1, 0x2800, 0x3C00, 0x80FF, 0xDFFE },
    { 0x46F0, 1, 0x2900, 0x3A00, 0x80FF, 0xDFFE },
    { 0x7700, 1, 0x2A00, 0x3600, 0x80FF, 0xDFFE },
    { 0x7800, 1, 0x2B00, 0x3000, 0x80FF, 0xDFFE },
    { 0x79A0, 1, 0x2C00, 0x3C00, 0x80FF, 0x1FC0 },
    { 0x9180, 1, 0x2D00, 0x3C00, 0x80FF, 0xDFFE },
    { 0x9E90, 1, 0x2E00, 0x3C00, 0x80FF, 0xDFFE },
    { 0xAAF0, 1, 0x2F00, 0x4600, 0x80FF, 0xDFFE },
    { 0x1010, 1, 0x2400, 0x3C3F, 0x80FF, 0xDFFE },
    { 0x17F0, 1, 0x2500, 0x3D3F, 0x80FF, 0xDFFE },
    { 0x2280, 1, 0x2600, 0x3C00, 0x80FF, 0xDFFE },
    { 0x31F0, 1, 0x2700, 0x3400, 0x80FF, 0xDFFE },
    { 0x3FF0, 1, 0x2800, 0x3C00, 0x80FF, 0xDFFE },
    { 0x46F0, 1, 0x2900, 0x3A00, 0x80FF, 0xDFFE },
    { 0x7700, 1, 0x2A00, 0x3600, 0x80FF, 0xDFFE },
    { 0x7800, 1, 0x2B00, 0x3000, 0x80FF, 0xDFFE },
    { 0x79A0, 1, 0x2C00, 0x3C00, 0x80FF, 0x1FC0 },
    { 0x9180, 1, 0x2D00, 0x3C00, 0x80FF, 0xDFFE },
    { 0x9E90, 1, 0x2E00, 0x3C00, 0x80FF, 0xDFFE },
    { 0xAAF0, 1, 0x2F00, 0x4600, 0x80FF, 0xDFFE },
    { 0xAD60, 2, 0x2400, 0x303F, 0x80FF, 0x1FC0 },
    { 0xCC70, 2, 0x2500, 0x313F, 0x80FF, 0x1FC0 },
    { 0xFD70, 2, 0x2600, 0x323F, 0x80FF, 0x1FC0 },
    { 0x00013100, 2, 0x2700, 0x3F3F, 0x80FF, 0x5FC9 },
    { 0x00016270, 2, 0x2800, 0x343F, 0x80FF, 0x1FC0 },
    { 0x00018C80, 2, 0x2900, 0x343F, 0x80FF, 0x1FC0 },
    { 0x00018C80, 2, 0x2900, 0x343F, 0x80FF, 0x1FC0 },
    { 0x000191E0, 2, 0x2A00, 0x423F, 0x80FF, 0xDFFE },
    { 0x0001BAA0, 2, 0x2B00, 0x433F, 0x80FF, 0xDFFE },
    { 0x0001E250, 2, 0x2C00, 0x383F, 0x80FF, 0x1FC0 },
    { 0x0001E6D0, 2, 0x2D00, 0x393F, 0x80FF, 0x1FC0 },
    { 0x0001E950, 2, 0x2E00, 0x3900, 0x80FF, 0x1FC0 },
    { 0x0001E980, 2, 0x2F00, 0x453F, 0x80FF, 0xDFFE },
    { 0x00021EB0, 2, 0x3000, 0x483F, 0x80FF, 0xDFFE },
    { 0x00025350, 2, 0x3100, 0x493F, 0x80FF, 0xDFFE },
    { 0x000675A0, 2, 0x3200, 0x3E3F, 0x80FF, 0x5FDE },
    { 0x0001E980, 2, 0x2F00, 0x453F, 0x80FF, 0xDFFE },
    { 0x0001E980, 2, 0x2F00, 0x453F, 0x80FF, 0xDFFE },
    { 0x00021EB0, 2, 0x3000, 0x483F, 0x80FF, 0xDFFE },
    { 0x00021EB0, 2, 0x3000, 0x483F, 0x80FF, 0xDFFE },
    { 0x00025350, 2, 0x3100, 0x493F, 0x80FF, 0xDFFE },
    { 0x00025350, 2, 0x3100, 0x493F, 0x80FF, 0xDFFE },
    { 0x00029610, 0x11, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x00029EF0, 0x11, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x0002A740, 0x11, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x0002B470, 0x11, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x0002C3E0, 0x11, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x0002D140, 0x11, 0x2900, 0x4D3F, 0x80FF, 0x1FC0 },
    { 0x0002E050, 0x11, 0x2A00, 0x4E3F, 0x80FF, 0x1FC0 },
    { 0x0002ED80, 0x11, 0x2B00, 0x4F3F, 0x80FF, 0x1FC0 },
    { 0x0002FAA0, 0x11, 0x2C00, 0x503F, 0x80FF, 0x1FC0 },
    { 0x00031500, 0x11, 0x2D00, 0x513F, 0x80FF, 0x1FC0 },
    { 0x00032090, 0x11, 0x2E00, 0x523F, 0x80FF, 0x1FC0 },
    { 0x00032E70, 0x11, 0x2F00, 0x533F, 0x80FF, 0x1FC0 },
    { 0x00033D10, 0x11, 0x3000, 0x543F, 0x80FF, 0x1FC0 },
    { 0x00034370, 0x11, 0x3100, 0x553F, 0x80FF, 0x1FC0 },
    { 0x00034D90, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x00035E60, 0x10, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x00037D80, 0x10, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x000398D0, 0x10, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x0003A920, 0x10, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x0003B560, 0x10, 0x2900, 0x4D3F, 0x80FF, 0x1FC0 },
    { 0x0003C100, 0x10, 0x2A00, 0x4E3F, 0x80FF, 0x1FC0 },
    { 0x0003D250, 0x10, 0x2B00, 0x4F3F, 0x80FF, 0x1FC0 },
    { 0x0003DEE0, 0x10, 0x2C00, 0x503F, 0x80FF, 0x1FC0 },
    { 0x0003EB80, 0x10, 0x2D00, 0x513F, 0x80FF, 0x1FC0 },
    { 0x0003FB10, 0x10, 0x2E00, 0x523F, 0x80FF, 0x1FC0 },
    { 0x00040E10, 0x10, 0x2F00, 0x533F, 0x80FF, 0x1FC0 },
    { 0x00042270, 0x10, 0x3000, 0x543F, 0x80FF, 0x1FC0 },
    { 0x00042F70, 0x10, 0x3100, 0x553F, 0x80FF, 0x1FC0 },
    { 0x000667D0, 0x10, 0x3200, 0x563F, 0x80FF, 0x1FC0 },
    { 0x00043BF0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x00044B50, 0x10, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x00045990, 0x10, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x000463F0, 0x10, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x00047AD0, 0x10, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x00049010, 0x10, 0x2900, 0x4D3F, 0x80FF, 0x1FC0 },
    { 0x0004A710, 0x10, 0x2A00, 0x4E3F, 0x80FF, 0x1FC0 },
    { 0x0004BB20, 0x10, 0x2B00, 0x4F3F, 0x80FF, 0x1FC0 },
    { 0x0004CB80, 0x10, 0x2C00, 0x503F, 0x80FF, 0x1FC0 },
    { 0x0004D6C0, 0x10, 0x2D00, 0x513F, 0x80FF, 0x1FC0 },
    { 0x0004E190, 0x10, 0x2E00, 0x523F, 0x80FF, 0x1FC0 },
    { 0x0004F2A0, 0x10, 0x2F00, 0x533F, 0x80FF, 0x5FC0 },
    { 0x0004FD40, 0x10, 0x3000, 0x543F, 0x80FF, 0x1FC0 },
    { 0x00050870, 0x10, 0x3100, 0x553F, 0x80FF, 0x1FC0 },
    { 0x000515F0, 0x12, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000527D0, 0x12, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x00054630, 0x12, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x00055C70, 0x12, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x00057180, 0x12, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x0005A470, 0x13, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0005B500, 0x13, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x0005C510, 0x13, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x0005D810, 0x13, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x0005EB70, 0x13, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x00061F80, 0x14, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000638D0, 0x14, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x000641D0, 0x14, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x00064AA0, 0x14, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x00065790, 0x14, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x000661B0, 0x14, 0x2900, 0x4D3F, 0x80FF, 0x1FC0 },
    { 0x00067F00, 9, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x14, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0006A2C0, 0x14, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x0006B070, 0x10, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x0006B630, 0x10, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x0006BCB0, 0x14, 0x2800, 0x4C3F, 0x80FF, 0x1FC0 },
    { 0x0006D2C0, 0x10, 0x2900, 0x4D3F, 0x80FF, 0x1FC0 },
    { 0x0006F620, 0x10, 0x2A00, 0x4E3F, 0x80FF, 0x1FC0 },
    { 0x00070450, 0x10, 0x2B00, 0x4F3F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0006D1B0, 0x10, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x0006FD70, 0x10, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x00070BA0, 0x10, 0x2700, 0x4B3F, 0x80FF, 0x1FC0 },
    { 0x00073980, 0x10, 0x2A00, 0x4E3F, 0x80FF, 0x1FC0 },
    { 0x00078810, 0x10, 0x2B00, 0x4F3F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x10, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 9, 0x2400, 0x483F, 0, 0 },
    { 0x0006D690, 9, 0x2500, 0x493F, 0, 0 },
    { 0x00070AB0, 9, 0x2600, 0x4A3F, 0, 0 },
    { 0x000697D0, 9, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0006C7D0, 9, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x00070340, 9, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 1, 0x2400, 0x303F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 1, 0x2500, 0x3C3F, 0, 0 },
    { 0x000697D0, 1, 0x2600, 0x2D3F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 9, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0006D4B0, 9, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 9, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
    { 0x0006CA70, 9, 0x2500, 0x493F, 0x80FF, 0x1FC0 },
    { 0x00071070, 9, 0x2600, 0x4A3F, 0x80FF, 0x1FC0 },
    { 0x000697D0, 0x14, 0x2400, 0x483F, 0x80FF, 0x1FC0 },
};

/* font_print's uninitialised data: commons, which the linker places. */
// name?: (the D_ commons here are written only, by sys_reset_state and font_put_kanji; nothing in this program reads them, so the code gives no name)
int D_800B7C5C;
int D_800B7C60;
int D_800B7C88;
int D_800B7CDC;
int D_800B7CE0;
int D_800B7CE4;
int D_800B7CEC;
int D_800B7CF0;
int D_800B7D00;
int D_800B7D84;
int D_800B7D90;
int D_800B7D94;
int D_800B7DA4;
int D_800B7E20;
int D_800B7E24;
int D_800B7F74;
int D_800B7F78;
int D_800B7F7C;
int D_800B7F88;
int D_800B8184;
int sys_rcnt_event;
int D_800B8234;
FontGlyphSet *font_glyph_sets;
int D_800B856C;
int D_800B8764;

/* the word index in a KanjiCache, which font_put_kanji reads as words: 261 and
   262 on the console, where its pointer is 4 bytes */
#define KANJI_WORD(m) (OFFSET_OF(KanjiCache, m) / sizeof(int))

/* Finds or claims a cache slot for id a0 in the scratch_save_buf table (loading it through the scratchpad-selected loader when new) and adds a sprite for it to the list in a1. */
void font_put_kanji(int a0, FontTextList *a1) {
    SPRT *pr;
    int *arr;
    void (*fn)(u8 *, int);
    int i;
    int v;
    int x, y, z, w;

    pr = (SPRT *)((intptr_t)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);
    arr = (int *)((FontState *)scratch_save_buf)->src->kanji;

    fn = font_kanji_glyph16;
    if (FONT_CUR->cell_h == 0xC)
        fn = font_kanji_glyph12;

    for (i = 0; i < 0x100; i++) {
        v = arr[i + 5];
        if (a0 == (v & 0xFFFF)) {
            arr[i + 5] = v | 0x40000000;
            pr->u0 = (i >> 2) * FONT_VAL(cell_h);
            w = i;
            pr->v0 = (w & 3) * FONT_VAL(wide_w);
            break;
        }
    }

    if (i == 0x100) {
        i = 0;
        for (; i < 0x100; i++) {
            if (arr[i + 5] == 0) {
                fn(*(u8 **)&arr[KANJI_WORD(pixels)] + i * arr[KANJI_WORD(glyph_size)], a0);
                arr[i + 5] = a0 | 0xC0000000;
                pr->u0 = (i >> 2) * FONT_VAL(cell_h);
                pr->v0 = (i & 3) * FONT_CUR->wide_w;
                break;
            }
        }

        if (i == 0x100) {
            i = 0;
            for (; i < 0x100; i++) {
                if (!(arr[i + 5] & 0x40000000)) {
                    fn(*(u8 **)&arr[KANJI_WORD(pixels)] + i * arr[KANJI_WORD(glyph_size)], a0);
                    arr[i + 5] = a0 | 0xC0000000;
                    pr->u0 = (i >> 2) * FONT_VAL(cell_h);
                    pr->v0 = (i & 3) * FONT_VAL(wide_w);
                    break;
                }
            }
        }
    }

    if (i < 0x100) {
        x = FONT_CUR->x;
        y = FONT_CUR->y;
        z = FONT_CUR->cell_h;
        pr->x0 = x;
        *(short *)((u8 *)pr + 0xA) = y; /* FAKE(expr): y0 by raw offset; as a field store it is scheduled after the load of the width */
        w = FONT_VAL(wide_w);
        pr->clut = FONT_CUR->clut + FONT_CUR->color;
        pr->h = z;
        pr->w = w;
        if (a1->used == 0) {
            a1->used = 1;
            a1->first = (u32 *)pr;
        }
        setTagLen(pr, 4);
        *(u_long *)&pr->r0 = 0x64808080;
        if (arr[3] != 0)
            pr->u0 = pr->u0 + arr[3];
        if (arr[4] != 0)
            pr->v0 = pr->v0 + arr[4];
        addPrim(a1->ot, pr);
        sys_prim_ofs = sys_prim_ofs + 0x14;
        FONT_CUR->x = FONT_CUR->x + FONT_CUR->wide_w;
    }
}

/* Text output, one two-byte character: codes 0x829F.. and 0x8340.. pick a
   glyph cell (when the font record's alt_set is set), then a sprite at the
   scratchpad cursor is added to the list in ot and the cursor x advances. */
void font_put_kana(unsigned id, FontTextList *ot)
{
    int *base;
    int *ptr;
    intptr_t cond;
    SPRT *p;
    unsigned k;

    base = (int *)((DispBuf *)sys_draw_ctx)->buf;
    ptr = (int *)((FontState *)scratch_save_buf)->src;
    cond = *(intptr_t *)((char *)ptr + OFFSET_OF(FontEntry, alt_set));
    p = (SPRT *)((u8 *)base + sys_prim_ofs);

    if (cond != 0) {
        k = id - 0x829F;
        if (k < 0x53) {
            id = k * (unsigned)FONT_CUR->wide_w;
            p->u0 = FONT_CUR->alt_u + id;
            p->v0 = FONT_CUR->alt_v + (id >> 8) * FONT_CUR->cell_h;
        } else {
            k = id - 0x8340;
            if (k < 0x55) {
                if (id <= 0x837E)
                    id = (unsigned)FONT_CUR->wide_w * k;
                else
                    id = (id - 0x8341) * (unsigned)FONT_CUR->wide_w;
                p->u0 = FONT_CUR->alt_u + id;
                p->v0 = FONT_CUR->alt_v + (id >> 8) * FONT_CUR->cell_h + 0x60;
            }
        }
    }

    p->x0 = FONT_VAL(x);
    p->y0 = FONT_VAL(y);
    p->w = FONT_VAL(wide_w);
    p->h = FONT_VAL(cell_h);
    p->clut = FONT_VAL(clut) + FONT_VAL(color);

    if (ot->used == 0) {
        ot->used = 1;
        ot->first = (u32 *)p;
    }

    setTagLen(p, 4);
    *(u_long *)&p->r0 = 0x64808080;
    addPrim(ot->ot, p);

    sys_prim_ofs = sys_prim_ofs + 0x14;
    FONT_CUR->x = FONT_CUR->x + FONT_CUR->wide_w;
}

/* Text output, one character: codes 0x21..0x7E add a sprite for the glyph
   (cell from the code, position from the scratchpad cursor) to the list in
   arg and advance the cursor x; 10 moves the cursor to the next line; any
   other code only advances x. */
void font_put_char(int id, FontTextList *arg)
{
    SPRT *p;
    int a, b, c, d, e, f;
    FontTextList *node;

    if ((unsigned int)(id - 0x21) < 0x5E) {
        id = (id - 0x21) * FONT_VAL(cell_w);

        p = (SPRT *)((intptr_t)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);

        p->u0 = FONT_VAL(u) + id % FONT_VAL(row_w);
        p->v0 = FONT_CUR->v +
                 (id / FONT_VAL(row_w)) * FONT_VAL(cell_h);

        a = FONT_CUR->x;
        b = FONT_CUR->y;
        p->x0 = a;
        p->y0 = b;

        c = FONT_CUR->cell_w;
        p->w = c;
        d = FONT_VAL(color);
        f = FONT_CUR->cell_h;
        e = FONT_CUR->clut + d;
        p->clut = e;
        p->h = f;

        node = arg;
        if (node->used == 0) {
            node->used = 1;
            node->first = (u32 *)p;
        }
        setTagLen(p, 4);
        *(u_long *)&p->r0 = 0x64808080;
        addPrim(node->ot, p);
        sys_prim_ofs = sys_prim_ofs + 0x14;
        FONT_CUR->x =
            FONT_CUR->x + FONT_CUR->cell_w;
    } else if (id == 10) {
        FONT_CUR->x = FONT_CUR->home_x;
        FONT_CUR->y =
            FONT_VAL(y) + FONT_VAL(cell_h);
    } else {
        FONT_CUR->x =
            FONT_CUR->x + FONT_CUR->cell_w;
    }
}

/* Builds one SPRT for character code a0 from the scratchpad state: the
 * Shift-JIS hiragana (0x829F..) and katakana (0x8340.., skipping 0x837F)
 * ranges pick the texture cell; the sprite is linked into the disp_cur_slot
 * node list and the x position at 0x1F800000 advances. Other codes only
 * advance x. */
void font_put_kana_alt(int a0, unsigned int a1)
{
    unsigned int x;
    unsigned int y;
    int flag;
    SPRT *p;
    FontTextList *node0;
    int k;
    FontTextList *node;
    int *q;

    a1 = a0;

    x = a1 - 0x829F;
    if (x < 0x53) {
        flag = 1;
        a1 = x * FONT_CUR->wide_w;
        p = (SPRT *)((char *)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);
        p->u0 = FONT_CUR->alt_u + a1;
        p->v0 = FONT_CUR->alt_v + (a1 >> 8) * FONT_CUR->cell_h + 0x40;
    } else {
        y = a1 - 0x8340;
        if (y < 0x54) {
            p = (SPRT *)((char *)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);
            flag = 1;
            if (a1 <= 0x837E)
                a1 = y * FONT_CUR->wide_w;
            else
                a1 = (a1 - 0x8341) * FONT_CUR->wide_w;
            p->u0 = FONT_CUR->alt_u + a1;
            p->v0 = FONT_CUR->alt_v + (a1 >> 8) * FONT_CUR->cell_h + 0xA0;
        } else {
            q = &FONT_CUR->x;
            *q = *q + FONT_CUR->wide_w;
            return;
        }
    }

    if (flag != 1)
        return;

    k = FONT_VAL(alt_glyph_set);
    node0 = ((DispSlot *)disp_cur_slot)->mode[disp_buf];

    p->x0 = FONT_VAL(x);
    p->y0 = FONT_VAL(y);
    p->w = FONT_VAL(wide_w);
    p->h = FONT_VAL(cell_h);

    p->clut = FONT_VAL(clut) + FONT_VAL(color);

    node = node0 + k;


    if (node->used == 0) {
        node->used = flag;
        node->first = (u32 *)p;
    }

    setTagLen(p, 4);
    *(u_long *)&p->r0 = 0x64808080;
    addPrim(node->ot, p);


    sys_prim_ofs = sys_prim_ofs + 0x14;
    FONT_CUR->x = FONT_CUR->x + FONT_CUR->wide_w;
}

/* Queues the SPRT for character code id (0x21..0x7E) from the
   scratchpad text state into the node list at disp_cur_slot and advances the
   cursor x; 10 moves the cursor to the next line; any other code only
   advances x. */
void font_put_char_alt(int id)
{
    SPRT *p;
    int a, b, c, d, e, f, n;
    FontTextList *node;
    FontTextList *base;

    if ((unsigned int)(id - 0x21) < 0x5E) {
        id = (id - 0x21) * FONT_VAL(cell_w);

        n = FONT_CUR->alt_glyph_set;
        base = ((DispSlot *)disp_cur_slot)->mode[disp_buf];
        p = (SPRT *)((intptr_t)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);

        p->u0 = FONT_CUR->u + id;
        p->v0 = FONT_VAL(v) + (id >> 8) * FONT_VAL(cell_h);

        a = FONT_CUR->x;
        b = FONT_CUR->y;
        p->x0 = a;
        p->y0 = b;

        c = FONT_CUR->cell_w;
        p->w = c;
        d = FONT_VAL(color);
        f = FONT_CUR->cell_h;
        e = FONT_CUR->clut + d;
        p->clut = e;
        node = base + n;
        p->h = f;

        if (node->used == 0) {
            node->used = 1;
            node->first = (u32 *)p;
        }
        setTagLen(p, 4);
        *(u_long *)&p->r0 = 0x64808080;
        addPrim(node->ot, p);
        sys_prim_ofs = sys_prim_ofs + 0x14;
        FONT_CUR->x =
            FONT_CUR->x + FONT_CUR->cell_w;
    } else if (id == 10) {
        FONT_CUR->x = FONT_CUR->home_x;
        FONT_CUR->y =
            FONT_VAL(y) + FONT_VAL(cell_h);
    } else {
        FONT_CUR->x =
            FONT_CUR->x + FONT_CUR->cell_w;
    }
}

/* Draws a string as one SPRT per character above 0x20 (0x0A starts a new
 * line), linking each into the current list node; leaves the pen position
 * in the scratchpad. */
void font_print_ascii(unsigned char *str, int x, int y)
{
    int i;
    int cur;
    int x0;
    int c;
    int k;
    int w;
    int h;
    int v1c;
    int step;
    FontTextList *node;
    SPRT *p;

    cur = x;
    x0 = cur;
    c = *str;
    k = FONT_CUR->glyph_set;
    step = FONT_CUR->cell_w;
    node = ((DispSlot *)disp_cur_slot)->mode[disp_buf] + k;
    v1c = FONT_CUR->clut;
    w = v1c + FONT_CUR->color;

    i = 0;
    while (c != 0) {
        if (c >= 0x21) {
            c = (c - 0x21) * step;
            p = (SPRT *)((intptr_t)((DispBuf *)sys_draw_ctx)->buf + sys_prim_ofs);
            p->u0 = FONT_CUR->u + c;
            p->v0 = FONT_VAL(v) + (c >> 8) * FONT_VAL(cell_h);
            p->x0 = cur;
            p->y0 = y;
            p->w = step;
            h = FONT_CUR->cell_h;
            p->clut = w;
            p->h = h;
            if (node->used == 0) {
                node->used = 1;
                node->first = (u32 *)p;
            }
            setTagLen(p, 4);
            *(u_long *)&p->r0 = 0x64808080;
            addPrim(node->ot, p);
            sys_prim_ofs = sys_prim_ofs + 0x14;
            cur += step;
        } else {
            cur += step;
            if (c == 0x0A) {
                cur = x0;
                y += FONT_VAL(cell_h);
            }
        }
        i++;
        c = str[i];
    }

    FONT_CUR->x = cur;
    FONT_CUR->y = y;
}

/* Draws a string at the position (a1, a2) stored in the scratchpad: a lead byte
   0x80-0x9F starts a two-byte character handled by font_put_kana or
   font_put_kanji, every other byte goes to font_put_char. Ends with $v0
   unset, as in retail. */
int font_print(u8 *str, int a1, int a2) {
    u8 *s0;
    FontTextList *s2 = 0;
    FontTextList *s1 = 0;
    FontTextList *s3;
    FontTextList *base;
    intptr_t a3;
    int idx;
    u8 c;

    idx = FONT_CUR->glyph_set;
    base = ((DispSlot *)disp_cur_slot)->mode[disp_buf];
    a3 = (intptr_t)((FontState *)scratch_save_buf)->src;
    s3 = base + idx;

    if (((FontEntry *)a3)->alt_set != 0)
        s2 = base + FONT_CUR->alt_glyph_set;

    s0 = str;

    if (((FontEntry *)a3)->kanji != 0)
        s1 = base + ((FontEntry *)a3)->kanji->page;

    FONT_CUR->x = a1;
    FONT_CUR->y = a2;

    while ((c = *s0) != 0) {
        if ((u8)(c + 0x80) < 0x20) {
            int code = (c << 8) | s0[1];
            if (s2 != 0 && (u32)(code + 0xFFFF7D61) < 0xF8)
                font_put_kana(code, s2);
            else if (s1 != 0)
                font_put_kanji(code, s1);
            s0++;
        } else {
            font_put_char(c, s3);
        }
        s0++;
    }
    FELL_OFF(0);
}

/* Turns CD audio off, uploads the sound bank at sys_parts[0] to SPU address
   0x1010, marks every sound as having no voice and clears the 24 voices. */
void snd_init(void) {
    int c;
    int i;
    unsigned char *p;
    snd_set_cd_volume(0);
    snd_upload(0x1010, (intptr_t)sys_parts[0], 0x687C0);
    c = 0x7F;
    for (i = 0xFE, p = &snd_voice_of[0xFE]; i >= 0; i--, p--) {
        *p = c;
    }
    for (i = 0; i < 24; i++) {
        snd_voices[i].a = 0xFF;
        snd_voices[i].b = 0;
        snd_voices[i].c = 0;
        snd_voices[i].d = 0;
    }
}

/* Sets the master volume to full and CD audio on at snd_cd_volume (a = 1)
   or off (a = 0) through SpuSetCommonAttr; called when the option changes. */
void snd_set_cd_volume(int a) {
    snd_common_attr.mask = 0x2C3;
    snd_common_attr.mvol.left = 0x3FFF;
    snd_common_attr.mvol.right = 0x3FFF;
    if (a == 1) {
        int v = snd_cd_volume;
        snd_common_attr.cd.mix = a;
        snd_common_attr.cd.volume.left = v;
        snd_common_attr.cd.volume.right = v;
    } else if (a == 0) {
        snd_common_attr.cd.volume.left = 0;
        snd_common_attr.cd.volume.right = 0;
        snd_common_attr.cd.mix = 0;
    }
    SpuSetCommonAttr(&snd_common_attr);
}

/* Turns CD audio mixing off (a = 0) or on at snd_cd_volume, leaving the
   master volume as it is. */
void snd_cd_enable(int a) {
    snd_common_attr.mask = 0x2C0;
    if (a == 0) {
        snd_common_attr.cd.volume.left = 0;
        snd_common_attr.cd.volume.right = 0;
        snd_common_attr.cd.mix = 0;
    } else {
        int v = snd_cd_volume;
        snd_common_attr.cd.mix = 1;
        snd_common_attr.cd.volume.left = v;
        snd_common_attr.cd.volume.right = v;
    }
    SpuSetCommonAttr(&snd_common_attr);
}

/* Uploads b bytes from a to SPU address 0x697D0, the end of the bank
   snd_init uploads, and waits for the transfer. */
void snd_upload_extra(intptr_t a, int b) { SpuSetTransferStartAddr(0x697D0); SpuWrite((unsigned char *)a, b); SpuIsTransferCompleted(1); }

/* Uploads c bytes from b to SPU address a and waits for the transfer. */
void snd_upload(int a, intptr_t b, int c) { SpuSetTransferStartAddr(a); SpuWrite((unsigned char *)b, c); SpuIsTransferCompleted(1); }

/* Per frame: lowers the master volume while sys_paused is 1, then reads
   every voice's key status, frees the voices whose sound has ended (or whose
   countdown ran out) and keys them off. */
void snd_update(void)
{
    unsigned char buf[24];
    unsigned char *p;
    unsigned char c;
    int mask;
    int i;
    int off;
    int one;

    mask = 0;

    if (sys_paused == 1) {
        if (snd_common_attr.mvol.left != 0x7FF) {
            snd_common_attr.mask = 3;
            snd_common_attr.mvol.left = 0x7FF;
            snd_common_attr.mvol.right = 0x7FF;
            SpuSetCommonAttr(&snd_common_attr);
        }
    } else {
        if (snd_common_attr.mvol.left != 0x3FFF) {
            snd_common_attr.mask = 3;
            snd_common_attr.mvol.left = 0x3FFF;
            snd_common_attr.mvol.right = 0x3FFF;
            SpuSetCommonAttr(&snd_common_attr);
        }
    }

    SpuGetAllKeysStatus((u8 *)((intptr_t)buf));

    i = 0;
    one = 1;
    off = 0;

    for (; i < 24; i++) {
        p = &snd_voices[0].c + off;
        c = buf[i];

        /* PERFRAME(timer): a voice whose key is still on is given 0x10
           calls (one per step, paused or not) before it is freed once the
           SPU reports its envelope off. */
        if (c == one) {
            p[0] = 0x10;
        } else if (c == 2) {
            mask |= one << i;
            snd_voice_free(i);
        } else if (c == 0) {
            (&snd_voices[0].d)[off] = 0;
            p[0] = 0;
        } else {
            if (p[0] == 0) {
                mask |= one << i;
                snd_voice_free(i);
            }
            if (p[0] != 0) {
                p[0] = p[0] - 1;
            }
        }

        off += 4;
    }

    SpuSetKey(0, mask);
}

/* Starts sound a on a free voice with left/right volumes b and c scaled by
   snd_se_volume (a of 0x74/0x75 becomes 0x70/0x71 when the word at
   game_state + 0x30 is 0xE or 0x19); returns the voice or -1 when none is free. */
int snd_play(int a, int b, int c)
{
    int v;
    short *s2;
    int s3;
    SpuVoiceAttr attr;

    v = game_state->mission;
    if (v == 0xE || v == 0x19) {
        if (a == 0x74)
            a = 0x70;
        if (a == 0x75)
            a = 0x71;
    }
    s2 = (short *)&snd_table[a];
    s3 = snd_voice_alloc(a);
    if (s3 == 0x7F)
        return -1;
    snd_voice_assign(a, s3);
    attr.voice = 1 << s3;
    attr.mask = 0x600E3;
    if (snd_mono == 0) {
        attr.volume.left = (b * snd_se_volume) >> 7;
        attr.volume.right = (c * snd_se_volume) >> 7;
    } else {
        b = ((b + c) * snd_se_volume) >> 8;
        attr.volume.left = b;
        attr.volume.right = b;
    }
    attr.note = s2[4];
    attr.sample_note = s2[5];
    attr.addr = *(int *)s2;
    attr.adsr1 = s2[6];
    attr.adsr2 = s2[7];
    /* The pitches note and sample_note come to, seen in a port: 01F1h to
       083Ch (samples at 5.4 to 22.7 kHz) in a flight's fight, 0800h
       (22,050 Hz) for the menus' sounds; never above the SPU's 44.1 kHz
       output. The music and the movies' sound are XA at 37,800 Hz stereo. */
    SpuSetKeyOnWithAttr(&attr);
    return s3;
}

/* snd_play, then sets the playing voice's note to d. */
int snd_play_note(int a, int b, int c, int d) {
    snd_play(a, b, c);
    return snd_set_note(a, d & 0xFFFF);
}

/* Records voice b as playing sound a, with the sound's group from
   snd_table. */
void snd_voice_assign(int a, int b) {
    int v;
    snd_voice_of[a] = b;
    snd_voices[b].a = a;
    v = snd_table[a].group;
    snd_voices[b].c = 0x10;
    snd_voices[b].d = 1;
    snd_voices[b].b = v;
}

/* Picks a voice for sound a: the voice playing the same group (groups of 16
   and up) or the same sound, keyed off first, else the first free voice;
   0x7F when none is free. */
int snd_voice_alloc(int a) {
    int i;
    unsigned v = snd_table[a].group;
    if (v >= 16) {
        for (i = 0; i < 24; i++) {
            if (v == snd_voices[i].b) {
                SpuSetKey(0, 1 << i);
                return i;
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (a == snd_voices[i].a) {
            SpuSetKey(0, 1 << i);
            return i;
        }
    }
    for (i = 0; i < 24; i++) {
        if (snd_voices[i].d == 0) return i;
    }
    return 0x7F;
}

/* Sets the volume of the voice playing sound a: left b and right c scaled by
   snd_se_volume, or their mean when snd_mono is set; -1 when a has no voice. */
int snd_set_volume(int a, int b, int c)
{
    int s;
    SpuVoiceAttr attr;

    s = snd_voice_of[a];
    if (s == 0x7F)
        return -1;
    attr.voice = 1 << s;
    attr.mask = 3;
    if (snd_mono == 0) {
        attr.volume.left = (b * snd_se_volume) >> 7;
        attr.volume.right = (c * snd_se_volume) >> 7;
    } else {
        b = ((b + c) * snd_se_volume) >> 8;
        attr.volume.left = b;
        attr.volume.right = b;
    }
    SpuSetVoiceAttr(&attr);
    FELL_OFF(0);
}

/* FAKE(expr): SPU_SET_VOICE_ATTR(a): SpuSetVoiceAttr's result, which this
   release of the library returns (psyq/libspu.h) and snd_set_note passes on;
   no caller reads it. A host's SDK declares the function void: 0 there. */
#ifdef PSX_BUILD
#define SPU_SET_VOICE_ATTR(a) SpuSetVoiceAttr(a)
#else
#define SPU_SET_VOICE_ATTR(a) (SpuSetVoiceAttr(a), 0)
#endif

/* Sets the note of the voice playing sound a to b; -1 when a has no voice. */
int snd_set_note(int a, int b) { int t[16]; int s = snd_voice_of[a]; int r; if (s == 0x7F) r = -1; else { t[0] = 1 << s; t[1] = 0x20; *(short *)((char *)t + 0x16) = b; r = SPU_SET_VOICE_ATTR((SpuVoiceAttr *)t); } return r; }

/* Frees voice i and unlinks it from its sound. */
void snd_voice_free(int i) { int v = snd_voices[i].a; snd_voices[i].a = 0xFF; snd_voice_of[v] = 0x7F; snd_voices[i].b = 0; snd_voices[i].c = 0; }

/* Stops sound a if a voice is playing it. */
void snd_stop(int a) { int s = snd_voice_of[a]; if (s != 0x7F) { snd_voice_free(s); SpuSetKey(0, 1 << s); } }

/* Marks every sound as having no voice, resets the 24 voices and keys them
   all off. */
void snd_stop_all(void)
{
    int i;
    unsigned char *p;
    unsigned char none;

    none = 0x7F;
    for (i = 0xFE, p = &snd_voice_of[0xFE]; i >= 0; i--)
        *p-- = none;
    for (i = 0; i < 24; i++)
        snd_voice_free(i);
    SpuSetKey(0, 0xFFFFFF);
}

/* Stops every voice playing a sound of group 16 or above. */
void snd_stop_grouped(void) {
    int i;
    for (i = 0; i < 0x18; i++) {
        if (snd_voices[i].b >= 0x10) {
            snd_voice_free(i);
            SpuSetKey(0, 1 << i);
        }
    }
}

/* A wrapper that adds nothing but a frame: calls SpuQuit. */
void snd_quit(void) {
    SpuQuit();
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. */
void snd_start(int pad) {
    SpuStart();
}

// name?: snd_stub (returns its argument; no caller found, place among the sound code is the only hint)
int func_80062F44(int a) { return a; }

// name?: snd_stub2 (returns its argument; no caller found)
int func_80062F4C(int a) { return a; }

/* Stops every sound as snd_stop_all does, then stops the CD stream and waits
   until cdq_get_stream_index reports none. */
void snd_stop_all_and_stream(void) {
    int c = 0x7F;
    int i;
    unsigned char *p;
    for (i = 0xFE, p = &snd_voice_of[0xFE]; i >= 0; i--, p--) {
        *p = c;
    }
    for (i = 0; i < 0x18; i++) {
        snd_voice_free(i);
    }
    SpuSetKey(0, 0xFFFFFF);
    cdq_stream_ctl(2, 0, 0);
    while (cdq_get_stream_index() != -1) {
        VSync(0);
    }
}

/* Program start-up, called first by main: hardware, globals, files, fonts,
   timer and lighting, then records the heap level (sys_heap_mark) that each game
   mode resets the heap to. */
void sys_init(void) { sys_init_hw(); sys_init_globals(); sys_init_files(); font_init(); sys_init_timer_light(); sys_heap_mark = sys_heap_used; }

/* Resets callbacks (Europe: then sets the PAL video mode), CD (retrying
   CdInit until it succeeds) and the GPU, calls InitGeom, SpuInit,
   pad_init and save_init, and waits three frames. */
void sys_init_hw(void) {
    ResetCallback();
#ifdef REGION_EUROPE
    SetVideoMode(1);
#endif
    while (CdInit() == 0) {
    }
    InitGeom();
    SpuInit();
    ResetGraph(0);
    pad_init();
    save_init(1);
    SetGraphDebug(0);
    VSync(3);
}

/* Empties the heap (sys_heap_used), clears a few globals and resets the pad
   state and the stick calibration. */
void sys_init_globals(void) { sys_heap_used = 0; sys_heap_mark = 0; dbg_count_5 = 0; dbg_count_4 = 0; dbg_count_3 = 0; dbg_count_2 = 0; dbg_count_1 = 0; dbg_count_0 = 0; dbg_error = 0; pad_reset(); keycfg_request_calib(); title_init_once(); }

/* No caller found. Takes a 1 MB block from the heap (sys_heap_alloc), points sys_parts[0], sys_parts[1] and
   sys_parts[2] at the three sections its header gives, calls snd_init,
   passes each entry of the F4 and F8 offset lists to sys_load_tim, and
   takes the unused part of the block back from sys_heap_used. The F4 store is
   written as the second word of sys_parts (retail does not share its
   address with the read after the call). */
void sys_init_data_block(void)
{
    int *h;
    intptr_t size;
    int n;
    int i;
    u32 *p;
    u32 *q;
    u32 *r;
    int total = 0x100000;

    h = (int *)sys_heap_alloc(total);
    size = h[2];
    sys_parts[0] = (char *)(size + (intptr_t)h);
    sys_parts[1] = (char *)(h[3] + (intptr_t)h);
    sys_parts[2] = (char *)(h[4] + (intptr_t)h);
    snd_init();
    q = (u32 *)sys_parts[1];
    n = *q;
    p = q + 1;
    for (i = 0; i < n; i++, p++) {
        sys_load_tim((int *)(*p + (intptr_t)sys_parts[1]));
    }
    n = *(u32 *)sys_parts[2];
    r = (u32 *)sys_parts[2] + 1;
    for (i = 0; i < n; i++, r++) {
        sys_load_tim((int *)(*r + (intptr_t)sys_parts[2]));
    }
    sys_heap_used -= total - size;
}

/* Allocates the eight text-state records and the four font descriptors and
   fills the descriptors: cell sizes, a glyph set each and, for fonts 1 and 3,
   a kanji cache. */
void font_init(void) {
    FontEntry *p, *q;
    font_states = sys_heap_alloc(8 * sizeof(FontState));
    font_table = (FontEntry *)sys_heap_alloc(4 * sizeof(FontEntry));
    font_init_glyph_sets();
    font_init_kanji_cache();
    q = font_table;
    p = q;
    font_state_count = 0;
    q->cell_w = 4; q->wide_w = 8; q->cell_h = 6; q->set = font_glyph_sets; q->alt_set = 0; q->kanji = 0;
    q++;
    q->cell_w = 6; q->wide_w = 0xC; q->cell_h = 0xC; q->set = font_glyph_sets + 1; q->alt_set = 0; q->kanji = (KanjiCache *)(font_kanji_cache + sizeof(KanjiCache));
    p[2].cell_w = 8; p[2].wide_w = 0x10; p[2].cell_h = 8; p[2].set = font_glyph_sets + 2; p[2].alt_set = 0; p[2].kanji = 0;
    p[3].cell_w = 8; p[3].wide_w = 0x10; p[3].cell_h = 0x10; p[3].set = font_glyph_sets + 3; p[3].alt_set = 0; p[3].kanji = (KanjiCache *)font_kanji_cache;
}

/* Allocates and fills the four glyph-set records font_table points at: cell
   size, texture page, texture origin and CLUT of each font's glyph sheet. */
void font_init_glyph_sets(void)
{
    FontGlyphSet *p;

    p = (FontGlyphSet *)sys_heap_alloc(0x70);
    font_glyph_sets = p;
    p->cell_w = 4;
    p->cell_h = 6;
    p->row_w = 0x100;
    p->u = 0;
    p->v = 0;

    font_glyph_sets[0].page =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    font_glyph_sets[0].clut = GetClut(0, 0x1E0) & 0xFFFF;

    font_glyph_sets[1].cell_w = 6;
    font_glyph_sets[1].cell_h = 0xC;
    font_glyph_sets[1].row_w = 0xFC;
    font_glyph_sets[1].u = 0;
    font_glyph_sets[1].v = 0xC;
    font_glyph_sets[1].page =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    font_glyph_sets[1].clut = GetClut(0, 0x1E0) & 0xFFFF;

    font_glyph_sets[2].cell_w = 8;
    font_glyph_sets[2].cell_h = 8;
    font_glyph_sets[2].row_w = 0x100;
    font_glyph_sets[2].u = 0;
    font_glyph_sets[2].v = 0x30;
    font_glyph_sets[2].page =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    font_glyph_sets[2].clut = GetClut(0, 0x1E0) & 0xFFFF;

    font_glyph_sets[3].cell_h = 0x10;
    font_glyph_sets[3].cell_w = 8;
    font_glyph_sets[3].row_w = 0x100;
    font_glyph_sets[3].u = 0;
    font_glyph_sets[3].v = 0x50;
    font_glyph_sets[3].page =
        (GetTPage(0, 0, 0x140, 0x100) & 0xFFFF) - 0x15;
    font_glyph_sets[3].clut = GetClut(0, 0x1E0) & 0xFFFF;
}

/* Allocates the two 256-slot kanji glyph caches (16x16 and 12x12 cells),
   clears their slots and gives each a pixel buffer for its glyphs. */
void font_init_kanji_cache(void) {
    KanjiCache *p;
    KanjiCache *q;
    int r;
    int i;

    p = (KanjiCache *)sys_heap_alloc(2 * sizeof(KanjiCache));
    font_kanji_cache = (char *)p;
    p->h = 0x10;
    p->w = 0x10;
    r = GetTPage(0, 0, 0x140, 0x100);
    p->page = (r & 0xFFFF) - 0x15;
    p->x = 0;
    p->y = 0xA0;
    for (i = 0xFF; i >= 0; i--) {
        p->slot[i] = 0;
    }
    p->pixels = sys_heap_alloc(((p->w * p->h) / 2) << 8);
    p->glyph_size = (p->w * p->h) / 2;

    q = (KanjiCache *)font_kanji_cache;
    p = q + 1;
    q[1].h = 0xC;
    q[1].w = 0xC;
    r = GetTPage(0, 0, 0x140, 0x100);
    q[1].page = (r & 0xFFFF) - 0x15;
    q[1].x = 0x90;
    q[1].y = 0xA0;
    for (i = 0xFF; i >= 0; i--) {
        p->slot[i] = 0;
    }
    p->pixels = sys_heap_alloc(((p->w * p->h) / 2) << 8);
    p->glyph_size = (p->w * p->h) / 2;
}

/* Sets up the root-counter event, the two sprite primitives at sys_unused_sprts and the default colour and light matrices. */
void sys_init_timer_light(void)
{
    SPRT *p;
    int i;

    EnterCriticalSection();
    sys_rcnt_event = OpenEvent(0xF2000001, 2, 0x2000, 0);
    EnableEvent(sys_rcnt_event);
    SetRCnt(0xF2000001, 0x7FFF, 0x1000);
    ExitCriticalSection();
    for (i = 0; i < 2; i++) {
        p = sys_unused_sprts + i;
        setTagLen(p, 4);
        *(u_long *)&p->r0 = 0x64808080;
        p->x0 = 0xA0;
        p->y0 = 0x78;
        p->u0 = 0;
        p->v0 = 0xE0;
        p->w = 8;
        p->h = 8;
        p->clut = 0x7841;
    }
    dbg_cursor_y = 0;
    dbg_cursor_x = 0;
    D_800B7E24 = 0x100;
    D_800B7E20 = 0x100;
    D_800B7C60 = 0;
    D_800B7C5C = 0;
    SetBackColor(0x40, 0x40, 0x40);
    gte_color_matrix.m[0][0] = 0x44C;
    gte_color_matrix.m[1][0] = 0x44C;
    gte_color_matrix.m[2][0] = 0x44C;
    gte_color_matrix.m[0][1] = 0;
    gte_color_matrix.m[1][1] = 0;
    gte_color_matrix.m[2][1] = 0;
    gte_color_matrix.m[0][2] = 0;
    gte_color_matrix.m[1][2] = 0;
    gte_color_matrix.m[2][2] = 0;
    SetColorMatrix(&gte_color_matrix);
    gte_light_matrix[0] = 0x1000;
    gte_light_matrix[1] = -0x1000;
    gte_light_matrix[2] = 0x1000;
    gte_light_matrix[3] = 0;
    gte_light_matrix[4] = -0x1000;
    gte_light_matrix[5] = 0;
    gte_light_matrix[6] = 0;
    gte_light_matrix[7] = 0x1000;
    gte_light_matrix[8] = 0;
    SetLightMatrix((MATRIX *)gte_light_matrix);
}

/* Called when a game mode starts: clears the kanji caches and the text
   records, sets the display buffers, frame counters and a long list of
   globals to their starting values. */
void sys_reset_state(void)
{
    int i;
    int one;
    int *p;
    int *t;
    int *s;
    int *q;

    i = 0xFF;
    p = (int *)font_kanji_cache;
    sys_mode_done = 0;
    sys_prim_ofs = 0;
    font_state_count = 0;
    D_800B8234 = 2;

    t = (int *)((char *)p + 0x3FC);
    do {
        t[5] = 0;
        i--;
        t--;
    } while (i >= 0);

    p[2] = (unsigned short)GetTPage(0, 0, 0x140, 0x100) - 0x15;
    p[3] = 0x70;
    p[4] = 0xA0;

    i = 0xFF;
    s = (int *)((char *)font_kanji_cache + sizeof(KanjiCache));
    q = (int *)((char *)s + 0x3FC);
    do {
        q[5] = 0;
        i--;
        q--;
    } while (i >= 0);

    i = 0x100;
    s[2] = (unsigned short)GetTPage(0, 0, 0x140, 0x100) - 0x15;
    s[4] = 0xA0;

    sys_draw_ctx = (char *)sys_draw_ctxs;
    one = 1;
    s[3] = 0;
    dbg_cursor_y = 0;
    dbg_cursor_x = 0;
    D_800B7E24 = i;
    D_800B7E20 = i;
    D_800B7C60 = 0;
    D_800B7C5C = 0;
    sys_work_vblanks = 0;
    sys_frame_vblanks = 0;
    sys_work_rcnt = 0;
    sys_draw_rcnt = 0;
    sys_draw_vblanks = 0;
    disp_buf = 0;
    sys_vblank_count = 0;
    sys_frame_ticks = one;
    dbg_win_hover = -1;
    sys_vsync_mode = 0;
    sys_paused = 0;
    D_800B7F88 = 0;
    D_800B7DA4 = 0;
    D_800B7F78 = 0;
    D_800B7D90 = 0;
    D_800B7F7C = 0;
    D_800B7D94 = 0;
    D_800B7F74 = 0;
    D_800B7D84 = 0;
    D_800B7D00 = 0;
    D_800B7CEC = 0;
    D_800B7CF0 = 0;
    D_800B7CE0 = 0;
    D_800B7CE4 = 0;
    dbg_info_format = 5;
    D_800B7CDC = 0;
    D_800B7D3C = 0;
    D_800B874C = 0;
    dbg_sp_count = 0;
    D_800B7C70 = 0;
    D_800B8694 = 0;
    D_800B8674 = 0;
    D_800B85B0 = 0;
    dbg_info_page = one;
    D_800B856C = one;
    D_800B8184 = 0;

    SetDefDispEnv((DISPENV *)disp_ofs_env, 0, 0, 0x140, 0xF0);

    disp_ofs_on = 0;
    disp_ofs_y = 0;
    disp_ofs_x = 0;

    {
        char *r;
        r = sys_heap_alloc(0x64);
        i = 0x18;
        q = (int *)(r + 0x60);
        sys_fps_samples = (int *)r;
        do {
            *q = 0;
            i--;
            q--;
        } while (i >= 0);
    }

    sys_frame_total = 0;
    D_800B8764 = 0;
    dbg_menu_build();

    pad_raw = 0;
    pad_raw_pressed = 0;
    pad_raw_repeat = 0;
    pad_repeat_timer = 0;
    D_800B7C88 = 0;
    /* The debug menu's cursor buttons (debug_menu.c, debug_info.c read
       them): nothing else in the program writes them, so in the retail
       game the menu dbg_menu_build makes is never chosen from. */
    dbg_cursor_buttons = 0;
}

/* Points the file table at 0x80016804, starts the CD loader and reads the
   first word of the file table area at 0x80016800. */
void sys_init_files(void) { filetab_set((int *)FIXED_RAM(0x80016804)); cdld_init(); sys_exec_base = *(struct EXEC **)FIXED_RAM(0x80016800); }

/* Stops drawing, callbacks, sound, CD and pads, and resets the GPU. */
void sys_shutdown(void)
{
    DrawSync(0);
    VSyncCallback(0);
    snd_quit();
    CdFlush();
    card_stop();
    pad_stop();
    ResetGraph(3);
    StopCallback();
}
