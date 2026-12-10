#include "../misc/fns.h"
#include "../data/collide.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "nav_set_2.h"

/* Accepts 0..4, returns 2 for anything else. */
// FUNCTION: HGSIM 0x10034855
int __cdecl Nav_SetMode(int value)
{
    if (value < 0 || value > 4)
        return 2;
    g_navMode = value;
    return 0;
}
