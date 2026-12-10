#include "../ai/entry_collect.h"
#include "../data/hudobject.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "../net/sky_set.h"
#include "../misc/menu_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../hud/screen_state.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "sky_set.h"
#include "sky_set_2.h"
#include "sky_tick.h"

// FUNCTION: HGSIM 0x1003ca04
void __cdecl Sky_Tick(void)
{
    int32_t pick = 3;
    int32_t phase;
    int32_t i;

    if ((HUD_PANEL(0))->word6.s16 >= 1 && g_entryBlock.word == 1) {
        Sky_SetNight(0, 0);
        g_entryBlock.word = 0;
    }
    if (g_day.phaseQuick < 2) {
        g_day.phaseQuick = (int32_t)(u32a)(((u32a)g_day.phaseQuick) + 1);
        g_entryBlock.on = 0;
        return;
    }
    if (((s32a)g_simTime) < (*(s32a *)&g_entryBlock.on))
        return;
    g_entryBlock.on = g_simTime + 0x712;
    phase = (int32_t)((uint32_t)(((s32a)g_simTime) / 0xb5) + ((u32a)g_day.timeStart)) % g_dayLength;
    if (phase < g_day.time) {
        g_dayCount = (int32_t)(u32a)(((u32a)g_dayCount) + 1);
        g_dayCount = (int32_t)(u32a)((uint32_t)(g_dayCount % g_yearDays));
    }
    g_day.time = (int32_t)(u32a)((uint32_t)phase);
    for (i = 0; i <= 3; i++) {
        if (g_day.time >= ((s32a *)g_day.multiples)[i])
            pick = i;
    }
    Sky_SetPhase(pick);
}
