#include "../ai/gear_apply.h"
#include "../data/design.h"
#include "../data/units.h"
#include "../input/input_set.h"
#include "../misc/fns_1004.h"
#include "../world/node_world.h"
#include "../view/mat3x4_invert.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../input/input_add.h"
#include "../data/world.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "gear_apply.h"
#include "gear_apply_2.h"

// FUNCTION: HGSIM 0x1005ada5
int __cdecl Gear_ApplyParts(DesignRecord *obj)
{
    int i;
    int entry;
    char first = obj->items->models[0][0];
    uint32_t saved = 0;

    entry = (first == 'g' || first == 'G') ? 1 : 0;
    for (i = 0; i < 4; i++) {
        if ((int8_t)obj->items->models[entry][0] == 0)
            break;
        Gear_ApplyPart(obj, i, 0);
        if (i != 0)
            g_deferredCount = saved;
        else
            saved = g_deferredCount;
        entry++;
    }
    return i;
}
