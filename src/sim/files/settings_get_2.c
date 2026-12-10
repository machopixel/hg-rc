#include "settings_get_3.h"
#include "../data/settings.h"
#include "../misc/fns.h"
#include "../util/access.h"
#include "../world/node_set_3.h"
#include "../view/detail.h"
#include "../data/world.h"
#include "../data/state9.h"
#include "../core/options_is.h"
#include "settings_set_7.h"

// FUNCTION: HGSIM 0x10098811
int __cdecl Settings_GetParticles(int unused)
{
    (void)unused;
    return View_SetParticles(-1);    /* 1.0 returns its answer (it was dropped) */
}

// FUNCTION: HGSIM 0x100989a1
void __cdecl Settings_SetTerrainTextures(int unused, int value)
{
    (void)unused;
    Options_SetBits(0x800, value);
    Settings_SetFollower(value);
    g_detailWord = (uint32_t)value;
    SETREC->terrainTextures = (uint32_t)value;
}
