#include "../hud/hud_draw_9.h"
#include "../data/unitparts.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../ai/segment_compute.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "../hud/weapon_muzzle.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../hud/weapon_range.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "cache_load.h"
#include "lang_key.h"
#include "../gfx/gfx_draw_3.h"
#include "../gfx/gfx_encode.h"
#include "../gfx/gfx_shape.h"
#include "../render/gfx_draw.h"
#include "../util/segment_compute.h"
#include "../weapon/weapon_muzzle.h"
#include "../weapon/weapon_range.h"
#include "image_blit_2.h"

// FUNCTION: HGSIM 0x1006519d
uint32_t __cdecl Image_BlitNamed(uint32_t x, uint32_t y, char *name)
{
    uint8_t *data = ((uint8_t *)Cache_Load(name, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));

    if (data == 0)
        return 0;
    W30_Shape(&g_screen.pane, data, 0, x, y);
    return (uint32_t)Name_Release((const uint32_t *)name, (const char *)FILE_EXT(FX_SHP));
}

// FUNCTION: HGSIM 0x10065216
uint32_t __cdecl Image_BlitNamedPalette(uint32_t x, uint32_t y, char *name, const void *palette)
{
    uint8_t *data = ((uint8_t *)Cache_Load(name, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));

    if (data == 0)
        return 0;
    if (g_hudPaletteOn != 0) {
        Gfx_SetColourTable((const uint32_t *)(palette));
        W30_Shape(&g_screen.pane, data, 0, x, y);
        Gfx_SetColourTable((const uint32_t *)g_hudColours);
    }
    return (uint32_t)Name_Release((const uint32_t *)name, (const char *)FILE_EXT(FX_SHP));
}

// FUNCTION: HGSIM 0x100652e8
uint32_t __cdecl Image_BlitNamedTo(uint32_t x, uint32_t y, char *name, void *dest)
{
    uint8_t *data = ((uint8_t *)Cache_Load(name, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));

    if (data == 0)
        return 0;
    W30_Shape((void *)(dest), data, 0, x, y);
    return (uint32_t)Name_Release((const uint32_t *)name, (const char *)FILE_EXT(FX_SHP));
}
