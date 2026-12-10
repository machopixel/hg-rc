#include "../gear/anim_is.h"
#include "../data/units.h"
#include "../data/missions.h"
#include "../data/crt.h"
#include "unit_clear_2.h"

// FUNCTION: HGSIM 0x10013e20
int __cdecl Unit_ClearOrders(UnitPtr obj, void *unused)
{
    (void)unused;
    obj->at198 = 0;
    return 1;
}
