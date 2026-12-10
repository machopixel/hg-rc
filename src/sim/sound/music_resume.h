/* Original 0x1001f335..0x1001f4d3: switches the CD music on and off (see sound/gdi_set.h). */
#ifndef HG_SIM_UNSORTED_1001_W4U_H
#define HG_SIM_UNSORTED_1001_W4U_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Music_PauseCd / Music_Resume flip the "paused" flag dword 0x1015d1bc to 1 / to 0, but only when it is
 * the other value. In both cases, when dword 0x101321a8 is not -1 and bit 8 of dword 0x101321c0 is set,
 * they call Cd_TogglePause first.
 * No CD (the music folder): 1.2's WAV music versions, Music_Pause(1) / Music_Pause(0) in place of
 * Cd_TogglePause (platform/music.h; the music folder, no CD).
 */
void __cdecl Music_PauseCd(void);
void __cdecl Music_Resume(void);
/* Cd_StopWait when dword 0x101321a8 is not -1. No CD: Music_Stop then, and the pause flag
 * 0x1015d1bc cleared with it (1.2 0x10015f97). */
void __cdecl Music_StopCd(void);
/* Calls Music_Resume. */
void __cdecl Music_ResumeCall(void);

#endif
