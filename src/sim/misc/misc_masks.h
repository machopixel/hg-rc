#ifndef HG_SIM_MISC_MISC_MASKS_H
#define HG_SIM_MISC_MISC_MASKS_H
#include <stdint.h>
#include "../world/slot_delete.h"

/*
 * Four masks at p+0 .. p+0xc: for each mask, p+0x10.. = number of set bits and p+0x20.. = number of clear
 * bits below the lowest set bit (0x20 for an empty mask).
 */
void __cdecl Screen_MaskShifts(uint32_t *p);

/* p[0..3] = a, b, c, d and then Screen_MaskShifts(p). */
void __cdecl Screen_SetFormat(uint32_t *p, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

#endif
