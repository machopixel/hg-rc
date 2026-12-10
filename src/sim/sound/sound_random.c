#include "../ai/fns.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "sound_random.h"

// FUNCTION: HGSIM 0x1000edce
uint32_t __cdecl Sound_RandomDistance(void)
{
    return ((u32a *)g_soundDistances)[Rand_Mod(10)];
}
