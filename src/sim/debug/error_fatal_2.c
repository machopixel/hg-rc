#include "../hud/ai_choose.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../crt/crt_c.h"
#include "../../platform/plat.h"
#include "fns.h"
#include "../world/sceneobj_reset.h"
#include "../ai/ai_find.h"
#include "../files/array_binary.h"
#include "../files/ai_partner.h"
#include "../ai/ai_pending.h"
#include "../world/sceneobj_frame.h"
#include "../util/access.h"
#include "../ai/clock_aux.h"
#include "../view/view.h"
#include "../ai/audio_mission.h"
#include "../hud/hudobj_set_2.h"
#include "../ai/game_shutdown.h"
#include "../ai/input_close.h"
#include "../menu/rect_scale.h"
#include "../ai/ai_check.h"
#include "../files/node_set.h"
#include "../world/str_compare.h"
#include "../crt/crt_get_2.h"
#include "../files/cache_compare.h"
#include "../world/keyboard_flush.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../core/clock_aux.h"
#include "../core/game_shutdown.h"
#include "error_fatal_2.h"
#include "error_format.h"
#include "../input/input_close.h"
#include "../platform/window_after.h"
static const char g_errorTitle[24] = "Heavy Gear Fatal Error";  /* "Heavy Gear Fatal Error" (was 0x1015146c) */

// FUNCTION: HGSIM 0x100bc47e
void __cdecl Error_Fatal(const char *code)
{
    char *text;

    Game_Shutdown();
    text = Error_Format((const char *)g_fatalTexts[0], code);
    Clock_Close();
    Input_CloseAll();
    /* ShowCursor loop, ShowWindow(SW_SHOWMINNOACTIVE) and MessageBoxA: SDL3 */
    Plat_CursorVisible(1);
    Plat_WindowShow(Plat_GameWindow(), PLAT_SHOW_MINIMIZE);
    Plat_MessageBox(0, text, g_errorTitle, 0x12010);
    Window_AfterMessageNone();
    W6G_CALL_100ff3b0(0xff);
}

// FUNCTION: HGSIM 0x100bc535
char *__cdecl Error_Text(const char *code)
{
    char *text = Error_Format((const char *)g_fatalTexts[1], code);

    g_errorLastCode = 0;
    return text;
}
