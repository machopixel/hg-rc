/*
 * The option setters at 0x10098811 and 0x100989a1.
 */
#ifndef HG_SIM_UNSORTED_1009_W5X_H
#define HG_SIM_UNSORTED_1009_W5X_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif


/* Ignores its argument and returns View_SetParticles(-1) (the option's current value). */
int __cdecl Settings_GetParticles(int unused);
/*
 * Options_SetBits(0x800, value), 0x100a96d8(value), [0x1014c9fc] = value and the dword at +0x18 of the record
 * [0x1015d1b8] points at = value. The first argument is not used.
 */
void __cdecl Settings_SetTerrainTextures(int unused, int value);

#endif
