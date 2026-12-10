#include "sceneobj_hide.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../hud/cache_load.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "sceneobj_link_2.h"

// FUNCTION: HGSIM 0x100b4342
void __cdecl SceneObj_Hide(int a, int b, int c)
{
    SObjPtr entry;
    SObjPtr other;

    if (a < 0 || a >= ((int32_t)g_sceneObjs.fieldCount))
        return;
    entry = SOBJ_AT(a);
    entry->flags |= 0x400;
    entry->at01c |= 0x200;
    entry->at020 = (int16_t)b;
    entry->recordIndex.s32 = (int16_t)c;
    if (b > -1) {
        other = SOBJ_AT(b);
        other->flags |= 0x800;
        SceneObj_PropagateHidden();
    }
}
