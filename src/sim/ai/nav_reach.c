#include "ai_set.h"
#include "../data/units.h"
#include "../util/util.h"
#include "image_free.h"
#include "../util/access.h"
#include "hud_draw.h"
#include "../data/readout.h"
#include "nav_add.h"

// FUNCTION: HGSIM 0x100c00c7
void __cdecl Nav_Reach(UnitPtr obj, uint32_t a, int16_t b, uint32_t c)
{
    uint32_t l4;
    uint32_t lc;
    uint32_t l8;
    int idx;

    Target_Position(a, b, (float *)(&l4), (float *)(&lc), &l8, c);
    idx = Nav_Add(obj->number.u32, l4, l8, lc);
    if (idx == -1)
        return;
    g_nav.points[(uint32_t)idx].flags = (uint16_t)(g_nav.points[(uint32_t)idx].flags | 1);
    g_nav.points[(uint32_t)idx].owner = obj->number.u32 | 0x200;
    Unit_SetTargetStep(obj, 0x100);
}
