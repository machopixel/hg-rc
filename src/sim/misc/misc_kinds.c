/*
 * The collision tests (every function called by its name) of each object kind
 * (dword +0x34 of the object), by name. The original reads them from its table at 0x10138bc0, 0xc bytes per kind:
 *   +0  the point test (obj, x, y, z)        kinds 0 1 2 4 5 8
 *   +4  the segment test (obj, segment)      kinds 0 1 2 4 5 7 8
 *   +8  the contact point (obj, x, y, z, out) kinds 0 5 8
 * kinds 3, 6, 9 and 10 have none. The table ends after kind 10; a larger kind would read past it in the original
 * (text that follows), here it has no test. Each function gets its arguments as the
 * original passed them: four dwords, the coordinates as float bits where its C declaration takes them as integers.
 */
#include "../world/collide_segment.h"
#include "../world/hudobj_hide.h"
#include "../fx/shot_unwatch.h"
#include "../world/poly_contains.h"
#include "../weapon/obj_box.h"
#include "../world/obj_height.h"
#include "../world/obj_floor.h"
#include "fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../world/bits_of.h"
#include "misc_kinds.h"
#include "../world/collide_kind.h"
#include "../world/obj_box.h"
#include "../world/obj_box_2.h"
#include "../world/obj_grid_2.h"

int W7l_HasPointTest(uint32_t kind)
{
    return kind == 0 || kind == 1 || kind == 2 || kind == 4 || kind == 5 || kind == 8;
}

int W7l_PointTest(uint32_t kind, void *obj, float x, float y, float z)
{
    switch (kind) {
    case 0:
        return (int)Obj_BoxInside((void *)obj, Bits_OfFloat(x), Bits_OfFloat(y), Bits_OfFloat(z));
    case 1:
        return Obj_BoxContainsXZ(obj, x, (int)Bits_OfFloat(y), z);
    case 2:
        return Mesh_AboveCeiling(obj, x, y, z);
    case 4:
        return Collide_KindPointNone(obj, Bits_OfFloat(x), Bits_OfFloat(y), Bits_OfFloat(z));
    case 5:
        return Obj_HeightTest(obj, x, y, z);
    case 8:
        return Obj_PointBelowFloor(obj, x, y, z);
    default:
        return 0;
    }
}

int W7l_HasSegmentTest(uint32_t kind)
{
    return kind == 0 || kind == 1 || kind == 2 || kind == 4 || kind == 5 || kind == 7 || kind == 8;
}

int W7l_SegmentTest(uint32_t kind, void *obj, void *seg)
{
    switch (kind) {
    case 0:
    case 1:
        return Obj_ClipSegment(obj, seg);
    case 2:
    case 7:
        return Collide_SegmentModel(obj, seg);
    case 4:
        return Collide_KindSegmentNone(obj, seg);
    case 5:
        return (int)Obj_SegmentTest(obj, (void *)seg);
    case 8:
        return (int)Obj_GridSegmentTest(obj, (void *)seg);
    default:
        return 0;
    }
}

int W7l_HasContactPoint(uint32_t kind)
{
    return kind == 0 || kind == 5 || kind == 8;
}
