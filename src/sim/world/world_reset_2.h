#ifndef HG_SIM_WORLD_WORLD_RESET_2_H
#define HG_SIM_WORLD_WORLD_RESET_2_H
#include <stdint.h>
#include "../misc/world_reset.h"

/* ---- world/world_reset_2.c ---- */
/*
 * Resets the state (Group_ResetAll, 150 dwords of -1 at 0x1017eec0, the dwords 0x1017e6a0 / 0x1017e6a4,
 * Wtb_SetOffset(0, 0, 0), World_SetOffset(0)) and builds a name record from s (word: the number s starts with, or
 * -1 when it does not start with a digit; then up to 12 bytes of s, ended by a 0 at +0xe). When 0x100278c0 finds
 * it and Model_AllocBuffers agrees: 0x100dcc12 of the find, Res_FreeData, Mission_FreeBlocks, Model_FreeBuffers, and the error
 * 0x4b when SceneObj_AllUsed says 0. Returns 1 when 0x100dcc12 gave a value that is not 0; otherwise reports
 * error 0xb with the name and returns 0.
 */
int __cdecl World_Reset(const char *s);

#endif
