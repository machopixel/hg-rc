#ifndef HG_SIM_SOUND_SOUND_PLAY_H
#define HG_SIM_SOUND_SOUND_PLAY_H
#include <stdint.h>
#include "../util/access.h"
#include "../gear/sound_play.h"

/* Sound_NameIndex(name), then 0x1000e737(0, 0, index, 0, a, [0x101321b4], b, c, -1, 0x450, 0, 0). */
void __cdecl Sound_PlayNamed(const char *name, uint32_t a, uint32_t b, uint32_t c);

/* 0x1000eb12(a0, a1, a2, a3, a4, 0x32, a5). */
void __cdecl Sound_PlayAtPoint50(uint32_t a0, uint32_t a1, uint32_t a2, const char *a3, uint32_t a4, UnitPtr a5);

/*
 * Sound_NameIndex(name), then 0x1000e737(0, 0, index, 0, a, [0x101321b4], b, table[which], -1, flags | 0x2000, 0, 0)
 * with the dword table at 0x1012df30.
 */
void __cdecl Sound_PlayNamedFlags(const char *name, uint32_t a, uint32_t b, int which, uint32_t flags);

/* Sound_PlayAtPoint50 with the same six arguments. */
void __cdecl Sound_PlayAtPoint50B(uint32_t a0, uint32_t a1, uint32_t a2, const char *a3, uint32_t a4, UnitPtr a5);

#endif
