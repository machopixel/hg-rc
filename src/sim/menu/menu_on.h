#ifndef HG_SIM_MENU_MENU_ON_H
#define HG_SIM_MENU_MENU_ON_H
#include <stdint.h>
#include "../world/grid_free_2.h"

struct Menu;
/*
 * Does nothing for a null obj. With d = [0x1015dc18]: when c == d - 0x31, or c == obj[0x10] and d == 0xd:
 * clears the byte [[0x1017b8c4] + 1], calls 0x1004954e(0x76) with the dword [0x1015ebbc] set to 0 around
 * it, and Screen_FreeKeys(). The arguments a, b, d and e are not used.
 */
void __cdecl Menu_OnKey(const void *a, const void *b, int c, uint32_t d, uint32_t e, struct Menu *obj);

#endif
