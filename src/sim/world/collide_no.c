#include "../misc/fns.h"
#include "../data/collide.h"
#include "../data/debug.h"
#include "../data/view9.h"
#include "collide_no.h"

// FUNCTION: HGSIM 0x1003217c
void __cdecl Collide_NoModelBox(void)
{
    g_collide.noModelBox = 1;
}
