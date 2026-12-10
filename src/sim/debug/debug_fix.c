#include "debug_fix.h"
#include "../util/access.h"
#include "model_add.h"
#include "../data/missions.h"
#include "../data/groups.h"
#include "../data/hud.h"
#include "../data/game9.h"
#include "../menu/menu_fill.h"
#include "../ai/unit_slot.h"

// FUNCTION: HGSIM 0x100109e7
int __cdecl Debug_FixUnitMode(int mode)
{
    int first = Unit_SlotUsable(1);
    int second = Unit_SlotUsable(2);

    if (mode == 0) {
        if (first != 0 && second == 0)
            mode = 1;
        else if (first == 0 && second != 0)
            mode = 2;
        else if (first == 0 && second == 0)
            return -1;
    } else if (mode == 1 && first == 0) {
        return -1;
    } else if (mode == 2 && second == 0) {
        return -1;
    }
    return mode;
}
