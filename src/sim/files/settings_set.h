/*
 * Functions of HGSIM.DLL in 0x1009xxxx.
 */
#ifndef HG_SIM_UNSORTED_1009_W5Y_H
#define HG_SIM_UNSORTED_1009_W5Y_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Calls Fx_Switch(value), then stores value in the dword at offset 0x28 of the record pointed to by 0x1015d1b8. */
void __cdecl Settings_SetParticles(uint32_t unused, uint32_t value);

#endif
