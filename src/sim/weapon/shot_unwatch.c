#include "../fx/shot_unwatch.h"
#include "../util/access.h"
#include "../data/shots.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "shot_unwatch.h"

#define SELECTED ((int32_t)g_shotWatch.watched)

// FUNCTION: HGSIM 0x100258d7
void *__cdecl Shot_UnwatchMissile(void)
{
    if (SELECTED != -1 && g_shots[SELECTED].watched.u != 0)
        return ((uint8_t *)g_missileView.from);
    g_shotWatch.watched = (uint32_t)(int32_t)(-1);
    return 0;
}

// FUNCTION: HGSIM 0x1002590c
int __cdecl Shot_WatchMissile(void)
{
    if (((int32_t)g_shotWatch.bigMissile) > 0 && g_shots[((int32_t)g_shotWatch.bigMissile)].active.u != 0
        && g_shots[((int32_t)g_shotWatch.bigMissile)].owner.u == g_playerSelf) {
        g_shotWatch.watched = (uint32_t)(int32_t)(((int32_t)g_shotWatch.bigMissile));
        g_shots[((int32_t)g_shotWatch.bigMissile)].watched.u = 1;
        return 1;
    }
    g_shotWatch.watched = (uint32_t)(int32_t)(-1);
    return 0;
}
