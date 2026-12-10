#include "../hud/weapon_range.h"
#include "../data/units.h"
#include "../util/access.h"
#include "weapon_range.h"

// FUNCTION: HGSIM 0x100d6e99
double __cdecl Weapon_RangeOfSlot(UnitPtr obj)
{
    return (double)obj->range.current;
}
