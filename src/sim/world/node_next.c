#include "node_next.h"
#include "../data/scenenode.h"
#include "../util/access.h"

// FUNCTION: HGSIM 0x100aa7e7
NodePtr __cdecl Node_Parent(NodePtr p)
{
    return p->parent;
}

// FUNCTION: HGSIM 0x100aa7fc
NodePtr __cdecl Node_Next(NodePtr p)
{
    return p->next;
}
