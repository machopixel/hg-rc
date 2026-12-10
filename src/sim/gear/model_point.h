/*
 * Small accessors and an empty function around 0x10000000..0x1000a000.
 */
#ifndef HG_SIM_UNSORTED_1000_W2I_H
#define HG_SIM_UNSORTED_1000_W2I_H
#include "../util/access.h"
#include "../world/model_point.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif
/* The 16-bit word at +0x24 of obj. */
void __cdecl Model_SetLevel(MdlPtr obj, int16_t value);

/* *p = (v & 0x7ef0) | (*p & 0x810f) | 0x8000; does nothing for a null p. */
void __cdecl Model_SetLevelWord(uint16_t *p, uint32_t v);

#endif
