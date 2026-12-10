#ifndef HG_SIM_FX_DEBRIS_ALLOC_H
#define HG_SIM_FX_DEBRIS_ALLOC_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

/*
 * Finds the 0x30-byte slot of g_debris (128) whose +4 is key, else the first one whose +4 is 0; -1 when key is 0 or
 * there is none. Clears it (Debris_Clear), counts [0x1015dc40] up, 0x100aa8cb(key), and sets +0 = value, +4 = key,
 * +0x20 = -[0x1013abc0]. Returns the slot number.
 */
int __cdecl Debris_Alloc(void *key, uint32_t value);

#endif
