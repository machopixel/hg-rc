#ifndef HG_SIM_RENDER_PALETTE_LOAD_2_H
#define HG_SIM_RENDER_PALETTE_LOAD_2_H
#include <stdint.h>
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../fx/palette_load.h"

/* ---- render/palette_load_2.c: palettes (names of 16 bytes at 0x10185620, extension [0x1014ced4]) ---- */
/*
 * Loads palette 0 (0x100ba7d5), hands it to the driver ([0x1015e688] + 0x14), stores
 * the 256 colours (bytes through Palette_ApplyVolume, times 4; colour 255 is 0x808080) at 0x10185760 and the matching
 * words (0x100f01ea of the index) at 0x101659e0, then gives the table to the plugin slot 0x109e3d44 and calls
 * 0x10062386. The argument is not used.
 */
void __cdecl Palette_Load0(void *unused);

/* Loads palette `index`, runs Palette_Load0, gives it to the driver ([0x1015e688] + 0x18) and releases it. */
void __cdecl Palette_LoadIndex(int32_t index);

/*
 * Starts a fade (Fade_NewPalette on the record 0x1017e620) from the current palette (or palette [0x10152420]) to
 * palette `index` over a number of steps worked out from `time` and [0x1015dc80]; mode 1 halves the time, mode 2
 * makes a one-step record. Returns 1 when the fade was set up.
 */
int __cdecl Palette_Fade(int32_t index, int32_t time, int mode);

/*
 * Loads the palette 0x10185720 and runs Palette_Load0; flag 0: hands it to the driver (+0x1c with 60, then +0x18);
 * otherwise nothing more (the software fade is gone). Sets 0x10152420 and 0x10152424 to 0x10.
 */
void __cdecl Palette_LoadCustom(int flag);

#endif
