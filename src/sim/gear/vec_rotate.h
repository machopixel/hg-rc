/*
 * Function at 0x10068ce0.
 *
 * The floating-point part of the original keeps its intermediates in x87 registers at the 53-bit precision the Windows loader
 * sets, so every intermediate is a double here and only the stored results are floats.
 */
#ifndef HG_SIM_UNSORTED_1006_W5C_H
#define HG_SIM_UNSORTED_1006_W5C_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Takes a double on the stack, returns its absolute value in st(0). */
#define SIM_FABS_C hg_fabs

#endif
