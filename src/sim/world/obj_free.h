#ifndef HG_SIM_WORLD_OBJ_FREE_H
#define HG_SIM_WORLD_OBJ_FREE_H
#include "../util/access.h"
#include <stdint.h>
#include "../sound/obj_free.h"

/* Frees the chain of blocks that starts at obj+0x2c (next at +0xc), calls the original 0x1002feef(obj), then frees obj itself. */
void __cdecl Obj_FreeBlocks(MdlPtr obj);

/* Returns 1 when the original 0x1000a6f0(a, 0) returns 0, else 0. */
int __cdecl Sight_Blocked(UnitPtr a);

#endif
