#include "fade_finish.h"
#include "../data/fadeslot.h"
#include "shot_unwatch.h"
#include "../util/access.h"
#include "../world/collide_segment.h"
#include "../data/sim9.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x1002986c
void __cdecl Fade_FinishAll(void)
{
    int i, k;

    for (i = 0; i < 0x80; i++) {
        FadeSlot *entry = FADESLOT(i);
        NodePtr value = entry->node;

        if (value != 0 && entry->done != 0)
            Object_Done(ObjectDoneRt_Of(entry->done), (void *)value);
        FadeSlot_SetBlank(entry, g_debrisTable.entryBlank);
    }
    for (i = 0; i < 0x80; i++)
        Debris_Clear(i);
}
