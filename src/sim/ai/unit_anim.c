#include "../data/unitactions.h"
#include "unit_anim.h"
#include "../data/unitparts.h"
#include "unit_can.h"
#include "hudobj_fill.h"
#include "audio_mission.h"
#include "../sound/music_resume.h"
#include "radio_expire.h"
#include "../render/model_get.h"
#include "../world/model_get.h"
#include "../debug/mono_clear.h"
#include "../misc/fns_1004.h"
#include "group_profile.h"
#include "../util/quat_multiply.h"
#include "../fx/vec_length.h"
#include "../fx/fx_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../sound/gdi_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "anim_record.h"
#include "../files/crt_f.h"
#include "unit_pick.h"
#include "entry_collect.h"
#include "../world/world_interp.h"
#include "../mission/objective_evaluate.h"
#include "ai_state_2.h"
#include "cache_clear.h"
#include "win_aux.h"
#include "../data/shots.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/units.h"
#include "group_leader_3.h"
#include "../crt/str_compare.h"
#include "../util/vec_length.h"

// FUNCTION: HGSIM 0x1001150d
void __cdecl Unit_ResetAi(UnitPtr obj)
{
    int i;

    Unit_EndAction(obj);
    obj->orderKey.u16 = 0;
    obj->partnerKey.u16 = 0;
    obj->orderFlags.u32 = 0;
    if (obj->driver.u32 == 2 || (obj->driver.u32 == 3 && obj->owner.u32 == g_playerSelf))
        obj->orderState.u16 = 0xc;
    else
        obj->orderState.u16 = 0;
    for (i = 0; i < 3; i++)
        Unit_SetActionSet(obj, (int16_t)i, -1, 0);
    ACTION_LIST(obj)[0] = 0;
    obj->at198 = 0;
    obj->at1a0.u16 = 0;
    obj->fireTime.u32 = 0;
    obj->at1c6 = 0;
    for (i = 0; i < 3; i++)
        obj->at20c[i] = 0xffffffffu;
    obj->at208.u32 = 0;
    obj->at228 = 0;
    obj->at224.u32 = 0;
    obj->at220 = 0;
    obj->orderValue.u32 = 0;
    obj->orderStep.u32 = 0;
    Nav_Release(obj);
    Unit_RebuildActions(obj);
}

// FUNCTION: HGSIM 0x10015018
// FUNCTION: HGSIM12 0x1000e1a8
int16_t __cdecl Unit_SelectTarget(UnitPtr obj, int16_t sel, int16_t key)
{
    int16_t result = -1;
    uint32_t group = obj->number.u32;

    if ((sel & 0x6000) == 0) {
        if ((sel & 0xfff) != (key & 0xfff))
            return sel;
        return -1;
    }
    if (key != -1) {
        if (sel & 0x2000)
            return -1;
        key = (int16_t)(key & 0xff);
    }
    if (sel & 0x200) {
        if (sel & 0x4000) {
            if (sel == 0x4201) {
                for (;;) {
                    key = (int16_t)(key + 1);
                    if (key >= g_unitCount)
                        break;
                    if (Unit_SameSide(key, (int)group) == 0 && Unit_SideOf(key) != 2) {
                        result = key;
                        break;
                    }
                }
            } else if (sel == 0x4200) {
                for (;;) {
                    key = (int16_t)(key + 1);
                    if (key >= g_unitCount)
                        break;
                    if ((uint32_t)Group_Leader((int)(PTRTAB(key))->group.u32) == g_playerSelf
                        /* 1.2 (0x1000e1a8): in a network game ([0x1015ec58]; 1.2 also tests its [0x1012d4e8], which
                           nothing sets) a unit whose state Unit_SideOf is 0 is taken too (1.0 tested [0x1015d110],
                           which nothing sets) */
                        || (g_netActive != 0 && Unit_SideOf(key) == 0)) {
                        result = key;
                        break;
                    }
                }
            }
        } else if (sel == 0x2200) {
            result = (int16_t)*((u16a *)&g_playerSelf);
        } else if (sel == 0x2201) {
            result = (int16_t)Group_Leader((int)obj->group.u32);
        } else if (sel == 0x2202) {
            result = obj->number.s16;
        }
    } else if ((sel & 0x400) == 0 && (sel & 0x100) != 0) {
        if (sel == 0x2100)
            result = (int16_t)Mission_SideWord(obj->group.u32);
        else if (sel == 0x2101)
            result = obj->navMark.s16;
    }
    if (result != -1 && (result & 0xf00) == 0)
        result = (int16_t)(result | (sel & 0xf00));
    return result;
}

// FUNCTION: HGSIM 0x10015f5b
int16_t __cdecl Ai_PickNearEntry(UnitPtr a, UnitPtr obj)
{
    u32a *found = 0;
    int i, best_index;
    uint32_t best;
    uint8_t saved[0x28];

    if (Entry_CollectNear(Float_OfBits(obj->posX.u32), Float_OfBits(obj->posY.u32), Float_OfBits(obj->posZ.u32), Float_OfBits(0x46ea6000u), &found) == 0 || found == 0)
        return 0x1000;
    if ((obj->orderState.s16 == 3 || obj->orderState.s16 == 2) && (obj->partnerKey.u16 & 0x200) != 0)
        return obj->partnerKey.s16;
    if (a->selection.u32 != 0xffffffffu && (a->selection.u32 & 0x200) != 0 && Unit_SideOf((int)(a->selection.u32 & 0xff)) != 0)
        return a->selection.s16;
    best_index = 0;
    best = 0x7f7fc99eu;         /* 3.4e38 */
    Mem_Move(saved, UADDR(obj, targetRange), UNIT_TARGET_BYTES);
    for (i = 0; i < g_unitCount; i++) {
        if (Unit_SideOf(i) != 0) {
            Unit_SetTargetKey(obj, (short)(i | 0x200));
            if (!(obj->targetRange2.f32 >= Float_OfBits(best))) {
                best_index = i;
                best = obj->targetRange2.u32;
            }
        }
    }
    Mem_Move(UADDR(obj, targetRange), saved, UNIT_TARGET_BYTES);
    return (int16_t)(best_index | 0x200);
}

// FUNCTION: HGSIM 0x100178f4
void __cdecl Unit_AnimTick(UnitPtr obj)
{
    uint32_t period = W7L_FABS_1001(obj->control->at008.f32) >= g_unitKTiny ? 0x20 : 0x40;
    uint32_t step;

    if (obj->kind.u32 != 1)
        return;
    if (obj->orderTime.s32 > (int32_t)(g_simTime + period))
        obj->orderTime.u32 = g_simTime + period;
    if (obj->orderTime.s32 > ((s32a)g_simTime))
        return;
    step = obj->orderStep.u32 != 0 ? 0x40a00000u : 0xc0a00000u;   /* 5.0 or -5.0 */
    obj->control->at004.f32 = (float)((double)obj->control->at004.f32 + Float_OfBits(step));
    if (W7L_FABS_1001(obj->control->at004.f32) > g_unitK45)
        obj->orderStep.u32 = obj->orderStep.u32 == 0;
    obj->orderTime.u32 = g_simTime + period;
}
