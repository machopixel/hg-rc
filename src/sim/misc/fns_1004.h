/*
 * Small leaf functions of HGSIM.DLL found around 0x10044000..0x10053000: a mode value with its setter and getter, a
 * record copy, accessors that unpack fields of one packed word (nibble fields and single flag bits) and lookups into
 * fixed-stride tables. None of them calls another function.
 */
#ifndef HG_SIM_UNSORTED_1004_H
#define HG_SIM_UNSORTED_1004_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

#endif
