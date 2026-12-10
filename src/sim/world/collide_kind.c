#include "../fx/shot_unwatch.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/debris.h"
#include "collide_kind.h"

// FUNCTION: HGSIM 0x1002d263
int __cdecl Collide_KindSegmentNone(const void *a, const void *b)
{
    (void)a;
    (void)b;
    return 0;
}
