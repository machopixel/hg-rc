#ifndef HG_SIM_SOUND_AUDIO_SET_2_H
#define HG_SIM_SOUND_AUDIO_SET_2_H
#include <stdint.h>
#include "../ai/unit_anim.h"
#include "../libm/hg_math.h"

/*
 * Sets the option `index` (0..4) to value: 0 -> [0x101321b4] (and calls 0x100029eb when it changed),
 * 1 -> [0x101321b8] with bit 2 of [0x101321c0] (0x10001dfc when changed), 2 -> [0x101321bc] (when changed:
 * 0x10003102 if Sim_1009eb24(), Music_ReadTrack if it was 0; always Sim_1009e441), 3 -> [0x101321b0]. Every
 * index except 2 first calls Music_PauseCd.
 * No CD (the music folder): index 2 is 1.2's WAV-map version (1.2 0x1001550d) on platform/music.h:
 * when changed, 0x10003102 (the volume) always and Music_ReadTrack if it was 0; then, when no music plays,
 * Music_ReadTrack (with track 2 when [0x101321a8] is -1), else Music_Resume when paused.
 */
void __cdecl Audio_SetOptionLive(int index, uint32_t value);

#endif
