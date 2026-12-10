#ifndef HG_SIM_SOUND_SOUND_DISTANCE_H
#define HG_SIM_SOUND_SOUND_DISTANCE_H
#include <stdint.h>
#include "../ai/ai_fire.h"

/* -10000 when d > [0x101110e0] (50000.0f), else trunc([0x101110e4] * d * d / [0x101110e8]) (-2500 / 250000)
 * clamped to -10000..0. */
int32_t __cdecl Sound_DistanceToVolume(float d);

#endif
