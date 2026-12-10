/* The in-game menus. */
#include "menus.h"
#include "../routines.h"

      /* + the spare item (no squad mate) */
MenuList7 g_menuFormationList = {0, 7, {0, 0, 0, 0, 0, 0, 0}};
MenuList8 g_menuSquadOrderList = {0, 8, {0, 0, 0, 0, 0, 0, 0, 0}};
MenuList14 g_menuUnitStateList = {RT_Menu_UnitStateText, 14, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
MenuItem g_menuMissionChannelItems[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptMessageLine1, 0x0}, {0x3, 0, 0, 0, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptMessageLine2, 0x0}, {0x3, 0, 0, 0, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptMessageLine3, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuMissionChannel = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {6}, .selected = {0x0}, .check = {RT_HudObj_FillAll}, .items = g_menuMissionChannelItems};
MenuItem g_menuChangeFormation2Items[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptCurrentForm, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptEchelonLeft, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptEchelonRight, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptLineAbreast, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptLineAstern, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptVForm, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptWedge, 0x0}, {0x6, 0, 0, 0, 0x0}};
Menu g_menuChangeFormation2 = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {8}, .selected = {0x0}, .check = {0x0}, .items = g_menuChangeFormation2Items};
MenuItem g_menuCommandSquad2Items[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptStatus, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}};
Menu g_menuCommandSquad2 = {.state = {0x0}, .title = 0, .word08 = 0x0, .count = {6}, .selected = {0x0}, .check = {0x0}, .items = g_menuCommandSquad2Items};
MenuItem g_menuSquadMate1ChannelItems[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptStatus2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate1Channel = {.state = {0x0}, .title = 0, .word08 = 0x1, .count = {6}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate1ChannelItems};
MenuItem g_menuSquadMate2ChannelItems[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptStatus3, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate2Channel = {.state = {0x0}, .title = 0, .word08 = 0x2, .count = {6}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate2ChannelItems};
MenuItem g_menuCommandPoint42Items[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptStatus4, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptEngageAtWill2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget2, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuCommandPoint42 = {.state = {0x0}, .title = 0, .word08 = 0x3, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuCommandPoint42Items};
MenuItem g_menuCommandPoint52Items[16] = {{0x3, 0, RT_Menu_CycleItem, &g_menuOptStatus5, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptEngageAtWill2, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget2, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuCommandPoint52 = {.state = {0x0}, .title = 0, .word08 = 0x4, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuCommandPoint52Items};
MenuItem g_menuSquadMate6ChannelItems[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate6Channel = {.state = {0x0}, .title = 0, .word08 = 0x6, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate6ChannelItems};
MenuItem g_menuSquadMate5ChannelItems[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate5Channel = {.state = {0x0}, .title = 0, .word08 = 0x5, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate5ChannelItems};
MenuItem g_menuSquadMate4ChannelItems[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate4Channel = {.state = {0x0}, .title = 0, .word08 = 0x4, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate4ChannelItems};
MenuItem g_menuSquadMate3ChannelItems[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate3Channel = {.state = {0x0}, .title = 0, .word08 = 0x3, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate3ChannelItems};
MenuItem g_menuSquadMate2Channel2Items[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate2Channel2 = {.state = {0x0}, .title = 0, .word08 = 0x2, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate2Channel2Items};
MenuItem g_menuSquadMate1Channel2Items[16] = {{0x5, 0, RT_Menu_CycleItem, &g_menuOptAttackMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptFlankMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptDefendMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptScoutMyTarget, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptGetToCover, 0x0}, {0x5, 0, RT_Menu_CycleItem, &g_menuOptReturnToFormation, 0x0}, {0x6, 0, 0, 0, 0x0}, {0x3, 0, 0, 0, 0x0}};
Menu g_menuSquadMate1Channel2 = {.state = {0x0}, .title = 0, .word08 = 0x1, .count = {7}, .selected = {0x0}, .check = {RT_Menu_FillSlotEntry}, .items = g_menuSquadMate1Channel2Items};
MenuOption g_menuOptCurrentForm = {0x3, 0x0, &g_menuFormationList, 0x0, 0x0, RT_Group_OwnProfile, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptStatus = {0x3, 0x0, &g_menuSquadOrderList, 0x0, 0x0, RT_Menu_SlotState, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptStatus2 = {0x3, 0x0, &g_menuUnitStateList, 0x1, RT_Menu_SetRecordRoutine, RT_Unit_SlotOrder, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptStatus3 = {0x3, 0x0, &g_menuUnitStateList, 0x2, RT_Menu_SetRecordRoutine, RT_Unit_SlotOrder, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptStatus4 = {0x3, 0x0, &g_menuUnitStateList, 0x3, RT_Menu_SetRecordRoutine, RT_Unit_SlotOrder, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptStatus5 = {0x3, 0x0, &g_menuUnitStateList, 0x4, RT_Menu_SetRecordRoutine, RT_Unit_SlotOrder, 0x0, 0x0, 0x0, 0x0};
MenuOption g_menuOptEchelonLeft = {0x2, 0x0, &g_menuEmptyList, 0x0, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptEchelonRight = {0x2, 0x0, &g_menuEmptyList, 0x1, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptLineAbreast = {0x2, 0x0, &g_menuEmptyList, 0x2, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptLineAstern = {0x2, 0x0, &g_menuEmptyList, 0x3, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptVForm = {0x2, 0x0, &g_menuEmptyList, 0x4, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptWedge = {0x2, 0x0, &g_menuEmptyList, 0x5, 0x0, 0x0, 0x0, RT_Menu_SetProfile, 0x0, 0x0};
MenuOption g_menuOptFlankMyTarget = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetState2D, 0x0, 0x0};
MenuOption g_menuOptScoutMyTarget = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Debug_SlotAttack, 0x0, 0x0};
MenuOption g_menuOptGetToCover = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetMode2, 0x0, 0x0};
MenuOption g_menuOptAttackMyTarget = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetState22, 0x0, 0x0};
MenuOption g_menuOptEngageAtWill2 = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Debug_SlotState1, 0x0, 0x0};
MenuOption g_menuOptReturnToFormation = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetMode3, 0x0, 0x0};
MenuOption g_menuOptDefendMyTarget = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetState47, 0x0, 0x0};
MenuOption g_menuOptFlankMyTarget2 = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_Model_CopyTag, 0x0, 0x0, RT_Menu_SetMode6, 0x0, 0x0};
MenuOption g_menuOptMessageLine1 = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_HudObj_FillFirst, 0x0, 0x0, RT_Mission_ClearRow, 0x0, 0x0};
MenuOption g_menuOptMessageLine2 = {0x2, 0x0, &g_menuEmptyList, 0x0, RT_HudObj_FillSecond, 0x0, 0x0, RT_Mission_ClearObjective, 0x0, 0x0};
MenuOption g_menuOptMessageLine3 = {0x2, 0x0, &g_menuEmptyList, 0x2, RT_HudObj_FillThird, 0x0, 0x0, RT_Mission_ClearRowB, 0x0, 0x0};
MenuList0 g_menuEmptyList = {0, 0};
