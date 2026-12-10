#ifndef HG_SIM_NET_NET_ON_8_H
#define HG_SIM_NET_NET_ON_8_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../view/camera_mode.h"

/*
 * For the message `msg` (byte 2: index into the table at 0x109e8b40, byte 3 and dword 4: arguments): unless that
 * entry is missing, is the current one ([0x1017b8c8], also through +0xc when +0x14 is 3) or has flag 2 or 4 at +0x1c,
 * calls 0x100386d5(entry +0x28, dword, byte) and 0x100aa799(entry +0x48).
 */
void __cdecl Net_OnUnitPosition(const uint8_t *msg);

/*
 * When the dword at msg+2 is greater than [0x1015db80 + 4 * slot] (signed), stores it there and calls 0x1002597b(i)
 * for every i < 254 whose bit is set in the bit list at msg+6 (most significant bit first) and whose entry of the
 * table at 0x109e9ba0 (0x50 bytes each) does not have flag 4.
 */
void __cdecl Net_OnTargets(const uint8_t *msg, int slot);

/*
 * Returns 0 when byte +0x1e or dword +0x16 of [0x1015d004] is 0. Otherwise takes the handle +0xc into [0x1015ecd4]
 * (0x100bc280(0x14, 0) when it is 0), calls the routines at [0x1015ea94] (handle, 0, 0) and [0x1015ead8] (handle,
 * result to 0x1015ec5c and 0x1015ec58), sets several globals and the two timers and returns 1.
 */
int __cdecl Net_JoinSession(void);

#endif
