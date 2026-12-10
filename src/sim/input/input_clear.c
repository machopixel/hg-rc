#include "../world/light_free.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "input_clear.h"

// FUNCTION: HGSIM 0x10057f53
void __cdecl Input_ClearModifiers(void)
{
    int i;

    for (i = 0; i < 4; i++)
        (g_modifierKeys)[i] = 0;
}
