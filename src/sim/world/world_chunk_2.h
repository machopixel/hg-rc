#ifndef HG_SIM_WORLD_WORLD_CHUNK_2_H
#define HG_SIM_WORLD_WORLD_CHUNK_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hudobj_set_3.h"

/* Whether the dword at 0x10138bc8 + 12 * (dword obj+0x34) is non-zero. */
int __cdecl Obj_HasContactPoint(MdlPtr obj);

#endif
