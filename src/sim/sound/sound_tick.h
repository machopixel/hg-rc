#ifndef HG_SIM_SOUND_SOUND_TICK_H
#define HG_SIM_SOUND_SOUND_TICK_H
#include <stdint.h>
#include "../misc/debug_unit.h"

/* Runs 0x10039c00(); then, when [0x1015dc78] >= [0x109f4228] (signed), sets [0x109f4228] = [0x1015dc78] + 0x389. */
void __cdecl Sound_TickTimer(void);

/*
 * Runs Music_StopCd(), Cd_Shutdown() and 0x1003a052(), then 0x1004724c(0x10132220, [0x1015d1b8]) and finally
 * HeapFree(game heap [0x1017b8f8], 1, [0x1015d1b8]).
 */
void __cdecl Audio_Shutdown(void);

#endif
