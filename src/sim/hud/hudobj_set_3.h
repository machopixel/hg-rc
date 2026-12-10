/*
 * Small leaf functions of HGSIM.DLL around 0x10027acf..0x1002dc46: a code to name lookup, two field setters and a
 * table test.
 */
#ifndef HG_SIM_UNSORTED_1002_W2K_H
#define HG_SIM_UNSORTED_1002_W2K_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* obj+8 = value */
void __cdecl HudObj_SetWord8(HudPtr obj, uint32_t value);
/* obj+0xf0 = value */
void __cdecl HudObj_SetSelection(HudPtr obj, void *value);

#endif
