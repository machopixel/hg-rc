#ifndef HG_SIM_RENDER_DISPLAY_SET_H
#define HG_SIM_RENDER_DISPLAY_SET_H
#include <stdint.h>
#include "../misc/plugin_load.h"
#include <stdarg.h>

/*
 * (mode, a, b, width, height, menu): picks the display driver (mode -1 or 0..6), sizes the window rectangle
 * 0x109e3780 (full screen, or a centred window through AdjustWindowRect), switches the driver when it or the size
 * changed, and asks the drivers for the mode (falling back along their chain while [0x1015e694] is set).
 * 1 on success, 0 otherwise.
 */
struct GfxImage;
int __cdecl Display_SetMode(int mode, uint32_t a, struct GfxImage *b, int width, int height, int menu);

#endif
