/*
 * Functions of HGSIM.DLL around 0x10010000..0x10020000.
 */
#ifndef HG_SIM_UNSORTED_1001_W2H_H
#define HG_SIM_UNSORTED_1001_W2H_H

#include "../util/access.h"
#include "../data/aikeys.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Group_Profile of the dword at g_ownSide; the argument is ignored. */
uint32_t __cdecl Group_OwnProfile(int32_t ignored);
/*
 * obj[0x170] points to an array of pointers, obj[0x174 + 4 * k] (k = 2, 1, 0)
 * to sets: word count at +0, pointer to (key, n) word pairs at +2, pointer to
 * 12-byte items at +6. For each set whose pair list has key == the signed word
 * obj[0x1a6], the first n items after the items of the earlier pairs (items stop at
 * a 0 first word) are appended to the pointer array unless an item with the same
 * words +0 and +2 is already in it. The array is ended by a 0 pointer after each
 * append, and its first entry is cleared first.
 * When a set has count 0 the original tests a leftover stack slot; this version
 * keeps the flag of the previous set instead (0 at the start).
 */
void __cdecl Unit_RebuildActions(UnitPtr obj);
/* Returns 1; both arguments are ignored. */
int __cdecl Action_EntryAlwaysTrue(UnitPtr a, void *b);
/*
 * Looks through the object table 0x109e8b40 (count in the signed dword 0x1015dc64, index kept in 16 bits) for an
 * object whose word +0x1c has none of the bits 6 (mask 6), whose word +0x1aa is the signed word obj[4] with bit 0x200
 * set, for which Unit_SameSide(object[4], that word) is 0 and whose word +0x1a6 is 3. Returns object[4] | 0x200, or
 * -1. (1.2 left the slot pointer's upper half above ax when not found; the caller uses only the low 16 bits.)
 */
UnitKey __cdecl Unit_FindAttacker(UnitPtr obj);
/*
 * a is a number (only the low byte is used), b = (kind << 8) | index with kind 0x100
 * (table at 0x109a8664, stride 0x54), 0x200 (object table 0x109e8b40, words +0x1c/+0x1e)
 * or 0x400 (table at 0x109e9ba0, stride 0x50), c a request code. Returns 1 or 0 as
 * decided by the bit masks in those records; with c == 0x4000 it tests and clears
 * flag 0x40000000 of dword +0x150 (kind 0x200) or +0x4c of the 0x109e9ba0 record
 * (kind 0x400). Codes other than 1, 2, 4, 8, 0x100, 0x1000, 0x4000 make the original
 * read an uninitialised stack word; this version treats it as 0.
 */
int __cdecl Group_KeyAllowed(unsigned a, unsigned b, int c);
/*
 * Fills obj[0x174 + 4 * slot] (slot and sel are signed 16-bit): 0 when sel is -1,
 * otherwise dword 0x10a38a40[w] where w is the signed word in one of the word
 * tables at 0x10130cd8..0x10130e58 (64 bytes each, chosen by the dword obj[0], 1..10 with 7 doing
 * nothing) at sel * 4 + 2 * (obj[4] != other).
 */
void __cdecl Unit_SetActionSet(UnitPtr obj, int16_t slot, int16_t sel, int16_t other);

#endif
