#ifndef HG_SIM_UTIL_LIST_FREE_H
#define HG_SIM_UTIL_LIST_FREE_H
#include <stdint.h>
#include "../misc/misc_refresh.h"
#include "../world/grid_free.h"

struct ModelGridCell;
/*
 * The owner record keeps a singly linked list of nodes {next, value}: head pointer at +0x1c, a counter
 * at +0x18. List_FreeNodes frees every node and clears the head (nothing for a NULL owner or an empty
 * list; the counter is left alone).
 */
void __cdecl List_FreeNodes(struct ModelGridCell *owner);

/* Adds a node holding `value` at the front of the owner's list and increments the counter. Returns the node, or 0 for a NULL owner or value or when the allocation fails. */
void *__cdecl List_PushFront(struct ModelGridCell *owner, void *value);

#endif
