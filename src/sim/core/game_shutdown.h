#ifndef HG_SIM_CORE_GAME_SHUTDOWN_H
#define HG_SIM_CORE_GAME_SHUTDOWN_H
#include <stdint.h>
#include "../ai/game_shutdown.h"

/*
 * Shutdown sequence: 0x1008a5e3(), Poly_FreeBuffers(), the renderer's LastDevice (the original: the slot 0x109e3d2c when set);
 * then frees the block [0x1015e534] with HeapFree
 * (if set), clears [0x1015e538] and calls Display_Restart().
 */
void __cdecl Game_Shutdown(void);

#endif
