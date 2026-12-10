#include "../gear/flashtext_start.h"
#include "../data/modelobject.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../sound/mono_clear.h"
#include "group_for.h"
#include "../ai/group_pick.h"
#include "../ai/unit_anim.h"
#include "../weapon/obj_box.h"
#include "../weapon/shot_add.h"
#include "plugin_load.h"
#include "fns_1004.h"
#include "../net/net_send.h"
#include "../ai/debug_file.h"
#include "../net/hud_save.h"
#include "misc_defs_3.h"
#include "../world/node_world.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../data/labels.h"
#include "../data/netgame.h"
#include "../data/world.h"
#include "../data/hud.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../ai/group_for.h"
#include "../ai/group_leader_3.h"
#include "../ai/unit_find.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../debug/debug_file.h"
#include "../gear/gear_set.h"
#include "../hud/hud_save.h"
#include "flashtext_start.h"
#include "../sound/radio_call.h"
#include "../sound/radio_send.h"
static const char g_strFmt6ldNewLeaderForGroupFmtDFmtD[40] = "%6ld : New leader for group %d : %d\n";  /* %6ld : New leader for group %d : %d\n (was 0x101452ec) */
static const char g_strAFXHGWHE[12] = "AFXHGWHE";  /* AFXHGWHE (was 0x101452e0) */

#define SELF g_playerSelf

// FUNCTION: HGSIM 0x100654a1
void __cdecl FlashText_Start(uint32_t which)
{
    const char *src;

    if (g_steerOn == 0)
        return;
    g_tallyTime = 0x389;
    g_tallyTick = 0;
    g_tallyStep = 0x5a;
    g_tallyBlinks = (uint32_t)((int32_t)g_tallyTime / (int32_t)g_tallyStep);
    g_tallyWhich = which;
    g_tallyShown = 1;
    switch (which) {
    case 0:    src = g_text.infraredSensorNotFunctioning; break;
    case 1:    src = g_text.lowLightSensorNotFunctioning; break;
    case 2:    src = g_text.satelliteUplinkNotFunctioning; break;
    case 3:    src = g_text.autopilotNotFunctioning; break;
    case 4:    src = g_text.jumpjetNotFunctioning; break;
    case 0xa:  src = g_text.jumpjetFunctioning; break;
    case 0x14: src = g_text.pressSToStandUp; break;
    case 0x15: src = g_text.warningPowerLoss; break;
    default:   src = g_tallyNone; break;
    }
    Str_Copy(g_tallyText, src);
}

/* The entry of the block, read again at every use like the original does. */
#define ENTRY (block)->unit

static void W9b_Inc16(uint16_t *counter)
{
    *counter = (uint16_t)(*counter + 1);
}

/*
 * The team tally of a kill of unit class `cls` by team slot `slot` (0 or 1); `full` (the unit is of class 1) also
 * counts it in the totals.
 */
static void W9b_TallyTeam(int team, int slot, uint32_t cls, int full)
{
    switch (team) {
    case 0:
        if (full)
            W9b_Inc16(&STATS->matesFriendlyMechs);
        W9b_Inc16(&STATS->matesFriendlyOther[slot][cls]);
        break;
    case 1:
        if (full) {
            W9b_Inc16(&STATS->matesEnemyMechs);
            W9b_Inc16(&STATS->at146[slot]);
        }
        W9b_Inc16(&STATS->matesEnemyOther[slot][cls]);
        break;
    case 2:
        if (full)
            W9b_Inc16(&STATS->matesNeutralMechs);
        W9b_Inc16(&STATS->matesNeutralOther[slot][cls]);
        break;
    default:
        break;
    }
}

/* one more kill of `victim` by `killer` in 1.2's kill table (rows of 0x14) */
static void W9b_Kill(int killer, uint32_t victim)
{
    u16a *w = (u16a *)(g_w34Kills + (uint32_t)killer * 0x14u + victim * 2u);

    *w = (uint16_t)(*w + 1);
}

// FUNCTION: HGSIM 0x1006a12d
// FUNCTION: HGSIM12 0x10059e9d
void __cdecl Score_RecordKill(int killer, GearPtr block)
{
    int slot = -1;
    int is_self = (ENTRY->number.u32 == SELF);
    int team1, team2;
    int i;
    int team;
    char text[0x50];

    if (is_self && GAMECFG->at001 != 0 && block->mode.u32 != 7)
        return;
    team1 = Unit_FindBySlot(1);
    team2 = Unit_FindBySlot(2);
    if (g_netActive != 0) {
        if (is_self) {
            for (i = 0; i < 0x77; i++)
                g_hudShapeNames[i] =
                    g_hudLabels[block->cockpitLayout.u32 + g_language * 2][i];
            Sound_StopByName((g_strAFXHGWHE));
        }
        /* (1.0 also marked the unit in 0x1015d1b0 here; 1.2 does not) */
    }
    if ((ENTRY->flags.s16 & 2) != 0 || (ENTRY->flags.s16 & 4) != 0)
        return;
    if (is_self)
        W9b_Inc16(&STATS->at01e);
    if (g_lookObject != 0 && (g_lookObject->flags2 & 0x100) != 0 &&
        g_lookObject->level == ENTRY->number.u32)
        g_lookObject = 0;
    ENTRY->effectNumber.u32 |= (uint32_t)(int16_t)killer & 0xffff;
    /* 1.2: in a network game, a kind-3 unit of the local player's killed by player 0..9: counted in 1.2's kill table
       (row killer, column the unit) and sent ("AK") */
    if (g_netActive != 0 && ENTRY->driver.u32 == 3 && ENTRY->owner.u32 == SELF && killer >= 0 && killer < 10) {
        W9b_Kill(killer, ENTRY->number.u32);
        Net_SendKill((uint8_t)SELF, (int)ENTRY->number.u32);
    }
    if (ENTRY->group.u32 == (PTRTAB(SELF))->group.u32) {
        if (ENTRY->number.u32 == (uint32_t)team1)
            slot = 0;
        else if (ENTRY->number.u32 == (uint32_t)team2)
            slot = 1;
        if (block->mode.u32 == 5) {
            W9b_Inc16(&STATS->at038);
        } else {
            W9b_Inc16(&STATS->at036);
            if (slot >= 0 && slot < 2)
                W9b_Inc16(&STATS->at142[slot]);
        }
        if (ENTRY->number.u32 == SELF && killer >= 0 && killer < 10 && g_netActive != 0) {
            W9b_Kill(killer, SELF);
            Net_SendKills();
        }
    }
    if (block->atbdf.u32 - (UNIT(SELF)->gearRec)->atbe3.u32 >= 6)
        STATS->at132 = 1;
    if ((uint32_t)killer == SELF) {
        uint32_t cls = block->atbdb.u32;

        if (ENTRY->kind.u32 == 4)
            cls = 6;
        if (block->cockpitLayout.u32 == 1)
            W9b_Inc16(&STATS->southernKilledBy[cls]);
        else
            W9b_Inc16(&STATS->northernKilledBy[cls]);
    }
    Match_FindLeader();
    if (block->mode.u32 == 5) {
        if (g_dayKeyHold != 0) {
            if (ENTRY->number.u32 == SELF)
                STATS->at01d = 4;
            block->mode.u32 = 4;
        } else if (is_self) {
            STATS->at01d = 2;
        }
    } else if (ENTRY->number.u32 == SELF) {
        STATS->at01d = 4;
    }
    if ((uint32_t)killer == SELF) {
        team = Unit_SideOf((int)ENTRY->number.u32);
        if (ENTRY->kind.u32 == 1) {
            switch (team) {
            case 0:
                g_matchKills -= 1;
                W9b_Inc16(&STATS->friendlyMechKills);
                W9b_Inc16(&STATS->friendlyOtherKills[ENTRY->kind.u32]);
                break;
            case 1:
                g_matchKills += 1;
                W9b_Inc16(&STATS->enemyMechKills);
                W9b_Inc16(&STATS->enemyOtherKills[ENTRY->kind.u32]);
                break;
            case 2:
                g_matchKills += 1;
                W9b_Inc16(&STATS->neutralMechKills);
                W9b_Inc16(&STATS->neutralOtherKills[ENTRY->kind.u32]);
                break;
            default:
                break;
            }
        } else {
            switch (team) {
            case 0: W9b_Inc16(&STATS->friendlyOtherKills[ENTRY->kind.u32]); break;
            case 1: W9b_Inc16(&STATS->enemyOtherKills[ENTRY->kind.u32]); break;
            case 2: W9b_Inc16(&STATS->neutralOtherKills[ENTRY->kind.u32]); break;
            default: break;
            }
        }
    }
    slot = -1;
    if (killer == team1)
        slot = 0;
    else if (killer == team2)
        slot = 1;
    if ((ENTRY->flags.s16 & 0x1400) != 0 && slot >= 0 && slot < 2) {
        team = Unit_SideOf((int)ENTRY->number.u32);
        W9b_TallyTeam(team, slot, ENTRY->kind.u32, ENTRY->kind.u32 == 1);
    }
    if (Unit_SideOf((int)ENTRY->number.u32) == 1) {
        switch (ENTRY->kind.u32) {
        case 1:  Radio_SendOrder(0x22, -1); break;
        case 3:  Radio_SendOrder(0x23, -1); break;
        case 4:  Radio_SendOrder(0x24, -1); break;
        case 5:
        case 8:  Radio_SendOrder(0x25, -1); break;
        case 10: Radio_SendOrder(0x26, -1); break;
        default: break;
        }
    }
    ENTRY->flags.u16 = (uint16_t)(ENTRY->flags.u16 | 6);
    block->at4d8.u32 = 0;
    if (g_netActive != 0 || block->mode.u32 != 5 || ENTRY->number.u32 != SELF)
        block->mode.u32 = 4;
    Unit_ResetAi(ENTRY);
    {
        UnitPtr entry = ENTRY;

        if (entry->number.u32 == (uint32_t)Group_Leader((int)ENTRY->group.u32)) {
            int leader = Group_PickLeader((int)ENTRY->group.u32);

            if ((uint32_t)leader == SELF)
                Hud_ShowMessage((const char *)g_textTally, (g_statusText), 0x389, 0x50);
            Group_ForEachMember((int)ENTRY->group.u32, (int)ENTRY->number.u32, (unsigned)leader);
            Crt_SPrintf(text, (g_strFmt6ldNewLeaderForGroupFmtDFmtD), g_simTime, ENTRY->group.u32, leader);
            Debug_FileText(text);
        }
    }
    if (g_netActive == 0 || (ENTRY->driver.u32 == 3 && ENTRY->owner.u32 == SELF)) {
        if (ENTRY->number.u32 != SELF && (uint32_t)Group_Leader((int)ENTRY->group.u32) == SELF)
            Radio_Call(5, (int32_t)ENTRY->slot.u32);
    }
    Gear_SetLod(ENTRY->number.u32, 1);
    Attach_Unlink((int)ENTRY->at154);
    ENTRY->at154 = 0xffffffffu;
}
