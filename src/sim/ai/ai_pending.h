/*
 * Functions at 0x100ba5d1..0x100bee33.
 */
#ifndef HG_SIM_UNSORTED_100B_W5C_H
#define HG_SIM_UNSORTED_100B_W5C_H


#include "../util/access.h"
#include "../data/aikeys.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * If the dword at obj+0x1fc is not -1: it is either -2 (then 0x10015630(obj, 4, word at +0x1aa, 0) is called and the
 * dword at +0x1ae set to 1) or a word that is returned; the dword is set to -1. Returns -1 or that word. (1.2 left
 * leftovers above ax: the object pointer's upper half, or 0x10015630's result's; its one caller, 0x100a6956, keeps
 * only ax.)
 */
AiOrderKey __cdecl Ai_PendingOrder(UnitPtr obj);

#endif
