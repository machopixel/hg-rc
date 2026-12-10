#include "../weapon/weapon_check.h"
#include "../data/scenenode.h"
#include "../misc/menu_key.h"
#include "../weapon/obj_box.h"
#include "../util/access.h"
#include "../data/keys.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "options_set.h"
#include "../render/sky_set_2.h"
#include "../sound/radio_send.h"

// FUNCTION: HGSIM 0x100d1b91
void __cdecl Options_Set(int option, uint32_t value)
{
    switch (option) {
    case 0x2b:
        g_hudMap = value;
        break;
    case 0x54:
        g_autoEject = (int32_t)value;
        break;
    case 0x58:
        g_keyFlag58 = value;
        break;
    case 0xc4:
        Sky_SetNight(0, (int)value);
        break;
    case 0xc5:
        if (value != 0) {
            g_renderOptions.drawMode = 1;
            Radio_SendOrder(1, 1);
        } else {
            g_renderOptions.drawMode = 0;
        }
        break;
    default:
        break;
    }
}
