#include "debug_print.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../gear/model_point.h"
#include "../crt/crt_f.h"
#include "../misc/plugin_load.h"
#include "../render/render_draw_2.h"
#include "../render/archive_item.h"
#include "../hud/gfx_draw_2.h"
#include "../data/math.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/strings9.h"

#include "debug_trig_tables.inc"
#include "../data/renderstate.h"
#include "../data/records9.h"

/*
 * The tables are the original's own results, captured by running 0x100846e0 natively
 * (x87 fsin / fpatan, rounded once from 64-bit mantissas to float) and copied here, instead of computing
 * them again.
 */
// FUNCTION: HGSIM 0x100846e0
int __cdecl Trig_InitTables(void)
{
    int i;

    for (i = 0; i < 0x200; i++) {
        g_sineTable[i] = Float_OfBits(kTrigSine[i]);
        g_atanTable[i] = Float_OfBits(kTrigAtan[i]);
    }
    g_sineTable[0x200] = Float_OfBits(kTrigSineEnd);
    g_atanTable[0x200] = Float_OfBits(kTrigAtanEnd);
    return 1;
}

