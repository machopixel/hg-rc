#include "../weapon/cache_use.h"
#include "../util/access.h"
#include "bits_of.h"
#include "collide_segment.h"
#include "obj_bounds.h"
#include "cache_dump.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../data/records9.h"
#include "obj_box_2.h"

// FUNCTION: HGSIM 0x1002cdb0
uint32_t __cdecl Obj_BoxInside(void *obj, uint32_t f1, uint32_t f2, uint32_t f3)
{
    uint32_t r, b, c;

    Obj_BoxTest((void *)(obj), Float_OfBits(f1), Float_OfBits(f2), Float_OfBits(f3), (int *)(&r), (int *)(&b), &c);
    return r;
}
