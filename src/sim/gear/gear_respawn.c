#include "../net/gear_respawn.h"
#include "../data/design.h"
#include "../data/formation.h"
#include "../data/nodecopy.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "node_find.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../view/mat3x4_invert.h"
#include "../world/collide_nearest.h"
#include "../world/poly_contains.h"
#include "gear_build.h"
#include "../hud/hud_draw_8.h"
#include "gear_init.h"
#include "../weapon/damage_part.h"
#include "../mission/objective_condition.h"
#include "menu_clear.h"
#include "camera_set.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "model_alloc.h"
#include "../misc/group_for.h"
#include "../ai/unit_pick.h"
#include "../ai/audio_get.h"
#include "../misc/fns_1004.h"
#include "group_renumber.h"
#include "../net/hud_save.h"
#include "../net/net_send.h"
#include "../data/groups.h"
#include "../data/world.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../ai/group_for.h"
#include "../ai/group_leader_3.h"
#include "../ai/group_renumber.h"
#include "gear_load.h"
#include "gear_reset.h"
#include "gear_respawn.h"
#include "../hud/cockpit_draw.h"
#include "../hud/hud_save.h"
#include "../world/node_find_2.h"
#include "../world/node_move.h"
#include "../world/node_set_3.h"

#define W14S_UNIT(rec) (rec)->unit
#define W14S_NODE(rec) ((W14S_UNIT(rec))->node)
#define W14S_FAR 0x7f7fc99eu /* 3.4e38 */

/* The ground offset of a foot node: its height, or 3.4e38 without the node (or with the foot's damage bit). */
static uint32_t W14S_Foot(GearPtr rec, NodePtr node, uint16_t bit)
{
    uint32_t x, y, z;

    if (node == 0 || (rec->flags & bit) != 0)
        return W14S_FAR;
    Node_GetPosition(node, &x, &y, &z);
    return y;
}

/*
 * 1.2 (0x1008a560). Its start-point loop has two slips: it asks 1.0's collision probe
 * Collide_NearestSegment at the start point's heading instead of its height, and on "occupied" it leaves the loop
 * (only moving the index on for the next time) instead of trying the next point. W14S_FIX_HEIGHT / W14S_FIX_RETRY
 * choose the fixes; both 0 is 1.2 exactly. Both are on.
 */
#ifndef W14S_FIX_HEIGHT
#define W14S_FIX_HEIGHT 1
#endif
#ifndef W14S_FIX_RETRY
#define W14S_FIX_RETRY 1
#endif

// FUNCTION: HGSIM 0x1009d200
int __cdecl Gear_Respawn(int32_t index, int32_t force, uint32_t unused3, uint32_t unused4)
{
    static const uint8_t cleared[] = {0x1e, 0x1f, 0x20, 0x21, 0x22, 0x26, 0x27, 0x2f, 0x30, 0x59,
                                      0x31, 0x46, 0x56, 0x5b, 0x55, 0x59};
    Formation *zone; GearPtr rec = 0;
    UnitPtr entry;
    uint16_t word;
    uint32_t i, low;
    DesignRecord *design;
    int32_t pick, tries = 0, done = 0, lead;
    void *found;
    /* Set by every pass of the start-point loop. Its first test exits only with a zone count <= 0, which cannot
     * happen: the zone loader 0x100daea4 makes the count (size - 0x18) / 0xc unsigned and below 9, and a count of 0
     * divides by zero in Rand_Mod before. */
    float x = 0.0f, y = 0.0f, z = 0.0f, d;
    uint32_t heading = 0;
    union {
        float f;
        uint32_t u;
    } px, pz, foot0, foot1, probe;

    (void)unused3;
    (void)unused4;
    /* 1.2: the player record first; none, nothing to do */
    entry = PTRTAB(index);
    if (entry == 0)
        return 0;
    if (index >= 0 && index < 0x19)
        rec = UNIT(index)->gearRec;
    if (rec == 0)
        return 0;
    word = UNIT(index)->flags.u16;
    if (force == 0 && (word & 2) == 0)
        return 0;
    rec->posX.value.u32 = 0;
    rec->posX.target.u32 = 0;
    rec->ramp04.value.u32 = 0;
    rec->ramp04.target.u32 = 0;
    rec->posZ.value.u32 = 0;
    rec->posZ.target.u32 = 0;
    rec->ramp14.value.u32 = 0;
    rec->ramp14.target.u32 = 0;
    ((W14S_UNIT(rec))->control)->at008.u32 = 0;
    ((W14S_UNIT(rec))->control)->at025 = 1;
    for (i = 0; i < sizeof(cleared); i++)
        CBYTES((W14S_UNIT(rec))->control)[cleared[i]] = 0;
    rec->speedLimit.u32 = rec->savedSpeed.u32;
    g_spawnPlayer = (uint32_t)(int32_t)(index);
    Model_AllocBuffers();
    design = Gear_LoadDesign(rec->designName);
    (W14S_UNIT(rec))->node =
        NPTR(Node_FindKey(g_copyBlock.spawnRecords[index], 0, index));
    Gear_LinkControlHeaders(rec);
    Gear_BuildDesign(rec, design);
    Node_RelinkMovedTree(W14S_NODE(rec));
    Node_Update(W14S_NODE(rec));
    (W14S_UNIT(rec))->at024 = 0xffffffffu;
    (W14S_UNIT(rec))->selection.u32 = 0x1000;
    (W14S_UNIT(rec))->at164 = 0;
    (W14S_UNIT(rec))->effectNumber.u32 = 0x80000000u;              /* 1.2 */
    word = (uint16_t)((word & 0xbff8) | 0x10);
    UNIT(index)->flags.u16 = word;
    /* 1.2 drops 1.0's network call Objective_ResetMap(index) here */
    Gear_InitEntry(W14S_UNIT(rec));
    Gear_Reset(W14S_UNIT(rec));
    zone = FORMATION((W14S_UNIT(rec))->group.u32);
    pick = Rand_Mod(zone->count);
    if (pick == (W14S_UNIT(rec))->at280.s32)
        pick++;
    while (done == 0 && tries < zone->count) {
        tries++;
        x = zone->x[pick].f32;
        z = zone->z[pick].f32;
        heading = zone->heading[pick].u32;
        Mat3x4_TransformPoint(g_groups[(W14S_UNIT(rec))->group.u32].matrix, &x, &y, &z);
        done = 1;
        /* 1.2: something solid at the start point? (1.0 compared every gear's position) */
#if W14S_FIX_HEIGHT
        probe.f = y;
#else
        probe.u = heading;
#endif
        if (Collide_NearestSegment(x, probe.f, z, &found) != 0) {
            done = 0;
            tries++;
            pick++;
            if (pick == zone->count)
                pick = 0;
#if !W14S_FIX_RETRY
            break;
#endif
        }
    }
    (W14S_UNIT(rec))->at280.s32 = pick;
    px.f = x;
    pz.f = z;
    Node_SetLocalPosition(W14S_NODE(rec), px.u, (W14S_UNIT(rec))->posY.u32, pz.u);
    Node_SetRotation(W14S_NODE(rec), 0, heading, 0, 0);
    Node_Update(W14S_NODE(rec));
    (W14S_UNIT(rec))->posX.f32 = x;
    (W14S_UNIT(rec))->posZ.f32 = z;
    (W14S_UNIT(rec))->heading.u32 = heading;
    rec->flags = 0;
    if (index == ((s32a)g_playerSelf)) {
        Cockpit_DrawAll();
        g_missionOver = 0;
        g_onceDone = 0;
        g_screenNoiseX = 0;
        g_screenNoiseY = 0;
        g_steerOn = 0;
    }
    foot0.u = W14S_Foot(rec, rec->at4c0, 0x2000);
    foot1.u = W14S_Foot(rec, rec->at4c4, 0x4000);
    if (!(foot0.f >= foot1.f))
        foot1.u = foot0.u;
    low = foot1.u == W14S_FAR ? 0 : foot1.u;
    (W14S_UNIT(rec))->at07c.f32 =
        (float)Cell_TestPoint((W14S_UNIT(rec))->posX.f32, (W14S_UNIT(rec))->posY.f32, (W14S_UNIT(rec))->posZ.f32);
    foot1.u = low;
    d = (float)((double)(W14S_UNIT(rec))->at07c.f32 - (double)foot1.f);
    Node_MoveLocal(W14S_NODE(rec), 0.0f, d, 0.0f);
    Node_Update(W14S_NODE(rec));
    Node_GetPosition(W14S_NODE(rec), (uint32_t *)(void *)(UADDR(W14S_UNIT(rec), posX)),
                 (uint32_t *)(void *)(UADDR(W14S_UNIT(rec), posY)), (uint32_t *)(void *)(UADDR(W14S_UNIT(rec), posZ)));
    /* 1.2: a gear of a played side has its actions and its group's selection redone */
    if ((W14S_UNIT(rec))->driver.s32 == 3 || (W14S_UNIT(rec))->driver.s32 == 2) {
        Unit_SetupAfterLoad(W14S_UNIT(rec));
        Group_ApplySelection((W14S_UNIT(rec))->group.s32);
    }
    g_spawnPlayer = (uint32_t)(int32_t)(-1);
    g_net10Mark[(W14S_UNIT(rec))->number.u32] = 0;    /* 1.2 0x107cb4d0 */
    /* 1.2: a computer gear (+0x14 0 or 1) whose group leader is a remote player's gear (state 3) is handed to that
       leader's group, with a message when it is the local player's */
    if (entry->driver.s32 == 0 || entry->driver.s32 == 1) {
        uint32_t group = entry->group.u32;

        lead = Group_Leader((int)group);
        if (lead > -1 && lead != entry->number.s32 && UNIT(lead)->driver.s32 == 3) {
            Group_SetLeader((int)group, (int)entry->number.u32);
            Group_ForEachMember((int)group, lead, entry->number.u32);
            if (entry->number.u32 == g_playerSelf)
                Hud_ShowMessage(g_txtRespawnTitle, g_statusText,
                             0x389, 0x50);
        }
    }
    return 1;
}
