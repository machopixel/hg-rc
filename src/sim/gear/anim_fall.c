#include "anim_fall.h"
#include "../data/units.h"
#include "../misc/fns.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"


// FUNCTION: HGSIM 0x1004f1df
int __cdecl Anim_FallGroup(int code)
{
    uint32_t c = (uint32_t)code & 0xFF;

    if (c <= 8)
        return 0;
    if (c >= 10 && c <= 13)
        return 1;
    if (c >= 14 && c <= 17)
        return 2;
    if (c >= 18 && c <= 21)
        return 3;
    return 4;
}
