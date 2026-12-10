#ifndef HG_SIM_FX_FX_DRAW_2_H
#define HG_SIM_FX_FX_DRAW_2_H
#include <stdint.h>
#include "../ai/segment_compute.h"

/*
 * Calls the function stored at +0x556 of every record (argument: the record)
 * whose index is in the list at g_fxPool.first (nodes: next at +4, index at +8);
 * when it returns 0, the record is released with Fx_Free(index) and
 * [g_fxCount] drops by one. Does nothing without the list, without
 * [0x1015dc80] or while [0x1017b92c] is set. Copies the indices to the array at
 * 0x10215be0 (count in [0x10217c00]) first.
 */
void __cdecl Fx_UpdateAll(void);

/* If [g_fxCount] is non-zero, index < [g_fxPool.capacity] and bit 0 of the word at record+0x10 is set: calls the function stored at record+0x55a with the record. */
void __cdecl Fx_DrawOne(unsigned index);

#endif
