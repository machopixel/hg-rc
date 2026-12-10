#include "../ai/array_clear.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "sceneobj_value2c.h"

// FUNCTION: HGSIM 0x100b5386
NodePtr __cdecl SceneObj_Value2c(int i)
{
    NodePtr r = 0;

    if (i < ((int32_t)g_sceneObjs.fieldCount) && i >= 0)
        r = (SOBJ_AT(i))->node;
    return r;
}

