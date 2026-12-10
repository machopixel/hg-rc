/*
 * Functions at 0x100529a2..0x1005ada5.
 */
#ifndef HG_SIM_UNSORTED_1005_W6E_H
#define HG_SIM_UNSORTED_1005_W6E_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library sprintf (destination, format, ...). */
/* (object, index 0..3, 0). */

/*
 * For entry `index` of the table at 0x109e8b40 (0 when index >= [0x1015dc64]): when 0x10052aaf(entry +8) names
 * another entry, *x, *y, *z come from the tables at 0x109b8430/0x450/0x470 (0x74 bytes per +8 value, dword +0x10
 * selects the column) and (*x, 0, *y) is transformed by the matrix of that entry's object +0x48; otherwise they are
 * dwords +0x58, +0x60 and +0x68 of that entry. Returns 1.
 */
int __cdecl Unit_TargetPoint(uint32_t index, uint32_t *x, uint32_t *y, uint32_t *z);

#endif
