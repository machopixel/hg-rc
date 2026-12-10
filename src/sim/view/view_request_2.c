#include "../util/access.h"
#include "../data/views.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "view_request_2.h"

// FUNCTION: HGSIM 0x1009b30f
void __cdecl View_RequestMode(int v)
{
    if (g_gameMode == v)
        return;
    if (g_gameMode <= 2 && v <= 2) {
        g_modeRequest = v;
        return;
    }
    if (g_gameMode <= 2) {
        g_modeRequest = 3;
        return;
    }
    g_modeRequest = 5;
    g_viewModes.previous = (uint32_t)(int32_t)(v);
}
