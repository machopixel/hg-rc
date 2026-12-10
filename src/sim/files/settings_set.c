#include "cache_load.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "../data/state9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100b5bcb
void __cdecl Settings_SetModel(uint32_t unused, uint32_t value)
{
    (void)unused;
    g_modelLoaded = 1;
    SETREC->model = value;
}
