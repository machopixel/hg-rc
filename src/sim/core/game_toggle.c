#include "../world/cell_for.h"
#include "../../platform/plat.h"
#include "../../platform/picture.h"
#include "../menu/rect_scale.h"
#include "../world/world_reset.h"
#include "../fx/fade_release.h"
#include "../render/palette_set.h"
#include "../util/sound_window.h"
#include "../sound/music_resume.h"
#include "../ai/audio_mission.h"
#include "../misc/fns.h"
#include "../menu/light_enable.h"
#include "../menu/input_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_str_2.h"
#include "../sound/gdi_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "core.h"
#include "../files/crt_f.h"
#include "../ai/entry_collect.h"
#include "../hud/screen_state.h"
#include "../data/math.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/renderconst.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/strings9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "game_toggle.h"
#include "../input/input_key.h"
#include "../input/input_poll_2.h"
#include "../menu/screen_state.h"
#include "../platform/window_after.h"
#include "../sound/audio_mission.h"
#include "../sound/sound_window.h"

// FUNCTION: HGSIM 0x10086c32
void __cdecl Game_TogglePause(void)
{
    if (g_debugOverlay != 0) {
        if (g_simRunning != 0 && g_playerControls.key != 0) {
            Sound_WindowResume();
            g_playerControls.key = 0;
            g_debugOverlay = 0;
        } else if (g_netRole != 0 || Screen_State(5) != 0) {
            g_debugOverlay = 0;
        }
    }
    if (Screen_State(5) == 0 && g_window.active != 0 && g_debugOverlay == 0) {
        if (g_simRunning != 0) {
            Plat_CursorVisible(0);          /* the original's ShowCursor loop: SDL3 */
            g_window.mouse.cursorShown = 0;
            Window_AfterMessageNone(); /* "WinMain(3): pause_timer(false)": the debug print is empty */
            Timer_Pause(0x80, 0);
            Music_ResumeCall();
            Input_PollAllOn();
            g_simRunning = 0;
        }
        return;
    }
    if (g_simRunning != 0 || g_netRole != 0)
        return;
    if (g_debugOverlay != 0) {
        Sound_WindowPause();
        g_playerControls.key = 0;
    }
    if (Screen_State(5) == 0 && g_renderMode != 1) {
        Plat_CursorVisible(1);
        g_window.mouse.cursorShown = 1;
    }
    Window_AfterMessageNone(); /* "WinMain(4): pause_timer(TRUE)" */
    Timer_Pause(0x80, 1);
    Audio_MissionPause();
    Input_PollAllOff();
    g_simRunning = 1;
}
