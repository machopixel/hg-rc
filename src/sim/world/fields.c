#include "../debug/fns.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../misc/fns.h"
#include "../view/view.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "fields.h"

// FUNCTION: HGSIM 0x100b53f0
void __cdecl SceneObj_GetPosition(int index, uint32_t *a, uint32_t *b, uint32_t *c)
{
    MdlPtr block; SObjPtr entry; NodePtr object;

    if (index > ((int32_t)g_sceneObjs.fieldCount) || index < 0) {
        *c = 0;
        *b = 0;
        *a = 0;
        return;
    }
    entry = SOBJ_AT(index);
    block = entry->object;
    if (block != 0) {
        *a = block->bounds[0].world[0].u32;
        *b = block->bounds[0].world[1].u32;
        *c = block->bounds[0].world[2].u32;
        return;
    }
    object = entry->node;
    if (object != 0) {
        Node_GetPosition(NPTR(object), a, b, c);
        return;
    }
    *c = 0;
    *b = 0;
    *a = 0;
}
