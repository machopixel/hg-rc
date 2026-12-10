#ifndef HG_SIM_MENU_MENU_SET_6_H
#define HG_SIM_MENU_MENU_SET_6_H
#include <stdint.h>
#include "../debug/debug_select.h"

/* Clears the dword at 0x1012ff58, then returns the original 0x1005264d(dword g_ownSide, a). The second argument is not used. */
uint32_t __cdecl Menu_SetProfile(uint32_t a, uint32_t second);

#endif
