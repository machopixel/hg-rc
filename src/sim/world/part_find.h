#ifndef HG_SIM_WORLD_PART_FIND_H
#define HG_SIM_WORLD_PART_FIND_H
#include <stdint.h>
#include "../ai/entry_collect.h"
#include "../util/access.h"

/*
 * Finds an entry of the list at [0x109e3760] (its successor first when skip is set): with key -1 the first one
 * nearer than 1000.0 to the position of obj, else the first whose +0x124 equals key; then *data = entry + 0xc,
 * *a = entry[2] and *b = entry[0] (*b is 0 when there is none).
 */
void __cdecl Part_Find(void **data, NodePtr *a, NodePtr *b, GearPtr obj, int32_t key, int skip);

/*
 * Takes the "WRF" (else "WBZ") node of the state record's object tree (0 when there is none, when +0x490 is 0 or
 * when id is not -1 and differs from the id +0x118 of the record selected by +0x5fb); with place set the node from
 * Node_PublishLevel(tree, 10) is dropped to the ground height (Cell_TestPoint). Adds the list entry (Part_FindOrAdd), sends
 * the network message when this is the local player, and returns 1.
 */
int __cdecl Part_FindHardpoint(GearPtr obj, int32_t id, int place);

#endif
