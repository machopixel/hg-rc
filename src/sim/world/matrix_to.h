/*
 * Functions at 0x10060b76..0x10061bc5: quaternion <-> rotation matrix conversions, a view render pass with a
 * temporary camera, and a resource reload.
 */
#ifndef HG_SIM_UNSORTED_1006_W8V_H
#define HG_SIM_UNSORTED_1006_W8V_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* C library _assert(expression, file, line) of the DLL; fabs and sqrt from OpenLibm (hg_fabs, hg_sqrt). */
#define W8V_FABS hg_fabs
#define W8V_SQRT hg_sqrt

#endif
