#include "../weapon/weapon_set.h"
#include "../fx/data_unscramble.h"
#include "../data/keys.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "palette_busy.h"

// FUNCTION: HGSIM 0x100d3a67
int32_t __cdecl Palette_Busy(void)
{
    return g_paletteUse.busy;
}
