#include "../data/scenenode.h"
#include "hud_draw_2.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "../world/obj_ray.h"
#include "hud_radar.h"
#include "hud_draw_9.h"
#include "camera_pop.h"
#include "../fx/palette_load.h"
#include "../world/str_compare.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../crt/str_compare.h"
#include "../files/image_blit_2.h"
#include "../view/view_transform.h"

typedef union {
    float f;
    uint32_t u;
} W12MarkBits;

static float W12_MarkF(uint32_t u)
{
    W12MarkBits b;

    b.u = u;
    return b.f;
}

static const void *W12_Palette(int32_t p)
{
    return g_hudPalettes[p];
}

static void W12_Draw(float x, float y, char *name, int32_t palette)
{
    Image_BlitNamedPalette((uint32_t)Render_Ftol((double)x), (uint32_t)Render_Ftol((double)y), name, W12_Palette(palette));
}

/* pos: the point as float bits (x, y, z); size: float bits */
static void W12_Marker(uint32_t *pos, uint32_t size, uint32_t id, int32_t kind)
{
    char text[16], below[16], right[16], left[16];
    int32_t palette = 0; /* start value: on screen, for a kind other than 0..2 */
    float x, y, d;

    if (View_TransformPoint((float *)&pos[0], (float *)&pos[1], (float *)&pos[2]) == 0) {
        int32_t pt[2];

        pt[0] = Render_Ftol((double)W12_MarkF(pos[0]));
        pt[1] = Render_Ftol((double)W12_MarkF(pos[1]));
        Pane_BorderPoint(&g_screen.pane, pt, pt);
        palette = kind == 0 ? 10 : kind == 2 ? 11 : 9;
        if (pt[0] == 0)
            Str_Copy(text, g_hudShapeNames[0x49]);
        else if (pt[1] == 0)
            Str_Copy(text, g_hudShapeNames[0x4b]);
        else if (pt[0] == g_screen.pane.right + 1)
            Str_Copy(text, g_hudShapeNames[0x4a]);
        else
            Str_Copy(text, g_hudShapeNames[0x48]);
        Hud_RadarBox(1, id, (uint32_t)Render_Ftol((double)W12_MarkF(pos[0])),
                     (uint32_t)Render_Ftol((double)W12_MarkF(pos[1])), kind);
        Image_BlitNamedPalette((uint32_t)pt[0], (uint32_t)pt[1], text, W12_Palette(palette));
        return;
    }
    d = (float)((double)g_camera->projScaleX.f32 * (double)W12_MarkF(size) / (double)W12_MarkF(pos[2]));
    if ((double)(int32_t)g_radarImage.size > (double)d)
        d = (float)(int32_t)g_radarImage.size;
    Str_Copy(text, g_hudShapeNames[0x4c]);
    Str_Copy(below, g_hudShapeNames[0x4f]);
    Str_Copy(right, g_hudShapeNames[0x4e]);
    Str_Copy(left, g_hudShapeNames[0x4d]);
    if (kind == 0)
        palette = 1;
    else if (kind == 1)
        palette = 0;
    else if (kind == 2)
        palette = 2;
    if (Hud_RadarBox(0, id, (uint32_t)Render_Ftol((double)W12_MarkF(pos[0])),
                     (uint32_t)Render_Ftol((double)W12_MarkF(pos[1])), kind) == 0)
        return;
    x = W12_MarkF(pos[0]);
    y = W12_MarkF(pos[1]);
    W12_Draw(x, (float)((double)y - (double)d), text, palette);
    W12_Draw(x, (float)((double)y + (double)d), below, palette);
    W12_Draw((float)((double)x + (double)d), y, right, palette);
    W12_Draw((float)((double)x - (double)d), y, left, palette);
}

// FUNCTION: HGSIM 0x100648a0
void __cdecl Hud_DrawUnitMarker(UnitPtr unit, int32_t kind)
{
    GearPtr rec = unit->gearRec;
    uint32_t pos[3];

    pos[0] = unit->posX.u32;
    if ((rec->flags & 8) != 0) {
        W12MarkBits b;

        b.f = (float)((double)unit->posY.f32 - (double)rec->speedLimit.f32);
        pos[1] = b.u;
    } else {
        pos[1] = unit->posY.u32;
    }
    pos[2] = unit->posZ.u32;
    W12_Marker(pos, rec->radius.u32, unit->number.u32, kind);
}

// FUNCTION: HGSIM 0x10064d05
void __cdecl Hud_MarkObject(uint32_t id, NodePtr thing, int32_t kind)
{
    uint32_t pos[3];
    W12MarkBits size;

    if (thing == 0 || thing->object == 0)
        return;
    size.f = Obj_GetSphere(thing->object, &pos[0], &pos[1], &pos[2]);
    W12_Marker(pos, size.u, id, kind);
}