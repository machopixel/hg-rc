#include "../debug/debug_print.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../gear/model_point.h"
#include "../crt/crt_f.h"
#include "../misc/plugin_load.h"
#include "render_draw_2.h"
#include "archive_item.h"
#include "../hud/gfx_draw_2.h"
#include "../data/math.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/strings9.h"
#include "../debug/debug_trig_tables.inc"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "../gfx/gfx_shape.h"
#include "palette_set_2.h"

// FUNCTION: HGSIM 0x1008799c
int __cdecl Palette_SetDisplay(const uint8_t *rgb)
{
    int i;
    uint32_t r, g, b;

    for (i = 0; i < 0x100; i++) {
        r = rgb[i * 3];
        g = rgb[i * 3 + 1];
        b = rgb[i * 3 + 2];
        Gfx_SetColour(i, ((r >> 1) << 11) | (g << 5) | (b >> 1));
    }
    return 0;
}
