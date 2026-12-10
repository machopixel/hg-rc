#include <string.h>
#include "../hud/hud_draw_12.h"
#include "../hud/hud_radar.h"
#include "../hud/hud_draw_9.h"
#include "../hud/render_submit.h"
#include "../gear/sound_pan.h"
#include "../misc/fns_1004.h"
#include "../hud/ai_choose.h"
#include "target_node.h"
#include "../hud/hud_draw_7.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../hud/hud_draw_2.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/strings10.h"
#include "unit_boxes.h"
#include "unit_corners.h"

// FUNCTION: HGSIM 0x100690d4
int __cdecl Unit_BoxesOverlap(GearPtr a, GearPtr b, float *x, float *y, float *z)
{
    int result = Unit_CornersInBox(a, b, x, y, z);

    if (result == 0)
        result = Unit_CornersInBox(b, a, x, y, z);
    return result;
}
