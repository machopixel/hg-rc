#include "obj_ensure.h"
#include "../data/modelobject.h"
#include "bits_of.h"
#include "str_compare.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "collide_segment.h"
#include "obj_bounds.h"
#include "../data/collide.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../gear/model_bounding.h"

// FUNCTION: HGSIM 0x1002cde1
int __cdecl Obj_FloorUnderBox(MdlPtr obj, float x, float y, float z, float *out)
{
    uint32_t first;
    uint32_t ok = 0;
    uint32_t third;

    Obj_BoxTest((void *)obj, Float_OfBits(Bits_OfFloat(x)), Float_OfBits(Bits_OfFloat(y)), Float_OfBits(Bits_OfFloat(z)), (int *)(&first), (int *)(&ok),
                      &third);
    if (ok != 0) {
        *out = Float_OfBits(third);
        g_collide.normal[2].u = 0;
        g_collide.normal[0].u = g_collide.normal[2].u;
        g_collide.normal[1].u = 0x3f800000;
    }
    return (int)ok;
}

