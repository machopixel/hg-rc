#include "node_last.h"
#include "../data/scenenode.h"
#include "../util/access.h"

// FUNCTION: HGSIM 0x100a9b7f
char *__cdecl Node_NamePtr(NodePtr obj)
{
    return obj->name;
}

// FUNCTION: HGSIM 0x100aabfd
NodePtr __cdecl Node_LastChild(NodePtr node)
{
    NodePtr last = 0;
    NodePtr cur = node->firstChild;

    while (cur != 0) {
        last = cur;
        cur = cur->next;
    }
    return (void *)(uintptr_t)last;
}
