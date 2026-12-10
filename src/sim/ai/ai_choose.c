#include "../hud/ai_choose.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "../debug/fns.h"
#include "../world/sceneobj_reset.h"
#include "ai_find.h"
#include "../files/array_binary.h"
#include "../files/ai_partner.h"
#include "ai_pending.h"
#include "../world/sceneobj_frame.h"
#include "../util/access.h"
#include "clock_aux.h"
#include "../view/view.h"
#include "audio_mission.h"
#include "../hud/hudobj_set_2.h"
#include "game_shutdown.h"
#include "input_close.h"
#include "../menu/rect_scale.h"
#include "ai_check.h"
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
#include "ai_choose.h"
#include "ai_partner.h"
#include "ai_random_2.h"
#include "target_flags.h"


// FUNCTION: HGSIM 0x100beced
AiOrderKey __cdecl Ai_ChooseOrderFromPartner(UnitPtr obj)
{
    GearPtr partner = obj->gearRec;
    uint32_t kind;
    const struct OrderTable *target;
    int r;

    if (obj->kind.u32 != 1)
        return -1;
    if (partner->atbdb.u32 == 5)
        return -1;
    r = Unit_HasNearEntries(obj);
    if (r == 1) {
        target = &g_objectKindTarget;
        if (obj->at27c != target) {
            obj->at27c = target;
            obj->aiOrder.u16 = 0xffff;
            obj->at1fa.u16 = 0xffff;
        }
        return -1;
    }
    if (r != 0)
        return -1;
    kind = obj->kind.u32;
    if (obj->at27c == &g_kindPairs[kind])
        return -1;
    obj->at27c = &g_kindPairs[obj->kind.u32];
    if (obj->at1fa.s16 != -1)
        return -1;
    if ((obj->partnerKey.u16 & 0x200) == 0)
        return 0;
    r = Unit_IsVehicleKind((int32_t)(PTRTAB(obj->partnerKey.u16 & 0xff))->kind.u32);
    return r != 0 ? 2 : 1;
}

// FUNCTION: HGSIM 0x100bf186
int __cdecl Ai_ChooseOrder(UnitPtr obj)
{
    int16_t v = Ai_ChooseOrderFromPartner(obj);

    if (v != -1)
        return v;
    for (;;) {
        Unit_SetTargetKey(obj, obj->orderKey.s16);
        v = Ai_PendingOrder(obj);
        if (v != -1)
            break;
        v = Ai_PartnerOrder(obj);
        if (v != -1)
            break;
        v = Ai_PartnerKey(obj);
        if (v != -1)
            break;
        v = Ai_OrderKey(obj);
        if (v != -1)
            break;
    }
    return v;
}
