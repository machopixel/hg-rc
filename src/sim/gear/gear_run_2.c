#include "../world/collide_nearest.h"
#include "../data/units.h"
#include "../world/collide_segment.h"
#include "../ai/gearcalls.h"
#include "../world/poly_contains.h"
#include "../world/obj_ensure.h"
#include "../world/obj_floor.h"
#include "../world/obj_ray.h"
#include "../fx/vec_length.h"
#include "../ai/segment_compute.h"
#include "../world/bits_of.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/collide.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "gear_run_2.h"
#include "../misc/gearcalls.h"

// FUNCTION: HGSIM 0x1002a0ca
void __cdecl Gear_RunOwnMethod40(void)
{
    UnitPtr rec = PTRTAB(g_playerSelf);

    if (rec != 0) {
        uint32_t fn = rec->at040;

        if (fn != 0 && rec->gearRec != 0)
            Gear_Method(GearMethodRt_Of(fn), (void *)rec->gearRec);   /* the dispatcher's argument: a gear block here */
    }
}
