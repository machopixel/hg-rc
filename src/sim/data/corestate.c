/* The game clock's own state (corestate.h): starting values as in 1.2's data; members not named start at zero. */
#include "corestate.h"

GameClock g_clock = {
    .closed = -1,
    .gameClock = -1,
    .mainTimer = -1,
    .auxTimer = -1,
};
