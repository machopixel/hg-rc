#include "../world/grid_free_2.h"
#include "../debug/mono_clear.h"
#include "../gear/sound_pan.h"
#include "hud_save.h"
#include "../input/input_setup.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../world/hg_heap.h"
#include "net_send.h"
#include "../files/crt_f.h"
#include "../world/mono_clear.h"
#include "../input/input_command.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/units.h"
#include "../crt/crt_f_4.h"
#include "../hud/hud_save.h"
#include "net_on_11.h"
#include "../sound/sound_pan.h"
static const char g_sndNameMechUdon[12] = "MECHUDON";  /* "MECHUDON" (was 0x1013ad58) */
static const char g_netFmtChat[8] = "%s: %s";  /* "%s: %s" (was 0x1013ad50) */

// FUNCTION: HGSIM 0x1003ff72
void __cdecl Net_OnChat(void *obj, int idx)
{
    char text[0x64];

    if (g_w34NetOver != 0)          /* 1.2 (0x10033860): ignored once the game is over */
        return;

    if (UNIT(idx) == NULL)
        return;
    U8(obj, 0x51) = 0;
    Crt_SPrintf(text, g_netFmtChat, UNIT(idx)->name, (char *)obj + 2);
    Hud_ShowMessage(text, g_statusText, 0x43e, 0x32);
    Sound_PlayNamedSlot(g_sndNameMechUdon, 0, 0, 5, 0x32);
}
