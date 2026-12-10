#include "mission_clear.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/missions.h"
#include "../data/hud.h"

// FUNCTION: HGSIM 0x10013e3c
int __cdecl Unit_PushOrder(UnitPtr obj, void *unused)
{
    uint32_t v = (uint32_t)obj->orderState.u16 | ((uint32_t)obj->partnerKey.u16 << 16);

    (void)unused;
    obj->at180[0] = v;
    if (obj->at198 == 0)
        obj->at198 = 1;
    return 1;
}
