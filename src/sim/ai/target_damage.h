#ifndef HG_SIM_AI_TARGET_DAMAGE_H
#define HG_SIM_AI_TARGET_DAMAGE_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../weapon/shot_add.h"

struct ModelObject;
/* Damage dmg of the hit node to its record of 0x109e9ba0 (word +0x24); at 0 the record is destroyed with
 * Fx_SpawnSimple (kind 0x24, 0x16 or 0x32) and Target_Destroyed. */
void __cdecl Target_Damage(uint32_t source, const struct ModelObject *hit, float dmg, uint32_t x, uint32_t y, uint32_t z);

#endif
