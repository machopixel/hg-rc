/* State of the mission code that only src/sim/mission uses: were single globals of 1.2's data (1.2 addresses in
   the comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_MISSIONSTATE_H
#define HG_SIM_DATA_MISSIONSTATE_H

#include <stdint.h>

/* The mission's name records (Mission_SetData, NameRecord_Build, NameGroup_Ensure, Mission_FreeBlocks). */
typedef struct MissionNames {
    int32_t limit;              /* starts as 256 (1.2 0x10124558) */
    uint8_t *block;             /* (1.2 0x1014d470) */
    void *blockB;
    int32_t at;
    int32_t count;              /* (1.2 0x1014d4b4) */
    int32_t entries;            /* (1.2 0x1014df18) */
} MissionNames;

/* Per side: its data block and count (Mission_SetSideData, the objective code). */
typedef struct MissionSides {
    uint8_t *table[16];         /* (1.2 0x1014dc40) */
    uint32_t counts[16];        /* (1.2 0x1014dc80) */
} MissionSides;

extern MissionNames g_missionNames;
extern MissionSides g_missionSides;

#endif
