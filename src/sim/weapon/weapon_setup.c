#include "../ai/ai_state_2.h"
#include "../data/scenenode.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/target_node.h"
#include "../ai/target_step.h"
#include "../ai/ai_state.h"
#include "../hud/hud_draw_7.h"
#include "../ai/ai_check.h"
#include "../ai/ai_aim.h"
#include "../gear/sound_pan.h"
#include "../ai/image_load.h"
#include "../world/collide_segment.h"
#include "../misc/fns_1004.h"
#include "../fx/vec_length.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "../util/util.h"
#include "../ai/sight_has.h"
#include "../libm/hg_math.h"
#include "../hud/hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "../ai/target_check.h"
#include "../data/states.h"
#include "../data/weapons.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "../sound/sound_pan.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "weapon_muzzle.h"
#include "../util/vec_to.h"
#include "weapon_setup.h"

// FUNCTION: HGSIM 0x100c9572
double __cdecl Weapon_SetupAim(UnitPtr obj, int kind, int who)
{
    GearPtr block = obj->gearRec;
    WSlotPtr record = WSLOT_AT(block->slots, (uint32_t)block->selectedSlot.s32);
    const WeaponDef *type = Weapon_Get((int32_t)(record->weaponKind.s32));
    NodePtr aim;
    uint32_t ax, ay, az;
    uint32_t tx, ty, tz;
    float px, py, pz;
    float vx, vy, vz;
    float g;
    float height;
    float neg;
    float t;
    double root;
    float outA, outB, outC, outD;

    obj->at050 = block->mountNodes[record->at11c];
    if (obj == 0 || obj->at050 == 0)
        return (double)g_aimKZeroB;
    if (kind == 0x200) {
        ay = UNIT(who)->posY.u32;
    } else {
        aim = Target_OfCurrent();
        if (aim == 0)
            return (double)g_aimKZeroB;
        Node_GetPosition(NPTR(aim), &ax, &ay, &az);
    }
    Weapon_MuzzleSegment(obj, &px, &py, &pz, record);
    Vec_NormaliseTable(&px, &py, &pz);
    if (type->kind.i == 0x45)
        py = (float)((double)py + g_aimK0Point8);
    vx = (float)((double)type->speed.f * (double)px);
    vy = (float)((double)type->speed.f * (double)py);
    vz = (float)((double)type->speed.f * (double)pz);
    g = (float)(-(double)g_gravity * (double)type->gravity.i * (double)g_aimKHalf);
    Node_GetPosition(obj->at050, &tx, &ty, &tz);
    height = (float)((double)W8z_Float(ty) - (double)W8z_Float(ay));
    neg = (float)-(double)vy;
    root = W8Z_CALL_100fca04((double)vy * (double)vy - (double)g_aimKFour * (double)g * (double)height);
    t = (float)(((double)neg - root) / ((double)g_aimKTwo * (double)g));
    if ((W8z_Bits(t) & 0x80000000u) != 0) {
        neg = (float)-(double)vy;
        root = W8Z_CALL_100fca04((double)vy * (double)vy - (double)g_aimKFour * (double)g * (double)height);
        t = (float)((root + (double)neg) / ((double)g_aimKTwo * (double)g));
    }
    Vec_ToAngles((float)((double)vx * (double)t), (float)((double)vy * (double)t), (float)((double)vz * (double)t),
                 &outA, &outB, &outC, &outD);
    return (double)outB / (double)g_aimKHundred;
}
