#include "../gear/input_reload.h"
#include "../util/access.h"
#include "../crt/crt_get_2.h"
#include "../hud/hud_draw_8.h"
#include "input_set.h"
#include "../data/input.h"
#include "../platform/drivers.h"
#include "input_add_2.h"
#include "input_reload.h"
#include "../misc/gamekey_load.h"

// FUNCTION: HGSIM 0x1005ae58
NodePtr __cdecl Tree_FindByNameUpper(NodePtr a, char *b)
{
    Crt_StrUpper(b);
    return Tree_FindByName(a, (const char *)(b));
}

// FUNCTION: HGSIM 0x1005502a
void __cdecl Input_Reload(void)
{
    Input_LoadMaps();
    GameKey_LoadMap();
    Input_DriverFlush(g_inputMaps.devices.driver[g_inputMaps.keyboard]);
}
