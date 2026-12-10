#ifndef HG_SIM_GEAR_GEAR_STATE_H
#define HG_SIM_GEAR_GEAR_STATE_H
#include "../util/access.h"
#include <stdint.h>
#include "../data/missions.h"
#include "../menu/objective_add.h"

/*
 * Per-frame step of the state at obj+0x4f0: 5 = starts a 0x389-tick wait ([0x1015dc78]) once, then mode 4 of
 * Camera_SetMode while it runs and [0x10179cd4] = 1 after it; 4 = once ([0x10179d04]) Palette_Flash, [0x10179cd4] = 1
 * and mode 1; 2 = the "AFXHDWPS" requests of the flags [obj]+0x54 bytes +0x27/+0x28/+0x2c and [0x10179ccc] /
 * [0x10179cbc]. Then [0x10179cd8] = -1 sets state 3, and 1 (state 3 and the word +0x560 bits 4/8 allowing it)
 * shows the text [0x101c464c] with Hud_ShowMessage, sets state 0 and clears bit 0x10 of the word [obj]+0x1c.
 */
void __cdecl Gear_StateTick(GearPtr obj);

#endif
