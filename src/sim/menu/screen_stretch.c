#include "../gear/heap_alloc.h"
#include "../../platform/picture.h"
#include "../util/access.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "screen_stretch.h"



// FUNCTION: HGSIM 0x10083de1
int __cdecl Screen_Stretch(int x0, int y0, int x1, int y1)
{
    /* the original's StretchDIBits of x0..x1, y0..y1 (source y counted from the bottom: the same rows of the
       top-down picture) over the whole window: the loading-screen picture (platform/picture.h) */
    g_blitResult = (uint32_t)Pic_Stretch(BYTES(g_frameBuffer), (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height, x0, y0,
                                            x1 - x0 + 1, y1 - y0 + 1);
    return -(int)(g_blitResult != g_renderDriver.height);
}

/* Sim_10083e4e (0x10083e4e, the same stretch) is deleted: no caller and no pointer in the DLL. */
