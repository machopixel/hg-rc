#include "../data/segment.h"
#include "ai_state.h"
#include "../data/modelobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "nav_remove.h"
#include "entry_farther.h"
#include "../util/access.h"
#include "../util/util.h"
#include "image_free.h"
#include "../misc/fns.h"
#include "entry_nearest.h"
#include "segment_compute.h"
#include <stdint.h>
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f_2.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "entry_collect.h"
#include "ai_state_2.h"
#include "../data/crt9.h"
#include "../data/strings9.h"
#include "entry_claim.h"
#include "nav_add.h"
#include "../crt/crt_str_2.h"
#include "../files/tar_read_2.h"
#include "../util/segment_compute.h"
#include "../world/box_set.h"
#include "../world/grid_height.h"

#ifdef __GNUC__
typedef float __attribute__((may_alias)) w7p_f32m;
#else
typedef float w7p_f32m;
#endif


// FUNCTION: HGSIM 0x100c3550
int __cdecl Unit_LineOfSight(UnitPtr unit, float y)
{
    Segment seg;
    MdlPtr hit = 0;
    uint32_t flags;
    uint16_t kind;

    Box_Set(&seg, unit->posX.f32, y, unit->posZ.f32, unit->at0dc.f32, unit->at0e0.f32, unit->at0e4.f32);
    Segment_Compute(&seg);
    if (Collide_SegmentCells(&seg, &hit, unit->number.u32) == 0 || hit == 0)
        return 1;
    kind = hit->flags2;
    flags = unit->selection.u32;
    if ((kind & 0x100) != 0 && (flags & 0x200) != 0)
        return hit->level == (flags & 0xff);
    if ((kind & 0x200) != 0 && (flags & 0x400) != 0)
        return hit->level == (flags & 0xff);
    return 0;
}

// FUNCTION: HGSIM 0x100c4035
int __cdecl Ai_PickEntry(UnitPtr a, UnitPtr b, uint32_t c)
{
    s32a *list = 0;
    int32_t entry = -1;
    int count;
    int ok;
    int i;

    if (a == 0 || b == 0)
        return -1;
    (void)*(volatile u32a *)(UADDR(b, posX));
    (void)*(volatile u32a *)(UADDR(b, posY));
    (void)*(volatile u32a *)(UADDR(b, posZ));
    count = Entry_CollectNear(Float_OfBits(a->posX.u32), Float_OfBits(a->posY.u32), Float_OfBits(a->posZ.u32), Float_OfBits(c), (u32a **)(void *)&list);
    if (count == 0 || list == 0)
        return Entry_Nearest(a->posX.f32, a->posY.f32, a->posZ.f32);
    ok = 0;
    for (i = 0; i < count; i++) {
        entry = list[i];
        ok = Entry_SideOfLine(a, b, Entry_Get(entry));
        if (ok != 0)
            break;
    }
    if (i < count && ok != 0)
        return entry;
    return list[Rand_Mod(count)];
}

// FUNCTION: HGSIM 0x100c4498
void __cdecl Ai_TakeCover(UnitPtr unit, const void *a, uint32_t *slot)
{
    UnitPtr record = PTRTAB(unit->partnerKey.u16 & 0xff);
    GearPtr block = unit->gearRec;
    uint32_t out[3];
    int found = 0;

    if (Obj_PushOut((const void *)(a), (const uint32_t *)(UADDR(record, posX)), Float_OfBits(block->radius.u32), out) == 0)
        return;
    if (*slot != 0x80000000u) {
        if (*slot != unit->navSelection.u32)
            *slot = unit->navSelection.u32;
        found = Nav_Remove(unit->number.u32, *slot);
    }
    if (found == -1)
        return;
    found = Nav_Add(unit->number.u32, out[0], out[1], out[2]);
    Unit_SetTargetStep(unit, 0x100);
    *slot = (uint32_t)found | 0x100;
}
