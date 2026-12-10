/* The systems menu (systems status: light amplification, image enhancement, HUD, auto eject; Esc to exit) and its
   four options, in data/menus.h's types. Their texts are set from the language texts (Menu_SetSystemsTexts); their
   routines are numbers (src/sim/routines.h). */
#ifndef HG_SIM_DATA_MENUS10_H
#define HG_SIM_DATA_MENUS10_H


#include "menus.h"
#include "menus9.h"



extern Menu g_menuSystems;  /* (was 0x10151f88) */
extern MenuItem g_menuSystemsItems[5];
extern MenuOption g_menuOptLightAmplification;  /* (was 0x10151ec0) */
extern MenuOption g_menuOptImageEnhancement;  /* (was 0x10151ee8) */
extern MenuOption g_menuOptHud;  /* (was 0x10151f10) */
extern MenuOption g_menuOptAutoEject;  /* (was 0x10151f60) */

#endif
