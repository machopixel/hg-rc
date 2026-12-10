#include "../misc/fns_100d.h"
#include "../data/views.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/menus10.h"
#include "../data/records10.h"
#include "menu_set_9.h"

// FUNCTION: HGSIM 0x100d1cce
void __cdecl Menu_SetSystemsTexts(void)
{
    g_menuSystems.title = g_text.systemsStatus;
    g_menuSystems.items[0].text = g_text.lightAmplification;
    g_menuSystems.items[1].text = g_text.imageEmhancement;
    g_menuSystems.items[2].text = g_text.hud;
    g_menuSystems.items[3].text = g_text.autoEject;
    g_menuSystems.items[4].text = g_text.escToExit;
}
