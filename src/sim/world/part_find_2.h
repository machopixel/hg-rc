#ifndef HG_SIM_WORLD_PART_FIND_2_H
#define HG_SIM_WORLD_PART_FIND_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/screen_alloc.h"

/*
 * Looks for a node with key `key` in the list headed by [0x109e3760] (link at node+0x690); when there is none,
 * allocates one (0x698 bytes, not zeroed), fills it (key, key[1], value, the three dwords of Node_GetPosition(key),
 * rec[0x5ff], a 0x128-byte copy of `src`, and a 0x24-byte copy of each record src[0x3c + i*4] of the table at
 * rec[0x8c] for i from src[0x108] up to src[0x38], clearing the word at +2 of each source record) and appends
 * it after the last node (the old head's +0x694 and [0x109e3760] now point to it). The head must not be NULL.
 */
void __cdecl Part_FindOrAdd(NodePtr value, NodePtr key, GearPtr rec, WSlotPtr src);

#endif
