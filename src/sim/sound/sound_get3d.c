#include "../data/modelentry.h"
#include "../util/access.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "sound_get3d.h"

// FUNCTION: HGSIM 0x1003a53b
uint32_t __cdecl Sound_Get3d(void)
{
    return g_soundState->sound3d;
}
