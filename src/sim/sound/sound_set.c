#include "../ai/ai_pick.h"
#include "mono_clear.h"
#include "../ai/fns.h"
#include "../util/access.h"
#include "mono_show.h"
#include "../world/collide_segment.h"
#include "sdl_sound.h"
#include "../hud/gfx_draw.h"
#include "../data/debug.h"
#include "../data/hud.h"
#include "../data/settings.h"
#include "../data/screen9.h"
#include "sound_random.h"
#include "sound_set.h"

// FUNCTION: HGSIM 0x1000e9c9
void __cdecl Sound_SetByName(const char *name, uint32_t value)
{
    int index;
    uint32_t i;

    if (g_soundState == 0)
        return;
    index = Sound_NameIndex(name);
    for (i = 0; i < g_soundState->count; i++) {
        if (g_soundState->id[i] == index)
            SndSdl_10039708((AudioVoice *)(g_soundState->voice[i].voice), value);
    }
}

// FUNCTION: HGSIM 0x1000ea40
int __cdecl Sound_StartNamed(uint32_t a, uint32_t b, const char *name, uint32_t c, uint32_t d, uint32_t e, UnitPtr f)
{
    int index = Sound_NameIndex(name);
    uint32_t pick;

    if (g_soundState == 0)
        return 0;
    if (g_soundState->sound3d != 0) {
        pick = Sound_RandomDistance();
        return Sound_StartSlot(a, b, (uint32_t)index, 0, c, g_settings.soundVolume, d, pick, 0xffffffffu, e & 0xffff, 2, f);
    }
    pick = Sound_RandomDistance();
    return Sound_StartSlot(a, b, (uint32_t)index, 0, c, g_settings.soundVolume, d, pick, 0xffffffffu, e & 0xffff, 0, 0);
}
