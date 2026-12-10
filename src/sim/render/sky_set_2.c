#include "../misc/menu_key.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../world/node_free.h"
#include "../weapon/obj_box.h"
#include "../gear/gear_eject.h"
#include "../input/input_setup.h"
#include "../util/access.h"
#include "../data/menu.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "palette_set_5.h"
#include "sky_set_2.h"
#include "../sound/radio_send.h"

// FUNCTION: HGSIM 0x1003cbb3
void __cdecl Sky_SetNight(uint32_t unused, int mode)
{
    (void)unused;
    if ((*(s32a *)&g_entryBlock.word) == mode)
        return;
    if (mode == 1) {
        if ((HUD_PANEL(0))->word6.s16 < 1) {
            g_entryBlock.word = 1;
            g_day.flag = 0;
            Palette_SetBase(0xc, 0xb5);
            g_lighting.colourR = 0x4b;
            g_lighting.colourG = 0xff;
            g_lighting.colourB = 0x4b;
            Radio_SendOrder(0, 1);
        }
    } else if (mode == 0) {
        g_day.flag = 1;
        g_skyPhase = (int32_t)(u32a)(0xffffffffu);
        g_entryBlock.on = 0;
        g_lighting.colourR = 0xff;
        g_lighting.colourG = 0xff;
        g_lighting.colourB = 0xff;
    }
}
