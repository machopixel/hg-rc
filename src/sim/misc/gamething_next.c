#include "gamething_next.h"
#include "../util/access.h"
#include "../world/keyboard_flush.h"
#include "../data/world.h"
#include "../data/sim9.h"
#include "../debug/error_system.h"
static const char g_textTooManyGamethings[20] = "Too many gamethings";  /* "Too many gamethings" (was 0x10152500) */

// FUNCTION: HGSIM 0x100dc2d7
int __cdecl GameThing_NextIndex(void)
{
    int result = -1;

    if (g_slotTableCount < 0xfe) {
        result = g_slotTableCount;
        g_slotTableCount = (int32_t)(u32a)(((u32a)g_slotTableCount) + 1);
    } else {
        Error_System(0x2f, g_textTooManyGamethings, 0);
    }
    return result;
}
