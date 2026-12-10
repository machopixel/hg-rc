#include "light_enable.h"
#include "../util/access.h"
#include "../data/input.h"
#include "../data/pool.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/hud9.h"

// FUNCTION: HGSIM 0x1005fa30
void __cdecl Menu_SetAbortTexts(void)
{
    g_menuAbortMission.title = g_text.abortMission2;
    g_menuAbortMission.items[0].text = g_text.confirmationRequested;
    g_menuAbortMission.items[1].text = g_text.accept;
    g_menuMain.title = g_text.mainMenu;
    g_menuMain.items[0].text = g_text.abortMission;
    g_menuMain.items[1].text = g_text.monitorBrightness;
    g_menuMain.items[2].text = g_text.audioCtrl;
    g_menuMain.items[3].text = g_text.combatVariables;
    g_menuMain.items[4].text = g_text.fleeToWindows;
    g_menuMain.items[5].text = g_text.accept;
    g_menuOffOnList.text[0] = g_text.off;
    g_menuOffOnList.text[1] = g_text.on;
    g_menuNoYesList.text[0] = g_text.no;
    g_menuNoYesList.text[1] = g_text.yes;
    g_menuLowHighList.text[0] = g_text.low;
    g_menuLowHighList.text[1] = g_text.high;
    g_menuOffLowMediumHighList.text[0] = g_text.off;
    g_menuOffLowMediumHighList.text[1] = g_text.low;
    g_menuOffLowMediumHighList.text[2] = g_text.medium;
    g_menuOffLowMediumHighList.text[3] = g_text.high;
    g_menuBrightness.title = g_text.brightness;
    g_menuBrightness.items[0].text = g_text.monitorBrightness;
    g_menuBrightness.items[1].text = g_text.accept;
    g_menuFleeToWindows.title = g_text.fleeToWindows2;
    g_menuFleeToWindows.items[0].text = g_text.confirmYourCowardice;
    g_menuFleeToWindows.items[1].text = g_text.accept;
}
