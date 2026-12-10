#include "../data/gameconfig.h"
#include "../gear/anim_fall.h"
#include "../data/units.h"
#include "../misc/fns.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "net_object.h"
#include "net_set.h"





#define OBJECT(i) PTRTAB(i)

#define FLAG(o) (g_groups[(o)->group.u32].notLocal)

// FUNCTION: HGSIM 0x10041e61
void __cdecl Net_SetPlayerFlags(void)
{
    uint32_t mode;
    int32_t i;

    if (g_netActive == 0)
        return;
    (OBJECT(g_playerSelf))->flags.u16 &= 0xB7FF;
    mode = g_netGame->players[(uint32_t)Net_PlayerOfObject(g_playerSelf)].side;
    for (i = 0; i < g_netGame->playerCount; i++) {
        NetGamePlayer *rec = &g_netGame->players[(uint32_t)i];
        UnitPtr obj = OBJECT(rec->object);

        if (GAMECFG->teams != 0)
            FLAG(obj) = rec->side == mode ? 0 : 1;
        else
            FLAG(obj) = obj->number.u32 == g_playerSelf ? 0 : 1;
    }
    for (i = 0; i < g_unitCount; i++) {
        UnitPtr obj = OBJECT(i);

        obj->at160 = 0;
        obj->at164 = 0;
        if ((mode == 0 && FLAG(obj) == 0) || (mode == 1 && FLAG(obj) == 1))
            obj->at168 = &g_netGame->sideCount[1];
        else
            obj->at168 = &g_netGame->sideCount[0];
    }
    g_ownSide = (OBJECT(g_playerSelf))->group.u32;
    if (g_netGame->sideCount[0] != 0 || g_netGame->sideCount[1] != 0)
        GAMECFG->regenerate = 1;
    g_netSetupDone = 1;
}
