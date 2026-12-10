#ifndef HG_SIM_RENDER_PALETTE_RELEASE_H
#define HG_SIM_RENDER_PALETTE_RELEASE_H
#include <stdint.h>
#include "../fx/palette_release.h"

/*
 * When dword 0x1017e650 is not 0 and the signed dword 0x1017e65c is 0 or less: clears 0x1017e650, calls the original
 * 0x100d3427(dword 0x10152424) and copies dword 0x10152424 to 0x10152420.
 */
void __cdecl Palette_RestorePending(void);

/* Returns the original 0x100d3510(dword 0x1017e654 + a, b, c). */
uint32_t __cdecl Palette_SetOffset(uint32_t a, uint32_t b, uint32_t c);

#endif
