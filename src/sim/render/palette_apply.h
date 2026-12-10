#ifndef HG_SIM_RENDER_PALETTE_APPLY_H
#define HG_SIM_RENDER_PALETTE_APPLY_H
#include <stdint.h>
#include "../gear/gearword_low.h"

/* out[i] = table[in[i]] for i = 0..2, table being 0x109b9080 + 0x40 * [0x1013b98c]. */
void __cdecl Palette_ApplyVolume(const uint8_t *in, uint8_t *out);

#endif
