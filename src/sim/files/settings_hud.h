#ifndef HG_SIM_FILES_SETTINGS_HUD_H
#define HG_SIM_FILES_SETTINGS_HUD_H
#include <stdint.h>
#include "../render/light_set_2.h"

/* If value == -1 returns [0x1014d1d8]; otherwise stores value there and returns it. */
int __cdecl Settings_HudItems(int value);

#endif
