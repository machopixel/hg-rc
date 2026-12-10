#include "palette_set.h"
#include "../view/screen_types.h"
#include "../../platform/picture.h"
#include "../world/hg_heap.h"
#include "../sound/gdi_set.h"
#include "../gear/gearword_low.h"
#include "../menu/screen_show.h"
#include "../hud/gfx_draw_2.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gfx/gfx_shape.h"
#include "palette_apply.h"
#include "../win/gdi_set.h"
#include "../menu/screen_present.h"

typedef float HG_MAY_ALIAS w5b_f32;

// FUNCTION: HGSIM 0x1008404b
int __cdecl Palette_Set(const uint8_t *rgb)
{
    int i;

    for (i = 0; i < 0x100; i++) {
        const uint8_t *from = rgb + i * 3;
        uint8_t *copy = &g_palette2D[(uint32_t)i * 3u];

        copy[0] = from[0];
        copy[1] = from[1];
        copy[2] = from[2];
        Palette_ApplyVolume(from, &g_displayPalette[(uint32_t)i * 3u]);
    }
    Gdi_SetPalette(0, 0x100, (g_displayPalette));
    Screen_PresentBitmap();
    g_paletteSource->pixels = (uint8_t *)g_frameBuffer;
    return 0;
}

static uint32_t Pack565(const uint8_t *p)
{
    return ((uint32_t)(p[0] >> 1) << 11) | ((uint32_t)p[1] << 5) | (uint32_t)(p[2] >> 1);
}

// FUNCTION: HGSIM 0x100878bb
int __cdecl Palette_SetRange(int start, int count, const uint8_t *rgb)
{
    int i;

    for (i = start; i < start + count; i++)
        Gfx_SetColour(i, Pack565(rgb + i * 3));
    return 0;
}

// FUNCTION: HGSIM 0x1008792c
int __cdecl Palette_SetAll(const uint8_t *rgb)
{
    int i;

    for (i = 0; i < 0x100; i++)
        Gfx_SetColour(i, Pack565(rgb + i * 3));
    return 0;
}
