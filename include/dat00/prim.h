#ifndef DAT00_PRIM_H
#define DAT00_PRIM_H

/* The draw contexts, the primitive buffers and the GTE's light and color
   matrices. */

#include "structs.h"

// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B7C70;
extern char *prim_ft3_buf[];
extern char *prim_gt3_buf[];
extern char *prim_ft4_buf[];
extern char *prim_gt4_buf[];
// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B7D3C;
char *sys_draw_ctx;
char *prim_f3_next;
char *prim_f4_next;
extern char *prim_f3_buf[];
extern char *prim_f4_buf[];
int sys_prim_ofs; /* likely: bytes used of the draw context's primitive buffer */
// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B85B0;
// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B8674;
// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B8694;
/* Primitive cursor. An array of one: declared as a scalar, its update in
   map_draw_quad_fan is scheduled after the stores through the primitive. */
POLY_FT3 *prim_ft3_next[1];
char *prim_gt3_next;
char *prim_ft4_next;
char *prim_gt4_next;
// name?: (cleared with sys_prim_ofs and dbg_sp_count at each frame start by font_print, title_main and save_card; nothing reads it, so the code gives no name)
int D_800B874C;
extern DispBuf sys_draw_ctxs[2];
extern short gte_light_matrix[];
extern MATRIX gte_color_matrix;

#endif /* DAT00_PRIM_H */
