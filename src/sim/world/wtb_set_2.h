/*
 * Function at 0x100e2776 (x87 floating point at the 53-bit precision the Windows loader sets).
 */
#ifndef HG_SIM_UNSORTED_100E_W6H_H
#define HG_SIM_UNSORTED_100E_W6H_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library fabs (a double on the stack, the result in st(0)). */
#define W6H_FABS_E hg_fabs

#endif
