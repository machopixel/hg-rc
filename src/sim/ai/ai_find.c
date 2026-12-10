#include "ai_find.h"
#include "../data/aiprofile.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/model_get.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100bf23f
OrderRow __cdecl Ai_FindOrderRecord(const void *table, int key)
{
    int16_t i;

    for (i = 0; i < ORDERS(table)->count; i = (int16_t)(i + 1)) {
        if ((int16_t)key == ORDER_REC(table, i)->key)
            return i;
    }
    return -1;
}

// FUNCTION: HGSIM 0x100bf0b8
AiOrderKey __cdecl Ai_OrderKey(UnitPtr obj)
{
    const OrderTable *table = obj->at27c;
    uint16_t result;

    if (obj->at1fa.s16 == -1) {
        int16_t index = (int16_t)Rand_Mod((int)ORDERS(table)->count - (int)ORDERS(table)->at02);

        result = (uint16_t)ORDER_REC(table, index)->key;
    } else {
        OrderRow index = Ai_FindOrderRecord(table, (int16_t)obj->at1fa.u16);
        const OrderRecord *record;
        int picked;

        if (index == -1)
            index = 0;
        record = ORDER_REC(table, index);
        picked = Rand_Mod((int)record->count);
        result = record->choices[picked];
    }
    return (AiOrderKey)result;
}
