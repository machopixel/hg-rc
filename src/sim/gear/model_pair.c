#include "../util/util.h"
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
#include "model_pair.h"

// FUNCTION: HGSIM 0x100b36d8
MdlPtr __cdecl Model_PairFind(uint32_t key)
{
    MdlPtr result = 0;
    int i;

    for (i = ((int32_t)g_modelPairs.next) - 1; i >= 0; i--) {
        if (g_modelPairs.table[i].key == key) {
            result = g_modelPairs.table[i].model;
            break;
        }
    }
    return result;
}

// FUNCTION: HGSIM 0x100b3839
int __cdecl Gear_DeferredKey(uint32_t key)
{
    int result = -1;
    int i;

    for (i = 0; i < ((int32_t)g_deferredCount); i++) {
        if (((u32a *)g_deferredIds)[i] == key)
            result = (int)((u32a *)g_deferredKeys)[i];
    }
    return result;
}
