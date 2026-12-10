#include "settings_get_2.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x100987e6
uint32_t __cdecl Settings_GetWord64(uint32_t unused)
{
    return SETREC->at064;
}
