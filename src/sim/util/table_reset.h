#ifndef HG_SIM_UTIL_TABLE_RESET_H
#define HG_SIM_UTIL_TABLE_RESET_H
#include <stdint.h>
#include "../ai/unit_can.h"

/* Clears dword 0x10a38a40 and copies the 12 dwords at 0x101302e8 to 0x10a38a44; returns 1. */
int __cdecl Table_ResetSets(void);

#endif
