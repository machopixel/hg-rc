#ifndef HG_SIM_GEAR_GEAR_DESTROYED_H
#define HG_SIM_GEAR_GEAR_DESTROYED_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/cockpit_update.h"

/*
 * With p non-NULL and e = the dword at p: runs 0x1002c63a() when the dword at e+4 equals [0x1017b8c8]; then
 * Attach_Unlink(dword at e+0x154) and sets that dword to -1.
 */
void __cdecl Gear_Destroyed(GearPtr p);

#endif
