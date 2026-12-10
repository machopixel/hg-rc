#include "../files/settings_get.h"
#include "../util/access.h"
#include "../render/light_set.h"
#include "detail.h"
#include "../data/state9.h"
#include "view_is.h"

// FUNCTION: HGSIM 0x1009b2eb
int __cdecl View_IsMap(void)
{
    return ((u32a)g_gameMode) == 4;
}
