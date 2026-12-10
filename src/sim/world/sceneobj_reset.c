#include "sceneobj_reset.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100b4073
void __cdecl SceneObj_Reset(int32_t i)
{
    SObjPtr rec = SOBJ_AT(i);

    rec->name[0] = 0;
    rec->value = 0xffffffffu;
    rec->parentIndex.u32 = 0xffffffffu;
    rec->flags = 0;
    rec->at01c = 0;
    rec->at020 = 0xffffffffu;
    rec->recordIndex.u32 = 0xffffffffu;
    rec->object = 0;
    rec->node = 0;
    rec->at038.u32 = 0x3f800000u;
    rec->at034.u32 = 0x3f800000u;
    rec->at030.u32 = 0x3f800000u;
    rec->at044 = 0;
    rec->at040.u32 = 0;
    rec->at03c = 0;
    rec->at050.u32 = 0;
    rec->at04c.u32 = 0;
    rec->at048.u32 = 0;
    rec->at084 = 0;
}

// FUNCTION: HGSIM 0x100b4149
void __cdecl SceneObj_ResetAll(void)
{
    int32_t i;

    for (i = 0; i < 0x402; i++)
        SceneObj_Reset(i);
    g_sceneObjs.fieldCount = 0;
    g_sceneObjs.recordsReady = 1;
}

// FUNCTION: HGSIM 0x100b391c
int32_t __cdecl SceneObj_Add(uint32_t value)
{
    int32_t index = -1;

    if (g_sceneObjs.recordsReady == 0)
        SceneObj_ResetAll();
    if (((int32_t)g_sceneObjs.fieldCount) < 0x402 && g_nodeUsed < ((int32_t)g_deferredMax)) {
        index = ((int32_t)g_sceneObjs.fieldCount);
        ((u32a *)g_nodeIndexTable)[((u32a)g_nodeUsed)] = (uint32_t)index;
        ((u32a *)g_nodeValueTable)[((u32a)g_nodeUsed)] = value;
        g_sceneObjs.fieldCount = g_sceneObjs.fieldCount + 1;
        g_nodeUsed = (int32_t)(u32a)(((u32a)g_nodeUsed) + 1);
    }
    return index;
}
