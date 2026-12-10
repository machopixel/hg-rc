#include "../weapon/damage_part.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../hud/hud_draw_9.h"
#include "../ai/unit_pick.h"
#include "../weapon/blast_damage.h"
#include "../world/collide_nearest.h"
#include "../world/obj_bounds.h"
#include "../view/camera_ground.h"
#include "../debug/debug_text.h"
#include "camera_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_3.h"
#include "../crt/crt_str_2.h"
#include "../data/camera.h"
#include "../data/netgame.h"
#include "../data/world.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/strings10.h"
#include "anim_setup.h"
#include "gear_break.h"
#include "gear_reset.h"
#include "gear_save.h"
#include "../hud/cockpit_update_2.h"
#include "../world/node_move.h"
#include "../ai/unit_build.h"
#include "../util/ramp_start.h"
static const char g_strV03BEHEM[12] = "V03BEHEM";  /* V03BEHEM (was 0x101453c8) */

// FUNCTION: HGSIM 0x1006da46
void __cdecl Gear_Reset(UnitPtr obj)
{
    GearPtr rec = obj->gearRec;
    uint32_t self, saved = 0; NodePtr node;
    UnitPtr unit;
    double rate;
    unsigned i;

    if (rec == 0)
        return;
    self = g_playerSelf;
    (void)*(volatile uint32_t *)&(PTRTAB(self))->group.u32;     /* read by the original, not used */
    if (g_spawnPlayer != obj->number.u32) {
        Gear_SaveSpawnTree(rec);
        if ((rec->unit)->number.u32 == g_playerSelf)
            Cockpit_Setup();
    }
    unit = rec->unit;
    if (unit->kind.u32 != 1 && unit->kind.u32 != 9)
        rec->radius.u32 = ((unit->node)->object)->bounds[1].radius.u32;
    if (unit->number.u32 == g_playerSelf)
        rate = 0.4;
    else if (g_netActive == 0)
        rate = 0.2;
    else
        rate = (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf) ? 0.2 : 0.4;
    Ramp_Start(GADDR(rec, ramp04), 0, 0, rate);
    Ramp_Start(GADDR(rec, posX), 0, 0, 0.2);
    Ramp_Start(GADDR(rec, posZ), 0, 0, 0.3);
    Ramp_Start(GADDR(rec, ramp14), 0, 0, 0.2);
    Ramp_Start(GADDR(rec, posY), 0x3c800000, 0x3c800000, 0.2);
    switch (unit->kind.u32) {
    case 0xa:
        rate = 0.9;
        break;
    case 8:
        rate = 0.6;
        break;
    case 1:
        rate = 0.7;
        break;
    default:
        rate = 0.3;
        break;
    }
    Ramp_Start(GADDR(rec, ramp44), 0, 0, rate);
    Ramp_Start(GADDR(rec, ramp54), 0, 0, rate);
    Ramp_Start(GADDR(rec, ramp64), 0, 0, 0.6);
    /* the fields the reset clears, in 1.2's order (1.2 0x1006da46 writes them as dwords at +0x4fc, +0x4e8, ...) */
    rec->selectedSlot.u32 = 0;
    rec->throttle.u32 = 0;
    rec->at508 = 0;
    rec->at4f4 = 0;
    rec->stateFlags |= 0x2000;
    rec->at590 = 0;
    rec->mode.u32 = 0;
    rec->at4d8.u32 = 0;
    rec->at4dc.u32 = 0;
    rec->heat.u32 = 0;
    rec->at504 = 0;
    rec->turretMode.u32 = 0;
    rec->at548.u32 = 0;
    rec->at54c.u32 = 0;
    rec->at550.u32 = 0;
    for (i = 0; i < 3; i++)
        rec->at554[i] = 0.0f;
    rec->at544 = 0;
    rec->at500.u32 = 0x3f800000;
    rec->at564.u32 = 0;
    for (i = 0; i < 8; i++)
        rec->at568[i].u32 = 0;
    rec->at4d0.u32 = 0;
    rec->at607 = 0;
    rec->atc19.u32 = 0;
    rec->atc1d = 1;
    rec->atc21 = 0;
    rec->atc25 = 1;
    rec->atc29 = 0;
    rec->atc2d = 0;
    rec->atc31 = 0;
    rec->atc15.u32 = 0;
    rec->noShotCount = 0;
    rec->atc41 = 0;
    rec->atc45 = 0;
    rec->atc39.u32 = 0;
    rec->damageFlash = 0;
    unit = rec->unit;
    node = unit->node;
    Node_MoveLocal(NPTR(node), 0.0f, rec->speedLimit.f32, 0.0f);
    Node_Update((rec->unit)->node);
    Node_WorldPoint((rec->unit)->node, (float *)UADDR(rec->unit, at064), (float *)UADDR(rec->unit, heading), (float *)UADDR(rec->unit, at06c));
    Node_GetPosition((rec->unit)->node, (uint32_t *)(uintptr_t)(UADDR(rec->unit, posX)),
                 (uint32_t *)(uintptr_t)(UADDR(rec->unit, posY)), (uint32_t *)(uintptr_t)(UADDR(rec->unit, posZ)));
    if (obj->kind.u32 == 0xa) {
        Obj_Bounds((obj->node)->object, (float *)(UADDR(obj, box[0])), (float *)(UADDR(obj, box[1])),
                     (float *)(UADDR(obj, box[2])), (float *)(UADDR(obj, box[3])), (float *)(UADDR(obj, box[4])), (float *)(UADDR(obj, box[5])));
        obj->at29c = 1;
    } else if (obj->kind.u32 == 4) {
        if (Crt_StrNICmp((const uint8_t *)(obj->gearRec)->designName, ((const uint8_t *)g_strV03BEHEM), 8) == 0) {
            Unit_BuildBox(obj);
            obj->at29c = 1;
        }
    } else {
        obj->at29c = 0;
    }
    unit = rec->unit;
    unit->at078 = 0;
    (rec->unit)->at074.u32 = 0;
    (rec->unit)->at070.u32 = 0;
    unit = rec->unit;
    *(float *)BYTES(UADDR(rec->unit, at07c)) = (float)Cell_TestPoint(*(float *)BYTES(UADDR(unit, posX)),
                                                              *(float *)BYTES(UADDR(unit, posY)), *(float *)BYTES(UADDR(unit, posZ)));
    (rec->unit)->at154 = (uint32_t)Attach_Add(1, rec->unit);
    ((rec->unit)->control)->at034 = 0;
    ((rec->unit)->control)->at035 = 0;
    ((rec->unit)->control)->at036 = 0;
    ((rec->unit)->control)->at03c = 0;
    ((rec->unit)->control)->at03f = 0;
    Anim_SetupNonFoot(rec->unit);
    Node_RelinkCellsTree((rec->unit)->node);
    if (g_cmdlineR != 0 && (rec->unit)->number.u32 == g_playerSelf) {
        ((rec->unit)->control)->at008.u32 = 0x3c4ccccd;
        ((rec->unit)->control)->at046 = 1;
        ((rec->unit)->control)->at031 = 1;
        g_cameraState.ownReset = 1;
    } else {
        ((rec->unit)->control)->at046 = 0;
        ((rec->unit)->control)->at008.u32 = 0;
        ((rec->unit)->control)->at031 = 0;
    }
    /* a network kind-3 unit is handled as the own player's while Unit_SetupAfterLoad runs */
    if (g_netActive != 0 && (rec->unit)->driver.u32 == 3) {
        saved = (rec->unit)->owner.u32;
        (rec->unit)->owner.u32 = g_playerSelf;
    }
    Unit_SetupAfterLoad(rec->unit);
    if (g_netActive != 0 && (rec->unit)->driver.u32 == 3)
        (rec->unit)->owner.u32 = saved;
    rec->at4d4.f32 = (float)((double)rec->at4d4.f32 / g_massScale);
}
