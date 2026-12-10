#ifndef HG_SIM_RENDER_LIGHT_ENABLE_H
#define HG_SIM_RENDER_LIGHT_ENABLE_H
#include <stdint.h>
#include "../menu/light_enable.h"

/*
 * Resets the table of 0x100 records of 0x4c bytes at 0x109b16e0: dword 0x101668d4
 * and 0x101668d0 = 0, dword 0x109b0eac (count) = 0x100, dword 0x109b0eb0 = 0xff,
 * the dword table at 0x109b12c0 = 0..0xff, and each record cleared except +0xc =
 * its number and +0x10 and +0x44 = -1.
 */
void __cdecl Light_ResetAll(void);

/* When 0 <= index < dword 0x109b0eac: dword +8 of that record is 1 for a non-zero flag, else 0. */
void __cdecl Light_Enable(int index, int flag);

#endif
