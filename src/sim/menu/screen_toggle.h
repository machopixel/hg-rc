#ifndef HG_SIM_MENU_SCREEN_TOGGLE_H
#define HG_SIM_MENU_SCREEN_TOGGLE_H
#include <stdint.h>
#include "../hud/hudobj_replay_2.h"

/*
 * Asks the original 0x100766ca(key): for 0 calls Screen_Request(key) and returns 1; for 1 calls Screen_Release(key)
 * and returns 0; any other answer returns 0.
 */
int __cdecl Screen_Toggle(int32_t key);

#endif
