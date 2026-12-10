/*
 * The state handler 0x1006bf33 of an object record (see hud/hud_draw_9.h).
 */
#ifndef HG_SIM_UNSORTED_1006_W9C_H
#define HG_SIM_UNSORTED_1006_W9C_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- gear/gear_close.c ---- */
/*
 * Among the eight 0x128-byte records at [s+0x84], the first one with dword +4 >= 0 and dword +0x30 == code is
 * closed: dword +0 = 0, +8 = -1, +0x114 = 1, +0x20 = -2. When the object [s] belongs to the current player
 * (dword +4 of it is [0x1017b8c8]), a message Radio_SendOrder(n, 3) is sent first, n chosen by the record's +4
 * (0..0x2d; see the switch). The first argument is not used.
 */
void __cdecl Gear_CloseWeapon(uint32_t unused, int32_t code, GearPtr s);
/* observation only (the damage log): a slot switched off by the fix, with its index 0..7 and the part */
extern void(__cdecl *g_simWeaponOffObserver)(int32_t unitId, int32_t slotIndex, int32_t part);

#endif
