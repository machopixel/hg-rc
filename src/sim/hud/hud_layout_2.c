#include "fns.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../view/view.h"
#include "../data/hudobject.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../util/rect_scale_5.h"


/* Scales the point stored at `at` (in obj) in place, in obj's pane. */
static void ScaleAt(HudPtr obj, uint8_t *at)
{
    Rect_ScalePoint(obj->pane, SCREEN_POINT_AT(at, 0), SCREEN_POINT_AT(at, 0));
}

/* Half of a value, rounded toward zero. */
static int32_t Half(int32_t v)
{
    return v / 2;
}

// FUNCTION: HGSIM 0x100505f0
void __cdecl Hud_LayoutCockpit(HudPtr obj)
{
    uint32_t index = g_playerSelf;
    UnitPtr entry = PTRTAB(index);
    GearPtr other = entry->gearRec;

    if (other->cockpitLayout.s32 == 0) {
        obj->at0ac.s32 = 0xcccd;
        obj->at0b0.s32 = 0xf5c;
    } else {
        obj->at0ac.s32 = 0x11ec;
        obj->at0b0.s32 = 0xa3d;
    }
    ScaleAt(obj, HUDADDR(obj, at0ac));
}

// FUNCTION: HGSIM 0x100508df
void __cdecl Hud_LayoutPanelA(HudPtr obj)
{
    obj->at07c.s32 = 0;
    obj->at080.s32 = 0x8000;
    obj->at084.s32 = 0x8000;
    obj->at088.s32 = 0x2db7;
    ScaleAt(obj, HUDADDR(obj, at084));
    ScaleAt(obj, HUDADDR(obj, at07c));
}

// FUNCTION: HGSIM 0x1005095b
void __cdecl Hud_LayoutPanelB(HudPtr obj)
{
    obj->at08c.s32 = 0;
    obj->at090.s32 = 0x3333;
    obj->at094.s32 = 0xea4e;
    obj->at098.s32 = 0x5555;
    ScaleAt(obj, HUDADDR(obj, at094));
    ScaleAt(obj, HUDADDR(obj, at08c));
}

// FUNCTION: HGSIM 0x100509df
void __cdecl Hud_LayoutPanelC(HudPtr obj)
{
    obj->at09c.s32 = 0;
    obj->at0a0.s32 = 0x8000;
    obj->at0a4.s32 = 0x8000;
    obj->at0a8.s32 = 0x2db7;
    ScaleAt(obj, HUDADDR(obj, at0a4));
    ScaleAt(obj, HUDADDR(obj, at09c));
}

// FUNCTION: HGSIM 0x10050a63
void __cdecl Hud_LayoutCorner(HudPtr obj)
{
    uint32_t w, h, x;

    obj->at034.s32 = 0x1e7a;
    obj->at038.s32 = 0x8dc9;
    ScaleAt(obj, HUDADDR(obj, at034));
    w = (uint32_t)(int32_t)obj->width.s16;
    h = (uint32_t)(int32_t)obj->height.s16;
    obj->at03c.u32 = w - obj->at034.u32 - 1;
    x = obj->at038.u32;
    obj->at040.u32 = h - (x + (uint32_t)Half((int32_t)x)) - 3;
    obj->at044.u32 = w - 1;
    obj->at048.u32 = h - 1;
    obj->at04c.u32 = obj->at03c.u32 + 1;
    obj->at050.u32 = h - (uint32_t)Half((int32_t)obj->at038.u32) - 2;
    obj->at054.s32 = 0x28f;
    obj->at058.s32 = 0;
    ScaleAt(obj, HUDADDR(obj, at054));
}

// FUNCTION: HGSIM 0x10050b66
void __cdecl Hud_LayoutBottom(HudPtr obj)
{
    uint32_t h, x;

    obj->at064.s32 = 0x1e7a;
    obj->at068.s32 = 0x8dc9;
    obj->at05c.s32 = 0;
    obj->at060.s32 = 0;
    ScaleAt(obj, HUDADDR(obj, at064));
    ScaleAt(obj, HUDADDR(obj, at05c));
    obj->at06c.s32 = 0;
    h = (uint32_t)(int32_t)obj->height.s16;
    x = obj->at068.u32;
    obj->at070.u32 = h - (x + (uint32_t)Half((int32_t)x)) - 3;
    obj->at074.u32 = obj->at064.u32;
    obj->at078.u32 = h - 1;
    obj->at05c.u32 = obj->at06c.u32 + 1;
    obj->at060.u32 = h - 2;
    obj->at068.u32 = obj->at078.u32 - obj->at070.u32 - 2;
}
