#include "../weapon/fx_new.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../fx/fx_new.h"
#include "../fx/fx_switch.h"
#include "../fx/vec_length.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "../hud/ai_choose.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "../fx/fx_step.h"
#include "../hud/fx_draw.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw.h"
#include "../data/effects.h"
#include "../data/pool.h"
#include "../data/renderconst.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/vertex.h"
#include "render_draw_6.h"
#include "render_submit_2.h"
static const double g_renderHalfB = 0.5;  /* (was 0x1012b9b0) */

// FUNCTION: HGSIM 0x10098f8c
int __cdecl Render_DrawLines(int index, int count, DrawVertex *verts, uint32_t unused)
{
    DrawVertex *v = verts;
    int i;

    (void)unused;
    if (count < 2)
        return 0;
    for (i = 0; i < count; i++, v++) {
        /* fcomp against the double: not above (or unordered) gives 0.01f */
        v->u.u32 = (double)v->u.f32 > g_renderHalfB ? 0x3f7d70a4u : 0x3c23d70au;
        v->v.u32 = (double)v->v.f32 > g_renderHalfB ? 0x3f7d70a4u : 0x3c23d70au;
        v->specular = 0xff000000u;
    }
    return Render_SubmitVerts_100068d9(index, count, verts);
}
