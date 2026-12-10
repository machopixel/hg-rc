#include "slot_delete.h"
#include "../data/modelentry.h"
#include "../util/access.h"
#include "model_get.h"
#include "../data/records9.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x1003b8e3
void __cdecl Slot_DeleteObjects(const void *key)
{
    int i, j;

    for (i = 0; i < g_entryCount; i++) {
        ModelEntry *rec = MENTRY_AT(i);

        if ((const void *)rec->modelKey != key)
            continue;
        for (j = 0; j < 4; j++) {
            if (rec->objects[j] != 0)
                Obj_Delete(rec->objects[j]);
            rec->objects[j] = 0;
        }
        rec->level.s32 = -1;
        rec->state.u16 = 1;
        return;
    }
}
