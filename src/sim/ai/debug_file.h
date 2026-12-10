/*
 * Functions around 0x1005259e..0x1005f9aa.
 */
#ifndef HG_SIM_UNSORTED_1005_W5B_H
#define HG_SIM_UNSORTED_1005_W5B_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/*
 * Table of 0x74-byte records at 0x109b68e0, [0x1015f3ac] of them. When index < 0x10 (signed) and a record's first string equals
 * `name` ignoring case: dword [g_groups[].profile + 0x6c * index] = its number, the record is copied to 0x109b8420 + 0x74 * index
 * and 1 is returned. Otherwise 0.
 */
int __cdecl Group_FindName(int index, const char *name);

#endif
