#include "../weapon/weapon_set.h"
#include "../fx/data_unscramble.h"
#include "../data/keys.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "options_get.h"
#include "../render/render_set_2.h"

// FUNCTION: HGSIM 0x100d1a60
int32_t __cdecl Options_Get(uint32_t code)
{
    switch (code) {
    case 0x2B:
        return *((int32_t *)&g_hudMap);
    case 0x54:
        return g_autoEject;
    case 0x58:
        return ((int32_t)g_keyFlag58);
    case 0xC4:
        return Sky_NightFlag(0);
    case 0xC5:
        return (int32_t)g_renderOptions.drawMode == 1;
    }
    return 0;
}
