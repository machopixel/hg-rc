#include "../fx/fx_new.h"
#include "../fx/fx_switch.h"
#include "../fx/data_unscramble.h"
#include "../render/light_set_2.h"
#include "../weapon/weapon_set.h"
#include "../fx/fx_step_2.h"
#include "../fx/fx_step.h"
#include "../render/render_draw_2.h"
#include "detail.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/texts.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "view_cycle.h"

// FUNCTION: HGSIM 0x1009b2b4
void __cdecl View_CycleMode(void)
{
    if ((int32_t)((uint32_t)g_gameMode) <= 2 && (int32_t)((uint32_t)g_modeRequest) <= 2) {
        g_modeRequest = (int32_t)(uint32_t)(((uint32_t)g_gameMode) + 1);
        g_modeRequest = (int32_t)(uint32_t)((uint32_t)((int32_t)((uint32_t)g_modeRequest) % 3));
    }
}

// FUNCTION: HGSIM 0x1009c710
void __cdecl View_SetReadoutTexts(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        void **b = g_viewBlock.slots[i].view.readout;     /* the three views' readouts (modes 1, 2, 4) */

        b[0] = (void *)g_text.x;
        b[1] = g_objectBlockA[0];
        b[2] = (void *)g_text.r;
        b[3] = g_objectBlockB;
        b[4] = (void *)g_text.bearing3;
        b[5] = g_objectBlockC;
        b[7] = (void *)g_text.m;
        b[8] = (void *)g_text.km;
    }
}
