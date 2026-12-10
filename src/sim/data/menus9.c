/* The pause / main menu and its sub-menus. */
#include "menus9.h"
#include "../routines.h"
MenuList2 g_menuOffOnList = {0, 2, {0, 0}};
MenuList2 g_menuNoYesList = {0, 2, {0, 0}};
MenuList2 g_menuLowHighList = {0, 2, {0, 0}};
MenuList4 g_menuOffLowMediumHighList = {0, 4, {0, 0, 0, 0}};
MenuItem g_menuAbortMissionItems[2] = {{0x3, 0, 0, 0, 0}, {0x1, 0, RT_Menu_OnKey, &g_menuOptConfirm, 0}};
Menu g_menuAbortMission = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {2}, .selected = {0x0}, .check = {0x0}, .items = g_menuAbortMissionItems};
MenuItem g_menuBrightnessItems[2] = {{0x1, 0, RT_Menu_DrawItem, &g_menuOptBrightness, 0}, {0x2, 0, 0, 0, 0}};
Menu g_menuBrightness = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {2}, .selected = {0x0}, .check = {0x0}, .items = g_menuBrightnessItems};
MenuItem g_menuFleeToWindowsItems[2] = {{0x1, 0, RT_Menu_KeyMatches, &g_menuOptConfirm, 0}, {0x0, 0, 0, 0, 0}};
Menu g_menuFleeToWindows = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {1}, .selected = {0x0}, .check = {0x0}, .items = g_menuFleeToWindowsItems};
MenuItem g_menuMainItems[6] = {{0x0, 0, 0, 0, &g_menuAbortMission}, {0x0, 0, 0, 0, &g_menuBrightness}, {0x0, 0, 0, 0, &g_menuAudio}, {0x0, 0, 0, 0, &g_menuCombatVariables}, {0x0, 0, 0, 0, &g_menuFleeToWindows}, {0x2, 0, 0, 0, 0}};
Menu g_menuMain = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {6}, .selected = {0x0}, .check = {0x0}, .items = g_menuMainItems};
MenuItem g_menuCombatVariablesItems[5] = {{0x1, 0, RT_Menu_ChoiceItem, &g_menuOptParticles, 0}, {0x1, 0, RT_Menu_ChoiceItem, &g_menuOptShadows, 0}, {0x1, 0, RT_Menu_ChoiceItem, &g_menuOptMultipleLights, 0}, {0x1, 0, RT_Menu_ChoiceItem, &g_menuOptJoystickAutoCenter, 0}, {0x2, 0, 0, 0, 0}};
Menu g_menuCombatVariables = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {5}, .selected = {0x0}, .check = {RT_Settings_ApplyAll}, .items = g_menuCombatVariablesItems};
MenuItem g_menuAudioItems[5] = {{0x1, 0, RT_Menu_DrawItem, &g_menuOptMusic, 0}, {0x1, 0, RT_Menu_DrawItem, &g_menuOptSoundEffects, 0}, {0x1, 0, RT_Menu_DrawItem, &g_menuOptVoice, 0}, {0x3, 0, RT_Menu_ChoiceItem, &g_menuOpt3dSound, 0}, {0x2, 0, 0, 0, 0}};
Menu g_menuAudio = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {5}, .selected = {0x0}, .check = {0x0}, .items = g_menuAudioItems};
MenuOption g_menuOptConfirm = {0x2, 0x0, 0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptBrightness = {0x2, 0x0, &g_menuSlider, 0x0, 0x0, RT_Audio_VolumeScaled, RT_Audio_SetBrightness, RT_Audio_SetVolume, RT_Audio_ApplyVolume, 0x0};
MenuOption g_menuOptParticles = {0x2, 0x0, &g_menuOffOnList, 0x0, 0x0, RT_Settings_GetParticles, 0x0, RT_Settings_SetParticles, 0x0, 0x0};
MenuOption g_menuOptMultipleLights = {0x2, 0x0, &g_menuOffOnList, 0x0, 0x0, RT_Settings_GetLights, 0x0, RT_Settings_SetLights, 0x0, 0x0};
MenuOption g_menuOptShadows = {0x2, 0x0, &g_menuOffOnList, 0x0, 0x0, RT_Settings_GetShadows, 0x0, RT_Settings_SetShadows, 0x0, 0x0};
MenuOption g_menuOptJoystickAutoCenter = {0x2, 0x0, &g_menuOffOnList, 0x0, 0x0, RT_Settings_GetWord64, 0x0, RT_Settings_SetWord64, 0x0, 0x0};
MenuOption g_menuOptSoundEffects = {0x2, 0x0, &g_menuSlider, 0x0, 0x0, RT_Audio_GetOption, RT_Audio_SetOptionLive, RT_Audio_SetOption, RT_Audio_ApplySavedOption, 0x0};
MenuOption g_menuOptVoice = {0x2, 0x0, &g_menuSlider, 0x1, 0x0, RT_Audio_GetOption, RT_Audio_SetOptionLive, RT_Audio_SetOption, RT_Audio_ApplySavedOption, 0x0};
MenuOption g_menuOptMusic = {0x2, 0x0, &g_menuSlider, 0x2, 0x0, RT_Audio_GetOption, RT_Audio_SetOptionLive, RT_Audio_SetOption, RT_Audio_ApplySavedOption, 0x0};
MenuOption g_menuOpt3dSound = {0x2, 0x0, &g_menuOffOnList, 0x0, 0x0, RT_Settings_GetSound3d, 0x0, 0x0, 0x0, 0x0};
MenuSlider g_menuSlider = {g_menuSliderSlldebar, 0, g_menuSliderSlidebar, 0, g_menuSliderSlldeknb, 0, g_menuSliderSlideknb, 0};
char g_menuSliderSlldebar[12] = "SLLDEBAR";
char g_menuSliderSlidebar[12] = "SLIDEBAR";
char g_menuSliderSlldeknb[12] = "SLLDEKNB";
char g_menuSliderSlideknb[12] = "SLIDEKNB";
