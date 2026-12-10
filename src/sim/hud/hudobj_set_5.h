#ifndef HG_SIM_HUD_HUDOBJ_SET_5_H
#define HG_SIM_HUD_HUDOBJ_SET_5_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/debris_find.h"

/* dword p+0xc = value. */
void __cdecl HudObj_SetWordC(HudPtr p, uint32_t value);

#endif
