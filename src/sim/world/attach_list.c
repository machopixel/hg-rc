#include "attach_list.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/records10.h"

// FUNCTION: HGSIM 0x100abab0
void __cdecl Attach_ListAppend(AttachItem *node, AttachItem **head, AttachItem **tail)
{
    if (node == 0)
        return;
    if (*head == 0 && *tail == 0) {
        node->prev = 0;
        node->next = 0;
        *head = node;
        *tail = node;
        return;
    }
    node->prev = *tail;
    node->next = 0;
    (*tail)->next = node;
    *tail = node;
}

// FUNCTION: HGSIM 0x100abc5d
AttachItem *__cdecl Attach_Take(void)
{
    AttachItem *node = 0;

    if (((int32_t)g_attachList.current) >= 0) {
        node = &g_listItems[((u32a *)g_attachList.indexes)[((int32_t)g_attachList.current)]];
        Attach_ListAppend(node, &g_attachList.first, &g_attachList.last);
        g_attachList.current = g_attachList.current - 1;
    }
    return node;
}
