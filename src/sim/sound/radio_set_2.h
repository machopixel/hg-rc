#ifndef HG_SIM_SOUND_RADIO_SET_2_H
#define HG_SIM_SOUND_RADIO_SET_2_H
#include <stdint.h>
#include "../world/debris_find.h"

/*
 * n = number - 1, v = 0 for 0xffff, else value + 1 below 9 and value - 1 from 9 up. When n is 0..4, n is not 3
 * and v is 0..0x13: the dword at 0x10133700 + 8 * n = v.
 */
void __cdecl Radio_SetVolume(int number, int value);

#endif
