#ifndef HG_SIM_MENU_SCREEN_NEAREST_H
#define HG_SIM_MENU_SCREEN_NEAREST_H
#include <stdint.h>
#include "../render/light_set_2.h"

/*
 * `point` holds two ints. Compares them with the three pairs at 0x1014d1b8
 * (8 bytes apart, x then y) by the sum of absolute differences against
 * (point - 1) and stores the index of the nearest pair in [0x101c64f0]
 * (the first one wins a tie; none is stored if all three sums are 7 or more).
 */
struct ScreenMode;
void __cdecl Screen_NearestMode(const struct ScreenMode *mode);

#endif
