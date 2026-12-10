#include "fx_free.h"
#include "fx_switch.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/records10.h"

#define FIRST g_fxPool.first
#define LAST g_fxPool.last

// FUNCTION: HGSIM 0x1009044e
void __cdecl Fx_ListUnlink(FxPtr node)
{
    if (node == 0 || FIRST == 0 || LAST == 0)
        return;
    if (FIRST == node) {
        if (LAST == node) {
            FIRST = 0;
            LAST = 0;
        } else {
            FIRST = node->next;
            FIRST->prev = 0;
        }
    } else if (LAST == node) {
        LAST = node->prev;
        LAST->next = 0;
    } else {
        FxPtr prev = node->prev;
        FxPtr next = node->next;

        prev->next = next;
        next->prev = prev;
    }
    node->prev = 0;
    node->next = 0;
}

// FUNCTION: HGSIM 0x10090513
void *__cdecl Fx_Free(int index)
{
    void *record = 0;

    if ((uint32_t)g_fxFades.top != (uint32_t)(int32_t)g_fxPool.capacity - 1u && index >= 0 && index < (int32_t)g_fxPool.capacity) {
        record = FX_AT((uint32_t)index);
        g_fxFades.top = (int32_t)((uint32_t)g_fxFades.top + 1u);
        ((s32a *)g_fxPool.freeList)[g_fxFades.top] = index;
        Fx_ListUnlink(record);
    }
    return record;
}
