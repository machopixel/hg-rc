#ifndef HG_SIM_UTIL_TABLE_FIND_H
#define HG_SIM_UTIL_TABLE_FIND_H
#include <stdint.h>
#include "../data/animkey.h"
#include "../files/table_find.h"

/* An action-kind routine: returns key; obj and sel are ignored. (1.2 returned (obj & 0xffff0000) | key, the unit
   pointer's upper half above it; Unit_RunActions keeps only the word.) */
uint16_t __cdecl Word_Combine(const void *obj, uint16_t key, uint16_t sel);

/*
 * tab: dword count, then count entries of 0x39 bytes from tab + 4, each
 * starting with a signed dword key, sorted ascending. key = a % b (signed).
 * Returns the entry with that key; else the entry before the first one with a
 * larger key (the last entry when it is the first one); else the last entry
 * visited; NULL for a NULL tab or no entries.
 */
AnimKey *__cdecl Table_FindKeyMod(int a, int b, void *tab);

#endif
