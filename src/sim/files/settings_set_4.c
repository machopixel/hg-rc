#include "../weapon/cd_drive.h"
#include "../data/settings.h"
#include "../misc/fns.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../world/node_set_3.h"
#include "../data/effects.h"
#include "../data/world.h"
#include "../data/state9.h"
#include "../core/options_is.h"
#include "settings_set_4.h"
#include "settings_set_7.h"

// FUNCTION: HGSIM 0x100988fc
void __cdecl Settings_SetTextures(uint32_t unused, uint32_t value)
{
    (void)unused;
    Options_SetBits(0x100, (int)value);
    Options_SetBits(0x200, (int)value);
    Options_SetBits(0x800, (int)value);
    Settings_SetFollower(value);
    g_detailWord = value;
    SETREC->textures = value;
    SETREC->terrainTextures = value;
}
