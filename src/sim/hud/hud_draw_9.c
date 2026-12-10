#include "../data/segment.h"
#include "hud_draw_9.h"
#include "../view/screen_types.h"
#include "../data/unitparts.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "ai_choose.h"
#include "../world/str_compare.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../ai/segment_compute.h"
#include "cache_load.h"
#include "../fx/palette_load.h"
#include "weapon_muzzle.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "weapon_range.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_3.h"
#include "../gfx/gfx_encode.h"
#include "../gfx/gfx_shape.h"
#include "../render/gfx_draw.h"
#include "../util/segment_compute.h"
#include "../weapon/weapon_muzzle.h"
#include "../weapon/weapon_range.h"
#include "../files/image_blit_2.h"
#include "../view/view_transform.h"

// FUNCTION: HGSIM 0x10062386
void __cdecl Hud_SavePalette(void)
{
    int32_t i;

    if (g_hudPaletteOn == 0)
        return;
    for (i = 0; i < 8; i++) {
        g_hudPalettes[0][i] = (uint16_t)Gfx_GetColour(i);
        g_hudPalettes[1][i] = (uint16_t)Gfx_GetColour(i + 8);
        g_hudPalettes[2][i] = (uint16_t)Gfx_GetColour(i + 0x10);
        g_hudPalettes[3][i] = (uint16_t)Gfx_GetColour(i + 0x18);
    }
    for (i = 8; i < 0x10; i++) {
        g_hudPalettes[4][i] = (uint16_t)Gfx_GetColour(i - 8);
        g_hudPalettes[5][i] = (uint16_t)Gfx_GetColour(i);
        g_hudPalettes[6][i] = (uint16_t)Gfx_GetColour(i + 8);
        g_hudPalettes[7][i] = (uint16_t)Gfx_GetColour(i + 0x10);
        g_hudPalettes[8][i] = (uint16_t)Gfx_GetColour(0);
    }
    for (i = 0x10; i < 0x18; i++) {
        g_hudPalettes[9][i] = (uint16_t)Gfx_GetColour(i - 0x10);
        g_hudPalettes[10][i] = (uint16_t)Gfx_GetColour(i - 8);
        g_hudPalettes[11][i] = (uint16_t)Gfx_GetColour(i);
        g_hudPalettes[12][i] = (uint16_t)Gfx_GetColour(i + 8);
    }
    for (i = 0x18; i < 0x20; i++) {
        g_hudPalettes[13][i] = (uint16_t)Gfx_GetColour(i - 0x18);
        g_hudPalettes[14][i] = (uint16_t)Gfx_GetColour(i - 0x10);
        g_hudPalettes[15][i] = (uint16_t)Gfx_GetColour(i - 8);
        g_hudPalettes[16][i] = (uint16_t)Gfx_GetColour(i);
    }
}

// FUNCTION: HGSIM 0x10062abd
void __cdecl Hud_DrawWeaponArc(GearPtr obj)
{
    /* laid out as in the original: two angles, then the vector of three that is projected in place */
    float angles[5];
    WSlotPtr entry = WSLOT_AT(obj->slots, obj->selectedSlot.u32);
    uint32_t flags = (obj->unit)->selection.u32;

    if ((flags & 0xf00) != 0x200 || ((obj->unit)->selection.u32 & 0x1000) != 0 || entry->state.u32 != 1)
        return;
    Ai_LeadAim(obj->unit, &angles[0], &angles[1], &angles[2]);
    /* the original truncates the projected x and y into locals that it never reads */
    View_TransformPoint(&angles[2], &angles[3], &angles[4]);
}

/* (int)value / 2, rounded toward zero like the original's cdq / sub / sar. */
static int32_t Half(uint32_t value)
{
    return (int32_t)value / 2;
}

// FUNCTION: HGSIM 0x1006419e
void __cdecl Hud_BuildRadarImage(void *dest, const void *res, uint32_t a3, int32_t x, int32_t y, uint8_t *image, uint32_t a7,
                          uint32_t a8, uint32_t a9, uint32_t a10)
{
    /* laid out as in the original: the surface {bits, width, height} and the drawing record {surface, rectangle} */
    GfxImage surface;
    ScreenRect record;

    if (image == 0)
        return;
    record.image = &surface;
    surface.pixels = image;
    /* the size and offset of the resource are fetched but replaced by the fixed 0xb2 x 0xb2 and 0x59 below */
    Gfx_ShapeSize((const uint8_t *)(res), 0);
    Gfx_ShapeOrigin((const uint8_t *)(res), 0);
    Mem_Fill(image, 0, 0xfe01);
    image[0] = 0xf;
    record.left = 0;
    record.top = 0;
    record.right = 0xb2;
    record.bottom = 0xb2;
    surface.maxX = 0xb2;
    surface.maxY = 0xb2;
    Gfx_DrawShapeRotated(&record, (const uint8_t *)(res), a3, 0x59, 0x59, g_radarImage.ladderShape, a7, a8, a9, a10);
    Gfx_EncodeShape(&record, 0, 0, 0, g_radarImage.ladderShape);
    W30_Shape((void *)(dest), g_radarImage.ladderShape, 0, (uint32_t)(x - 0x59), (uint32_t)(y - 0x59));
}

// FUNCTION: HGSIM 0x10064824
int __cdecl Hud_ProjectRay(GearPtr pobj, int32_t *outX, int32_t *outY)
{
    Segment ray;
    float x, y, z;
    int visible;

    Weapon_MuzzleRay(pobj->unit, &ray);
    Segment_PointAt(&ray, (float)Weapon_RangeOfSlot(pobj->unit));
    x = ray.endX.f32;
    y = ray.endY.f32;
    z = ray.endZ.f32;
    visible = View_TransformPoint(&x, &y, &z);
    *outX = Render_Ftol((double)x);
    *outY = Render_Ftol((double)y);
    return visible;
}

// FUNCTION: HGSIM 0x10065131
void __cdecl Hud_DrawTargetMark(void)
{
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    int32_t y, x;

    if (!(block->atbcb & 4))
        return;
    if (View_TransformPoint(&g_hudMarks.shot.x, &g_hudMarks.shot.y, &g_hudMarks.shot.z) == 0)
        return;
    y = Render_Ftol((double)g_hudMarks.shot.y);
    x = Render_Ftol((double)g_hudMarks.shot.x);
    Image_BlitNamed((uint32_t)x, (uint32_t)y, g_hudShapeNames[0x50]);
}
