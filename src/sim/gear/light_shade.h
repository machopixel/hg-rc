/*
 * Game functions of HGSIM.DLL around 0x10050000..0x1005ffff.
 */
#ifndef HG_SIM_UNSORTED_1005_W10_H
#define HG_SIM_UNSORTED_1005_W10_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/* Rebuilds a model record (0xd4 bytes, on the heap [0x1017b910] when set, else [0x1017b8f8]; the heap word is put
 * back to [0x1017b900] after each allocation) from the saved image buf of size bytes: 0 when buf is 0, the first
 * dword is not 0 or the second marker is not 1 or 2 (both freed then); the 0x88-byte head, its parts (+0x84 of
 * 0x438 bytes at +0x88, with their code +8 mapped by Screenshot_CodeMap into +0x10 and the links +0x54 / +0x78 turned from
 * indexes into pointers), the 0x3c bytes at +0x8c, the +0xb0 records of 0x6c bytes at +0xc8 and, when bytes are
 * left, a sized extra block (+0xcc size, +0xd0 data). */
struct DesignRecord;
struct DesignRecord *__cdecl Model_Rebuild(const uint8_t *buf, uint32_t size);

#endif
