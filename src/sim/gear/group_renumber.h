/*
 * Original 0x100526e3..0x1005e295. Groups: the 0x6c-byte table at g_groups[].leader (dword 0 = current record, +4 =
 * count of records, +8 flag, +0x1c.. indices into the pointer table 0x109e8b40, +0x2c = the fifth one); a group also
 * owns the 0x74-byte entry `index` of the table at 0x109b8400 whose floats at +0x30 and +0x50 (8 each) are offsets.
 */
#ifndef HG_SIM_UNSORTED_1005_W3S_H
#define HG_SIM_UNSORTED_1005_W3S_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * val limited to 1..max, plus trunc(val * 0.2 / 0.15 / 0.1) for dword obj+0xbd3 bit 0x10 / 8 / 4 (first one set);
 * stores (float)(val * 47.1744 [g_pof47Point1744]) at obj+0x4d4. Bit 0x20 of +0xbd3 halves the signed dword +0x60b;
 * bits 8 / 4 / 2 of +0xbcf add 3 / 2 / 1 to +0xbd7; bit 0x40 of +0xbd3 increments +0xbe3, bit 0x80 increments +0xbdf.
 */
void __cdecl Gear_ClampScaled(GearPtr obj, int max, int val);

#endif
