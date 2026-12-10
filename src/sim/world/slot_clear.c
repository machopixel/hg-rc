#include "palette_shift.h"
#include "../data/modelentry.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1003b986
void __cdecl Slot_ClearKey(const void *key)
{
    int32_t i;

    for (i = 0; i < g_entryCount; i++) {
        ModelEntry *e = MENTRY_AT(i);

        if ((const void *)e->modelKey == key) {
            int k;

            for (k = 0; k < 4; k++)
                e->objects[k] = 0;
            e->level.u32 = 0xffffffffu;
            e->state.u16 = 0;
            return;
        }
    }
}
