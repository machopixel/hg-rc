#ifndef HG_SIM_HUD_HUDOBJ_NEXT_H
#define HG_SIM_HUD_HUDOBJ_NEXT_H
#include <stdint.h>
#include "../util/access.h"
#include "../view/screen_types.h"
#include "../view/view.h"

void __cdecl HudObj_NextMode(HudPtr obj);

void __cdecl Hud_SavePanelModes(void);

#endif
