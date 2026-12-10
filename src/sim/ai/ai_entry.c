#include "ai_entry.h"
#include "../data/segment.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "unit_can_2.h"
#include "ai_check.h"
#include "ai_set.h"
#include "entry_farther.h"
#include "mono_show.h"
#include "image_load.h"
#include "image_free.h"
#include "entry_nearest.h"
#include "../world/str_compare.h"
#include "ai_defs.h"
#include "../world/bits_of.h"
#include "ai_fire.h"
#include "entry_collect.h"
#include "ai_state.h"
#include "../hud/hud_draw_7.h"
#include "ai_state_2.h"
#include "../data/states.h"
#include "../data/sim9.h"
#include "../data/strings9.h"
#include "target_check.h"
#include "../util/vec_to.h"
static const float g_state800 = 800.0f;  /* (was 0x1012bb64) */

/* The bits of a float (the originals store float results and pass them on as dwords). */
static uint32_t W6h_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

// FUNCTION: HGSIM 0x100c17b7
int __cdecl Ai_TurnAndStop(UnitPtr obj)
{
    float angle = Unit_HeadingError(obj);

    Ai_FireTick(obj, W6h_Bits(angle));
    if (W6H_FABS_C((double)angle) > (double)g_stateTen)
        Ai_SetTurnSpeed(obj, Ai_HeadingSpeed(obj));
    Unit_StopAndCrouch(obj);
    return Ai_CheckEngage(obj);
}

// FUNCTION: HGSIM 0x100c25af
int __cdecl Ai_ShouldClimb(UnitPtr obj)
{
    int result = 0;

    if ((obj->selection.u32 & 0xf00) == 0x200 && Unit_LineOfSight(obj, Float_OfBits(obj->posY.u32)) == 0)
        result = (double)obj->at0e0.f32 - (double)g_state800 > (double)obj->posY.f32
                 && obj->gearRec->at510.s32 >= 0;
    return result;
}

// FUNCTION: HGSIM 0x100c2851
int __cdecl Unit_FindNearby(Segment *block, MdlPtr *out, uint32_t skip, int use_own)
{
    int32_t i;

    for (i = 0; i < g_unitCount; i++) {
        UnitPtr rec = PTRTAB(i);
        uint32_t radius;
        float distance;

        if (rec->number.u32 == skip || rec == 0)
            continue;
        radius = use_own != 0 ? rec->speedScale.u32 : rec->gearRec->radius.u32;
        distance = (float)((double)Sight_SphereSegmentDistance(Float_OfBits(rec->posX.u32), Float_OfBits(rec->posY.u32), Float_OfBits(rec->posZ.u32), Float_OfBits(radius), block));
        if (!(distance >= block->length.f32)) {
            *out = (rec->node)->object;
            return 1;
        }
    }
    return 0;
}

/* The common end of Unit_BearingToObj and Vec_BearingDiff: the direction of the difference vector against obj[0x68]. */
static int W6h_TurnSide(UnitPtr obj, float dx, float dy, float dz)
{
    float a, b, c, d;
    double diff;
    float side;

    Vec_ToAngles(Float_OfBits(W6h_Bits(dx)), Float_OfBits(W6h_Bits(dy)), Float_OfBits(W6h_Bits(dz)), &a, &b, &c, &d);
    diff = (double)a - (double)obj->heading.f32;
    side = (float)diff;
    /* the first compare is on the unrounded difference, the second on the stored float */
    if (diff > (double)g_state180)
        side = (float)((double)side - (double)g_state360);
    else if (!((double)side >= (double)g_stateMinus180))
        side = (float)((double)side + (double)g_state360);
    return (W6h_Bits(side) & 0x80000000u) != 0 ? 1 : -1;
}

// FUNCTION: HGSIM 0x100c3372
int __cdecl Unit_BearingToObj(UnitPtr obj, MdlPtr other, float x, float y, float z)
{
    float dx = (float)((double)other->bounds[0].world[0].f32 - (double)x);
    float dy = (float)((double)other->bounds[0].world[1].f32 - (double)y);
    float dz = (float)((double)other->bounds[0].world[2].f32 - (double)z);

    return W6h_TurnSide(obj, dx, dy, dz);
}

// FUNCTION: HGSIM 0x100c417e
int __cdecl Ai_EntryNear(UnitPtr rec, UnitPtr other, uint32_t key, W6hEntryFn fn)
{
    u32a *list = 0;
    int count;
    int result;
    int i;

    if (rec == 0 || other == 0)
        return -1;
    count = Entry_CollectNear(Float_OfBits(rec->posX.u32), Float_OfBits(rec->posY.u32), Float_OfBits(rec->posZ.u32), Float_OfBits(key), &list);
    if (count == 0 || list == 0)
        return Entry_Nearest(rec->posX.f32, rec->posY.f32, rec->posZ.f32);
    result = -1;
    for (i = 0; i < count; i++)
        result = fn(result, list[i], rec, other);
    return result;
}

// FUNCTION: HGSIM 0x100c43e1
int __cdecl Ai_EntryNearPartner(UnitPtr obj, uint32_t key, int mode)
{
    UnitPtr other;

    if ((obj->partnerKey.u16 & 0x200) == 0)
        return -1;
    other = PTRTAB(obj->partnerKey.u16 & 0xff);
    if (mode == 1)
        return Ai_EntryNear(obj, other, key, (W6hEntryFn)Entry_Nearer);
    if (mode == 2)
        return Ai_EntryNear(obj, other, key, (W6hEntryFn)Entry_Farther);
    return -1;
}

// FUNCTION: HGSIM 0x100cb8ea
int __cdecl Nav_KeepOrDrop(UnitPtr obj)
{
    if ((obj->navSelection.u32 & 0xf00) == 0x100 && Nav_Check(obj->number.u32, obj->navSelection.u32 & 0xff, 0) >= 0)
        return 1;
    obj->selection.u32 |= 0x1000;
    obj->navSelection.u32 |= 0x1000;
    return 0;
}
