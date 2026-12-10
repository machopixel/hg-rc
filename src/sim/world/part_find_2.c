#include "../gear/screen_alloc.h"
#include "../data/slotimage.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../crt/heap_alloc.h"
#include "../gear/heap_alloc.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../render/light_set_2.h"
#include "../gear/camera_set.h"
#include "../ai/weapon_select_2.h"
#include "../gear/gearword_low.h"
#include "str_compare.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"
#include "part_find_2.h"


// FUNCTION: HGSIM 0x10038fac
void __cdecl Part_FindOrAdd(NodePtr value, NodePtr key, GearPtr rec, WSlotPtr src)
{
    SlotImage *node;
    uint32_t a, b, c;
    int n = 0;
    int i;

    for (node = g_partList.list; node != 0; node = node->next) {
        if (node->key == key)
            return;
    }
    node = (SlotImage *)Heap_AllocRaw(sizeof(SlotImage));
    node->next = g_partList.list;
    node->prev = 0;
    node->key = key;
    node->node = key->firstChild;
    node->value = value;
    Node_GetPosition(key, &a, &b, &c);
    node->pos[0].u32 = a;
    node->pos[1].u32 = b;
    node->pos[2].u32 = c;
    node->animKind = rec->animKind;
    Mem_Move(&node->slot, src, sizeof(WeaponSlot));
    for (i = (int32_t)src->at108; i < src->at038.s32; i++) {
        LinkPtr record = LINK_AT(rec->links, src->at03c[i].u32);

        Mem_Move(&node->links[n], record, sizeof(GearLink));
        n++;
        (LINK_AT(rec->links, src->at03c[i].u32))->at002.u16 = 0;
    }
    g_partList.list->prev = node;
    g_partList.list = node;
}
