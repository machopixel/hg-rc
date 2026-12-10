/*
 * The per-record owner refresh (0x10042a11) and a table lookup (0x1004d344).
 */
#ifndef HG_SIM_UNSORTED_1004_W9H_H
#define HG_SIM_UNSORTED_1004_W9H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The dword at 0x101116a6 + index * 0xaa. */
int32_t __cdecl GearType_Value1e(int index);

#endif
