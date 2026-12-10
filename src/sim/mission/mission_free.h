#ifndef HG_SIM_MISSION_MISSION_FREE_H
#define HG_SIM_MISSION_MISSION_FREE_H
#include <stdint.h>
#include "../world/look_alloc.h"

/* Frees the blocks [0x1017e688], [0x1017ee40 + 4*i] (i < 16) and [0x1017e68c] when not NULL, clearing each pointer. */
void __cdecl Mission_FreeBlocks(void);

#endif
