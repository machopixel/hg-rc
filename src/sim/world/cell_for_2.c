#include "cell_for.h"
#include "../view/screen_types.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../../platform/plat.h"
#include "../../platform/picture.h"
#include "../menu/rect_scale.h"
#include "world_reset.h"
#include "../fx/fade_release.h"
#include "../render/palette_set.h"
#include "../util/sound_window.h"
#include "../sound/music_resume.h"
#include "../ai/audio_mission.h"
#include "../misc/fns.h"
#include "../menu/light_enable.h"
#include "../menu/input_key.h"
#include "str_compare.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_str_2.h"
#include "../sound/gdi_set.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../crt/hg_winheap.h"
#include "../core/core.h"
#include "../files/crt_f.h"
#include "../ai/entry_collect.h"
#include "../hud/screen_state.h"
#include "../data/math.h"
#include "../data/world.h"
#include "../data/display.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../data/renderconst.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/strings9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../platform/window_set.h"
#include "../win/gdi_set.h"
#include "../menu/screen_present.h"
#include "../data/dibheader.h"
static const char g_tagGridTl1m[8] = "TL1M";  /* "TL1M", Cell_ForObject's name check (was 0x1014b8e8) */

typedef void(__cdecl *W7nDriverFn)(void);

// FUNCTION: HGSIM 0x10083530
int __cdecl Gdi_SetupBitmap(struct GfxScreenImage *out, int width, int height)
{
    int i;

    if (g_displayDcOpen != 0)
        return 0;
    if (g_displayDriver->kind != DISPLAY_KIND_GDI) {
        Display_Start();
        if (g_renderMode != g_displayGdi.mode)
            Window_SetMode((const uint32_t *)&g_displayGdi);
        g_displayDriver = &g_displayGdi;
    }
    /* the window's GDI device context: the loading-screen picture through Vulkan (platform/picture.h); the slot keeps a
       nonzero mark for the tests on it */
    Pic_Open(Plat_GameWindow());
    g_displayDcOpen = 1;
    Dib_InitHeader((uint32_t)width, height);
    for (i = 0; i < 0x100; i++)
        ((u16a *)g_identityColours)[i] = (uint16_t)i;
    if (Gdi_SetPalette(0, 0x100, (g_displayPalette)) == 0)
        return -1;
    out->image.pixels = (uint8_t *)Hg_HeapAlloc(g_heapCurrent, 9, (uint32_t)width * (uint32_t)height);
    if (out->image.pixels == 0)
        return 2;
    g_frameBuffer = out->image.pixels;
    out->image.maxX = (int32_t)((uint32_t)width - 1u);
    out->image.maxY = (int32_t)((uint32_t)height - 1u);
    out->word10 = 0;
    out->header = (void *)&g_bitmapHeader;
    Mem_Fill(out->image.pixels, 0, (uint32_t)width * (uint32_t)height);
    if (Screen_PresentBitmap() != 0) {
        Gdi_ReleaseBitmap();
        return 1;
    }
    g_ddrawShown = 1;
    return 0;
}

// FUNCTION: HGSIM 0x10088804
CellHead *__cdecl Cell_ForObject(MdlPtr obj)
{
    union {
        float f;
        uint32_t u;
    } x, y, z;
    int32_t column, row;
    CellHead *cell;

    if ((obj->flags.u16 & 0x1000) != 0)
        return &g_world.apart;
    if (obj->owner != 0) {
        Node_GetPosition(obj->owner, &x.u, &y.u, &z.u);
    } else {
        x.u = obj->bounds[0].world[0].u32;
        z.u = obj->bounds[0].world[2].u32;
    }
    column = Render_Ftol(((double)x.f + g_gridRings.originX) / g_render55562);
    column = Render_Ftol((double)column + g_renderHalf);
    row = Render_Ftol(((double)z.f + g_gridRings.originZ) / g_render55562);
    row = Render_Ftol((double)row + g_renderHalf);
    obj->column = column;
    obj->row = row;
    if (column >= 0 && column < 9 && row >= 0 && row < 9)
        cell = &g_world.cells[column][row].head;
    else
        cell = &g_world.outside;
    if (cell == &g_world.outside)
        return cell;
    if (Crt_StrNICmp((const uint8_t *)obj->name, (const uint8_t *)g_tagGridTl1m, 4) != 0)
        return cell;
    g_world.cells[column][row].volume = obj;
    if (obj->name[6] == 'B' && obj->name[7] == 'O')
        World_SetGridOrigin(-x.f, -z.f);
    return cell;
}
