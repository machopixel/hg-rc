#ifndef HG_SIM_FX_FX_SPAWN_2_H
#define HG_SIM_FX_FX_SPAWN_2_H
#include "../util/access.h"
#include <stdint.h>
#include "../misc/fx_spawn.h"

/* Stores a2 in the dword at 0x1015dc08 and calls Fx_SpawnEffect(-2, 0, a1, 0, ...) with zeros for the other arguments. */
void __cdecl Fx_SpawnShake(uint32_t a1, UnitPtr a2);

#endif
