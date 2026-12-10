/* Original 0x10054d98 and 0x1005b98c. */
#ifndef HG_SIM_UNSORTED_1005_W3R_H
#define HG_SIM_UNSORTED_1005_W3R_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * For gear `index` of the table 0x109e8b40: multiplies the float at +8 of each of the 0x11
 * records (0x3c bytes, array pointer at +0x88 of the gear's data) by a factor and stores
 * clamp(trunc((f8 * 0.5 + f0 * 0.5) / 5.0), 0, 0xffff) at +0x38. The factor is 12, 6 or 1 for the
 * byte 0, 1 or 2 at [[0x1017b8c4] + 5] when [0x1015ec58] is 0 and this is the player's gear
 * (same value at +8 as the gear [0x1017b8c8]); it is 4 when [0x1015ec58] is set and the gear is the
 * player's or has 1 at +0x14 of the record its data points to. Other values of that byte make
 * the original use an uninitialised stack value; this C does the same (not testable).
 */
void __cdecl Gear_ScaleDamage(int index);

#endif
