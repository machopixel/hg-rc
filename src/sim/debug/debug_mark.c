#include "../world/grid_quad.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "../data/crtstream.h"
#include "../view/screen_types.h"
#include <string.h>
#include "../world/poly_bounds2.h"
#include "../world/part_list.h"
#include "../misc/fns.h"
#include "../world/collide_segment.h"
#include "../world/gear_copy.h"
#include "../util/access.h"
#include "../ai/segment_compute.h"
#include "../fx/fx_step_2.h"
#include "../hud/render_submit.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../net/net_send.h"
#include "../crt/hg_winheap.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "debug_mark.h"
#include "../files/cache_load.h"
#include "../gfx/gfx_draw_2.h"
#include "../gfx/gfx_draw_4.h"
#include "../view/view_transform.h"
static const char g_pluginStrTRHP[8] = "TRHP";  /* TRHP (was 0x1013a038) */
static const char g_pluginStrR[4] = "r";  /* r (was 0x1013a040) */
static const char g_pluginStrObjectDat[12] = "object.dat";  /* object.dat (was 0x1013a044) */
static const char g_pluginStrFmtS[4] = "%s";  /* %s (was 0x1013a050) */

#define W10_3NAME ((const char *)g_nameFilter)

// FUNCTION: HGSIM 0x100357db
void __cdecl Debug_MarkObjects(MdlPtr list)
{
    const float *cam;
    MdlPtr e;
    NodePtr r;
    MdlPtr other;
    float x, y, z, rad;
    uint32_t colour;
    int32_t w;
    CrtStream *f;

    if (list == 0 || list->cellNext == 0 || list->cellNext == list->cellPrev)
        return;
    if (g_labelFont == 0 || g_objectFileReload != 0) {
        g_objectFileReload = 0;
        Str_Copy((char *)((uint8_t *)g_nameFilter), (g_pluginStrTRHP));          /* "TRHP" */
        f = Crt_FOpen((g_pluginStrObjectDat), (g_pluginStrR));  /* object.dat, r */
        if (f != 0) {
            Crt_FScanF(f, (const char *)g_pluginStrFmtS,
                         ((uint8_t *)g_nameFilter));
            Crt_FClose(f);
        }
    }
    for (e = list->cellNext; e != 0; e = e->cellNext) {
        if (!((e->flags2 & 0x100) != 0 && (e->flags.u16 & 0x800) == 0) && (e->flags2 & 0xf0) != 0x50)
            continue;
        if (Render_ObjectFilter((const void *)(uintptr_t)e) != 0)
            continue;
        other = 0;
        r = e->owner;
        if (r != 0 && r->parent != 0)
            other = (r->parent)->object;
        if (g_namesOnly != 0) {
            /* the original's three tests, with the same calls */
            if (Str_CompareNoCase(&e->name[4], W10_3NAME) != 0 && other == 0)
                continue;
            if (Str_CompareNoCase(&e->name[4], W10_3NAME) != 0 && other != 0 &&
                Str_CompareNoCase(&other->name[4], W10_3NAME) != 0)
                continue;
            x = e->bounds[2].world[0].f32;
            y = e->bounds[2].world[1].f32;
            z = e->bounds[2].world[2].f32;
            rad = e->bounds[2].radius.f32;
        } else {
            x = e->bounds[0].world[0].f32;
            y = e->bounds[0].world[1].f32;
            z = e->bounds[0].world[2].f32;
            rad = e->bounds[0].radius.f32;
        }
        colour = Str_CompareNoCase(&e->name[4], W10_3NAME) == 0 ? 0xf : 7;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        cam = (const float *)g_camera;
        /* x87 at 53-bit precision: each step rounds to double, the fstp to float, as here */
        rad = (float)((double)cam[0x25] * (double)rad / (double)z);
        w = Render_Ftol((double)rad * (double)cam[0x11]);
        Gfx_DrawEllipse((&g_screen.pane), Render_Ftol(x), Render_Ftol(y), Render_Ftol(rad), w, colour);
        if (g_labelFont == 0)
            g_labelFont = Cache_Load(
                (char *)g_hudFont.image, (char *)((void *)FILE_EXT(FX_FONT)), (uint32_t *)(0));
        if (g_labelFont == 0)
            continue;
        if (Render_Ftol((double)y - (double)rad) <= 0)
            continue;
        Gfx_DrawString((&g_screen.pane), Render_Ftol(x), Render_Ftol((double)y - (double)rad),
                                        (const uint8_t *)g_labelFont, (const uint8_t *)&e->name[4],
                                        (const uint8_t *)(((void *)g_hudFont.style)));
    }
}
