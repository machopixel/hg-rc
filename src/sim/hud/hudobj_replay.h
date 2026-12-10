/*
 * Small functions at 0x100c6e87..0x100cbe68.
 */
#ifndef HG_SIM_UNSORTED_100C_W5X_H
#define HG_SIM_UNSORTED_100C_W5X_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* When the word at obj+4 is non-zero: [obj+0xf8] = [0x109e89d8] and 0x1002c8cb([obj+0xec], 0, 0, 0). */
void __cdecl HudObj_Replay(HudPtr obj);

#endif
