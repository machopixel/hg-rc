#ifndef HG_SIM_GEAR_GEAR_SAVE_H
#define HG_SIM_GEAR_GEAR_SAVE_H
#include "../util/access.h"
#include <stdint.h>
#include "../debug/debug_text.h"

/*
 * p points to a structure whose first dword is a pointer q (null: nothing); with n = the dword q[1] (a
 * signed index) of at most 0x19: the dword table 0x1017cf78 [n] = 0x1009db70(q[0x12]).
 */
void __cdecl Gear_SaveSpawnTree(GearPtr p);

#endif
