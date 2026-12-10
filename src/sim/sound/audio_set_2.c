#include "../ai/unit_anim.h"
#include "../ai/unit_can.h"
#include "../ai/hudobj_fill.h"
#include "../ai/audio_mission.h"
#include "music_resume.h"
#include "../ai/radio_expire.h"
#include "../render/model_get.h"
#include "../world/model_get.h"
#include "../debug/mono_clear.h"
#include "../misc/fns_1004.h"
#include "../ai/group_profile.h"
#include "../util/quat_multiply.h"
#include "../fx/vec_length.h"
#include "../fx/fx_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "gdi_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "../ai/anim_record.h"
#include "../files/crt_f.h"
#include "../ai/unit_pick.h"
#include "../ai/entry_collect.h"
#include "../world/world_interp.h"
#include "../mission/objective_evaluate.h"
#include "../ai/ai_state_2.h"
#include "../ai/cache_clear.h"
#include "../ai/win_aux.h"
#include "../data/shots.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/units.h"
#include "audio_set_2.h"
#include "radio_expire.h"
#include "sound_play_3.h"
#include "../win/win_aux.h"

// FUNCTION: HGSIM 0x1001ee7c
void __cdecl Audio_SetOptionLive(int index, uint32_t value)
{
    int which = 0;      /* the original kept the address of a thunk to call: 0x100029eb, 0x10001dfc or 0x10003102 */
    uint32_t old;

    if (index < 0 || index >= 5)
        return;
    if (index != 2)
        Music_PauseCd();
    switch (index) {
    case 0:
        old = g_settings.soundVolume;
        g_settings.soundVolume = value;
        if (old != g_settings.soundVolume)
            which = 1;
        break;
    case 1:
        old = g_settings.voiceVolume;
        g_settings.voiceVolume = value;
        if (value != 0)
            g_settings.audioFlags = g_settings.audioFlags | 2;
        else
            g_settings.audioFlags = g_settings.audioFlags & ~2u;
        if (old != g_settings.voiceVolume)
            which = 2;
        break;
    case 2:
        old = g_settings.musicVolume;
        g_settings.musicVolume = value;
        /* 1.2's music volume option with its WAV map (1.2 0x1001550d), the Ogg files of platform/music.h and no
         * CD: music that is not playing starts (track 2 when none is set), paused music goes on. The new volume
         * is set whenever it changed; 1.2 sets it only while the CD is open, so its WAV music never followed the
         * option until the next start (a 1.2 bug, not kept). */
        if (old != g_settings.musicVolume) {
            which = 3;
            if (old == 0)
                Music_ReadTrack();
        }
        if (Music_IsPlaying() == 0) {
            if (g_music.cdTrack == -1)
                g_music.cdTrack = (int32_t)(u32a)(2);
            Music_ReadTrack();
        } else if (g_music.paused != 0) {
            Music_Resume();
        }
        break;
    case 3:
        old = g_settings.audioOption3;
        g_settings.audioOption3 = value;
        if (old != g_settings.audioOption3)
            which = 0;
        break;
    }
    switch (which) {
    case 1:
        Sound_PlayDamageAlarm();
        break;
    case 2:
        Radio_PlayVoice();
        break;
    case 3:
        Cd_SetVolume();
        break;
    }
}
