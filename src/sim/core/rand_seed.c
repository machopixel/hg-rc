#include "../hud/fx_draw.h"
#include "../data/scenenode.h"
#include "../world/node_set_2.h"
#include "../crt/crt_ld12.h"
#include "../crt/crt_control.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../data/renderconst.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "rand_seed.h"
static const double g_renderTwoD = 2.0;  /* (was 0x1012b9e8) */
static const double g_render983010 = 983010.0;  /* (was 0x1012b9f0) */
static const double g_render1024 = 1024.0;  /* (was 0x1012b9f8) */

// FUNCTION: HGSIM 0x1009c860
void __cdecl Rand_Seed(uint32_t seed)
{
    double root, scale;
    int32_t i, j;

    Crt_SRand(seed);
    for (i = 0; i < 0x7f; i++)
        ((u32a *)g_randomTable)[i] = (uint32_t)Crt_Rand();
    root = W8X9_CALL_100fca04(90.0);
    scale = g_renderTwoD * root / g_render983010;
    for (i = 0; i < 0x7f; i++) {
        int32_t sum = 0;

        for (j = 0; j < 0x1e; j++)
            sum = (int32_t)((uint32_t)sum + (uint32_t)Crt_Rand());
        ((u32a *)g_noiseTable)[i] = (uint32_t)Render_Ftol(((double)sum * scale - root) * g_render1024);
    }
}
