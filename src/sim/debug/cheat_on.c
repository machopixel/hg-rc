#include "../view/camera_mode.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/units.h"
#include "../view/camera_reset.h"
#include "../view/camera_path.h"
#include "../view/camera_path_2.h"
#include "../view/camera_ground.h"
#include "../misc/fns_1004.h"
#include "../ai/clock_aux.h"
#include "../core/clock_reset.h"
#include "../gear/sound_play.h"
#include "../net/hud_save.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../view/mat3x4_invert.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../world/keyboard_flush.h"
#include "../data/camera.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "cheat_matches.h"
#include "cheat_on.h"
#include "cheat_type.h"
#include "../hud/hud_save.h"
#include "../view/state.h"

/* One code of 0x100488a3: the text that is shown with label [0x109b98c0]. */
static void ShowCode(const void *text)
{
    Hud_ShowMessage((const char *)text, g_statusText, 0x16a, 0x32);
}

static int Matches(const void *code)
{
    return Cheat_Matches((const char *)code);
}

// FUNCTION: HGSIM 0x100488a3
void __cdecl Cheat_OnKey(uint32_t key)
{
    if (g_codeTableLoaded == 0) {
        g_codeTableLoaded = 1;
        Cheat_DecodeTexts();
    }
    if (Cheat_TypeKey((short)key) == 0)
        return;
    if (Matches(CHEAT(0)->code)) {
        STATS->cheated = 1;
        if (GAMECFG->at001 == 0) {
            GAMECFG->at001 = 1;
            ShowCode(CHEAT(0)->on);
        } else {
            GAMECFG->at001 = 0;
            ShowCode(CHEAT(0)->off);
        }
        return;
    }
    if (Matches(CHEAT(1)->code)) {
        STATS->cheated = 1;
        if (GAMECFG->at000 == 0) {
            GAMECFG->at000 = 1;
            ShowCode(CHEAT(1)->on);
        } else {
            GAMECFG->at000 = 0;
            ShowCode(CHEAT(1)->off);
        }
        return;
    }
    if (Matches(CHEAT(2)->code)) {
        g_debugTestTextures = (uint32_t)((int32_t)(g_debugTestTextures + 1u) % 2);
        if (GAMECFG->heatTracking == 0) {
            GAMECFG->heatTracking = 1;
            ShowCode(CHEAT(2)->on);
        } else {
            GAMECFG->heatTracking = 0;
            ShowCode(CHEAT(2)->off);
        }
        return;
    }
    if (Matches(CHEAT(3)->code))
        return;
    if (Matches(CHEAT(5)->code))
        return;
    if (Matches(CHEAT(7)->code)) {
        STATS->cheated = 1;
        g_cheatUsed = 1;
        return;
    }
    if (Matches(CHEAT(8)->code))
        return;
    if (Matches(CHEAT(9)->code))
        return;
    if (Matches((const void *)(uintptr_t)(CHEAT(10)->code)))
        return;
    if (Matches((const void *)(uintptr_t)(CHEAT(11)->code))) {
        STATS->cheated = 1;
        Camera_SetMode(2);
        g_readoutPending = 1;
        ShowCode((const void *)(uintptr_t)(CHEAT(11)->on));
        return;
    }
    if (Matches((const void *)(uintptr_t)(CHEAT(12)->code))) {
        g_hudAltLabels = g_hudAltLabels ^ 1u;
        return;
    }
    if (Matches((const void *)(uintptr_t)(CHEAT(13)->code)))
        return;
    if (Matches((const void *)(uintptr_t)(CHEAT(14)->code)))
        return;
    if (Matches((const void *)(uintptr_t)(CHEAT(15)->code))) {
        g_mono.countFrames = g_mono.showFrameRate == 0;
        g_mono.showFrameRate = g_mono.showFrameRate == 0;
    }
}
