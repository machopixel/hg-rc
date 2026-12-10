#ifndef HG_SIM_UTIL_VEC_BEARING_H
#define HG_SIM_UTIL_VEC_BEARING_H
#include "../util/access.h"
#include <stdint.h>
#include "../ai/ai_entry.h"
#include "../libm/hg_math.h"

/* As Unit_BearingToObj with the differences x1 - x2, y1 - y2, z1 - z2. */
int __cdecl Vec_BearingDiff(UnitPtr obj, float x1, float y1, float z1, float x2, float y2, float z2);

#endif
