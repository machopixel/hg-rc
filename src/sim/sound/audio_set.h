#ifndef HG_SIM_SOUND_AUDIO_SET_H
#define HG_SIM_SOUND_AUDIO_SET_H
#include <stdint.h>
#include "../misc/audio_set.h"

/* Stores the scaled value in 0x1013b990 and calls Palette_SetBrightness with it, unless it equals the dword already there. */
void __cdecl Audio_SetBrightness(int unused, int value);

/* Stores the scaled value in 0x1013b98c, 0x1013b990 and at +0x44 of the structure whose pointer is at 0x1015d1b8, and calls Palette_SetBrightness with it. */
void __cdecl Audio_SetVolume(int unused, int value);

/* Copies 0x1013b98c to 0x1013b990 and calls Palette_SetBrightness with it. */
void __cdecl Audio_ApplyVolume(int unused);

#endif
