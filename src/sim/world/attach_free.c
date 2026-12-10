#include "attach_free.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100aa190
void __cdecl Node_SetQuatLocal(NodePtr obj, const uint32_t *src)
{
    obj->localQuat[0].u32 = src[0];
    obj->localQuat[1].u32 = src[1];
    obj->localQuat[2].u32 = src[2];
    obj->localQuat[3].u32 = src[3];
    obj->flags = obj->flags & ~0x4000u;
    obj->flags = obj->flags | 1;
}

// FUNCTION: HGSIM 0x100abb1b
void __cdecl Attach_ListUnlink(AttachItem *node, AttachItem **head, AttachItem **tail)
{
    AttachItem *prev, *next;

    if (node == NULL || *head == 0 || *tail == 0)
        return;
    if (*head == node) {
        if (*tail == node) {
            *head = 0;
            *tail = 0;
        } else {
            *head = node->next;
            (*head)->prev = 0;
        }
    } else if (*tail == node) {
        *tail = node->prev;
        (*tail)->next = 0;
    } else {
        prev = node->prev;
        next = node->next;
        if (prev != 0)
            prev->next = next;
        if (next != 0)
            next->prev = prev;
    }
    node->prev = 0;
    node->next = 0;
}

// FUNCTION: HGSIM 0x100abbe8
AttachItem *__cdecl Attach_Free(int index)
{
    AttachItem *entry = NULL;

    if (((int32_t)g_attachList.current) != ((int32_t)g_listCount) - 1 && index >= 0 && index < ((int32_t)g_listCount)) {
        entry = &g_listItems[index];
        g_attachList.current = g_attachList.current + 1;
        g_attachList.indexes[g_attachList.current] = (uint32_t)index;
        Attach_ListUnlink(entry, &g_attachList.first, &g_attachList.last);
    }
    return entry;
}
