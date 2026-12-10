/*
 * Functions of HGSIM.DLL in 0x1005xxxx.
 */
#ifndef HG_SIM_UNSORTED_1005_W5Y_H
#define HG_SIM_UNSORTED_1005_W5Y_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Searches the 0x6d records of 0x20 bytes at 0x1013f160 for one whose first field (a text pointer) equals name
 * (Sim_100ff1e0 compare, 0 = equal). Returns the record or NULL.
 */
void *__cdecl Input_BindingByName(const char *name);

#endif
