#ifndef HG_SIM_HUD_HUDOBJ_HIDE_H
#define HG_SIM_HUD_HUDOBJ_HIDE_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/hudobj_hide.h"

/* Sets the 16-bit field obj+4 to 0. */
void __cdecl HudObj_Hide(HudPtr obj);

#endif
