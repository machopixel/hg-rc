/* The systems menu. */
#include "menus10.h"
#include "menus9.h"
#include "../routines.h"
MenuItem g_menuSystemsItems[5] = {{0x4, 0, RT_Menu_ChoiceItem, &g_menuOptLightAmplification, 0}, {0x4, 0, RT_Menu_ChoiceItem, &g_menuOptImageEnhancement, 0}, {0x4, 0, RT_Menu_ChoiceItem, &g_menuOptHud, 0}, {0x4, 0, RT_Menu_ChoiceItem, &g_menuOptAutoEject, 0}, {0x6, 0, 0, 0, 0}};
Menu g_menuSystems = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {5}, .selected = {0x0}, .check = {0}, .items = g_menuSystemsItems};
MenuOption g_menuOptLightAmplification = {0x3, 0x0, &g_menuOffOnList, 0xc4, 0x0, RT_Options_Get, 0x0, RT_Options_Set, 0x0, 0x0};
MenuOption g_menuOptImageEnhancement = {0x3, 0x0, &g_menuOffOnList, 0xc5, 0x0, RT_Options_Get, 0x0, RT_Options_Set, 0x0, 0x0};
MenuOption g_menuOptHud = {0x3, 0x0, &g_menuOffOnList, 0x2b, 0x0, RT_Options_Get, 0x0, RT_Options_Set, 0x0, 0x0};
MenuOption g_menuOptAutoEject = {0x3, 0x0, &g_menuOffOnList, 0x54, 0x0, RT_Options_Get, 0x0, RT_Options_Set, 0x0, 0x0};
