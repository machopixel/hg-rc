#include "../misc/world_count.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../data/world.h"
#include "../data/screen9.h"
#include "world_count.h"

// FUNCTION: HGSIM 0x1008988f
void __cdecl World_CountSingle(void)
{
    MdlPtr node;

    if (g_world.gridOn != 0)
        return;
    for (node = g_world.single.chain; node != 0; node = node->chainNext) {
        g_world.countNodes = g_world.countNodes + 1;
        if (node->owner == 0 || (node->owner)->parent == 0)
            g_world.countEmpty = g_world.countEmpty + 1;
        else
            g_world.countFull = g_world.countFull + 1;
    }
}
