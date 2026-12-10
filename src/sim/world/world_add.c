#include "../misc/fns_100d.h"
#include "../data/views.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/menus10.h"
#include "../data/records10.h"
#include "world_add.h"

/* Adds the offset in 0x1017e6a8; the setter is World_SetOffset. */
// FUNCTION: HGSIM 0x100db770
int __cdecl World_AddOffset(int value)
{
    return (int)((uint32_t)value + g_stateOffset);
}

// FUNCTION: HGSIM 0x100db77e
void __cdecl World_SetOffset(int value)
{
    *((int32_t *)&g_stateOffset) = value;
}
