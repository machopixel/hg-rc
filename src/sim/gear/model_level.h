#ifndef HG_SIM_GEAR_MODEL_LEVEL_H
#define HG_SIM_GEAR_MODEL_LEVEL_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/model_level.h"
#include <stddef.h>

/* Stores value through the pointer at obj+0x30; does nothing when that pointer is 0. */
void __cdecl Model_SetBlockWord(MdlPtr obj, uint32_t value);

/* The word at obj, masked with 0x7ef0; 0 for a NULL obj. */
uint32_t __cdecl Model_LevelOf(MdlPtr obj);

#endif
