#include "../input/input_add.h"
#include "../data/design.h"
#include "gear_defer.h"
#include "../world/bits_of.h"
#include "gear_walk.h"
#include "gear_apply_2.h"

// FUNCTION: HGSIM 0x1005a91a
void __cdecl Gear_ApplyPart(DesignRecord *obj, int index, int value)
{
    float transform[9];
    DesignItem *table;
    char first;
    int entry;
    int next = value;
    int current;

    transform[0] = transform[1] = transform[2] = 1.0f;
    transform[3] = transform[4] = transform[5] = 0.0f;
    transform[6] = -obj->items->pos[0];
    transform[7] = -obj->items->pos[1];
    transform[8] = -obj->items->pos[2];
    table = obj->items;
    first = table->models[index][0];
    entry = (first == 'g' || first == 'G') ? index + 1 : index;
    Gear_DeferPart(obj->items->models[entry], next, -1, -1,
                 obj->items->mapped.u16, 0x100, transform, (uint32_t)index);
    current = next;
    next++;
    Gear_WalkParts(current, (int32_t *)(&next), (const uint8_t *)obj->items->parts, 0, obj->items->child, index);
}
