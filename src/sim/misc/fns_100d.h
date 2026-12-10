/*
 * Leaf functions of HGSIM.DLL from the code block around
 * 0x100d0000..0x100e8000. Despite the neighbouring loader strings, the
 * functions here are small helpers: list and pool bookkeeping,
 * flag tests and setters/copies of the globals that hold the current
 * camera/view state.
 * Functions that cannot be named from the code keep the Sim_<address> name.
 */
#ifndef HG_SIM_UNSORTED_100D_H
#define HG_SIM_UNSORTED_100D_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * A pool of 0x24-byte entries at owner+0xfc with a stack of entry numbers at
 * owner+0x758 and the stack depth at owner+0x754. Take returns the next
 * entry (0 when the pool is exhausted at 0x2d entries or owner is 0);
 * Release puts entry `index` back, marking its +4 field -1.
 */
void *__cdecl SlotPool_Take(void *owner);
void __cdecl SlotPool_Release(void *owner, int index);

#endif
