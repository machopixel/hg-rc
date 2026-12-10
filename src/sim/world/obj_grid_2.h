#ifndef HG_SIM_WORLD_OBJ_GRID_2_H
#define HG_SIM_WORLD_OBJ_GRID_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../misc/fx_spawn.h"

/* Returns Grid_SegmentTest(obj[0x98], obj[0x2c], arg) & 1 (dwords at those offsets). */
uint32_t __cdecl Obj_GridSegmentTest(MdlPtr obj, void *arg);

#endif
