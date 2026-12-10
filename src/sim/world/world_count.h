#ifndef HG_SIM_WORLD_WORLD_COUNT_H
#define HG_SIM_WORLD_WORLD_COUNT_H
#include <stdint.h>
#include "../misc/world_count.h"

/*
 * Unless the dword g_world.gridOn is set, walks the list that starts at the dword
 * g_world.single.chain and continues through +0x10, adding 1 to the dword g_world.countNodes for
 * every node, and to g_world.countEmpty when the node has no pointer at +0x28 or the
 * first dword of what it points to is 0, else to g_world.countFull.
 */
void __cdecl World_CountSingle(void);

#endif
