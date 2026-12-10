#include "../world/node_turn.h"
#include "../files/archive_alloc.h"
#include "../world/node_clear.h"
#include "../util/access.h"
#include "../render/plugindisp_refresh.h"
#include <stdint.h>
#include "../render/render_screen.h"
#include "../view/view.h"
#include "../debug/mono_layout.h"
#include "../world/cell_insert.h"
#include "../net/hud_save.h"
#include "../files/rect_to.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_ch.h"
#include "../mission/mercs_load.h"
#include "../render/render_draw_2.h"
#include "../view/detail.h"
#include "../data/views.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/strings9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../gear/anim_frame.h"
#include "mercs_load.h"
#include "screen_refresh.h"
#include "../util/rect_to.h"
#include "../view/camera_build.h"
#include "../view/camera_set.h"
#include "../util/point_to.h"

#define VIEW ((void *)&g_screen.rect)

// FUNCTION: HGSIM 0x100ab920
void __cdecl Screen_RefreshRects(void)
{
    int32_t point[2];
    int i;

    for (i = 0; i < 8; i++) {
        ScreenRect *rect = &g_viewRects[i];

        Rect_ToFraction(rect, rect);
        View_ScaleRect(VIEW, rect, rect);
    }
    Point_ToFraction(&g_viewRectAt->point.x, &g_viewRectAt->point.x);
    View_ScalePoint(VIEW, &g_viewRectAt->point, &g_viewRectAt->point);
    View_SetPreset(0);
    View_CameraViewport((void *)g_camera);
    Camera_BuildMatrix((void *)g_camera);
    g_pluginViewport = 0;
    point[0] = (int32_t)g_viewPointX;
    point[1] = 0;
    Point_ToFraction(point, point);
    View_ScalePoint(VIEW, SCREEN_POINT_OF(point), SCREEN_POINT_OF(point));
    g_viewPointX = (uint32_t)point[0];
    Title_Layout();
    Mono_LayoutPoints();
}
