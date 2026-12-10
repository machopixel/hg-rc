/*
 * Functions of HGSIM.DLL around 0x10034000..0x10039000 that call Windows (the heap).
 */
#ifndef HG_SIM_UNSORTED_1003_W4V_H
#define HG_SIM_UNSORTED_1003_W4V_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Sets owner[0x28] = 0, allocates a record of Gear_ControlSize() bytes (not zeroed) and, when that works, fills its
 * header (+0x84/+0x88/+0x8c point into it at +0xc51, +0x1591, +0x198d; +0 = owner; the ten dwords from +0x498 = 0)
 * and the eight 0x128-byte entries at +0x84's block, links it as owner[0x28] and sets owner[0x2c] = 0xc51.
 * Returns 1, or 0 when the allocation fails. The first argument is unused.
 */
int __cdecl Gear_AllocRecord(uint32_t unused, UnitPtr owner);

#endif
