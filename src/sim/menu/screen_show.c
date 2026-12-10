#include "screen_show.h"
#include "../data/screennoise.h"
#include "../../platform/picture.h"
#include "../util/access.h"
#include "rect_scale.h"
#include "../util/util.h"
#include "../world/str_compare.h"
#include "../data/renderstate.h"
#include "../data/state9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"



/* method at byte offset off of the COM object whose pointer is the dword at address slot */

typedef void *(__cdecl *W11MemcpyFn)(void *dst, const void *src, uint32_t n);

/* the window blit of the whole picture, starting at scan line start, placed at y: the original's
   SetDIBitsToDevice, now the loading-screen picture (platform/picture.h), the rows from start on drawn from y down */
static uint32_t W11_Blit(int y, uint32_t start)
{
    return (uint32_t)Pic_Blit(BYTES(g_frameBuffer), (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height, 0, y, 0, (int)start,
                              (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height);
}

/* the jitter: each row of the effect's area shifted right by a running offset clamped to 0..width-1 */
static void W11_Jitter(struct ScreenNoise *const *effect, int32_t *offset)
{
    uint8_t *base = (uint8_t *)g_frameBuffer;
    int32_t i;

    for (i = 0; i < (*effect)->rows; i++) {
        const struct ScreenNoise *fx;
        uint8_t *row;
        int32_t r = Rand_Mod((*effect)->jitter);

        fx = *effect;
        *offset += r - (fx->jitter >> 1);
        if (*offset < 0)
            *offset = 0;
        else if (*offset > fx->width - 1)
            *offset = fx->width - 1;
        row = base + (uint32_t)fx->left + (uint32_t)(i + fx->top) * 0x280;
        Mem_Move(row + (uint32_t)*offset, row,
                                        (uint32_t)fx->width - (uint32_t)*offset);
    }
}

// FUNCTION: HGSIM 0x10083801
void __cdecl Screen_ShowNoisy(void)
{
    int32_t offset = 0;
    int on1 = 0, on2 = 0;

    if (g_screenNoiseX != 0)
        on1 = Rand_Mod(100) < g_screenNoiseX->chance;
    if (g_screenNoiseY != 0)
        on2 = Rand_Mod(100) < g_screenNoiseY->chance;
    if (g_screenNoiseX != 0 && (on1 || g_noisyScreen.forced != 0)) {
        if ((Rand_Mod(100) < g_screenNoiseX->rollChance && on1) || g_noisyScreen.forced != 0) {
            if (g_noisyScreen.forced == 0)
                g_noisyScreen.offset = (int32_t)(u32a)(0);
            g_blitResult = W11_Blit(0, ((u32a)g_noisyScreen.offset));
            g_blitResult = W11_Blit(0x1ea - g_noisyScreen.offset, 0);
            g_noisyScreen.offset = (int32_t)(u32a)((uint32_t)((g_noisyScreen.offset + 0x10) % g_screenNoiseX->rows));
            g_noisyScreen.forced = Rand_Mod(100) < g_screenNoiseX->holdChance ? 0 : 1;
        } else {
            W11_Jitter((&g_screenNoiseX), &offset);
            g_blitResult = W11_Blit(0, 0);
        }
    } else if (g_screenNoiseY != 0 && on2 && g_hudMap != 0) {
        W11_Jitter((&g_screenNoiseY), &offset);
        g_blitResult = W11_Blit(0, 0);
    } else {
        g_blitResult = W11_Blit(0, 0);
    }
}
