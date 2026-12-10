/*
 * Functions at 0x100988fc and 0x1009964b.
 */
#ifndef HG_SIM_UNSORTED_1009_W5C_H
#define HG_SIM_UNSORTED_1009_W5C_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes a double on the stack, returns its absolute value in st(0). */
#define SIM_FABS_C hg_fabs

#endif
