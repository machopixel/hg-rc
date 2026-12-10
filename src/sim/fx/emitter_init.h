#ifndef HG_SIM_FX_EMITTER_INIT_H
#define HG_SIM_FX_EMITTER_INIT_H
#include <stdint.h>
#include "../world/emitter_init.h"

/*
 * Initialises the nine blocks of 0x80c bytes at 0x10180a00 and the 32-dword table at
 * 0x10180980. Block n gets (as float bit patterns) +0xc = -16384, 0 or 16384 and +0x14 =
 * -16384, 0 or 16384 (n % 3 and n / 3), +0x10 = 10000, +0xe4 = +0xec = 20000, +0xe8 = +0xf4 =
 * +0xf8 = 0, +0x750 = 0x2d, +0x754 = 0; its 0x2d entries of 0x24 bytes from +0xfc get
 * +0 = index, +4 = -1, +0x20 = the block, and the index table at +0x758 is 0..0x2c; the
 * 0x80 bytes of the table at 0x10180980 are copied to +0x18.
 */
void __cdecl Emitter_InitAll(void);

#endif
