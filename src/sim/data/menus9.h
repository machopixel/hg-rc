/* The pause / main menu and its sub-menus (abort mission, brightness, audio, combat variables, flee to Windows),
   their options, option lists and slider, in data/menus.h's types. Their texts are set from the language texts
   when it loads; their routines are numbers (src/sim/routines.h). */
#ifndef HG_SIM_DATA_MENUS9_H
#define HG_SIM_DATA_MENUS9_H


#include "menus.h"

typedef struct MenuList2 {
    uint32_t routine;
    uint32_t count;
    const char *text[2];        /* set from the language texts */
} MenuList2;
typedef struct MenuList4 {
    uint32_t routine;
    uint32_t count;
    const char *text[4];        /* set from the language texts */
} MenuList4;

extern Menu g_menuFleeToWindows;  /* (was 0x10144798) */
extern MenuItem g_menuFleeToWindowsItems[2];
extern Menu g_menuCombatVariables;  /* (was 0x1014bb90) */
extern MenuItem g_menuCombatVariablesItems[5];
extern Menu g_menuAudio;  /* (was 0x10150630) */
extern MenuItem g_menuAudioItems[5];
extern Menu g_menuBrightness;  /* (was 0x10144640) */
extern MenuItem g_menuBrightnessItems[2];
extern Menu g_menuAbortMission;  /* (was 0x101444e8) */
extern MenuItem g_menuAbortMissionItems[2];
extern Menu g_menuMain;  /* (was 0x101448f0) */
extern MenuItem g_menuMainItems[6];
extern char g_menuSliderSlldebar[12];  /* "SLLDEBAR" (was 0x10144afc) */
extern char g_menuSliderSlidebar[12];  /* "SLIDEBAR" (was 0x10144b08) */
extern char g_menuSliderSlldeknb[12];  /* "SLLDEKNB" (was 0x10144b14) */
extern char g_menuSliderSlideknb[12];  /* "SLIDEKNB" (was 0x10144b20) */
extern MenuSlider g_menuSlider;  /* the slider's pictures (was 0x10144478) */
extern MenuList2 g_menuOffOnList;  /* (was 0x10144358) */
extern MenuList2 g_menuNoYesList;  /* (was 0x101443a0) */
extern MenuList2 g_menuLowHighList;  /* (was 0x101443e8) */
extern MenuList4 g_menuOffLowMediumHighList;  /* (was 0x10144430) */
extern MenuOption g_menuOptConfirm;  /* (was 0x10144498) */
extern MenuOption g_menuOptBrightness;  /* (was 0x101444c0) */
extern MenuOption g_menuOptParticles;  /* (was 0x1014baf0) */
extern MenuOption g_menuOptMultipleLights;  /* (was 0x1014bb18) */
extern MenuOption g_menuOptShadows;  /* (was 0x1014bb40) */
extern MenuOption g_menuOptJoystickAutoCenter;  /* (was 0x1014bb68) */
extern MenuOption g_menuOptSoundEffects;  /* (was 0x10150590) */
extern MenuOption g_menuOptVoice;  /* (was 0x101505b8) */
extern MenuOption g_menuOptMusic;  /* (was 0x101505e0) */
extern MenuOption g_menuOpt3dSound;  /* (was 0x10150608) */

#endif
