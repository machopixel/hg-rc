/*
 * A function of HGSIM.DLL around 0x10048000 that allocates a record.
 */
#ifndef HG_SIM_UNSORTED_1004_W4V_H
#define HG_SIM_UNSORTED_1004_W4V_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Adds a record to the pointer table g_animPlayers (at index [0x1015f1c8], which is then incremented): a zero-filled
 * 0x1c-byte block with +0x10 = a, +8 = b, +0x14 = *d (sign-extended word). Returns the index, or 0xffff when the
 * table is full (7 entries), kind != 1, *d < 1 or the allocation fails. (1.2 returned d | 0xffff for *d < 1 and left
 * leftovers above the other 0xffff results; its one caller, the world reader 0x100c55b2, ignores the result.)
 */
uint32_t __cdecl AnimPlayer_Add(uint32_t a, uint32_t b, int32_t kind, const int16_t *d);

#endif
