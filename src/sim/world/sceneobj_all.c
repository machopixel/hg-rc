#include "sceneobj_all.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x100b487e
int __cdecl SceneObj_AllUsed(void)
{
    int found = 0;
    int i;

    for (i = 0; i < ((int32_t)g_sceneObjs.fieldCount) && found == 0; i++) {
        if ((int8_t)(SOBJ_AT(i))->name[0] == 0)
            found = 1;
    }
    return found ? 0 : 1;
}

// FUNCTION: HGSIM 0x100b53bb
MdlPtr __cdecl SceneObj_Object(int index)
{
    MdlPtr result = 0;

    if (index < ((int32_t)g_sceneObjs.fieldCount) && index >= 0)
        result = (SOBJ_AT(index))->object;
    return result;
}
