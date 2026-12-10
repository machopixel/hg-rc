#include "../ai/game_shutdown.h"
#include "../data/units.h"
#include "../ai/display_restart.h"
#include "../core/poly_free.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "../misc/plugin_load.h"
#include "../hud/camera_pop.h"
#include "../world/node_set.h"
#include "sdl_sound.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "sound_shutdown.h"

// FUNCTION: HGSIM 0x1003a052
int __cdecl Sound_Shutdown(void)
{
    uint32_t i;

    Music_Close();      /* 1.2 0x1002e0aa: frees its music stream [0x10131310] first (Music_Close: none open is fine) */
    if (g_soundDevice != 0)
        SndSdl_1003a548(&g_soundDevice);
    if (g_soundState == 0)
        return 0;
    for (i = 0; i < g_soundState->count; i++) {
        if (g_soundState->state[i] != 0)
            g_soundState->state[i] = 0;
    }
    Hg_HeapFree(g_heapCurrent, 1, g_soundState);
    g_soundState = 0;
    return 1;
}
