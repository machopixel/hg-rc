#include "../hud/hudobj_set_2.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../view/view.h"
#include "../files/rect_to.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "target_reset.h"


// FUNCTION: HGSIM 0x1002a16b
void __cdecl Target_Reset(int index)
{
    TargetRecord *rec = TGT_AT((uint32_t)index);

    rec->flags.u16 = 0;
    rec->groupBits = 0;
    rec->object.u32 = 0xFFFFFFFFu;
    rec->hits.u32 = 0;
    rec->order = 0;
    rec->name[0] = 0;
    rec->lastHit = 0x80000000u;
}

// FUNCTION: HGSIM 0x1002a1c1
void __cdecl Target_ResetAll(void)
{
    int i;

    for (i = 0; i < 0xFE; i++)
        Target_Reset(i);
}
