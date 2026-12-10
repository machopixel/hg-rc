#ifndef HG_SIM_UTIL_LIST_INSERT_H
#define HG_SIM_UTIL_LIST_INSERT_H
#include <stdint.h>
#include "../util/access.h"
#include "../data/world.h"
#include "../view/screen_types.h"
#include "../view/view.h"

/* ---- objlist.c ---- */
/* Links node `node` into a doubly linked list in front of `before` (next at +0x14, prev at +0x18), unless it is already linked or flagged. */
void __cdecl List_InsertBefore(MdlPtr node, CellHead *before);

struct AnimPair;
void __cdecl Pair_Start(struct AnimPair *pair);

#endif
