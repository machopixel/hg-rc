#ifndef HG_SIM_RENDER_DISPLAY_SIZE_H
#define HG_SIM_RENDER_DISPLAY_SIZE_H
#include <stdint.h>
#include "../hud/camera_pop.h"
#include "../libm/hg_math.h"

/*
 * Sets the screen size [0x1017b918] x [0x1017b91c] from the name of the display driver: "VESA480.DLL"
 * 640 x 480, "VESA768.DLL" 1024 x 768, anything else ("MCGA.DLL" included) 320 x 200. The names are compared
 * ignoring case.
 */
void __cdecl Display_SizeFromDriverName(const char *name);

#endif
