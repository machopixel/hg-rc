#include "settings_get.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "../render/light_set.h"
#include "../view/detail.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x10098849
int __cdecl Settings_GetLights(int unused)
{
    (void)unused;
    return View_SetLights(-1);
}

// FUNCTION: HGSIM 0x1009885e
int __cdecl Settings_SetLights(int unused, int b)
{
    (void)unused;
    View_SetLights(b);
    SETREC->lights = (uint32_t)b;
    return b;
}
