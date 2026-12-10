/*
 * Functions around 0x10090e23..0x1009cd36: the sweep over the 0x57e-byte records at 0x10217c20 and the cached length
 * / unit direction of a segment.
 *
 * Segment (the structure the three Sim_1009cXXX functions work on):
 *   +0x00 start (3 floats)  +0x0c end (3 floats)  +0x18 end - start (3 floats)
 *   +0x24 (end - start) / length (3 floats)  +0x30 length  +0x34 dword: 1 once
 *   the length and the unit direction are valid (0 means not yet computed).
 */
#ifndef HG_SIM_UNSORTED_1009_W3O_H
#define HG_SIM_UNSORTED_1009_W3O_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
