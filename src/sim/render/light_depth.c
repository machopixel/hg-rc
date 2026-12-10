#include "../misc/light_depth.h"
#include "../data/slot16.h"
#include "../data/targetrecord.h"
#include "../data/segment.h"
#include "../hud/render_submit.h"
#include "../debug/fns.h"
#include "../util/util_defs.h"
#include "../data/effects.h"
#include "../data/renderconst.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "light_depth.h"
#include "../world/fields.h"
static const float g_render10000B = 10000.0f;  /* (was 0x1012b9ac) */

// FUNCTION: HGSIM 0x10098be0
void __cdecl Slot16_ResetAll(void)
{
    int i;
    int found = 0;
    uint32_t a, b, c;
    Slot16 *obj;
    float k;

    for (i = 0; i < 16; i++) {
        Slot16 *rec = SLOT16(i);

        g_pickSlots.id[i] = -1;
        g_pickSlots.index[i] = (uint32_t)i;
        rec->index = (uint32_t)i;
        rec->at018 = 0;
        rec->box[5].u32 = 0;
        rec->box[4].u32 = 0;
        rec->box[3].u32 = 0;
        rec->box[2].u32 = 0;
        rec->box[1].u32 = 0;
        rec->box[0].u32 = 0;
        rec->at03c = 0xffffffffu;
        rec->at00c = 0;
        rec->at008 = 0;
        rec->at038 = 0;
        rec->at034 = 0;
        rec->at004 = 0;
        rec->at010 = 0xffffffffu;
    }
    for (i = 0; i < g_slotTableCount && !found; i++) {
        if ((TGT_AT((uint32_t)i)->hits.u32 & 1) == 0) {
            found = 1;
            g_pickSlots.picked = (uint32_t)i;
        }
    }
    g_pickSlots.pickedValue = TGT_AT((uint32_t)i)->object.u32;
    SceneObj_GetPosition((int)g_pickSlots.pickedValue, &a, &b, &c);
    obj = SLOT16_PICKED;
    k = g_render10000B;
    obj->at018 = 1;
    {
        union {
            uint32_t u;
            float f;
        } fa, fb, fc;

        fa.u = a;
        fb.u = b;
        fc.u = c;
        obj->box[0].f32 = (float)((double)fa.f - (double)k);
        obj->box[1].f32 = (float)((double)fb.f - (double)k);
        obj->box[2].f32 = (float)((double)fc.f - (double)k);
        obj->box[3].f32 = (float)((double)fa.f + (double)k);
        obj->box[4].f32 = (float)((double)fb.f + (double)k);
        obj->box[5].f32 = (float)((double)fc.f + (double)k);
    }
    obj->at034 = 0;
    obj->at038 = 0;
    obj->at03c = 0;
    obj->at010 = 0xffffffffu;
}

