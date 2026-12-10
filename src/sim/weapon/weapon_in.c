#include "../ai/ai_better.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../ai/ai_defs.h"
#include "../hud/render_submit.h"
#include "../ai/weapon_select.h"
#include "../ai/weapon_select_2.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "weapon_select.h"
#include "weapon_select_2.h"
#include "weapon_in.h"

// FUNCTION: HGSIM 0x1000a9bf
int __cdecl Weapon_InRange(UnitPtr obj, const void *entry)
{
    float x = obj->targetRange2.f32;
    float lo = WDEF(entry)->value4c.f;
    float hi;

    if (WDEF(entry)->flags86.u & 0x40) {
        hi = WDEF(entry)->range.f;
    } else {
        float scaled = (float)((double)WDEF(entry)->life.i * (double)WDEF(entry)->speed.f);

        hi = (scaled >= WDEF(entry)->range.f) ? WDEF(entry)->range.f : scaled;
    }
    if (!(x >= lo))
        return 3;
    if (!(x >= hi))
        return 2;
    return x == hi;
}
