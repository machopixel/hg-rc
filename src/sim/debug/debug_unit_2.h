#ifndef HG_SIM_DEBUG_DEBUG_UNIT_2_H
#define HG_SIM_DEBUG_DEBUG_UNIT_2_H
#include <stdint.h>
#include "../ai/audio_mission.h"

/* mode = Debug_FixUnitMode(dword at 0x1015d100); when mode is not negative calls Menu_SetState22(mode, 0). */
void __cdecl Debug_UnitMode2(void);

/* Same with Menu_SetMode3 as the second call. */
void __cdecl Debug_UnitMode3(void);

#endif
