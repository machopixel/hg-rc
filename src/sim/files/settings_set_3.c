#include "../fx/fx_new.h"
#include "../data/settings.h"
#include "../fx/fx_switch.h"
#include "../fx/data_unscramble.h"
#include "../render/light_set_2.h"
#include "../weapon/weapon_set.h"
#include "../fx/fx_step_2.h"
#include "../fx/fx_step.h"
#include "../render/render_draw_2.h"
#include "../view/detail.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/texts.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "settings_set_3.h"
#include "settings_set_5.h"
#include "../render/render_set_2.h"



// FUNCTION: HGSIM 0x100987fa
void __cdecl Settings_SetWord64(int unused, uint32_t value)
{
    (void)unused;
    SETREC->at064 = value;
}

// FUNCTION: HGSIM 0x10098881
int __cdecl Settings_GetShadows(int unused)
{
    (void)unused;
    return View_SetShadows(-1);
}

// FUNCTION: HGSIM 0x10098896
void __cdecl Settings_SetShadows(int unused, int value)
{
    (void)unused;
    View_SetShadows(value);
    SETREC->shadows = (uint32_t)value;
}

// FUNCTION: HGSIM 0x10098a18
void __cdecl Settings_SetDetail(int a, int b)
{
    Settings_SetEffects(a, b);
    Render_SetForceSubmit(a, b);
    SETREC->detail = (uint32_t)b;
}
