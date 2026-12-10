#ifndef HG_SIM_AI_TARGET_IS_H
#define HG_SIM_AI_TARGET_IS_H

#include "../util/access.h"
#include <stdint.h>
#include "../world/model_level.h"
#include <stddef.h>

/* -1 for a NULL obj; 1 when bit 0x200 of obj+0xf0 is set and the record 0x109e8b40[low byte of that dword] starts with 9; otherwise 0. */
int __cdecl Target_IsKind9(UnitPtr obj);

#endif
