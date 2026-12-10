#include "../weapon/fx_new.h"
#include "../data/viewlayout.h"
#include "../data/units.h"
#include "render_submit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../fx/fx_new.h"
#include "../fx/fx_switch.h"
#include "../fx/vec_length.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "ai_choose.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "../fx/fx_step.h"
#include "fx_draw.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/effects.h"
#include "../data/pool.h"
#include "../data/renderconst.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "hud_draw_25.h"
static const char g_fmtFmtSFmt31lf[12] = "%s%3.1lf";  /* %s%3.1lf (was 0x1014bfe8) */

static void W10_9Text(void *target, uint32_t x, uint32_t y, void *font, const char *text)
{
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
}

// FUNCTION: HGSIM 0x1009b03d
void __cdecl Hud_DrawReadout(ViewLayout *view)
{
    const ViewLayout *obj = view;
    float *last = (float *)(void *)&view->readout[6];   /* +0x4c: the value shown, -1.0f at first */
    ViewPane *target = obj->pane;
    UnitPtr unit = PTRTAB(g_playerSelf);
    void *font;
    float h;

    font = Cache_Load((char *)(uintptr_t)obj->name, (char *)((void *)FILE_EXT(FX_FONT)), (uint32_t *)(0));
    if (font == 0)
        return;
    /* the original also computes a float from +0x18 here that it never uses */
    if (obj->zoom != obj->word1c)
        ((ViewLayout *)(void *)view)->word1c = obj->zoom;
    W10_9Text(target, (uint32_t)obj->points[1].x, (uint32_t)obj->points[1].y, font, (const char *)obj->readout[3]);
    if (((u32a)g_gameMode) == 4) {
        h = (float)hg_fmod(
            hg_fmod((double)unit->heading.f32, 360.0) +
                g_render360C,
            360.0);
        /* fcomp: equal or unordered leaves the text alone */
        if (h < *last || h > *last) {
            Crt_SPrintf((char *)obj->readout[5], (g_fmtFmtSFmt31lf),
                        (const char *)obj->readout[4], (double)h);
            *last = h;
        }
        W10_9Text(target, (uint32_t)obj->points[2].x, (uint32_t)obj->points[2].y, font, (const char *)obj->readout[5]);
    }
    Name_Release((const uint32_t *)(const void *)obj->name, (const char *)FILE_EXT(FX_FONT));
}
