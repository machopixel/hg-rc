#ifndef HG_SIM_SOUND_SOUND_PAN_H
#define HG_SIM_SOUND_SOUND_PAN_H
#include <stdint.h>
#include "../gear/sound_pan.h"

/*
 * Nothing for a null or empty name. Otherwise Sound_NameIndex(name), then
 * 0x1000e737(0, 0, index, 0, a, [0x101321b4], b, table[which], -1, c, 0, 0) with the dword table at
 * 0x1012df30; returns what that returns.
 */
int __cdecl Sound_PlayNamedSlot(const char *name, uint32_t a, uint32_t b, int which, uint32_t c);

/*
 * trunc(sin-table lookup(float at [[0x1014cae0] + 0xc] - v) * the double at g_sightTenThousand), limited to
 * -7500..7500.
 */
int __cdecl Sound_Pan(float v);

#endif
