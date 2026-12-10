#ifndef HG_SIM_DEBUG_CHEAT_ON_H
#define HG_SIM_DEBUG_CHEAT_ON_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../view/camera_mode.h"

/*
 * Key handler: when 0x10048720 takes the key into the typed history, compares the history with the code strings
 * (0x10048762) and runs the action of the first one that matches.
 */
void __cdecl Cheat_OnKey(uint32_t key);

#endif
