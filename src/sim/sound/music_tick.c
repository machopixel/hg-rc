#include "../ai/menu_set.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/hudobj_fill.h"
#include "../util/util.h"
#include "../util/access.h"
#include "gdi_set.h"
#include "../../platform/music.h"
#include "../ai/unit_pick.h"
#include "../debug/unit_handle.h"
#include "../ai/gear_apply.h"
#include "../data/readout.h"
#include "../data/settings.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "music_tick.h"

// FUNCTION: HGSIM 0x1001f3ac
void __cdecl Music_TickRepeat(void)
{
    g_music.pulseTime = (int32_t)(u32a)((u32a)g_music.pulseTime + (g_frameTime));
    if (g_music.pulseTime < 0x16a)
        return;
    g_music.pulseTime = (int32_t)(u32a)(0);
    if (g_music.paused != 0)
        return;
    /* 1.2's WAV music poll (1.2 0x10015fbd) with platform/music.h: a track that has finished (8 s after its end,
     * music.c) starts again */
    if (g_music.cdTrack == -1 || (g_settings.audioFlags & 8) == 0)
        return;
    if (Music_IsPlaying() == 0)
        Music_Play(g_music.cdTrack);
}
