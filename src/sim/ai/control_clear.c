#include "../render/archive_item.h"
#include "../data/modelobject.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../gear/camera_set.h"
#include "../world/node_clear.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../gear/model_set.h"
#include "../debug/model_add.h"
#include "../gear/model_new.h"
#include "cache_clear.h"
#include "../world/obj_height.h"
#include "../world/collide_segment.h"
#include "../view/camera_ground.h"
#include "../weapon/gear_explode.h"
#include "../gear/gear_defs.h"
#include "../world/slot_delete.h"
#include "unit_pick.h"
#include "../weapon/blast_damage.h"
#include "../hud/pane_draw.h"
#include "ai_state_2.h"
#include "../weapon/weapon_fire.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "control_clear.h"
#include "../gear/gear_explode.h"
#include "../hud/cockpit_update_2.h"
#include "../misc/misc_stubs.h"
#include "../world/node_move.h"
#include "../util/ramp_start.h"
static const float g_renderMinus180 = -180.0f;  /* (was 0x1012ba94) */
static const float g_render360E = 360.0f;  /* (was 0x1012ba8c) */
static const float g_render180B = 180.0f;  /* (was 0x1012ba90) */

/*
 * Floating point as in world/bits_of.h: double intermediates (the x87 runs with a 53-bit mantissa), float where the
 * original stores a float.
 */

/* The block a control record (+0) points at, read again at every use as the original does. */
#define BODY(ctl) (ctl)->unit
#define BODY_STATE(ctl) (BODY(ctl))->control

// FUNCTION: HGSIM 0x100a89f0
void __cdecl Control_Clear(UnitPtr obj)
{
    union { double d; uint64_t u; } fifth;
    GearPtr c = obj->gearRec;

    if (c == 0)
        return;
    if ((BODY(c))->number.u32 == g_playerSelf)
        Cockpit_Setup();
    c->radius.u32 = (((BODY(c))->node)->object)->bounds[1].radius.u32;
    fifth.u = 0x3fc99999a0000000ull;      /* the double of the float 0.2 */
    Ramp_Start(GADDR(c, ramp04), 0, 0, fifth.d);
    Ramp_Start(GADDR(c, ramp14), 0, 0, fifth.d);
    c->selectedSlot.u32 = 0;
    c->throttle.u32 = 0;
    c->at508 = 0;
    c->at4f4 = 0;
    c->stateFlags = 0x2000;
    c->mode.u32 = 0;
    c->at4d8.u32 = 0;
    c->heat.u32 = 0;
    c->at504 = 0;
    c->turretMode.u32 = 0;
    c->at54c.u32 = 0;
    c->at544 = 0;
    Node_MoveLocal((BODY(c))->node, 0.0f, Float_OfBits(c->speedLimit.u32), 0.0f);
    Node_Update((BODY(c))->node);
    Node_WorldPoint((BODY(c))->node, (float *)UADDR(BODY(c), at064), (float *)UADDR(BODY(c), heading), (float *)UADDR(BODY(c), at06c));
    Node_GetPosition((BODY(c))->node, (uint32_t *)(uintptr_t)(UADDR(BODY(c), posX)),
                 (uint32_t *)(uintptr_t)(UADDR(BODY(c), posY)), (uint32_t *)(uintptr_t)(UADDR(BODY(c), posZ)));
    (BODY(c))->at094.u32 = 0;
    (BODY(c))->animFlags.u32 = 0;
    (BODY(c))->at154 = (uint32_t)Attach_Add(1, (void *)(uintptr_t)BODY(c));
    Node_RelinkCellsTree((BODY(c))->node);
    (BODY_STATE(c))->at046 = 0;
    (BODY_STATE(c))->at008.u32 = 0;
    (BODY_STATE(c))->at031 = 0;
    Unit_SetupAfterLoad((void *)(BODY(c)));
    c->at4d4.u32 = 0;
}

// FUNCTION: HGSIM 0x100a8d09
void __cdecl Control_Step(GearPtr ctl)
{
    uint32_t heading;
    float d;

    Unit_AiTick((void *)(BODY(ctl)));
    if (ctl->mode.u32 == 2) {
        Weapon_Handle(GPTR(ctl));
        if ((BODY(ctl))->driver.s32 == 2 || ((BODY(ctl))->driver.s32 == 3 && (BODY(ctl))->owner.u32 == g_playerSelf)) {
            (BODY(ctl))->selection.u32 = 0;
        } else if ((BODY(ctl))->selection.u32 != 0 && ((BODY(ctl))->selection.u32 & 0x1000) == 0
                   && Unit_ApplySelection((void *)(BODY(ctl))) == 0) {
            (BODY(ctl))->selection.u32 = 0;
        }
        Weapon_AimState(GPTR(ctl));
        ctl->turretMode.u32 = 0;
        (BODY_STATE(ctl))->at046 = 0;
        if ((ctl->stateFlags & 4) != 0 && (ctl->stateFlags & 8) == 0)
            (BODY_STATE(ctl))->at008.u32 = 0;
        heading = (BODY_STATE(ctl))->at004.u32;
        if (ctl->at534.f32 >= g_render360E) {
            /* the turn of the heading from the last one (+0xc), brought into -180..180 */
            d = (float)((double)Float_OfBits(heading) - ctl->ramp04.value.f32);
            while (d > g_render180B)
                d = (float)((double)d - g_render360E);
            while (!(d >= g_renderMinus180))
                d = (float)((double)d + g_render360E);
            ctl->ramp04.target.u32 = heading;
            ctl->ramp04.value.f32 = (float)((double)Float_OfBits(heading) - d);
        } else if (ctl->ramp04.target.f32 > ctl->at534.f32) {
            ctl->ramp04.target.u32 = ctl->at534.u32;
        } else if (-ctl->at534.f32 > ctl->ramp04.target.f32) {
            ctl->ramp04.target.f32 = -ctl->at534.f32;
        }
        ctl->ramp14.target.u32 = (BODY_STATE(ctl))->at000.u32;
    } else {
        ctl->ramp04.target.u32 = 0;
        ctl->ramp14.target.u32 = 0;
        (BODY_STATE(ctl))->at008.u32 = 0;
        (BODY_STATE(ctl))->at004.u32 = 0;
        (BODY_STATE(ctl))->at000.u32 = 0;
    }
    switch (ctl->mode.u32) {
    case 0:
        ctl->mode.u32 = 1;
        ctl->at4d8.u32 = g_simTime + (uint32_t)Rand_Mod(0x16a) + 0x43e;
        break;
    case 1:
        if (((s32a)g_simTime) > ctl->at4d8.s32)
            ctl->mode.u32 = 2;
        break;
    case 3:
        ctl->mode.u32 = 0;
        break;
    case 4:
        if (ctl->at4d8.u32 == 0) {
            ctl->at4d8.u32 = g_simTime + 0x712;
            Gear_EjectNotify();
        }
        if (((s32a)g_simTime) < ctl->at4d8.s32)
            Gear_Explode(GPTR(ctl));
        break;
    default:
        break;
    }
}
