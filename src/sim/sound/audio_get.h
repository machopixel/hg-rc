#ifndef HG_SIM_SOUND_AUDIO_GET_H
#define HG_SIM_SOUND_AUDIO_GET_H
#include <stdint.h>
#include "../ai/audio_get.h"

/*
 * Settings by number: 0 [0x101321b4], 1 [0x101321b8], 2 [0x101321bc] (also sets bit 3 of [0x101321c0] and calls
 * Cd_StopWait unless [0x1015ec58]), 3 [0x101321b0], 4 bit 1 of [0x101321c0] as 0 / 1; anything else 0.
 * No CD: there is no Cd_StopWait (1.2 with a WAV map, 0x10015450).
 */
uint32_t __cdecl Audio_GetOption(int which);

#endif
