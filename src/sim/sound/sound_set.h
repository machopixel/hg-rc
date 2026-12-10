#ifndef HG_SIM_SOUND_SOUND_SET_H
#define HG_SIM_SOUND_SOUND_SET_H
#include <stdint.h>
#include "../util/access.h"
#include "../ai/ai_pick.h"

/*
 * When [0x1015d0a4] is set: for every i below its dword +4 whose dword +0x2d4 + 4 * i equals Sound_NameIndex(name),
 * calls 0x10039708(its dword +0x94 + 8 * i, value).
 */
void __cdecl Sound_SetByName(const char *name, uint32_t value);

/*
 * 0 when [0x1015d0a4] is null, else 0x1000e737(a, b, Sound_NameIndex(name), 0, c, [0x101321b4], d, Sound_RandomDistance(),
 * -1, e & 0xffff, 2, f) when its dword +0x10 is set, or with the last two 0, 0; returns what 0x1000e737 returns.
 * Sound_NameIndex is called first in both cases.
 */
int __cdecl Sound_StartNamed(uint32_t a, uint32_t b, const char *name, uint32_t c, uint32_t d, uint32_t e, UnitPtr f);

#endif
