#include "../world/keyboard_flush.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/platform.h"
#include "cd_find.h"

// FUNCTION: HGSIM 0x10099510
uint32_t __cdecl Cd_FindDrive(void)
{
    if (g_cdDrive.letter != 0)
        return (uint32_t)(int32_t)(signed char)g_cdDrive.letter;
    g_cdDrive.count = 1;
    return 1;
}
