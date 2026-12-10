#include "../gear/sound_play.h"
#include "mono_clear.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "mono_show.h"
#include "../world/cache_release.h"
#include "../hud/ai_choose.h"
#include "../data/debug.h"
#include "../data/settings.h"
#include "../data/tables9.h"
#include "../data/records10.h"
#include "sound_play.h"

// FUNCTION: HGSIM 0x1000e983
void __cdecl Sound_PlayNamed(const char *name, uint32_t a, uint32_t b, uint32_t c)
{
    int index = Sound_NameIndex(name);

    Sound_StartSlot(0, 0, (uint32_t)index, 0, a, g_settings.soundVolume, b, c, 0xffffffffu, 0x450, 0, 0);
}

// FUNCTION: HGSIM 0x1000eaeb
void __cdecl Sound_PlayAtPoint50(uint32_t a0, uint32_t a1, uint32_t a2, const char *a3, uint32_t a4, UnitPtr a5)
{
    Sound_PlayAtPoint(Float_OfBits(a0), Float_OfBits(a1), Float_OfBits(a2), a3, a4, 0x32, a5);
}

// FUNCTION: HGSIM 0x1000ec60
void __cdecl Sound_PlayNamedFlags(const char *name, uint32_t a, uint32_t b, int which, uint32_t flags)
{
    int index = Sound_NameIndex(name);

    Sound_StartSlot(0, 0, (uint32_t)index, 0, a, g_settings.soundVolume, b,
                      ((u32a *)(((uint8_t *)g_soundDistances) + ((uint32_t)which * 4u)))[0], 0xffffffffu, flags | 0x2000u, 0, 0);
}

// FUNCTION: HGSIM 0x1000ed52
void __cdecl Sound_PlayAtPoint50B(uint32_t a0, uint32_t a1, uint32_t a2, const char *a3, uint32_t a4, UnitPtr a5)
{
    Sound_PlayAtPoint50(a0, a1, a2, a3, a4, a5);
}
