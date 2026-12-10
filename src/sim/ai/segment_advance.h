/*
 * The segment functions around 0x1009cc82 (a segment: start point at +0, end point at +0xc, end - start at +0x18,
 * unit direction at +0x24, length at +0x30, state dword at +0x34; see Segment_Compute in util/segment_compute.h). The
 * x87 code runs at
 * the 53-bit precision of the Windows control word, so the intermediates are doubles here and only stored results are
 * floats.
 */
#ifndef HG_SIM_UNSORTED_1009_W6G_H
#define HG_SIM_UNSORTED_1009_W6G_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The C library square root of the DLL (double in, st(0) out). */
#define W6G_SQRT hg_sqrt

#endif
