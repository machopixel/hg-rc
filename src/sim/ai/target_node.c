#include "target_node.h"
#include "../data/targetrecord.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "array_clear.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../world/sceneobj_value2c.h"

// FUNCTION: HGSIM 0x100c275b
void __cdecl Unit_SetNextTick(UnitPtr obj)
{
    GearPtr other = obj->gearRec;

    if (obj->number.s32 == ((s32a)g_playerSelf)) {
        obj->at25a.u32 = g_simTime + 10;
    } else if (obj->kind.s32 == 1) {
        if (obj->at27c == &g_objectKindTarget) {
            obj->at25a.u32 = g_simTime + 10;
        } else if ((other->flags & 1) != 0) {
            obj->at25a.u32 = g_simTime + 10;
        } else {
            obj->at25a.u32 = g_simTime + (obj->at24a != 0 ? 10 : 0x5a);
        }
    } else if (obj->kind.s32 == 0xa) {
        obj->at25a.u32 = g_simTime + 0x14;
    } else {
        obj->at25a.u32 = g_simTime + (obj->at24a != 0 ? 10 : 0x5a);
    }
}

// FUNCTION: HGSIM 0x100c38fe
MdlPtr __cdecl Target_NodeOfKey(uint16_t w)
{
    NodePtr obj = 0;
    uint32_t sel = w & 0xf00;
    uint32_t idx = w & 0xff;

    if (sel == 0x200)
        obj = UNIT(idx)->node;
    else if (sel == 0x400)
        obj = SceneObj_Value2c((int)TGT_AT(idx)->object.u32);
    return obj != 0 ? obj->object : 0;
}

// FUNCTION: HGSIM 0x100cba68
NodePtr __cdecl Target_OfCurrent(void)
{
    NodePtr obj = 0;
    UnitPtr cur = PTRTAB(g_playerSelf);
    uint32_t sel = cur->selection.u32 & 0xf00;
    uint32_t idx = cur->selection.u32 & 0xff;

    if (sel == 0x200)
        obj = UNIT(idx)->node;
    else if (sel == 0x400)
        obj = SceneObj_Value2c((int)TGT_AT(idx)->object.u32);
    return obj;
}
