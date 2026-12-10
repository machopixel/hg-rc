/*
 * Functions of HGSIM.DLL in 0x100dxxxx.
 */
#ifndef HG_SIM_UNSORTED_100D_W3T_H
#define HG_SIM_UNSORTED_100D_W3T_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Copies a packet into slot [0x1015d17c] of the 64 slots of 0x744 bytes at
 * 0x10a00040 (and increments the counter). The packet has its size in the dword
 * at +4, a name at +8 (0x40 bytes) and (size - 0x48) / 0x1c entries of 7 dwords
 * at +0x48: the first six are stored as floats, the seventh as it is. Returns 0
 * when all slots are used or there are more than 0x40 entries, else 1.
 */
int __cdecl World_AddPlanePacket(const void *packet);

#endif
