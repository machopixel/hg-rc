#include "../misc/fns.h"
#include "../data/collide.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "sound_set3d.h"

// FUNCTION: HGSIM 0x1003a52b
void __cdecl Sound_Set3d(uint32_t value)
{
    g_soundState->sound3d = value;
}
