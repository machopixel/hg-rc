#ifndef HG_SIM_HUD_COCKPIT_LOAD_H
#define HG_SIM_HUD_COCKPIT_LOAD_H
#include <stdint.h>
#include "../fx/shot_unwatch.h"

/*
 * Loads the working tables for layout `which` (0 or 1) of the preset in
 * [0x101c64f0]: set = which + 2 * preset selects 0x258 bytes at
 * 0x101355c0 (copied to 0x109e8660), 0xf0 bytes at 0x10135f20 (to 0x109e8240)
 * and 0x770 bytes at g_hudLabels (a pointer to each 16-byte piece goes to
 * 0x109e8480). Also stores constants and four rect numbers at 0x10145290.
 */
void __cdecl Cockpit_LoadLayout(int which);

#endif
