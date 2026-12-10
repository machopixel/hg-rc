#ifndef HG_SIM_SOUND_MUSIC_TICK_H
#define HG_SIM_SOUND_MUSIC_TICK_H
#include <stdint.h>
#include "../ai/menu_set.h"

/*
 * Adds [0x1015dc80] to [0x1015d1c4]. At 0x16a (signed) or more: clears it and, when [0x1015d1bc] is 0,
 * bit 3 of [0x101321c0] is set, 0x1009e5d0 is not 0 and the track [0x101321a8] is not -1:
 * Cd_PlayTrack(track), Cd_UpdateStatus.
 * No CD (the music folder): 1.2's WAV music poll (1.2 0x10015fbd) on platform/music.h: at the same
 * moments, with a track and bit 3, Music_Play(track) when Music_IsPlaying is 0.
 */
void __cdecl Music_TickRepeat(void);

#endif
