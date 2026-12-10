#ifndef HG_SIM_RENDER_PALETTE_CLEAR_H
#define HG_SIM_RENDER_PALETTE_CLEAR_H
#include <stdint.h>
#include "../menu/screen_publish.h"

/* Clears the dword the pointer at 0x1015e698 points to. */
void __cdecl Palette_ClearSource(void);

#endif
