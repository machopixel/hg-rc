#include "../world/hud_shake.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../world/world_interp.h"
#include "../fx/palette_load.h"
#include "hud_shake.h"
#include "../render/palette_load_2.h"

// FUNCTION: HGSIM 0x10061b78
int __cdecl Hud_ShakeSound(uint32_t n)
{
    int v;

    if (n > 0xf)
        v = 0x16a;
    else
        v = (int)(int64_t)(((double)n / (double)15.0f) * (double)362.0f);
    return Palette_Fade(0x11, v, 1);
}
