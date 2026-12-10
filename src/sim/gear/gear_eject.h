/*
 * Functions around 0x10061d67..0x1006c9a0.
 *
 * Floating point: the original keeps intermediates in x87 registers with the 53-bit precision control the
 * Windows loader sets, so every intermediate is a double here and only the stored results are floats.
 */
#ifndef HG_SIM_UNSORTED_1006_W5B_H
#define HG_SIM_UNSORTED_1006_W5B_H

#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes a double on the stack, returns its absolute value in st(0). */
#define SIM_FABS hg_fabs

/*
 * Unless dword obj[0x4f0] is 4 or 5: when flag is not 0, obj[0]'s dword +4 equals [0x1017b8c8] and [0x1015ebbc] is 0,
 * obj[0x4f0] becomes 5. Then 0x1006a12d(that dword +4, obj).
 */
void __cdecl Gear_Eject(GearPtr obj, int flag);

#endif
