#include "shot_unwatch.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"

// FUNCTION: HGSIM 0x1002990f
void __cdecl Debris_Clear(int index)
{
    DebrisRecord *entry = &g_debris[index];

    entry->value.u = 0;
    entry->object = 0;
    entry->vel[2].u = 0;
    entry->vel[1].u = 0;
    entry->vel[0].u = 0;
    entry->spin[2].u = 0;
    entry->spin[1].u = 0;
    entry->spin[0].u = 0;
    entry->fall.u = 0;
}
