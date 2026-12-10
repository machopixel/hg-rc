#ifndef HG_SIM_SOUND_RADIO_EXPIRE_H
#define HG_SIM_SOUND_RADIO_EXPIRE_H
#include <stdint.h>
#include "../ai/radio_expire.h"
#include "../libm/hg_math.h"

/*
 * Looks up the word key[0] in the (key, value) dword pairs at 0x10a37aa0 (count [0x1015d188]): found, sets
 * [0x1015d184] to its value and returns -1. Otherwise, while fewer than 25 pairs: [0x1015d184] = [0x1015d180] + 1
 * when that is > 0, result = 0x100463bf(key), and appends ([0x1015d184], key). Returns the result (0 when full).
 */
int __cdecl Sound_PairLookup(int16_t *key);

/*
 * The first time ([0x1015d1c0] 0, then 1) reads the track number [0x101321a8] from the text 0x1015dcb5 (format
 * 0x1013221c). The track becomes -1 when the CD is not open, its status is 1, the track is not in range, or (when
 * [0x101321c0] has bit 8 and it was played) the status after playing is not 3. Ends with [0x101321ac] = -1.
 * No CD (the music folder): 1.2's WAV music start (1.2 0x10015e83) on the Ogg files of
 * platform/music.h: the track becomes -1 when it is negative or past Music_LastTrack; otherwise, with bit 8,
 * Music_Play(track) and [0x1015d1bc] = 0. No CD, and [0x101321ac] is left alone (as 1.2's).
 */
void __cdecl Music_ReadTrack(void);

/*
 * For the list at [0x1015d528] (next at +0x67): when its head's dword +0x2c is set and > [0x1015dc78], or is 0 and
 * [0x1015d52c] is 0, clears the head's first dword and moves to the next until 0x1001fc18(next) >= 0 or the list ends.
 */
void __cdecl Radio_ExpireHead(void);

/*
 * Sound_NameIndex of the name 0x10133968 (with bit 2 of [0x101321c0]) or 0x10133950 + 0x60 * dword +0x613 of the
 * current record's block, then 0x1000e737 with it; returns what 0x1000e737 returns.
 */
int __cdecl Radio_PlayVoice(void);

/*
 * Unless [0x1015d528] is null or [0x1015d530] is set: frees (Radio_FreeEntry) the head when its dword +0x30 < 0x50,
 * then every following element (next at +0x67) when flag is 0, or when its +0x24 is 0 and +0x30 < 0x50; sets
 * [0x1015d530] to 1.
 */
void __cdecl Radio_FreeExpired(int flag);

#endif
