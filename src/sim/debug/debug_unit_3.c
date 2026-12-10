#include "../ai/radio_expire.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "debug_fix.h"
#include "../sound/menu_set.h"
#include "../ai/image_free.h"
#include "../ai/image_load.h"
#include "../sound/mono_clear.h"
#include "../menu/menu_set_2.h"
#include "../fx/fx_free.h"
#include "../world/node_find.h"
#include "../world/node_world.h"
#include "fns.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/mat3x4_invert.h"
#include "../sound/gdi_set.h"
#include "../util/access.h"
#include "../../platform/music.h"
#include "../sound/mono_show.h"
#include "../ai/unit_pick.h"
#include "../files/camera_mode.h"
#include "../fx/fx_step.h"
#include "../ai/ai_state_2.h"
#include "../files/crt_str.h"
#include "../data/mono.h"
#include "../data/readout.h"
#include "../data/radio.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "debug_unit_3.h"
#include "../menu/menu_set_3.h"

// FUNCTION: HGSIM 0x10010b92
void __cdecl Debug_UnitMode6(void)
{
    int mode = Debug_FixUnitMode((int)g_debugUnitMode);

    if (mode >= 0)
        Menu_SetMode6(mode, 0);
}
