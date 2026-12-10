#include "../hud/ai_choose.h"
#include "../data/ptrarray.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "../debug/fns.h"
#include "../world/sceneobj_reset.h"
#include "../ai/ai_find.h"
#include "../files/array_binary.h"
#include "../files/ai_partner.h"
#include "../ai/ai_pending.h"
#include "../world/sceneobj_frame.h"
#include "access.h"
#include "../ai/clock_aux.h"
#include "../view/view.h"
#include "../ai/audio_mission.h"
#include "../hud/hudobj_set_2.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../menu/rect_scale.h"
#include "../ai/ai_check.h"
#include "../files/node_set.h"
#include "../world/str_compare.h"
#include "../crt/crt_get_2.h"
#include "../files/cache_compare.h"
#include "../world/keyboard_flush.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100bd69c
void __cdecl Array_Free(PtrArray *obj, void(__cdecl *fn)(void *))
{
    int i;

    if (obj == 0)
        return;
    for (i = 0; i < obj->count; i++) {
        if (PARR_ITEM(obj, i) != 0) {
            if (fn != 0)
                fn(PARR_ITEM(obj, i));
            else
                Heap_FreeBlock(PARR_ITEM(obj, i));
        }
    }
    if (obj->items != 0)
        Heap_FreeBlock(obj->items);
    Heap_FreeBlock((void *)obj);
}
