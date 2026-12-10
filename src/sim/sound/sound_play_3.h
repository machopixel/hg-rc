#ifndef HG_SIM_SOUND_SOUND_PLAY_3_H
#define HG_SIM_SOUND_SOUND_PLAY_3_H
#include <stdint.h>
#include "../ai/cache_clear.h"

/*
 * Looks up the name "AFXHDMLG" with Sound_NameIndex and calls Sound_StartSlot with that name number,
 * Sound_RandomDistance(), the dword at 0x101321b4 and constants (-1, 0x250, zeros). Returns its result.
 */
int __cdecl Sound_PlayDamageAlarm(void);

#endif
