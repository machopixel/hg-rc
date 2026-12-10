/*
 * Original 0x10029f50..0x1002db2d: calls of the callbacks stored in the records of the pointer table at 0x109e8b40
 * (count in the dword 0x1015dc64; the current record is the one the dword 0x1017b8c8 selects), and a search over the
 * objects of a grid cell.
 */
#ifndef HG_SIM_UNSORTED_1002_W3S_H
#define HG_SIM_UNSORTED_1002_W3S_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* For every record whose callback at +0x38 and whose dword +0x28 are both non-zero: calls callback(dword +0x28). */
void __cdecl Unit_ForEachCallback38(void);
/* For the current record, when it and its callback at +0x3c and its dword +0x28 are non-zero: calls callback(dword +0x28). */
void __cdecl Unit_CurrentCallback3c(void);
/* For every record whose callback at +0x44 is non-zero: calls callback(dword +0x28), whatever that is. */
void __cdecl Unit_ForEachCallback44(void);

#endif
