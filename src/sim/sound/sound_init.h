#ifndef HG_SIM_SOUND_SOUND_INIT_H
#define HG_SIM_SOUND_SOUND_INIT_H
#include <stdint.h>
#include "../misc/menu_key.h"
#include "../util/access.h"

/*
 * Sets up the sound state: allocates the 0x374-byte block at [0x1015d0a4] from the game heap, zeroes it, stores the
 * voice count (at most 11) at +4, calls 0x1003a52b(0) and SoundCreate(0x109e369c, window), and resets the voice
 * slots. Returns 1, -1 when the block exists already, -3 when the allocation fails, -4 when no DirectSound object
 * was made (the block is freed again).
 */
int __cdecl Sound_Init(uint32_t voices, uint32_t window);

#endif
