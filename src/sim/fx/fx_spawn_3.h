#ifndef HG_SIM_FX_FX_SPAWN_3_H
#define HG_SIM_FX_FX_SPAWN_3_H
#include <stdint.h>
#include "../weapon/cache_use.h"

/* Returns the original 0x100246b3(a0, 0, a1, ... a7, 0, 0, 0). */
uint32_t __cdecl Fx_SpawnSimple(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);

#endif
