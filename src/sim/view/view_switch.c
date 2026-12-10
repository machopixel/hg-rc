#include "../fx/fx_step_2.h"
#include "../fx/fx_step.h"
#include "../util/access.h"
#include "view.h"
#include "../sound/gdi_set.h"
#include "../crt/crt_c.h"
#include "../crt/crt_str_2.h"
#include "../hud/fx_draw.h"
#include "../data/mono.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../hud/hud_colour.h"
#include "view_draw.h"
#include "view_switch.h"
#include "view_switch_3.h"

#define MODE g_gameMode
#define REQUEST g_modeRequest

/*
 * The common part of the two switches; `view` is stored to [0x1015d1c8] after the old value went to
 * [0x1015d104]. Returns -1 when nothing was applied, else what Hud_ColourBlock returned.
 */
static int32_t SwitchView(uint32_t view, int32_t flip, int *applied)
{
    ViewLayout *entry;
    AnimPair *sub;

    *applied = 0;
    if (MODE <= 2) {
        View_SwitchMode();
        if (MODE > 2)
            return 0;
        if (MODE != 0) {
            g_viewModes.saved = g_viewModes.display;
            g_viewModes.display = view;
        }
        entry = g_viewModeLayouts[MODE];
        if (entry == 0)
            return 0;
        sub = entry->pair;
        if (sub == 0)
            return 0;
        if (g_viewModes.saved != g_viewModes.display)
            Pair_Start(sub);
        *applied = 1;
        return Hud_ColourBlock(flip, entry, sub, 0);
    }
    if (MODE == 4 && REQUEST <= 2)
        View_SwitchMode();
    return 0;
}

// FUNCTION: HGSIM 0x1009b99b
void __cdecl View_Switches(void)
{
    int applied;

    if (SwitchView(1, 0, &applied) == 0 && applied)
        View_Draw();
}

// FUNCTION: HGSIM 0x1009bc94
void __cdecl View_SwitchTo3(void)
{
    int applied;

    SwitchView(3, 1, &applied);
}

