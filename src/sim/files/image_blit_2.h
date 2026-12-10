#ifndef HG_SIM_FILES_IMAGE_BLIT_2_H
#define HG_SIM_FILES_IMAGE_BLIT_2_H
#include <stdint.h>
#include "../hud/hud_draw_9.h"
#include "../libm/hg_math.h"

/*
 * Loads the resource `name` (0x100ba7d5 with the kind [0x1014cec0]) and, when it loaded, blits it to the surface
 * 0x109e3e00 at (x, y) (0x100f0205) and releases it (Name_Release).
 * Returns 0 when it did not load, else the release's result.
 */
uint32_t __cdecl Image_BlitNamed(uint32_t x, uint32_t y, char *name);

/* As Image_BlitNamed, with the palettes `palette` and then 0x101659e0 around the blit, and only when [0x1017692c]. */
uint32_t __cdecl Image_BlitNamedPalette(uint32_t x, uint32_t y, char *name, const void *palette);

/* As Image_BlitNamed with the surface `dest`. */
uint32_t __cdecl Image_BlitNamedTo(uint32_t x, uint32_t y, char *name, void *dest);

#endif
