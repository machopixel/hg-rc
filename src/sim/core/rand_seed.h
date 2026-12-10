#ifndef HG_SIM_CORE_RAND_SEED_H
#define HG_SIM_CORE_RAND_SEED_H
#include <stdint.h>
#include "../hud/fx_draw.h"
#include "../libm/hg_math.h"

/*
 * Seeds the C library random generator (Crt_SRand), fills 0x101cffc0[0..126] with Crt_Rand and
 * 0x101cfce0[0..126] with trunc((sum of 30 Crt_Rand * [0x1012b9e8] * sqrt(90) / [0x1012b9f0] - sqrt(90)) *
 * [0x1012b9f8]).
 */
void __cdecl Rand_Seed(uint32_t seed);

#endif
