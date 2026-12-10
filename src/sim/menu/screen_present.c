#include "../render/palette_set.h"
#include "../../platform/picture.h"
#include "../world/hg_heap.h"
#include "../sound/gdi_set.h"
#include "../gear/gearword_low.h"
#include "screen_show.h"
#include "../hud/gfx_draw_2.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gfx/gfx_shape.h"
#include "../render/palette_apply.h"
#include "../win/gdi_set.h"
#include "screen_present.h"

// FUNCTION: HGSIM 0x10083c45
int __cdecl Screen_PresentBitmap(void)
{
    if ((g_screenNoiseX != 0 || g_screenNoiseY != 0) && g_simRunning == 0) {
        Screen_ShowNoisy();
    } else {
        /* the original's SetDIBitsToDevice of the whole picture: the loading-screen picture (platform/picture.h),
           which never fails (the original's GetLastError report is not reached) */
        g_blitResult = (uint32_t)(s32a)(Pic_Blit(BYTES(g_frameBuffer), (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height, 0, 0, 0, 0,
                                    (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height));
    }
    return g_blitResult != g_renderDriver.height ? -1 : 0;
}
