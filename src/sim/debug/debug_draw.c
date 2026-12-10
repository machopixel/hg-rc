#include "../ai/ai_pick.h"
#include "../sound/mono_clear.h"
#include "../ai/fns.h"
#include "../util/access.h"
#include "../sound/mono_show.h"
#include "../world/collide_segment.h"
#include "../sound/sdl_sound.h"
#include "../hud/gfx_draw.h"
#include "../data/debug.h"
#include "../data/hud.h"
#include "../data/settings.h"
#include "../data/screen9.h"
#include "debug_draw.h"
#include "../render/gfx_draw.h"

// FUNCTION: HGSIM 0x1000799a
void __cdecl Debug_DrawPaletteLines(void)
{
    uint32_t x = 10;
    uint32_t y = 10;
    int i;
    int j;

    for (i = 0; i < 0x100; i++) {
        for (j = 0; j < 2; j++) {
            W30_Line(&g_screen.pane, x, y + (uint32_t)j, x + 3, y + (uint32_t)j, 0,
                              g_hudColours[i]);
        }
        if ((i + 1) % 16 == 0) {
            x = 10;
            y += 2;
        } else {
            x += 4;
        }
    }
}
