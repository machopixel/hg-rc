#ifndef HG_SIM_WEAPON_WEAPON_TARGET_H
#define HG_SIM_WEAPON_WEAPON_TARGET_H

#include "../util/access.h"
#include <stdint.h>
#include "../fx/gear_next.h"

/*
 * Calls Node_GetPosition(target, a, b, c) where target is
 * *(*(obj+0x28) + 0x498 + 4 * q[0x11c]) when q[0] != -1 (nothing is called when
 * that pointer is 0) and the dword obj+0x4c when q[0] == -1.
 */
void __cdecl Weapon_TargetPoint(UnitPtr obj, uint32_t *a, uint32_t *b, uint32_t *c, WSlotPtr q);

#endif
