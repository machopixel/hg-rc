#include "../ai/ai_find.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "model_get.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "sceneobj_delete.h"

// FUNCTION: HGSIM 0x100b534b
void __cdecl SceneObj_DeleteObject(int index)
{
    SObjPtr entry = SOBJ_AT(index);

    if (entry->object != 0) {
        Obj_Delete(entry->object);
        entry->object = 0;
    }
}
