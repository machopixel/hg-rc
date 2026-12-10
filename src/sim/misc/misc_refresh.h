#ifndef HG_SIM_MISC_MISC_REFRESH_H
#define HG_SIM_MISC_MISC_REFRESH_H
#include <stdint.h>
#include "../world/grid_free.h"

/*
 * The name is the one the DLL prints ("ToggleFullScreen(1): pause_timer(TRUE)"). Does nothing while the flag 0x1015e694 is
 * set, or while the window already covers the display (dwords 0x1015e9c0 == 0 and 0x1015e9c4/0x1015e9c8 not above the
 * size at 0x109e3d14/0x109e3d18). Otherwise pauses the timer (Timer_Pause(0x80, 1)), picks the mode object to switch to,
 * calls the old object's function +0x14 and the new one's +0x10, and applies the palette through the object 0x1015e688
 * (+0x14); when it finds no usable mode it only prints a message. Un-pauses the timer on every path except the first one.
 */
void __cdecl ToggleFullScreen(void);

#endif
