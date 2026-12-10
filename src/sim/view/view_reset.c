#include "view_reset.h"
#include "../util/access.h"
#include "../data/mono.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x1009bd47
void __cdecl View_ResetMode(void)
{
    g_viewModes.saved = 0;
    g_viewModes.display = 0;
}
