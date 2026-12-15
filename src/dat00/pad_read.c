/* Controller reading and vibration, the matrix and vector math, object movement; also main and font_printf. */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/disp.h"
#include "dat00/font.h"
#include "dat00/pad.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

#define FILLREC(r) \
        r->clut = r->src->set->clut; \
        r->cell_h = r->src->cell_h; \
        r->glyph_set = r->src->set->page; \
        r->alt_glyph_set = FONT_ALT(r->src, page); \
        r->row_w = r->src->set->row_w; \
        r->alt_row_w = FONT_ALT(r->src, row_w); \
        r->u = r->src->set->u; \
        r->v = r->src->set->v; \
        r->cell_w = r->src->cell_w; \
        r->alt_u = FONT_ALT(r->src, u); \
        r->alt_v = FONT_ALT(r->src, v); \
        r->wide_w = r->src->wide_w;
#define TOSCR(r) \
        FONT_VAL(src) = r->src; \
        FONT_VAL(font_no) = r->font_no; \
        FONT_VAL(clut) = r->clut; \
        FONT_VAL(glyph_set) = r->glyph_set; \
        FONT_VAL(row_w) = r->row_w; \
        FONT_VAL(cell_h) = r->cell_h; \
        FONT_VAL(u) = r->u; \
        FONT_VAL(v) = r->v; \
        FONT_VAL(cell_w) = r->cell_w; \
        FONT_VAL(alt_glyph_set) = r->alt_glyph_set; \
        FONT_VAL(alt_row_w) = r->alt_row_w; \
        FONT_VAL(alt_u) = r->alt_u; \
        FONT_VAL(alt_v) = r->alt_v; \
        FONT_VAL(wide_w) = r->wide_w;
#define ISDIGIT(x) ((x) >= '0' && (x) <= '9')
/* font_printf's variable arguments: the console's compiler has no
   <stdarg.h> of its own here, and these are the SDK header's forms (every
   argument is one word on the stack after the last named one). A host uses
   its own. */
#ifdef PSX_BUILD
typedef char *va_list;
#define va_start(ap, last) (ap = (char *)&(last) + sizeof(last))
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))
#define va_end(ap)
#else
#include <stdarg.h>
#endif
#define FONTS (((DispSlot *)disp_cur_slot)->mode[disp_buf])

#define READ_AXES(tbl) \
    pad_scale_axes(buf, (tbl) + 0x22); \
    for (i = 0; i < 4; i++) { \
        if (((u8 *)(tbl))[0x40 + i] != 0xFF) { \
            u8 *q = (u8 *)(tbl) + i; \
            pad_axis_mask |= 1 << q[0x40]; \
            if (q[0x40] != 0 && (pad_opt_flags & 2)) { \
                pad_axes[q[0x40]] = pad_resp_quick(buf[i]); \
            } else if (q[0x40] != 0 && (pad_opt_flags & 4)) { \
                pad_axes[q[0x40]] = pad_resp_slow(buf[i]); \
            } else { \
                pad_axes[((u8 *)(tbl))[0x40 + i]] = buf[i]; \
            } \
        } \
    }

/* pad_read's .data, 0x800AB42C-0x800AC528. */
unsigned int pad_vib_patterns[14] = {
    0, 0xFFFFFFFF, 0x55555555, 0x11111111, 0x01010101, 0x49249249, 0x33333333, 0xDB6DB6DB,
    0x842256EF, 0x4108959B, 0x2D257D9F, 0x22212537, 0x12112431, 0x01420841,
};
int vec_len_sq_tbl[48] = {
    0x0FF40240, 0x0FF48211, 0x0FF501E4, 0x0FF581B9, 0x0FF60190, 0x0FF68169, 0x0FF70144, 0x0FF78121,
    0x0FF80100, 0x0FF880E1, 0x0FF900C4, 0x0FF980A9, 0x0FFA0090, 0x0FFA8079, 0x0FFB0064, 0x0FFB8051,
    0x0FFC0040, 0x0FFC8031, 0x0FFD0024, 0x0FFD8019, 0x0FFE0010, 0x0FFE8009, 0x0FFF0004, 0x0FFF8001,
    0x10000000, 0x10008001, 0x10010004, 0x10018009, 0x10020010, 0x10028019, 0x10030024, 0x10038031,
    0x10040040, 0x10048051, 0x10050064, 0x10058079, 0x10060090, 0x100680A9, 0x100700C4, 0x100780E1,
    0x10080100, 0x10088121, 0x10090144, 0x10098169, 0x100A0190, 0x100A81B9, 0x100B01E4, 0x100B8211,
};
int mat_sin_tbl[1025] = {
    0, 0x19, 0x32, 0x4B, 0x64, 0x7D, 0x96, 0xAF,
    0xC9, 0xE2, 0xFB, 0x114, 0x12D, 0x146, 0x15F, 0x178,
    0x192, 0x1AB, 0x1C4, 0x1DD, 0x1F6, 0x20F, 0x228, 0x241,
    0x25B, 0x274, 0x28D, 0x2A6, 0x2BF, 0x2D8, 0x2F1, 0x30A,
    0x323, 0x33D, 0x356, 0x36F, 0x388, 0x3A1, 0x3BA, 0x3D3,
    0x3EC, 0x405, 0x41E, 0x437, 0x451, 0x46A, 0x483, 0x49C,
    0x4B5, 0x4CE, 0x4E7, 0x500, 0x519, 0x532, 0x54B, 0x564,
    0x57D, 0x596, 0x5AF, 0x5C8, 0x5E1, 0x5FA, 0x613, 0x62C,
    0x645, 0x65E, 0x677, 0x690, 0x6A9, 0x6C2, 0x6DB, 0x6F4,
    0x70D, 0x726, 0x73F, 0x758, 0x771, 0x78A, 0x7A3, 0x7BC,
    0x7D5, 0x7EE, 0x807, 0x820, 0x839, 0x852, 0x86B, 0x884,
    0x89C, 0x8B5, 0x8CE, 0x8E7, 0x900, 0x919, 0x932, 0x94B,
    0x964, 0x97C, 0x995, 0x9AE, 0x9C7, 0x9E0, 0x9F9, 0xA11,
    0xA2A, 0xA43, 0xA5C, 0xA75, 0xA8D, 0xAA6, 0xABF, 0xAD8,
    0xAF1, 0xB09, 0xB22, 0xB3B, 0xB54, 0xB6C, 0xB85, 0xB9E,
    0xBB6, 0xBCF, 0xBE8, 0xC01, 0xC19, 0xC32, 0xC4B, 0xC63,
    0xC7C, 0xC95, 0xCAD, 0xCC6, 0xCDE, 0xCF7, 0xD10, 0xD28,
    0xD41, 0xD59, 0xD72, 0xD8B, 0xDA3, 0xDBC, 0xDD4, 0xDED,
    0xE05, 0xE1E, 0xE36, 0xE4F, 0xE67, 0xE80, 0xE98, 0xEB1,
    0xEC9, 0xEE2, 0xEFA, 0xF12, 0xF2B, 0xF43, 0xF5C, 0xF74,
    0xF8C, 0xFA5, 0xFBD, 0xFD6, 0xFEE, 0x1006, 0x101F, 0x1037,
    0x104F, 0x1068, 0x1080, 0x1098, 0x10B0, 0x10C9, 0x10E1, 0x10F9,
    0x1111, 0x112A, 0x1142, 0x115A, 0x1172, 0x118A, 0x11A2, 0x11BB,
    0x11D3, 0x11EB, 0x1203, 0x121B, 0x1233, 0x124B, 0x1263, 0x127B,
    0x1294, 0x12AC, 0x12C4, 0x12DC, 0x12F4, 0x130C, 0x1324, 0x133C,
    0x1354, 0x136C, 0x1383, 0x139B, 0x13B3, 0x13CB, 0x13E3, 0x13FB,
    0x1413, 0x142B, 0x1443, 0x145A, 0x1472, 0x148A, 0x14A2, 0x14BA,
    0x14D1, 0x14E9, 0x1501, 0x1519, 0x1530, 0x1548, 0x1560, 0x1577,
    0x158F, 0x15A7, 0x15BE, 0x15D6, 0x15EE, 0x1605, 0x161D, 0x1634,
    0x164C, 0x1664, 0x167B, 0x1693, 0x16AA, 0x16C2, 0x16D9, 0x16F1,
    0x1708, 0x171F, 0x1737, 0x174E, 0x1766, 0x177D, 0x1794, 0x17AC,
    0x17C3, 0x17DA, 0x17F2, 0x1809, 0x1820, 0x1838, 0x184F, 0x1866,
    0x187D, 0x1895, 0x18AC, 0x18C3, 0x18DA, 0x18F1, 0x1908, 0x1920,
    0x1937, 0x194E, 0x1965, 0x197C, 0x1993, 0x19AA, 0x19C1, 0x19D8,
    0x19EF, 0x1A06, 0x1A1D, 0x1A34, 0x1A4B, 0x1A62, 0x1A79, 0x1A8F,
    0x1AA6, 0x1ABD, 0x1AD4, 0x1AEB, 0x1B02, 0x1B18, 0x1B2F, 0x1B46,
    0x1B5D, 0x1B73, 0x1B8A, 0x1BA1, 0x1BB7, 0x1BCE, 0x1BE5, 0x1BFB,
    0x1C12, 0x1C28, 0x1C3F, 0x1C55, 0x1C6C, 0x1C83, 0x1C99, 0x1CAF,
    0x1CC6, 0x1CDC, 0x1CF3, 0x1D09, 0x1D20, 0x1D36, 0x1D4C, 0x1D63,
    0x1D79, 0x1D8F, 0x1DA6, 0x1DBC, 0x1DD2, 0x1DE8, 0x1DFE, 0x1E15,
    0x1E2B, 0x1E41, 0x1E57, 0x1E6D, 0x1E83, 0x1E99, 0x1EB0, 0x1EC6,
    0x1EDC, 0x1EF2, 0x1F08, 0x1F1E, 0x1F34, 0x1F49, 0x1F5F, 0x1F75,
    0x1F8B, 0x1FA1, 0x1FB7, 0x1FCD, 0x1FE2, 0x1FF8, 0x200E, 0x2024,
    0x2039, 0x204F, 0x2065, 0x207B, 0x2090, 0x20A6, 0x20BB, 0x20D1,
    0x20E7, 0x20FC, 0x2112, 0x2127, 0x213D, 0x2152, 0x2168, 0x217D,
    0x2192, 0x21A8, 0x21BD, 0x21D2, 0x21E8, 0x21FD, 0x2212, 0x2228,
    0x223D, 0x2252, 0x2267, 0x227D, 0x2292, 0x22A7, 0x22BC, 0x22D1,
    0x22E6, 0x22FB, 0x2310, 0x2325, 0x233A, 0x234F, 0x2364, 0x2379,
    0x238E, 0x23A3, 0x23B8, 0x23CD, 0x23E1, 0x23F6, 0x240B, 0x2420,
    0x2434, 0x2449, 0x245E, 0x2473, 0x2487, 0x249C, 0x24B0, 0x24C5,
    0x24DA, 0x24EE, 0x2503, 0x2517, 0x252C, 0x2540, 0x2554, 0x2569,
    0x257D, 0x2592, 0x25A6, 0x25BA, 0x25CF, 0x25E3, 0x25F7, 0x260B,
    0x261F, 0x2634, 0x2648, 0x265C, 0x2670, 0x2684, 0x2698, 0x26AC,
    0x26C0, 0x26D4, 0x26E8, 0x26FC, 0x2710, 0x2724, 0x2738, 0x274C,
    0x275F, 0x2773, 0x2787, 0x279B, 0x27AF, 0x27C2, 0x27D6, 0x27EA,
    0x27FD, 0x2811, 0x2824, 0x2838, 0x284B, 0x285F, 0x2872, 0x2886,
    0x2899, 0x28AD, 0x28C0, 0x28D4, 0x28E7, 0x28FA, 0x290E, 0x2921,
    0x2934, 0x2947, 0x295A, 0x296E, 0x2981, 0x2994, 0x29A7, 0x29BA,
    0x29CD, 0x29E0, 0x29F3, 0x2A06, 0x2A19, 0x2A2C, 0x2A3F, 0x2A52,
    0x2A65, 0x2A77, 0x2A8A, 0x2A9D, 0x2AB0, 0x2AC2, 0x2AD5, 0x2AE8,
    0x2AFA, 0x2B0D, 0x2B20, 0x2B32, 0x2B45, 0x2B57, 0x2B6A, 0x2B7C,
    0x2B8E, 0x2BA1, 0x2BB3, 0x2BC6, 0x2BD8, 0x2BEA, 0x2BFC, 0x2C0F,
    0x2C21, 0x2C33, 0x2C45, 0x2C57, 0x2C6A, 0x2C7C, 0x2C8E, 0x2CA0,
    0x2CB2, 0x2CC4, 0x2CD6, 0x2CE8, 0x2CF9, 0x2D0B, 0x2D1D, 0x2D2F,
    0x2D41, 0x2D52, 0x2D64, 0x2D76, 0x2D88, 0x2D99, 0x2DAB, 0x2DBC,
    0x2DCE, 0x2DE0, 0x2DF1, 0x2E03, 0x2E14, 0x2E25, 0x2E37, 0x2E48,
    0x2E5A, 0x2E6B, 0x2E7C, 0x2E8D, 0x2E9F, 0x2EB0, 0x2EC1, 0x2ED2,
    0x2EE3, 0x2EF4, 0x2F05, 0x2F16, 0x2F28, 0x2F38, 0x2F49, 0x2F5A,
    0x2F6B, 0x2F7C, 0x2F8D, 0x2F9E, 0x2FAF, 0x2FBF, 0x2FD0, 0x2FE1,
    0x2FF1, 0x3002, 0x3013, 0x3023, 0x3034, 0x3044, 0x3055, 0x3065,
    0x3076, 0x3086, 0x3096, 0x30A7, 0x30B7, 0x30C7, 0x30D8, 0x30E8,
    0x30F8, 0x3108, 0x3118, 0x3128, 0x3138, 0x3149, 0x3159, 0x3169,
    0x3179, 0x3188, 0x3198, 0x31A8, 0x31B8, 0x31C8, 0x31D8, 0x31E7,
    0x31F7, 0x3207, 0x3216, 0x3226, 0x3236, 0x3245, 0x3255, 0x3264,
    0x3274, 0x3283, 0x3293, 0x32A2, 0x32B1, 0x32C1, 0x32D0, 0x32DF,
    0x32EE, 0x32FE, 0x330D, 0x331C, 0x332B, 0x333A, 0x3349, 0x3358,
    0x3367, 0x3376, 0x3385, 0x3394, 0x33A3, 0x33B2, 0x33C1, 0x33CF,
    0x33DE, 0x33ED, 0x33FB, 0x340A, 0x3419, 0x3427, 0x3436, 0x3444,
    0x3453, 0x3461, 0x3470, 0x347E, 0x348C, 0x349B, 0x34A9, 0x34B7,
    0x34C6, 0x34D4, 0x34E2, 0x34F0, 0x34FE, 0x350C, 0x351A, 0x3528,
    0x3536, 0x3544, 0x3552, 0x3560, 0x356E, 0x357C, 0x3589, 0x3597,
    0x35A5, 0x35B3, 0x35C0, 0x35CE, 0x35DC, 0x35E9, 0x35F7, 0x3604,
    0x3612, 0x361F, 0x362C, 0x363A, 0x3647, 0x3654, 0x3662, 0x366F,
    0x367C, 0x3689, 0x3696, 0x36A4, 0x36B1, 0x36BE, 0x36CB, 0x36D8,
    0x36E5, 0x36F1, 0x36FE, 0x370B, 0x3718, 0x3725, 0x3731, 0x373E,
    0x374B, 0x3757, 0x3764, 0x3771, 0x377D, 0x378A, 0x3796, 0x37A3,
    0x37AF, 0x37BB, 0x37C8, 0x37D4, 0x37E0, 0x37ED, 0x37F9, 0x3805,
    0x3811, 0x381D, 0x3829, 0x3835, 0x3841, 0x384D, 0x3859, 0x3865,
    0x3871, 0x387D, 0x3889, 0x3894, 0x38A0, 0x38AC, 0x38B7, 0x38C3,
    0x38CF, 0x38DA, 0x38E6, 0x38F1, 0x38FD, 0x3908, 0x3913, 0x391F,
    0x392A, 0x3935, 0x3941, 0x394C, 0x3957, 0x3962, 0x396D, 0x3978,
    0x3983, 0x398E, 0x3999, 0x39A4, 0x39AF, 0x39BA, 0x39C5, 0x39D0,
    0x39DA, 0x39E5, 0x39F0, 0x39FB, 0x3A05, 0x3A10, 0x3A1A, 0x3A25,
    0x3A2F, 0x3A3A, 0x3A44, 0x3A4F, 0x3A59, 0x3A63, 0x3A6D, 0x3A78,
    0x3A82, 0x3A8C, 0x3A96, 0x3AA0, 0x3AAA, 0x3AB4, 0x3ABE, 0x3AC8,
    0x3AD2, 0x3ADC, 0x3AE6, 0x3AF0, 0x3AFA, 0x3B03, 0x3B0D, 0x3B17,
    0x3B20, 0x3B2A, 0x3B34, 0x3B3D, 0x3B47, 0x3B50, 0x3B59, 0x3B63,
    0x3B6C, 0x3B75, 0x3B7F, 0x3B88, 0x3B91, 0x3B9A, 0x3BA3, 0x3BAD,
    0x3BB6, 0x3BBF, 0x3BC8, 0x3BD1, 0x3BDA, 0x3BE2, 0x3BEB, 0x3BF4,
    0x3BFD, 0x3C06, 0x3C0E, 0x3C17, 0x3C20, 0x3C28, 0x3C31, 0x3C39,
    0x3C42, 0x3C4A, 0x3C53, 0x3C5B, 0x3C63, 0x3C6C, 0x3C74, 0x3C7C,
    0x3C84, 0x3C8C, 0x3C95, 0x3C9D, 0x3CA5, 0x3CAD, 0x3CB5, 0x3CBD,
    0x3CC5, 0x3CCC, 0x3CD4, 0x3CDC, 0x3CE4, 0x3CEC, 0x3CF3, 0x3CFB,
    0x3D02, 0x3D0A, 0x3D12, 0x3D19, 0x3D21, 0x3D28, 0x3D2F, 0x3D37,
    0x3D3E, 0x3D45, 0x3D4D, 0x3D54, 0x3D5B, 0x3D62, 0x3D69, 0x3D70,
    0x3D77, 0x3D7E, 0x3D85, 0x3D8C, 0x3D93, 0x3D9A, 0x3DA1, 0x3DA7,
    0x3DAE, 0x3DB5, 0x3DBB, 0x3DC2, 0x3DC9, 0x3DCF, 0x3DD6, 0x3DDC,
    0x3DE2, 0x3DE9, 0x3DEF, 0x3DF5, 0x3DFC, 0x3E02, 0x3E08, 0x3E0E,
    0x3E14, 0x3E1B, 0x3E21, 0x3E27, 0x3E2D, 0x3E33, 0x3E38, 0x3E3E,
    0x3E44, 0x3E4A, 0x3E50, 0x3E55, 0x3E5B, 0x3E61, 0x3E66, 0x3E6C,
    0x3E71, 0x3E77, 0x3E7C, 0x3E82, 0x3E87, 0x3E8C, 0x3E92, 0x3E97,
    0x3E9C, 0x3EA1, 0x3EA7, 0x3EAC, 0x3EB1, 0x3EB6, 0x3EBB, 0x3EC0,
    0x3EC5, 0x3ECA, 0x3ECE, 0x3ED3, 0x3ED8, 0x3EDD, 0x3EE1, 0x3EE6,
    0x3EEB, 0x3EEF, 0x3EF4, 0x3EF8, 0x3EFD, 0x3F01, 0x3F06, 0x3F0A,
    0x3F0E, 0x3F13, 0x3F17, 0x3F1B, 0x3F1F, 0x3F23, 0x3F27, 0x3F2B,
    0x3F2F, 0x3F33, 0x3F37, 0x3F3B, 0x3F3F, 0x3F43, 0x3F47, 0x3F4A,
    0x3F4E, 0x3F52, 0x3F55, 0x3F59, 0x3F5D, 0x3F60, 0x3F64, 0x3F67,
    0x3F6A, 0x3F6E, 0x3F71, 0x3F74, 0x3F78, 0x3F7B, 0x3F7E, 0x3F81,
    0x3F84, 0x3F87, 0x3F8A, 0x3F8D, 0x3F90, 0x3F93, 0x3F96, 0x3F99,
    0x3F9C, 0x3F9E, 0x3FA1, 0x3FA4, 0x3FA6, 0x3FA9, 0x3FAC, 0x3FAE,
    0x3FB1, 0x3FB3, 0x3FB5, 0x3FB8, 0x3FBA, 0x3FBC, 0x3FBF, 0x3FC1,
    0x3FC3, 0x3FC5, 0x3FC7, 0x3FC9, 0x3FCB, 0x3FCD, 0x3FCF, 0x3FD1,
    0x3FD3, 0x3FD5, 0x3FD7, 0x3FD8, 0x3FDA, 0x3FDC, 0x3FDE, 0x3FDF,
    0x3FE1, 0x3FE2, 0x3FE4, 0x3FE5, 0x3FE7, 0x3FE8, 0x3FE9, 0x3FEB,
    0x3FEC, 0x3FED, 0x3FEE, 0x3FEF, 0x3FF0, 0x3FF1, 0x3FF2, 0x3FF3,
    0x3FF4, 0x3FF5, 0x3FF6, 0x3FF7, 0x3FF8, 0x3FF9, 0x3FF9, 0x3FFA,
    0x3FFB, 0x3FFB, 0x3FFC, 0x3FFC, 0x3FFD, 0x3FFD, 0x3FFE, 0x3FFE,
    0x3FFE, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
    0x4000,
};

/* pad_read's .sbss, 0x800B7A18-0x800B7A28: its statics, in this order. */
static int pad_vib_motor;
static int pad_vib_pattern;
static int pad_vib_len;
static int pad_vib_tick;

/* pad_read's .sdata, 0x800B7100-0x800B7104. */
int pad_held_prev = 0;

/* pad_read's uninitialised data: commons, which the linker places. */
int pad_vib_on;

/* Starts vibration pattern a of pad_vib_patterns for b frames, unless a
   pattern with a lower number is already running (pad_read plays it on an
   's' pad while bit 3 of pad_opt_flags, VIBRATION OFF, is clear). */
void pad_vib_start(int a, int b) {
    if (pad_vib_pattern >= a || pad_vib_pattern == 0) {
        pad_vib_pattern = a;
        pad_vib_tick = 0;
        pad_vib_len = b;
    }
}

/* Sends the motor on/off bit to port 0 (0x140 or 0x40) when it changes.
   Europe sends 0x40 either way. */
void pad_vib_set_motor(int a) {
    int s = a & 1;
    if (s != pad_vib_motor) {
#ifdef REGION_EUROPE
        pad_set_act(0, 0x40);
#else
        pad_set_act(0, s ? 0x140 : 0x40);
#endif
        pad_vib_motor = s;
    }
}

/* Clears the pad type, buttons, axes, option flags and vibration state. */
void pad_reset(void) { int i = 3; int *p = &pad_axes[3]; pad_type = 0; pad_mode_flags = 0; pad_held = 0; pad_pressed = 0; pad_axis_mask = 0; for (; i >= 0; i--) *p-- = 0; pad_opt_flags = 0; pad_vib_on = 0; pad_vib_motor = 0; pad_vib_pattern = 0; pad_vib_len = 0; pad_vib_tick = 0; }

/* RESPONSE QUICK curve (bit 1 of pad_opt_flags): adds a sine of half the axis
   value a, scaled by 7/24, clamped to -0x1000..0xFFF. */
short pad_resp_quick(short a) {
    short r = a;
    r += rsin((a / 2) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* RESPONSE SLOW curve (bit 2 of pad_opt_flags): as pad_resp_quick with the
   sine of the negated half value. */
short pad_resp_slow(short a) {
    short r = a;
    r += rsin((-(a / 2)) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* Maps four raw axis values through their 4-byte records (min, centre, max,
   dead zone): clamped to min..max, then 0 inside the dead zone and scaled to
   about +-0x1000 outside it. */
void pad_scale_axes(short *buf, u16 *tbl) {
    int i;
    for (i = 0; i < 4; i++, buf++) {
        u8 *t = (u8 *)tbl + i * 4;
        short lo = t[0];
        short hi = t[2];
        int c, dz, x, r;
        if (*buf < lo)
            *buf = lo;
        if (*buf > hi)
            *buf = hi;
        c = t[1];
        dz = t[3];
        x = (short)(*buf - c);
        if (x > dz)
            r = ((x - dz) << 13) / ((hi - c - dz) * 2) - 1;
        else if (x < -dz)
            r = ((x + dz) << 13) / -((lo - c + dz) * 2);
        else
            r = 0;
        *buf = r;
    }
}

/* Reads the pad for this frame. The controller type in pad_ids[0]
 * ('A', '#', 'S', 's') selects the button table and how the four axes are
 * read; buttons end up as bits in pad_held/pad_held_prev (new presses in
 * pad_pressed) and the byte-swapped raw words in pad_raw (edges in
 * pad_raw_pressed, auto-repeat in pad_raw_repeat). The type bytes are the
 * controller IDs 0x41 digital pad, 0x23 NeGcon, 0x53 analog joystick and
 * 0x73 analog pad (pad_cfg_digital, _negcon, _joystick, _analog). Europe
 * takes bits 0x4000000 and 0x8000000 from other buttons. */
void pad_read(void)
{
    short buf[4];
    Words6 unused = { 0, 0, 0, 0, 0, 0 }; /* FAKE(pad): initialised and never read; purpose unknown */
    int s0;
    unsigned short s3;
    u16 *s5;
    u8 *q;
    int i;
    int th;
    int k;

    s0 = 0;
    pad_decode_all();
    s3 = pad_buttons[0];
    pad_axis_mask = 0;
    buf[0] = pad_analog[0][0];
    buf[1] = pad_analog[0][1];
    buf[2] = pad_analog[0][2];
    buf[3] = pad_analog[0][3];
    switch ((unsigned char)pad_ids[0]) {
    case 'A':
        {
            int *d;
            k = 3;
            d = &pad_axes[3];
            for (; k >= 0; k--) *d-- = 0;
        }
        s5 = pad_cfg_digital;
        pad_type = 1;
        pad_buttons[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0x4000, 0x2000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case '#':
        pad_type = 2;
        s5 = pad_cfg_negcon.keys;
        READ_AXES(s5);
        if (buf[0] > 0x400) s3 |= 0x4000;
        if (buf[3] > 0x400) s3 |= 0x8000;
        if (buf[2] > 0x400) s3 |= 0x400;
        pad_buttons[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0x2000) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        break;
    case 'S':
        {
            u16 *t = pad_cfg_joystick.keys;
            if (pad_mode_flags & 8) { pad_type = 5; s5 = t; } else { pad_type = 3; s5 = t; }
        }
        READ_AXES(s5);
        th = 0x400;
        if ((s3 & 0x10) || buf[0] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0xC000, 0xA000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0x5000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case 's':
        pad_type = 4;
        s5 = pad_cfg_analog.keys;
        READ_AXES(s5);
        th = 0xEAA;
        if ((s3 & 0x10) || buf[0] < -th || buf[2] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th || buf[2] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th || buf[3] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th || buf[3] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0x4000, 0x2000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        if (pad_opt_flags & 8) {
            pad_vib_on = 0;
            pad_vib_pattern = 0;
        } else if (pad_vib_pattern != 0 && sys_paused == 0) {
            /* PERFRAME(timer): the vibration: one bit of the pattern per
               step, for pad_vib_len steps, held while paused. */
            pad_vib_on = (pad_vib_patterns[pad_vib_pattern] & (1 << (pad_vib_tick & 0x1F))) != 0;
            pad_vib_tick++;
            if (pad_vib_len < pad_vib_tick) {
                pad_vib_pattern = 0;
            }
        } else {
            pad_vib_on = 0;
        }
        pad_vib_set_motor(pad_vib_on);
        break;
    default:
        {
            int *d;
            k = 3;
            d = &pad_axes[3];
            pad_held_prev = 0;
            pad_type = 0;
            pad_held = 0;
            pad_pressed = 0;
            pad_axis_mask = 0;
            for (; k >= 0; k--) *d-- = 0;
        }
        return;
    }
    for (k = 0; k < 21; k++, s5++) {
        if (*s5 != 0 && (s3 & *s5)) {
            s0 |= 1 << k;
        }
    }
    {
        int old = pad_held_prev;
        pad_held = s0;
        pad_held_prev = s0;
        pad_pressed = ~old & s0;
    }
    if ((pad_mode_flags & 2) && (pad_axis_mask & 1)) {
        pad_axes[0] = -pad_axes[0];
    }
    if ((pad_mode_flags & 4) && (pad_axis_mask & 2) && pad_axes[1] != 0) {
        pad_axes[1] = ~pad_axes[1];
    }
    if (pad_opt_flags & 1) {
        if (pad_held & 0x100000) {
            pad_axes[3] = pad_axes[2];
            pad_axes[2] = 0;
        } else {
            pad_axes[3] = 0;
        }
    }
    pad_raw_repeat = 0;
    {
        int old;
        k = (u16)pad_buttons[0];
        k = ((k << 8) & 0xFF00) | ((unsigned int)k >> 8);
        k |= (((u16)pad_buttons[4] << 8) | ((u16)pad_buttons[4] >> 8)) << 16;
        old = pad_raw;
        pad_raw = k;
        pad_raw_pressed = (k ^ old) & k;
        if (pad_raw_pressed != 0) {
            pad_raw_repeat = pad_raw_pressed;
            pad_repeat_timer = 0;
        } else if (k != 0) {
            /* PERFRAME(timer): auto-repeat (the pause menu's cursor): after
               10 steps held, then every 4th. */
            if ((unsigned)++pad_repeat_timer >= 10 && !((pad_repeat_timer - 10) & 3)) {
                pad_raw_repeat = k;
            }
        }
    }
}

/* Extracts three angles from the short rotation matrix a into the int triple at b.
   Each comes from ratan2, which looks the angle up in a table by an integer
   quotient and does not round, so the result is the nearest angle step
   toward zero (a step off a nearest rounding of the same attitude, in either
   direction depending on the sign). The HUD's heading, pitch and roll are
   these angles: mat_rotate_local stores them in the object, and
   hud_update_readouts reads them from there. */
void mat_to_angles(short *a, int *b)
{
    LBlk16 bufLow;
    LBlk16 bufHigh = { 0x1000, 0, 0, 0 };
    int v2;
    int v8;
    int v5;

    ((Mat *)&SCRATCH->mat)->s[0] = 0x1000;
    ((Mat *)&SCRATCH->mat)->s[1] = 0;
    ((Mat *)&SCRATCH->mat)->s[2] = 0;
    ((Mat *)&SCRATCH->mat)->s[3] = 0;
    ((Mat *)&SCRATCH->mat)->s[4] = 0x1000;
    ((Mat *)&SCRATCH->mat)->s[5] = 0;
    ((Mat *)&SCRATCH->mat)->s[6] = 0;
    ((Mat *)&SCRATCH->mat)->s[7] = 0;
    ((Mat *)&SCRATCH->mat)->s[8] = 0x1000;
    v2 = ((Mat *)a)->s[2];
    v8 = ((Mat *)a)->s[8];
    v5 = ((Mat *)a)->s[5];
    RotMatrixY(b[1] = ratan2(v2, v8), &SCRATCH->mat);
    ApplyMatrixLV(&SCRATCH->mat, (VECTOR *)&bufHigh, (VECTOR *)&bufLow);
    TransposeMatrix((MATRIX *)a, &SCRATCH->mat);
    ApplyMatrixLV(&SCRATCH->mat, (VECTOR *)&bufLow, (VECTOR *)&bufHigh);
    b[2] = -ratan2(bufHigh.w[1], bufHigh.w[0]);
    b[0] = -ratan2(v5, SquareRoot0(v8 * v8 + v2 * v2));
}

/* Builds the rotation matrix for the angles a (Z, then X, then Y) in m
   (0x4000 = 1.0) and its short form (0x1000 = 1.0) in o. */
void mat_from_angles(int *a, int *m, short *o) {
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_rot_z(a[2], (intptr_t)m);
    mat_rot_x(a[0], (intptr_t)m);
    mat_rot_y(a[1], (intptr_t)m);
    mat_to_short(m, o);
}

/* Sets the int matrix a and the short matrix b to identity. */
void mat_identity(int *a, short *b) { a[0] = 0x4000; a[4] = 0x4000; a[8] = 0x4000; a[1] = 0; a[2] = 0; a[3] = 0; a[5] = 0; a[6] = 0; a[7] = 0; b[0] = 0x1000; b[1] = 0; b[2] = 0; b[3] = 0; b[4] = 0x1000; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0x1000; }

/* Turns the matrix out by the rotation for the three angles in a
   (out = out * R(a), rebuilt by mat_orthonormalize), then stores its short
   form in o and its angles in c. */
void mat_rotate_local(int *a, int *out, short *o, intptr_t c) {
    int m[9];
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_rot_z(a[2], (intptr_t)m);
    mat_rot_x(a[0], (intptr_t)m);
    mat_rot_y(a[1], (intptr_t)m);
    mat_mul(out, (intptr_t)m);
    mat_orthonormalize(a, m, out);
    mat_to_short(out, o);
    mat_to_angles(o, (int *)c);
}

/* Loads the rotation matrix a into the GTE with no translation, rotates
   (0, 0, r >> 5) into m and scales it by 64: the velocity for speed r along
   the matrix's Z axis (as obj_velocity_from_angles). */
void obj_velocity_from_matrix(void *a, int *m, int r) {
    SetRotMatrix(a);
    SCRATCH->mat.t[2] = 0;
    SCRATCH->mat.t[1] = 0;
    SCRATCH->mat.t[0] = 0;
    SetTransMatrix(&SCRATCH->mat);
    SCRATCH->sv.vy = 0;
    SCRATCH->sv.vx = 0;
    /* PERFRAME(step): a velocity is the distance of one step: the speed's
       low 5 bits are dropped, the unit vector has 12, and the result is
       shifted back up 6, so a velocity is a multiple of 64. At a shorter
       step the same rounding is a larger share of the distance. */
    SCRATCH->sv.vz = r >> 5;
    RotTrans(&SCRATCH->sv, (VECTOR *)m, &SCRATCH->flag);
    m[0] <<= 6;
    m[1] <<= 6;
    m[2] <<= 6;
}

/* Adds the body-axis turn rates q to the three angles p (x, y, z: the
   yaw and roll steps depend on the pitch p[0]), wrapping each to
   -0x800..0x800. Touches only p (see vec_local_angles: it can be run on
   a copy of a record). */
int obj_turn(int *p, int *q)
{
    int a, b, c, d;
    int t1, t2, t;

    /* PERFRAME(step): q is the turn of one step on each body axis, in whole
       angle units (4096 to a turn). */
    a = rsin(p[0]);
    b = rcos(p[0]);
    rcos(p[1]);
    c = rsin(p[2]);
    d = rcos(p[2]);

    if (b == 0) {
        if (p[0] >= 0)
            p[1] = p[1] + q[2];
        else
            p[1] = p[1] - q[2];

        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));
        p[2] = p[2] + (((q[2] * b) >> 12) - ((q[1] * a) >> 12));
    } else {
        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));

        t1 = (((q[0] * c) >> 12) << 12) / b;
        t2 = (((q[1] * d) >> 12) << 12) / b;
        t = (a << 12) / b;

        p[1] = p[1] + (t1 + t2);

        p[2] = p[2] + (q[2] + (((((q[0] * c) >> 12) * t) >> 12)) + (((((q[1] * d) >> 12) * t) >> 12)));
    }

    if (p[0] > 0x800)
        p[0] -= 0x1000;
    if (p[0] < -0x800)
        p[0] += 0x1000;
    if (p[1] > 0x800)
        p[1] -= 0x1000;
    if (p[1] < -0x800)
        p[1] += 0x1000;
    if (p[2] > 0x800)
        p[2] -= 0x1000;
    if (p[2] < -0x800)
        p[2] += 0x1000;
    FELL_OFF(0);
}

/* Loads the rotation from words 4..6 of a into the GTE with no translation,
   rotates (0, 0, word 12 >> 5) into words 13..15 and scales them by 64: the
   object's velocity from its angles and speed (obj_move adds it). Only
   the GTE and the scratch's sv/mat/vec besides words 13..15 (see
   vec_local_angles: it can be run on a copy of a record). */
void obj_velocity_from_angles(void *va) {
    int *a = va;
    SVECTOR *sv = &SCRATCH->sv;
    sv->vx = a[4];
    sv->vy = a[5];
    sv->vz = a[6];
    RotMatrixYXZ(&SCRATCH->sv, &SCRATCH->mat);
    SetRotMatrix(&SCRATCH->mat);
    SCRATCH->mat.t[2] = 0;
    SCRATCH->mat.t[1] = 0;
    SCRATCH->mat.t[0] = 0;
    SetTransMatrix(&SCRATCH->mat);
    sv->vy = 0;
    sv->vx = 0;
    /* PERFRAME(step): a velocity is the distance of one step, built from
       the speed >> 5 as in obj_velocity_from_matrix. */
    sv->vz = a[12] >> 5;
    RotTrans(&SCRATCH->sv, (VECTOR *)(a + 13), &SCRATCH->flag);
    a[13] <<= 6;
    a[14] <<= 6;
    a[15] <<= 6;
}

/* PERFRAME(step): the one place most things move: position += velocity,
   once a step. */
/* Adds the velocity in words 13..15 to the position in words 0..2. */
void obj_move(int *p) { p[1] += p[14]; p[0] += p[13]; p[2] += p[15]; }

/* Subtracts the velocity in words 13..15 from the position in words 0..2. */
void obj_move_back(int *p) { p[1] -= p[14]; p[0] -= p[13]; p[2] -= p[15]; }

/* Converts the 0x4000-scaled int matrix m to the 0x1000-scaled short matrix o. */
void mat_to_short(int *m, short *o) { int i, j; for (i = 0; i < 3; i++) { int *q; short *r; for (j = 0, r = o, q = m; j < 3; j++) { *r++ = (short)*q++ >> 2; } m += 3; o += 3; } }

/* Length of a vector of length about 0x4000 from its squared length a:
   0x3FE8 plus the index of the last of the 48 entries of vec_len_sq_tbl
   (squares of 0x3FE8..0x4017) that a reaches. */
int vec_len_near_unit(int a) {
    int i = 47;
    int *p = &vec_len_sq_tbl[47];

    while (i >= 0) {
        if (a >= *p) {
            return i + 0x3FE8;
        }
        i--;
        p--;
    }
    FELL_OFF(0x3FE8);
}

/* Scales a to length 0x4000 into b, in two passes of vec_len_near_unit. */
void vec_normalize(int *a, int *b)
{
    int v[3];
    int d;

    v[0] = (a[0] << 14) / (d = vec_len_near_unit(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]));
    v[1] = (a[1] << 14) / d;
    v[2] = (a[2] << 14) / d;

    d = vec_len_near_unit(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    b[0] = (v[0] << 14) / d;
    b[1] = (v[1] << 14) / d;
    b[2] = (v[2] << 14) / d;
}

/* Cross product of a and b (fixed point, >> 14) into out. */
void vec_cross(int *a, int *b, int *out) {
    out[0] = (a[1] * b[2] - a[2] * b[1]) >> 14;
    out[1] = (a[2] * b[0] - a[0] * b[2]) >> 14;
    out[2] = (a[0] * b[1] - a[1] * b[0]) >> 14;
}

/* Rebuilds the 3x3 matrix m (columns at stride 3) into out: the column picked
   by the last nonzero component of a is passed through vec_normalize, the other
   two are rebuilt from cross products (vec_cross). Does nothing when a is zero. */
void mat_orthonormalize(int *a, int *m, int *out)
{
    int v0[4], v1[4], v2[4], v3[4];
    int i UNSET_INIT(0);
    intptr_t off;

    if (a[0] == 0 && a[1] == 0 && a[2] == 0)
        return;

    if (a[1] != 0)
        i = 1;
    if (a[0] != 0)
        i = 0;

    if (a[2] != 0)
        i = 2;
    off = i << 2;

    v0[0] = *(int *)(off + (intptr_t)m);
    v0[1] = *(int *)(off + (intptr_t)m + 0xC);
    v0[2] = *(int *)(off + (intptr_t)m + 0x18);
    vec_normalize(v0, v1);

    *(int *)(off + (intptr_t)out) = v1[0];
    *(int *)(off + (intptr_t)out + 0xC) = v1[1];
    *(int *)(off + (intptr_t)out + 0x18) = v1[2];

    i = i - 1;
    if (i < 0)
        i = 2;

    v0[0] = m[i];
    v0[1] = m[i + 3];
    v0[2] = m[i + 6];
    vec_cross(v0, v1, v2);
    i = i - 1;
    vec_normalize(v2, v0);
    if (i < 0)
        i = 2;

    out[i] = v0[0];
    out[i + 3] = v0[1];
    out[i + 6] = v0[2];

    vec_cross(v1, v0, v2);
    i = i + 1;
    vec_normalize(v2, v3);
    if (i == 3)
        i = 0;

    out[i] = v3[0];
    out[i + 3] = v3[1];
    out[i + 6] = v3[2];
}

/* Sine of a 4096-unit angle from a quarter-wave table (0x4000 = 1.0, the
   scale of the int matrices here). */
int mat_sin(int a) {
    a -= (a / 4096) * 4096;
    if (a < 0) a += 0x1000;
    if (a >= 0x800) {
        if (a >= 0xC00) return -mat_sin_tbl[0x1000 - a];
        return -mat_sin_tbl[a - 0x800];
    }
    if (a >= 0x400) return mat_sin_tbl[0x800 - a];
    return mat_sin_tbl[a];
}

/* Multiplies the matrix at b by a rotation of a about X, on the left. */
void mat_rot_x(int a, intptr_t b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = x;
    m[5] = -y;
    m[6] = 0;
    m[7] = y;
    m[8] = x;
    mat_mul(m, b);
}

/* Multiplies the matrix at b by a rotation of a about Y, on the left. */
void mat_rot_y(int a, intptr_t b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = x;
    m[1] = 0;
    m[2] = y;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = -y;
    m[7] = 0;
    m[8] = x;
    mat_mul(m, b);
}

/* Multiplies the matrix at b by a rotation of a about Z, on the left. */
void mat_rot_z(int a, intptr_t b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = x;
    m[1] = -y;
    m[2] = 0;
    m[3] = y;
    m[4] = x;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_mul(m, b);
}

/* Multiplies the 3x3 matrices a and b into the scratchpad at 0x1F8000E0 and stores the result, shifted down by 14, into b. */
void mat_mul(int *m, intptr_t bb) {
    int (*a)[3] = (int (*)[3])m;
    int (*b)[3] = (int (*)[3])bb;
    int (*t)[3] = SCRATCH->prod;
    int i, j, k;
    for (i = 0; i < 3; i++) {
        for (j = 2; j >= 0; j--) {
            t[i][j] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                t[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            b[i][j] = t[i][j] >> 14;
        }
    }
}

// The program's entry: initialises, then runs the state returned by each
// mode function until one returns 0 (sys_mode holds the current one,
// sys_prev_mode the one before). The call to __main at its start is the
// one GCC puts in every main.
int main(void)
{
    int state;

    sys_mode = 1;
    sys_init();
    pad_read();
    VSync(0);
    state = 2;
    for (;;) {
        sys_prev_mode = sys_mode;
        sys_mode = state;
        if (state == 0)
            RETURN_UNSET;
        switch (state) {
        case 2:
            state = title_run();
            break;
        case 3:
            state = menu_run();
            break;
        case 4:
            state = flt_run();
            break;
        case 5:
            state = demo_run();
            break;
        default:
            state = 0;
            break;
        }
    }
}

/* Formatted text output: %C sets the colour, %F the font, %d/%x/%X print
   numbers with optional width and zero fill, %s a string; two-byte
   character codes go to the wide-glyph routines. */
void font_printf(char *fmt, ...)
{
    va_list ap;
    u8 *p;
    FontTextList *s7, *s6, *s5;
    int zero;
    char *buf;
    int width;
    u8 c;
    int i, k, n;

    s7 = 0;
    s6 = 0;
    zero = 0;
    buf = SCRATCH->text;
    {
        FontEntry *src = ((FontState *)scratch_save_buf)->src;
        FontTextList *base = FONTS;
        s5 = base + FONT_CUR->glyph_set;
        if (src->alt_set != 0)
            s7 = base + FONT_CUR->alt_glyph_set;
        if (src->kanji != 0)
            s6 = base + src->kanji->page;
    }
    p = (u8 *)fmt;
    va_start(ap, fmt);
    while ((c = *p) != 0) {
        if (c != '%') {
            if ((u8)(c + 0x80) < 0x20) {
                i = (c << 8) | p[1];
                if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                    font_put_kana(i, s7);
                } else if (s6 != 0) {
                    font_put_kanji(i, s6);
                }
                p++;
            } else {
                font_put_char(c, s5);
            }
            p++;
            continue;
        }
        p++;
        if (*p >= '0' && *p <= '9') {
            width = *p - '0';
            p++;
            if (width == 0)
                zero = 1;
            if (ISDIGIT(*p)) {
                width *= 10;
                width += *p - '0';
                p++;
            }
        } else {
            width = 0;
            zero = 0;
        }
        if ((u32)width > 0x20)
            width = 0x20;
        switch (*p) {
        case 'C':
            p++;
            if (ISDIGIT(*p)) {
                int k = *p - '0';
                if (ISDIGIT(p[1])) {
                    p++;
                    k *= 10;
                    k += *p - '0';
                }
                if (k < 0x10) {
                    FONT_CUR->color = k;
                }
            }
            break;
        case 'F':
            p++;
            if (ISDIGIT(*p)) {
                int n = *p - '0';
                if (n < 4) {
#define R ((FontState *)scratch_save_buf)
                    FontTextList *base;
                    R->src = font_table + n;
                    R->font_no = n;
                    FILLREC(R)
                    TOSCR(R)
                    base = FONTS;
                    s5 = base + FONT_CUR->glyph_set;
                    if (R->src->alt_set != 0)
                        s7 = base + FONT_CUR->alt_glyph_set;
                    else
                        s7 = 0;
                    s6 = 0;
                    if (R->src->kanji != 0)
                        s6 = FONTS + R->src->kanji->page;
#undef R
                }
            }
            break;
        case 'd': {
            int v = va_arg(ap, int);
            int neg;
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                if (width >= 2) {
                    if (zero) {
                        for (i = 0; i < width - 1; i++)
                            font_put_char('0', s5);
                    } else {
                        { FontState *sc = FONT_CUR; sc->x = sc->x + (width - 1) * sc->cell_w; }
                    }
                }
                font_put_char('0', s5);
                break;
            }
            neg = 0;
            if (v < 0) {
                v = -v;
                neg = 1;
            }
            while (v != 0 && i >= 0) {
                buf[i--] = v % 10 + '0';
                v /= 10;
            }
            if (neg == 1)
                buf[i--] = '-';
            if (width != 0 && i >= 0) {
                if (zero) {
                    for (k = 0; k < i + 1; k++)
                        font_put_char('0', s5);
                } else {
                    { FontState *sc = FONT_CUR; sc->x = sc->x + (i + 1) * sc->cell_w; }
                }
            }
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                font_put_char(buf[i], s5);
            break;
        }
        case 'X':
        case 'x': {
            u32 v = va_arg(ap, u32);
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                for (n = 0; n < width; n++)
                    font_put_char('0', s5);
                break;
            }
            do {
                int d;
                if (i < 0)
                    break;
                d = v & 0xF;
                if ((u32)d < 10)
                    buf[i--] = d + '0';
                else if (*p == 'x')
                    buf[i--] = d + 'a' - 10;
                else
                    buf[i--] = d + 'A' - 10;
                v >>= 4;
            } while (v != 0);
            while (i >= 0)
                buf[i--] = '0';
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                font_put_char(buf[i], s5);
            break;
        }
        case 's': {
            u8 *q = va_arg(ap, u8 *);
            u8 d;
            while ((d = *q) != 0) {
                if ((u8)(d + 0x80) < 0x20) {
                    i = (d << 8) | q[1];
                    if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                        font_put_kana(i, s7);
                    } else if (s6 != 0) {
                        font_put_kanji(i, s6);
                    }
                    q++;
                } else {
                    font_put_char(d, s5);
                }
                q++;
            }
            break;
        }
        default:
            font_put_char(*p, s5);
            break;
        }
        p++;
    }
    va_end(ap);
}
