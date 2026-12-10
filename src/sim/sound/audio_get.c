#include "../ai/audio_get.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "gdi_set.h"
#include "../data/settings.h"
#include "audio_get.h"

// FUNCTION: HGSIM 0x1001edd0
uint32_t __cdecl Audio_GetOption(int which)
{
    uint32_t result = 0;

    if (which < 0 || which >= 5)
        return 0;
    switch (which) {
    case 0:
        result = g_settings.soundVolume;
        break;
    case 1:
        result = g_settings.voiceVolume;
        break;
    case 2:
        result = g_settings.musicVolume;
        g_settings.audioFlags = g_settings.audioFlags | 8;
        break;
    case 3:
        result = g_settings.audioOption3;
        break;
    case 4:
        result = (g_settings.audioFlags & 2) != 0 ? 1 : 0;
        break;
    }
    return result;
}
