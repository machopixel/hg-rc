/*
 * Small functions of HGSIM.DLL at 0x10098710 and 0x10098a5d.
 */
#ifndef HG_SIM_UNSORTED_1009_W5Z_H
#define HG_SIM_UNSORTED_1009_W5Z_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* Returns the original 0x10098721(0, 0). */
uint32_t __cdecl Settings_Apply(void);

#endif
