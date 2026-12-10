#include "../world/node_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../hud/ai_choose.h"
#include "../crt/crt_f.h"
#include "../crt/crt_c.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "palette_load_2.h"
#include "palette_set_5.h"

// FUNCTION: HGSIM 0x100d3830
void __cdecl Palette_SetBase(uint32_t a, uint32_t b)
{
    Palette_Fade(a, b, 0);
    g_paletteUse.base = a;
    g_paletteUse.wanted = a;
}
