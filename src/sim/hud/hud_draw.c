#include "../data/scenenode.h"
#include "../ai/ai_state_2.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/target_node.h"
#include "hudobj_replay.h"
#include "../ai/ai_entry.h"
#include "../world/obj_ray.h"
#include "../misc/fns_1004.h"
#include "../net/hud_save.h"
#include "ai_choose.h"
#include "../world/str_compare.h"
#include "../crt/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../util/util.h"
#include "../crt/crt_f_2.h"
#include "../world/matrix_to.h"
#include "hud_draw_9.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "hudobj.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/strings9.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "hud_draw.h"
#include "hud_save.h"
#include "../misc/hudobj.h"
#include "../view/state.h"
#include "../view/view_render.h"
#include "../files/image_blit_2.h"
static const char g_readoutStrVTGTNR[8] = "VTGT_NR";  /* VTGT_NR (was 0x10151d14) */
static const char g_readoutStrVTGTNP[8] = "VTGT_NP";  /* VTGT_NP (was 0x10151d0c) */

// FUNCTION: HGSIM 0x100c7deb
void __cdecl Hud_DrawTargetView(HudPtr obj)
{
    GearPtr block;
    UnitPtr unit;
    uint32_t kind;
    uint32_t index;
    ScreenRect *rec;
    int32_t x, y;
    char label[0x24];
    uint32_t view[8];
    uint8_t saved[0x68];
    uint32_t px, py, pz;
    NodePtr aim;

    if (obj->shown.s16 == 0 || g_rangeInMetres == 0)
        return;
    obj->viewMode = g_hudView.mode;
    if (obj->word6.s16 == 1) {
        if (g_hudBlink.aimHold != 0) {
            if (Rand_Mod(10) < 7)
                g_hudBlink.aimHold = 0;
            HudObj_Replay(obj);
            return;
        }
        if (Rand_Mod(10) < 3)
            g_hudBlink.aimHold = 1;
    } else if (obj->word6.s16 > 2) {
        HudObj_Replay(obj);
        return;
    }
    block = UNIT(g_playerSelf)->gearRec;
    unit = block->unit;
    kind = unit->selection.u32 & 0xf00;
    index = unit->selection.u32 & 0xff;
    if (kind == 0 || (unit->selection.u32 & 0x1000) != 0)
        return;
    if (kind == 0x100) {
        rec = obj->pane;
        x = (int32_t)((uint32_t)rec->right - (uint32_t)rec->left) / 4;
        y = (int32_t)((uint32_t)rec->bottom - (uint32_t)rec->top) / 4;
        if (((int16_t)g_nav.points[index].flags & 0x20) == 0)
            Str_Copy(label, (const char *)(g_readoutStrVTGTNP));
        else
            Str_Copy(label, (const char *)(g_readoutStrVTGTNR));
        Image_BlitNamedTo(x, y, (char *)(label), (void *)(uintptr_t)obj->pane);
        return;
    }
    if (kind == 0x400 &&
        (TGT_AT((block->unit)->selection.u32 & 0xff)->flags.s16 & 4) != 0)
        return;
    Camera_CopyRecord((const uint32_t *)g_camera, view);
    Hud_SavePaneA(saved);
    px = unit->at0dc.u32;
    py = unit->at0e0.u32;
    pz = unit->at0e4.u32;
    aim = Target_OfCurrent();
    if (kind == 0x400) {
        if (aim != 0)
            Obj_GetSphere((void *)aim->object, &px, &py, &pz);
    } else {
        /* the original works out a float from this field and never uses it; the read is kept */
        (void)*(volatile u32a *)(GADDR(UNIT(unit->selection.u32 & 0xff)->gearRec, radius));
    }
    if (g_rangeInMetres == 1) {
        g_renderOptions.effectsHold = 0;
        g_renderOptions.drawMode = 4;
        g_renderOptions.viewMode = 0;
    }
    g_renderOptions.groundOn = 0;
    g_renderOptions.skyOn = g_renderOptions.groundOn;
    if (g_hudView.mode == 2)
        View_RenderInset(0, g_camera->fov.u32, (uint8_t *)(view), aim, 0);
    Mem_Move((uint8_t *)&g_renderOptions, saved, sizeof(g_renderOptions));
}

// FUNCTION: HGSIM 0x100cfd28
void __cdecl Hud_DrawAlarm(HudPtr obj)
{
    void *res;
    ScreenRect *a;
    uint32_t b, c;

    if (obj->shown.s16 == 0 || g_alarmOn == 0)
        return;
    HudObj_Method114(obj, g_text.masc);
    res = Cache_Load((char *)g_hudFont.image, (char *)((const char *)FILE_EXT(FX_FONT)), (uint32_t *)(0));
    if (res == 0)
        return;
    c = (uint32_t)obj->anchor->y;
    b = (uint32_t)obj->anchor->x;
    a = obj->pane;
    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(a), b, c, (const uint8_t *)(res), (const uint8_t *)(obj->name), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(a), b, c, (const uint8_t *)(res), (const uint8_t *)(obj->name), (const uint8_t *)(((uint8_t *)g_hudFont.style)));
    Name_Release((const uint32_t *)g_hudFont.image, (const char *)FILE_EXT(FX_FONT));
}
