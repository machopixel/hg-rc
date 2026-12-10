/* State of the AI code that only src/sim/ai uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_AISTATE_H
#define HG_SIM_DATA_AISTATE_H

#include <stdint.h>

/* How the current AI order is stepped (Ai_StartOrder, Ai_OrderStep). */
typedef struct AiOrderSteps {
    uint32_t maneuverPick;      /* (1.2 0x1014c85c) */
    uint32_t byRecord;
    uint32_t byTime;
    uint32_t byManeuver;
} AiOrderSteps;

/* The move of the player's own unit (the unit move's landing, stance and timer steps). */
typedef struct OwnMove {
    uint32_t noise;             /* starts as 1 (1.2 0x101191e0) */
    uint32_t unitHit;           /* the own unit moved into something (1.2 0x10148e18) */
    uint32_t done;              /* cleared when the move of the own unit is cut short (1.2 0x10148e40) */
    uint32_t frameCounter;      /* (1.2 0x10148e44) */
} OwnMove;

/* The unit groups' bookkeeping (Group_AddRecord, Group_FindName, Group_SetRecords, Target_SideOf). */
typedef struct GroupBook {
    int32_t count;              /* (1.2 0x1013183c) */
    int32_t words[8];           /* (1.2 0x107c95a0) */
} GroupBook;

extern AiOrderSteps g_aiOrderSteps;
extern OwnMove g_ownMove;
extern GroupBook g_groupBook;

#endif
