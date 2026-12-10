#include "../ai/game_shutdown.h"
#include "../data/units.h"
#include "../ai/display_restart.h"
#include "poly_free.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "../misc/plugin_load.h"
#include "../hud/camera_pop.h"
#include "../world/node_set.h"
#include "../sound/sdl_sound.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "game_shutdown.h"
#include "../render/display_restart.h"
#include "../world/cell_move.h"
#include "../world/poly_free.h"

// FUNCTION: HGSIM 0x100354ff
void __cdecl Game_Shutdown(void)
{
    World_FreeCells();
    Poly_FreeBuffers();
    LastDevice();       /* 1.2 tests that the plugin has the entry; the built-in renderer has it */
    if (g_bannerBlock != 0)
        Hg_HeapFree(g_heapCurrent, 1, (void *)g_bannerBlock);
    g_animLoaded = 0;
    Display_Restart();
}
