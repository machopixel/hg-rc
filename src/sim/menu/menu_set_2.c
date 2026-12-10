#include "menu_set_2.h"
#include "../util/access.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x10098a80
void __cdecl Menu_SetCombatTexts(void)
{
    g_menuCombatVariables.title = g_text.combatVariables2;
    g_menuCombatVariables.items[0].text = g_text.particles;
    g_menuCombatVariables.items[1].text = g_text.shadows;
    g_menuCombatVariables.items[2].text = g_text.multipleLights;
    g_menuCombatVariables.items[3].text = g_text.joystickAutoCenter;
    g_menuCombatVariables.items[4].text = g_text.accept;
    g_menuTextureModeList[2] = (void *)(uintptr_t)g_text.affine;
    g_menuTextureModeList[3] = (void *)(uintptr_t)g_text.perspective;
}
