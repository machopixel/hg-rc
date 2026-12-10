#include "screen_publish.h"
#include "../view/screen_types.h"
#include <stdint.h>
#include "../world/slot_delete.h"
#include "../util/access.h"
#include "../data/display.h"
#include "../data/records9.h"
#include "../misc/misc_masks.h"

/*
 * The start of display mode 6 (the renderer plugin, device class 3). 1.2 (0x10071b9c): in its 3DFX / PowerVR mode it
 * first sets the colour masks of the screen format record (1.2 0x107edf60 = 1.0 0x109e3880) to 5:6:5.
 */
// FUNCTION: HGSIM 0x100877bc
int __cdecl Screen_SetVoodooFormat(void)
{
    Screen_SetFormat((uint32_t *)&g_screenFormat, 0xf800, 0x7e0, 0x1f, 0);
    return 0;
}

// FUNCTION: HGSIM 0x1008433f
int __cdecl Screen_PublishBuffer(void)
{
    g_paletteSource->pixels = (uint8_t *)g_frameBuffer;
    return 0;
}
