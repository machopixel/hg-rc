#include "../misc/audio_set.h"
#include "../data/settings.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/access.h"
#include "../gear/gearstat_ratio.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../render/palette_set_3.h"
#include "audio_set.h"

/* value * 15 / 65536, rounded: shrd / adc of the original. */
static int32_t Scale15(int32_t value)
{
    int64_t p = (int64_t)value * 15;

    return (int32_t)((uint32_t)(p >> 16) + (uint32_t)((p >> 15) & 1));
}

// FUNCTION: HGSIM 0x100219c8
void __cdecl Audio_SetBrightness(int unused, int value)
{
    int32_t scaled = Scale15(value);

    (void)unused;
    if (scaled != g_volumeScaled) {
        g_volumeScaled = scaled;
        Palette_SetBrightness(scaled);
    }
}

// FUNCTION: HGSIM 0x10021a10
void __cdecl Audio_SetVolume(int unused, int value)
{
    (void)unused;
    g_volumeScaled = Scale15(value);
    g_volumeSaved = g_volumeScaled;
    SETREC->volume = g_volumeSaved;
    Palette_SetBrightness(g_volumeSaved);
}

// FUNCTION: HGSIM 0x10021a60
void __cdecl Audio_ApplyVolume(int unused)
{
    (void)unused;
    g_volumeScaled = (int32_t)(u32a)(((u32a)g_volumeSaved));
    Palette_SetBrightness(g_volumeSaved);
}
