#ifndef HG_SIM_RENDER_RENDER_SUBMIT_2_H
#define HG_SIM_RENDER_RENDER_SUBMIT_2_H
#include <stdint.h>
#include "plugindisp_refresh.h"
#include <stddef.h>

/*
 * Pixels of texture record `index` (< 0x200) and its size; NULL when there is
 * none. Records 0..0xff / 0x100..0x1ff may be answered from the two cached
 * images named at 0x1012dbdc and 0x1012dbe8; otherwise the record of the table
 * at 0x10ac1b00 names an entry of the name table at 0x10a51ac0 whose image is
 * loaded on first use. The image starts with two 16-bit words (width, height);
 * the return value points behind them.
 */
void *__cdecl Render_GetTextureImage(int index, int16_t *width, int16_t *height);

/*
 * Finish the 36-byte plugin vertices of a polygon (1/z, colour bytes from
 * 0x10143fdc/e0/e4, light value) and pass them to Render with the texture of
 * `index` (+0x100 for the first one). They return 1, or 0 when there are
 * fewer than 3 vertices or no texture. Render ops: ..._10006609: 2;
 * ..._10006744: 1 if `flag`, else 6; ..._100068d9: 6.
 */
struct DrawVertex;
int __cdecl Render_SubmitVerts_10006609(int index, int count, struct DrawVertex *verts);

int __cdecl Render_SubmitVerts_10006744(int index, int count, struct DrawVertex *verts, int flag);

int __cdecl Render_SubmitVerts_100068d9(int index, int count, struct DrawVertex *verts);

#endif
