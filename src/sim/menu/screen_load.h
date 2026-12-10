#ifndef HG_SIM_MENU_SCREEN_LOAD_H
#define HG_SIM_MENU_SCREEN_LOAD_H
#include <stdint.h>
#include "../world/node_free.h"

/*
 * Str_Copy(0x10185620 + 16 * slot, name); then 0x100ba7d5(name, [0x1014ced4], 0) and 0x100bb2b0(name, [0x1014ced4]).
 */
void __cdecl Screen_LoadSlotImage(const char *name, int slot);

#endif
