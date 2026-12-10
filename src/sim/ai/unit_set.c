#include "tar_entry.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"

// FUNCTION: HGSIM 0x100c3702
void __cdecl Unit_SetJumpjetForward(UnitPtr obj, int value)
{
    obj->control->jumpjetFireForward = (uint8_t)value;
    obj->control->jumpjetFireBackward = (uint8_t)((int16_t)value == 0);
}
