#include "../misc/fns_100d.h"
#include "../data/records10.h"
#include "weapon_is.h"

// FUNCTION: HGSIM 0x100d5c9b
int __cdecl Weapon_IsSpecialKind(int value)
{
    return value == 0x1b || value == 0x2a || value == 0x29;
}
