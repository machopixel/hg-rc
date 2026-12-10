#include "../hud/cockpit_update.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../world/node_world.h"
#include "../util/access.h"
#include "../weapon/blast_damage.h"
#include "../world/obj_bounds.h"
#include "../hud/hud_draw_9.h"
#include "../hud/cell_for.h"
#include "../data/game9.h"
#include "gear_destroyed.h"
#include "../hud/cockpit_begin.h"

// FUNCTION: HGSIM 0x10072d3a
void __cdecl Gear_Destroyed(GearPtr p)
{
    if (p != 0) {
        if ((p->unit)->number.u32 == g_playerSelf)
            Cockpit_Begin();
        Attach_Unlink((int)(p->unit)->at154);
        (p->unit)->at154 = 0xffffffffu;
    }
}
