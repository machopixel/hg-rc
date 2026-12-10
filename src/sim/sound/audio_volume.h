#ifndef HG_SIM_SOUND_AUDIO_VOLUME_H
#define HG_SIM_SOUND_AUDIO_VOLUME_H
#include <stdint.h>
#include "../world/poly_contains.h"

/*
 * Render_Ftol((double)(int)[0x1013b98c] / [0x1011120c] * [0x10111210] + [0x10111214]), the three
 * divisor, factor and addend being floats. The argument is not used; no direct caller is known.
 */
int __cdecl Audio_VolumeScaled(int unused);

#endif
