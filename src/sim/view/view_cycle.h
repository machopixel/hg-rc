#ifndef HG_SIM_VIEW_VIEW_CYCLE_H
#define HG_SIM_VIEW_VIEW_CYCLE_H
#include <stdint.h>
#include "../fx/fx_new.h"
#include "../routines.h"
#include "../weapon/fx_new.h"

/* When [0x1015d1ac] <= 2 and [0x1015d1cc] <= 2: [0x1015d1cc] = ([0x1015d1ac] + 1) % 3. */
void __cdecl View_CycleMode(void);

/* Fills three blocks (at 0x1014c31c, 0x1014c3c4 and 0x1014c46c, 0xa8 bytes apart): dwords 0, 2, 4, 7, 8 of each from the dwords at 0x101c528c, 0x101c4bcc, 0x101c4f78, 0x101c45f4, 0x101c4b90, and dwords 1, 3, 5 with the addresses 0x101d02c0, 0x101d02a0, 0x101d0340. */
void __cdecl View_SetReadoutTexts(void);

#endif
