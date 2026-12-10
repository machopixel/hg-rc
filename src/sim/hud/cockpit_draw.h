#ifndef HG_SIM_HUD_COCKPIT_DRAW_H
#define HG_SIM_HUD_COCKPIT_DRAW_H
#include <stdint.h>
#include "../world/poly_contains.h"

struct GearBlock;
/*
 * Widget objects: pointers at 0x109e88e0 + 4 * n, each object holding method pointers (called as
 * method(object, ..)) at +0x10c, +0x110, +0x114, +0x124, +0x12c, +0x130 and rectangle data at
 * +0xd4/+0xdc/+0xe4 (pairs of 16.16 fixed values), the rectangle to scale them by at +0xec.
 *
 * `owner` has the array of eight 0x128-byte records at +0x84. Stores the record number at +0x104 of
 * each, then sets up the widgets 3..10 from the records: +0x114 method with the 0xd6-byte table
 * entry (at g_weaponDefs +0x8a) selected by the dword record+4, +0x110 method with the number, callbacks
 * 0x100026b2 / 0x10002c34 at +0x138 / +0x13c, the pairs at +0xd4, +0xdc, +0xe4 (set from constants that
 * depend on the dword 0x101c64f0, 0x199a / 0xcccd for the last) scaled in place with Rect_ScalePoint,
 * and record+4 = -1 for records whose first dword is 0.
 */
void __cdecl Cockpit_DrawWidgets(const struct GearBlock *owner);

/*
 * Cockpit_DrawWidgets for the widget data of the entry [0x1017b8c8] of the pointer table 0x109e8b40 (its +0x28),
 * then for the 30 widgets 0..29: method +0x10c(obj, dword 0x101381d0[n]), +0x124(obj, dword 0x10138158[n]),
 * +0x12c(obj, 0) and, when the dword 0x109e8960[n] is non-zero, +0x130(obj).
 */
void __cdecl Cockpit_DrawAll(void);

#endif
