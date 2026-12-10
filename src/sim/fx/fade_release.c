#include "fade_release.h"
#include "../view/screen_types.h"
#include "../data/palettefade.h"
#include "../../platform/picture.h"
#include "../menu/rect_scale.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../data/display.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/records10.h"

typedef void(__cdecl *W4wReport)(const void *format, uint32_t value);

// FUNCTION: HGSIM 0x10083692
int __cdecl Gdi_ReleaseBitmap(void)
{
    g_ddrawShown = 0;
    if (g_displayDcOpen != 0) {
        if (g_frameBuffer != 0)
            Hg_HeapFree(g_heapCurrent, 1, BYTES(g_frameBuffer));
        /* the palette's SelectObject / DeleteObject and the window's ReleaseDC: the loading-screen picture ends
           (platform/picture.h) */
        Pic_Close();
    }
    g_displayDcOpen = 0;
    g_displayBitmap = 0;
    g_ddrawSurfaceA = 0;
    g_ddrawSurfaceB = 0;
    g_ddrawSurfaceC = 0;
    g_frameBuffer = 0;
    g_paletteSource->pixels = (uint8_t *)g_frameBuffer;
    g_ddrawSurfaceD = 0;
    return 0;
}

/* Sim_10083d5b (0x10083d5b, a windowed-driver blit below the menu bar: GetSystemMetrics, SetDIBitsToDevice) is
   deleted: no caller and no pointer in the DLL. */
