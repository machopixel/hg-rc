#include "fx_new.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "fx_switch.h"
#include "data_unscramble.h"
#include "../render/light_set_2.h"
#include "../weapon/weapon_set.h"
#include "fx_step_2.h"
#include "fx_step.h"
#include "../render/render_draw_2.h"
#include "../view/detail.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/texts.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"

#define U32(p, off) (*(uint32_t *)(BYTES(p) + (off)))
#define LAST g_fxPool.last
#define FIRST g_fxPool.first
#define TOP (g_fxFades.top)

// FUNCTION: HGSIM 0x100903e0
void __cdecl Fx_ListAppend(FxPtr obj)
{
    if (obj == 0)
        return;
    if (FIRST == 0 && LAST == 0) {
        obj->prev = 0;
        obj->next = 0;
        FIRST = obj;
        LAST = obj;
        return;
    }
    obj->prev = LAST;
    obj->next = 0;
    LAST->next = obj;
    LAST = obj;
}

// FUNCTION: HGSIM 0x10090581
FxPtr __cdecl Fx_Take(int force)
{
    FxPtr obj = 0;

    if (TOP >= 0) {
        obj = FX_AT(((uint32_t *)g_fxPool.freeList)[TOP]);
        if (g_fxPool.limit != 0 || force != 0) {
            Fx_ListAppend(obj);
            TOP = TOP - 1;
        } else {
            obj = 0;
        }
    }
    return obj;
}

// FUNCTION: HGSIM 0x10090c7d
FxPtr __cdecl Fx_New(FxUpdateRt a, FxDrawRt b, void *c, int force)
{
    FxPtr obj = Fx_Take(force);

    if (obj != 0) {
        obj->update = a.id;
        obj->draw = b.id;
        obj->arg = c;
    }
    return obj;
}

// FUNCTION: HGSIM 0x10091071
int __cdecl Fx_IsSet(const void *value)
{
    return value != 0;
}

/* The part both constructors share once the object exists. */
static void InitObject(FxPtr obj)
{
    MdlPtr block = (obj->node)->object;

    block->bounds[0].radius.u32 = 0x3F800000u;
    block->bounds[0].world[0].u32 = 0x3F800000u;
    block->bounds[0].world[1].u32 = 0x3F800000u;
    block->bounds[0].world[2].u32 = 0x3F800000u;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    g_fxCount = g_fxCount + 1;
    obj->startTime = g_simTime;
    obj->points[0].flags = 1;
    obj->at00c = 0xD;
}

// FUNCTION: HGSIM 0x10091085
void __cdecl Fx_NewSpark(void *arg, const void *unused, uint32_t param)
{
    FxPtr obj;

    (void)unused;
    /* 1.2: the railgun particle system instead */
    if (W32_PARTICLES()) {
        Railgun_Start(arg, unused, param);
        return;
    }
    if ((int32_t)(g_fxCount + 1) >= (int32_t)g_fxPool.capacity)
        return;
    obj = Fx_New((FxUpdateRt_Of(RT_Fx_StepTrailEnd)), (FxDrawRt_Of(RT_Fx_IsSet)), arg, 1);
    if (obj == 0)
        return;
    obj->flags = 1;
    obj->endFrame.u32 = param;
    obj->colour.u32 = 0;
    InitObject(obj);
}

// FUNCTION: HGSIM 0x1009201f
void __cdecl Fx_NewSpark2(void *arg, const void *unused, uint32_t param, uint32_t param2)
{
    FxPtr obj;

    (void)unused;
    /* 1.2: the accelerator particle system instead */
    if (W32_PARTICLES()) {
        Accelerator_Start(arg, unused, param, param2);
        return;
    }
    if ((int32_t)(g_fxCount + 1) >= (int32_t)g_fxPool.capacity)
        return;
    obj = Fx_New((FxUpdateRt_Of(RT_Fx_StepFollow)), (FxDrawRt_Of(RT_Fx_DrawBeam)), arg, 1);
    if (obj == 0)
        return;
    obj->flags = 1;
    obj->endFrame.u32 = param;
    obj->colour.u32 = param2;
    InitObject(obj);
}
