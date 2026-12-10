#include "../hud/ai_choose.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "../debug/fns.h"
#include "sceneobj_reset.h"
#include "../ai/ai_find.h"
#include "../files/array_binary.h"
#include "../files/ai_partner.h"
#include "../ai/ai_pending.h"
#include "sceneobj_frame.h"
#include "../util/access.h"
#include "../ai/clock_aux.h"
#include "../view/view.h"
#include "../ai/audio_mission.h"
#include "../hud/hudobj_set_2.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../menu/rect_scale.h"
#include "../ai/ai_check.h"
#include "../files/node_set.h"
#include "str_compare.h"
#include "../crt/crt_get_2.h"
#include "../files/cache_compare.h"
#include "keyboard_flush.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../ai/target_reset.h"
#include "sceneobj_activate.h"

// FUNCTION: HGSIM 0x100b5ad7
int __cdecl SceneObj_Activate(uint32_t id)
{
    int i;

    for (i = 0; i < ((int32_t)g_sceneObjs.fieldCount); i++) {
        if ((SOBJ_AT(i))->parentIndex.u32 == id)
            SceneObj_Activate((uint32_t)i);
    }
    if (id < 0x402) {
        SObjPtr rec = SOBJ_AT(id);

        if (rec->recordIndex.u32 < 0xfe)
            Target_Reset((int)rec->recordIndex.u32);
        SceneObj_Reset((int32_t)id);
        return 1;
    }
    return 0;
}
