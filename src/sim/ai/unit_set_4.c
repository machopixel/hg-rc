#include "audio_get.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../sound/gdi_set.h"
#include "../data/settings.h"

// FUNCTION: HGSIM 0x10017b3e
void __cdecl Unit_SetSpeed(UnitPtr obj, uint32_t value)
{
    GearPtr block = obj->gearRec;

    obj->at23e.u32 = value;
    block->speedMode = 1;
}
