/*
 * Original 0x10010183..0x1001f6c0: three fillers of a name and a selected index from the objectives (g_missions), a
 * blank-rows routine for the text screen (see debug/mono_clear.h) and two users of the table of Nav_Remove.
 */
#ifndef HG_SIM_UNSORTED_1001_W2E_H
#define HG_SIM_UNSORTED_1001_W2E_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * For every entry i of the 0x54-byte table at 0x109a8640 (count [0x1017e5a8]) whose short
 * +0x24 has bit 0 set and whose dword +8 equals obj[+4] | 0x200: runs Nav_Remove(obj[+4], i | 0x100)
 * when obj's dword +0x1d6 has bit 0x1000 or its low byte differs from i.
 */
void __cdecl Nav_ClearOwn(UnitPtr obj);
/* If obj's dword +0x1d6 is 0: Nav_Remove(obj[+4], 0) and +0x1d6 = 0x1000. */
void __cdecl Nav_Release(UnitPtr obj);

#endif
