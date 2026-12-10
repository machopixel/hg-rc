#include "audio_apply.h"
#include "music_resume.h"
#include "../ai/win_aux.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "../data/settings.h"
#include "../data/state9.h"
#include "../win/win_aux.h"


// FUNCTION: HGSIM 0x1001efbe
void __cdecl Audio_SetOption(int32_t which, uint32_t value)
{
    switch (which) {
    case 0:
        g_settings.soundVolume = value;
        SETREC->soundVolume = g_settings.soundVolume;
        return;
    case 1:
        g_settings.voiceVolume = value;
        SETREC->voiceVolume = g_settings.voiceVolume;
        if (value != 0)
            g_settings.audioFlags |= 2;
        else
            g_settings.audioFlags &= ~2u;
        return;
    case 2:
        g_settings.musicVolume = value;
        SETREC->musicVolume = g_settings.musicVolume;
        if (value != 0) {
            SETREC->audioFlags |= 8;
            SETREC->audioFlags |= 4;
            if (g_netActive == 0)
                Music_PauseCd();
        } else {
            SETREC->audioFlags &= ~8u;
            SETREC->audioFlags &= ~4u;
            Music_StopCd();
        }
        g_settings.audioFlags = SETREC->audioFlags;
        return;
    case 3:
        g_settings.audioOption3 = value;
        SETREC->audioOption3 = g_settings.audioOption3;
        return;
    case 4:
        if (value != 0)
            SETREC->audioFlags |= 2;
        else
            SETREC->audioFlags &= ~2u;
        g_settings.audioFlags = SETREC->audioFlags;
        return;
    default:
        return;
    }
}

// FUNCTION: HGSIM 0x1001f14f
void __cdecl Audio_ApplySavedOption(int32_t which)
{
    switch (which) {
    case 0:
        g_settings.soundVolume = SETREC->soundVolume;
        return;
    case 1:
        g_settings.voiceVolume = SETREC->voiceVolume;
        if (g_settings.voiceVolume != 0)
            g_settings.audioFlags |= 2;
        else
            g_settings.audioFlags &= ~2u;
        return;
    case 2:
        g_settings.musicVolume = SETREC->musicVolume;
        if (g_settings.musicVolume != 0) {
            g_settings.audioFlags |= 8;
            g_settings.audioFlags |= 4;
            Cd_SetVolume();
            if (g_netActive == 0)
                Music_PauseCd();
        } else {
            g_settings.audioFlags &= ~8u;
            g_settings.audioFlags &= ~4u;
            Music_StopCd();
        }
        return;
    case 3:
        g_settings.audioOption3 = SETREC->audioOption3;
        return;
    case 4:
        g_settings.audioFlags = SETREC->audioFlags;
        return;
    default:
        return;
    }
}
