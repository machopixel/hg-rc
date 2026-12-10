#include "../view/obj_scene.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "obj_scene.h"

// FUNCTION: HGSIM 0x1009b516
uint32_t __cdecl Obj_SceneColour(const ModelPoly *obj, const void *arg, uint32_t fallback)
{
    const ViewLayout *world = g_viewModeLayouts[((u32a)g_gameMode)];
    const uint32_t *table;
    MdlPtr rec;
    uint32_t result, kind;
    int idx;

    if (world == 0 || obj == 0 || arg == 0)
        return 0;
    kind = obj->kind & 0xf000u;
    if (kind == 0x8000 || kind == 0x9000)
        return kind;
    table = world->settings;
    result = 0;
    if (g_renderOptions.palettePick != 0)
        result |= 0xf0;
    rec = obj->owner;
    switch (rec->flags2 & 0xf00u) {
    case 0x100:
        idx = Unit_SideOf(rec->level);
        return result | table[idx];
    case 0x200:
        idx = Target_SideOf(rec->level);
        return result | table[3 + idx];
    case 0x400:
        return result | table[6];
    case 0x800:
        return result | 1;
    default:
        break;
    }
    switch (rec->flags2 & 0xf0u) {
    case 0x10:
    case 0x20:
    case 0x60:
        result = fallback;
        break;
    case 0x40:
        result |= table[7];
        break;
    case 0x50:
        result |= table[8];
        break;
    case 0x80:
        result |= table[9];
        break;
    default:
        result |= 1;
        break;
    }
    return result;
}
