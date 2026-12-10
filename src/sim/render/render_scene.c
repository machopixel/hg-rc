#include "../hud/hud_draw_5.h"
#include "render_draw_2.h"
#include "../util/access.h"
#include "../weapon/fx_new.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "render_draw_6.h"
#include "render_scene.h"


// FUNCTION: HGSIM 0x1009b772
void __cdecl Render_ScenePolygon(int32_t count, void *verts, uint32_t flags)
{
    if (g_viewModeLayouts[((u32a)g_gameMode)] == 0)
        return;
    switch (flags & 0xf000) {
    case 0x3000:
        Render_DrawLines((int32_t)(flags & 0xff0) >> 4, count, verts, 0xffffffffu);
        return;
    case 0:
        Render_DriverPolygon(count, verts, 0xf0);
        Render_DriverPolygon(count, verts, flags | 0xa000);
        return;
    case 0x8000:
    case 0x9000:
        return;
    default:
        Render_DriverPolygon(count, verts, flags);
        return;
    }
}
