/*
 * Small functions around 0x10072d16..0x100788fc.
 */
#ifndef HG_SIM_UNSORTED_1007_W5X_H
#define HG_SIM_UNSORTED_1007_W5X_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/* When p is non-NULL runs 0x1002c1f9(p). */
void __cdecl Cockpit_UpdateIf(GearPtr p);
/* With e = the dword at obj+0xec: 0x1008d4f1(e, a), then 0x100652e8(word at obj+0x100 >> 1, 2, b, e). */
void __cdecl Hud_DrawPaneShape(HudPtr obj, uint32_t a, void *b);

#endif
