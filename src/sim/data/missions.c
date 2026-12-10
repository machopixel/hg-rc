/* The mission objectives table (see missions.h). */
#include "missions.h"
   /* 0x104727a0..0x1096fb9f, all zero in the DLL's stored data */
const MissionRow g_missionRowNone;

typedef char MissionConditionSize[sizeof(MissionCondition) == 0xc ? 1 : -1];     /* the layout above */
typedef char MissionRowSize[sizeof(MissionRow) == 0x13f ? 1 : -1];     /* the layout above */
typedef char MissionSideSize[sizeof(MissionSide) == 0x4fc3a ? 1 : -1];     /* the layout above */
typedef char MissionTableSize[sizeof(MissionTable) == 0x4fd400 ? 1 : -1];     /* the layout above */
MissionTable g_missions = {0};
