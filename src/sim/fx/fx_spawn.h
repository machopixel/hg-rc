#ifndef HG_SIM_FX_FX_SPAWN_H
#define HG_SIM_FX_FX_SPAWN_H
#include "../util/access.h"
#include <stdint.h>
#include "../weapon/blast_damage.h"

/* Spawns the effect of code (low byte; the high byte's flags pick ground / air / water variants) at (x, y, z): the own unit's
 * shake near it ([0x1015ef3c]), a free effect slot (g_effectSlots, 0x2c bytes; at most two close ones of a kind with
 * [0x10152418] = 1) with its model placed (node of the hit, rotation ra..rc), a light and a ground glow for the bright ones,
 * the camera moved to (tx, ty, tz) for the big ones, the burst 0x10b (Fx_SpawnSimple) and the sound (Sound_PlayAtPoint50B). The
 * codes 11, 37, 38 make craters (EffectSlot_StartIdle) instead. */
void __cdecl Fx_SpawnEffect(uint32_t owner, MdlPtr node, int32_t code, float x, float y, float z, uint32_t tx, uint32_t ty,
                          uint32_t tz, uint32_t ra, uint32_t rb, uint32_t rc);

#endif
