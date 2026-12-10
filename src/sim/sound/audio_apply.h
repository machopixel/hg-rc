/*
 * The audio option setters Ghidra's index missed (reached only through the option tables 0x10149a10 / 0x10149a64 and
 * 0x10150584..).
 */
#ifndef HG_SIM_UNSORTED_1001_W23_H
#define HG_SIM_UNSORTED_1001_W23_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Audio option `which` (0..4) set to value, kept both in the live settings and in the saved settings record
 * [0x1015d1b8]: 0 to [0x101321b4] / +4, 1 to [0x101321b8] / +8 (with bit 1 of the flags [0x101321c0]), 2 to
 * [0x101321bc] / +0xc (the music: bits 3 and 2 of the record's flags +0x10, the music started with Music_PauseCd
 * unless in a network game, or stopped with Music_StopCd; the flags then copied to [0x101321c0]), 3 to [0x101321b0] /
 * +0, 4 bit 1 of the record's flags (copied to [0x101321c0]). Other values of which do nothing.
 */
void __cdecl Audio_SetOption(int32_t which, uint32_t value);
/*
 * Applies the saved audio option `which` (0..4) from the settings record [0x1015d1b8] to the live settings, as
 * Audio_SetOption; the music (2) also sets the CD volume (Cd_SetVolume) before starting.
 */
void __cdecl Audio_ApplySavedOption(int32_t which);

#endif
