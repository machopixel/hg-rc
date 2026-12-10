#ifndef HG_SIM_WORLD_WORLD_DRAW_H
#define HG_SIM_WORLD_WORLD_DRAW_H
#include <stdint.h>
#include "../debug/debug_print.h"
#include "../libm/hg_math.h"

/*
 * When bit 0 of flags is set: 0x100a0def([0x1014cae0]). Then World_AllCells() and 0x100a4f03(p) for each
 * non-zero pointer p of the table at g_visibleCells (up to the first 0), then Scene_AfterDeferNone().
 */
void __cdecl World_DrawCells(uint32_t flags);

#endif
