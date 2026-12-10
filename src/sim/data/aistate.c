/* State of the AI code (aistate.h): starting values as in 1.2's data; members not named start at zero. */
#include "aistate.h"

AiOrderSteps g_aiOrderSteps;
OwnMove g_ownMove = {
    .noise = 0x1,
};
GroupBook g_groupBook;
