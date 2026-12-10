#include "../world/node_clear.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../crt/crt_ch.h"
#include "../world/node_turn.h"
#include "../hud/gfx_draw.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/screen9.h"
#include "gfx_line.h"
#include "../render/gfx_draw.h"

// FUNCTION: HGSIM 0x100a2b8c
void __cdecl Gfx_LineTo(uint32_t a, uint32_t b, uint32_t c)
{
    W30_Line(&g_screen.pane, a, b, g_penX, g_penY, 0, g_hudColours[c]);
    g_penX = a;
    g_penY = b;
}
