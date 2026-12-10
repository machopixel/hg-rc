#ifndef HG_SIM_HUD_COCKPIT_BEGIN_H
#define HG_SIM_HUD_COCKPIT_BEGIN_H
#include <stdint.h>
#include "../routines.h"
#include "../world/obj_bounds.h"

/* init: a gear kind's set-up routine (Gear_Init) */
/*
 * 0x1009bd47() when byte 9 of [0x1017b8c4] is set or [0x1015ec58] is 0; then for the 30 objects at 0x109e88e0 the
 * function at +0x108 (when set) on the object, and HeapFree([0x1017b8f8], 1, object); AnimPlayer_ReleaseOne(-1); returns
 * HeapFree([0x1017b8f8], 1, [0x1015dc2c]).
 */
int __cdecl Cockpit_Begin(void);

#endif
