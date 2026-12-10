#include "../files/settings_set.h"
#include "../util/access.h"
#include "../fx/fx_step.h"
#include "../hud/fx_draw.h"
#include "detail.h"
#include "../data/mono.h"
#include "../data/state9.h"
#include "view_draw.h"
#include "view_switch_2.h"
#include "view_switch_3.h"

// FUNCTION: HGSIM 0x100999bc
void __cdecl View_SwitchToMap(void)
{
    g_viewModes.saved = g_viewModes.display;
    g_viewModes.display = 4;
    if (g_gameMode <= 2)
        View_Draw();
    else if (g_gameMode == 4 && g_modeRequest <= 2)
        View_SwitchMode();
}
