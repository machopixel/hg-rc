#include "../view/view.h"
#include "../data/hudobject.h"
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "hudobj_next.h"

// FUNCTION: HGSIM 0x10077fd8
void __cdecl HudObj_NextMode(HudPtr obj)
{
    obj->mode.u32 += 1;
    if (obj->mode.u32 == 0xe)
        obj->mode.u32 = 0;
}

// FUNCTION: HGSIM 0x10078177
void __cdecl Hud_SavePanelModes(void)
{
    g_hudPanelValues[1] = (HUD_PANEL(11))->mode.u32;
    *(g_hudPanelValues) = (HUD_PANEL(2))->mode.u32;
    g_hudPanelValues[2] = (HUD_PANEL(18))->mode.u32;
    g_hudPanelValues[3] = (HUD_PANEL(22))->mode.u32;
    g_hudPanelValues[4] = (HUD_PANEL(27))->mode.u32;
    g_hudPanelValues[5] = (HUD_PANEL(28))->mode.u32;
    g_hudPanelValues[6] = (HUD_PANEL(29))->mode.u32;
}
