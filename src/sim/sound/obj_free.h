/*
 * Small functions of HGSIM.DLL around 0x10006d75 to 0x1000ed25.
 */
#ifndef HG_SIM_UNSORTED_1000_W5Z_H
#define HG_SIM_UNSORTED_1000_W5Z_H

#include <stdint.h>
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Passes its seven arguments on to the original 0x1000ea40 unchanged; a5 is a 16-bit value (the callee masks it with 0xffff). */
uint32_t __cdecl Sound_PlayAt3D(uint32_t a0, uint32_t a1, const void *a2, uint32_t a3, uint32_t a4, uint16_t a5, UnitPtr a6);

#endif
