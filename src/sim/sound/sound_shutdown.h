#ifndef HG_SIM_SOUND_SOUND_SHUTDOWN_H
#define HG_SIM_SOUND_SOUND_SHUTDOWN_H
#include <stdint.h>
#include "../ai/game_shutdown.h"

/*
 * When the dword at 0x109e369c is non-zero hands that record to 0x1003a548. Then, if the table at [0x1015d0a4] exists,
 * clears its dword slots (count at +4, slots from +0x54), frees it with HeapFree and returns 1; otherwise returns 0.
 */
int __cdecl Sound_Shutdown(void);

#endif
