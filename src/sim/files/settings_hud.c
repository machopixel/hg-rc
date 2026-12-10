#include "../render/light_set_2.h"
#include "../misc/math_abs.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "settings_hud.h"

// FUNCTION: HGSIM 0x100ac603
int __cdecl Settings_HudItems(int value)
{
    if (value == -1)
        return (int)g_hudItemsOwn;
    g_hudItemsOwn = (uint32_t)value;
    return value;
}
