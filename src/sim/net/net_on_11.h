#ifndef HG_SIM_NET_NET_ON_11_H
#define HG_SIM_NET_NET_ON_11_H
#include <stdint.h>
#include "../world/grid_free_2.h"

/*
 * For a non-empty slot idx of the pointer table 0x109e8b40: clears the byte obj + 0x51, formats
 * "%s: %s" with the name at slot + 0x124 and obj + 2 into a 100-byte buffer, passes it to
 * Hud_ShowMessage(text, [0x109b98c0], 0x43e, 0x32) and calls Sound_PlayNamedSlot("MECHUDON", 0, 0, 5, 0x32).
 */
void __cdecl Net_OnChat(void *obj, int idx);

#endif
