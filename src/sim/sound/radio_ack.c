#include "../weapon/cache_use.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "../world/obj_bounds.h"
#include "../world/cache_dump.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../data/records9.h"
#include "radio_ack.h"
#include "radio_call.h"

// FUNCTION: HGSIM 0x100203b8
uint32_t __cdecl Radio_Ack(uint32_t unused)
{
    (void)unused;
    Radio_Call(2, 0);
    return 0;   /* the callee is void; the original gave back its leftover eax: Menu_SlotCommand (no reference to
                   it or its thunk) passes it on, Group_SetProfile drops it */
}
