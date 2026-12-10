#include "../world/obj_ensure.h"
#include "../data/fadeslot.h"
#include "../world/bits_of.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/collide_segment.h"
#include "../world/obj_bounds.h"
#include "../data/collide.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "fade_restart.h"

// FUNCTION: HGSIM 0x10029ab3
void __cdecl Fade_Restart(NodePtr key, ObjectDoneRt done)
{
    int i;
    int k;

    if (key == 0)
        return;
    for (i = 0; i < 0x80; i++) {
        if (FADESLOT(i)->node == key) {
            FadeSlot_SetBlank(FADESLOT(i), g_debrisTable.entryBlank);
            break;
        }
    }
    Obj_Release(key, done);
}
