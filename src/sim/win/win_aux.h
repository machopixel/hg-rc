#ifndef HG_SIM_WIN_WIN_AUX_H
#define HG_SIM_WIN_WIN_AUX_H
#include <stdint.h>
#include "../ai/win_aux.h"

/* The joystick driver's count (table 0x101426f0 +0): 0, no joystick support (the original returns joyGetNumDevs). */
uint32_t __cdecl Win_JoyGetNumDevs(void);

/*
 * Sets the volume of the aux device 0x1014c9b4 to min(volume, 0xffff) & 0xffff in both channels.
 * Returns 1 when auxSetVolume succeeded, 0 when it failed or there is no device (-1).
 * No CD (the music folder): 1.2's WAV music volume (1.2 0x1001603f), Music_SetVolume(volume) and 1.
 */
int __cdecl Win_AuxSetVolume(int volume);

/* Win_AuxSetVolume(dword 0x101321bc). */
int __cdecl Cd_SetVolume(void);

/* timeGetTime(), as the 64-bit value with a zero top half that the original returns in edx:eax. */
uint64_t __cdecl Win_TimeGetTime(void);

#endif
