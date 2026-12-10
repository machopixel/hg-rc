#ifndef HG_SIM_MENU_SCREEN_STATE_H
#define HG_SIM_MENU_SCREEN_STATE_H
#include <stdint.h>
#include "../hud/screen_state.h"

/* The dword +4 of the list node Screen_FindKey(key) finds (the list at [0x1015dc14]), 0 without one. */
int32_t __cdecl Screen_State(int32_t key);

#endif
