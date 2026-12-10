#include "ai_state_2.h"
#include "../data/segment.h"
#include "../data/modelobject.h"
#include "../data/targetrecord.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "target_node.h"
#include "target_step.h"
#include "ai_state.h"
#include "../hud/hud_draw_7.h"
#include "ai_check.h"
#include "ai_aim.h"
#include "../gear/sound_pan.h"
#include "image_load.h"
#include "../world/collide_segment.h"
#include "../misc/fns_1004.h"
#include "../fx/vec_length.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "../util/util.h"
#include "sight_has.h"
#include "../libm/hg_math.h"
#include "../hud/hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "target_check.h"
#include "../data/states.h"
#include "../data/weapons.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "group_leader_3.h"
#include "../sound/sound_pan.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "../weapon/weapon_muzzle.h"
#include "../view/view_transform.h"
static const char g_readoutStrAFXHDSATB[12] = "AFXHDSAT";  /* AFXHDSAT (was 0x10151d40) */
static const float g_state90 = 90.0f;  /* (was 0x1012bbb8) */
static const float g_aimK20000 = 20000.0f;  /* (was 0x1012bc50) */

// FUNCTION: HGSIM 0x100cb4fb
int __cdecl Unit_ApplySelection(UnitPtr unit)
{
    int invalid = 1;
    int current = 0;
    uint32_t index;
    uint32_t kind;
    UnitPtr other;
    TargetRecord *target;
    NavPoint *nav;
    uint32_t bit;
    int i, picked;

    if (unit->number.u32 == g_playerSelf)
        current = 1;
    index = unit->selection.u32 & 0xff;
    kind = unit->selection.u32 & 0xf00;
    switch (kind) {
    case 0x200:
        picked = Target_CheckUnit(unit->number.s32, (int)index, 0);
        /* the values this call left where 0x1000aa9e reads them */
        if (g_w24TargetSet != 0) {
            g_w24AimDz = g_w24TargetDy;
            g_w24AimDy = g_w24TargetAngle;
        }
        if (picked >= 0) {
            other = PTRTAB(index);
            if (Unit_SideOf(other->number.s32) != Unit_SideOf(unit->number.s32)) {
                for (i = 0; i < 3; i++) {
                    if ((int32_t)other->at20c[i] == -1) {
                        other->at20c[i] = unit->number.u32;
                        break;
                    }
                }
            }
            invalid = 0;
        }
        break;
    case 0x400:
        if (Target_CheckObject(unit->number.s32, (int)index, 0) >= 0)
            invalid = 0;
        break;
    case 0x100:
        if (Nav_Check(unit->number.s32, (int)index, 0) >= 0) {
            invalid = 0;
            nav = &g_nav.points[index];
            if (!(unit->targetRange.f32 >= nav->radius) && unit->gearRec->turretMode.s32 != 1 &&
                unit->number.u32 == g_playerSelf) {
                if (((int16_t)nav->flags & 0x20) == 0) {
                    nav->flags = (uint16_t)(nav->flags | 0x20u);
                    nav->sides = (uint16_t)(nav->sides | (uint16_t)(1u << (unit->group.u32 & 31u)));
                    Sound_PlayNamedSlot((const char *)(g_readoutStrAFXHDSATB), 0xfffff63cu, 0, 5, 0x50);
                }
                Target_Step(unit, 1, 0);
            }
        }
        break;
    }
    if (invalid) {
        unit->selection.u32 |= 0x1000;
        return 0;
    }
    if (current)
        g_readout.mode = 0;
    if (kind == 0x200) {
        other = PTRTAB(index);
        bit = 1u << (unit->group.u32 & 31u);
        if (((uint32_t)(int32_t)(int16_t)(other->flags.u32 >> 16) & bit) == 0) {
            if ((double)g_aimK20000 + (double)other->gearRec->radius.f32 > (double)unit->targetRange.f32) {
                if (current)
                    g_readout.mode = 1;
                other->flags.u16 = (uint16_t)(other->flags.u16 | 0x20u);
                other->flags.u32 = (other->flags.u32 & 0xffffu) | ((uint32_t)(uint16_t)((uint16_t)(other->flags.u32 >> 16) | (uint16_t)bit) << 16);
            }
        } else if (current) {
            g_readout.mode = 3;
        }
    } else if (kind == 0x400) {
        target = TGT_AT(index);
        bit = 1u << (unit->group.u32 & 31u);
        if (((uint32_t)(int32_t)(int16_t)target->groupBits & bit) == 0) {
            if ((double)(int32_t)target->at014 + (double)g_aimK20000 > (double)unit->targetRange.f32) {
                if (current)
                    g_readout.mode = 1;
                target->flags.u16 = (uint16_t)(target->flags.u16 | 0x20u);
                target->groupBits = (uint16_t)(target->groupBits | (uint16_t)bit);
            }
        } else if (current) {
            g_readout.mode = 3;
        }
    }
    return 1;
}

// FUNCTION: HGSIM 0x100cbaf8
void __cdecl Target_TakePending(void)
{
    uint32_t choice = 0xffffffffu;
    int wasSet = 0;
    UnitPtr unit = PTRTAB(g_playerSelf);
    uint32_t old = unit->selection.u32;
    MdlPtr record;

    if (unit->gearRec->turretMode.s32 == 1)
        wasSet = 1;
    record = g_lookObject;
    if (record != 0) {
        if ((record->flags2 & 0x100) != 0) {
            if (Target_CheckUnit(((int32_t)g_playerSelf),
                                  record->level, 0) >= 0)
                choice = record->level | 0x200u;
        } else if ((record->flags2 & 0x200) != 0) {
            if (Target_CheckObject(((int32_t)g_playerSelf), record->level, 0) >= 0)
                choice = record->level | 0x400u;
        }
        if (choice != 0xffffffffu && choice != unit->selection.u32) {
            unit->selection.u32 = choice;
            if ((unit->navSelection.u32 & 0x100) == 0 && unit->gearRec->turretMode.u32 != 0)
                unit->control->at046 = 1;
            if (Unit_ApplySelection((void *)(uintptr_t)unit) == 0) {
                unit->selection.u32 = old;
                if (wasSet) {
                    unit->control->at046 = 0;
                    unit->gearRec->turretMode.u32 = 1;
                }
            }
        }
    }
    g_targetsLocked = 1;
}

// FUNCTION: HGSIM 0x100c398d
void __cdecl Ai_AimWeapon(WSlotPtr rec, GearPtr pp)
{
    uint32_t sel = 0;
    UnitPtr target = 0;
    UnitPtr unit = pp->unit;
    uint32_t kind;
    uint32_t index;
    float outA, outB;
    float x, y, z;
    float limitA, limitB;
    float angleA, angleB;
    float key;
    int16_t dir;
    int16_t side;
    int16_t i;
    Segment seg;
    MdlPtr hit;

    if (((unit->at26c >> 2) & 1u) == 0 || Rand_Mod(3) == 0)
        return;
    if ((Weapon_Get((int32_t)(rec->weaponKind.s32))->flags86.u & 1u) == 0)
        return;
    unit = pp->unit;
    if (unit->driver.u32 == 2 || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf))
        sel = unit->selection.u32;
    else if ((unit->partnerKey.u16 & 0x200) != 0)
        sel = unit->partnerKey.u16;
    else
        sel = unit->selection.u32;
    kind = sel & 0xf00;
    index = sel & 0xff;
    if (index == 0 || kind != 0x200 || UNIT(index)->aiNext.s32 == 4)
        return;
    if (unit->driver.u32 == 2 || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf))
        target = PTRTAB(index);
    if (target == 0 && Hud_ProjectRay(pp, (int32_t *)(&outA), (int32_t *)(&outB)) != 0) {
        x = (PTRTAB(index))->posX.f32;
        y = (PTRTAB(index))->posY.f32;
        z = (PTRTAB(index))->posZ.f32;
        if (View_TransformPoint(&x, &y, &z) != 0) {
            limitA = W8z_Float(0x40400000);
            limitB = W8z_Float(0x41700000);
            angleA = W8Z_CALL_100fcb30((double)pp->ramp14.value.f32 + (double)(pp->unit)->at0ec, 360.0);
            angleB = W8Z_CALL_100fcb30((double)Unit_HeadingError(pp->unit), 360.0);
            if (!(angleA >= limitA) && !(-(double)limitA >= (double)angleA) && !(angleB >= limitB) &&
                !(-(double)limitB >= (double)angleB))
                target = PTRTAB(index);
        }
    }
    if (target == 0)
        return;
    if (Ai_ClimbAllowed((void *)(uintptr_t)target, 0x41) == 0)
        return;
    if (Rand_Mod(3) != 0) {
        key = Unit_BearingTo((void *)(uintptr_t)target, (pp->unit)->number.s16);
        dir = (int16_t)W8z_Ftol((double)key / (double)g_state90);
        side = Rand_Mod(2) != 0 ? -1 : 1;
        dir = (int16_t)(uint16_t)((uint32_t)(((int32_t)dir + 1) % 4) << 2);
        for (i = 0; i < 2; i++) {
            Unit_ProbeSegment(target, &seg, side, dir, W8z_Float(0x459c4000), 0);
            if (Collide_SegmentCells(&seg, &hit, target->number.s32) == 0) {
                target->aiNext.u32 = 0xb;
                target->orderStep.u32 = (uint32_t)(int32_t)dir;
                break;
            }
            side = (int16_t)-side;
        }
    }
    if (target->aiNext.s32 == -1 && ((target->at26c >> 1) & 1u) != 0)
        target->aiNext.u32 = 4;
}
