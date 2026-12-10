#include "../render/node_set.h"
#include "../data/scenenode.h"
#include "../ai/unit_can.h"
#include "access.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "table_reset.h"
#include "table_reset_2.h"

// FUNCTION: HGSIM 0x100a774e
int __cdecl Table_ResetSetsCall(void)
{
    return Table_ResetSets();
}
