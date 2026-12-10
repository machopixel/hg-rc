#include "obj_floor.h"
#include "../data/modelobject.h"
#include "bits_of.h"
#include "../files/res_collect.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "cache_release.h"
#include "../ai/unit_pick.h"
#include "collide_segment.h"
#include "../misc/plugin_load.h"
#include "../ai/entry_collect.h"
#include "../data/radio.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../sound/radio_play.h"
#include "box_segment.h"
#include "grid_height.h"

// FUNCTION: HGSIM 0x1002d3a5
uint32_t __cdecl Obj_SegmentTest(MdlPtr obj, void *x)
{
    return Box_SegmentTest((void *)(obj->box), obj->firstBlock, (void *)(x)) & 1;
}

// FUNCTION: HGSIM 0x1002d3ca
int __cdecl Obj_FloorAtXZ(MdlPtr obj, float x, float y, float z, float *out)
{
    /* the original returns what 0x10031f95 returns (eax left by the call): the callers test it */
    return (int)Grid_FloorAtXZ((const void *)(obj->box), obj->firstBlock, Float_OfBits(Bits_OfFloat(x)), Float_OfBits(Bits_OfFloat(y)), Float_OfBits(Bits_OfFloat(z)),
                                  (float *)out);
}
