#include "../util/util.h"
#include "../data/sceneobject.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/groups.h"
#include "../data/weapons.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "node_index.h"

// FUNCTION: HGSIM 0x100b38c5
int __cdecl Node_IndexOfValue(int key)
{
    int result = -1;
    int i;

    if (key >= 0) {
        for (i = 0; i < g_nodeUsed; i++) {
            if ((int)((u32a *)g_nodeValueTable)[i] == key)
                result = (int)((u32a *)g_nodeIndexTable)[i];
        }
    }
    return result;
}

// FUNCTION: HGSIM 0x100b399c
void *__cdecl SceneObj_ObjectSlot(int index)
{
    return SOADDR(SOBJ_AT(index), object);
}
