#ifndef HG_SIM_WORLD_LOOK_FIND_H
#define HG_SIM_WORLD_LOOK_FIND_H
#include <stdint.h>
#include "../data/looknode.h"
#include "../gear/look_find.h"

/*
 * The lookup that goes with Look_Insert (world/emitter_init.h): finds the node with the string
 * `name` in the structure of 27 lists in `table`. The key is the first four bytes of the name,
 * compared as a signed int with the key at node+0x10. Returns the node or 0.
 */
LookNode *__cdecl Look_Find(const char *name, void *const *table);

#endif
