#ifndef HG_SIM_SOUND_RADIO_FREE_2_H
#define HG_SIM_SOUND_RADIO_FREE_2_H
#include <stdint.h>
#include "../misc/fx_spawn.h"

/*
 * Walks the chain that starts at the dword at obj+0x67 of the object pointed to by 0x1015d528 (an unaligned
 * pointer field) and releases each node with Radio_FreeEntry, which returns the next node.
 */
void __cdecl Radio_FreeAll(void);

/* Returns Radio_Queue(a, 0, -1). */
int __cdecl Radio_QueueOne(void *a);

#endif
