#include "../ai/entry_collect.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "camera_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../fx/vec_length.h"
#include "../hud/camera_pop.h"
#include "gear_defs.h"
#include "../weapon/gear_explode.h"
#include "input_release.h"
#include "screen_alloc.h"
#include "../misc/menu_key.h"
#include "sound_pan.h"
#include "../world/collide_nearest.h"
#include "../net/net_send.h"
#include "../world/node_find.h"
#include "../ai/unit_pick.h"
#include "../misc/plugin_load.h"
#include "obj_tree.h"
#include "../data/missions.h"
#include "../data/netgame.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/consts10.h"
#include "../data/strings10.h"
#include "gear_explode.h"
#include "gear_tick.h"
#include "../misc/misc_stubs.h"
#include "../util/math_atan.h"
#include "../util/value_move_2.h"
#include "../util/vec_length.h"
#include "../world/node_move.h"
#include "../util/ramp_start.h"
static const float g_stateK90 = 90.0f;  /* (was 0x10111328) */
static const float g_stateK47Point1744 = 47.1744003f;  /* (was 0x1011132c) */

#define TENTHS3 0.3 /* the double 0x3fd3333333333333 */

// FUNCTION: HGSIM 0x10036cc0
void __cdecl Gear_ResetState(UnitPtr obj)
{
    GearPtr s = obj->gearRec;

    if (s == 0)
        return;
    s->selectedSlot.u32 = 0;
    s->throttle.u32 = 0;
    s->at500.u32 = 0x3f800000;
    s->at508 = 0;
    s->slotCount.u32 = 0;
    s->at4f4 = 0;
    s->stateFlags = 0;
    s->mode.u32 = 0;
    s->at4d8.u32 = 0;
    s->heat.u32 = 0;
    s->at504 = 0;
    s->turretMode.u32 = 0;
    s->at54c.u32 = 0;
    s->at544 = 0;
    Node_MoveLocal((s->unit)->node, 0.0f, s->speedLimit.f32, 0.0f);
    Node_Update((s->unit)->node);
    Node_WorldPoint((s->unit)->node, (float *)UADDR(s->unit, at064), (float *)UADDR(s->unit, heading), (float *)UADDR(s->unit, at06c));
    Node_GetPosition((s->unit)->node, (uint32_t *)BYTES(UADDR(s->unit, posX)), (uint32_t *)BYTES(UADDR(s->unit, posY)),
                 (uint32_t *)BYTES(UADDR(s->unit, posZ)));
    Ramp_Start(GADDR(s, posX), (s->unit)->posX.u32, (s->unit)->posX.u32, TENTHS3);
    Ramp_Start(GADDR(s, posY), (s->unit)->posY.u32, (s->unit)->posY.u32, TENTHS3);
    Ramp_Start(GADDR(s, posZ), (s->unit)->posZ.u32, (s->unit)->posZ.u32, TENTHS3);
    (s->unit)->at078 = 0;
    (s->unit)->at074.u32 = 0;
    (s->unit)->at070.u32 = 0;
    (s->unit)->at094.u32 = 0;
    (s->unit)->animFlags.u32 = 0;
    (s->unit)->at098 = 0;
    Node_RelinkCellsTree((s->unit)->node);
    (s->unit)->at0d0.u32 = 0;
    (s->unit)->at0cc.u32 = 0x3f800000;
    Unit_SetupAfterLoad(s->unit);
}

// FUNCTION: HGSIM 0x10036f25
void __cdecl Gear_TickTimers(GearPtr state)
{
    uint32_t angle;

    if (state == 0 || state->mode.u32 != 2)
        return;
    /* the ramps at +0x24, +0x74 and +0x34 (the original's state + 9 / + 0x1d / + 0xd dwords) */
    Value_MoveTimed(GADDR(state, posX));
    Value_MoveTimed(GADDR(state, posY));
    Value_MoveTimed(GADDR(state, posZ));
    (state->unit)->posX.u32 = state->posX.value.u32;
    (state->unit)->posY.u32 = state->posY.value.u32;
    (state->unit)->posZ.u32 = state->posZ.value.u32;
    Node_SetLocalPosition((state->unit)->node, (state->unit)->posX.u32, (state->unit)->posY.u32, (state->unit)->posZ.u32);
    Node_SetRotation((state->unit)->node, (state->unit)->at064.u32, (state->unit)->heading.u32, (state->unit)->at06c.u32, 0);
    Node_Update((state->unit)->node);
    angle = (state->unit)->heading.u32;
    (state->unit)->at0d0.f32 = (float)((double)Math_SinTable(W7m_Float(angle)));
    (state->unit)->at0cc.f32 =
        (float)((double)Math_SinTable((float)((double)W7m_Float(angle) + (double)g_stateK90)));
}

// FUNCTION: HGSIM 0x1003705a
void __cdecl Gear_TickAi(GearPtr state)
{
    Unit_AiTick(state->unit);
    if (state->mode.u32 == 2) {
        uint32_t id = (state->unit)->group.u32;
        const MissionRow *rec = Mission_Row((int32_t)id, g_missions.currentRow[id]);

        (state->unit)->selection.u32 = 0;
        ((state->unit)->control)->at046 = 0;
        /* the first id: kind byte 1, its index the low byte */
        if (rec->type == 0x100 && rec->idCount != 0 && rec->ids[0] >> 8 == 1) {
            uint32_t k = (uint8_t)rec->ids[0];
            uint32_t pos[3];
            uint32_t target[3];
            float d[3], speed;
            double sum;

            Node_GetPosition((state->unit)->node, &pos[0], &pos[1], &pos[2]);
            target[0] = g_nav.points[k].pos[0];
            target[1] = g_nav.points[k].pos[1];
            target[2] = g_nav.points[k].pos[2];
            d[0] = (float)((double)W7m_Float(target[0]) - (double)W7m_Float(pos[0]));
            d[1] = (float)((double)W7m_Float(target[1]) - (double)W7m_Float(pos[1]));
            d[2] = (float)((double)W7m_Float(target[2]) - (double)W7m_Float(pos[2]));
            speed = (float)((double)((s32a)g_frameTime) * (double)state->at4d4.f32 / (double)g_stateK47Point1744);
            sum = (double)d[0] * (double)d[0] + (double)d[1] * (double)d[1] + (double)d[2] * (double)d[2];
            if ((double)speed * (double)speed >= sum) {
                Vec_NormaliseTable(&d[0], &d[1], &d[2]);
                state->posX.target.f32 = (float)((double)d[0] * (double)speed);
                state->posY.target.f32 = (float)((double)d[1] * (double)speed);
                state->posZ.target.f32 = (float)((double)d[2] * (double)speed);
            } else {
                state->posX.target.u32 = target[0];
                state->posY.target.u32 = target[1];
                state->posZ.target.u32 = target[2];
            }
        }
    } else {
        (state->unit)->at094.u32 = 0;
        (state->unit)->animFlags.u32 = 0;
    }
    switch (state->mode.u32) {
    case 0:
        state->mode.u32 = 2;
        state->at4d8.u32 = 0;
        break;
    case 1:
    case 3:
        state->mode.u32 = 2;
        break;
    case 4:
        if (state->at4d8.u32 == 0) {
            state->at4d8.u32 = g_simTime + 0x712;
            Gear_EjectNotify();
        }
        if (((s32a)g_simTime) < (int32_t)state->at4d8.u32)
            Gear_Explode(state);
        break;
    }
}
