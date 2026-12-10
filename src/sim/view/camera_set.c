#include "../misc/fns_100d.h"
#include "../data/views.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../world/bits_of.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/menus10.h"
#include "../data/records10.h"
#include "camera_set.h"


// FUNCTION: HGSIM 0x100d252c
void __cdecl Camera_SetNear(void *object, uint32_t value)
{
    g_viewProj.nearZ = Float_OfBits(value);
    ((Camera *)object)->nearRange.u32 = Bits_OfFloat(g_viewProj.nearZ);
}

// FUNCTION: HGSIM 0x100d2545
void __cdecl Camera_SetFar(void *object, uint32_t value)
{
    g_viewProj.farZ = Float_OfBits(value);
    ((Camera *)object)->farPlane.u32 = Bits_OfFloat(g_viewProj.farZ);
}

/*
 * Table of 11 five-dword records g_viewRects. Selecting record n zeroes
 * four fields of the current view, stores the record's (+0xc - +4) and
 * (+0x10 - +8) differences in it, and copies the record to 0x109e3e00.
 */
// FUNCTION: HGSIM 0x100d32e5
void __cdecl View_SetPreset(int preset)
{
    const ScreenRect *rec;

    if (preset < 0 || preset >= 0xb)
        return;
    if (preset == g_viewModes.preset)
        return;
    rec = &g_viewRects[preset];
    g_camera->clipLeft.u32 = 0;
    g_camera->clipTop.u32 = 0;
    g_camera->clipRight.u32 = (uint32_t)rec->right - (uint32_t)rec->left;
    g_camera->clipBottom.u32 = (uint32_t)rec->bottom - (uint32_t)rec->top;
    g_camera->word48[1] = 0;
    g_camera->word48[2] = 0;
    g_screen.pane = *rec;
    g_viewModes.preset = preset;
    *((int32_t *)&g_pluginViewport) = 1;
}
