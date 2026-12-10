#ifndef HG_SIM_SOUND_SOUND_RANDOM_H
#define HG_SIM_SOUND_SOUND_RANDOM_H
#include <stdint.h>
#include "../ai/fns.h"

/* Dword at 0x1012df30 + 4 * Rand_Mod(10). */
uint32_t __cdecl Sound_RandomDistance(void);

#endif
