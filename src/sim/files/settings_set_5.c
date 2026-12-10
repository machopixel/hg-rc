#include "../weapon/weapon_set.h"
#include "../fx/data_unscramble.h"
#include "../data/keys.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "settings_set_5.h"

// FUNCTION: HGSIM 0x100d2c86
void __cdecl Settings_SetEffects(int unused, int value)
{
    (void)unused;
    g_effectMode = value != 0 ? 1 : 2;
}
