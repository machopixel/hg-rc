#include "entry_find.h"
#include "../data/slotimage.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../data/view9.h"


// FUNCTION: HGSIM 0x10038d65
void __cdecl Part_UpdatePosition(const void *id)
{
    SlotImage *obj = g_partList.list;

    while (obj != 0) {
        if ((const void *)obj->key == id) {
            uint32_t a, b, c;

            Node_GetPosition(NPTR(id), &a, &b, &c);
            obj->pos[0].u32 = a;
            obj->pos[1].u32 = b;
            obj->pos[2].u32 = c;
            return;
        }
        obj = obj->next;
    }
}
