#include "../gear/gearword_low.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/gear.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "palette_apply.h"

// FUNCTION: HGSIM 0x1004b804
void __cdecl Palette_ApplyVolume(const uint8_t *in, uint8_t *out)
{
    const uint8_t *table = g_volumeTables[(uint32_t)g_volumeSaved];

    out[0] = table[in[0]];
    out[1] = table[in[1]];
    out[2] = table[in[2]];
}
