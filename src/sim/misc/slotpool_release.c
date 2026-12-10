#include "fns_100d.h"
#include "../data/chainnode.h"
#include "../data/emitter.h"
#include "../util/access.h"


// FUNCTION: HGSIM 0x100d7ee0
void *__cdecl SlotPool_Take(void *owner)
{
    Emitter *o = owner;
    EmitterParticle *entry = 0;

    if (o == 0 || (int32_t)o->depth >= EMITTER_PARTICLES)
        return 0;
    entry = &o->particles[o->stack[o->depth]];
    o->depth = o->depth + 1;
    return entry;
}

// FUNCTION: HGSIM 0x100d7f41
void __cdecl SlotPool_Release(void *owner, int index)
{
    Emitter *o = owner;

    if (o == 0 || (int32_t)o->depth <= 0 || index < 0 || index >= (int32_t)o->count)
        return;
    o->particles[index].at004 = 0xFFFFFFFFu;
    o->depth = o->depth - 1;
    o->stack[o->depth] = (uint32_t)index;
}
