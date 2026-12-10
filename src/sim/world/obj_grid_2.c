#include "../misc/fx_spawn.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "bits_of.h"
#include "../ai/unit_pick.h"
#include "../ai/image_free.h"
#include "../weapon/blast_damage.h"
#include "../weapon/obj_box.h"
#include "grid_quad.h"
#include "../files/camera_mode.h"
#include <string.h>
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "obj_grid_2.h"

// FUNCTION: HGSIM 0x1002d454
uint32_t __cdecl Obj_GridSegmentTest(MdlPtr obj, void *arg)
{
    return Grid_SegmentTest(obj->box, obj->firstBlock, (void *)(arg)) & 1;
}
