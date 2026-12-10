#include "../gear/gearword_low.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/gear.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "cheat_reset.h"

// FUNCTION: HGSIM 0x10047fe0
void __cdecl Cheat_ResetTranslate(void)
{
    int i;

    for (i = 0; i < 0x100; i++)
        *((uint8_t *)(((uint8_t *)g_hudFont.style) + ((uint32_t)i))) = (uint8_t)i;
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
}
