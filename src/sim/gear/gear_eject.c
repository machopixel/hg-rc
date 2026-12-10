#include "gear_eject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/node_set.h"
#include "../world/collide_nearest.h"
#include "../view/view.h"
#include "../util/access.h"
#include "flashtext_start.h"
#include "../world/obj_bounds.h"
#include "../hud/hud_draw_9.h"
#include "obj_tree.h"
#include "../data/range.h"
#include "../data/hud.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../fx/debris_alloc.h"
#include "../fx/debris_launch.h"
#include "../misc/flashtext_start.h"
#include "../world/node_set_3.h"

typedef float HG_MAY_ALIAS w5b_f32;

// FUNCTION: HGSIM 0x1006c9a0
void __cdecl Gear_Eject(GearPtr obj, int flag)
{
    uint32_t id;

    if (obj->mode.s32 == 4 || obj->mode.s32 == 5)
        return;
    id = (obj->unit)->number.u32;
    if (flag != 0 && (int32_t)id == ((s32a)g_playerSelf) && g_dayKeyHold == 0)
        obj->mode.u32 = 5;
    Score_RecordKill(id, GPTR(obj));
}
