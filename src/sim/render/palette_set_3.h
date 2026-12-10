#ifndef HG_SIM_RENDER_PALETTE_SET_3_H
#define HG_SIM_RENDER_PALETTE_SET_3_H
#include <stdint.h>
#include "../gear/gearstat_ratio.h"

/*
 * Calls the method at +0x18 of the display driver object whose pointer is at
 * 0x1015e688 with the pointer 0x109b8c00, while the dword 0x1013b98c holds
 * `value` (the old value is put back afterwards).
 */
void __cdecl Palette_SetBrightness(int value);

#endif
