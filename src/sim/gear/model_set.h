/*
 * Leaf functions of HGSIM.DLL from 0x100071da..0x1000e510 (small field setters and getters, a table clear).
 */
#ifndef HG_SIM_W2G_1000_H
#define HG_SIM_W2G_1000_H
#include "../util/access.h"
#include "../ai/fns.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* The word at obj + 0x26 = (uint16)value. */
void __cdecl Model_SetKey(MdlPtr obj, int value);
/* *word = (*word & 0xfef0) | (mask & 0x10f) | 0x8000. */
void __cdecl Model_SetMaskWord(void *word, uint32_t mask);

#endif
