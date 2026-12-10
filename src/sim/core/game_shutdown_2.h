#ifndef HG_SIM_CORE_GAME_SHUTDOWN_2_H
#define HG_SIM_CORE_GAME_SHUTDOWN_2_H
#include <stdint.h>
#include "../files/ptrarray_create.h"

/*
 * Shutdown sequence: Input_FreeBindings, Mission_FreeBlocks, Res_FreeAll, Net_FreeBuffers, Input_CloseAll, 0x1005f949,
 * Game_Shutdown, Clock_Close.
 */
void __cdecl Game_ShutdownAll(void);

#endif
