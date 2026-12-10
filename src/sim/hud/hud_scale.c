#include "../gear/gear_eject.h"
#include "../data/hudobject.h"
#include "../fx/node_set.h"
#include "../world/collide_nearest.h"
#include "../view/view.h"
#include "../util/access.h"
#include "../gear/flashtext_start.h"
#include "../world/obj_bounds.h"
#include "hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "../data/range.h"
#include "../data/hud.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "hud_scale.h"
#include "../util/math_atan.h"
#include "../util/rect_scale_5.h"

typedef float HG_MAY_ALIAS w5b_f32;

/* The C library's _ftol: truncation toward zero to 64 bits, of which the low 32 are used. */
static int32_t Ftol(double value)
{
    return (int32_t)(int64_t)value;
}

// FUNCTION: HGSIM 0x10062a3a
void __cdecl Hud_ScaleAnchors(void)
{
    Rect_ScalePoint((HUD_PANEL(23))->pane, SCREEN_POINT_OF(g_hudLayout.radarPoint), SCREEN_POINT_OF(g_hudLayout.radarPoint));
    Rect_ScalePoint((HUD_PANEL(24))->pane, SCREEN_POINT_OF(g_hudLayout.ladderPoint), SCREEN_POINT_OF(g_hudLayout.ladderPoint));
    g_radarBox.scale = (float)((double)g_screen.centreY / (double)g_radarHalf / (double)g_radarUnits);
    g_radarBox.id = 0xffffffffu;
    g_hudShotMarkAt = &g_hudMarks.shot;
    Hud_SavePalette();
}
