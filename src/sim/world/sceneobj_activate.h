#ifndef HG_SIM_WORLD_SCENEOBJ_ACTIVATE_H
#define HG_SIM_WORLD_SCENEOBJ_ACTIVATE_H
#include <stdint.h>
#include "../hud/ai_choose.h"



/*
 * Runs itself on every record i < dword 0x1017d218 (signed) of the 0x88-byte records at 0x101a2100 whose dword +0x14
 * equals id; then, for id < 0x402: Target_Reset(dword +0x24) when that is below 0xfe, SceneObj_Reset(id), returns 1.
 * Returns 0 for a larger id.
 */
int __cdecl SceneObj_Activate(uint32_t id);

#endif
