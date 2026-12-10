#include "../ai/game_shutdown.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../ai/display_restart.h"
#include "../core/poly_free.h"
#include "../util/access.h"
#include "net_send.h"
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
#include "net_on_5.h"
#include "../world/part_attach.h"

// FUNCTION: HGSIM 0x10041247
void __cdecl Net_OnSlotMessage(const uint8_t *msg)
{
    UnitPtr rec = PTRTAB(msg[2]);

    if (g_w34NetOver != 0)          /* 1.2 (0x10034eef): ignored once the game is over */
        return;

    if (rec == 0)
        return;
    if (rec->number.u32 == g_playerSelf)
        return;
    if (rec->driver.u32 == 3 && rec->owner.u32 == g_playerSelf)
        return;
    Part_Attach(rec->gearRec, U32(msg, 3), 0);
    Node_Update(NPTR((rec->node)));
}
