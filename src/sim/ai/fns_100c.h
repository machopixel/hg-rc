/*
 * Functions around 0x100c459f..0x100c48fa.
 */
#ifndef HG_SIM_UNSORTED_100C_H
#define HG_SIM_UNSORTED_100C_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* 0 when Entry_InUse(entry) is non-zero and Entry_UnitId(entry) differs from the dword at other+4, else 1. */
int __cdecl Entry_MatchesUnit(const unsigned char *entry, UnitPtr other);
/*
 * Does nothing when obj is null or obj+0x54 is 0. Otherwise calls
 * Unit_StopAndStand(obj) and sets the bytes +0x57 and +0x58 of *(obj+0x54):
 * mode 0 gives 1 and 0, mode 1 gives 0 and 1, any other mode gives 0 and 0.
 */
void __cdecl Unit_SetStraffe(UnitPtr obj, int mode);

#endif
