#include "../weapon/gear_explode.h"
#include "../data/units.h"
#include "../util/vec_normalise.h"
#include "../gear/gear_eject.h"
#include "../gear/vec_rotate.h"
#include "../gear/sound_play.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../view/camera_path.h"
#include "../gear/gearflags_bit10.h"
#include "../gear/camera_path.h"
#include "../view/camera_path_2.h"
#include "../fx/vec_length.h"
#include "../world/node_clear.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "hud_draw_9.h"
#include "../data/netgame.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../gfx/gfx_line.h"
#include "hud_draw_26.h"

// FUNCTION: HGSIM 0x1006326b
void __cdecl Hud_DrawBrackets(const RadarBox *box)
{
    g_penX = box->x - (uint32_t)box->halfW;
    g_penY = box->y - (uint32_t)box->halfH;
    Gfx_LineTo(box->x + (uint32_t)box->halfW, box->y - (uint32_t)box->halfH, box->colour);
    Gfx_LineTo(box->x + (uint32_t)box->halfW, box->y + (uint32_t)box->halfH, box->colour);
    Gfx_LineTo(box->x - (uint32_t)box->halfW, box->y + (uint32_t)box->halfH, box->colour);
    Gfx_LineTo(box->x - (uint32_t)box->halfW, box->y - (uint32_t)box->halfH, box->colour);
    g_penX = box->x;
    g_penY = box->y - (uint32_t)box->halfH;
    Gfx_LineTo(box->x, 0, box->colour);
    g_penX = box->x + (uint32_t)box->halfW;
    g_penY = box->y;
    Gfx_LineTo(g_screen.width, box->y, box->colour);
    g_penX = box->x;
    g_penY = box->y + (uint32_t)box->halfH;
    Gfx_LineTo(box->x, g_screen.height, box->colour);
    g_penX = box->x - (uint32_t)box->halfW;
    g_penY = box->y;
    Gfx_LineTo(0, box->y, box->colour);
}
