#ifndef HG_SIM_MISSION_MISSION_RESET_H
#define HG_SIM_MISSION_MISSION_RESET_H
#include <stdint.h>
#include "../debug/debug_select.h"

/* Calls Mono_Clear when dword 0x10a3ade8 is set, then Group_Renumber(i, 0) and Group_OrderNone(i) for i below g_missions.sideCount. */
void __cdecl Mission_ResetSides(void);

#endif
