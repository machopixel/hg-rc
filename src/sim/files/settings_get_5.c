#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "settings_get_5.h"
#include "../sound/sound_get3d.h"

// FUNCTION: HGSIM 0x100b3520
uint32_t __cdecl Settings_GetSound3d(uint32_t unused)
{
    (void)unused;
    return Sound_Get3d();
}
