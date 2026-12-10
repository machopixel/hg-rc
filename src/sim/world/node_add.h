#ifndef HG_SIM_WORLD_NODE_ADD_H
#define HG_SIM_WORLD_NODE_ADD_H
#include <stdint.h>
#include "../files/ptrarray_create.h"

/*
 * Index of key: Node_IndexOfValue(key), or a new one from SceneObj_Add(key); -1 (returned) when neither gives one.
 * Otherwise the entry 0x101a2100 + 0x88 * index gets: +0x54.. the 0x30 bytes Mat_FromAngles(buffer, r0..r5) builds
 * (copied with Mem_Move30), +0x30.. the nine dwords m0..m8, +0 the name (Str_Copy), +0x14 = parent,
 * +0x10 = value, +0x28 = 0, +0x2c = 0 for parent -2, else Node_New(0 for parent -1 or else the dword +0x2c of
 * the entry parent, 10); +0x18 |= low & 0x1ff and (high << 12) & 0xf000; +0x1c = last. Then 0x100b469d().
 * The argument `unused` is not read. r0..r5 are the last six of the nine dwords.
 */
int __cdecl Node_AddNamed(int key, const char *name, uint32_t m0, uint32_t m1, uint32_t m2, uint32_t r0, uint32_t r1,
                         uint32_t r2, uint32_t r3, uint32_t r4, uint32_t r5, uint32_t value, int32_t parent,
                         uint32_t unused, uint32_t low, uint32_t high, uint32_t last);

#endif
