#ifndef HG_SIM_WEAPON_WEAPON_TOUCH_H
#define HG_SIM_WEAPON_WEAPON_TOUCH_H
#include <stdint.h>
#include "../input/weapon_touch.h"

/*
 * Loops over eight 0x128-byte records of the player's gear (gear pointer table
 * 0x109e8b40 indexed by [0x1017b8c8], pointer at +0x28, record array at +0x84) and reads a
 * dword of each without using it: the result of the loop was dropped in the original, so
 * this changes nothing. It is kept as reads only (they can fault like the original's).
 */
void __cdecl Weapon_TouchSlots(void);

#endif
