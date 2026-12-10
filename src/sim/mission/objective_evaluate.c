#include "objective_evaluate.h"
#include "../data/matchstats.h"
#include "../data/targetrecord.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "objective_update.h"
#include "objective_condition.h"
#include "../menu/screen_find.h"
#include "panel_close.h"
#include "mercs_load.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../debug/debug_select.h"
#include "../misc/fx_spawn.h"
#include "../gear/gearstat_sum3.h"
#include "../net/net_send.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../files/crt_f.h"
#include "objective_test.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "../data/objtext.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records10.h"
#include "../ai/target_flags.h"
#include "../ai/target_link.h"
#include "../ai/target_lookup.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../menu/mercs_load.h"
#include "../net/net_unit.h"
#include "../sound/radio_free_2.h"
#include "../util/str_collapse.h"
#include "../ai/group_order.h"

#define NOW ((uint32_t)g_objectiveTime)
#define OWN_SIDE (int32_t)g_ownSide

/* The 24-byte record 0x10020441 passes to 0x1001f790, which reads all of it: the name, the message text at +0x10
 * and the sound result at +0x14. The original keeps these as adjacent locals (ebp-0x1c / ebp-0x18). */
typedef struct W9fQueueRec {
    char name[16];
    char *text;
    void *sound;
} W9fQueueRec;

/* Marks a name: 's' / 'n' into mark[0] when the text `name` contains "avon" / "avos" (the literals of the call
 * site, avon then avos) and the current block's dword +0x613 is 1 / 0. The mark is byte 3 of the FIRST name of
 * the row or side even when another text was tested (Objective_RowSound, code 6). */
static void W9f_MarkName(const char *name, char *mark, GearPtr block, const char *avon, const char *avos)
{
    if (Crt_StrStr(name, avon) != 0 && block->cockpitLayout.u32 == 1)
        mark[0] = 's';
    else if (Crt_StrStr(name, avos) != 0 && block->cockpitLayout.u32 == 0)
        mark[0] = 'n';
}

// FUNCTION: HGSIM 0x1007adfc
int __cdecl Objective_RowSound(int side, int j, int code)
{
    char text[100];
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    MissionRow *row = &g_missions.sides[side].rows[j];
    W9fQueueRec rec;

    if (side != OWN_SIDE || g_missions.announced[j] != 0)
        return 1;
    if (code == 5) {
        Crt_SPrintf(text, g_formatObjectiveDone, row->text, g_text.successful);
        W9f_MarkName(row->doneSound, &row->doneSound[3], block, g_markAvonDone, g_markAvosDone);
        Str_Copy(rec.name, row->doneSound);
        rec.sound = SaveGame_Open(row->doneSound);
    } else if (code == 6) {
        Crt_SPrintf(text, g_formatObjectiveFailed, row->text, g_text.failed);
        W9f_MarkName(row->failSound, &row->doneSound[3], block, g_markAvonFailed, g_markAvosFailed);
        Str_Copy(rec.name, row->failSound);
        rec.sound = SaveGame_Open(row->failSound);
    }
    if (text[0] == ' ' || row->visible == 0)
        rec.text = (char *)((uint8_t *)g_emptyText);
    else
        rec.text = text;
    Str_CollapseSpaces(rec.text);
    Radio_QueueOne(&rec);
    g_missions.announced[j] = 1;
    return 1;
}

// FUNCTION: HGSIM 0x1007b1d0
int __cdecl Objective_SideSound(int side, int code)
{
    char text[100];
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    MissionSide *own;
    W9fQueueRec rec;

    if (g_sideTextShown != 0 && g_netActive != 0)
        return 1;
    if (side != OWN_SIDE)
        return 1;
    own = &g_missions.sides[side];
    if (code == 2) {
        Crt_SPrintf(text, g_text.missionSuccessful);
        W9f_MarkName(own->winSound, &own->winSound[3], block, g_markAvonWon, g_markAvosWon);
        Str_Copy(rec.name, own->winSound);
        rec.sound = SaveGame_Open(own->winSound);
        g_sideTextShown = 1;
        if (g_netActive != 0)
            Net_SendHostOnce();
    } else if (code == 3) {
        Crt_SPrintf(text, g_text.missionFailed);
        W9f_MarkName(own->loseSound, &own->loseSound[3], block, g_markAvonLost, g_markAvosLost);
        Str_Copy(rec.name, own->loseSound);
        rec.sound = SaveGame_Open(own->loseSound);
    } else if (code == 4) {
        Crt_SPrintf(text, g_text.missionTimeExceeded);
        Str_Copy(rec.name, g_nameOutOfTime);                  /* "BET68" */
        rec.sound = SaveGame_Open(g_soundOutOfTime);            /* "BET68" */
    }
    rec.text = text;
    Radio_QueueOne(&rec);
    return 1;
}

/* Resets row b of side a: state 3, no times, and the sound flag of b cleared unless its dword +2 is 0x10. */
static void W9f_ResetRow(MissionRow *row, int flagIndex)
{
    row->state = 3;
    row->startTime = -1;
    row->endTime = -1;
    if (row->type != 0x10)
        g_missions.announced[flagIndex] = 0;
}

// FUNCTION: HGSIM 0x1007b5db
void __cdecl Objective_EvaluateRow(int side, int j)
{
    int ok = 1;
    int all = 1;
    uint8_t state = 3;
    MissionRow *row = &g_missions.sides[side].rows[j];
    int32_t type;
    int expired;
    int32_t i = 0;
    int32_t k;
    int found;
    int hit;
    int any;
    int32_t other;
    MissionSide *otherSide;
    MissionRow *otherRow;

    if (row->state == 5 || row->state == 6 || Objective_RowPasses(side, j) == 0) {
        row->active = 0;
        return;
    }
    if (row->startTime == -1) {
        row->startTime = NOW;
        row->active = 1;
    }
    type = (int32_t)row->type;
    switch (type) {
    case 1:
    case 2:
        for (i = 0; i < (int32_t)row->idCount; i++) {
            ok = ok != 0 && Target_FlagsOf((const uint8_t *)&row->ids[i]) != 0;
            if (g_netActive != 0 && ok != 0)
                ok = ok != 0 && Net_UnitIsLocal((const uint8_t *)&row->ids[i]) != 0;
        }
        break;
    case 4:
        for (i = 0; i < (int32_t)row->idCount; i++) {
            hit = Target_FlagsOf((const uint8_t *)&row->ids[i]);
            if (g_netActive != 0 && hit != 0)
                hit = hit != 0 && Net_UnitIsLocal((const uint8_t *)&row->ids[i]) != 0;
            all = all != 0 && hit != 0;
            if (g_netActive == 0)
                ok = ok != 0 && hit == 0;
            else
                ok = ok != 0 && all == 0;
        }
        break;
    case 8:
        found = 0;
        for (i = 0; i < (int32_t)row->idCount && found == 0; i++)
            found = Target_Lookup((const uint8_t *)&row->ids[i], side);
        ok = ok != 0 && found != 0;
        break;
    case 0x20:
        found = 0;
        for (i = 0; i < (int32_t)row->idCount && found == 0; i++)
            found = Target_Lookup((const uint8_t *)&row->ids[i], side);
        ok = ok != 0 && found != 0;
        for (i = 0; i < g_missions.sides[side].rowCount; i++) {
            if (g_missions.sides[side].rows[i].mandatory != 0 && j != i)
                ok = ok != 0 && g_missions.sides[side].rows[i].state == 5;
        }
        break;
    case 0x100:
        if (side != OWN_SIDE && g_netActive == 0)
            ok = ok != 0 && g_missions.currentRow[side] == j;
        for (i = 0; i < (int32_t)row->idCount; i++) {
            if (g_netActive != 0)
                ok = ok != 0 && Objective_TestRow((const uint8_t *)&row->ids[i], side) != 0;
            else
                ok = ok != 0 && Objective_TestOwn((const uint8_t *)&row->ids[i], side) != 0;
        }
        break;
    case 0x2000:
        for (i = 0; i < (int32_t)row->idCount; i++) {
            if (g_netActive != 0)
                ok = ok != 0 && Objective_TestArea((const uint8_t *)&row->ids[i], side) == 0;
            else
                ok = ok != 0 && Objective_TestOwn((const uint8_t *)&row->ids[i], side) == 0;
        }
        break;
    case 0x4000:
        if (row->active != 0) {
            any = 0;
            for (i = 0; i < (int32_t)row->idCount; i++) {
                hit = Target_LinkOf((const uint8_t *)&row->ids[i], side);
                any = any != 0 || hit != 0;
            }
            ok = ok != 0 && any != 0;
        } else {
            ok = 0;
        }
        break;
    case 0x8000:
    case 0x8001:
    case 0x8002:
        ok = 0;
        break;
    default:
        break;
    }
    if (row->timeLimit >= 0 && row->startTime >= 0)
        expired = (int32_t)NOW - row->startTime > row->timeLimit;
    else
        expired = 0;
    switch (type) {
    case 0x10000:
        other = row->targetSide;
        if (other > g_missions.sideCount)
            break;
        otherSide = Mission_SideRecord(other);
        if (g_netActive == 0 || STATS->scorer.s32 < 0)
            otherSide->outcome = 2;
        Objective_SideSound(other, otherSide->outcome);
        otherSide->endTime = NOW;
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x20000:
        other = row->targetSide;
        if (other > g_missions.sideCount)
            break;
        otherSide = Mission_SideRecord(other);
        otherSide->outcome = 3;
        Objective_SideSound(other, otherSide->outcome);
        otherSide->endTime = NOW;
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x40000:
        other = row->targetSide;
        if (other > g_missions.sideCount || row->targetRow > Mission_SideRecord(other)->rowCount)
            break;
        otherRow = &Mission_SideRecord(other)->rows[row->targetRow];
        otherRow->visible = otherRow->visible == 0;
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x80000:
        other = row->targetSide;
        if (other > g_missions.sideCount || row->targetRow > Mission_SideRecord(other)->rowCount)
            break;
        otherRow = &Mission_SideRecord(other)->rows[row->targetRow];
        if (otherRow->state == 6 || otherRow->state == 5)
            break;
        otherRow->state = 6;
        otherRow->endTime = NOW;
        Objective_RowSound(other, row->targetRow, otherRow->state);
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x100000:
        other = row->targetSide;
        if (other > g_missions.sideCount || row->targetRow > Mission_SideRecord(other)->rowCount)
            break;
        otherRow = &Mission_SideRecord(other)->rows[row->targetRow];
        if (otherRow->state == 6 || otherRow->state == 5)
            break;
        otherRow->state = 5;
        otherRow->endTime = NOW;
        Objective_RowSound(other, row->targetRow, otherRow->state);
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x200000:
        other = row->targetSide;
        if (other > g_missions.sideCount)
            break;
        otherSide = Mission_SideRecord(other);
        for (k = 0; k < otherSide->rowCount; k++)
            W9f_ResetRow(&otherSide->rows[k], k);
        otherSide->outcome = 0;
        otherSide->endTime = -1;
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0x400000:
        other = row->targetSide;
        if (other > g_missions.sideCount || row->targetRow > Mission_SideRecord(other)->rowCount)
            break;
        /* the original clears the flag of its stale loop counter here (no loop above runs for this type) */
        W9f_ResetRow(&Mission_SideRecord(other)->rows[row->targetRow], i);
        state = 5;
        Objective_RowSound(side, j, 5);
        break;
    case 0:
    case 0x200:
    case 0x400:
    case 0x800:
        if (expired != 0) {
            uint32_t group = (uint32_t)g_groups[side].leader;

            if (PTRTAB(group) != 0 && (UNIT(group)->flags.s16 & 2) != 0 && g_netActive != 0)
                return;
            state = 5;
            Objective_RowSound(side, j, 5);
        }
        break;
    case 4:
        if (expired != 0) {
            if (ok != 0) {
                state = 5;
                Objective_RowSound(side, j, 5);
            } else {
                state = 6;
            }
        } else {
            if (ok == 0) {
                state = side == OWN_SIDE ? 6 : 8;
                Objective_RowSound(side, j, 6);
            }
            if (all != 0)
                state = 6;
        }
        break;
    default:
        if (ok != 0) {
            state = 5;
            Objective_RowSound(side, j, 5);
        } else if (expired != 0) {
            state = 6;
            Objective_RowSound(side, j, 6);
        }
        break;
    }
    row->state = state;
    if (state != 3)
        row->endTime = NOW;
}

// FUNCTION: HGSIM 0x1007c42f
void __cdecl Objective_EvaluateAll(void)
{
    int32_t side, j, k;

    g_objectiveTime = ((s32a)g_simTime) / 0xb5;
    for (side = 0; side < g_missions.sideCount; side++) {
        MissionSide *block = &g_missions.sides[side];
        int32_t current;

        for (j = 0; j < block->rowCount; j++)
            Objective_EvaluateRow(side, j);
        if (block->outcome == 0) {
            int none = 1;
            int failed = 0;

            for (j = 0; j < block->rowCount; j++) {
                MissionRow *row = &g_missions.sides[side].rows[j];

                if (row->mandatory != 0) {
                    if (row->state == 5) {
                        none = none != 0;
                    } else if (row->state == 6 || row->state == 8) {
                        none = 0;
                        failed = 1;
                    } else {
                        none = 0;
                    }
                }
            }
            if (none != 0 || g_cheatUsed != 0) {
                if (g_netActive == 0 || STATS->scorer.s32 < 0)
                    block->outcome = 2;
                Objective_SideSound(side, block->outcome);
                block->endTime = NOW;
            } else if (failed != 0) {
                block->outcome = 3;
                Objective_SideSound(side, block->outcome);
                block->endTime = NOW;
            } else if (block->timeLimit > 0 && (int32_t)NOW - block->startTime >= block->timeLimit) {
                block->outcome = 4;
                Objective_SideSound(side, block->outcome);
                block->endTime = NOW;
            }
        /* 1.2 (0x1006932f): the own side wins once its objectives are done, with no [0x1015f1e8] test in a single
           game and no wait for pending script events ([0x1015d528]) */
        } else if (side == OWN_SIDE) {
            int allDone = 1;

            if (g_netActive != 0 && block->outcome != 2) {
                for (k = 0; k < g_missions.sideCount; k++)
                    allDone &= g_missions.sides[k].outcome != 0;
            }
            if (allDone != 0 && g_gameOver == 0) {
                g_gameOver = 1;
                g_endStarted = 0;
                g_endQuitTick = 0;
                if (g_netActive != 0)
                    Net_SendAe10();
            }
        }
        current = -1;
        for (j = 0; j < block->rowCount; j++) {
            if (Objective_RowPasses(side, j) != 0 && (g_missions.sides[side].rows[j].type & 0xffff0000u) == 0) {
                current = j;
                break;
            }
        }
        if (g_missions.currentRow[side] != current) {
            const MissionRow *row = Mission_Row(side, current);

            g_missions.currentRow[side] = current;
            if (row->type == 0x4000) {
                for (k = 0; k < (int32_t)row->idCount; k++) {
                    uint32_t index = (uint8_t)row->ids[k];
                    uint32_t kind = (uint32_t)(row->ids[k] >> 8) << 8;

                    if (kind == 0x200)
                        UNIT(index)->effectNumber.u32 = 0x80000000u;
                    else if (kind == 0x400)
                        TGT_AT(index)->lastHit = 0x80000000u;
                }
            }
            Group_OrderNone((uint32_t)side);
        }
    }
}
